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
// h5cpp version of the HDF Group example h5ex_g_phase.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_phase.c
//
// This example shows how to set the conditions for conversion between
// compact and dense (indexed) groups.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_g_phase.h5";
static const unsigned MAX_GROUPS = 7;
static const unsigned MAX_COMPACT = 5;
static const unsigned MIN_DENSE = 3;

// Obtain the group info and print the number of links and the group
// storage type.
static void print_storage(const node::Group &group) {
  size_t nlinks = group.links.size();
  std::cout << nlinks << " Group" << (nlinks == 1 ? " " : "s")
            << ": Storage type is " << h5ex::storage_type_name(group)
            << std::endl;
}

int main() {
  // Set the file access property list to allow the latest file format.
  // This will allow the library to create new format groups.
  property::FileAccessList fapl;
  fapl.library_version_bounds(property::LibVersion::Latest,
                              property::LibVersion::Latest);

  // Create the group creation property list and set the phase change
  // conditions.  In this example we lowered the conversion threshold to
  // simplify the output, though this may not be optimal.
  property::GroupCreationList gcpl;
  gcpl.link_storage_thresholds(MAX_COMPACT, MIN_DENSE);

  // Create a new file using the file access property list.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate,
                                 property::FileCreationList(), fapl);

  // Create the primary group.
  node::Group group(file.root(), "G0", property::LinkCreationList(), gcpl);

  // Add subgroups to "group" one at a time, print the storage type for
  // "group" after each subgroup is created.
  for (unsigned i = 1; i <= MAX_GROUPS; i++) {
    // Define the subgroup name and create the subgroup.
    group.create_group("G" + std::to_string(i));

    // Obtain the group info and print the group storage type.
    print_storage(group);
  }

  std::cout << std::endl;

  // Delete subgroups one at a time, print the storage type for "group"
  // after each subgroup is deleted.
  for (unsigned i = MAX_GROUPS; i >= 1; i--) {
    // Define the subgroup name and delete the subgroup.
    group.remove("G" + std::to_string(i));

    // Obtain the group info and print the group storage type.
    print_storage(group);
  }

  return 0;
}
