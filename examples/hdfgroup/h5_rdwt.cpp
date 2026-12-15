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
// h5cpp version of the HDF Group example h5_rdwt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_rdwt.c
//
// This example illustrates how to write and read data in an existing
// dataset.  It is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "dset.h5";

int main() {
  // Initialize the dataset.
  std::vector<int> dset_data(4 * 6);
  for (size_t i = 0; i < 4; i++)
    for (size_t j = 0; j < 6; j++)
      dset_data[i * 6 + j] = static_cast<int>(i * 6 + j + 1);

  // Open an existing file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);

  // Open an existing dataset.
  node::Dataset dataset = file.root().get_dataset("/dset");

  // Write the dataset.
  dataset.write(dset_data);

  // Read the dataset back.
  dataset.read(dset_data);

  return 0;
}
