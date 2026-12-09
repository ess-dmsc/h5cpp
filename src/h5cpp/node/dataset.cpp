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
//   Jan Kotanski <jan.kotanski@desy.de>
//
// Created on: Sep 12, 2017
//

#include <cstdlib>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <h5cpp/node/dataset.hpp>
#include <h5cpp/node/functions.hpp>
#include <h5cpp/filter/external_filter.hpp>
#include <h5cpp/error/error.hpp>
#include <h5cpp/contrib/stl/string.hpp>
#include <h5cpp/core/utilities.hpp>

namespace hdf5 {
namespace node {

//=============================================================================
// implementation of private member functions
//=============================================================================


Node Dataset::create_dataset(const Group &base,
                             const Path &path,
                             const datatype::Datatype &type,
                             const dataspace::Dataspace &space,
                             const property::LinkCreationList &lcpl,
                             const property::DatasetCreationList &dcpl,
                             const property::DatasetAccessList &dapl)
{

  hid_t id = 0;

  if((id = H5Dcreate(static_cast<hid_t>(base),
                     static_cast<std::string>(path).c_str(),
                     static_cast<hid_t>(type),
                     static_cast<hid_t>(space),
                     static_cast<hid_t>(lcpl),
                     static_cast<hid_t>(dcpl),
                     static_cast<hid_t>(dapl))) < 0 )
  {
    std::stringstream ss;
    ss<<"Failure to create dataset ["<<path<<"] on group ["<<base.link().path()
      <<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
  // the node keeps the handle of H5Dcreate and thus the properties of the
  // dataset access property list, e.g. the external file prefix or the
  // chunk cache
  ObjectHandle handle(id);
  Group parent = node::get_real_base(base,path);
  return Node(std::move(handle),
              Link(parent.link().file(),parent.link().path(),path.name()));
}

//=============================================================================
// implementation of public member functions
//=============================================================================
Dataset::Dataset(const Node &node):
    Node(node)
{
  if(node.type()!=Type::Dataset)
  {
    std::stringstream ss;
    ss<<"Construction of a Dataset from a Node failed since ";
    ss<<"Node ["<<node.link().path()<<"] is not a dataset!";
    throw std::runtime_error(ss.str());
  }
  file_type_ = datatype();
  file_type_class = file_type_.get_class();
}

Dataset::Dataset(const Group &base,const Path &path,
                 const datatype::Datatype &type,
                 const dataspace::Dataspace &space,
                 const property::LinkCreationList &lcpl,
                 const property::DatasetCreationList &dcpl,
                 const property::DatasetAccessList &dapl):
  Node(create_dataset(base,path,type,space,lcpl,dcpl,dapl))
  {
  file_type_ = datatype();
  file_type_class = file_type_.get_class();
}


dataspace::Dataspace Dataset::dataspace() const
{
  hid_t id = H5Dget_space(static_cast<hid_t>(*this));
  if(id<0)
  {
    std::stringstream ss;
    ss<<"Failure retrieving dataspace for dataset "<<link().path()<<"!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
  return dataspace::Dataspace(ObjectHandle(id));
}

datatype::Datatype Dataset::datatype() const
{
  hid_t id = H5Dget_type(static_cast<hid_t>(*this));
  if(id<0)
  {
    std::stringstream ss;
    ss<<"Failure retrieving datatype for dataset "<<link().path()<<"!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
  return datatype::Datatype(ObjectHandle(id));
}

property::DatasetCreationList Dataset::creation_list() const
{
  hid_t id = 0;
  if((id=H5Dget_create_plist(static_cast<hid_t>(*this)))<0)
  {
    std::stringstream ss;
    ss<<"Cannot obtain dataset creation property list for dataset ["
      <<link().path()<<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }

  property::DatasetCreationList dcpl{ObjectHandle(id)};
#if H5_VERSION_GE(1,10,0)
  resolve_virtual_sources(dcpl);
#endif
  return dcpl;
}

#if H5_VERSION_GE(1,10,0)
property::VirtualDataMaps Dataset::virtual_maps() const
{
  return creation_list().virtual_maps();
}

namespace {

//!
//! \brief switches off the automatic printing of the HDF5 error stack
//!
class ErrorPrintGuard
{
  public:
    ErrorPrintGuard()
    {
      if(H5Eget_auto2(H5E_DEFAULT, &function_, &data_) >= 0)
        valid_ = H5Eset_auto2(H5E_DEFAULT, nullptr, nullptr) >= 0;
    }
    ~ErrorPrintGuard()
    {
      if(valid_)
        H5Eset_auto2(H5E_DEFAULT, function_, data_);
    }
    ErrorPrintGuard(const ErrorPrintGuard &) = delete;
    ErrorPrintGuard &operator=(const ErrorPrintGuard &) = delete;
  private:
    H5E_auto2_t function_ {nullptr};
    void *data_ {nullptr};
    bool valid_ {false};
};

//!
//! \brief splits a list of path prefixes
//!
std::vector<std::string> split_prefixes(const std::string &prefixes)
{
#ifdef _WIN32
  const char separator = ';';
#else
  const char separator = ':';
#endif
  std::vector<std::string> result;
  std::stringstream stream(prefixes);
  std::string prefix;
  while(std::getline(stream, prefix, separator))
    if(!prefix.empty())
      result.push_back(prefix);
  return result;
}

//!
//! \brief replaces ${ORIGIN} in a prefix by the directory of the file
//!
std::string expand_origin(std::string prefix, const std::string &origin)
{
  const std::string tag = "${ORIGIN}";
  size_t position = prefix.find(tag);
  if(position != std::string::npos)
    prefix.replace(position, tag.size(), origin);
  return prefix;
}

//!
//! \brief candidate paths of a source file, in the order used by HDF5
//!
std::vector<fs::path> source_file_candidates(const fs::path &source,
                                             const fs::path &vds_file,
                                             hid_t dapl)
{
  std::vector<fs::path> candidates;
  std::string origin = vds_file.parent_path().string();
  if(source.is_absolute())
    candidates.push_back(source);
  if(const char *env = std::getenv("HDF5_VDS_PREFIX"))
    for(const auto &prefix: split_prefixes(env))
      candidates.push_back(fs::path(expand_origin(prefix, origin)) / source);
#if H5_VERSION_GE(1,10,2)
  ssize_t size = H5Pget_virtual_prefix(dapl, nullptr, 0);
  if(size > 0)
  {
    std::vector<char> buffer(static_cast<size_t>(size) + 1, '\0');
    if(H5Pget_virtual_prefix(dapl, buffer.data(), buffer.size()) >= 0)
      for(const auto &prefix: split_prefixes(buffer.data()))
        candidates.push_back(fs::path(expand_origin(prefix, origin)) / source);
  }
#else
  (void)dapl;
#endif
  if(!source.is_absolute())
  {
    candidates.push_back(vds_file.parent_path() / source);
    candidates.push_back(source);
  }
  return candidates;
}

//!
//! \brief checks if a source file exists without throwing
//!
bool source_file_exists(const fs::path &path)
{
  try
  {
    return fs::exists(path);
  }
  catch(...)
  {
    return false;
  }
}

//!
//! \brief dataspace of a source dataset in an open file
//!
//! \return dataspace identifier or a negative value
//!
hid_t source_dataspace(hid_t file, const std::string &dataset)
{
  hid_t id = H5Dopen2(file, dataset.c_str(), H5P_DEFAULT);
  if(id < 0)
    return -1;
  hid_t space = H5Dget_space(id);
  H5Dclose(id);
  return space;
}

} // namespace

void Dataset::resolve_virtual_sources(property::DatasetCreationList &dcpl) const
{
  size_t count = dcpl.virtual_count();
  if(count == 0)
    return;

  hid_t dcpl_id = static_cast<hid_t>(dcpl);
  fs::path vds_file;
  bool vds_file_known = false;
  ErrorPrintGuard guard;
  for(size_t index = 0; index < count; ++index)
  {
    hid_t source_space = H5Pget_virtual_srcspace(dcpl_id, index);
    if(source_space < 0)
      continue;
    // only sources mapped as a whole have no stored extent
    bool unknown = H5Sget_select_type(source_space) == H5S_SEL_ALL &&
                   H5Sget_simple_extent_type(source_space) != H5S_SIMPLE;
    H5Sclose(source_space);
    if(!unknown)
      continue;

    property::VirtualDataMap map = dcpl.virtual_map(index);
    std::string source = map.source_file().string();
    // printf-style source names refer to several source files
    if(source.find('%') != std::string::npos)
      continue;
    std::string dataset = static_cast<std::string>(map.source_dataset());

    hid_t space = -1;
    if(source == ".")
    {
      space = source_dataspace(static_cast<hid_t>(link().file()), dataset);
    }
    else
    {
      if(!vds_file_known)
      {
        vds_file = link().file().path();
        vds_file_known = true;
      }
      hid_t dapl = H5Dget_access_plist(static_cast<hid_t>(*this));
      std::vector<fs::path> candidates =
          source_file_candidates(fs::path(source), vds_file,
                                 dapl < 0 ? H5P_DEFAULT : dapl);
      if(dapl >= 0)
        H5Pclose(dapl);
      for(const auto &candidate: candidates)
      {
        if(!source_file_exists(candidate))
          continue;
        hid_t file = H5Fopen(candidate.string().c_str(), H5F_ACC_RDONLY,
                             H5P_DEFAULT);
        if(file < 0)
          continue;
        space = source_dataspace(file, dataset);
        H5Fclose(file);
        if(space >= 0)
          break;
      }
    }
    if(space < 0)
      continue;
    dcpl.virtual_source_space(index, dataspace::Dataspace(ObjectHandle(space)));
  }
}
#endif

property::DatasetAccessList Dataset::access_list() const
{
  hid_t id=0;
  if((id=H5Dget_access_plist(static_cast<hid_t>(*this)))<0)
  {
    std::stringstream ss;
    ss<<"Failure obtaining dataset creation property list for dataset ["
      <<link().path()<<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }

  return property::DatasetAccessList(ObjectHandle(id));
}

void Dataset::extent(const Dimensions &dims) const
{
  resize(dims);
}

void Dataset::resize(const Dimensions &dims) const
{
  if(H5Dset_extent(static_cast<hid_t>(*this),dims.data())<0)
  {
    std::stringstream ss;
    ss<<"Failed to set extent for dataset "<<link().path()<<"!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void Dataset::extent(size_t dim,ssize_t delta_elements) const
{
  resize_by(*this,dim,delta_elements);
}

#if H5_VERSION_GE(1,10,0)
void Dataset::refresh() const
{
  if(H5Drefresh(static_cast<hid_t>(*this))<0)
  {
    std::stringstream ss;
    ss<<"Failure to refresh dataset ["<<link().path()<<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void Dataset::flush() const
{
  if(H5Dflush(static_cast<hid_t>(*this))<0)
  {
    std::stringstream ss;
    ss<<"Failure to flush dataset ["<<link().path()<<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
}

#endif


#if H5_VERSION_GE(1,10,2)

hsize_t Dataset::chunk_storage_size(
			 std::vector<hsize_t> offset) const
{
  hsize_t storage_size;
  if(H5Dget_chunk_storage_size(static_cast<hid_t>(*this),
			       offset.data(),
			       &storage_size)<0)
    {
      std::stringstream ss;
      ss<<"Failure to read chunk data size from dataset ["<<link().path()<<"]!";
      error::Singleton::instance().throw_with_stack(ss.str());
    }
  return storage_size;
}

#endif

void Dataset::write(const char *data,const property::DatasetTransferList &dtpl)
{
  write(std::string(data),dtpl);
}

void Dataset::write(const char *data,const property::DatasetTransferList &dtpl) const
{
  write(std::string(data),dtpl);
}

filter::ExternalFilters Dataset::filters() const
{
  // the filters don't need the source extents of a virtual dataset
  hid_t id = H5Dget_create_plist(static_cast<hid_t>(*this));
  if(id < 0)
  {
    std::stringstream ss;
    ss<<"Cannot obtain dataset creation property list for dataset ["
      <<link().path()<<"]!";
    hdf5::error::Singleton::instance().throw_with_stack(ss.str());
  }
  filter::ExternalFilters efilters = filter::ExternalFilters();
  efilters.fill(property::DatasetCreationList(ObjectHandle(id)));
  return efilters;
}

void resize_by(const Dataset &dataset,size_t dimension_index,ssize_t delta)
{
  dataspace::Dataspace space = dataset.dataspace();
  if(space.type()!=dataspace::Type::Simple)
  {
    std::stringstream ss;
    ss<<"Dataset ["<<dataset.link().path()<<"] does not use a simple dataspace"
      <<" and thus cannot be extended!";
    throw std::runtime_error(ss.str());
  }
  dataspace::Simple simple_space(space);

  Dimensions current_dims = simple_space.current_dimensions();
  //check current dimensions
  if(dimension_index>=current_dims.size())
  {
    std::stringstream ss;
    ss<<"Dataset ["<<dataset.link().path()<<"] has rank "<<current_dims.size()
      <<" however you requested to change dimension "<<dimension_index
      <<" this would not work!";
    throw std::runtime_error(ss.str());
  }

  if((delta<0) && (current_dims[dimension_index] < static_cast<hsize_t>(std::abs(delta))))
  {
    std::stringstream ss;
    ss<<"Extent of dataset ["<<dataset.link().path()<<"] cannot be changed "
      <<" by "<<delta<<" along dimensions "<<dimension_index
      <<" (currently "<<current_dims[dimension_index]<<") as the resulting size"
      <<" would be negative";
    throw std::runtime_error(ss.str());
  }
  if (delta < 0)
    current_dims[dimension_index] -= signed2unsigned<hsize_t>(-delta);
  else
    current_dims[dimension_index] += signed2unsigned<hsize_t>(delta);
  dataset.resize(current_dims);
}

} // namespace node
} // namespace hdf5
