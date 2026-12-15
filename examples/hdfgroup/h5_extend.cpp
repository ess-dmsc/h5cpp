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
// h5cpp version of the HDF Group example h5_extend.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_extend.c
//
// This example shows how to work with extendible datasets.  The dataset must
// be chunked in order to be extendible.  It is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "extend.h5";
static const char *const DATASETNAME = "ExtendibleArray";

int main() {
  std::vector<int> data(3 * 3, 1);     // data to write
  std::vector<int> dataext(7 * 3);     // values for extension to dataset
  for (size_t j = 0; j < 7; j++)
    for (size_t i = 0; i < 3; i++)
      dataext[j * 3 + i] = static_cast<int>(i) + 2;

  {
    // Create the data space with unlimited dimensions.
    dataspace::Simple dataspace({3, 3}, {dataspace::Simple::unlimited,
                                         dataspace::Simple::unlimited});

    // Create a new file.  If file exists its contents will be overwritten.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Modify dataset creation properties, i.e. enable chunking.
    property::DatasetCreationList prop;
    prop.layout(property::DatasetLayout::Chunked);
    prop.chunk({2, 5});

    // Create a new dataset within the file using chunk creation
    // properties.
    node::Dataset dataset(file.root(), DATASETNAME, datatype::create<int>(),
                          dataspace, property::LinkCreationList(), prop);

    // Write data to dataset.
    dataset.write(data);

    // Extend the dataset.  Dataset becomes 10 x 3.
    dataset.extent({3 + 7, 3});

    // Select a hyperslab in the extended portion of the dataset and write
    // the data to it.
    dataset.write(dataext, dataspace::Hyperslab({3, 0}, {7, 3}));
  }

  // Now we begin the read section of this example.  Here we assume the
  // dataset and array have the same name and rank, but can have any size.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset(DATASETNAME);
  Dimensions dimsr =
      dataspace::Simple(dataset.dataspace()).current_dimensions();

  // Read the data of the chunked dataset.
  std::vector<int> rdata(dimsr[0] * dimsr[1]);
  dataset.read(rdata);

  std::cout << std::endl << "Dataset: " << std::endl;
  for (size_t j = 0; j < dimsr[0]; j++) {
    for (size_t i = 0; i < dimsr[1]; i++)
      std::cout << rdata[j * dimsr[1] + i] << " ";
    std::cout << std::endl;
  }

  return 0;
}
