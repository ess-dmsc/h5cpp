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
// Helpers of the h5cpp versions of the HDF Group examples
//
#pragma once

#include <h5cpp/hdf5.hpp>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace h5ex {

//! data of a two dimensional dataset, stored row by row
template <typename T>
using Matrix = std::vector<T>;

//! the data written by most of the examples: i * j - j
inline Matrix<int> index_data(size_t dim0, size_t dim1) {
  Matrix<int> data(dim0 * dim1);
  for (size_t i = 0; i < dim0; i++)
    for (size_t j = 0; j < dim1; j++)
      data[i * dim1 + j] = static_cast<int>(i * j) - static_cast<int>(j);
  return data;
}

//! print a matrix as the C examples do, e.g. " [   0  -1  -2]"
template <typename T>
void print(const Matrix<T> &data, size_t dim1, int width = 3) {
  for (size_t index = 0; index < data.size(); index++) {
    if (index % dim1 == 0)
      std::cout << " [";
    std::cout << " " << std::setw(width) << data[index];
    if (index % dim1 == dim1 - 1)
      std::cout << "]" << std::endl;
  }
}

//! the name of the HDF5 constant of a storage layout
inline std::string layout_name(hdf5::property::DatasetLayout layout) {
  using hdf5::property::DatasetLayout;
  switch (layout) {
    case DatasetLayout::Compact:
      return "H5D_COMPACT";
    case DatasetLayout::Contiguous:
      return "H5D_CONTIGUOUS";
    case DatasetLayout::Chunked:
      return "H5D_CHUNKED";
#if H5_VERSION_GE(1, 10, 0)
    case DatasetLayout::Virtual:
      return "H5D_VIRTUAL";
#endif
  }
  return "H5D_LAYOUT_ERROR";
}

//! the name of the HDF5 constant of a filter
inline std::string filter_name(hdf5::filter::FilterID id) {
  switch (id) {
    case H5Z_FILTER_DEFLATE:
      return "H5Z_FILTER_DEFLATE";
    case H5Z_FILTER_SHUFFLE:
      return "H5Z_FILTER_SHUFFLE";
    case H5Z_FILTER_FLETCHER32:
      return "H5Z_FILTER_FLETCHER32";
    case H5Z_FILTER_SZIP:
      return "H5Z_FILTER_SZIP";
    case H5Z_FILTER_NBIT:
      return "H5Z_FILTER_NBIT";
    case H5Z_FILTER_SCALEOFFSET:
      return "H5Z_FILTER_SCALEOFFSET";
    default:
      return "filter " + std::to_string(id);
  }
}

//! the first filter of a dataset, which the C examples read with
//! H5Pget_filter2(dcpl, 0, ...).  As that call, it fails if the dataset has
//! no filter, e.g. if an optional filter was not applied.
inline const hdf5::filter::ExternalFilter &first_filter(
    const hdf5::filter::ExternalFilters &filters) {
  if (filters.empty())
    throw std::runtime_error("The dataset has no filter");
  return filters.front();
}

//! the parameters of a filter as the C examples read them: into a buffer of
//! size values, which are initialized with 99, so that the values which
//! the filter does not store are printed as 99
inline std::vector<unsigned int> cd_values(
    const hdf5::filter::ExternalFilter &filter, size_t size) {
  std::vector<unsigned int> values = filter.cd_values();
  if (values.size() < size)
    values.resize(size, 99);
  return values;
}

//! check that a filter is available and can encode and decode, as the C
//! examples do with H5Zfilter_avail and H5Zget_filter_info
inline bool filter_usable(const hdf5::filter::Filter &filter,
                          const std::string &name) {
  if (!hdf5::filter::is_filter_available(filter.id())) {
    std::cout << name << " filter not available." << std::endl;
    return false;
  }
  if (!filter.is_encoding_enabled() || !filter.is_decoding_enabled()) {
    std::cout << name << " filter not available for encoding and decoding."
              << std::endl;
    return false;
  }
  return true;
}

//! the name of the HDF5 constant of the storage type of a group.
//! h5cpp does not wrap the storage type of H5Gget_info yet.  As every h5cpp
//! object can be converted to its HDF5 identifier, the C function is called
//! for the group.
inline std::string storage_type_name(const hdf5::node::Group &group) {
  H5G_info_t ginfo;
  if (H5Gget_info(static_cast<hid_t>(group), &ginfo) < 0)
    throw std::runtime_error("Failure to get the group information");
  switch (ginfo.storage_type) {
    case H5G_STORAGE_TYPE_COMPACT:
      return "H5G_STORAGE_TYPE_COMPACT";  // New compact format
    case H5G_STORAGE_TYPE_DENSE:
      return "H5G_STORAGE_TYPE_DENSE";  // New dense (indexed) format
    case H5G_STORAGE_TYPE_SYMBOL_TABLE:
      return "H5G_STORAGE_TYPE_SYMBOL_TABLE";  // Original format
    case H5G_STORAGE_TYPE_UNKNOWN:
      break;
  }
  return "H5G_STORAGE_TYPE_UNKNOWN";
}

//! the name of the type of a node as the C examples print it
inline std::string type_name(hdf5::node::NodeType type) {
  using hdf5::node::NodeType;
  switch (type) {
    case NodeType::Group:
      return "Group";
    case NodeType::Dataset:
      return "Dataset";
    case NodeType::Datatype:
      return "Datatype";
    case NodeType::Unknown:
      break;
  }
  return "Unknown";
}

//! a null dataspace, i.e. a dataspace without elements, as the C examples
//! use for the datasets which only hold attributes.  h5cpp has no class for
//! null dataspaces yet, so the dataspace is created with the C function.
inline hdf5::dataspace::Dataspace null_dataspace() {
  return hdf5::dataspace::Dataspace(hdf5::ObjectHandle(H5Screate(H5S_NULL)));
}

//! print a matrix of floating point numbers, e.g. " [ 0.0000 1.0000]"
inline void print_fixed(const Matrix<double> &data, size_t dim1,
                        int precision = 4) {
  std::ios::fmtflags flags = std::cout.flags();
  std::streamsize old = std::cout.precision();
  std::cout << std::fixed << std::setprecision(precision);
  print(data, dim1, precision + 2);
  std::cout.flags(flags);
  std::cout.precision(old);
}

//! reclaim the memory which the HDF5 library allocated for variable-length
//! data when reading, e.g. the strings of the fields of compound types.
//! h5cpp reclaims the memory of variable-length strings and arrays itself,
//! but not for user defined compound types, so the C function is called.
template <typename T>
void reclaim(const hdf5::datatype::Datatype &type,
             const hdf5::dataspace::Dataspace &space, std::vector<T> &data) {
#if H5_VERSION_GE(1, 12, 0)
  H5Treclaim(static_cast<hid_t>(type), static_cast<hid_t>(space),
             H5P_DEFAULT, data.data());
#else
  H5Dvlen_reclaim(static_cast<hid_t>(type), static_cast<hid_t>(space),
                  H5P_DEFAULT, data.data());
#endif
}

}  // namespace h5ex
