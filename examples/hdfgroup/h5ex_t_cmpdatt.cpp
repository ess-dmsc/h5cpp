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
// h5cpp version of the HDF Group example h5ex_t_cmpdatt.c
// https://github.com/HDFGroup/hdf5/blob/develop/HDF5Examples/C/H5T/h5ex_t_cmpdatt.c
//
// This example shows how to read and write compound datatypes to attribute.
// The program first writes compound structures to attribute with a dataspace
// of DIM0, then closes the file.  Next, it reopens the file, reads back the
// data, and outputs it to the screen.
//
#include "h5ex_utils.hpp"
#include <cstddef>

using namespace hdf5;

static const char *const FILENAME = "h5ex_t_cmpdatt.h5";
static const char *const DATASET = "DS1";
static const char *const ATTRIBUTE = "A1";
static const size_t DIM0 = 4;

// The compound type of the example.  The location is a variable-length
// string, i.e. a pointer to the characters in memory.
struct Sensor {
  int serial_no;
  const char *location;
  double temperature;
  double pressure;
};

namespace hdf5 {
namespace datatype {

// The datatype trait describes the compound type in memory: the fields
// with their offsets in the structure and their memory datatypes.
template <>
class TypeTrait<Sensor> {
 public:
  using TypeClass = Compound;

  static TypeClass create(const Sensor & = Sensor()) {
    TypeClass type = TypeClass::create(sizeof(Sensor));
    type.insert("Serial number", offsetof(Sensor, serial_no),
                datatype::create<int>());
    type.insert("Location", offsetof(Sensor, location), String::variable());
    type.insert("Temperature (F)", offsetof(Sensor, temperature),
                datatype::create<double>());
    type.insert("Pressure (inHg)", offsetof(Sensor, pressure),
                datatype::create<double>());
    return type;
  }
  const static TypeClass &get(const Sensor & = Sensor()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

// Create the compound datatype for the file.  Because the standard types
// we are using for the file may have different sizes than the
// corresponding native types, we must manually calculate the offset of
// each member.
static datatype::Compound create_filetype() {
  datatype::Integer serial = datatype::create<std::int64_t>();
  serial.order(datatype::Order::BE);
  datatype::Float number = datatype::create<double>();
  number.order(datatype::Order::BE);
  size_t strsize = sizeof(hvl_t);

  datatype::Compound type = datatype::Compound::create(8 + strsize + 8 + 8);
  type.insert("Serial number", 0, serial);
  type.insert("Location", 8, datatype::String::variable());
  type.insert("Temperature (F)", 8 + strsize, number);
  type.insert("Pressure (inHg)", 8 + strsize + 8, number);
  return type;
}

int main() {
  // Initialize data.
  std::vector<Sensor> wdata{{1153, "Exterior (static)", 53.23, 24.57},
                            {1184, "Intake", 55.12, 22.95},
                            {1027, "Intake manifold", 103.55, 31.23},
                            {1313, "Exhaust manifold", 1252.89, 84.11}};
  if (wdata.size() != DIM0)
    return 1;
  {
    // Create a new file using the default properties.
    file::File file = file::create(FILENAME, file::AccessFlags::Truncate);

    // Create dataset with a null dataspace.
    node::Dataset dset(file.root(), DATASET, datatype::create<std::int32_t>(),
                       h5ex::null_dataspace());

    // Create the compound datatype for the file.  The memory datatype of
    // the data is given by the datatype trait of Sensor.
    datatype::Compound filetype = create_filetype();

    // Create the attribute and write the data to it.
    attribute::Attribute attr = dset.attributes.create(
        ATTRIBUTE, filetype, dataspace::Simple({DIM0}));
    attr.write(wdata);
  }

  // Now we begin the read section of this example.

  // Open file, dataset, and attribute.
  file::File file = file::open(FILENAME, file::AccessFlags::ReadOnly);
  node::Dataset dset = file.root().get_dataset(DATASET);
  attribute::Attribute attr = dset.attributes[ATTRIBUTE];

  // Get the dataspace and allocate memory for the read buffer.
  dataspace::Simple space = attr.dataspace();
  std::vector<Sensor> rdata(space.current_dimensions()[0]);

  // Read the data.
  attr.read(rdata);

  // Output the data to the screen.
  std::cout << std::fixed << std::setprecision(6);
  for (size_t i = 0; i < rdata.size(); i++) {
    std::cout << ATTRIBUTE << "[" << i << "]:" << std::endl;
    std::cout << "Serial number   : " << rdata[i].serial_no << std::endl;
    std::cout << "Location        : " << rdata[i].location << std::endl;
    std::cout << "Temperature (F) : " << rdata[i].temperature << std::endl;
    std::cout << "Pressure (inHg) : " << rdata[i].pressure << std::endl
              << std::endl;
  }

  // Reclaim the memory of the strings, which the HDF5 library allocated.
  h5ex::reclaim(datatype::create<Sensor>(), space, rdata);

  return 0;
}
