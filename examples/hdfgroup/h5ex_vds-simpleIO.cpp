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
// h5cpp version of the HDF Group example h5ex_vds-simpleIO.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-simpleIO.c
//
// This example illustrates the concept of virtual dataset I/O.  The program
// creates a 2-dim source dataset and writes data to it.  Then it creates a
// 2-dim virtual dataset that has the same dimension sizes and maps all
// elements of the virtual dataset to all elements of the source dataset.
// Then the VDS is read back.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_vds-simpleIO.h5";
static const char *const DATASET = "VDS";
static const size_t DIM1 = 6;
static const size_t DIM0 = 4;
static const char *const SRC_FILE = "as.h5";
static const char *const SRC_DATASET = "/A";

int main() {
  // Initialize data.
  h5ex::Matrix<int> wdata(DIM0 * DIM1);
  for (size_t i = 0; i < DIM0; i++)
    for (size_t j = 0; j < DIM1; j++)
      wdata[i * DIM1 + j] = static_cast<int>(i) + 1;

  {
    // Create the source file and the dataset.  Write data to the source
    // dataset and close all resources.
    file::File file = file::create(SRC_FILE, file::AccessFlags::Truncate);
    node::Dataset dset(file.root(), SRC_DATASET,
                       datatype::create<std::int32_t>(),
                       dataspace::Simple({DIM0, DIM1}));
    dset.write(wdata);
  }

  {
    // Create the file in which the virtual dataset will be stored.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the VDS dataspace.
    dataspace::Simple vspace({DIM0, DIM1});

    // Build the mapping: all the elements of the virtual dataset are
    // mapped to all the elements of the source dataset.
    dataspace::Simple src_space({DIM0, DIM1});
    property::VirtualDataMaps maps{property::VirtualDataMap(
        dataspace::View(vspace), SRC_FILE, SRC_DATASET,
        dataspace::View(src_space))};

    // Create the virtual dataset.
    node::VirtualDataset dset(file.root(), DATASET,
                              datatype::create<std::int32_t>(), vspace, maps);
  }

  // Now we begin the read section of this example.

  // Open the file and the virtual dataset.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);

  // Get the creation property list and the mapping properties.
  property::DatasetCreationList dcpl = dset.creation_list();
  property::VirtualDataMaps maps = dcpl.virtual_maps();

  // Make sure that this is a virtual dataset and print the number of
  // mappings.
  h5ex::print_layout(dcpl, maps.size());

  // Get the mapping parameters for each mapping.
  for (size_t i = 0; i < maps.size(); i++) {
    std::cout << " Mapping " << i << " " << std::endl;

    // Make sure it is an "all" selection in the virtual dataset.
    std::cout << "         Selection in the virtual dataset ";
    if (h5ex::is_all(maps[i].target_view()))
      std::cout << "Selection is H5S_ALL " << std::endl;

    // Print the source filename and the source dataset name.
    h5ex::print_source(maps[i]);

    // Make sure it is an "all" selection in the source dataset.
    std::cout << "         Selection in the source dataset ";
    if (h5ex::is_all(maps[i].source_view()))
      std::cout << "Selection is H5S_ALL " << std::endl;
  }

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << " VDS Data:" << std::endl;
  h5ex::print(rdata, DIM1);

  return 0;
}
