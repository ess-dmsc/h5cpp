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
// h5cpp version of the HDF Group example h5_write.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_write.c
//
// This example writes data to the HDF5 file.  Data conversion is performed
// during write operation.
//
#include <h5cpp/hdf5.hpp>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDS.h5";
static const char *const DATASETNAME = "IntArray";
static const size_t NX = 5;  // dataset dimensions
static const size_t NY = 6;

int main() {
  // Data initialization.
  std::vector<int> data(NX * NY);
  for (size_t j = 0; j < NX; j++)
    for (size_t i = 0; i < NY; i++)
      data[j * NY + i] = static_cast<int>(i + j);
  // 0 1 2 3 4 5
  // 1 2 3 4 5 6
  // 2 3 4 5 6 7
  // 3 4 5 6 7 8
  // 4 5 6 7 8 9

  // Create a new file using H5F_ACC_TRUNC access, default file creation
  // properties, and default file access properties.
  file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);

  // Describe the size of the array and create the data space for fixed
  // size dataset.
  dataspace::Simple dataspace({NX, NY});

  // Define datatype for the data in the file.  We will store little endian
  // INT numbers.
  datatype::Integer datatype = datatype::create<int>();
  datatype.order(datatype::Order::LE);

  // Create a new dataset within the file using defined dataspace and
  // datatype and default dataset creation properties.
  node::Dataset dataset(file.root(), DATASETNAME, datatype, dataspace);

  // Write the data to the dataset using default transfer properties.
  dataset.write(data);

  return 0;
}
