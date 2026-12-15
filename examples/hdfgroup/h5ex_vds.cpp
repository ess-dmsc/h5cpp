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
// h5cpp version of the HDF Group example h5ex_vds.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5VDS/h5ex_vds.c
//
// This example illustrates the concept of virtual dataset.  The program
// creates three 1-dim source datasets and writes data to them.  Then it
// creates a 2-dim virtual dataset and maps the first three rows of the
// virtual dataset to the data in the source datasets.  Elements of a row are
// mapped to all elements of the corresponding source dataset.  The fourth
// row is not mapped and will be filled with the fill values when the virtual
// dataset is read back.  The program closes all files and reopens the
// virtual dataset to find and to print its creation properties.  Then it
// prints the values.
//
#include "h5ex_vds_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_vds.h5";
static const char *const DATASET = "VDS";
static const size_t VDSDIM1 = 6;
static const size_t VDSDIM0 = 4;
static const size_t DIM0 = 6;
static const size_t NSOURCES = 3;
static const char *const SRC_FILE[NSOURCES] = {"h5ex_vds_a.h5", "h5ex_vds_b.h5",
                                               "h5ex_vds_c.h5"};
static const char *const SRC_DATASET[NSOURCES] = {"A", "B", "C"};

int main() {
  // Create the source files and the datasets.  Write data to each dataset:
  // "A" has all 1s, "B" all 2s and "C" all 3s.
  for (size_t i = 0; i < NSOURCES; i++) {
    std::vector<int> wdata(DIM0, static_cast<int>(i) + 1);
    file::File file = file::create(SRC_FILE[i], file::AccessFlags::Truncate);
    node::Dataset dset(file.root(), SRC_DATASET[i],
                       datatype::create<std::int32_t>(),
                       dataspace::Simple({DIM0}));
    dset.write(wdata);
  }

  {
    // Create the file in which the virtual dataset will be stored.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the VDS dataspace.
    dataspace::Simple space({VDSDIM0, VDSDIM1});

    // Set the VDS creation property: the fill value of the elements
    // which are not mapped.
    property::DatasetCreationList dcpl;
    dcpl.fill_value(-1);

    // Build the mappings.  The selections in the source datasets are
    // H5S_ALL.  In the virtual dataset we select the first, the second and
    // the third row and map each row to the data in the corresponding
    // source dataset.
    dataspace::Simple src_space({DIM0});
    property::VirtualDataMaps maps;
    for (size_t i = 0; i < NSOURCES; i++) {
      // Select the i-th row in the virtual dataset: one block of 1xVDSDIM1
      // elements starting at (i, 0).
      dataspace::View vds_view(space,
                               dataspace::Hyperslab({i, 0}, {1, VDSDIM1}));
      maps.push_back(property::VirtualDataMap(
          vds_view, SRC_FILE[i], SRC_DATASET[i], dataspace::View(src_space)));
    }

    // Create the virtual dataset.
    node::VirtualDataset dset(file.root(), DATASET,
                              datatype::create<std::int32_t>(), space, maps,
                              property::LinkCreationList(), dcpl);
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
    std::cout << "         Selection in the virtual dataset ";

    // Print the blocks and the hyperslab of the selection in the virtual
    // dataset.
    h5ex::print_blocks(maps[i].target_view());
    h5ex::print_hyperslab(maps[i].target_view());

    // Print the source filename and the source dataset name.
    h5ex::print_source(maps[i]);

    // Make sure that it is an "all" selection in the source dataset.
    std::cout << "         Selection in the source dataset ";
    if (h5ex::is_all(maps[i].source_view()))
      std::cout << "(0) - (" << DIM0 - 1 << ") " << std::endl;
  }

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(VDSDIM0 * VDSDIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << " VDS Data:" << std::endl;
  h5ex::print(rdata, VDSDIM1);

  return 0;
}
