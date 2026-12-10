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
// h5cpp version of the HDF Group example h5ex_g_visit.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_visit.c
//
// This example shows how to recursively traverse a file.  The program prints
// all of the objects in the file, then prints all of the links in the file.
// It reads the file h5ex_g_visit.h5 of the HDF Group examples.
//
#include "h5ex_utils.hpp"
#include <set>

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_visit.h5";

// Print the objects below a group, as H5Ovisit does: every object is
// printed and entered once, also if several links refer to it.
static void visit_objects(const node::Group &group, const std::string &path,
                          std::set<ObjectId> &visited) {
  for (const node::Node &node : group.nodes) {
    if (!visited.insert(node.id()).second)
      continue;
    std::string name = path + node.link().path().name();
    std::cout << "/" << name << "  (" << h5ex::type_name(node.type()) << ")"
              << std::endl;
    if (node.type() == node::NodeType::Group)
      visit_objects(node::Group(node), name + "/", visited);
  }
}

// Print the links below a group, as H5Lvisit does: every link is printed,
// but a group is entered only once.
static void visit_links(const node::Group &group, const std::string &path,
                        std::set<ObjectId> &visited) {
  for (const node::Link &link : group.links) {
    // Get the object which the link refers to.
    node::Node node = *link;
    std::string name = path + link.path().name();
    std::cout << "/" << name << "  (" << h5ex::type_name(node.type()) << ")"
              << std::endl;
    if (node.type() == node::NodeType::Group &&
        visited.insert(node.id()).second)
      visit_links(node::Group(node), name + "/", visited);
  }
}

int main() {
  // Open file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Group root = file.root();

  // Begin iteration over the objects.
  std::cout << "Objects in the file:" << std::endl;
  std::cout << "/  (Group)" << std::endl;
  std::set<ObjectId> visited{root.id()};
  visit_objects(root, "", visited);

  // Repeat the same process for the links.
  std::cout << std::endl << "Links in the file:" << std::endl;
  visited = {root.id()};
  visit_links(root, "", visited);

  return 0;
}
