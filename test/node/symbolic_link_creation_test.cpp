//
// (c) Copyright 2017 DESY,ESS
//               2021 Eugen Wintersberger <eugen.wintersberger@gmail.com>
//
// This file is part of h5pp.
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
// Author: Eugen Wintersberger <eugen.wintersberger@gmail.com>
// Created on: Nov 20, 2017
//
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>

using hdf5::Path;
using hdf5::node::Group;
using hdf5::node::link;
using hdf5::node::Link;
using hdf5::node::LinkTarget;
using hdf5::property::LinkCreationList;
using namespace hdf5;

SCENARIO("testing symbolic link creation") {
  auto f = file::create("symbolic_link_creation_test.h5",
                        file::AccessFlags::Truncate);
  property::LinkCreationList lcpl;
  lcpl.enable_intermediate_group_creation();

  GIVEN("a group 'data' below the root group") {
    auto data = node::Group(f.root(), "data");
    THEN("we can create new linke to this group") {
      node::link(data, f.root(), Path("data_link"));
      auto l = f.root().links["data_link"];
      REQUIRE(l.type() == node::LinkType::Soft);
      REQUIRE(l.target().object_path() == Path("/data"));
    }
    AND_GIVEN("a second hierarchy of groups") {
      Group(f.root(), "/links/datalinks", lcpl);
      THEN("we can create a link from data into this group") {
        link(data, f.root(), "links/datalinks/new_link");
      }
    }
  }
}

/**
TEST_F(SymbolicLinkCreationTest, on_different_level) {
  Group data(file.root(), Path("data"));
  Group(file.root(), Path("links/datalinks"), lcpl);
  link(data, file.root(), Path("links/datalinks/new_data"));
  Link l = hdf5::node::get_node(file.root(), Path("links/datalinks/new_data"))
               .link();
  EXPECT_EQ(l.type(), hdf5::node::LinkType::Soft);
  EXPECT_EQ(l.target().object_path(), Path("/data"));
}
**/

SCENARIO("testing hard link creation") {
  auto f = file::create("hard_link_creation_test.h5",
                        file::AccessFlags::Truncate);
  property::LinkCreationList lcpl;
  lcpl.enable_intermediate_group_creation();
  const std::vector<int> data{1, 2, 3, 4};
  node::Dataset dataset(f.root(), "data", datatype::create<int>(),
                        dataspace::Simple{{data.size()}});
  dataset.write(data);
  Group links(f.root(), "links");

  GIVEN("a hard link to a dataset in another group") {
    node::hard_link(dataset, links, Path("data_link"));
    THEN("the new link is a hard link to the same object") {
      auto l = links.links["data_link"];
      REQUIRE(l.type() == node::LinkType::Hard);
      node::Dataset linked = links["data_link"];
      REQUIRE(linked.id() == dataset.id());
      std::vector<int> read(data.size());
      linked.read(read);
      REQUIRE(read == data);
    }
    AND_WHEN("the original link is removed") {
      node::remove(f.root(), Path("data"));
      THEN("the dataset can be read through the hard link") {
        REQUIRE_FALSE(f.root().links.exists("data"));
        node::Dataset linked = links["data_link"];
        std::vector<int> read(data.size());
        linked.read(read);
        REQUIRE(read == data);
      }
    }
    THEN("an existing link path fails") {
      REQUIRE_THROWS_AS(node::hard_link(dataset, links, Path("data_link")),
                        std::runtime_error);
    }
  }

  GIVEN("an absolute link path with intermediate groups") {
    node::hard_link(links, f.root(), Path("/a/b/links_link"), lcpl);
    THEN("the groups are created and the link refers to the group") {
      auto l = node::get_node(f.root(), Path("/a/b/links_link")).link();
      REQUIRE(l.type() == node::LinkType::Hard);
      Group group = node::get_node(f.root(), Path("/a/b/links_link"));
      REQUIRE(group.id() == links.id());
    }
    AND_THEN("intermediate groups are not created by default") {
      REQUIRE_THROWS_AS(
          node::hard_link(links, f.root(), Path("/c/d/links_link")),
          std::runtime_error);
    }
  }

  GIVEN("a target in another file") {
    auto f2 = file::create("hard_link_creation_test2.h5",
                           file::AccessFlags::Truncate);
    THEN("a hard link can't be created") {
      REQUIRE_THROWS_AS(node::hard_link(dataset, f2.root(), Path("data")),
                        std::runtime_error);
    }
  }
}
