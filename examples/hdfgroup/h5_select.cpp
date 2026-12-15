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
// h5cpp version of the HDF Group example h5_select.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_select.c
//
// This program shows how the H5Sselect_hyperslab and H5Sselect_elements
// functions are used to write selected data from memory to the file.  The
// program writes data to the hyperslab and to the points in the file, then
// reads the union of two hyperslabs into the union of two hyperslabs in
// memory.
//
#include <h5cpp/hdf5.hpp>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace hdf5;
using namespace hdf5::dataspace;

static const char *const H5FILE_NAME = "Select.h5";
static const size_t MSPACE1_DIM = 50;  // Dataset size in memory
static const size_t MSPACE2_DIM = 4;   // Dataset size in memory
static const size_t FSPACE_DIM1 = 8;   // Dimension sizes of the dataset in
static const size_t FSPACE_DIM2 = 12;  // the file
static const size_t MSPACE_DIM1 = 8;   // Dimension sizes of the read buffer
static const size_t MSPACE_DIM2 = 9;

int main() {
  // Buffer to be written to the file: -1 1 2 ... 48 -1.
  std::vector<int> vector(MSPACE1_DIM);
  vector[0] = vector[MSPACE1_DIM - 1] = -1;
  for (size_t i = 1; i < MSPACE1_DIM - 1; i++)
    vector[i] = static_cast<int>(i);

  // Values written to the selected points.
  std::vector<int> values{53, 59, 61, 67};

  {
    // Create a file and a dataset with the fill value 0.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);
    property::DatasetCreationList plist;
    plist.fill_value(0);
    Simple fid({FSPACE_DIM1, FSPACE_DIM2});
    node::Dataset dataset(file.root(), "Matrix in file",
                          datatype::create<int>(), fid,
                          property::LinkCreationList(), plist);

    // Select hyperslab for the dataset in the file, using 3x2 blocks,
    // (4,3) stride and (2,4) count starting at the position (0,1).  The
    // hyperslab arguments are: start, block, count, stride.
    Dataspace file_selection = fid || Hyperslab({0, 1}, {3, 2}, {2, 4}, {4, 3});

    // Select hyperslab in memory: 48 elements of the one dimensional
    // buffer starting at the second element.
    Dataspace memory_selection =
        Simple({MSPACE1_DIM}) || Hyperslab({1}, {1}, {48}, {1});

    // Write selection from the vector buffer to the dataset in the file.
    dataset.write(vector, datatype::create<int>(), memory_selection,
                  file_selection);

    // Select sequence of points in the file dataspace and write the values
    // to them.
    using Coordinates = std::vector<std::vector<hsize_t>>;
    Dataspace points =
        fid || Points(Coordinates{{0, 0}, {3, 3}, {3, 5}, {5, 6}});
    dataset.write(values, datatype::create<int>(), Simple({MSPACE2_DIM}),
                  points);
  }

  // Reopen the file and the dataset.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset("Matrix in file");

  // Select the union of two hyperslabs in the file: 3x4 elements at (1,2)
  // and 6x5 elements at (2,4).
  Dataspace file_selection =
      dataset.dataspace() ||
      (Hyperslab({1, 2}, {1, 1}, {3, 4}, {1, 1}) |
       Hyperslab({2, 4}, {1, 1}, {6, 5}, {1, 1}));

  // Select the union of two hyperslabs in memory: 3x4 elements at (0,0)
  // and 6x5 elements at (1,2).  The selections have the same number of
  // elements.
  Dataspace memory_selection =
      Simple({MSPACE_DIM1, MSPACE_DIM2}) ||
      (Hyperslab({0, 0}, {1, 1}, {3, 4}, {1, 1}) |
       Hyperslab({1, 2}, {1, 1}, {6, 5}, {1, 1}));

  // Initialize data buffer and read the data back.
  std::vector<int> matrix_out(MSPACE_DIM1 * MSPACE_DIM2, 0);
  dataset.read(matrix_out, datatype::create<int>(), memory_selection,
               file_selection);

  // Display the result.
  for (size_t i = 0; i < MSPACE_DIM1; i++) {
    for (size_t j = 0; j < MSPACE_DIM2; j++)
      std::cout << std::setw(3) << matrix_out[i * MSPACE_DIM2 + j] << "  ";
    std::cout << std::endl;
  }

  return 0;
}
