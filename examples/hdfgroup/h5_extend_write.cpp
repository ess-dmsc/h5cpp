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
// h5cpp version of the HDF Group example h5_extend_write.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_extend_write.c
//
// This example shows how to work with extendible datasets.  It creates a 3 x
// 3 extendible dataset, writes data to it, extends it to 10 x 3 and then to
// 10 x 5, and writes data to the new parts.
//
#include <h5cpp/hdf5.hpp>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDSextendible.h5";
static const char *const DATASETNAME = "ExtendibleArray";

int main() {
  std::vector<int> data1(3 * 3, 1);
  std::vector<int> data2(7, 2);
  std::vector<int> data3(2 * 2, 3);
  int fillvalue = 0;

  // Create the data space with unlimited dimensions.
  dataspace::Simple dataspace({3, 3}, {dataspace::Simple::unlimited,
                                       dataspace::Simple::unlimited});

  // Create a new file.  If file exists its contents will be overwritten.
  file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);

  // Modify dataset creation properties, i.e. enable chunking and set the
  // fill value.
  property::DatasetCreationList cparms;
  cparms.layout(property::DatasetLayout::Chunked);
  cparms.chunk({2, 5});
  cparms.fill_value(fillvalue);

  // Create a new dataset within the file using cparms creation properties.
  node::Dataset dataset(file.root(), DATASETNAME, datatype::create<int>(),
                        dataspace, property::LinkCreationList(), cparms);

  // Extend the dataset.  This call assures that dataset is at least 3 x 3.
  dataset.extent({3, 3});

  // Select a hyperslab and write the data to it.
  dataset.write(data1, dataspace::Hyperslab({0, 0}, {3, 3}));

  // Extend the dataset.  Dataset becomes 10 x 3.
  dataset.extent({3 + 7, 3});

  // Select a hyperslab and write the data to it.
  dataset.write(data2, dataspace::Hyperslab({3, 0}, {7, 1}));

  // Extend the dataset.  Dataset becomes 10 x 5.
  dataset.extent({10, 3 + 2});

  // Select a hyperslab and write the data to it.
  dataset.write(data3, dataspace::Hyperslab({0, 3}, {2, 2}));

  // Resulting dataset
  //
  //  1 1 1 3 3
  //  1 1 1 3 3
  //  1 1 1 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  //  2 0 0 0 0
  return 0;
}
