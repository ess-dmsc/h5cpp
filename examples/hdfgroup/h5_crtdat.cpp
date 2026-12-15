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
// h5cpp version of the HDF Group example h5_crtdat.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtdat.c
//
// This example illustrates how to create a dataset that is a 4 x 6 array. It
// is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <cstdint>

using namespace hdf5;

static const char *const FILENAME = "dset.h5";

int main() {
  // Create a new file using default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

  // Create the data space for the dataset.
  dataspace::Simple dataspace({4, 6});

  // 32-bit big endian integers (H5T_STD_I32BE).
  datatype::Integer type = datatype::create<std::int32_t>();
  type.order(datatype::Order::BE);

  // Create the dataset.
  node::Dataset dataset(file.root(), Path("/dset"), type, dataspace);

  // The dataset, the data space and the file are closed at the end of
  // their scope.
  return 0;
}
