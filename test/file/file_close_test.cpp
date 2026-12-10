//
// (c) Copyright 2017 DESY,ESS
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
// Authors:
//   Jan Kotanski <jan.kotanski@desy.de>
// Created on: Jul 06, 2018
//

#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/core/filesystem.hpp>
#include <h5cpp/file/functions.hpp>
#include <h5cpp/hdf5.hpp>
#include <h5cpp/node/group.hpp>
#include <string>
#include <h5cpp/contrib/stl/stl.hpp>
#ifndef _WIN32
#include <csignal>
#include <sys/resource.h>
#endif

using namespace hdf5;

#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wexit-time-destructors"
#pragma clang diagnostic ignored "-Wglobal-constructors"
#endif
namespace { 
static const std::string filename = "file_close_test.h5";

#ifndef _WIN32
//!
//! \brief limits the size of written files, i.e. writes beyond the limit fail
//!
//! The previous limit is restored by the destructor.
//!
class FileSizeLimit {
 public:
  explicit FileSizeLimit(rlim_t size) {
    // writes beyond the limit fail with EFBIG instead of the SIGXFSZ signal
    handler_ = std::signal(SIGXFSZ, SIG_IGN);
    getrlimit(RLIMIT_FSIZE, &old_);
    struct rlimit limit = old_;
    limit.rlim_cur = size;
    setrlimit(RLIMIT_FSIZE, &limit);
  }
  FileSizeLimit(const FileSizeLimit &) = delete;
  FileSizeLimit &operator=(const FileSizeLimit &) = delete;
  ~FileSizeLimit() { restore(); }

  void restore() {
    if (active_) {
      setrlimit(RLIMIT_FSIZE, &old_);
      std::signal(SIGXFSZ, handler_);
      active_ = false;
    }
  }

 private:
  struct rlimit old_;
  void (*handler_)(int);
  bool active_ = true;
};
#endif
}
#ifdef __clang__
#pragma clang diagnostic pop
#endif

SCENARIO("Closing file") {
  {
    hdf5::property::FileAccessList fapl;
    hdf5::property::FileCreationList fcpl;
    auto f =
        file::create(filename, file::AccessFlags::Truncate, fcpl, fapl);
    f.root()
        .attributes
        .create("HDF5_version", datatype::create<std::string>(),
                dataspace::Scalar())
        .write(std::string("1.0.0"));
  }

  GIVEN("A strong closing policy") {
    hdf5::property::FileAccessList fapl;
    fapl.close_degree(hdf5::property::CloseDegree::Strong);
    REQUIRE(fapl.close_degree() == hdf5::property::CloseDegree::Strong);
    THEN("the all remaining objects will be close along with the file") {
      auto file = hdf5::file::open(filename,
                                   hdf5::file::AccessFlags::ReadOnly, fapl);
      auto root_group = file.root();

      auto attr = root_group.attributes[0];
      REQUIRE(file.count_open_objects(file::SearchFlags::All) == 3u);

      // with CloseDegree::Strong it closes also root_group and attr
      REQUIRE_NOTHROW(file.close());
      REQUIRE_FALSE(root_group.is_valid());
      REQUIRE_FALSE(attr.is_valid());
      REQUIRE_FALSE(file.is_valid());

      // everything is close so file can be reopen in a different mode, i.e.
      // READWRITE
      REQUIRE_NOTHROW(
          hdf5::file::open(filename, hdf5::file::AccessFlags::ReadWrite));
    }
  }

  GIVEN("the default closing policy") {
    hdf5::property::FileAccessList fapl;
    REQUIRE(fapl.close_degree() == hdf5::property::CloseDegree::Default);
    auto file = hdf5::file::open(filename,
                                 hdf5::file::AccessFlags::ReadOnly, fapl);
    auto root_group = file.root();

    auto attr = root_group.attributes[0];
    REQUIRE(file.count_open_objects(file::SearchFlags::All) == 3ul);

    // without CloseDegree::Strong root_group and attr are still open
    REQUIRE_NOTHROW(file.close());
    REQUIRE(root_group.is_valid());
    REQUIRE(attr.is_valid());

    // file cannot be reopen in a different mode, i.e. READWRITE
    REQUIRE_THROWS_AS(
        hdf5::file::open(filename, hdf5::file::AccessFlags::ReadWrite),
        std::runtime_error);
  }
}


