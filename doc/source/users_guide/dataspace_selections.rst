=======================
Working with selections
=======================

Selections in HDF5 allow the user to read or write only specific data to or 
from a file. This is particularly useful if the total size of a dataset 
is too large to fit into memory or only the specific data is required 
to performa particular action. 


.. figure:: ../images/hdf5_selections.svg
   :align: center
   :width: 60%
   
HDF5 provides two types of selections 

* *hyperslabs* (:cpp:class:`hdf5::dataspace::Hyperslab`) which are 
  multidimensional selections that maybe can be compared to the complex array 
  slicing and indexing features that numpy arrays allow in Python 
* *point selections* (:cpp:class:`hdf5::dataspace::Points`) which allow picking 
  individual elements from a dataset. 
  
All selections derive from :cpp:class:`hdf5::dataspace::Selection`. This 
class basically provides a single method to apply a selection on a dataspace. 

  
Furthermore, selections can be combined by means of operators. This allows 
the assembly of rather complex selections from simple ones. It is important to
note here that it is currently not possible to mix :cpp:class:`Points` and 
:cpp:class:`Hyperslab` selections. One reason for this is that each of the 
two classes uses a different set of operators for combination. 

Hyperslab selections
====================

Hyperslabs allow fairly complex multidimensional selections in a dataspace 
which are characterized by 4 quantities 

* *offset* the starting index of the hyperslab in the selection
* *block* the number of elements along each dimension of the original dataspace 
  in a signle block
* *count* the number of blocks along each dimension
* *stride* the step between each block including a size of the block

Lets have a look on the following example with a original dataspace of shape
(9,10). 

.. figure:: ../images/hyperslab_1.svg
   :align: center
   :width: 65% 
   
The selected elements are denoted by the red rectangles. Such a hyperslab would 
have the following parameters

* *offset* = [1,1]
* *block* = [1,2]
* *count* = [3,3]
* *stride* = [3,3]

To construct such a hyperslab you could use 

.. code-block:: cpp 

    dataspace::Simple space({9,10});
    Dimensions offset{1,1};
    Dimensions block{1,2};
    Dimensions count{3,3};
    Dimensions stride{3,3};
    dataspace::Hyperslab{offset,block,count,stride};
    
For details of how to manipulate or alter an instance of 
:cpp:class:`dataspace::Hyperslab` see the API documentation for details. 

As this is quite some code there are two more additional constructors 
which cover common but quite simplier selection scenarios. 
The first one covers the selection of a single contiguous region of data 
within the dataset. For our above example that could look somehow like this 

.. figure:: ../images/hyperslab_2.svg
   :align: center
   :width: 65%
   
For such a purpose there is a two argument constructor which takes only 
the *offset* and the *block* - everything else is set internally to 1

.. code-block:: cpp

    Dimensions offset{1,1};
    Dimensions block{4,5};
    dataspace::Hypeslab{offset,block};
    
In some applications domains such a selection would be called a 
*region of interest* or *ROI*. 
    
The second selection scenario is a number of blocks of size 1 along each 
dimension separated by a particular stride. 

.. figure:: ../images/hyperslab_3.svg
   :align: center
   :width: 65%
   
The constructor call for such a selection would look like this

.. code-block:: cpp

    Dimensions offset{1,1};
    Dimensions stride{3,4};
    Dimensions count{3,3};
    dataspace::Hyperslab{offset,count,stride};
    

Point selections
================

A point selection (:cpp:class:`Points`) selects individual elements of a
dataspace by their coordinates. It is created for the rank of the dataspace
and the points are added with :cpp:func:`add` or :cpp:func:`add_set`, or it is
created from a list of coordinates

.. code-block:: cpp

    using namespace hdf5;

    dataspace::Points points({{3, 4}, {0, 0}, {2, 1}});   // three points

    dataspace::Points column(2);                          // rank 2
    column.add({0, 2});
    column.add_set({{1, 2}, {2, 2}, {3, 2}});

:cpp:func:`points` returns the number of selected points. Point selections are
used for reading and writing like hyperslabs

.. code-block:: cpp

    std::vector<int> values(points.points());
    dataset.read(values, points);

    dataset.write(std::vector<int>(column.points(), -1), column);

Unlike hyperslabs, whose elements are read in the order in which they are
stored, the values of a point selection are read and written in the order of
the points, e.g. for a dataset with the values ``10*i + j`` the points above
give ``34 0 21``.

.. note::

    A single point written as ``Points({{i, j}})`` is ambiguous with the copy
    constructor of :cpp:class:`Points` for gcc older than 13.2 and msvc older
    than 19.39 (Visual Studio 2022 17.9). For these compilers create the
    selection with the rank and add the point, ``Points point(2);
    point.add({i, j});``, or give the type of the coordinates,
    ``Points(std::vector<std::vector<hsize_t>>{{i, j}})``.

