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
// h5cpp version of the HDF Group example h5ex_t_objref.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_objref.c
//
// This example shows how to read and write object references to a dataset.
// The program first creates objects in the file and writes references to
// those objects to a dataset with a dataspace of DIM0, then closes the file.
// Next, it reopens the file, dereferences the references, and outputs the
// names of their targets to the screen.
//
// h5cpp writes the references with the datatype H5T_STD_REF_OBJ, as the C
// example does with the HDF5 1.10 API.  With the HDF5 1.12 API the C example
// writes them with H5T_STD_REF.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_objref.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 2;

int main() {
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
    node::Group root = file.root();

    // Create a dataset with a null dataspace.
    node::Dataset ds2(root, "DS2", datatype::create<std::int32_t>(),
                      h5ex::null_dataspace());

    // Create a group.
    node::Group g1 = root.create_group("G1");

    // Create references to the previously created objects.
    std::vector<node::ObjectReference> wdata{node::ObjectReference(g1),
                                             node::ObjectReference(ds2)};

    // Create the dataset and write the object references to it.  The
    // datatype of the references is given by their datatype trait.
    node::Dataset dset(root, DATASET,
                       datatype::create<node::ObjectReference>(),
                       dataspace::Simple({DIM0}));
    dset.write(wdata);
  }

  // Now we begin the read section of this example.  Here we assume the
  // dataset has the same name and rank, but can have any size.

  // Open file and dataset.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Get dataspace and allocate memory for read buffer.
  dataspace::Simple space = dset.dataspace();
  std::vector<node::ObjectReference> rdata(space.current_dimensions()[0]);

  // Read the data.
  dset.read(rdata);

  // Output the data to the screen.
  for (size_t i = 0; i < rdata.size(); i++) {
    std::cout << DATASET << "[" << i << "]:" << std::endl << "  ->";

    // Get the type and the name of the referenced object.  The dataset,
    // which stores the references, gives the file of the objects.
    std::cout << h5ex::type_name(rdata[i].type(dset)) << ": "
              << rdata[i].path(dset) << std::endl;
  }

  return 0;
}
