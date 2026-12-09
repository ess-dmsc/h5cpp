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
// Created on: Dec 9, 2026
//
// Writing and reading C++ enumerations as HDF5 enumeration types
//
#include <h5cpp/hdf5.hpp>
#include <h5cpp/contrib/nexus/ebool.hpp>
#include <cstdint>
#include <iostream>
#include <vector>

// a C++ enumeration with a fixed underlying type
enum class Color : std::uint8_t { Red = 0, Green = 1, Blue = 2 };

namespace hdf5 {
namespace datatype {

// the datatype trait maps the C++ enumeration to an HDF5 enumeration type
template <>
class TypeTrait<Color> {
 public:
  using TypeClass = Enum;

  static TypeClass create(const Color & = Color()) {
    // the base type is created from the underlying type, i.e. std::uint8_t
    auto type = Enum::create(Color());
    type.insert("RED", Color::Red);
    type.insert("GREEN", Color::Green);
    type.insert("BLUE", Color::Blue);
    return type;
  }

  static const TypeClass &get(const Color & = Color()) {
    static const TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

using namespace hdf5;

int main() {
  file::File f = file::create("enum_io.h5", file::AccessFlags::Truncate);
  node::Group root = f.root();

  // a dataset of enumeration values
  std::vector<Color> colors{Color::Red, Color::Blue, Color::Green, Color::Blue};
  node::Dataset dataset(root, "colors", datatype::create<Color>(),
                        dataspace::Simple({colors.size()}));
  dataset.write(colors);

  // a boolean attribute which h5py reads as numpy.bool
  dataset.attributes.create<datatype::EBool>("calibrated")
      .write(datatype::EBool::True);

  // reading the values back
  std::vector<Color> values(dataset.dataspace().size());
  dataset.read(values);
  std::cout << "values:";
  for (const auto &value : values)
    std::cout << " " << static_cast<int>(value);
  std::cout << std::endl;

  // inspecting the enumeration type stored in the file
  datatype::Enum type(dataset.datatype());
  std::cout << "enumeration with " << type.number_of_values()
            << " values:" << std::endl;
  for (size_t index = 0; index < type.number_of_values(); ++index)
    std::cout << "  " << type.name(index) << " = "
              << static_cast<int>(type.value<Color>(index)) << std::endl;
  std::cout << "BLUE = " << static_cast<int>(type.value<Color>("BLUE"))
            << std::endl;

  // reading the boolean attribute
  attribute::Attribute attribute = dataset.attributes["calibrated"];
  datatype::EBool calibrated = datatype::EBool::False;
  attribute.read(calibrated);
  std::cout << "calibrated: "
            << (calibrated == datatype::EBool::True ? "true" : "false")
            << ", is_bool: " << std::boolalpha
            << datatype::is_bool(datatype::Enum(attribute.datatype()))
            << std::endl;
  return 0;
}
