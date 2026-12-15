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
// h5cpp version of the HDF Group example h5ex_vds-eiger.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-eiger.c
//
// This example illustrates the concept of the virtual dataset.  Eiger use
// case.  Every 5 frames 10x10 are in the source dataset "/A" in file with
// the name f-<#>.h5.  The virtual dataset is unlimited in the first
// dimension and maps its blocks of 5 frames to the files with printf-style
// names.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_vds-eiger.h5";
static const char *const DATASET = "VDS-Eiger";
static const size_t VDSDIM0 = 5;
static const size_t VDSDIM1 = 10;
static const size_t VDSDIM2 = 10;
static const size_t DIM0 = 5;
static const size_t DIM1 = 10;
static const size_t DIM2 = 10;

int main() {
  {
    // Create the file in which the virtual dataset will be stored.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the VDS dataspace, unlimited in the first dimension.
    dataspace::Simple vspace({VDSDIM0, VDSDIM1, VDSDIM2},
                             {dataspace::Simple::unlimited, VDSDIM1,
                              VDSDIM1});

    // Create the dataspace of the source datasets.
    dataspace::Simple src_space({DIM0, DIM1, DIM2});

    // Select an unlimited number of blocks of DIM0xDIM1xDIM2 elements in
    // the virtual dataset, one after another in the first dimension.  The
    // hyperslab arguments are: start, block, count, stride.
    dataspace::Hyperslab frames({0, 0, 0}, {DIM0, DIM1, DIM2},
                                {dataspace::Simple::unlimited, 1, 1},
                                {DIM0, 1, 1});

    // Build the mapping: "%b" in the name of the source file is replaced
    // by the number of the block.
    property::VirtualDataMaps maps{property::VirtualDataMap(
        dataspace::View(vspace, frames), "f-%b.h5", "/A",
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

    // Print the hyperslab of the selection in the virtual dataset.
    std::cout << "         Selection in the virtual dataset " << std::endl;
    h5ex::print_hyperslab(maps[i].target_view());

    // Print the source filename and the source dataset name.
    h5ex::print_source(maps[i]);

    // Make sure it is an "all" selection in the source dataset.
    std::cout << "         Selection in the source dataset ";
    if (h5ex::is_all(maps[i].source_view()))
      std::cout << "H5S_ALL " << std::endl;
  }

  // Read the data using the default properties.  The source files do not
  // exist, so the virtual dataset has no frames in its unlimited dimension
  // and the buffer keeps its zeros.  (The C example reads with H5S_ALL,
  // i.e. it reads no elements either.)
  std::vector<int> rdata(VDSDIM0 * VDSDIM1 * VDSDIM2, 0);
  Dimensions dims = dataspace::Simple(dset.dataspace()).current_dimensions();
  if (dims[0] > 0) {
    std::vector<int> frames(dims[0] * dims[1] * dims[2]);
    dset.read(frames);
    std::copy_n(frames.begin(), std::min(frames.size(), rdata.size()),
                rdata.begin());
  }

  // Output the data to the screen.
  std::cout << " VDS Data:" << std::endl;
  h5ex::print3d(rdata, VDSDIM0, VDSDIM1, VDSDIM1, VDSDIM1, VDSDIM2);

  return 0;
}
