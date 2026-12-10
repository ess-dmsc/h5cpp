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
// h5cpp version of the HDF Group example h5ex_g_iterate.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_iterate.c
//
// This example shows how to iterate over group members.  It reads the file
// h5ex_g_iterate.h5 of the HDF Group examples.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_iterate.h5";

int main() {
  // Open file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);

  // Begin iteration: the nodes of a group are a range of the objects
  // which the links of the group refer to.
  std::cout << "Objects in root group:" << std::endl;
  for (const node::Node &node : file.root().nodes) {
    // Print the type and the name of the object.  The name of the object
    // is the name of its link.
    std::cout << "  " << h5ex::type_name(node.type()) << ": "
              << node.link().path().name() << std::endl;
  }

  return 0;
}
