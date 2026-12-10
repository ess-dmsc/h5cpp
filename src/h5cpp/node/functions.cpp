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
// Author: Martin Shetty <martin.shetty@esss.se>
// Created on: Sep 9, 2017
//
#include <sstream>
#include <h5cpp/node/functions.hpp>
#include <h5cpp/property/property_class.hpp>
#include <h5cpp/core/object_id.hpp>

namespace hdf5 {
namespace node {

void copy(const Node &source, const Group& base, const Path &relative_path,
          const property::ObjectCopyList &ocpl,
          const property::LinkCreationList &lcpl)
{
  //what if relative_path is actually absolute?

  if (0 > H5Ocopy(static_cast<hid_t>(source.link().parent()), //parent
                  source.link().path().name().c_str(),        //object name
                  static_cast<hid_t>(base),                   //destination parent
                  static_cast<std::string>(relative_path).c_str(), //destination name
                  static_cast<hid_t>(ocpl),                   //object copy property list
                  static_cast<hid_t>(lcpl)))                  //link creation property list
  {
    std::stringstream ss;
    ss << "node::copy failed. Could not copy "
       << source.link() << " to "
       << base.link() << " / " << relative_path;
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void copy(const Node &source, const Group& destination,
          const property::ObjectCopyList &ocpl,
          const property::LinkCreationList &lcpl)
{
  copy(source, destination, source.link().path().name(), ocpl, lcpl);
}

void remove(const Group &base, const Path &object_path,
            const property::LinkAccessList &lapl)
{
  if (0 > H5Ldelete(static_cast<hid_t>(base),
                    static_cast<std::string>(object_path).c_str(),
                    static_cast<hid_t>(lapl)))
  {
    std::stringstream ss;
    ss << "node::remove failed. Could not remove"
       << base.link() << " / " << object_path;
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void remove(const Node &object,
            const property::LinkAccessList &lapl)
{
  remove(object.link().parent(), object.link().path().name(), lapl);
}

void move(const Node &source,
          const Group &base,
          const Path &relative_path,
          const property::LinkCreationList &lcpl,
          const property::LinkAccessList &lapl)
{
  auto name = static_cast<std::string>(relative_path);

  if (0 > H5Lmove(static_cast<hid_t>(source.link().parent()),
                  source.link().path().name().c_str(),
                  static_cast<hid_t>(base),
                  name.c_str(),
                  static_cast<hid_t>(lcpl),
                  static_cast<hid_t>(lapl)))
  {
    std::stringstream ss;
    ss << "node::move failed. Could not move "
       << source.link() << " to "
       << base.link() << " / " << relative_path;
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void move(const Node &source,
          const Group &destination,
          const property::LinkCreationList &lcpl,
          const property::LinkAccessList &lapl)
{
  move(source, destination, source.link().path().name(), lcpl, lapl);
}

void link(const fs::path &target_file,
          const Path &target_path,
          const Group &link_base,
          const Path &link_path,
          const property::LinkCreationList &lcpl,
          const property::LinkAccessList &lapl)
{
  if (0 > H5Lcreate_external(target_file.string().c_str(),
                             static_cast<std::string>(target_path).c_str(),
                             static_cast<hid_t>(get_real_base(link_base, link_path, lapl)),
                             link_path.name().c_str(),
                             static_cast<hid_t>(lcpl),
                             static_cast<hid_t>(lapl)))
  {
    std::stringstream ss;
    ss << "node::link (external) failed. "
       << link_base.link() << " / " << link_path
       << " -> "
       << target_file << " / " << target_path;
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void hard_link(const Node &target,
               const Group &link_base,
               const Path &link_path,
               const property::LinkCreationList &lcpl,
               const property::LinkAccessList &lapl)
{
  // HDF5 resolves the link path relative to the base group, i.e. it
  // creates missing intermediate groups if the creation list allows it
  if (0 > H5Lcreate_hard(
      static_cast<hid_t>(target), ".",
      static_cast<hid_t>(link_base),
      static_cast<std::string>(link_path).c_str(),
      static_cast<hid_t>(lcpl),
      static_cast<hid_t>(lapl)))
  {
    std::stringstream ss;
    ss << "node::hard_link failed. "
       << link_base.link() << " / " << link_path
       << " -> "
       << target.link();
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void link(const Path &target_path,
          const Group &link_base,
          const Path &link_path,
          const property::LinkCreationList &lcpl,
          const property::LinkAccessList &lapl)
{
  if (0 > H5Lcreate_soft(
      static_cast<std::string>(target_path).c_str(),
      static_cast<hid_t>(get_real_base(link_base, link_path, lapl)),
      link_path.name().c_str(),
      static_cast<hid_t>(lcpl),
      static_cast<hid_t>(lapl)))
  {
    std::stringstream ss;
    ss << "node::link (soft) failed. "
       << link_base.link() << " / " << link_path
       << " -> "
       << target_path;
    error::Singleton::instance().throw_with_stack(ss.str());
  }
}

void link(const Node &target,
          const Group &link_base,
          const Path &link_path,
          const property::LinkCreationList &lcpl,
          const property::LinkAccessList &lapl)
{
  //if target and link base are in different files create an external link
  if (target.id().file_number() != link_base.id().file_number())
  {
    link(target.id().file_name(), target.link().path(),
         link_base, link_path, lcpl, lapl);
  }
  //otherwise a local soft link
  else
  {
    link(target.link().path(),
         link_base, link_path, lcpl, lapl);
  }
}

Group get_real_base(const Group &base, const Path &path,
                    const property::LinkAccessList &lapl)
{
  Node real_base_node = get_node(base, path.parent(), lapl);

  if (real_base_node.type() != Type::Group)
  {
    std::stringstream ss;
    ss << "Node [" << real_base_node.link().path() << "] is not a group and thus"
       << " cannot be used as a base for link [" << path.name() << "]!";
    throw std::runtime_error(ss.str());
  }

  return Group(real_base_node);
}

Node get_node(const Group &base,const Path &node_path,const property::LinkAccessList &lapl)
{

  Group search_base(base);
  Path search_path(node_path);

  //if there is nothing to search we can simply return the base group
  if(node_path.size()==0 && !node_path.is_root())
    return base;

  //if the search path is the root node we just return the root node of the
  //search base
  if(node_path.is_root())
    return base.link().file().root();

  //if the path is absolute we have to change the base group and the search path
  if(node_path.absolute())
  {
    search_base = base.link().file().root();
    search_path = node_path;
    search_path.absolute(false); //make search path relative to root group

    //and start it all over again
    return get_node(search_base,search_path,lapl);
  }
  else
  {
    auto iter = search_path.begin(); //get the first path element
    Node result;
    if(search_base.nodes.exists(*iter,lapl))
    {
      // the link access property list is used for opening the node too,
      // e.g. for the prefix of external links
      result = search_base.nodes.get(*iter,lapl);

      search_path = Path(++iter,search_path.end());
      if(search_path.size()==0)
      {
        return result;
      }
      else
      {
        return get_node(Group(result),search_path,lapl);
      }
    }
    else
    {
      std::stringstream ss;
      ss<<"No node ["<<*iter<<"] below ["<<search_base.link().path()<<"]!";
      throw std::runtime_error(ss.str());
    }

  }

}

bool is_group(const Node &node)
{
  return node.type() == Type::Group;
}

bool is_dataset(const Node &node)
{
  return node.type() == Type::Dataset;
}

Group get_group(const Group &base,const Path &group_path,
                const property::LinkAccessList &lapl)
{
  Node n = get_node(base,group_path,lapl);
  if(!is_group(n))
  {
    std::stringstream ss;
    ss<<"Node ["<<n.link().path()<<"] is not a group!";
    throw std::runtime_error(ss.str());
  }

  return n;
}

Dataset get_dataset(const Group &base,const Path &dataset_path,
                    const property::LinkAccessList &lapl)
{
  // a dataset access property list, e.g. with the external file prefix or
  // the chunk cache, is applied by opening the dataset with H5Dopen.
  // The dataset is checked without opening it, since HDF5 refuses to open
  // a dataset which is already open with a different external file prefix.
  if(lapl.get_class() == property::kDatasetAccess)
  {
    Group parent = get_real_base(base,dataset_path,lapl);
    std::string name = dataset_path.name();
    Link link(parent.link().file(),parent.link().path(),name);

    if(!parent.links.exists(name,lapl) ||
       H5Oexists_by_name(static_cast<hid_t>(parent),name.c_str(),
                         static_cast<hid_t>(lapl)) <= 0)
    {
      std::stringstream ss;
      ss<<"No node ["<<name<<"] below ["<<parent.link().path()<<"]!";
      throw std::runtime_error(ss.str());
    }

    H5O_info_t_ info;
#if H5_VERSION_LE(1,10,2)
    if(H5Oget_info_by_name(static_cast<hid_t>(parent),name.c_str(),&info,
                           static_cast<hid_t>(lapl)) < 0)
#else
    if(H5Oget_info_by_name1(static_cast<hid_t>(parent),name.c_str(),&info,
                            static_cast<hid_t>(lapl)) < 0)
#endif
    {
      std::stringstream ss;
      ss<<"Failure retrieving the object type of ["<<link.path()<<"]!";
      error::Singleton::instance().throw_with_stack(ss.str());
    }
    if(info.type != H5O_TYPE_DATASET)
    {
      std::stringstream ss;
      ss<<"Node ["<<link.path()<<"] is not a dataset!";
      throw std::runtime_error(ss.str());
    }

    hid_t id = H5Dopen2(static_cast<hid_t>(parent),name.c_str(),
                        static_cast<hid_t>(lapl));
    if(id < 0)
    {
      std::stringstream ss;
      ss<<"Failure opening dataset ["<<link.path()
        <<"] with the dataset access property list!";
      error::Singleton::instance().throw_with_stack(ss.str());
    }
    return Dataset(Node(ObjectHandle(id),link));
  }

  Node n = get_node(base,dataset_path,lapl);
  if(!is_dataset(n))
  {
    std::stringstream ss;
    ss<<"Node ["<<n.link().path()<<"] is not a dataset!";
    throw std::runtime_error(ss.str());
  }

  return n;
}

} // namespace node
} // namespace hdf5




