=====================
Working with datasets
=====================
.. _design-read-write:

Dataset creation
================

.. todo::

    There will be something like a :cpp:func:`create_dataset` method for 
    :cpp:class:`group_t`. However, the signature is not entirely determined
    yet. 

The only thing we have right now is some pseudocode

.. code-block:: cpp

    dataset_t dset = group.create_dataset(...);

Extending the size of a dataset
===============================

Provided that the dataset has a chunked layout one can alter its size.


.. todo:: 

    Not determined how the interface should look like. Maybe we should try to 
    stick to the API names as close as possible in order to avoid confusion 
    for people how know the C-API.

Datasets with external files
============================

The data of a contiguous dataset can be stored in raw binary files instead
of the HDF5 file, e.g. detector frames written by a camera.  The files are
appended to the dataset creation property list with
:cpp:func:`hdf5::property::DatasetCreationList::external` as segments with
an offset and a size in bytes.  The data in the files has to have the type
and the byte order of the dataset.

.. code-block:: cpp

    using namespace hdf5;

    // 2x3 uint32 values after a 16 byte header
    property::DatasetCreationList dcpl;
    dcpl.external("frames.raw", 16, 2 * 3 * sizeof(uint32_t));

    // relative file names are resolved in the directory of the HDF5 file
    property::DatasetAccessList dapl;
    dapl.efile_prefix("${ORIGIN}");

    node::Dataset dataset(file.root(), "data", datatype::create<uint32_t>(),
                          dataspace::Simple({2, 3}),
                          property::LinkCreationList(), dcpl, dapl);

    // opening the dataset later requires the prefix as well
    auto reopened = file.root().get_dataset("data", dapl);

Chunks and filters cannot be used with external files.  Only the first
dimension can be unlimited and only if the last file has an unlimited size,
see :cpp:class:`hdf5::property::ExternalFile`.  Without a prefix relative
names are resolved in the current working directory.

Reading and writing data
========================

To read and write an entire dataset use the :cpp:func:`read` and
:cpp:func:`write` methods (see also :ref:`design-read-write`). 


.. code-block:: cpp

    dataset_t dset = group["temperatures"];

    // the buffer has to provide memory for all elements of the dataset
    std::vector<double> temperatures(dset.dataspace().size());
    dset.read(temperatures);

    //or for writing
    dset.write(temperatures)

The data can also be read into a new instance, which is created for the size
of the dataset and returned. This is convenient for occasional reading, while
reading into an existing buffer avoids the allocation, e.g. for repeated
reading of data of the same size

.. code-block:: cpp

    auto temperatures = dset.read<std::vector<double>>();
    auto first_values = dset.read<std::vector<double>>(
                            hdf5::dataspace::Hyperslab{{0}, {10}});
    dataset_t count = group["count"];
    int number = count.read<int>();           // a scalar dataset

New instances are created by the :cpp:func:`allocate` function of the
dataspace trait of the type, e.g. a ``std::vector`` gets the number of
selected elements. Types without it, e.g. scalar types, are default
constructed. A user defined type which has to be sized for the data can
provide this function in its dataspace trait

.. code-block:: cpp

    static MyType allocate(const hdf5::dataspace::Dataspace &space)
    {
      return MyType(space.selection.size());
    }



Partial IO
----------

In many cases the the total amount of data stored in a single dataset might be
to large to fit in your machines memory. In such situations we have to read 
the data in smaller pieces. This can be done using partial IO. 

.. code-block:: cpp

    dataset_t dset = group["images"]; 
    dims_t cdims   = dset.current_dimensions();

    std::vector<uint16> frame(cdims[1]*cdims[2]);

    index_range_t rx(0,cdims[1]), ry(0,cdims[2]);

    for(size_t frame_index=0;frame_index<cdims[0];frame_index++)
    {

        //the dataset_t::operator()(....) uses a variadic template to 
        //gather all the indexes and returns an instance of hyperslab_t 
        //which by itself provides the read and write methods to 
        //read and write data to the selection determined by the hyperslab.
        dset(frame_index,r1,r2).read(frame);

        //do something with the frame
    }



Dataset container adapter
=========================

To simplify the above concept of looping along a particular dimension of 
a dataset one could use the :cpp:class:`container_adapter`

.. code-block:: cpp

    class container_adapter_t
    {
        public:
            using const_iterator = ...;

            hyperslab_t operator[](size_t index) const;
            hyperslab_t at(size_t index) const;

            size_t size() const;

            template<
                     typename T,
                     typename std::enable_if<!is_container<T>::value,int>::type=0
                    >
            void push_back(const T &value);

            template<
                     typename T,
                     typename = std::enable_if_t<is_container<T>::value>
                    >
            void push_back(const T &value);

            const_iterator begin() const;
            const_iterator end() const;
    };

The container adapter for datasets provides an STL compliant container
interface for a multidimensional dataset along one dimension. 

Reading data from 

.. code-block:: cpp

    using frame_t = std::vector<uint16_t>;

    h5::dataset_t d = group["detector_data"];

    //container adapter for dataset d along the first dimension
    container_adapter_t frames(d,0);
    frame_t frame;

    for(auto slab: frames)
    {
        //process the frame
        slab.read(frame);
    }

Appending data
--------------

The :cpp:class:`container_adapter` template also provides a
:cpp:func:`push_back` method.

.. code-block:: cpp

    using frame_t = std::vector<uint32_t>;

    h5::dataset_t d = group["detector_data"];
    container_adapter_t frames(d,0);
    frame_t data;

    while(measurement_running)
    {
        data = .....; //read some data
        frames.push_back(data);  //store data in the dataset
    }



Stream IO
=========

It would be nice to have something like IO streams for datasets. 

.. code-block:: cpp

    h5::dataset_t dataset = group["temperatures"]; 

    //create a new stream along the first dimension of a dataset
    h5::dataset_stream_t stream(dataset,0);

    while(measurement_running)
    {
        double temperature = read_temperature();
        stream<<temperature;
    }

Or the other way around for reading 

.. code-block:: cpp

    h5::dataset_t datset = group["temperature"];
    h5::dataset_stream_t stream(dataset,0);

    double temperature = 0.0;
    while(!stream.eof())
    {
        stream>>temperature;
    }

A possible implementation could be done based upon the
:cpp:class:`container_adapter_t` 

.. code-block:: cpp

    class dataset_stream_t
    {
        private:
            container_adapter _adapter;
            size_t _position;
        public:
            dataset_stream_t();

    };