Point selections are combined with the ``+`` operator, see
:ref:`selection-operators`.

The examples ``examples/point_selection.cpp`` and
``examples/read_dataset.cpp`` show point selections in complete programs.


Selection operations and containers
===================================

Point as well as hyperslab selections can be combined by means of different 
logical operations. All available operations for selections are represented 
by the :cpp:enum:`SelectionOperation` enumeration class. 
There are two independent sets of operations available for hyperslab and point
selections. 

For point selections there are two simple operations

+-----------+-----------------------------------------------+--------------------+-+
| operation | enumeration                                   | description        | |
+===========+===============================================+====================+=+
| append    | :cpp:enumerator:`SelectionOperation::Append`  | add a point to     | |
|           |                                               | to the end of the  | |
|           |                                               | list of points     | |
+-----------+-----------------------------------------------+--------------------+-+
| prepend   | :cpp:enumerator:`SelectionOperation::Prepend` | add a point to the | |
|           |                                               | beginning of the   | |
|           |                                               | list of points     | |
+-----------+-----------------------------------------------+--------------------+-+

It is crucial to understand that selection operators combine a new 
selection whith what is already selected in the dataspace. 
For hyperslab selections we have 

+-----------+--------------------------------------------+-----------------------+-+
| operation | enumeration                                | description           | |
+===========+============================================+=======================+=+
| *set*     | :cpp:enumerator:`SelectionOperation::Set`  | replace all previous  | |
|           |                                            | selections with the   | |
|           |                                            | current one.          | |
+-----------+--------------------------------------------+-----------------------+-+
| *or*      | :cpp:enumerator:`SelectionOperation::Or`   | select elements       | |
|           |                                            | which are in the      | |
|           |                                            | current or the        | |
|           |                                            | previous selection.   | |
+-----------+--------------------------------------------+-----------------------+-+
| *and*     | :cpp:enumerator:`SelectionOperation::And`  | select elements whcih | |
|           |                                            | are in the current    | |
|           |                                            | and the previous      | |
|           |                                            | selection.            | |
+-----------+--------------------------------------------+-----------------------+-+
| *xor*     | :cpp:enumerator:`SelectionOperation::XOr`  | select elements which | |
|           |                                            | are either in the     | |
|           |                                            | current or the        | |
|           |                                            | the previous          | |
|           |                                            | selection but on in   | |
|           |                                            | both.                 | |
+-----------+--------------------------------------------+-----------------------+-+
| *notB*    | :cpp:enumerator:`SelectionOperation::NotB` | select elements which | |
|           |                                            | are in the previous   | |
|           |                                            | but not in the        | |
|           |                                            | current selection.    | |
+-----------+--------------------------------------------+-----------------------+-+
| *notA*    | :cpp:enumerator:`SelectionOperation::NotA` | select elements which | |
|           |                                            | are in the current    | |
|           |                                            | but not in the        | |
|           |                                            | previous one.         | |
+-----------+--------------------------------------------+-----------------------+-+

.. todo::

   Add here some images showing how these operators work.

Selections can be stored along with their operations in a list for later usage. 
For this purpose *h5cpp* defines three utility types 

* :cpp:type:`Selection::SharedPointer` which is a smart-pointer to a 
  selection
* :cpp:type:`SelectionPair` whose first element is a
  :cpp:enum:`SelectionOperation` enumeration and its second is 
  :cpp:type:`Selection::SharedPointer` refering to the selection of 
  interest
* :cpp:class:`SelectionList` which is an STL list of 
  :cpp:type:`SelectionPair` instances. 
  
.. note::

    As selections use virtual functions to apply themselves to a given 
    dataspace we cannot simply store a value of :cpp:class:`Selection`. 
    We thus need a pointer to reference the particular selection.
    
    However, since we are using a smart pointer we never run into 
    troubles with resouce leaks. 
    
Consider this example 

.. code-block:: cpp

    dataspace::SelectionList selections;
    selections.push_back({dataspace::SelectionOperation::Set,
                          Selection::SharedPointer(new dataspace::Hyperslab({0,0},{100,100}))});
    selections.push_back({dataspace::SelectionOperation::Or,
                          Selection::SharedPointer(new dataspace::Hyperslab({200,129},{100,100}))});
                          
    dataspace::Simple space = ...;
    
    for(auto selection: selections)
        selection.selection->apply(space,selection.operation);

The same list can be created with operators, see :ref:`selection-operators`

.. code-block:: cpp

    auto selections = dataspace::Hyperslab({0,0},{100,100}) |
                      dataspace::Hyperslab({200,129},{100,100});
    
     
    
    
Applying a selection
====================

