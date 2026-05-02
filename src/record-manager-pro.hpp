/* RecordManager-Pro - Smart recording tools
 * Copyright (c) 2026 Ramiro Silva - GPL-3.0
 */

#pragma once
#include <obs-module.h>

#define PLUGIN_NAME "RecordManager-Pro"

struct record_manager_data {
    obs_source_t *source;

    // Settings
    bool auto_split;
    int split_size_mb;
    int split_duration_min;
    bool enable_cloud;
    char cloud_provider[32];  // google-drive, dropbox, onedrive
    bool health_monitoring;
    char naming_template[256];
};

extern const char *rmp_get_name(void*);
extern void *rmp_create(obs_data_t*, obs_source_t*);
extern void rmp_destroy(void*);
extern void rmp_update(void*, obs_data_t*);
extern obs_properties_t *rmp_properties(void*);
extern void rmp_defaults(obs_data_t*);
