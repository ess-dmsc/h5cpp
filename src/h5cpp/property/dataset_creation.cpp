//
// (c) Copyright 2017 DESY,ESS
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
// Authors:
//   Eugen Wintersberger <eugen.wintersberger@desy.de>
//   Martin Shetty <martin.shetty@esss.se>
//   Jan Kotanski <jan.kotanski@desy.de>
// Created on: Aug 25, 2017
//
#include <h5cpp/property/property_class.hpp>
#include <h5cpp/property/dataset_creation.hpp>
#include <h5cpp/property/virtual_data_map.hpp>
#include <h5cpp/core/object_handle.hpp>
#include <h5cpp/dataspace/simple.hpp>
#include <h5cpp/core/utilities.hpp>
#include <algorithm>
#include <sstream>
#include <vector>

namespace hdf5 {
namespace property {

std::ostream &operator<<(std::ostream &stream, const DatasetFillValueStatus &status) {
  switch (status) {
    case DatasetFillValueStatus::Undefined:return stream << "UNDEFINED";
    case DatasetFillValueStatus::Default:return stream << "DEFAULT";
    case DatasetFillValueStatus::UserDefined:return stream << "USER_DEFINED";
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcovered-switch-default"
#endif
    default:
      break;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }
  return stream;
}

std::ostream &operator<<(std::ostream &stream, const DatasetFillTime &time) {
  switch (time) {
    case DatasetFillTime::IfSet:return stream << "IFSET";
    case DatasetFillTime::Alloc:return stream << "ALLOC";
    case DatasetFillTime::Never:return stream << "NEVER";
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcovered-switch-default"
#endif
    default:
      break;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }
  return stream;
}

std::ostream &operator<<(std::ostream &stream, const DatasetAllocTime &time) {
  switch (time) {
    case DatasetAllocTime::Default:return stream << "DEFAULT";
    case DatasetAllocTime::Early:return stream << "EARLY";
    case DatasetAllocTime::Incr:return stream << "INCR";
    case DatasetAllocTime::Late:return stream << "LATE";
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcovered-switch-default"
#endif
    default:
      break;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }
  return stream;
}

std::ostream &operator<<(std::ostream &stream, const DatasetLayout &layout) {
  switch (layout) {
    case DatasetLayout::Compact:return stream << "COMPACT";
    case DatasetLayout::Contiguous:return stream << "CONTIGUOUS";
    case DatasetLayout::Chunked:return stream << "CHUNKED";
#if H5_VERSION_GE(1, 10, 0)
    case DatasetLayout::Virtual:return stream << "VIRTUAL";
#endif
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcovered-switch-default"
#endif
    default:
      break;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }
  return stream;
}

DatasetCreationList::DatasetCreationList() :
    ObjectCreationList(kDatasetCreate) {}

DatasetCreationList::~DatasetCreationList() {}

DatasetCreationList::DatasetCreationList(ObjectHandle &&handle) :
    ObjectCreationList(std::move(handle)) {
  if (get_class() != kDatasetCreate) {
    std::stringstream ss;
    ss << "Cannot create property::DatasetCreationList from " << get_class();
    throw std::runtime_error(ss.str());
  }
}

void DatasetCreationList::layout(DatasetLayout layout) const {
  if (H5Pset_layout(static_cast<hid_t>(*this), static_cast<H5D_layout_t>(layout)) < 0) {
    error::Singleton::instance().throw_with_stack("Failure setting the dataset layout!");
  }
}

DatasetLayout DatasetCreationList::layout() const {
  switch (H5Pget_layout(static_cast<hid_t>(*this))) {
    case H5D_COMPACT:return DatasetLayout::Compact;
    case H5D_CONTIGUOUS:return DatasetLayout::Contiguous;
    case H5D_CHUNKED:return DatasetLayout::Chunked;
#if H5_VERSION_GE(1, 10, 0)
    case H5D_VIRTUAL:return DatasetLayout::Virtual;
#endif
    case H5D_LAYOUT_ERROR:
    case H5D_NLAYOUTS:
      break;
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wcovered-switch-default"
#endif
    default:
      break;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }
  error::Singleton::instance().throw_with_stack("Failure retrieving the dataset layout!");
#ifndef __clang__
  return {};
#endif
}

void DatasetCreationList::chunk(const Dimensions &chunk_dims) const {
  if (H5Pset_chunk(static_cast<hid_t>(*this),
		   static_cast<int>(chunk_dims.size()),
		   chunk_dims.data()) < 0) {
    error::Singleton::instance().throw_with_stack("Failure setting chunk dimensions!");
  }
}

Dimensions DatasetCreationList::chunk() const {
  int s = H5Pget_chunk(static_cast<hid_t>(*this), 0, nullptr);
  if (s < 0) {
    error::Singleton::instance().throw_with_stack("Failure retrieving the chunk rank!");
  }

  Dimensions buffer(signed2unsigned<size_t>(s));
  if (H5Pget_chunk(static_cast<hid_t>(*this), s, buffer.data()) < 0) {
    error::Singleton::instance().throw_with_stack("Failure retrieving the chunk dimension!");
  }

  return buffer;
}

DatasetFillValueStatus DatasetCreationList::fill_value_status() const {
  H5D_fill_value_t status;
  if (H5Pfill_value_defined(static_cast<hid_t>(*this), &status) < 0) {
    error::Singleton::instance().throw_with_stack("Failure obtaining the fill value status!");
  }
  return static_cast<DatasetFillValueStatus>(status);
}

void DatasetCreationList::fill_time(DatasetFillTime time) const {
  if (H5Pset_fill_time(static_cast<hid_t>(*this),
                       static_cast<H5D_fill_time_t>(time)) < 0) {
    error::Singleton::instance().throw_with_stack("Failure setting the fill time for the dataset!");
  }
}

DatasetFillTime DatasetCreationList::fill_time() const {
  H5D_fill_time_t buffer;
  if (H5Pget_fill_time(static_cast<hid_t>(*this), &buffer) < 0) {
    error::Singleton::instance().throw_with_stack("Failure retrieving dataset fill time!");
  }
  return static_cast<DatasetFillTime>(buffer);
}

void DatasetCreationList::allocation_time(DatasetAllocTime time) const {
  if (H5Pset_alloc_time(static_cast<hid_t>(*this),
                        static_cast<H5D_alloc_time_t>(time)) < 0) {
    error::Singleton::instance().throw_with_stack("Failure setting dataset allocation time!");
  }
}

DatasetAllocTime DatasetCreationList::allocation_time() const {
  H5D_alloc_time_t buffer;
  if (H5Pget_alloc_time(static_cast<hid_t>(*this), &buffer) < 0) {
    error::Singleton::instance().throw_with_stack("Failure retrieving dataset allocation time!");
  }
  return static_cast<DatasetAllocTime>(buffer);
}

unsigned int DatasetCreationList::nfilters() const{
  int nfilters = H5Pget_nfilters(static_cast<hid_t>(*this));
  if(nfilters < 0)
  {
      std::stringstream ss;
      ss<<"Failure to read a number of filters from " << this->get_class();
      error::Singleton::instance().throw_with_stack(ss.str());
  }
  return static_cast<unsigned int>(nfilters);

}


void DatasetCreationList::external(const ExternalFile &file) const {
  if (H5Pset_external(static_cast<hid_t>(*this), file.name().string().c_str(),
                      file.offset(), file.size()) < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure adding the external file " + file.name().string() + "!");
  }
}

void DatasetCreationList::external(const fs::path &name, off_t offset,
                                   hsize_t size) const {
  external(ExternalFile(name, offset, size));
}

size_t DatasetCreationList::external_count() const {
  int count = H5Pget_external_count(static_cast<hid_t>(*this));
  if (count < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the number of external files!");
  }
  return signed2unsigned<size_t>(count);
}

ExternalFile DatasetCreationList::external(size_t index) const {
  if (index >= external_count()) {
    std::stringstream ss;
    ss << "External file index " << index << " is out of range!";
    throw std::runtime_error(ss.str());
  }
  // H5Pget_external truncates the name to the buffer size
  std::vector<char> buffer(256);
  off_t offset = 0;
  hsize_t size = 0;
  while (true) {
    std::fill(buffer.begin(), buffer.end(), '\0');
    if (H5Pget_external(static_cast<hid_t>(*this),
                        static_cast<unsigned>(index), buffer.size(),
                        buffer.data(), &offset, &size) < 0) {
      error::Singleton::instance().throw_with_stack(
          "Failure retrieving the external file!");
    }
    if (buffer.back() == '\0' && buffer[buffer.size() - 2] == '\0')
      break;
    buffer.resize(buffer.size() * 2);
  }
  return ExternalFile(fs::path(std::string(buffer.data())), offset, size);
}

std::vector<ExternalFile> DatasetCreationList::externals() const {
  std::vector<ExternalFile> files;
  size_t count = external_count();
  for (size_t index = 0; index < count; ++index)
    files.push_back(external(index));
  return files;
}

#if H5_VERSION_GE(1, 10, 0)

namespace {

//!
//! \brief reads a name of a virtual dataset mapping
//!
//! \param function H5Pget_virtual_filename or H5Pget_virtual_dsetname
//! \param dcpl dataset creation property list
//! \param index index of the mapping
//! \param what name kind in error messages
//!
std::string virtual_name(ssize_t (*function)(hid_t, size_t, char *, size_t),
                         hid_t dcpl, size_t index, const std::string &what) {
  ssize_t size = function(dcpl, index, nullptr, 0);
  if (size < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the size of the " + what +
        " of a virtual dataset mapping!");
  }
  std::vector<char> buffer(static_cast<size_t>(size) + 1, '\0');
  if (function(dcpl, index, buffer.data(), buffer.size()) < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the " + what +
        " of a virtual dataset mapping!");
  }
  return std::string(buffer.data());
}

//!
//! \brief reads a view of a virtual dataset mapping
//!
//! \param function H5Pget_virtual_vspace or H5Pget_virtual_srcspace
//! \param dcpl dataset creation property list
//! \param index index of the mapping
//! \param what view kind in error messages
//!
dataspace::View virtual_view(hid_t (*function)(hid_t, size_t), hid_t dcpl,
                             size_t index, const std::string &what) {
  hid_t space = function(dcpl, index);
  if (space < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the " + what +
        " of a virtual dataset mapping!");
  }
  // the dataspace keeps its selection
  return dataspace::View(dataspace::Dataspace(ObjectHandle(space)));
}

