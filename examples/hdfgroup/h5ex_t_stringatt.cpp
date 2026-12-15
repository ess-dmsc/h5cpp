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
// h5cpp version of the HDF Group example h5ex_t_stringatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_stringatt.c
//
// This example shows how to read and write string datatypes to attribute.
// The program first writes strings to attribute with a dataspace of DIM0,
// then closes the file.  Next, it reopens the file, reads back the data, and
// outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_stringatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";
static const size_t DIM0 = 4;
static const size_t SDIM = 8;

int main() {
  // Initialize data.
  std::vector<std::string> wdata{"Parting", "is such", "sweet", "sorrow."};
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset with a null dataspace.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create file and memory datatypes.  For this example we will save
    // the strings as FORTRAN strings, therefore they do not need space
    // for the null terminator in the file.
    datatype::String filetype = datatype::String::fixed(SDIM - 1);
    filetype.padding(datatype::StringPad::SpacePad);
    datatype::String memtype = datatype::String::fixed(SDIM);

    // Create the attribute and write the data to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, filetype, dataspace::Simple({DIM0}));
    attr.write(wdata, memtype);
  }

  // Now we begin the read section of this example.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get the datatype and its size.  The memory type has one more
  // character for the null terminator.
  datatype::String filetype = attr.datatype();
  datatype::String memtype = datatype::String::fixed(filetype.size() + 1);

  // Get the dataspace and allocate memory for the read buffer.
  Dimensions dims = dataspace::Simple(attr.dataspace()).current_dimensions();
  std::vector<std::string> rdata(dims[0]);

  // Read the data.
  attr.read(rdata, memtype);

  // Output the data to the screen.  The strings in the buffer have the
  // size of the memory type, c_str() ends them at the null terminator.
  for (size_t i = 0; i < rdata.size(); i++)
    std::cout << ATTRIBUTE << "[" << i << "]: " << rdata[i].c_str()
              << std::endl;

  return 0;
}
