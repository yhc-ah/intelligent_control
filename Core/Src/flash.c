#include "flash.h"
#include "system_data.h"
#include "stm32f1xx_hal.h"

#define FLASH_SAVE_ADDR  0x0801F800

void Flash_SaveConfig(void)
{
    uint32_t i = 0;
    uint32_t *config_buf = (uint32_t*)&g_cfg;
    uint32_t data_len = (sizeof(SystemConfigDef) + 3) / 4;

    HAL_FLASH_Unlock();
    FLASH_EraseInitTypeDef erase_init;
    uint32_t error = 0;
    erase_init.TypeErase = FLASH_TYPEERASE_PAGES;
    erase_init.PageAddress = FLASH_SAVE_ADDR;
    erase_init.NbPages = 1;
    HAL_FLASHEx_Erase(&erase_init, &error);

    for(i = 0; i < data_len; i++)
    {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD,
                          FLASH_SAVE_ADDR + i*4,
                          config_buf[i]);
    }

    HAL_FLASH_Lock();
}

void Flash_LoadConfig(void)
{
    uint32_t i = 0;
    uint8_t *config_buf = (uint8_t*)&g_cfg;
    uint32_t data_len = sizeof(SystemConfigDef);

    for(i = 0; i < data_len; i++)
    {
        config_buf[i] = *(__IO uint8_t*)(FLASH_SAVE_ADDR + i);
    }

    if(g_cfg.lamp1 == 0xFF && g_cfg.fan == 0xFF)
    {
        g_cfg.lamp1 = 0;
        g_cfg.fan = 0;
        g_cfg.main_power = 1;
        g_cfg.scene = SCENE_NONE;
        g_cfg.need_save = 0;
        Flash_SaveConfig();
    }
}
