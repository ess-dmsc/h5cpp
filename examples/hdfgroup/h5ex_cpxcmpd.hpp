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
// Created on: Dec 14, 2026
//
// The complex compound datatypes and data of the HDF Group examples
// h5ex_t_cpxcmpd.c and h5ex_t_cpxcmpdatt.c
//
#pragma once

#include "h5ex_utils.hpp"
#include <cstddef>

namespace h5ex {

// The nested compound type.  The location is a variable-length string,
// i.e. a pointer to the characters in memory.
struct Sensor {
  int serial_no;
  const char *location;
  double temperature;
  double pressure;
};

// The enumerated type.
enum class Color : int { RED, GREEN, BLUE };

// The main compound type.  The sensors are a variable-length sequence, i.e.
// the length and the pointer (hvl_t) which the HDF5 library uses for
// variable-length data.  The references have the size of the HDF5
// references, so that they can be fields of a compound type.
struct Vehicle {
  hvl_t sensors;
  const char *name;
  Color color;
  double location[3];
  hdf5::node::ObjectReference group;
  hdf5::node::RegionReference surveyed_areas;
};

// The read type with the selected fields: the names of the vehicles and
// the locations of their sensors.  The sensors are read as a
// variable-length sequence of a compound type with the "Location" field
// only, i.e. of pointers to the strings.
struct ReadVehicle {
  hvl_t sensors;
  const char *name;
};

}  // namespace h5ex

namespace hdf5 {
namespace datatype {

// The datatype traits describe the compound types in memory: the fields
// with their offsets in the structures and their memory datatypes.
template <>
class TypeTrait<h5ex::Sensor> {
 public:
  using TypeClass = Compound;

