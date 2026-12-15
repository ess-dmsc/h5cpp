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
// h5cpp version of the HDF Group example h5ex_g_compact.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5G/h5ex_g_compact.c
//
// This example shows how to create "compact-or-indexed" format groups, new
// to 1.8.  This example also illustrates the space savings of compact groups
// by creating 2 files which are identical except for the group format, and
// displaying the file size of each.  Both files have one empty group in the
// root group.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME1 = "h5ex_g_compact1.h5";
static const char *const FILENAME2 = "h5ex_g_compact2.h5";
static const char *const GROUP = "G1";

// Create a file with a group and print the storage type of the group
// and the size of the file.
static void create(const std::string &filename,
                   const property::FileAccessList &fapl) {
  // Create the file with the file access property list.
  file::File file = file::create(filename, file::AccessFlags::Truncate,
                                 property::FileCreationList(), fapl);

  // Create a group in the file.
  node::Group group = file.root().create_group(GROUP);

  // Obtain the group info and print the group storage type.
  std::cout << "Group storage type for " << filename << " is: "
            << h5ex::storage_type_name(group) << std::endl;

  // Close and re-open the file.  Needed to get the correct file size.
  group.close();
  file.close();
  file = file::open(filename, file::AccessFlags::ReadOnly, fapl);

  // Obtain and print the file size.
  std::cout << "File size for " << filename << " is: " << file.size()
            << " bytes" << std::endl << std::endl;
}

int main() {
  // Create file 1.  This file will use original format groups.  (With
  // HDF5 2.x the default file format allows compact groups, so file 1 also
  // gets a compact group, as in the C example.)
  create(FILENAME1, property::FileAccessList());

  // Set the file access property list to allow the latest file format.
  // This will allow the library to create new compact format groups.
  property::FileAccessList fapl;
  fapl.library_version_bounds(property::LibVersion::Latest,
                              property::LibVersion::Latest);

  // Create file 2 using the new file access property list.
  create(FILENAME2, fapl);

  return 0;
}
