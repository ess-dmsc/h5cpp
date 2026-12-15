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
// h5cpp version of the HDF Group example h5ex_d_alloc.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_alloc.c
//
// This example shows how to set the space allocation time for a dataset.
// The program first creates two datasets, one with the default allocation
// time (late) and one with early allocation time, and displays whether each
// has been allocated and their allocation size.  Next, it writes data to the
// datasets, and again displays whether each has been allocated and their
// allocation size.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_alloc.h5";
static const char *const DATASET1 = "DS1";
static const char *const DATASET2 = "DS2";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;

// Retrieve and print the space status and the storage size of a dataset.
static void print_storage(const node::Dataset &dset, const std::string &name) {
  bool allocated = dset.space_status() == node::SpaceStatus::Allocated;
  std::cout << "Space for " << name << " has" << (allocated ? " " : " not ")
            << "been allocated." << std::endl;
  std::cout << "Storage size for " << name << " is: " << dset.storage_size()
            << " bytes." << std::endl;
}

int main() {
  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  // Create a new file using the default properties.
  file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
  node::Group root = file.root();

  // Create dataspace.
  dataspace::Simple space({DIM0, DIM1});

  // Create the dataset creation property list, and set the allocation time
  // to early.
  property::DatasetCreationList dcpl;
  dcpl.allocation_time(property::DatasetAllocTime::Early);

  std::cout << "Creating datasets..." << std::endl;
  std::cout << DATASET1 << " has allocation time H5D_ALLOC_TIME_LATE"
            << std::endl;
  std::cout << DATASET2 << " has allocation time H5D_ALLOC_TIME_EARLY"
            << std::endl << std::endl;

  // Create the dataset using the default dataset creation property list
  // and the one with the early allocation time.
  auto type = datatype::create<std::int32_t>();
  node::Dataset dset1(root, DATASET1, type, space);
  node::Dataset dset2(root, DATASET2, type, space,
                      property::LinkCreationList(), dcpl);

  // Retrieve and print space status and storage size for the datasets.
  print_storage(dset1, DATASET1);
  print_storage(dset2, DATASET2);

  std::cout << std::endl << "Writing data..." << std::endl << std::endl;

  // Write the data to the datasets.
  dset1.write(wdata);
  dset2.write(wdata);

  // Retrieve and print space status and storage size for the datasets.
  print_storage(dset1, DATASET1);
  print_storage(dset2, DATASET2);

  return 0;
}
