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
// h5cpp version of the HDF Group example h5ex_d_granularbr.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5FLT/h5ex_d_granularbr.c
//
// This example shows how to write data and read it from a dataset using the
// Granular BitRound quantization filter. Granular BitRound filter is not
// available in HDF5.  The example uses a new feature available in HDF5
// version 1.8.11 to discover, load and register filters at run time.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_granularbr.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 32;
static const size_t DIM1 = 64;
static const size_t CHUNK0 = 4;
static const size_t CHUNK1 = 8;

int main() {
  // The Granular BitRound filter, a filter plugin with the identifier 32023. It
  // is loaded by the HDF5 library from the plugin directory, see
  // HDF5_PLUGIN_PATH.
  filter::ExternalFilter granularbr(32023, {3, 4, 0, 0, 0});

  // Initialize data.
  h5ex::Matrix<float> wdata(DIM0 * DIM1);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < DIM1; j++)
      wdata[i * DIM1 + j] = static_cast<float>(i * j) - static_cast<float>(j);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the dataset creation property list, add the filter.
    property::DatasetCreationList dcpl;
    granularbr(dcpl, filter::Availability::Mandatory);

    // Check that the filter is registered with the library now.  If it is
    // registered, retrieve the filter's configuration.
    if (!filter::is_filter_available(granularbr.id())) {
      std::cout << "H5Zfilter_avail - not found." << std::endl;
      return 1;
    }
    if (granularbr.is_encoding_enabled() && granularbr.is_decoding_enabled())
      std::cout << "Granular BitRound filter is available for quantization and "
                   "decoding."
                << std::endl;

    // Set the chunk size.
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({CHUNK0, CHUNK1});

    // Create the dataset.
    std::cout << "....Create dataset ................" << std::endl;
    node::Dataset dset(file.root(), DATASET, datatype::create<float>(),
                       dataspace::Simple({DIM0, DIM1}),
                       property::LinkCreationList(), dcpl);

    // Write the data to the dataset.
    std::cout << "....Writing Granular BitRound-quantized data ................"
              << std::endl;
    dset.write(wdata);

    // The dataset and the file are closed at the end of their scope.  (The
    // C example also closes the library with H5close(), to show that the
    // filter is loaded again when the data are read.  h5cpp keeps HDF5
    // identifiers of datatypes in static variables, so the library is not
    // closed here.)
  }

  // Now we begin the read section of this example.
  std::cout << "....Close the file and reopen for reading ........"
            << std::endl;
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Retrieve the dataset creation property list and the filter with its
  // parameters and name.
  filter::ExternalFilters filters = dset.filters();
  const filter::ExternalFilter &first = h5ex::first_filter(filters);
  std::cout << "Filter info is available from the dataset creation property"
            << std::endl;
  std::cout << "   Filter identifier is ";
  if (first.id() == 32023) {
    // The C example reads 5 parameters.
    std::vector<unsigned int> values = h5ex::cd_values(first, 5);
    std::cout << first.id() << std::endl;
    std::cout << "   Number of parameters is " << first.cd_values().size()
              << " with the values " << values[0] << ", " << values[1]
              << ", " << values[2] << ", " << values[3] << ", " << values[4]
              << std::endl;
    std::cout << "   To find more about the filter check "
              << first.name() << std::endl;
  } else {
    std::cout << "Not expected filter" << std::endl;
  }

  // Read the data using the default properties.
  std::cout << "....Reading Granular BitRound-quantized data ................"
            << std::endl;
  h5ex::Matrix<float> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Find the maximum value in the dataset, to verify that it was read
  // correctly.
  float max = *std::max_element(rdata.begin(), rdata.end());
  std::cout << "Maximum value in " << DATASET << " is " << max << std::endl;

  // Check that the filter is registered with the library now.
  if (filter::is_filter_available(granularbr.id()))
    std::cout
        << "Granular BitRound filter is available now since H5Dread triggered "
           "loading of the filter."
        << std::endl;

  return 0;
}
