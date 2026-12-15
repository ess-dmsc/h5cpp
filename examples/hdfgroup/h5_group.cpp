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
// h5cpp version of the HDF Group example h5_group.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_group.c
//
// This example creates a group in the file and a dataset in the group.  A
// hard link to the group object is created and the dataset is accessed under
// different names.  The iterator function is used to find the object names
// in the root group.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>

using namespace hdf5;

static const char *const H5FILE_NAME = "group.h5";

// Print the names of the links of the root group.
static void file_info(const node::Group &group) {
  for (const node::Link &link : group.links)
    std::cout << std::endl << "Name : " << link.path().name() << std::endl;
}

// Print information about the datasets of a group.
static void group_info(const node::Group &group) {
  for (const node::Node &node : group.nodes) {
    node::Dataset dataset(node);
    std::cout << std::endl << "Name : " << node.link().path().name()
              << std::endl;
    property::DatasetCreationList pid = dataset.creation_list();
    if (pid.layout() == property::DatasetLayout::Chunked) {
      Dimensions chunk_dims_out = pid.chunk();
      std::cout << "chunk rank " << chunk_dims_out.size() << ", dimensions "
                << chunk_dims_out[0] << " x " << chunk_dims_out[1]
                << std::endl;
    } else {
      datatype::Class t_class = dataset.datatype().get_class();
      if (t_class == datatype::Class::Integer)
        std::cout << " Datatype is 'H5T_NATIVE_INTEGER'." << std::endl;
      if (t_class == datatype::Class::Float)
        std::cout << " Datatype is 'H5T_NATIVE_FLOAT'." << std::endl;
      // puts() of the C example adds a line break
      std::cout << std::endl;
    }
  }
}

int main() {
  {
    // Create a file.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);
    node::Group root = file.root();

    // Create a group in the file.
    node::Group grp = root.create_group("Data");

    // Create dataset "Compressed Data" in the group using absolute name.
    // Dataset creation property list is modified to use GZIP compression
    // with the compression effort set to 6.
    property::DatasetCreationList plist;
    plist.layout(property::DatasetLayout::Chunked);
    plist.chunk({20, 20});
    filter::Deflate(6)(plist);
    node::Dataset(root, Path("/Data/Compressed_Data"), datatype::create<int>(),
                  dataspace::Simple({1000, 20}), property::LinkCreationList(),
                  plist);

    // Create the dataset "Float_Data" with the default properties.
    node::Dataset(root, Path("/Data/Float_Data"), datatype::create<float>(),
                  dataspace::Simple({500, 20}));
  }

  // Now reopen the file and group in the file.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadWrite);
  node::Group root = file.root();
  node::Group grp = root.get_group("Data");

  // Access "Compressed_Data" dataset in the group.
  node::Dataset dataset = grp.get_dataset("Compressed_Data");
  std::cout << "\"/Data/Compressed_Data\" dataset is open " << std::endl;

  // Create hard link to the Data group.
  node::hard_link(grp, root, Path("Data_new"));

  // We can access "Compressed_Data" dataset using created hard link
  // "Data_new".
  dataset = root.get_dataset("/Data_new/Compressed_Data");
  std::cout << "\"/Data_new/Compressed_Data\" dataset is open " << std::endl;

  // Use iterator to see the names of the objects in the root group.
  file_info(root);

  // Unlink name "Data" and use iterator to see the names of the objects in
  // the file root directory.
  root.remove("Data");
  std::cout << "\"Data\" is unlinked " << std::endl;
  file_info(root);

  // Use iterator to see the names of the objects in the group /Data_new.
  group_info(root.get_group("/Data_new"));

  return 0;
}
