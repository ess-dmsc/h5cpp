.. _users-guide-enum:

==========================
Enumeration datatypes
==========================

An HDF5 enumeration type stores integer values together with a name for each
value. Programs reading the file, e.g. *h5py* or *h5dump*, show the names
instead of the numbers. In *h5cpp* enumeration types are represented by
:cpp:class:`hdf5::datatype::Enum`.

A complete program writing and reading enumerations is the
``examples/enum_io.cpp`` example.

Creating an enumeration type
============================

An enumeration type is created from a C++ enumeration with a fixed underlying
type, which determines the integer base type of the HDF5 type. The names are
added with :cpp:func:`insert`

.. code-block:: cpp

   enum class Color : std::uint8_t { Red = 0, Green = 1, Blue = 2 };

   auto type = hdf5::datatype::Enum::create(Color());
   type.insert("RED", Color::Red);
   type.insert("GREEN", Color::Green);
   type.insert("BLUE", Color::Blue);

Both plain enumerations with a fixed underlying type and ``enum class``
types can be used. An enumeration type for values which are not represented
by a C++ enumeration is created from an integer base type

.. code-block:: cpp

   auto type = hdf5::datatype::Enum::create_underlying(
                   hdf5::datatype::create<int>());
   type.insert_underlying("OFF", 0);
   type.insert_underlying("ON", 1);

Inspecting an enumeration type
==============================

:cpp:func:`number_of_values` returns the number of names, :cpp:func:`name`
the name at an index and :cpp:func:`value` the value at an index or of a name

.. code-block:: cpp

   for (size_t index = 0; index < type.number_of_values(); ++index)
     std::cout << type.name(index) << " = "
               << static_cast<int>(type.value<Color>(index)) << std::endl;

   Color blue = type.value<Color>("BLUE");

The type of a dataset or an attribute is converted to an enumeration type by
the constructor of :cpp:class:`Enum`, which throws ``std::runtime_error`` if
the type is not an enumeration. The values of an enumeration without a C++
enumeration are read with :cpp:func:`underlying_value`, whose argument has to
be of the integer base type, i.e. :cpp:func:`super`, of the enumeration

.. code-block:: cpp

   hdf5::node::Dataset dataset = ...;
   if (dataset.datatype().get_class() == hdf5::datatype::Class::Enum)
   {
     hdf5::datatype::Enum type(dataset.datatype());
     if (type.super() == hdf5::datatype::create<int>())
     {
       int value;
       type.underlying_value(0, value);   // value of the first name
     }
   }

Writing and reading C++ enumerations
====================================

To write and read C++ enumerations like other types, e.g. in a
``std::vector`` or as an attribute, a specialization of the datatype trait
:cpp:class:`hdf5::datatype::TypeTrait` creates the enumeration type

.. code-block:: cpp

   namespace hdf5 {
   namespace datatype {

   template <>
   class TypeTrait<Color> {
    public:
     using TypeClass = Enum;

     static TypeClass create(const Color & = Color()) {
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

   } // namespace datatype
   } // namespace hdf5

With this trait :cpp:func:`hdf5::datatype::create` provides the type and the
values are written and read as usual

.. code-block:: cpp

   std::vector<Color> colors{Color::Red, Color::Blue, Color::Green};
   hdf5::node::Dataset dataset(root, "colors",
                               hdf5::datatype::create<Color>(),
                               hdf5::dataspace::Simple({colors.size()}));
   dataset.write(colors);

   std::vector<Color> values(dataset.dataspace().size());
   dataset.read(values);

   dataset.attributes.create<Color>("background").write(Color::Blue);

.. note::

   HDF5 converts between enumeration types by their names. Values written
   with one enumeration type are read correctly into another enumeration
   type with the same names, even if the names have other numbers. Reading
   into an integer type provides the stored numbers.

Boolean values
==============

*h5py* stores boolean values as an enumeration with the names ``FALSE`` (0)
and ``TRUE`` (1) and an 8 bit integer base type. *h5cpp* provides this type
as :cpp:enum:`hdf5::datatype::EBool` with its trait in
``h5cpp/contrib/nexus/ebool.hpp``, which is not included by
``h5cpp/hdf5.hpp``

.. code-block:: cpp

   #include <h5cpp/contrib/nexus/ebool.hpp>

   dataset.attributes.create<hdf5::datatype::EBool>("calibrated")
       .write(hdf5::datatype::EBool::True);

:cpp:func:`hdf5::datatype::is_bool` checks if an enumeration type is such a
boolean type, e.g. of a dataset written by *h5py*.
