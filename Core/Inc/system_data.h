#ifndef __SYSTEM_DATA_H
#define __SYSTEM_DATA_H


#include <stdint.h>

typedef enum {
    SCENE_NONE = 0,
    SCENE_HOME,
    SCENE_SLEEP,
    SCENE_OUT,
    SCENE_MOVIE
} SceneTypeDef;

typedef struct {
    uint8_t lamp1;
    uint8_t fan;
    uint8_t main_power;
    SceneTypeDef scene;
    uint8_t need_save;
} SystemConfigDef;

extern SystemConfigDef g_cfg;

#endif
