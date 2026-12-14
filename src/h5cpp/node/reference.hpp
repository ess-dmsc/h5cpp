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
#pragma once

#include <h5cpp/core/hdf5_capi.hpp>
#include <h5cpp/core/path.hpp>
#include <h5cpp/core/windows.hpp>
#include <h5cpp/dataspace/dataspace.hpp>
#include <h5cpp/dataspace/selection.hpp>
#include <h5cpp/datatype/datatype.hpp>
#include <h5cpp/datatype/type_trait.hpp>
#include <h5cpp/node/dataset.hpp>
#include <h5cpp/node/node.hpp>
#include <h5cpp/node/types.hpp>

namespace hdf5 {
namespace node {

//!
//! \brief reference to an object
//!
//! An object reference points to a group, a dataset or a committed datatype
//! of a file.  It can be stored in datasets and attributes, e.g. as an
//! element of a std::vector<ObjectReference>, which are written with the
//! HDF5 datatype H5T_STD_REF_OBJ.  The datatype is supported by all versions
//! of HDF5.
//!
//! A default constructed reference is a null reference, which does not
//! point to any object.  Its methods with a location throw an exception.
//!
//! The reference stores only the address of the object in its file, not
//! the file.  The location of the methods must be an object of the file in
//! which the reference was created: HDF5 cannot detect another file, so
//! the methods may return an unrelated object of that file without an
//! error.
//!
//! \code
//! node::ObjectReference ref(file.root().get_group("data"));
//! node::Node node = ref.dereference(file.root());
//! \endcode
//!
class DLL_EXPORT ObjectReference {
 public:
  //!
  //! \brief default constructor
  //!
  //! Creates a null reference.
  //!
  ObjectReference() noexcept;

  //!
  //! \brief constructor
  //!
  //! Creates a reference to an object.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param object the object to which the reference points
  //!
  explicit ObjectReference(const Node &object);

  //!
  //! \brief constructor
  //!
  //! Creates a reference to an object given by its path.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param base the base group of a relative path
  //! \param path the path of the object
  //!
  ObjectReference(const Node &base, const Path &path);

  //!
  //! \brief true if the reference does not point to an object
  //!
  bool is_null() const noexcept;

  //!
  //! \brief open the object to which the reference points
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created, e.g. the dataset in which it is stored
  //! \return the object, with the link of the first path of the object
  //!         found by HDF5
  //!
  Node dereference(const Node &location) const;

  //!
  //! \brief type of the object to which the reference points
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created
  //!
  NodeType type(const Node &location) const;

  //!
  //! \brief path of the object to which the reference points
  //!
  //! An object can have several paths, the path found first by HDF5 is
  //! returned.
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created
  //!
  Path path(const Node &location) const;

  //!
  //! \brief true if the references point to the same object
  //!
  DLL_EXPORT friend bool operator==(const ObjectReference &lhs,
                                    const ObjectReference &rhs) noexcept;

 private:
  hobj_ref_t reference_;
};

DLL_EXPORT bool operator!=(const ObjectReference &lhs,
                           const ObjectReference &rhs) noexcept;

//!
//! \brief reference to a region of a dataset
//!
//! A region reference points to the selected elements of a dataset, i.e.
//! to the dataset and a selection of its dataspace.  It can be stored in
//! datasets and attributes, e.g. as an element of a
//! std::vector<RegionReference>, which are written with the HDF5 datatype
//! H5T_STD_REF_DSETREG.  The datatype is supported by all versions of HDF5.
//!
//! A default constructed reference is a null reference.  Its methods with
//! a location throw an exception.
//!
//! As for ObjectReference, the location of the methods must be an object of
//! the file in which the reference was created.
//!
//! \code
//! node::RegionReference ref(dataset, dataspace::Hyperslab({2, 0}, {1, 4}));
//! dataspace::Dataspace selection = ref.selection(dataset);
//! \endcode
//!
class DLL_EXPORT RegionReference {
 public:
  //!
  //! \brief default constructor
  //!
  //! Creates a null reference.
  //!
  RegionReference() noexcept;

  //!
  //! \brief constructor
  //!
  //! Creates a reference to the elements of a dataset which are selected
  //! in a dataspace of the dataset.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param dataset the dataset
  //! \param space a dataspace of the dataset with the selection
  //!
  RegionReference(const Dataset &dataset, const dataspace::Dataspace &space);

  //!
  //! \brief constructor
  //!
  //! Creates a reference to the elements of a dataset given by a
  //! selection, e.g. a hyperslab or point selection.
  //!
  //! \throws std::runtime_error in case of a failure
  //! \param dataset the dataset
  //! \param selection the selection of the elements of the dataset
  //!
  RegionReference(const Dataset &dataset,
                  const dataspace::Selection &selection);

  //!
  //! \brief true if the reference does not point to a region
  //!
  bool is_null() const noexcept;

  //!
  //! \brief open the dataset to which the reference points
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created
  //!
  Dataset dereference(const Node &location) const;

  //!
  //! \brief the dataspace of the dataset with the referenced selection
  //!
  //! The dataspace can be used to read or write the elements of the
  //! region, e.g. Dataset::read(data, mem_type, mem_space, file_space).
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created
  //!
  dataspace::Dataspace selection(const Node &location) const;

  //!
  //! \brief path of the dataset to which the reference points
  //!
  //! \throws std::runtime_error in case of a failure, e.g. for a null
  //!                            reference
  //! \param location any object of the file in which the reference was
  //!                 created
  //!
  Path path(const Node &location) const;

  //!
  //! \brief true if the references are identical
  //!
  DLL_EXPORT friend bool operator==(const RegionReference &lhs,
                                    const RegionReference &rhs) noexcept;

 private:
  hdset_reg_ref_t reference_;
};

DLL_EXPORT bool operator!=(const RegionReference &lhs,
                           const RegionReference &rhs) noexcept;

}  // namespace node

namespace datatype {

//!
//! \brief datatype trait of object references (H5T_STD_REF_OBJ)
//!
template <>
class TypeTrait<node::ObjectReference> {
 public:
  using Type = node::ObjectReference;
  using TypeClass = Datatype;
  static TypeClass create(const Type & = Type()) {
    return TypeClass(ObjectHandle(H5Tcopy(H5T_STD_REF_OBJ)));
  }
  const static TypeClass &get(const Type & = Type()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

//!
//! \brief datatype trait of region references (H5T_STD_REF_DSETREG)
//!
template <>
class TypeTrait<node::RegionReference> {
 public:
  using Type = node::RegionReference;
  using TypeClass = Datatype;
  static TypeClass create(const Type & = Type()) {
    return TypeClass(ObjectHandle(H5Tcopy(H5T_STD_REF_DSETREG)));
  }
  const static TypeClass &get(const Type & = Type()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5
