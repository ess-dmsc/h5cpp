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
// h5cpp version of the HDF Group example h5ex_vds-percival.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-percival.c
//
// This example illustrates the concept of the virtual dataset.  Percival use
// case.  Every fifth 10x10 plane in VDS is stored in the corresponding 3D
// dataset.  There are 4 source datasets total.  Each of the source datasets
// is populated with the constant value 1, 2, 3, 4 respectively.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_vds-percival.h5";
static const char *const DATASET = "VDS-Percival";
static const size_t VDSDIM0 = 40;
static const size_t VDSDIM1 = 10;
static const size_t VDSDIM2 = 10;
static const size_t DIM0 = 10;
static const size_t DIM1 = 10;
static const size_t DIM2 = 10;
static const size_t PLANE_STRIDE = 4;
static const char *const SRC_FILE[PLANE_STRIDE] = {"ap.h5", "bp.h5", "cp.h5",
                                                   "dp.h5"};
static const char *const SRC_DATASET[PLANE_STRIDE] = {"A", "B", "C", "D"};

int main() {
  // Create the source files and the datasets.  Write the value i + 1 to
  // the i-th dataset.
  for (size_t i = 0; i < PLANE_STRIDE; i++) {
    std::vector<int> wdata(DIM0 * DIM1 * DIM2, static_cast<int>(i) + 1);
    file::File file = file::create(SRC_FILE[i], file::AccessFlags::Truncate);
    node::Dataset dset(file.root(), SRC_DATASET[i],
                       datatype::create<std::int32_t>(),
                       dataspace::Simple({DIM0, DIM1, DIM2}));
    dset.write(wdata);
  }

  {
    // Create the file in which the virtual dataset will be stored.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the VDS dataspace and the dataspace of the source datasets.
    dataspace::Simple vspace({VDSDIM0, VDSDIM1, VDSDIM2});
    dataspace::Simple src_space({DIM0, DIM1, DIM2});

    // Build the mappings: all the DIM0 planes of the i-th source dataset
    // are mapped to every PLANE_STRIDE-th plane of the virtual dataset,
    // starting at plane i.  The hyperslab arguments are: start, block,
    // count, stride.
    dataspace::Hyperslab src_slab({0, 0, 0}, {1, DIM1, DIM2}, {DIM0, 1, 1},
                                  {1, 1, 1});
    property::VirtualDataMaps maps;
    for (size_t i = 0; i < PLANE_STRIDE; i++) {
      dataspace::Hyperslab slab({i, 0, 0}, {1, DIM1, DIM2},
                                {VDSDIM0 / PLANE_STRIDE, 1, 1},
                                {PLANE_STRIDE, 1, 1});
      maps.push_back(property::VirtualDataMap(
          dataspace::View(vspace, slab), SRC_FILE[i], SRC_DATASET[i],
          dataspace::View(src_space, src_slab)));
    }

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

    // Print the hyperslab of the selection in the source dataset.
    std::cout << "         Selection in the source dataset " << std::endl;
    h5ex::print_hyperslab(maps[i].source_view());
  }

  // Read the data using the default properties.
  std::vector<int> rdata(VDSDIM0 * VDSDIM1 * VDSDIM2);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << " VDS Data:" << std::endl;
  h5ex::print3d(rdata, VDSDIM0, VDSDIM1, VDSDIM1, VDSDIM1, VDSDIM2);

  return 0;
}
