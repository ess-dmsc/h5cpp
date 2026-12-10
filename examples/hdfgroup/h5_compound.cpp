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
// h5cpp version of the HDF Group example h5_compound.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_compound.c
//
// This example shows how to create a compound datatype, write an array which
// has the compound datatype to the file, and read back fields' subsets.
//
#include <h5cpp/hdf5.hpp>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "SDScompound.h5";
static const char *const DATASETNAME = "ArrayOfStructures";
static const size_t LENGTH = 10;

// First structure and dataset.
struct s1_t {
  int a;
  float b;
  double c;
};

// Second structure (subset of s1_t) and dataset.
struct s2_t {
  double c;
  int a;
};

namespace hdf5 {
namespace datatype {

// The datatype traits describe the memory datatypes of the structures.  The
// order of the fields in the file is the order in which they are inserted.
template <>
class TypeTrait<s1_t> {
 public:
  using TypeClass = Compound;
  static TypeClass create(const s1_t & = s1_t()) {
    TypeClass type = TypeClass::create(sizeof(s1_t));
    type.insert("a_name", offsetof(s1_t, a), datatype::create<int>());
    type.insert("c_name", offsetof(s1_t, c), datatype::create<double>());
    type.insert("b_name", offsetof(s1_t, b), datatype::create<float>());
    return type;
  }
  const static TypeClass &get(const s1_t & = s1_t()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

template <>
class TypeTrait<s2_t> {
 public:
  using TypeClass = Compound;
  static TypeClass create(const s2_t & = s2_t()) {
    TypeClass type = TypeClass::create(sizeof(s2_t));
    type.insert("c_name", offsetof(s2_t, c), datatype::create<double>());
    type.insert("a_name", offsetof(s2_t, a), datatype::create<int>());
    return type;
  }
  const static TypeClass &get(const s2_t & = s2_t()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

int main() {
  // Initialize the data.
  std::vector<s1_t> s1(LENGTH);
  for (size_t i = 0; i < LENGTH; i++) {
    s1[i].a = static_cast<int>(i);
    s1[i].b = static_cast<float>(i * i);
    s1[i].c = 1. / static_cast<double>(i + 1);
  }

  {
    // Create the file and the dataset with the compound datatype, and
    // write the data to it.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);
    node::Dataset dataset(file.root(), DATASETNAME, datatype::create<s1_t>(),
                          dataspace::Simple({LENGTH}));
    dataset.write(s1);
  }

  // Open the file and the dataset.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset(DATASETNAME);

  // Read two fields c and a from the s1 dataset.  Fields in the file are
  // found by their names "c_name" and "a_name".
  std::vector<s2_t> s2(LENGTH);
  dataset.read(s2);

  // Display the fields.
  std::cout << std::fixed << std::setprecision(4);
  std::cout << std::endl << "Field c : " << std::endl;
  for (const s2_t &value : s2)
    std::cout << value.c << " ";
  std::cout << std::endl;
  std::cout << std::endl << "Field a : " << std::endl;
  for (const s2_t &value : s2)
    std::cout << value.a << " ";
  std::cout << std::endl;

  // Create a compound datatype with the field b only and read the field
  // "b_name" from the dataset.
  datatype::Compound s3_tid = datatype::Compound::create(sizeof(float));
  s3_tid.insert("b_name", 0, datatype::create<float>());
  std::vector<float> s3(LENGTH);
  dataset.read(s3, s3_tid, dataspace::Simple({LENGTH}), dataset.dataspace());

  // Display the field.
  std::cout << std::endl << "Field b : " << std::endl;
  for (float value : s3)
    std::cout << value << " ";
  std::cout << std::endl;

  return 0;
}