  static TypeClass create(const h5ex::Sensor & = h5ex::Sensor()) {
    TypeClass type = TypeClass::create(sizeof(h5ex::Sensor));
    type.insert("Serial number", offsetof(h5ex::Sensor, serial_no),
                datatype::create<int>());
    type.insert("Location", offsetof(h5ex::Sensor, location),
                String::variable());
    type.insert("Temperature (F)", offsetof(h5ex::Sensor, temperature),
                datatype::create<double>());
    type.insert("Pressure (inHg)", offsetof(h5ex::Sensor, pressure),
                datatype::create<double>());
    return type;
  }
  const static TypeClass &get(const h5ex::Sensor & = h5ex::Sensor()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

template <>
class TypeTrait<h5ex::Color> {
 public:
  using TypeClass = Enum;

  static TypeClass create(const h5ex::Color & = h5ex::Color()) {
    TypeClass type = TypeClass::create(h5ex::Color());
    type.insert("Red", h5ex::Color::RED);
    type.insert("Green", h5ex::Color::GREEN);
    type.insert("Blue", h5ex::Color::BLUE);
    return type;
  }
  const static TypeClass &get(const h5ex::Color & = h5ex::Color()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

template <>
class TypeTrait<h5ex::Vehicle> {
 public:
  using TypeClass = Compound;

  static TypeClass create(const h5ex::Vehicle & = h5ex::Vehicle()) {
    TypeClass type = TypeClass::create(sizeof(h5ex::Vehicle));
    type.insert("Sensors", offsetof(h5ex::Vehicle, sensors),
                VLengthArray::create(datatype::create<h5ex::Sensor>()));
    type.insert("Name", offsetof(h5ex::Vehicle, name), String::variable());
    type.insert("Color", offsetof(h5ex::Vehicle, color),
                datatype::create<h5ex::Color>());
    type.insert("Location", offsetof(h5ex::Vehicle, location),
                Array::create(datatype::create<double>(), {3}));
    type.insert("Group", offsetof(h5ex::Vehicle, group),
                datatype::create<node::ObjectReference>());
    type.insert("Surveyed areas", offsetof(h5ex::Vehicle, surveyed_areas),
                datatype::create<node::RegionReference>());
    return type;
  }
  const static TypeClass &get(const h5ex::Vehicle & = h5ex::Vehicle()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

template <>
class TypeTrait<h5ex::ReadVehicle> {
 public:
  using TypeClass = Compound;

  static TypeClass create(const h5ex::ReadVehicle & = h5ex::ReadVehicle()) {
    Compound sensor = Compound::create(sizeof(const char *));
    sensor.insert("Location", 0, String::variable());

    TypeClass type = TypeClass::create(sizeof(h5ex::ReadVehicle));
    type.insert("Sensors", offsetof(h5ex::ReadVehicle, sensors),
                VLengthArray::create(sensor));
    type.insert("Name", offsetof(h5ex::ReadVehicle, name),
                String::variable());
    return type;
  }
  const static TypeClass &get(
      const h5ex::ReadVehicle & = h5ex::ReadVehicle()) {
    const static TypeClass &cref_ = create();
    return cref_;
  }
};

}  // namespace datatype
}  // namespace hdf5

namespace h5ex {

// The vehicles of the examples.  The constructor creates the dataset and
// the groups to which they refer.
struct Vehicles {
  std::vector<Sensor> airplane_sensors;
  std::vector<Sensor> automobile_sensors;
  std::vector<Vehicle> wdata;

  explicit Vehicles(const hdf5::node::Group &root) {
    using namespace hdf5;

    // Create dataset to use for region references.
    std::vector<double> wdata2(32 * 32);
    for (size_t i = 0; i < 32; i++)
      for (size_t j = 0; j < 32; j++)
        wdata2[i * 32 + j] = 70. + 0.1 * (i - 16.) + 0.1 * (j - 16.);
    node::Dataset ambient(root, "Ambient_Temperature",
                          datatype::create<double>(),
                          dataspace::Simple({32, 32}));
    ambient.write(wdata2);

    // Create groups to use for object references.
    node::Group land = root.create_group("Land_Vehicles");
    node::Group air = root.create_group("Air_Vehicles");

    // Initialize variable-length compound in the first data element.
    airplane_sensors = {{1153, "Exterior (static)", 53.23, 24.57},
                        {1184, "Intake", 55.12, 22.95},
                        {1027, "Intake manifold", 103.55, 31.23},
                        {1313, "Exhaust manifold", 1252.89, 84.11}};

    // Initialize other fields in the first data element.
    Vehicle airplane;
    airplane.sensors = hvl_t{airplane_sensors.size(), airplane_sensors.data()};
    airplane.name = "Airplane";
    airplane.color = Color::GREEN;
    airplane.location[0] = -103234.21;
    airplane.location[1] = 422638.78;
    airplane.location[2] = 5996.43;
    airplane.group = node::ObjectReference(air);
    airplane.surveyed_areas = node::RegionReference(
        ambient, dataspace::Points({{3, 2}, {3, 3}, {4, 4}}));

    // Initialize variable-length compound in the second data element.
    automobile_sensors = {{3244, "Roof", 83.82, 29.92}};

    // Initialize other fields in the second data element.  The hyperslab
    // has the offset, count and stride of the C example.
    Vehicle automobile;
    automobile.sensors =
        hvl_t{automobile_sensors.size(), automobile_sensors.data()};
    automobile.name = "Automobile";
    automobile.color = Color::RED;
    automobile.location[0] = 326734.36;
    automobile.location[1] = 221568.23;
    automobile.location[2] = 432.36;
    automobile.group = node::ObjectReference(land);
    automobile.surveyed_areas = node::RegionReference(
        ambient, dataspace::Hyperslab({8, 26}, {4, 3}, {1, 1}));

    wdata = {airplane, automobile};
  }
};

// Output the names of the vehicles and the locations of their sensors.
inline void print(const std::string &name,
                  const std::vector<ReadVehicle> &rdata) {
  for (size_t i = 0; i < rdata.size(); i++) {
    std::cout << name << "[" << i << "]:" << std::endl;
    std::cout << "   Vehicle name :" << std::endl
              << "      " << rdata[i].name << std::endl;
    std::cout << "   Sensor locations :" << std::endl;
    const char *const *locations =
        static_cast<const char *const *>(rdata[i].sensors.p);
    for (size_t j = 0; j < rdata[i].sensors.len; j++)
      std::cout << "      " << locations[j] << std::endl;
  }
}

}  // namespace h5ex
