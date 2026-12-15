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
// h5cpp version of the HDF Group example h5ex_vds-exc.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds-exc.c
//
// This example illustrates the concept of the virtual dataset.  Excalibur
// use case with k=2 and m=3.  The virtual dataset is unlimited in the first
// dimension and maps 2x6 and 3x6 blocks of six source datasets, which
// alternate in the second dimension.  The source datasets are not created.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_vds-exc.h5";
static const char *const DATASET = "VDS-Excalibur";
static const size_t VDSDIM0 = 0;
static const size_t VDSDIM1 = 15;
static const size_t VDSDIM2 = 6;
static const size_t LDIM0 = 0;
static const size_t LDIM1 = 2;
static const size_t LDIM2 = 6;
static const size_t NDIM0 = 0;
static const size_t NDIM1 = 3;
static const size_t NDIM2 = 6;
static const size_t NPAIRS = 3;
static const char *const SRC_FILE[2 * NPAIRS] = {"ae.h5", "be.h5", "ce.h5",
                                                 "de.h5", "ee.h5", "fe.h5"};
static const char *const SRC_DATASET[2 * NPAIRS] = {"A", "B", "C",
                                                    "D", "E", "F"};

int main() {
  // Heights of the two kinds of source datasets, which alternate in the
  // second dimension of the virtual dataset.
  const size_t l = LDIM1;
  const size_t n = NDIM1;

  {
    // Create the file in which the virtual dataset will be stored.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the VDS dataspace and the dataspaces of the two kinds of
    // source datasets.
    dataspace::Simple space({VDSDIM0, VDSDIM1, VDSDIM2},
                            {dataspace::Simple::unlimited, VDSDIM1, VDSDIM2});
    dataspace::Simple lsrc_space({LDIM0, LDIM1, LDIM2},
                                 {dataspace::Simple::unlimited, LDIM1, LDIM2});
    dataspace::Simple nsrc_space({NDIM0, NDIM1, NDIM2},
                                 {dataspace::Simple::unlimited, NDIM1, NDIM2});

    // The hyperslabs which select all the elements of the two kinds of
    // source datasets, as blocks along the first dimension.  The hyperslab
    // arguments are: start, block, count, stride.
    dataspace::Hyperslab lsrc_slab({0, 0, 0}, {1, l, VDSDIM2},
                                   {dataspace::Simple::unlimited, 1, 1},
                                   {1, 1, 1});
    dataspace::Hyperslab nsrc_slab({0, 0, 0}, {1, n, VDSDIM2},
                                   {dataspace::Simple::unlimited, 1, 1},
                                   {1, 1, 1});

    // Build the mappings: first of the source datasets "A", "C" and "E",
    // then of "B", "D" and "F".  The blocks of the virtual dataset start at
    // (l + n) * i and at l + (l + n) * i in the second dimension.
    property::VirtualDataMaps maps;
    for (size_t i = 0; i < NPAIRS; i++) {
      dataspace::Hyperslab slab({0, (l + n) * i, 0}, {1, l, VDSDIM2},
                                {dataspace::Simple::unlimited, 1, 1},
                                {1, 1, 1});
      maps.push_back(property::VirtualDataMap(
          dataspace::View(space, slab), SRC_FILE[2 * i], SRC_DATASET[2 * i],
          dataspace::View(lsrc_space, lsrc_slab)));
    }
    for (size_t i = 0; i < NPAIRS; i++) {
      dataspace::Hyperslab slab({0, l + (l + n) * i, 0}, {1, n, VDSDIM2},
                                {dataspace::Simple::unlimited, 1, 1},
                                {1, 1, 1});
      maps.push_back(property::VirtualDataMap(
          dataspace::View(space, slab), SRC_FILE[2 * i + 1],
          SRC_DATASET[2 * i + 1], dataspace::View(nsrc_space, nsrc_slab)));
    }

    // Create the virtual dataset.
    node::VirtualDataset dset(file.root(), DATASET,
                              datatype::create<std::int32_t>(), space, maps);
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

  // Read the data using the default properties.  The virtual dataset has
  // no elements, because its first dimension is VDSDIM0 = 0 and the source
  // files do not exist, so no data are printed.
  std::cout << " VDS Data:" << std::endl;

  return 0;
}
