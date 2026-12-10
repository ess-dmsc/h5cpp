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
// h5cpp version of the HDF Group example h5ex_g_corder.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_corder.c
//
// This example shows how to track links in a group by creation order.  The
// program creates a series of groups, then reads back their names: first in
// alphabetical order, then in creation order.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_corder.h5";

// Print the names of the links of a group with their indices.
static void print_links(const node::Group &group) {
  size_t index = 0;
  for (const node::Link &link : group.links)
    std::cout << "Index " << index++ << ": " << link.path().name()
              << std::endl;
}

int main() {
  // Create a new file using the default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

  // Create the group creation property list, and enable link creation
  // order tracking.  Attempting to track by creation order in a group that
  // does not have this property set will result in an error.
  property::GroupCreationList gcpl;
  gcpl.link_creation_order(
      property::CreationOrder().enable_tracked().enable_indexed());

  // Create the primary group using the group creation property list.
  node::Group group(file.root(), "index_group", property::LinkCreationList(),
                    gcpl);

  // Create subgroups in the primary group.  These will be tracked by
  // creation order.  Note that these groups do not have to have the
  // creation order tracking property set.
  for (const std::string name : {"H", "D", "F", "5"})
    group.create_group(name);

  // Traverse links in the primary group using alphabetical indices
  // (IterationIndex::Name).
  std::cout << "Traversing group using alphabetical indices:" << std::endl
            << std::endl;
  group.iterator_config().index(IterationIndex::Name);
  group.iterator_config().order(IterationOrder::Increasing);
  print_links(group);

  // Traverse links in the primary group by creation order
  // (IterationIndex::CreationOrder).
  std::cout << std::endl
            << "Traversing group using creation order indices:" << std::endl
            << std::endl;
  group.iterator_config().index(IterationIndex::CreationOrder);
  print_links(group);

  return 0;
}
