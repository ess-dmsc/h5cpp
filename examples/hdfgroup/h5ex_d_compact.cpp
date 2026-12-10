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
// h5cpp version of the HDF Group example h5ex_d_compact.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5D/h5ex_d_compact.c
//
// This example shows how to read and write data to a compact dataset.  The
// program first writes integers to a compact dataset with dataspace
// dimensions of DIM0xDIM1, then closes the file.  Next, it reopens the file,
// reads back the data, and outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_d_compact.h5";
static const char *const DATASET = "DS1";
static const size_t DIM0 = 4;
static const size_t DIM1 = 7;

int main() {
  // Initialize data.
  h5ex::Matrix<int> wdata = h5ex::index_data(DIM0, DIM1);

  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create the dataset creation property list, set the layout to compact.
    property::DatasetCreationList dcpl;
    dcpl.layout(property::DatasetLayout::Compact);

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

  // Retrieve the dataset creation property list, and print the storage
  // layout.
  property::DatasetCreationList dcpl = dset.creation_list();
  std::cout << "Storage layout for " << DATASET << " is: "
            << h5ex::layout_name(dcpl.layout()) << std::endl;

  // Read the data using the default properties.
  h5ex::Matrix<int> rdata(DIM0 * DIM1);
  dset.read(rdata);

  // Output the data to the screen.
  std::cout << DATASET << ":" << std::endl;
  h5ex::print(rdata, DIM1);

  return 0;
}
