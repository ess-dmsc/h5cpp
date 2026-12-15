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
// h5cpp version of the HDF Group example h5ex_t_vlenatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_vlenatt.c
//
// This example shows how to read and write variable-length datatypes to
// attribute. The program first writes two variable-length integer arrays to
// attribute then closes the file.  Next, it reopens the file, reads back the
// data, and outputs it to the screen.
//
#include "h5ex_utils.hpp"

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_vlenatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";
static const size_t LEN0 = 3;
static const size_t LEN1 = 12;

// An element of the dataspace: a list of integers of variable length.
class IntList : public std::vector<int> {
 public:
  using std::vector<int>::vector;
};
using IntLists = std::vector<IntList>;

namespace hdf5 {
namespace datatype {

// The datatype trait maps the list to an HDF5 variable-length datatype of
// native integers.  It is the memory datatype.
template <>
class TypeTrait<IntList> {
 public:
  using TypeClass = VLengthArray;

  static TypeClass create(const IntList & = IntList()) {
    return TypeClass::create(datatype::create<int>());
  }
  const static TypeClass &get(const IntList & = IntList()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype

// The buffer trait converts the lists to the structures with a length and
// a pointer (hvl_t), which the HDF5 library uses for variable-length data,
// and back.
template <>
struct VarLengthBufferTrait<IntLists> {
  static void to_buffer(const IntLists &lists, VarLengthDataBuffer &buffer) {
    for (const IntList &list : lists)
      buffer.push_back(hvl_t{
          list.size(),
          const_cast<void *>(static_cast<const void *>(list.data()))});
  }

  static void from_buffer(const VarLengthDataBuffer &buffer,
                          IntLists &lists) {
    for (size_t i = 0; i < buffer.size(); i++) {
      const int *start = static_cast<const int *>(buffer[i].p);
      lists[i] = IntList(start, start + buffer[i].len);
    }
  }
};

}  // namespace hdf5

int main() {
  // Initialize variable-length data.  wdata[0] is a countdown of length
  // LEN0, wdata[1] is a Fibonacci sequence of length LEN1.
  IntLists wdata(2);
  for (size_t i = 0; i < LEN0; i++)
    wdata[0].push_back(static_cast<int>(LEN0 - i));  // 3 2 1
  wdata[1] = {1, 1};
  for (size_t i = 2; i < LEN1; i++)
    wdata[1].push_back(wdata[1][i - 1] + wdata[1][i - 2]);  // 1 1 2 3 5 8 etc.
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset with a null dataspace.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the variable-length datatype for the file: lists of 32-bit
    // integers.  The memory datatype of the data is given by the datatype
    // trait of IntList.
    datatype::VLengthArray filetype =
        datatype::VLengthArray::create(datatype::create<std::int32_t>());

    // Create the attribute and write the data to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, filetype, dataspace::Simple({wdata.size()}));

    // Unlike datasets, attributes do not convert variable-length data with
    // the buffer trait yet, so the lists are converted here.
    VarLengthDataBuffer buffer;
    VarLengthBufferTrait<IntLists>::to_buffer(wdata, buffer);
    attr.write(buffer, datatype::create<IntList>());
  }

  // Now we begin the read section of this example.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get the dataspace and allocate memory for the read buffer.
  dataspace::Simple space = attr.dataspace();
  Dimensions dims = space.current_dimensions();
  IntLists rdata(dims[0]);

  // Read the data to a buffer of variable-length structures, convert it
  // to the lists and reclaim the memory, which the HDF5 library allocated.
  VarLengthDataBuffer buffer(dims[0]);
  datatype::VLengthArray memtype = datatype::create<IntList>();
  attr.read(buffer, memtype);
  VarLengthBufferTrait<IntLists>::from_buffer(buffer, rdata);
  h5ex::reclaim(memtype, space, buffer);

  // Output the variable-length data to the screen.
  for (size_t i = 0; i < rdata.size(); i++) {
    std::cout << ATTRIBUTE << "[" << i << "]:" << std::endl << "  {";
    for (size_t j = 0; j < rdata[i].size(); j++)
      std::cout << " " << rdata[i][j] << (j + 1 < rdata[i].size() ? "," : "");
    std::cout << " }" << std::endl;
  }

  return 0;
}
