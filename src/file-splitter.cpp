#include "file-splitter.hpp"

extern "C" {
    void start_file_splitting(record_manager_data *data) { /* Start monitoring */ }
    void stop_file_splitting(record_manager_data *data) { /* Stop monitoring */ }
    void check_split_conditions(record_manager_data *data) { /* Check size/time */ }
}
