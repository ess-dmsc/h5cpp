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
// h5cpp version of the HDF Group example h5_subset.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_subset.c
//
// This example illustrates how to write and read a subset of data (a slab)
// from a dataset.  It is used in the HDF5 Tutorial.
//
#include <h5cpp/hdf5.hpp>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const FILENAME = "subset.h5";
static const char *const DATASETNAME = "IntArray";
static const size_t DIM0_SUB = 3;  // subset dimensions
static const size_t DIM1_SUB = 4;
static const size_t DIM0 = 8;  // size of dataset
static const size_t DIM1 = 10;

// Print the data of the dataset.
static void print(const std::vector<int> &data) {
  for (size_t i = 0; i < DIM0; i++) {
    for (size_t j = 0; j < DIM1; j++)
      std::cout << " " << data[i * DIM1 + j];
    std::cout << std::endl;
  }
}

int main() {
  // Write the initial data: 1 in the left half and 2 in the right half.
  std::vector<int> data(DIM0 * DIM1);
  for (size_t j = 0; j < DIM0; j++)
    for (size_t i = 0; i < DIM1; i++)
      data[j * DIM1 + i] = i < DIM1 / 2 ? 1 : 2;

  {
    // Create a file and the dataset of 32-bit big endian integers.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);
    datatype::Integer type = datatype::create<std::int32_t>();
    type.order(datatype::Order::BE);
    node::Dataset dataset(file.root(), DATASETNAME, type,
                          dataspace::Simple({DIM0, DIM1}));
    dataset.write(data);
    std::cout << std::endl << "Data Written to File:" << std::endl;
    print(data);
  }

  // Reopen the file and the dataset, and select the subset: 3x4 elements
  // at the offset 1x2.  The hyperslab arguments are: offset, block, count,
  // stride.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadWrite);
  node::Dataset dataset = file.root().get_dataset(DATASETNAME);
  dataspace::Hyperslab subset({1, 2}, {1, 1}, {DIM0_SUB, DIM1_SUB}, {1, 1});

  std::cout << std::endl << "Write subset to file specifying:" << std::endl;
  std::cout << "    offset=1x2 stride=1x1 count=3x4 block=1x1" << std::endl;

  // Write the value 5 to the subset.
  std::vector<int> sdata(DIM0_SUB * DIM1_SUB, 5);
  dataset.write(sdata, subset);

  // Read the entire dataset back.
  std::vector<int> rdata(DIM0 * DIM1);
  dataset.read(rdata);
  std::cout << std::endl
            << "Data in File after Subset is Written:" << std::endl;
  print(rdata);

  return 0;
}
