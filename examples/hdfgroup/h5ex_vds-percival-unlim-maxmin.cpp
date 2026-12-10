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
// h5cpp version of the HDF Group example h5ex_vds-percival-unlim-maxmin.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-percival-unlim-maxmin.c
//
// This example illustrates the concept of the virtual dataset.  Percival use
// case.  Every fifth 10x10 plane in VDS is stored in the corresponding 3D
// unlimited dataset.  There are 4 source datasets total.  The source
// datasets are extended by different numbers of planes, and the dimensions
// of the virtual dataset are shown up to the first missing and up to the
// last available plane.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const VFILE = "h5ex_vds-percival-unlim-maxmin.h5";
static const char *const DATASET = "VDS-Percival-unlim-maxmin";
static const size_t VDSDIM1 = 10;
static const size_t VDSDIM2 = 10;
static const size_t DIM0_1 = 4;  // Initial size of the source datasets
static const size_t DIM1 = 10;
static const size_t DIM2 = 10;
static const size_t PLANE_STRIDE = 4;
static const char *const SRC_FILE[PLANE_STRIDE] = {"apum.h5", "bpum.h5",
                                                   "cpum.h5", "dpum.h5"};
static const char *const SRC_DATASET[PLANE_STRIDE] = {"A", "B", "C", "D"};

// Print the current dimensions of a dataset.
static void print_dimensions(const node::Dataset &dset) {
  for (hsize_t dim : dataspace::Simple(dset.dataspace()).current_dimensions())
    std::cout << " " << dim << " ";
  std::cout << std::endl;
}

// Print planes of data, every line with the index of the plane and of the
// line, e.g. "(0, 0, 0) 1  1  1 ".
static void print_planes(const std::vector<int> &data, size_t nplanes) {
  for (size_t i = 0; i < nplanes; i++)
    for (size_t j = 0; j < DIM1; j++) {
      std::cout << "(" << i << ", " << j << ", 0)";
      for (size_t k = 0; k < DIM2; k++)
        std::cout << " " << data[(i * DIM1 + j) * DIM2 + k] << " ";
      std::cout << std::endl;
    }
}

int main() {
  // Create the source files and the datasets: DIM0_1 planes of DIM1xDIM2
  // elements, chunked and unlimited in the first dimension.  Write the
  // value i + 1 to the i-th dataset.
  for (size_t i = 0; i < PLANE_STRIDE; i++) {
    std::vector<int> wdata(DIM0_1 * DIM1 * DIM2, static_cast<int>(i) + 1);
    file::File file = file::create(SRC_FILE[i], file::AccessFlags::Truncate);
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Chunked);
    dcpl.chunk({DIM0_1, DIM1, DIM2});
    node::Dataset dset(file.root(), SRC_DATASET[i],
                       datatype::create<std::int32_t>(),
                       dataspace::Simple({DIM0_1, DIM1, DIM2},
                                         {dataspace::Simple::unlimited, DIM1,
                                          DIM2}),
                       property::LinkCreationList(), dcpl);
    dset.write(wdata);
  }

  {
    // Create the file in which the virtual dataset will be stored.
    file::File vfile = file::create(VFILE, file::AccessFlags::Truncate);

    // Create the VDS dataspace, unlimited in the first dimension.
    dataspace::Simple vspace({PLANE_STRIDE * DIM0_1, VDSDIM1, VDSDIM2},
                             {dataspace::Simple::unlimited, VDSDIM1,
                              VDSDIM2});
    dataspace::Simple src_space(
        {DIM0_1, DIM1, DIM2}, {dataspace::Simple::unlimited, DIM1, DIM2});

    // Build the mappings: the planes of the i-th source dataset are mapped
    // to every PLANE_STRIDE-th plane of the virtual dataset, starting at
    // plane i.  The numbers of planes are unlimited.  The hyperslab
    // arguments are: start, block, count, stride.
    dataspace::Hyperslab src_slab({0, 0, 0}, {1, DIM1, DIM2},
                                  {dataspace::Simple::unlimited, 1, 1},
                                  {1, 1, 1});
    property::VirtualDataMaps maps;
    for (size_t i = 0; i < PLANE_STRIDE; i++) {
      dataspace::Hyperslab slab({i, 0, 0}, {1, DIM1, DIM2},
                                {dataspace::Simple::unlimited, 1, 1},
                                {PLANE_STRIDE, 1, 1});
      maps.push_back(property::VirtualDataMap(
          dataspace::View(vspace, slab), SRC_FILE[i], SRC_DATASET[i],
          dataspace::View(src_space, src_slab)));
    }

    // Create the virtual dataset.
    node::VirtualDataset vdset(vfile.root(), DATASET,
                               datatype::create<std::int32_t>(), vspace,
                               maps);
  }

  // Let's add data to the source datasets and check new dimensions for VDS.
  for (size_t i = 0; i < PLANE_STRIDE; i++) {
    // Extend the i-th source dataset by i + 1 planes and write the value
    // 10 * (i + 1) to the new planes.
    std::vector<int> wdata((i + 1) * DIM1 * DIM2,
                           10 * (static_cast<int>(i) + 1));
    file::File file = file::open(SRC_FILE[i], file::AccessFlags::ReadWrite);
    node::Dataset dset = file.root().get_dataset(SRC_DATASET[i]);
    dset.extent({DIM0_1 + i + 1, DIM1, DIM2});
    dset.write(wdata,
               dataspace::Hyperslab({DIM0_1, 0, 0}, {i + 1, DIM1, DIM2}));
  }

  // The source datasets have different numbers of planes now.  The
  // dimensions of the virtual dataset depend on the virtual view of the
  // dataset access property list: up to the first missing plane or up to
  // the last available plane.
  {
    file::File vfile = file::open(VFILE, file::AccessFlags::ReadOnly);
    for (auto view : {property::VirtualDataView::FirstMissing,
                      property::VirtualDataView::LastAvailable}) {
      property::DatasetAccessList dapl;
      dapl.virtual_view(view);
      node::Dataset vdset = vfile.root().get_dataset(DATASET, dapl);
      std::cout << "VDS dimensions, bounds = H5D_VDS_"
                << (view == property::VirtualDataView::LastAvailable
                        ? "LAST_AVAILABLE"
                        : "FIRST_MISSING")
                << ": ";
      print_dimensions(vdset);
    }
  }

  // Open the file and the virtual dataset.
  file::File vfile = file::open(VFILE, file::AccessFlags::ReadOnly);
  node::Dataset vdset = vfile.root().get_dataset(DATASET);

  // Get the creation property list and the mapping properties.
  property::DatasetCreationList dcpl = vdset.creation_list();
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

  // Get the current dimensions of the virtual dataset.
  std::cout << "VDS dimensions second time " << std::endl;
  std::cout << " Current: ";
  print_dimensions(vdset);

  // Read all the data of the virtual dataset.
  Dimensions dims = dataspace::Simple(vdset.dataspace()).current_dimensions();
  std::vector<int> rdata(dims[0] * dims[1] * dims[2]);
  vdset.read(rdata);
  std::cout << " All data: " << std::endl;
  print_planes(rdata, dims[0]);

  return 0;
}
