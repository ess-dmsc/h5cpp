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
// h5cpp version of the HDF Group example h5ex_d_chunk.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_chunk.c
//
// This example shows how to create a chunked dataset.  The program first
// writes integers in a hyperslab selection to a chunked dataset with
// dataspace dimensions of DIM0xDIM1 and chunk size of CHUNK0xCHUNK1, then
// closes the file.  Next, it reopens the file, reads back the data, and
// outputs it to the screen.  Finally it reads the data again using a
// different hyperslab selection, and outputs the result to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_chunk.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 6;
static const size_t DIM1 = 8;
static const size_t CHUNK0 = 4;
static const size_t CHUNK1 = 4;

int main() {
  // Initialize data to "1", to make it easier to see the selections.
  h5ex::Matrix<int> wdata(DIM0 * DIM1, 1);

  // Print the data to the screen.
  std::cout << "Original Data:" << std::endl;
  h5ex::print(wdata, DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataspace.
    dataspace::Simple space({DIM0, DIM1});

    // Create the dataset creation property list, and set the chunk size.
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({CHUNK0, CHUNK1});

    // Create the chunked dataset.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       space, property::LinkCreationList(), dcpl);

    // Define and select the first part of the hyperslab selection:
    // 2x3 blocks of 2x2 elements with the stride 3x3.  Then subtract
    // a second selection of blocks of 1x1 elements from the first one.
    // The hyperslab arguments are: start, block, count, stride.
    auto selection = dataspace::Hyperslab({0, 0}, {2, 2}, {2, 3}, {3, 3}) -
                     dataspace::Hyperslab({0, 0}, {1, 1}, {2, 3}, {3, 3});
    dataspace::Dataspace selected = space || selection;

    // Write the data to the dataset: the selection is applied to the
    // data in memory and to the dataset in the file.
    dset.write(wdata, datatype::create<int>(), selected, selected);
  }

  // Open the file and the dataset using the default properties.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Retrieve the dataset creation property list, and print the storage
  // layout.
  property::DatasetCreationList dcpl = dset.creation_list();
  std::cout << std::endl << "Storage layout for " << DATASET << " is: "
            << h5ex::layout_name(dcpl.layout()) << std::endl;

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << std::endl << "Data as written to disk by hyberslabs:"
            << std::endl;
  h5ex::print(rdata, DIM1);

  // Initialize the read array.
  rdata.assign(DIM0 * DIM1, 0);

  // Define and select the hyperslab to use for reading: 2x2 blocks of
  // 2x3 elements with the stride 4x4, starting at (0,1).
  dataspace::Dataspace selected =
      dset.dataspace() || dataspace::Hyperslab({0, 1}, {2, 3}, {2, 2}, {4, 4});

  // Read the data using the previously defined hyperslab.
  dset.read(rdata, datatype::create<int>(), selected, selected);

  // Output the data to the screen.
  std::cout << std::endl << "Data as read from disk by hyperslab:"
            << std::endl;
  h5ex::print(rdata, DIM1);

  return 0;
}
