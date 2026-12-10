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
#ifdef H5CPP_CATCH2_V2
#include <catch2/catch.hpp>
#else
#include <catch2/catch_all.hpp>
#endif
#include <h5cpp/hdf5.hpp>
#include <numeric>
#include <type_traits>
#include <utility>
#include <vector>

using namespace hdf5;
using namespace hdf5::dataspace;
using Ints = std::vector<int>;
using Coordinates = std::vector<std::vector<hsize_t>>;

// A single point written as Points({{7}}) is ambiguous with the copy
// constructor of Points for gcc < 13.2 and msvc < 19.39 (VS 2022 17.9),
// which consider the explicit Points(size_t rank) constructor for it.
// The coordinate type is given for these compilers.  Clang accepts it.

namespace {

// detection of the binary operators, e.g. of deleted ones
template <typename A, typename B, typename = void>
struct CanOr : std::false_type {};
template <typename A, typename B>
struct CanOr<A, B,
             std::void_t<decltype(std::declval<A>() | std::declval<B>())>>
    : std::true_type {};

template <typename A, typename B, typename = void>
struct CanMinus : std::false_type {};
template <typename A, typename B>
struct CanMinus<A, B,
                std::void_t<decltype(std::declval<A>() - std::declval<B>())>>
    : std::true_type {};

template <typename A, typename B, typename = void>
struct CanPlus : std::false_type {};
template <typename A, typename B>
struct CanPlus<A, B,
               std::void_t<decltype(std::declval<A>() + std::declval<B>())>>
    : std::true_type {};

// hyperslabs are combined with | & ^ -, point selections with +
static_assert(CanOr<const Hyperslab &, const Hyperslab &>::value, "");
static_assert(CanMinus<SelectionList, const Hyperslab &>::value, "");
static_assert(CanPlus<const Points &, const Points &>::value, "");
static_assert(CanPlus<SelectionList, const Points &>::value, "");
// no mixing of hyperslabs and points
static_assert(!CanOr<const Hyperslab &, const Points &>::value, "");
static_assert(!CanOr<const Points &, const Points &>::value, "");
static_assert(!CanPlus<const Hyperslab &, const Hyperslab &>::value, "");
static_assert(!CanPlus<const Hyperslab &, const Points &>::value, "");
static_assert(!CanOr<SelectionList, const Points &>::value, "");
static_assert(!CanPlus<SelectionList, const Hyperslab &>::value, "");
// operations are applied from left to right
static_assert(!CanOr<const Hyperslab &, SelectionList>::value, "");

//! dataset with the values 0, 1, ..., size-1
node::Dataset index_dataset(const file::File &f, const std::string &name,
                            const Dimensions &shape) {
  dataspace::Simple space(shape);
  node::Dataset dataset(f.root(), name, datatype::create<int>(), space);
  Ints data(static_cast<size_t>(space.size()));
  std::iota(data.begin(), data.end(), 0);
  dataset.write(data);
  return dataset;
}

//! values of the selected elements of an index dataset
Ints selected(node::Dataset &dataset, const Dataspace &file_space) {
  size_t size = file_space.selection.size();
  Ints data(size);
  if (size > 0)
    dataset.read(data, datatype::create<int>(), Simple({size}), file_space);
  return data;
}

Ints range(int first, int last) {
  Ints values(static_cast<size_t>(last - first));
  std::iota(values.begin(), values.end(), first);
  return values;
}

Ints join(Ints a, const Ints &b) {
  a.insert(a.end(), b.begin(), b.end());
  return a;
}

} // namespace

