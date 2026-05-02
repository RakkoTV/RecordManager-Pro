#include "health-monitor.hpp"

extern "C" {
    void start_health_monitoring(record_manager_data *data) { /* Start monitoring */ }
    void check_recording_health(record_manager_data *data) { /* Check recording state */ }
    void show_health_alert(const char *message) { /* Show alert to user */ }
}