//!
//! \brief number of source elements of a virtual view
//!
//! For an unlimited (printf-style) virtual view, one source dataset is
//! mapped to the blocks with one index of the unlimited dimension.
//!
//! \param target virtual view of a mapping
//! \return number of elements or a negative value if it is unknown
//!
hssize_t virtual_block_size(const dataspace::View &target) {
  hid_t space = static_cast<hid_t>(target);
  hssize_t size = H5Sget_select_npoints(space);
  if (H5Sget_select_type(space) != H5S_SEL_HYPERSLABS ||
      H5Sis_regular_hyperslab(space) <= 0)
    return size;
  int rank = H5Sget_simple_extent_ndims(space);
  if (rank <= 0)
    return size;
  std::vector<hsize_t> start(static_cast<size_t>(rank));
  std::vector<hsize_t> stride(start), count(start), block(start);
  if (H5Sget_regular_hyperslab(space, start.data(), stride.data(),
                               count.data(), block.data()) < 0)
    return size;
  if (std::find(count.begin(), count.end(), H5S_UNLIMITED) == count.end())
    return size;
  hssize_t unlimited_size = 1;
  for (size_t dim = 0; dim < count.size(); ++dim)
    unlimited_size *= static_cast<hssize_t>(
        block[dim] * (count[dim] == H5S_UNLIMITED ? 1 : count[dim]));
  return unlimited_size;
}

} // namespace

