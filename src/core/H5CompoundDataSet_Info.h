#pragma once

#include <stdio.h>
#include <format>
#include <iostream>
#include <hdf5.h>

template<typename T>
class H5CompoundDataSet_Info
{
public:
    H5CompoundDataSet_Info(std::string name) : id_name(name) {}
    void close() {
        if (dataspace_id >= 0)
            H5Dclose(dataspace_id);
        if (dataset_id >= 0)
            H5Dclose(dataset_id);

        dataspace_id = -1;
        dataset_id = -1;
    }

    void initialize(hid_t file_id) {
        // Open the RecordLog dataset
        dataset_id = H5Dopen(file_id, id_name.c_str(), H5P_DEFAULT);
        if (dataset_id < 0)
        {
            throw std::runtime_error(std::format("Unable to open dataset {}", id_name));
        }

        // Get the dataspace of the dataset
        dataspace_id = H5Dget_space(dataset_id);
        if (dataspace_id < 0)
        {
            throw std::runtime_error(std::format("Unable to get dataspace for dataset {}", id_name));
        }

        // Verify that the dataset is 1-dimensional
        int ndims = H5Sget_simple_extent_ndims(dataspace_id);
        if (ndims != 1)
        {
            throw std::runtime_error(std::format("Dataset {} is not 1-dimensional.", id_name));
        }

        initialize_compound_type();
    }

    void initialize_compound_type() {
    }

    void get_item(T &data, unsigned int index = 0) {
        // Select the specific entry to read
        hsize_t offset[1] = {(hsize_t)index};
        hsize_t count[1] = {1};
        H5Sselect_hyperslab(dataspace_id, H5S_SELECT_SET, offset, NULL, count, NULL);

        // Create a memory dataspace for a single entry
        hid_t memspace_id = H5Screate_simple(1, count, NULL);

        herr_t status = H5Dread(dataset_id, compound_type, memspace_id, dataspace_id, H5P_DEFAULT, &data);
        if (status < 0)
        {
            throw std::runtime_error(std::format("Unable to read entry at index {}", index));
        }
    }

    // TODO change this to be variable length with start, stop indices
    void read_data(std::vector<T> &data) {
        // Get the size of the dataset
        hsize_t dataset_size;
        H5Sget_simple_extent_dims(dataspace_id, &dataset_size, NULL);
        data.resize(dataset_size);

        // Read all entries at once
        herr_t status = H5Dread(dataset_id, compound_type, H5S_ALL, H5S_ALL, H5P_DEFAULT, data.data());
        if (status < 0) {
            throw std::runtime_error(std::format("Unable to read dataset {}", id_name));
        }
    }

    const std::string id_name;
    hid_t dataset_id = -1;
    hid_t dataspace_id = -1;
    hid_t compound_type = -1;
};