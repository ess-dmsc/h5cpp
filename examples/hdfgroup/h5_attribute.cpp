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
// h5cpp version of the HDF Group example h5_attribute.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/TUTR/h5_attribute.c
//
// This program illustrates the usage of the attribute interfaces.  It
// creates a dataset with three attributes, then reads them back: by name, by
// index and by iteration over all the attributes.
//
#include <h5cpp/hdf5.hpp>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace hdf5;

static const char *const H5FILE_NAME = "Attributes.h5";
static const size_t SIZE = 7;
static const size_t ADIM1 = 2;
static const size_t ADIM2 = 3;
static const char *const ANAME =
    "Float attribute";  // Name of the array attribute
static const char *const ANAMES =
    "Character attribute";  // Name of the string attribute

// Print information about an attribute, as the iteration callback of the C
// example does.
static void attr_info(const attribute::Attribute &attr) {
  std::cout << std::endl << "Name : " << attr.name() << std::endl;

  // Get attribute dataspace and its rank and dimensions.
  dataspace::Dataspace aspace = attr.dataspace();
  if (aspace.type() == dataspace::Type::Simple) {
    Dimensions sdim = dataspace::Simple(aspace).current_dimensions();
    std::cout << "Rank : " << sdim.size() << " " << std::endl;
    std::cout << "Dimension sizes : ";
    for (hsize_t dim : sdim)
      std::cout << dim << " ";
    std::cout << std::endl;
  }

  // Read the array attribute and display its type and values.
  if (attr.datatype().get_class() == datatype::Class::Float) {
    std::cout << "Type : FLOAT " << std::endl;
    std::vector<float> float_array(static_cast<size_t>(aspace.size()));
    attr.read(float_array);
    std::cout << "Values : " << std::fixed << std::setprecision(6);
    for (float value : float_array)
      std::cout << value << " ";
    std::cout << std::endl;
  }
}

int main() {
  std::vector<int> vector{1, 2, 3, 4, 5, 6, 7};      // Dataset data
  std::vector<float> matrix(ADIM1 * ADIM2, -1.f);     // Attribute data
  int point = 1;                // Value of the scalar attribute
  std::string string = "ABCD";  // Value of the string attribute

  {
    // Create a file.
    file::File file = file::create(H5FILE_NAME, file::AccessFlags::Truncate);

    // Create the dataspace for the dataset and the dataset, and write the
    // data to it.
    node::Dataset dataset(file.root(), "Dataset", datatype::create<int>(),
                          dataspace::Simple({SIZE}));
    dataset.write(vector);

    // Create and write the array attribute.
    dataset.attributes.create(ANAME, datatype::create<float>(),
                              dataspace::Simple({ADIM1, ADIM2}))
        .write(matrix);

    // Create and write the scalar attribute.
    dataset.attributes.create("Integer attribute", datatype::create<int>(),
                              dataspace::Scalar())
        .write(point);

    // Create and write the string attribute: a null terminated string of
    // 5 characters.
    datatype::String atype = datatype::String::fixed(5);
    atype.padding(datatype::StringPad::NullTerm);
    dataset.attributes.create(ANAMES, atype, dataspace::Scalar())
        .write(string, atype);
  }

  // Reopen the file and the dataset.
  file::File file = file::open(H5FILE_NAME, file::AccessFlags::ReadOnly);
  node::Dataset dataset = file.root().get_dataset("Dataset");

  // Attach to the scalar attribute using attribute name, then read and
  // display its value.
  int point_out = 0;
  dataset.attributes["Integer attribute"].read(point_out);
  std::cout << "The value of the attribute \"Integer attribute\" is "
            << point_out << " " << std::endl;

  // Find string attribute by iterating through all attributes in creation
  // order, in increasing order of the index.
  dataset.attributes.iterator_config().index(IterationIndex::CreationOrder);
  dataset.attributes.iterator_config().order(IterationOrder::Increasing);
  for (size_t i = 0; i < dataset.attributes.size(); i++) {
    attribute::Attribute attr = dataset.attributes[i];
    if (attr.datatype().get_class() == datatype::Class::String) {
      std::string string_out;
      attr.read(string_out, attr.datatype(), true);
      std::cout << "Found string attribute; its index is " << i
                << " , value =   " << string_out << " " << std::endl;
    }
  }

  // Get attribute info by iterating through all attributes in name order.
  dataset.attributes.iterator_config().index(IterationIndex::Name);
  for (const attribute::Attribute &attr : dataset.attributes)
    attr_info(attr);

  return 0;
}