void DatasetCreationList::virtual_source_space(
    size_t index, const dataspace::Dataspace &space) {
  if (index >= virtual_count()) {
    std::stringstream ss;
    ss << "Virtual dataset mapping index " << index << " is out of range!";
    throw std::runtime_error(ss.str());
  }
  virtual_source_spaces_[index] = space;
}

size_t DatasetCreationList::virtual_count() const {
  if (layout() != DatasetLayout::Virtual)
    return 0;
  size_t count = 0;
  if (H5Pget_virtual_count(static_cast<hid_t>(*this), &count) < 0) {
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the number of virtual dataset mappings!");
  }
  return count;
}

VirtualDataMap DatasetCreationList::virtual_map(size_t index) const {
  if (index >= virtual_count()) {
    std::stringstream ss;
    ss << "Virtual dataset mapping index " << index << " is out of range!";
    throw std::runtime_error(ss.str());
  }
  hid_t dcpl = static_cast<hid_t>(*this);
  dataspace::View target =
      virtual_view(H5Pget_virtual_vspace, dcpl, index, "virtual view");
  dataspace::View source =
      virtual_view(H5Pget_virtual_srcspace, dcpl, index, "source view");
  hid_t space = static_cast<hid_t>(source);
  if (H5Sget_select_type(space) == H5S_SEL_ALL &&
      H5Sget_simple_extent_type(space) != H5S_SIMPLE) {
    // HDF5 does not store the extent of a source dataset which is mapped
    // as a whole, i.e. it provides a scalar dataspace.
    auto known = virtual_source_spaces_.find(index);
    if (known != virtual_source_spaces_.end()) {
      source = dataspace::View(known->second);
    } else {
      // The source elements are mapped in the order of a one dimensional
      // source dataspace.  A single element keeps the scalar dataspace.
      hssize_t size = virtual_block_size(target);
      if (size > 1)
        source = dataspace::View(
            dataspace::Simple(Dimensions{static_cast<hsize_t>(size)}));
    }
  }
  return VirtualDataMap(
      target,
      fs::path(virtual_name(H5Pget_virtual_filename, dcpl, index,
                            "source file")),
      hdf5::Path(virtual_name(H5Pget_virtual_dsetname, dcpl, index,
                              "source dataset")),
      source);
}

VirtualDataMaps DatasetCreationList::virtual_maps() const {
  VirtualDataMaps maps;
  size_t count = virtual_count();
  for (size_t index = 0; index < count; ++index)
    maps.push_back(virtual_map(index));
  return maps;
}

#endif

} // namespace property
} // namespace hdf5
