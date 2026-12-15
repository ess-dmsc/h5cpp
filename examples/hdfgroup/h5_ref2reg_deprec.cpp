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
// h5cpp version of the HDF Group example h5_ref2reg_deprec.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_ref2reg_deprec.c
//
// This program shows how to create, store and dereference references to
// dataset regions.  It creates a dataset with integers and stores
// references to a hyperslab and to a point selection of it in a second
// dataset.  The program reopens the file, dereferences the references and
// reads the selected elements.
//
// The C example uses the deprecated reference API of HDF5
// (hdset_reg_ref_t), which h5cpp wraps with node::RegionReference.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>
#include <string>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "REF_REG.h5";
static const char *const DSETNAMEV = "MATRIX";
static const char *const DSETNAMER = "REGION_REFERENCES";
static const size_t DIM0 = 2;
static const size_t DIM1 = 9;

// Print the 2 x 9 data as the C example does.
static void print(const std::vector<int> &data) {
  for (size_t i = 0; i < DIM0; i++) {
    std::cout << std::endl;
    for (size_t j = 0; j < DIM1; j++)
      std::cout << data[i * DIM1 + j] << " ";
  }
  std::cout << std::endl;
}

int main() {
  {
    // Create file with default file access and file creation properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
    node::Group root = file.root();

    // Create integer dataset.
    node::Dataset dsetv(root, DSETNAMEV, datatype::create<int>(),
                        dataspace::Simple({DIM0, DIM1}));

    // Write data to the dataset.
    std::vector<int> data{1, 1, 2, 3, 3, 4, 5, 5, 6,
                          1, 2, 2, 3, 4, 4, 5, 6, 6};
    dsetv.write(data);

    // Dataset with references.
    node::Dataset dsetr(root, DSETNAMER,
                        datatype::create<node::RegionReference>(),
                        dataspace::Simple({2}));

    // Create a reference to the hyperslab with the offset {0, 3} and the
    // count {2, 3}.
    // Create a reference to elements selection.  The C example passes the
    // array {{0, 0, 1}, {6, 0, 8}} as the list of 3 coordinates, i.e. the
    // points (0, 0), (1, 6) and (0, 8).
    std::vector<node::RegionReference> ref{
        node::RegionReference(dsetv,
                              dataspace::Hyperslab({0, 3}, {2, 3}, {1, 1})),
        node::RegionReference(dsetv,
                              dataspace::Points({{0, 0}, {1, 6}, {0, 8}}))};

    // Write dataset with the references.
    dsetr.write(ref);
  }

  // Reopen the file to read selections back.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);

  // Reopen the dataset with object references and read references to the
  // buffer.
  node::Dataset dsetr = file.root().get_dataset(DSETNAMER);
  std::vector<node::RegionReference> ref_out(2);
  dsetr.read(ref_out);

  // Dereference the first reference.
  node::Dataset dsetv = ref_out[0].dereference(dsetr);

  // Get name of the dataset the first region reference points to from the
  // reference (H5Rget_name in the C example).
  std::string name1 = static_cast<std::string>(ref_out[0].path(dsetr));
  std::cout << " Dataset's name (returned by H5Rget_name) the reference "
               "points to is "
            << name1 << ", name length is " << name1.size() << std::endl;

  // Get name of the dataset the first region reference points to from the
  // dereferenced dataset (H5Iget_name in the C example).
  std::string name2 = static_cast<std::string>(dsetv.link().path());
  std::cout << " Dataset's name (returned by H5Iget_name) the reference "
               "points to is "
            << name2 << ", name length is " << name2.size() << std::endl;

  // Read and display hyperslab selection from the dataset.  The memory
  // dataspace is the dataspace of the dataset with the same selection, so
  // the elements are stored at their positions in the matrix.
  dataspace::Dataspace space = ref_out[0].selection(dsetr);
  std::vector<int> data_out(DIM0 * DIM1, 0);
  dsetv.read(data_out, datatype::create<int>(), space, space);
  std::cout << "Selected hyperslab: ";
  print(data_out);

  // Initialize data_out array again to get point selection.
  data_out.assign(DIM0 * DIM1, 0);

  // Dereference the second reference.
  dsetv = ref_out[1].dereference(dsetr);
  space = ref_out[1].selection(dsetv);

  // Read selected data from the dataset.
  dsetv.read(data_out, datatype::create<int>(), space, space);
  std::cout << "Selected points: ";
  print(data_out);

  return 0;
}
