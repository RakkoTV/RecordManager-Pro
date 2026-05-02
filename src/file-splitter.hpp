#pragma once
#include "record-manager-pro.hpp"

extern "C" {
    void start_file_splitting(record_manager_data *data);
    void stop_file_splitting(record_manager_data *data);
    void check_split_conditions(record_manager_data *data);
}
