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
// h5cpp version of the HDF Group example h5_interm_group.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_interm_group.c
//
// This example shows how to create intermediate groups with a single call to
// H5Gcreate.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>

using namespace hdf5;

static const char *const H5FILE_NAME = "interm_group.h5";

int main() {
  {
    // Create a new file using default properties and the group "/G1".
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);
    file.root().create_group("G1");
  }

  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadWrite);
  node::Group root = file.root();

  // Check if group /G1 exists in the file.
  if (root.exists("G1"))
    std::cout << "Group /G1 exists in the file" << std::endl;

  // Check that group G2/G3 exists in /G1 and if not create it using
  // intermediate group creation property.
  node::Group g1 = root.get_group("/G1");
  if (!g1.exists("G2")) {
    property::LinkCreationList grp_crt_plist;
    grp_crt_plist.enable_intermediate_group_creation();
    node::Group g3(g1, Path("G2/G3"), grp_crt_plist);
  }

  // Print the number of members and the names of the objects in /G1/G2.
  if (g1.exists("G2")) {
    node::Group g2 = root.get_group("/G1/G2");
    std::cout << "Group /G1/G2 has " << g2.links.size() << " member(s)"
              << std::endl;
    for (const node::Link &link : g2.links)
      std::cout << "Object's name is " << link.path().name() << std::endl;
  }

  return 0;
}
