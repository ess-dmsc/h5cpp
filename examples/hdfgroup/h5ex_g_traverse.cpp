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
// h5cpp version of the HDF Group example h5ex_g_traverse.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_traverse.c
//
// This example shows a way to recursively traverse the file using iteration
// over the links of the groups.  The method shown here guarantees that the
// recursion will not enter an infinite loop, but does not prevent objects
// from being visited more than once.  It reads the file h5ex_g_traverse.h5
// of the HDF Group examples.
//
#include "h5ex_utils.hpp"
#include <algorithm>

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_traverse.h5";

// Print the objects of a group and recurse into its subgroups.  The
// identifiers of the group and of its parents are passed in "parents".
// ObjectId is unique for an object, i.e. it does not depend on the link
// which was used to open the object.
static void traverse(const node::Group &group,
                     std::vector<ObjectId> &parents) {
  // Number of whitespaces to prepend to the output.
  std::string indent(2 * parents.size(), ' ');

  for (const node::Node &node : group.nodes) {
    std::string name = node.link().path().name();
    std::cout << indent;
    if (node.type() == node::NodeType::Group) {
      std::cout << "Group: " << name << " {" << std::endl;

      // Check the group against the groups which are being traversed.  If
      // it is one of them, a loop is found and the group is not entered.
      if (std::find(parents.begin(), parents.end(), node.id()) !=
          parents.end()) {
        std::cout << indent << "  Warning: Loop detected!" << std::endl;
      } else {
        // Traverse the subgroup with its identifier added to the parents.
        parents.push_back(node.id());
        traverse(node::Group(node), parents);
        parents.pop_back();
      }
      std::cout << indent << "}" << std::endl;
    } else {
      std::cout << h5ex::type_name(node.type()) << ": " << name << std::endl;
    }
  }
}

int main() {
  // Open file and initialize the list of parents with the root group.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Group root = file.root();
  std::vector<ObjectId> parents{root.id()};

  // Print the root group and formatting, begin iteration.
  std::cout << "/ {" << std::endl;
  traverse(root, parents);
  std::cout << "}" << std::endl;

  return 0;
}
