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
//   Eugen Wintersberger <eugen.wintersberger@desy.de>
//   Martin Shetty <martin.shetty@esss.se>
// Created on: Aug 25, 2017
//
#include <h5cpp/dataspace/points.hpp>
#include <h5cpp/error/error.hpp>
#include <sstream>
#include <set>
#include <utility>

namespace hdf5
{
namespace dataspace
{

Points::Points(size_t rank)
    : Selection()
      , rank_(rank) {}


Points::Points(const std::vector<std::vector<hsize_t>>& coord_set)
{
  if (!coord_set.empty())
    rank_ = coord_set.front().size();
  add_set(coord_set);
}

size_t Points::rank() const
{
  return rank_;
}

size_t Points::points() const
{
  if (rank_)
    return coordinates_.size() / rank_;
  return 0;
}

void Points::add_set(const std::vector<std::vector<hsize_t>>& coord_set)
{
  for (const auto& coords : coord_set)
    add(coords);
}


void Points::add(const std::vector<hsize_t>& coords)
{
  if (coords.size() != rank_)
  {
    std::stringstream ss;
    ss << "Adding coordinate of rank=" << coords.size()
       << " to point selection of rank=" << rank_;
    throw (std::runtime_error(ss.str()));
  }
  coordinates_.insert(coordinates_.end(), coords.begin(), coords.end());
}

void Points::apply(const Dataspace& space,
                   SelectionOperation ops) const
{
  // H5Sselect_elements reads rank(space) coordinates for every point
  if (points() > 0)
  {
    int rank = H5Sget_simple_extent_ndims(static_cast<hid_t>(space));
    if (rank < 0)
    {
      error::Singleton::instance().throw_with_stack("Failure retrieving the rank of the dataspace "
                                                        "for a point selection");
    }
    if (rank_ != static_cast<size_t>(rank))
    {
      std::stringstream ss;
      ss << "Points of rank " << rank_ << " do not fit a dataspace of rank "
         << rank << "!";
      throw std::runtime_error(ss.str());
    }
  }
  if (0 > H5Sselect_elements(static_cast<hid_t>(space),
                             static_cast<H5S_seloper_t>(ops),
                             points(), coordinates_.data()))
  {
    error::Singleton::instance().throw_with_stack("Could not apply point selection to dataspace");
  }

}

SelectionType Points::type() const {
  return SelectionType::Points;
}

size_t Points::size() const {
  return points();
}

Dimensions Points::dimensions() const {
  size_t rnk = rank(); 
  if(rnk == 0)
    throw std::runtime_error("Cannot get coordinates for empty Points selection");
  Dimensions dims(rnk);
  std::vector<std::set<hsize_t>> uniqdim(rnk);
  
  for(size_t j = 0; j != coordinates_.size(); j++)
    uniqdim[j % rnk].insert(coordinates_[j]);
  for(Dimensions::size_type i = 0; i != dims.size(); i++)
    dims[i] = uniqdim[i].size();
  return dims;
}
  
Dataspace operator||(const Dataspace &space, const Points &selection)
{
  Dataspace new_space(space);
  new_space.selection(SelectionOperation::Set, selection);
  return new_space;
}

SelectionList operator+(const Points &a, const Points &b)
{
  SelectionList selections;
  append(selections, SelectionOperation::Set, a);
  append(selections, SelectionOperation::Append, b);
  return selections;
}

SelectionList &operator+(SelectionList &selections, const Points &b)
{
  return append(selections, SelectionOperation::Append, b);
}

SelectionList operator+(const SelectionList &selections, const Points &b)
{
  SelectionList result(selections);
  append(result, SelectionOperation::Append, b);
  return result;
}

SelectionList operator+(SelectionList &&selections, const Points &b)
{
  append(selections, SelectionOperation::Append, b);
  return std::move(selections);
}

SelectionList &operator+=(SelectionList &selections, const Points &b)
{
  return append(selections, SelectionOperation::Append, b);
}

} // namespace dataspace
} // namespace hdf5
