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
// h5cpp version of the HDF Group example h5_read.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_read.c
//
// This example reads hyperslab from the SDS.h5 file created by h5_write.c
// program into two-dimensional plane of the three-dimensional array.
// Information about dataset in the SDS.h5 file is obtained.
//
#include <h5cpp/hdf5.hpp>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDS.h5";
static const char *const DATASETNAME = "IntArray";
static const size_t NX_SUB = 3;  // hyperslab dimensions
static const size_t NY_SUB = 4;
static const size_t NX = 7;  // output buffer dimensions
static const size_t NY = 7;
static const size_t NZ = 3;

int main() {
  // Output buffer initialization.
  std::vector<int> data_out(NX * NY * NZ, 0);

  // Open the file and the dataset.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset(DATASETNAME);

  // Get datatype and dataspace handles and then query dataset class,
  // order, size, rank and dimensions.
  datatype::Datatype datatype = dataset.datatype();
  if (datatype.get_class() == datatype::Class::Integer)
    std::cout << "Data set has INTEGER type " << std::endl;
  if (datatype::Integer(datatype).order() == datatype::Order::LE)
    std::cout << "Little endian order " << std::endl;
  std::cout << " Data size is " << datatype.size() << " " << std::endl;

  dataspace::Simple dataspace = dataset.dataspace();
  Dimensions dims_out = dataspace.current_dimensions();
  std::cout << "rank " << dataspace.rank() << ", dimensions " << dims_out[0]
            << " x " << dims_out[1] << " " << std::endl;

  // Define hyperslab in the dataset: NX_SUB x NY_SUB elements at (1,2).
  dataspace.selection(dataspace::SelectionOperation::Set,
                      dataspace::Hyperslab({1, 2}, {NX_SUB, NY_SUB}));

  // Define the memory dataspace and the memory hyperslab: the same number
  // of elements at (3,0,0) in the first plane.
  dataspace::Simple memspace({NX, NY, NZ});
  memspace.selection(dataspace::SelectionOperation::Set,
                     dataspace::Hyperslab({3, 0, 0}, {NX_SUB, NY_SUB, 1}));

  // Read data from hyperslab in the file into the hyperslab in memory and
  // display.
  dataset.read(data_out, datatype::create<int>(), memspace, dataspace);
  for (size_t j = 0; j < NX; j++) {
    for (size_t i = 0; i < NY; i++)
      std::cout << data_out[(j * NY + i) * NZ] << " ";
    std::cout << std::endl;
  }
  // 0 0 0 0 0 0 0
  // 0 0 0 0 0 0 0
  // 0 0 0 0 0 0 0
  // 3 4 5 6 0 0 0
  // 4 5 6 7 0 0 0
  // 5 6 7 8 0 0 0
  // 0 0 0 0 0 0 0

  return 0;
}
