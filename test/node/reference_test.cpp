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
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <numeric>
#include <vector>

using namespace hdf5;
using Ints = std::vector<int>;

SCENARIO("object references") {
  auto f = file::create("object_reference_test.h5",
                        file::AccessFlags::Truncate);
  auto root = f.root();
  auto group = root.create_group("group");
  node::Dataset dataset(group, "data", datatype::create<int>(),
                        dataspace::Simple({4}));

  GIVEN("a null reference") {
    node::ObjectReference ref;
    THEN("it does not point to an object") {
      REQUIRE(ref.is_null());
      REQUIRE(ref == node::ObjectReference());
      REQUIRE_THROWS_AS(ref.dereference(root), std::runtime_error);
      REQUIRE_THROWS_AS(ref.type(root), std::runtime_error);
      REQUIRE_THROWS_AS(ref.path(root), std::runtime_error);
    }
  }

  GIVEN("references to a group and to a dataset") {
    node::ObjectReference gref(group);
    node::ObjectReference dref(dataset);
    THEN("they point to the objects") {
      REQUIRE_FALSE(gref.is_null());
      REQUIRE(gref != dref);
      REQUIRE(gref == node::ObjectReference(group));
      REQUIRE(gref.type(root) == node::NodeType::Group);
      REQUIRE(dref.type(root) == node::NodeType::Dataset);
      REQUIRE(gref.path(root) == Path("/group"));
      REQUIRE(dref.path(dataset) == Path("/group/data"));
    }
    THEN("they can be dereferenced") {
      node::Node node = dref.dereference(root);
      REQUIRE(node.type() == node::NodeType::Dataset);
      REQUIRE(node.link().path() == Path("/group/data"));
      REQUIRE(node.id() == dataset.id());
      node::Group opened(gref.dereference(dataset));
      REQUIRE(opened.nodes.exists("data"));
    }
    THEN("a reference can be created with a path") {
      REQUIRE(node::ObjectReference(root, Path("group/data")) == dref);
      REQUIRE(node::ObjectReference(group, Path("data")) == dref);
      REQUIRE_THROWS_AS(node::ObjectReference(root, Path("missing")),
                        std::runtime_error);
    }
  }

  GIVEN("a dataset and an attribute of object references") {
    std::vector<node::ObjectReference> refs{node::ObjectReference(group),
                                            node::ObjectReference(dataset),
                                            node::ObjectReference()};
    node::Dataset rdset(root, "refs",
                        datatype::create<node::ObjectReference>(),
                        dataspace::Simple({refs.size()}));
    rdset.write(refs);
    auto attr = root.attributes.create<node::ObjectReference>("refs", {3});
    attr.write(refs);

    THEN("the datatype is H5T_STD_REF_OBJ") {
      REQUIRE(rdset.datatype().get_class() == datatype::Class::Reference);
      REQUIRE(H5Tequal(static_cast<hid_t>(rdset.datatype()),
                       H5T_STD_REF_OBJ) > 0);
    }
    THEN("the references are read back") {
      std::vector<node::ObjectReference> read(refs.size());
      rdset.read(read);
      REQUIRE(read == refs);
      REQUIRE(read[1].dereference(rdset).link().path() ==
              Path("/group/data"));
      REQUIRE(read[2].is_null());
      std::vector<node::ObjectReference> aread(refs.size());
      attr.read(aread);
      REQUIRE(aread == refs);
    }
    THEN("a single reference is read and written") {
      node::ObjectReference single;
      rdset.read(single, dataspace::Hyperslab({1}, {1}));
      REQUIRE(single == refs[1]);
    }
  }
}

SCENARIO("references to objects in a reopened file") {
  {
    auto f = file::create("object_reference_reopen.h5",
                          file::AccessFlags::Truncate);
    auto root = f.root();
    auto group = root.create_group("group");
    node::Dataset refs(root, "refs",
                       datatype::create<node::ObjectReference>(),
                       dataspace::Scalar());
    refs.write(node::ObjectReference(group));
  }
  auto f = file::open("object_reference_reopen.h5",
                      file::AccessFlags::ReadOnly);
  auto refs = f.root().get_dataset("refs");
  node::ObjectReference ref;
  refs.read(ref);
  REQUIRE(ref.type(refs) == node::NodeType::Group);
  REQUIRE(ref.dereference(refs).link().path() == Path("/group"));
}

