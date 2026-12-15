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
// h5cpp version of the HDF Group example h5ex_d_shuffle.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_shuffle.c
//
// This example shows how to read and write data to a dataset using the
// shuffle filter with gzip compression.  The program first checks if the
// shuffle and gzip filters are available, then if they are it writes
// integers to a dataset using shuffle+gzip, then closes the file.  Next, it
// reopens the file, reads back the data, and outputs the types of filters
// and the maximum value in the dataset to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_shuffle.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 32;
static const size_t DIM1 = 64;
static const size_t CHUNK0 = 4;
static const size_t CHUNK1 = 8;

int main() {
  // The gzip filter with the compression level 9 and the shuffle filter.
  // The order in which the filters are added to the property list is the
  // order in which they will be invoked when writing data.
  filter::Deflate deflate(9);
  filter::Shuffle shuffle;

  // Check if the filter is available and can be used for both
  // compression and decompression.  Normally we do not perform error
  // checking in these examples for the sake of clarity, but in this case we
  // will make an exception because this filter is an optional part of the
  // hdf5 library.
  if (!h5ex::filter_usable(deflate, "gzip"))
    return 1;
  if (!h5ex::filter_usable(shuffle, "Shuffle"))
    return 1;

  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the dataset creation property list, add the filter
    // and set the chunk size.
    property::DatasetCreationList dcpl;
    shuffle(dcpl);
    deflate(dcpl);
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({CHUNK0, CHUNK1});

    // Create the dataset.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       dataspace::Simple({DIM0, DIM1}),
                       property::LinkCreationList(), dcpl);

    // Write the data to the dataset.
    dset.write(wdata);
  }

  // Open the file and the dataset using the default properties.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Retrieve the dataset creation property list, and retrieve and print
  // the filter types of all the filters.
  filter::ExternalFilters filters = dset.filters();
  for (size_t i = 0; i < filters.size(); i++)
    std::cout << "Filter " << i << ": Type is: "
              << h5ex::filter_name(filters[i].id()) << std::endl;

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Find the maximum value in the dataset, to verify that it was read
  // correctly.
  int max = *std::max_element(rdata.begin(), rdata.end());

  // Print the maximum value.
  std::cout << "Maximum value in " << DATASET << " is: " << max << std::endl;

  return 0;
}
