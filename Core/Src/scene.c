#include "scene.h"

void Scene_Run(SceneTypeDef scene)
{
    if(g_cfg.main_power == 0) return;
    switch(scene)
    {
        case SCENE_HOME:
            g_cfg.lamp1 = 1;
            g_cfg.fan = 1;
            break;
        case SCENE_SLEEP:
            g_cfg.lamp1 = 0;
            g_cfg.fan = 0;
            break;
        case SCENE_OUT:
            g_cfg.lamp1 = 0;
            g_cfg.fan = 0;
            break;
        case SCENE_MOVIE:
            g_cfg.lamp1 = 0;
            g_cfg.fan = 1;
            break;
        default:
            break;
    }
}