SCENARIO("region references") {
  auto f = file::create("region_reference_test.h5",
                        file::AccessFlags::Truncate);
  auto root = f.root();
  node::Dataset dataset(root, "data", datatype::create<int>(),
                        dataspace::Simple({4, 6}));
  Ints data(24);
  std::iota(data.begin(), data.end(), 0);
  dataset.write(data);

  GIVEN("a null reference") {
    node::RegionReference ref;
    THEN("it does not point to a region") {
      REQUIRE(ref.is_null());
      REQUIRE_THROWS_AS(ref.dereference(root), std::runtime_error);
      REQUIRE_THROWS_AS(ref.selection(root), std::runtime_error);
      REQUIRE_THROWS_AS(ref.path(root), std::runtime_error);
    }
  }

  GIVEN("a reference to a hyperslab") {
    node::RegionReference ref(dataset, dataspace::Hyperslab({1, 2}, {2, 3}));
    THEN("the region can be read") {
      REQUIRE_FALSE(ref.is_null());
      REQUIRE(ref.path(root) == Path("/data"));
      node::Dataset referenced = ref.dereference(root);
      REQUIRE(referenced.link().path() == Path("/data"));
      dataspace::Dataspace selection = ref.selection(root);
      REQUIRE(selection.selection.size() == 6lu);
      Ints read(6);
      referenced.read(read, datatype::create<int>(),
                      dataspace::Simple({6}), selection);
      REQUIRE(read == Ints({8, 9, 10, 14, 15, 16}));
    }
  }

  GIVEN("a reference to points") {
    using Coordinates = std::vector<std::vector<hsize_t>>;
    node::RegionReference ref(
        dataset, dataspace::Points(Coordinates{{0, 0}, {3, 5}}));
    THEN("the points can be read") {
      dataspace::Dataspace selection = ref.selection(dataset);
      REQUIRE(selection.selection.type() == dataspace::SelectionType::Points);
      Ints read(2);
      dataset.read(read, datatype::create<int>(), dataspace::Simple({2}),
                   selection);
      REQUIRE(read == Ints({0, 23}));
    }
  }

  GIVEN("a reference created with a dataspace") {
    dataspace::Dataspace space = dataset.dataspace();
    space.selection(dataspace::SelectionOperation::Set,
                    dataspace::Hyperslab({0, 0}, {1, 6}));
    node::RegionReference ref(dataset, space);
    THEN("it selects the same elements") {
      REQUIRE(ref.selection(root).selection.size() == 6lu);
    }
  }

  GIVEN("a dataset and an attribute of region references") {
    std::vector<node::RegionReference> refs{
        node::RegionReference(dataset, dataspace::Hyperslab({0, 0}, {1, 6})),
        node::RegionReference(dataset, dataspace::Hyperslab({0, 5}, {4, 1}))};
    node::Dataset rdset(root, "regions",
                        datatype::create<node::RegionReference>(),
                        dataspace::Simple({refs.size()}));
    rdset.write(refs);
    auto attr = rdset.attributes.create<node::RegionReference>("regions", {2});
    attr.write(refs);

    THEN("the datatype is H5T_STD_REF_DSETREG") {
      REQUIRE(H5Tequal(static_cast<hid_t>(rdset.datatype()),
                       H5T_STD_REF_DSETREG) > 0);
    }
    THEN("the references are read back") {
      std::vector<node::RegionReference> read(refs.size());
      rdset.read(read);
      REQUIRE(read == refs);
      Ints column(4);
      dataset.read(column, datatype::create<int>(), dataspace::Simple({4}),
                   read[1].selection(rdset));
      REQUIRE(column == Ints({5, 11, 17, 23}));
      std::vector<node::RegionReference> aread(refs.size());
      attr.read(aread);
      REQUIRE(aread == refs);
    }
  }
}
