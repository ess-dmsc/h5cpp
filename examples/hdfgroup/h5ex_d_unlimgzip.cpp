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
// h5cpp version of the HDF Group example h5ex_d_unlimgzip.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_unlimgzip.c
//
// This example shows how to create and extend an unlimited dataset with gzip
// compression.  The program first writes integers to a gzip compressed
// dataset with dataspace dimensions of DIM0xDIM1, then closes the file.
// Next, it reopens the file, reads back the data, outputs it to the screen,
// extends the dataset, and writes new data to the extended portions of the
// dataset. Finally it reopens the file again, reads back the data, and
// outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_unlimgzip.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;
static const size_t EDIM0 = 6;
static const size_t EDIM1 = 10;
static const size_t CHUNK0 = 4;
static const size_t CHUNK1 = 4;

int main() {
  // The gzip filter with the compression level 9.
  filter::Deflate deflate(9);

  // Check if gzip compression is available and can be used for both
  // compression and decompression.  Normally we do not perform error
  // checking in these examples for the sake of clarity, but in this case we
  // will make an exception because this filter is an optional part of the
  // hdf5 library.
  if (!h5ex::filter_usable(deflate, "gzip"))
    return 1;

  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataspace with unlimited dimensions.
    dataspace::Simple space({DIM0, DIM1}, {dataspace::Simple::unlimited,
                                           dataspace::Simple::unlimited});

    // Create the dataset creation property list, add the gzip
    // compression filter and set the chunk size.
    property::DatasetCreationList dcpl;
    deflate(dcpl);
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({CHUNK0, CHUNK1});

    // Create the unlimited dataset.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       space, property::LinkCreationList(), dcpl);

    // Write the data to the dataset.
    dset.write(wdata);
  }

  // In this next section we read back the data, extend the dataset, and
  // write new data to the extended portions of the dataset.
  {
    // Open the file and the dataset using the default properties.
    file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);
    node::Dataset dset = file.root().get_dataset(DATASET);

    // Get the dataspace and allocate memory for the read buffer.
    Dimensions dims = dataspace::Simple(dset.dataspace()).current_dimensions();
    h5ex::Matrix<int> rdata(dims[0] * dims[1]);

    // Read the data using the default properties.
    dset.read(rdata);

    // Output the data to the screen.
    std::cout << "Dataset before extension:" << std::endl;
    h5ex::print(rdata, dims[1]);

    // Extend the dataset.
    dset.extent({EDIM0, EDIM1});

    // Initialize data for writing to the extended dataset.
    h5ex::Matrix<int> wdata2(EDIM0 * EDIM1);
    for (size_t i = 0; i < EDIM0; i++)
      for (size_t j = 0; j < EDIM1; j++)
        wdata2[i * EDIM1 + j] = static_cast<int>(j);

    // Select the entire dataspace and subtract a hyperslab reflecting
    // the original dimensions from the selection.  The selection now
    // contains only the newly extended portions of the dataset.
    dataspace::Simple space = dset.dataspace();
    space.selection.all();
    space.selection(dataspace::SelectionOperation::NotB,
                    dataspace::Hyperslab({0, 0}, dims));

    // Write the data to the selected portion of the dataset.
    dset.write(wdata2, datatype::create<int>(), space, space);
  }

  // Now we simply read back the data and output it to the screen.

  // Open the file and the dataset using the default properties.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Retrieve the dataset creation property list, and retrieve and print
  // the filter type.  Here we only retrieve the first filter because we
  // know that we only added one filter.
  std::cout << std::endl << "Filter type is: "
            << h5ex::filter_name(h5ex::first_filter(dset.filters()).id()) << std::endl;

  // Get the dataspace and allocate memory for the read buffer as before.
  Dimensions dims = dataspace::Simple(dset.dataspace()).current_dimensions();
  h5ex::Matrix<int> rdata(dims[0] * dims[1]);

  // Read the data using the default properties.
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << "Dataset after extension:" << std::endl;
  h5ex::print(rdata, dims[1]);

  return 0;
}
