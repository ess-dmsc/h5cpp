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
// h5cpp version of the HDF Group example h5_crtgrpd.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtgrpd.c
//
// This example illustrates how to create a dataset in a group.  It is used
// in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <cstdint>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "groups.h5";

int main() {
  // Initialize the data of the two datasets.
  std::vector<int> dset1_data(3 * 3), dset2_data(2 * 10);
  for (size_t i = 0; i < 3; i++)
    for (size_t j = 0; j < 3; j++)
      dset1_data[i * 3 + j] = static_cast<int>(j) + 1;
  for (size_t i = 0; i < 2; i++)
    for (size_t j = 0; j < 10; j++)
      dset2_data[i * 10 + j] = static_cast<int>(j) + 1;

  // Open an existing file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);
  node::Group root = file.root();

  // 32-bit big endian integers (H5T_STD_I32BE).
  datatype::Integer type = datatype::create<std::int32_t>();
  type.order(datatype::Order::BE);

  // Create a dataset in group "MyGroup" using an absolute name and write
  // the data.
  node::Dataset dataset1(root, Path("/MyGroup/dset1"), type,
                         dataspace::Simple({3, 3}));
  dataset1.write(dset1_data);

  // Open an existing group of the specified file.
  node::Group group = root.get_group("/MyGroup/Group_A");

  // Create the second dataset in group "Group_A" using a relative name and
  // write the data.
  node::Dataset dataset2(group, Path("dset2"), type,
                         dataspace::Simple({2, 10}));
  dataset2.write(dset2_data);

  return 0;
}
