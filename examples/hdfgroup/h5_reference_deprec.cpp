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
// Created on: Dec 14, 2026
//
// h5cpp version of the HDF Group example h5_reference_deprec.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_reference_deprec.c
//
// This program illustrates how references to objects can be used.  Program
// creates a dataset and a group in a file.  It also creates second dataset,
// and references to the first dataset and the group are stored in it.
// Program reopens the file and reads dataset with the references.
// References are used to open the objects.  Information about the objects
// is displayed.
//
// The C example uses the deprecated reference API of HDF5 (hobj_ref_t),
// which h5cpp wraps with node::ObjectReference.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "refere.h5";

int main() {
  {
    // Create a file using default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
    node::Group root = file.root();

    // Create group "A" in the file.
    node::Group group_a = root.create_group("A");

    // Create dataset "B" in the file.
    node::Dataset dataset_b(root, "B", datatype::create<float>(),
                            dataspace::Simple({2, 6}));

    // Create dataset "R" to store references to the objects "A" and "B".
    node::Dataset dataset_r(root, "R",
                            datatype::create<node::ObjectReference>(),
                            dataspace::Simple({2}));

    // Create references to the group "A" and dataset "B" and store them in
    // the write buffer.
    std::vector<node::ObjectReference> wbuf{node::ObjectReference(group_a),
                                            node::ObjectReference(dataset_b)};

    // Write dataset R using default transfer properties.
    dataset_r.write(wbuf);
  }

  // Reopen the file.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);

  // Open and read dataset "R".
  node::Dataset dataset_r = file.root().get_dataset("R");
  std::vector<node::ObjectReference> rbuf(2);
  dataset_r.read(rbuf);

  // Find the type of referenced objects.
  if (rbuf[0].type(dataset_r) == node::NodeType::Group)
    std::cout << "First dereferenced object is a group. " << std::endl;
  if (rbuf[1].type(dataset_r) == node::NodeType::Dataset)
    std::cout << "Second dereferenced object is a dataset. " << std::endl;

  // Get datatype of the dataset "B".
  node::Dataset dataset_b = rbuf[1].dereference(dataset_r);
  if (dataset_b.datatype() == datatype::create<float>())
    std::cout << "Datatype of the dataset is H5T_NATIVE_FLOAT." << std::endl;
  std::cout << std::endl;

  return 0;
}