There are two interfaces which can be used to add a selection to an existing 
dataspace:

* the :cpp:class:`SelectionManager` interface provided by the public 
  :cpp:member:`selection` member of every :cpp:class:`Dataspace` instance
* by means of arithmetic operators. 

Furthermore, we have to distinguish between 

* *modifying* selection application where an existing dataspace is 
  modified 
* and *copying* application where a new dataspace with the selections 
  applied is created from an original one. 


Using the :cpp:class:`SelectionManager` interface
-------------------------------------------------

In order to apply a selection you can use the :cpp:class:`SelectionManager`
interface provided by a :cpp:class:`Dataspace` via the public member 
:cpp:member:`Dataspace::selection`.

.. figure:: ../images/hdf5_selection_manager.svg
   :align: center
   :width: 75%
   
A selection can be applied like this 

.. code-block:: cpp

   dataspace::Dataspace file_space = dataset.dataspace();
   dataspace::Hyperslab slab(...);
   file_space.selection(dataspace::SelectionOperation::Set,slab);
   
.. important::

   Both, :cpp:class:`Dataspace` and :cpp:class:`SelectionManager` have a 
   :cpp:func:`size` method. However, their return value is rather different. 
   If no selection is applied then both methods return the same value. 
   However, if a selection is applied :cpp:func:`Dataspace::size` still returns
   the total number of elements described by the dataspace while 
   :cpp:func:`SelectionManager::size` returns the number of selected elements. 
   
   .. code-block:: cpp
   
      dataspace::Simple space({1024});
      std::cout<<space.size()<<std::endl;           // would print 1024
      std::cout<<space.selection.size()<<std::endl; // would print 1024
      
      space.selection.none();
      std::cout<<space.size()<<std::endl;           // would print 1024
      std::cout<<space.selection.size()<<std::endl; // would print 0
      
Multiple selections can be applied onto a single dataspace. The way how 
the different selections are combined with each other to form the set of 
selected elements can be controlled by *selection operations* which 
are determined by the :cpp:enum:`SelectionOperation` enumerations.  

.. _selection-operators:

Operators
---------

Hyperslabs and point selections can be combined by operators into a
:cpp:type:`SelectionList`, and selections can be applied to a copy of a
dataspace with the ``||`` operator.

Hyperslabs are combined with

.. list-table::
   :header-rows: 1

   * - operator
     - operation
     - selected elements
   * - ``a | b``
     - :cpp:enumerator:`SelectionOperation::Or`
     - in ``a`` or in ``b``
   * - ``a & b``
     - :cpp:enumerator:`SelectionOperation::And`
     - in ``a`` and in ``b``
   * - ``a ^ b``
     - :cpp:enumerator:`SelectionOperation::XOr`
     - in either ``a`` or ``b``
   * - ``a - b``
     - :cpp:enumerator:`SelectionOperation::NotB`
     - in ``a`` but not in ``b``

and point selections with ``a + b``, which appends the points of ``b`` to the
points of ``a`` (:cpp:enumerator:`SelectionOperation::Append`). Hyperslabs
and point selections cannot be combined: the operators mixing them are
deleted, and adding a selection of the other kind to a list throws a
``std::runtime_error``.

The first selection of a list replaces the selection of the dataspace
(:cpp:enumerator:`SelectionOperation::Set`), the further selections are
combined with the result *from left to right*. Further selections are thus
added on the right side, e.g.

.. code-block:: cpp

    using namespace hdf5::dataspace;

    Hyperslab a{{0}, {6}};   // elements 0..5
    Hyperslab b{{4}, {6}};   // elements 4..9
    Hyperslab c{{2}, {3}};   // elements 2..4

    auto selections = (a | b) - c;            // elements 0, 1 and 5..9
    using Coordinates = std::vector<std::vector<hsize_t>>;
    auto points = Points(Coordinates{{1}, {3}}) +
                  Points(Coordinates{{7}});           // elements 1, 3, 7

As C++ evaluates ``a | b - c`` as ``a | (b - c)``, which cannot be expressed
by operations applied from left to right, such expressions do not compile and
parentheses are required.

The operators return a new selection list and don't change a selection list
on their left side. The compound assignment operators ``|=``, ``&=``, ``^=``,
``-=`` and ``+=`` add a selection to a list.

.. code-block:: cpp

    SelectionList selections;
    selections |= a;          // the first selection: Set
    selections -= c;          // elements 0, 1 and 5

The ``||`` operator creates a copy of a dataspace with a hyperslab, a point
selection or a selection list applied, which can be used for reading or
writing

.. code-block:: cpp

    auto file_space = dataset.dataspace() || (a | b) - c;
    dataset.read(data, datatype::create<int>(),
                 Simple({file_space.selection.size()}), file_space);
