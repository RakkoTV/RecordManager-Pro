#pragma once
#include "record-manager-pro.hpp"

extern "C" {
    void upload_to_cloud(record_manager_data *data, const char *filepath);
    void configure_cloud_provider(record_manager_data *data);
}
