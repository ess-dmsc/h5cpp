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
// Created on: Dec 11, 2026
//
#include <h5cpp/error/error.hpp>
#include <h5cpp/node/reference.hpp>
#include <cstring>
#include <sstream>
#include <vector>

// The references are stored in datasets and attributes as they are in
// memory, e.g. in a std::vector of references.
static_assert(sizeof(hdf5::node::ObjectReference) == sizeof(hobj_ref_t),
              "ObjectReference must have the size of hobj_ref_t");
static_assert(sizeof(hdf5::node::RegionReference) == sizeof(hdset_reg_ref_t),
              "RegionReference must have the size of hdset_reg_ref_t");

namespace hdf5 {
namespace node {

namespace {

// The path of a referenced object, found by HDF5.
Path referenced_path(const Node &location, H5R_type_t type,
                     const void *reference) {
  hid_t loc = static_cast<hid_t>(location);
  ssize_t size = H5Rget_name(loc, type, reference, nullptr, 0);
  if (size < 0)
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the path of a referenced object!");
  std::vector<char> buffer(static_cast<size_t>(size) + 1);
  if (H5Rget_name(loc, type, reference, buffer.data(), buffer.size()) < 0)
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the path of a referenced object!");
  return Path(std::string(buffer.data()));
}

// Open a referenced object, with the link of its path.
Node open_referenced(const Node &location, H5R_type_t type,
                     const void *reference) {
  Path path = referenced_path(location, type, reference);
  hid_t id = H5Rdereference2(static_cast<hid_t>(location), H5P_DEFAULT, type,
                             reference);
  if (id < 0)
    error::Singleton::instance().throw_with_stack(
        "Failure opening a referenced object!");
  ObjectHandle handle(id);
  Link link(location.link().file(), path.parent(), path.name());
  return Node(std::move(handle), link);
}

}  // namespace

ObjectReference::ObjectReference() noexcept : reference_() {}

ObjectReference::ObjectReference(const Node &object) : reference_() {
  // "." names the object itself
  if (H5Rcreate(&reference_, static_cast<hid_t>(object), ".", H5R_OBJECT,
                -1) < 0) {
    std::stringstream ss;
    ss << "Failure creating a reference to [" << object.link().path()
       << "]!";
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

ObjectReference::ObjectReference(const Node &base, const Path &path)
    : reference_() {
  if (H5Rcreate(&reference_, static_cast<hid_t>(base),
                static_cast<std::string>(path).c_str(), H5R_OBJECT, -1) < 0) {
    std::stringstream ss;
    ss << "Failure creating a reference to [" << path << "]!";
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

bool ObjectReference::is_null() const noexcept {
  return reference_ == 0;
}

Node ObjectReference::dereference(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot dereference a null object reference!");
  return open_referenced(location, H5R_OBJECT, &reference_);
}

NodeType ObjectReference::type(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot retrieve the type of a null object reference!");
  H5O_type_t type;
  if (H5Rget_obj_type2(static_cast<hid_t>(location), H5R_OBJECT, &reference_,
                       &type) < 0)
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the type of a referenced object!");
  return static_cast<NodeType>(type);
}

Path ObjectReference::path(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot retrieve the path of a null object reference!");
  return referenced_path(location, H5R_OBJECT, &reference_);
}

bool operator==(const ObjectReference &lhs,
                const ObjectReference &rhs) noexcept {
  return lhs.reference_ == rhs.reference_;
}

bool operator!=(const ObjectReference &lhs,
                const ObjectReference &rhs) noexcept {
  return !(lhs == rhs);
}

RegionReference::RegionReference() noexcept : reference_() {}

RegionReference::RegionReference(const Dataset &dataset,
                                 const dataspace::Dataspace &space)
    : reference_() {
  if (H5Rcreate(&reference_, static_cast<hid_t>(dataset), ".",
                H5R_DATASET_REGION, static_cast<hid_t>(space)) < 0) {
    std::stringstream ss;
    ss << "Failure creating a region reference to ["
       << dataset.link().path() << "]!";
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

RegionReference::RegionReference(const Dataset &dataset,
                                 const dataspace::Selection &selection)
    : RegionReference(dataset, [&dataset, &selection]() {
        dataspace::Dataspace space = dataset.dataspace();
        space.selection(dataspace::SelectionOperation::Set, selection);
        return space;
      }()) {}

bool RegionReference::is_null() const noexcept {
  static const hdset_reg_ref_t null_reference = {};
  return std::memcmp(&reference_, &null_reference, sizeof(reference_)) == 0;
}

Dataset RegionReference::dereference(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot dereference a null region reference!");
  return Dataset(open_referenced(location, H5R_DATASET_REGION, &reference_));
}

dataspace::Dataspace RegionReference::selection(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot retrieve the region of a null region reference!");
  hid_t space = H5Rget_region(static_cast<hid_t>(location),
                              H5R_DATASET_REGION, &reference_);
  if (space < 0)
    error::Singleton::instance().throw_with_stack(
        "Failure retrieving the region of a region reference!");
  return dataspace::Dataspace(ObjectHandle(space));
}

Path RegionReference::path(const Node &location) const {
  if (is_null())
    error::Singleton::instance().throw_with_stack(
        "Cannot retrieve the path of a null region reference!");
  return referenced_path(location, H5R_DATASET_REGION, &reference_);
}

bool operator==(const RegionReference &lhs,
                const RegionReference &rhs) noexcept {
  return std::memcmp(&lhs.reference_, &rhs.reference_,
                     sizeof(lhs.reference_)) == 0;
}

bool operator!=(const RegionReference &lhs,
                const RegionReference &rhs) noexcept {
  return !(lhs == rhs);
}

}  // namespace node
}  // namespace hdf5
