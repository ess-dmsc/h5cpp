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
// h5cpp version of the HDF Group example h5_chunk_read.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_chunk_read.c
//
// This example shows how to read data from a chunked dataset.  We will read
// from the file created by h5_extend_write.c.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDSextendible.h5";
static const char *const DATASETNAME = "ExtendibleArray";

int main() {
  // Open the file and the dataset.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset(DATASETNAME);

  // Get the dataset rank and dimension.
  dataspace::Simple filespace = dataset.dataspace();
  Dimensions dims = filespace.current_dimensions();
  std::cout << "dataset rank " << filespace.rank() << ", dimensions "
            << dims[0] << " x " << dims[1] << std::endl;

  // Read the dataset back and display it.
  std::vector<int> data_out(dims[0] * dims[1]);
  dataset.read(data_out);
  std::cout << std::endl << "Dataset: " << std::endl;
  for (size_t j = 0; j < dims[0]; j++) {
    for (size_t i = 0; i < dims[1]; i++)
      std::cout << data_out[j * dims[1] + i] << " ";
    std::cout << std::endl;
  }

  // Read the third column from the dataset: 10x1 elements at the offset
  // 0x2, into a one dimensional memory buffer.
  std::vector<int> column(10);
  dataset.read(column, dataspace::Hyperslab({0, 2}, {10, 1}));
  std::cout << std::endl << "Third column: " << std::endl;
  for (int value : column)
    std::cout << value << " " << std::endl;

  // Get creation properties list and the chunk dimensions.
  property::DatasetCreationList cparms = dataset.creation_list();
  if (cparms.layout() == property::DatasetLayout::Chunked) {
    Dimensions chunk_dims = cparms.chunk();
    std::cout << "chunk rank " << chunk_dims.size() << ", dimensions "
              << chunk_dims[0] << " x " << chunk_dims[1] << std::endl;

    // Read a chunk sized block at the offset 2x0.
    std::vector<int> chunk_out(chunk_dims[0] * chunk_dims[1]);
    dataset.read(chunk_out, dataspace::Hyperslab({2, 0}, chunk_dims));
    std::cout << std::endl << "Chunk: " << std::endl;
    for (size_t j = 0; j < chunk_dims[0]; j++) {
      for (size_t i = 0; i < chunk_dims[1]; i++)
        std::cout << chunk_out[j * chunk_dims[1] + i] << " ";
      std::cout << std::endl;
    }
  }

  return 0;
}
