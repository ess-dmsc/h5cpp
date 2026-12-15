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
// h5cpp version of the HDF Group example h5ex_g_create.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_create.c
//
// This example shows how to create, open, and close a group.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_create.h5";

int main() {
  // Create a new file using the default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

  // Create a group named "G1" in the file.
  node::Group group = file.root().create_group("G1");

  // Close the group.  The handle "group" can no longer be used.
  group.close();

  // Re-open the group, obtaining a new handle.
  group = file.root().get_group("/G1");

  // The group and the file are closed at the end of their scope.
  return 0;
}
