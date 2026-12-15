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
// h5cpp version of the HDF Group example h5ex_d_fillval.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_fillval.c
//
// This example shows how to set the fill value for a dataset.  The program
// first sets the fill value to FILLVAL, creates a dataset with dimensions of
// DIM0xDIM1, reads from the uninitialized dataset, and outputs the contents
// to the screen.  Next, it writes integers to the dataset, reads the data
// back, and outputs it to the screen.  Finally it extends the dataset, reads
// from it, and outputs the result to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_fillval.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;
static const size_t EDIM0 = 6;
static const size_t EDIM1 = 10;
static const size_t CHUNK0 = 4;
static const size_t CHUNK1 = 4;
static const int FILLVAL = 99;

int main() {
  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  // Create a new file using the default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

  // Create dataspace with unlimited dimensions.
  dataspace::Simple space({DIM0, DIM1}, {dataspace::Simple::unlimited,
                                         dataspace::Simple::unlimited});

  // Create the dataset creation property list, and set the chunk size.
  property::DatasetCreationList dcpl;
  dcpl.layout(property::DatasetLayout::Chunked);
  dcpl.chunk({CHUNK0, CHUNK1});

  // Set the fill value for the dataset.
  dcpl.fill_value(FILLVAL);

  // Set the allocation time to "early".  This way we can be sure that
  // reading from the dataset immediately after creation will return the
  // fill value.
  dcpl.allocation_time(property::DatasetAllocTime::Early);

  // Create the dataset using the dataset creation property list.
  node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                     space, property::LinkCreationList(), dcpl);

  // Read values from the dataset, which has not been written to yet.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << "Dataset before being written to:" << std::endl;
  h5ex::print(rdata, DIM1);

  // Write the data to the dataset.
  dset.write(wdata);

  // Read the data back.
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << std::endl << "Dataset after being written to:" << std::endl;
  h5ex::print(rdata, DIM1);

  // Extend the dataset.
  dset.extent({EDIM0, EDIM1});

  // Read from the extended dataset.
  h5ex::Matrix<int> rdata2(EDIM0 * EDIM1);
  dset.read(rdata2);

  // Output the data to the screen.
  std::cout << std::endl << "Dataset after extension:" << std::endl;
  h5ex::print(rdata2, EDIM1);

  return 0;
}
