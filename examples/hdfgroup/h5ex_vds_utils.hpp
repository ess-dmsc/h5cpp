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
// Helpers of the h5cpp versions of the virtual dataset examples
//
#pragma once

#include "h5ex_utils.hpp"

namespace h5ex {

//! print whether a dataset has a virtual layout and its number of mappings
inline void print_layout(const hdf5::property::DatasetCreationList &dcpl,
                         size_t number_of_mappings) {
  if (dcpl.layout() == hdf5::property::DatasetLayout::Virtual)
    std::cout << " Dataset has a virtual layout " << std::endl;
  else
    std::cout << "Wrong layout found " << std::endl;
  std::cout << " Number of mappings is " << number_of_mappings << std::endl;
}

//! check whether all the elements of the dataspace of a view are selected
inline bool is_all(const hdf5::dataspace::View &view) {
  return H5Sget_select_type(static_cast<hid_t>(view)) == H5S_SEL_ALL;
}

//! print the blocks of the hyperslab selection of a view, e.g.
//! "(0,0) - (0,5)".  h5cpp does not provide the blocks of a selection yet,
//! so the C functions are called with the identifier of the dataspace.
inline void print_blocks(const hdf5::dataspace::View &view) {
  hid_t space = static_cast<hid_t>(view);
  if (H5Sget_select_type(space) != H5S_SEL_HYPERSLABS)
    return;
  int ndims = H5Sget_simple_extent_ndims(space);
  hssize_t nblocks = H5Sget_select_hyper_nblocks(space);
  if (ndims < 0 || nblocks < 0)
    throw std::runtime_error("Failure to get the blocks of a selection");
  size_t rank = static_cast<size_t>(ndims);
  std::vector<hsize_t> buffer(2 * rank * static_cast<size_t>(nblocks));
  if (H5Sget_select_hyper_blocklist(space, 0, static_cast<hsize_t>(nblocks),
                                    buffer.data()) < 0)
    throw std::runtime_error("Failure to get the blocks of a selection");
  for (size_t block = 0; block < static_cast<size_t>(nblocks); block++) {
    const hsize_t *corners = buffer.data() + 2 * rank * block;
    for (size_t corner = 0; corner < 2; corner++) {
      std::cout << "(";
      for (size_t k = 0; k < rank; k++)
        std::cout << corners[corner * rank + k] << (k + 1 < rank ? "," : "");
      std::cout << (corner == 0 ? ") - " : ")\n");
    }
  }
}

//! print the start, stride, count and block of the regular hyperslab
//! selection of a view.  h5cpp does not provide the hyperslab of a
//! selection yet, so the C functions are called.
inline void print_hyperslab(const hdf5::dataspace::View &view) {
  hid_t space = static_cast<hid_t>(view);
  if (H5Sget_select_type(space) != H5S_SEL_HYPERSLABS ||
      H5Sis_regular_hyperslab(space) <= 0)
    return;
  size_t rank = static_cast<size_t>(H5Sget_simple_extent_ndims(space));
  std::vector<hsize_t> start(rank), stride(rank), count(rank), block(rank);
  H5Sget_regular_hyperslab(space, start.data(), stride.data(), count.data(),
                           block.data());
  auto print = [rank](const std::string &name,
                      const std::vector<hsize_t> &values) {
    std::cout << "         " << name << " = [";
    for (size_t k = 0; k < rank; k++)
      std::cout << values[k] << (k + 1 < rank ? ", " : "");
    std::cout << "] " << std::endl;
  };
  print("start ", start);
  print("stride", stride);
  print("count ", count);
  print("block ", block);
}

//! print the source file and the source dataset of a mapping
inline void print_source(const hdf5::property::VirtualDataMap &map) {
  std::cout << "         Source filename " << map.source_file().string()
            << std::endl;
  std::cout << "         Source dataset name "
            << static_cast<std::string>(map.source_dataset()) << std::endl;
}

//! print data of three dimensions as the C examples do, e.g.
//! " [ [   0   0] [   0   0]]" for every element of the first dimension
inline void print3d(const std::vector<int> &data, size_t dim0, size_t dim1,
                    size_t dim2, size_t stride1, size_t stride2) {
  for (size_t i = 0; i < dim0; i++) {
    std::cout << " [";
    for (size_t j = 0; j < dim1; j++) {
      std::cout << " [";
      for (size_t k = 0; k < dim2; k++)
        std::cout << " " << std::setw(3)
                  << data[(i * stride1 + j) * stride2 + k];
      std::cout << "]";
    }
    std::cout << "]" << std::endl;
  }
}

}  // namespace h5ex
