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
// h5cpp version of the HDF Group example h5_crtatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtatt.c
//
// This example illustrates how to create an attribute attached to a dataset.
// It is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <cstdint>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "dset.h5";

int main() {
  // Initialize the attribute data.
  std::vector<int> attr_data{100, 200};

  // Open an existing file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);

  // Open an existing dataset.
  node::Dataset dataset = file.root().get_dataset("/dset");

  // 32-bit big endian integers (H5T_STD_I32BE).
  datatype::Integer type = datatype::create<std::int32_t>();
  type.order(datatype::Order::BE);

  // Create a dataset attribute.
  attribute::Attribute attribute =
      dataset.attributes.create("Units", type, dataspace::Simple({2}));

  // Write the attribute data.
  attribute.write(attr_data);

  return 0;
}
