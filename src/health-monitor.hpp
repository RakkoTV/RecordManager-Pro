#pragma once
#include "record-manager-pro.hpp"

extern "C" {
    void start_health_monitoring(record_manager_data *data);
    void check_recording_health(record_manager_data *data);
    void show_health_alert(const char *message);
}
