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
// h5cpp version of the HDF Group example h5_crtgrpar.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_crtgrpar.c
//
// This example illustrates the creation of groups using absolute and
// relative names.  It is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>

using namespace hdf5;

static const char *const FILENAME = "groups.h5";

int main() {
  // Create a new file using default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
  node::Group root = file.root();

  // Create group "MyGroup" in the root group using an absolute name.
  node::Group group1(root, Path("/MyGroup"));

  // Create group "Group_A" in group "MyGroup" using an absolute name.
  node::Group group2(root, Path("/MyGroup/Group_A"));

  // Create group "Group_B" in group "MyGroup" using a relative name.
  node::Group group3(group1, Path("Group_B"));

  return 0;
}
