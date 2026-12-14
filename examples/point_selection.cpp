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
// Created on: Dec 9, 2026
//
// Reading and writing individual elements with point selections
//
#include <h5cpp/hdf5.hpp>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace hdf5;

// prints a two dimensional dataset of integers
void print(const node::Dataset &dataset) {
  dataspace::Simple space(dataset.dataspace());
  auto dims = space.current_dimensions();
  std::vector<int> data(space.size());
  dataset.read(data);
  for (size_t i = 0; i < dims[0]; ++i) {
    for (size_t j = 0; j < dims[1]; ++j)
      std::cout << std::setw(4) << data[i * dims[1] + j];
    std::cout << std::endl;
  }
}

// prints values
void print(const std::string &title, const std::vector<int> &values) {
  std::cout << title << ":";
  for (auto value : values)
    std::cout << " " << value;
  std::cout << std::endl;
}

// reads the elements of a selection list
std::vector<int> read(const node::Dataset &dataset,
                      const dataspace::SelectionList &selections) {
  auto file_space = dataset.dataspace() || selections;
  std::vector<int> values(file_space.selection.size());
  dataset.read(values, datatype::create<int>(),
               dataspace::Simple({values.size()}), file_space);
  return values;
}

int main() {
  file::File f = file::create("point_selection.h5",
                              file::AccessFlags::Truncate);

  // a 4x5 dataset with the values 10*i + j
  node::Dataset dataset(f.root(), "data", datatype::create<int>(),
                        dataspace::Simple({4, 5}));
  std::vector<int> data;
  for (int i = 0; i < 4; ++i)
    for (int j = 0; j < 5; ++j)
      data.push_back(10 * i + j);
  dataset.write(data);
  print(dataset);

  // scattered elements are read with one point selection,
  // the values are read in the order of the points
  dataspace::Points points({{3, 4}, {0, 0}, {2, 1}});
  std::vector<int> values(points.points());
  dataset.read(values, points);
  print("(3,4) (0,0) (2,1)", values);

  // points can be added one by one or as a set
  dataspace::Points column(2);
  column.add({0, 2});
  column.add_set({{1, 2}, {2, 2}, {3, 2}});
  values.resize(column.points());
  dataset.read(values, column);
  print("column 2", values);

  // point selections are combined with + to a selection list,
  // the points are appended in their order
  dataspace::Points first({{0, 0}, {0, 4}});
  dataspace::Points last({{3, 0}, {3, 4}});
  print("first + last", read(dataset, first + last));

  dataspace::SelectionList corners = first + last;
  corners += dataspace::Points({{1, 1}, {2, 3}});
  print("corners += (1,1) (2,3)", read(dataset, corners));

  // values are written to the points of a selection
  dataspace::Points diagonal(2);
  for (hsize_t i = 0; i < 4; ++i)
    diagonal.add({i, i});
  dataset.write(std::vector<int>(diagonal.points(), -1), diagonal);
  std::cout << "after writing -1 to the diagonal:" << std::endl;
  print(dataset);
  return 0;
}
