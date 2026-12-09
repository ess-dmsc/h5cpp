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
// Created on: Aug 22, 2017
//
#pragma once

#include <iostream>
#include <h5cpp/property/link_access.hpp>
#include <h5cpp/core/windows.hpp>

namespace hdf5 {
namespace property {

//!
//! \brief chunk cache parameter class
//!
//! Class holding chunk cache parameters for a dataset.
//! \sa DatasetAccessList
class DLL_EXPORT ChunkCacheParameters {
 public:
  ChunkCacheParameters(size_t nslots, size_t nbytes, double preempt_policy) noexcept;
  ChunkCacheParameters() noexcept;
  ChunkCacheParameters(const ChunkCacheParameters &) = default;

  void chunk_slots(size_t nslots) noexcept;
  size_t chunk_slots() const noexcept;

  void chunk_cache_size(size_t size) noexcept;
  size_t chunk_cache_size() const noexcept;

  void preemption_policy(double value) noexcept;
  double preemption_policy() const noexcept;
 private:
  size_t nslots_;
  size_t nbytes_;
  double w0_;
};

#if (defined(_DOXYGEN_) || H5_VERSION_GE(1,10,0))
//!
//! \brief virtual data view enumeration (*since hdf5 1.10.0*)
//!
enum class VirtualDataView : std::underlying_type<H5D_vds_view_t>::type {
  FirstMissing = H5D_VDS_FIRST_MISSING,
  LastAvailable = H5D_VDS_LAST_AVAILABLE
};

DLL_EXPORT std::ostream &operator<<(std::ostream &stream,
                                    const VirtualDataView &view);
#endif
//!
//! \brief dataset access property list
//!
class DLL_EXPORT DatasetAccessList : public LinkAccessList {
 public:
  //!
  //! \brief default constructor
  //!
  DatasetAccessList();

  //!
  //! \brief constructor
  //!
  //! Construct a dataset access property list from a handler instance.
  //! This constructor will throw an exception if the handle does not
  //! reference a dataset access property list.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param handle r-value reference to a handle instance
  //!
  explicit DatasetAccessList(ObjectHandle &&handle);

  //!
  //! \brief destructor
  //!
  ~DatasetAccessList() override;
 
  //!
  //! \brief set the chunk cache parameters
  //! \throws std::runtime_error in case of a failure
  //!
  void chunk_cache_parameters(const ChunkCacheParameters &params) const;

  //!
  //! \brief get chunk cache parameters
  //! \throws std::runtime_error in case of a failure
  //!
  ChunkCacheParameters chunk_cache_parameters() const;

#if (defined(_DOXYGEN_) || H5_VERSION_GE(1,10,0))
  //!
  //! \brief missing data handling for virtual datasets (*since hdf5 1.10.0*)
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param view set missing data strategy
  //!
  void virtual_view(VirtualDataView view) const;

  //!
  //! \brief get missing data strategy for virtual datasets (*since hdf5 1.10.0*)
  //!
  VirtualDataView virtual_view() const;

  //!
  //! \brief set the prefix of external files (*since hdf5 1.10.0*)
  //!
  //! The prefix is prepended to relative names of the external files of
  //! a dataset, see DatasetCreationList::external.  The special prefix
  //! ``${ORIGIN}`` stands for the directory of the HDF5 file.
  //! Without a prefix the names are relative to the current working
  //! directory.  The HDF5_EXTFILE_PREFIX environment variable overrides
  //! the prefix.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param prefix prefix of the external files
  //!
  void efile_prefix(const fs::path &prefix) const;

  //!
  //! \brief get the prefix of external files (*since hdf5 1.10.0*)
  //!
  //! For the access property list of an open dataset, see
  //! node::Dataset::access_list, HDF5 returns the resolved prefix, e.g.
  //! the directory of the HDF5 file for ``${ORIGIN}``.
  //!
  //! \throws std::runtime_error in case of a failure
  //!
  fs::path efile_prefix() const;

  //!
  //! \brief set the gap for printf-style mappings of virtual datasets
  //! (*since hdf5 1.10.0*)
  //!
  //! The number of missing source files, e.g. ``data%b.h5``, which are
  //! skipped when the extent of a virtual dataset with unlimited
  //! printf-style mappings is determined.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param gap number of missing source files
  //!
  void virtual_printf_gap(hsize_t gap) const;

  //!
  //! \brief get the gap for printf-style mappings of virtual datasets
  //! (*since hdf5 1.10.0*)
  //!
  //! \throws std::runtime_error in case of a failure
  //!
  hsize_t virtual_printf_gap() const;

#endif

#if (defined(_DOXYGEN_) || H5_VERSION_GE(1,10,2))
  //!
  //! \brief set the prefix of source files of virtual datasets
  //! (*since hdf5 1.10.2*)
  //!
  //! The prefix is prepended to relative names of the source files of
  //! a virtual dataset, see VirtualDataMap.  The special prefix
  //! ``${ORIGIN}`` stands for the directory of the HDF5 file.
  //! The HDF5_VDS_PREFIX environment variable overrides the prefix.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param prefix prefix of the source files
  //!
  void virtual_prefix(const fs::path &prefix) const;

  //!
  //! \brief get the prefix of source files of virtual datasets
  //! (*since hdf5 1.10.2*)
  //!
  //! \throws std::runtime_error in case of a failure
  //!
  fs::path virtual_prefix() const;
#endif
};

} // namespace property
} // namespace hdf5