// the operators return new selection lists, also for named lists
#define H5CPP_RETURNS_VALUE(OP, B)                                          \
  static_assert(!std::is_reference<decltype(std::declval<SelectionList &>() \
                                                OP std::declval<B>())>::value, \
                "operator " #OP " must not return a reference")
H5CPP_RETURNS_VALUE(|, const Hyperslab &);
H5CPP_RETURNS_VALUE(&, const Hyperslab &);
H5CPP_RETURNS_VALUE(^, const Hyperslab &);
H5CPP_RETURNS_VALUE(-, const Hyperslab &);
H5CPP_RETURNS_VALUE(+, const Points &);
#undef H5CPP_RETURNS_VALUE

SCENARIO("combining hyperslabs with operators") {
  auto f = file::create("selection_operators_test.h5",
                        file::AccessFlags::Truncate);
  auto dataset = index_dataset(f, "data", {12});
  auto space = dataset.dataspace();
  Hyperslab a{{0}, {6}};  // 0..5
  Hyperslab b{{4}, {6}};  // 4..9
  Hyperslab c{{2}, {3}};  // 2..4

  THEN("| selects the elements of both hyperslabs") {
    REQUIRE(selected(dataset, space || (a | b)) == range(0, 10));
  }
  THEN("& selects the overlapping elements") {
    REQUIRE(selected(dataset, space || (a & b)) == range(4, 6));
  }
  THEN("^ selects the elements of only one hyperslab") {
    REQUIRE(selected(dataset, space || (a ^ b)) ==
            join(range(0, 4), range(6, 10)));
  }
  THEN("- selects the elements of the first hyperslab without the second") {
    REQUIRE(selected(dataset, space || (a - b)) == range(0, 4));
  }
  THEN("the operations are applied from left to right") {
    auto selections = (a | b) - c;
    REQUIRE(selections.size() == 3lu);
    REQUIRE(selections.front().operation == SelectionOperation::Set);
    REQUIRE(selections.back().operation == SelectionOperation::NotB);
    REQUIRE(selected(dataset, space || selections) ==
            join(range(0, 2), range(5, 10)));
  }
  THEN("hyperslabs can be chained") {
    auto selections = a | b | Hyperslab{{11}, {1}};
    REQUIRE(selections.size() == 3lu);
    REQUIRE(selected(dataset, space || selections) ==
            join(range(0, 10), {11}));
  }
  THEN("the operands are not changed") {
    auto selections = a - c;
    REQUIRE(selected(dataset, space || a) == range(0, 6));
    REQUIRE(selected(dataset, space || selections) ==
            join(range(0, 2), range(5, 6)));
  }

  GIVEN("a selection list") {
    auto selections = a | b;
    WHEN("combining it with hyperslabs") {
      auto without_c = selections - c;
      auto with_d = selections | Hyperslab{{11}, {1}};
      THEN("new lists are created") {
        REQUIRE(without_c.size() == 3lu);
        REQUIRE(selected(dataset, space || without_c) ==
                join(range(0, 2), range(5, 10)));
        REQUIRE(with_d.size() == 3lu);
        REQUIRE(selected(dataset, space || with_d) ==
                join(range(0, 10), {11}));
        AND_THEN("the list is not changed") {
          REQUIRE(selections.size() == 2lu);
          REQUIRE(selected(dataset, space || selections) == range(0, 10));
        }
      }
    }
    WHEN("using the compound assignment operators") {
      selections &= c;
      selections ^= Hyperslab{{0}, {12}};
      THEN("the hyperslabs are added to the list") {
        REQUIRE(selections.size() == 4lu);
        // (0..9 & 2..4) ^ 0..11
        REQUIRE(selected(dataset, space || selections) ==
                join(range(0, 2), range(5, 12)));
      }
    }
  }

  GIVEN("a constant selection list") {
    const SelectionList selections = a | b;
    WHEN("combining it with a hyperslab") {
      auto result = selections & c;
      THEN("a new list is created") {
        REQUIRE(selections.size() == 2lu);
        REQUIRE(result.size() == 3lu);
        // 0..9 & 2..4
        REQUIRE(selected(dataset, space || result) == range(2, 5));
      }
    }
  }

  GIVEN("an empty selection list") {
    SelectionList selections;
    WHEN("adding hyperslabs") {
      selections |= a;
      selections -= c;
      THEN("the first hyperslab replaces the selection of the dataspace") {
        REQUIRE(selections.front().operation == SelectionOperation::Set);
        REQUIRE(selected(dataset, space || selections) ==
                join(range(0, 2), range(5, 6)));
      }
    }
  }
}

SCENARIO("combining a named selection list with several hyperslabs") {
  auto f = file::create("selection_named_list_test.h5",
                        file::AccessFlags::Truncate);
  auto dataset = index_dataset(f, "data", {12});
  auto space = dataset.dataspace();
  Hyperslab a{{0}, {2}};  // 0, 1
  Hyperslab b{{3}, {2}};  // 3, 4
  Hyperslab c{{6}, {2}};  // 6, 7
  Hyperslab d{{9}, {2}};  // 9, 10

  GIVEN("a selection list of two hyperslabs") {
    SelectionList base = a | b;
    WHEN("combining it with one hyperslab after another") {
      auto with_c = base | c;
      auto with_d = base | d;
      THEN("the list is not changed") {
        REQUIRE(base.size() == 2lu);
        REQUIRE(selected(dataset, space || base) == Ints({0, 1, 3, 4}));
      }
      THEN("every result contains only its own hyperslab") {
        REQUIRE(with_c.size() == 3lu);
        REQUIRE(selected(dataset, space || with_c) ==
                Ints({0, 1, 3, 4, 6, 7}));
        REQUIRE(with_d.size() == 3lu);
        REQUIRE(selected(dataset, space || with_d) ==
                Ints({0, 1, 3, 4, 9, 10}));
      }
    }
    WHEN("using the compound assignment operator") {
      base |= c;
      auto with_d = base | d;
      THEN("only the compound assignment changes the list") {
        REQUIRE(base.size() == 3lu);
        REQUIRE(selected(dataset, space || base) == Ints({0, 1, 3, 4, 6, 7}));
        REQUIRE(selected(dataset, space || with_d) ==
                Ints({0, 1, 3, 4, 6, 7, 9, 10}));
      }
    }
  }
}

SCENARIO("combining two dimensional hyperslabs") {
  auto f = file::create("selection_operators_2d_test.h5",
                        file::AccessFlags::Truncate);
  auto dataset = index_dataset(f, "data", {4, 6});
  auto space = dataset.dataspace();
  Hyperslab rows{{0, 0}, {2, 6}};     // rows 0 and 1
  Hyperslab columns{{0, 0}, {4, 2}};  // columns 0 and 1

  THEN("the selections have the expected sizes") {
    REQUIRE((space || (rows | columns)).selection.size() == 16lu);
    REQUIRE((space || (rows & columns)).selection.size() == 4lu);
    REQUIRE((space || (rows ^ columns)).selection.size() == 12lu);
    REQUIRE((space || (rows - columns)).selection.size() == 8lu);
  }
  THEN("the overlap contains the elements of both hyperslabs") {
    REQUIRE(selected(dataset, space || (rows & columns)) ==
            Ints({0, 1, 6, 7}));
  }
  THEN("the selection can be used for reading with a view") {
    View view(space, rows - columns);
    REQUIRE(view.size() == 8lu);
  }
}

SCENARIO("combining point selections with operators") {
  auto f = file::create("selection_points_operators_test.h5",
                        file::AccessFlags::Truncate);
  auto dataset = index_dataset(f, "data", {12});
  auto space = dataset.dataspace();
  Points p1({{1}, {3}});
#if defined(__clang__) ||                                                   \
    (defined(__GNUC__) &&                                                   \
     (__GNUC__ > 13 || (__GNUC__ == 13 && __GNUC_MINOR__ >= 2))) ||         \
    (defined(_MSC_VER) && _MSC_VER >= 1939)
  Points p2({{7}});
#else
  Points p2(Coordinates{{7}});
#endif

  THEN("a point selection replaces the selection of a dataspace") {
    REQUIRE(selected(dataset, space || p1) == Ints({1, 3}));
  }
  THEN("+ appends the points in their order") {
    auto selections = p1 + p2;
    REQUIRE(selections.size() == 2lu);
    REQUIRE(selections.back().operation == SelectionOperation::Append);
    REQUIRE(selected(dataset, space || selections) == Ints({1, 3, 7}));
  }
  THEN("point selections can be chained") {
#if defined(__clang__) ||                                                   \
    (defined(__GNUC__) &&                                                   \
     (__GNUC__ > 13 || (__GNUC__ == 13 && __GNUC_MINOR__ >= 2))) ||         \
    (defined(_MSC_VER) && _MSC_VER >= 1939)
    auto selections = p1 + p2 + Points({{0}});
#else
    auto selections = p1 + p2 + Points(Coordinates{{0}});
#endif
    REQUIRE(selected(dataset, space || selections) == Ints({1, 3, 7, 0}));
  }
  THEN("+ doesn't change a list") {
    auto selections = p1 + p2;
    auto more = selections + p1;
    REQUIRE(more.size() == 3lu);
    REQUIRE(selections.size() == 2lu);
    REQUIRE(selected(dataset, space || selections) == Ints({1, 3, 7}));
  }
  THEN("+= appends points to a list") {
    SelectionList selections;
    selections += p2;
    selections += p1;
    REQUIRE(selections.front().operation == SelectionOperation::Set);
    REQUIRE(selected(dataset, space || selections) == Ints({7, 1, 3}));
  }
}

SCENARIO("hyperslabs and point selections are not mixed in a list") {
  Hyperslab a{{0}, {6}};
#if defined(__clang__) ||                                                   \
    (defined(__GNUC__) &&                                                   \
     (__GNUC__ > 13 || (__GNUC__ == 13 && __GNUC_MINOR__ >= 2))) ||         \
    (defined(_MSC_VER) && _MSC_VER >= 1939)
  Points p({{1}});
#else
  Points p(Coordinates{{1}});
#endif
  GIVEN("a list of point selections") {
#if defined(__clang__) ||                                                   \
    (defined(__GNUC__) &&                                                   \
     (__GNUC__ > 13 || (__GNUC__ == 13 && __GNUC_MINOR__ >= 2))) ||         \
    (defined(_MSC_VER) && _MSC_VER >= 1939)
    auto selections = p + Points({{2}});
#else
    auto selections = p + Points(Coordinates{{2}});
#endif
    THEN("a hyperslab cannot be added") {
      REQUIRE_THROWS_AS(selections | a, std::runtime_error);
      REQUIRE(selections.size() == 2lu);
    }
  }
  GIVEN("a list of hyperslabs") {
    auto selections = a | Hyperslab{{8}, {2}};
    THEN("points cannot be appended") {
      REQUIRE_THROWS_AS(selections += p, std::runtime_error);
      REQUIRE(selections.size() == 2lu);
    }
  }
}
