#include "ld3320.h"
#include "system_data.h"
#include "string.h"

void LD3320_Analysis(uint8_t *buf)
{
    if(strstr((char*)buf, "HOME") != NULL)
    {
        g_cfg.scene = SCENE_HOME;
        g_cfg.need_save = 1;
    }
    else if(strstr((char*)buf, "SLEEP") != NULL)
    {
        g_cfg.scene = SCENE_SLEEP;
        g_cfg.need_save = 1;
    }
    else if(strstr((char*)buf, "OUT") != NULL)
    {
        g_cfg.scene = SCENE_OUT;
        g_cfg.need_save = 1;
    }
    else if(strstr((char*)buf, "MOVIE") != NULL)
    {
        g_cfg.scene = SCENE_MOVIE;
        g_cfg.need_save = 1;
    }
}
