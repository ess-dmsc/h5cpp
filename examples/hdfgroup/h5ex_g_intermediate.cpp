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
// h5cpp version of the HDF Group example h5ex_g_intermediate.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_intermediate.c
//
// This example shows how to create intermediate groups with a single call to
// create a group.
//
#include "h5ex_utils.hpp"
#include <set>

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_intermediate.h5";

// Print the objects below a group, as H5Ovisit does: every object is
// printed once, also if several links refer to it.
static void visit(const node::Group &group, const std::string &path,
                  std::set<ObjectId> &visited) {
  for (const node::Node &node : group.nodes) {
    if (!visited.insert(node.id()).second)
      continue;
    std::string name = path + node.link().path().name();
    std::cout << "/" << name << "  (" << h5ex::type_name(node.type()) << ")"
              << std::endl;
    if (node.type() == node::NodeType::Group)
      visit(node::Group(node), name + "/", visited);
  }
}

int main() {
  // Create a new file using the default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
  node::Group root = file.root();

  // Create the link creation property list and set it to allow creation
  // of intermediate groups.
  property::LinkCreationList lcpl;
  lcpl.enable_intermediate_group_creation();

  // Create the group /G1/G2/G3.  Note that /G1 and /G1/G2 do not exist yet.
  // This call would cause an error if we did not use the previously
  // created property list.
  node::Group group(root, Path("/G1/G2/G3"), lcpl);

  // Print all the objects in the files to show that intermediate groups
  // have been created.
  std::cout << "Objects in the file:" << std::endl;
  std::cout << "/  (Group)" << std::endl;
  std::set<ObjectId> visited{root.id()};
  visit(root, "", visited);

  return 0;
}
