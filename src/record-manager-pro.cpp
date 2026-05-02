#include "record-manager-pro.hpp"
#include "file-splitter.hpp"
#include "cloud-upload.hpp"
#include "health-monitor.hpp"

static const char *rmp_strings[] = {
    "RecordManager-Pro", "Smart recording tools with auto-split and cloud upload",
    "Auto Split", "Split Size (MB)", "Split Duration (minutes)",
    "Enable Cloud", "Cloud Provider", "Google Drive", "Dropbox", "OneDrive",
    "Health Monitoring", "Naming Template", nullptr
};

const char *rmp_get_name(void*) { return "RecordManager-Pro"; }

void *rmp_create(obs_data_t *s, obs_source_t *src) {
    auto data = new record_manager_data();
    data->source = src;
    data->auto_split = false;
    data->split_size_mb = 4096;
    data->split_duration_min = 60;
    data->enable_cloud = false;
    strcpy(data->cloud_provider, "google-drive");
    data->health_monitoring = true;
    strcpy(data->naming_template, "{date}_{time}_OBS");
    rmp_update(data, s);
    return data;
}

void rmp_destroy(void *p) { delete (record_manager_data*)p; }

void rmp_update(void *p, obs_data_t *s) {
    auto data = (record_manager_data*)p;
    data->auto_split = obs_data_get_bool(s, "auto_split");
    data->split_size_mb = obs_data_get_int(s, "split_size");
    data->split_duration_min = obs_data_get_int(s, "split_duration");
    data->enable_cloud = obs_data_get_bool(s, "enable_cloud");
    strncpy(data->cloud_provider, obs_data_get_string(s, "cloud_provider"), 31);
    data->health_monitoring = obs_data_get_bool(s, "health_monitoring");
    strncpy(data->naming_template, obs_data_get_string(s, "naming_template"), 255);
}

obs_properties_t *rmp_properties(void*) {
    auto props = obs_properties_create();
    obs_properties_add_bool(props, "auto_split", "Auto Split");
    obs_properties_add_int(props, "split_size", "Split Size (MB)", 100, 100000, 100);
    obs_properties_add_int(props, "split_duration", "Split Duration (min)", 1, 480, 1);

    auto cloud = obs_properties_add_list(props, "cloud_provider", "Cloud Provider",
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(cloud, "Google Drive", "google-drive");
    obs_property_list_add_string(cloud, "Dropbox", "dropbox");
    obs_property_list_add_string(cloud, "OneDrive", "onedrive");

    obs_properties_add_bool(props, "enable_cloud", "Enable Cloud");
    obs_properties_add_bool(props, "health_monitoring", "Health Monitoring");
    obs_properties_add_text(props, "naming_template", "Naming Template", OBS_TEXT_DEFAULT);
    return props;
}

void rmp_defaults(obs_data_t *s) {
    obs_data_set_default_bool(s, "auto_split", false);
    obs_data_set_default_int(s, "split_size", 4096);
    obs_data_set_default_int(s, "split_duration", 60);
    obs_data_set_default_bool(s, "enable_cloud", false);
    obs_data_set_default_string(s, "cloud_provider", "google-drive");
    obs_data_set_default_bool(s, "health_monitoring", true);
    obs_data_set_default_string(s, "naming_template", "{date}_{time}_OBS");
}

bool obs_module_load(void) {
    struct obs_source_info info = {};
    info.id = "record_manager_pro_filter";
    info.type = OBS_SOURCE_TYPE_FILTER;
    info.output_flags = 0;
    info.get_name = rmp_get_name;
    info.create = rmp_create;
    info.destroy = rmp_destroy;
    info.update = rmp_update;
    info.get_properties = rmp_properties;
    info.get_defaults = rmp_defaults;
    obs_register_source(&info);
    return true;
}

void obs_module_unload(void) {}
const char *obs_module_name(void) { return "RecordManager-Pro"; }
const char *obs_module_description(void) { return "Smart recording tools"; }

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("RecordManagerPro", "en-US")
