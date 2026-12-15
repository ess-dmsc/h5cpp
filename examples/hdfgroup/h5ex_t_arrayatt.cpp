//
// (c) Copyright 2026 DESY
//
// This file is part of h5cpp.
//
// This library is free software; you can redistribute it and/or modify it
// under the terms of the GNU Lesser General Public License as published
// by the Free Software Foundation; either version 2.1 of the License, or
// (at your option) any later version.
//
// This library is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty ofMERCHANTABILITY
// or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
// License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this library; if not, write to the
// Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor
// Boston, MA  02110-1301 USA
// ===========================================================================
//
// Author: Jan Kotanski <jan.kotanski@desy.de>
// Created on: Dec 10, 2026
//
// h5cpp version of the HDF Group example h5ex_t_arrayatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_arrayatt.c
//
// This example shows how to read and write array datatypes to attribute.
// The program first writes integers arrays of dimension ADIM0xADIM1 to
// attribute with a dataspace of DIM0, then closes the file.  Next, it
// reopens the file, reads back the data, and outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_arrayatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";
static const size_t DIM0 = 4;
static const size_t ADIM0 = 3;
static const size_t ADIM1 = 5;

// An element of the dataspace: an array of ADIM0xADIM1 integers.
struct Block {
  int values[ADIM0][ADIM1];
};

namespace hdf5 {
namespace datatype {

// The datatype trait maps the structure to an HDF5 array datatype of
// native integers.  It is the memory datatype.
template <>
class TypeTrait<Block> {
 public:
  using TypeClass = Array;

  static TypeClass create(const Block & = Block()) {
    return TypeClass::create(datatype::create<int>(), {ADIM0, ADIM1});
  }
  const static TypeClass &get(const Block & = Block()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

int main() {
  // Initialize data.  i is the element in the dataspace, j and k the
  // elements within the array datatype.
  std::vector<Block> wdata(DIM0);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < ADIM0; j++)
      for (size_t k = 0; k < ADIM1; k++)
        wdata[i].values[j][k] = static_cast<int>(i * j) -
                                static_cast<int>(j * k) +
                                static_cast<int>(i * k);
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset with a null dataspace.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the array datatype for the file: arrays of 64-bit little
    // endian integers.  The memory datatype of the data is given by the
    // datatype trait of Block.
    datatype::Integer base = datatype::create<std::int64_t>();
    base.order(datatype::Order::LE);
    datatype::Array filetype = datatype::Array::create(base, {ADIM0, ADIM1});

    // Create the attribute and write the data to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, filetype, dataspace::Simple({DIM0}));
    attr.write(wdata);
  }

  // Now we begin the read section of this example.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get the datatype and its dimensions.
  datatype::Array filetype = attr.datatype();
  Dimensions adims = filetype.dimensions();

  // Get the dataspace and allocate memory for the read buffer.
  Dimensions dims = dataspace::Simple(attr.dataspace()).current_dimensions();
  std::vector<Block> rdata(dims[0]);

  // Read the data.
  attr.read(rdata);

  // Output the data to the screen.
  for (size_t i = 0; i < dims[0]; i++) {
    std::cout << ATTRIBUTE << "[" << i << "]:" << std::endl;
    for (size_t j = 0; j < adims[0]; j++) {
      std::cout << " [";
      for (size_t k = 0; k < adims[1]; k++)
        std::cout << " " << std::setw(3) << rdata[i].values[j][k];
      std::cout << "]" << std::endl;
    }
    std::cout << std::endl;
  }

  return 0;
}