SCENARIO("Closing files with several copies") {
  GIVEN("a file with a strong closing policy") {
    hdf5::property::FileAccessList fapl;
    fapl.close_degree(hdf5::property::CloseDegree::Strong);
    auto file = file::create("file_close_copies_test.h5",
                             file::AccessFlags::Truncate,
                             hdf5::property::FileCreationList(), fapl);
    hid_t id = static_cast<hid_t>(file);
    // every node keeps a copy of the file in its link
    auto group = file.root().create_group("data");
    auto subgroup = group.create_group("sub");
    file::File copy = file;
    REQUIRE(H5Iget_ref(id) > 1);
    THEN("closing the file closes all the copies") {
      REQUIRE_NOTHROW(file.close());
      REQUIRE(H5Iget_type(id) == H5I_BADID);
      REQUIRE_FALSE(file.is_valid());
      REQUIRE_FALSE(copy.is_valid());
      REQUIRE_FALSE(group.is_valid());
      REQUIRE_FALSE(subgroup.is_valid());
      AND_THEN("the file can be opened in another mode") {
        auto rw = file::open("file_close_copies_test.h5",
                             file::AccessFlags::ReadWrite);
        REQUIRE(rw.root().nodes.exists("data"));
      }
    }
  }
}

SCENARIO("Closing files which are not open") {
  GIVEN("a default constructed file") {
    file::File file;
    THEN("closing it fails") {
      REQUIRE_THROWS_AS(file.close(), std::runtime_error);
    }
  }
  GIVEN("a closed file") {
    auto file = file::create("file_close_closed_test.h5",
                             file::AccessFlags::Truncate);
    file.close();
    THEN("closing it again fails") {
      REQUIRE_THROWS_AS(file.close(), std::runtime_error);
    }
  }
}

#ifndef _WIN32
SCENARIO("Flushing a file which cannot be written") {
  GIVEN("a file in memory with a backing store and a strong closing policy") {
    hdf5::property::FileAccessList fapl;
    fapl.close_degree(hdf5::property::CloseDegree::Strong);
    file::MemoryDriver(1024, true)(fapl);
    auto file = file::create("file_flush_failure_test.h5",
                             file::AccessFlags::Truncate,
                             hdf5::property::FileCreationList(), fapl);
    auto root_group = file.root();
    root_group.create_group("data");

    WHEN("the backing store cannot be written") {
      FileSizeLimit limit(0);
      THEN("flushing the file fails") {
        REQUIRE_THROWS_AS(file.flush(file::Scope::Global),
                          std::runtime_error);
        AND_THEN("the file is closed when it can be written") {
          limit.restore();
          REQUIRE(root_group.is_valid());
          REQUIRE_NOTHROW(file.close());
          REQUIRE_FALSE(root_group.is_valid());
          auto read = file::open("file_flush_failure_test.h5",
                                 file::AccessFlags::ReadOnly);
          REQUIRE(read.root().nodes.exists("data"));
        }
      }
    }
  }
}
#endif

// With HDF5 < 1.14 a failed H5Fclose leaves a dangling file identifier
// (H5F__dest frees the file struct, H5I keeps the ID), so any later use of
// it crashes; the test therefore runs only with HDF5 >= 1.14.
#if !defined(_WIN32) && H5_VERSION_GE(1, 14, 0)
SCENARIO("Closing a file which cannot be flushed") {
  GIVEN("a file in memory with a backing store and a strong closing policy") {
    hdf5::property::FileAccessList fapl;
    fapl.close_degree(hdf5::property::CloseDegree::Strong);
    // the data are written to the backing store when the file is closed
    file::MemoryDriver(1024, true)(fapl);
    auto file = file::create("file_close_failure_test.h5",
                             file::AccessFlags::Truncate,
                             hdf5::property::FileCreationList(), fapl);
    auto root_group = file.root();
    root_group.create_group("data");

    WHEN("the backing store cannot be written") {
      FileSizeLimit limit(0);
      THEN("closing the file fails") {
        // H5Fclose fails and the file identifier stays valid, a next
        // H5Fclose releases the identifier but the data are not written
        REQUIRE_THROWS_AS(file.close(), std::runtime_error);
        limit.restore();
      }
    }
  }
}
#endif
