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
// h5cpp version of the HDF Group example h5ex_t_enumatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_enumatt.c
//
// This example shows how to read and write enumerated datatypes to
// attribute.  The program first writes enumerated values to attribute with a
// dataspace of DIM0xDIM1, then closes the file.  Next, it reopens the file,
// reads back the data, and outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_enumatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;

// The enumeration of the example.
enum class Phase : int { SOLID, LIQUID, GAS, PLASMA };

static const size_t NNAMES = 4;
static const char *const NAMES[NNAMES] = {"SOLID", "LIQUID", "GAS", "PLASMA"};

namespace hdf5 {
namespace datatype {

// The datatype trait maps the C++ enumeration to an HDF5 enumeration type
// with native integers as the base type.  It is the memory datatype.
template <>
class TypeTrait<Phase> {
 public:
  using TypeClass = Enum;

  static TypeClass create(const Phase & = Phase()) {
    TypeClass type = TypeClass::create(Phase());
    for (size_t i = 0; i < NNAMES; i++)
      type.insert(NAMES[i], static_cast<Phase>(i));
    return type;
  }
  const static TypeClass &get(const Phase & = Phase()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

// Create the file datatype: an enumeration with 16-bit big endian integers
// (H5T_STD_I16BE) as the base type.  The values of an HDF5 enumeration are
// inserted in the byte order of its base type.  h5cpp inserts values of
// native types only and does not wrap H5Tconvert, so the C functions are
// called to convert and to insert the values.
static datatype::Enum create_filetype() {
  datatype::Integer base = datatype::create<std::int16_t>();
  base.order(datatype::Order::BE);
  datatype::Enum type = datatype::Enum::create_underlying(base);
  for (size_t i = 0; i < NNAMES; i++) {
    int value = static_cast<int>(i);
    H5Tconvert(H5T_NATIVE_INT, static_cast<hid_t>(base), 1, &value, nullptr,
               H5P_DEFAULT);
    H5Tenum_insert(static_cast<hid_t>(type), NAMES[i], &value);
  }
  return type;
}

int main() {
  // Initialize data.
  h5ex::Matrix<Phase> wdata(DIM0 * DIM1);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < DIM1; j++)
      wdata[i * DIM1 + j] = static_cast<Phase>(((i + 1) * j - j) % NNAMES);
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset with a null dataspace.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the enumerated datatype for the file.  The memory datatype
    // of the data is given by the datatype trait of Phase.
    datatype::Enum filetype = create_filetype();

    // Create the attribute and write the data to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, filetype, dataspace::Simple({DIM0, DIM1}));
    attr.write(wdata);
  }

  // Now we begin the read section of this example.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get the dataspace and allocate memory for the read buffer.
  Dimensions dims = dataspace::Simple(attr.dataspace()).current_dimensions();
  h5ex::Matrix<Phase> rdata(dims[0] * dims[1]);

  // Read the data.
  attr.read(rdata);

  // Output the data to the screen: the names of the enumeration values,
  // left-justified in 6 characters.
  std::cout << ATTRIBUTE << ":" << std::endl;
  for (size_t i = 0; i < dims[0]; i++) {
    std::cout << " [";
    for (size_t j = 0; j < dims[1]; j++)
      std::cout << " " << std::left << std::setw(6)
                << NAMES[static_cast<size_t>(rdata[i * dims[1] + j])];
    std::cout << "]" << std::endl;
  }

  return 0;
}
