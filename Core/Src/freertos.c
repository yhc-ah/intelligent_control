/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE BEGIN Includes */
#include "main.h"
#include "cmsis_os.h"
#include "string.h"

extern UART_HandleTypeDef huart3;  // 👈 就是加这一行！
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/* 语音任务 */
void VoiceTask(void const *argument)
{
  uint8_t rx_data;
  HAL_UART_Receive_IT(&huart3, &rx_data, 1);
  for(;;)
  {
    if(g_voice_len >= 3)
    {
      LD3320_Analysis(g_voice_buf);
      Beep_Ok();
      memset(g_voice_buf, 0, 32);
      g_voice_len = 0;
    }
    osDelay(30);
  }
}

/* 场景任务 */
void SceneTask(void const *argument)
{
  for(;;)
  {
    if(g_cfg.scene != SCENE_NONE)
    {
      Scene_Run(g_cfg.scene);
      g_cfg.scene = SCENE_NONE;
    }
    osDelay(50);
  }
}

/* 显示任务 */
void DisplayTask(void const *argument)
{
  OLED_Init();
  OLED_Clear();
  for(;;)
  {
    OLED_Clear();
    OLED_ShowString(0,0,"VoiceSmartCtrl");
    OLED_ShowString(0,2,"Lamp:");
    OLED_ShowNum(40,2,g_cfg.lamp1,1);
    OLED_ShowString(0,3,"Fan:");
    OLED_ShowNum(40,3,g_cfg.fan,1);
    OLED_Refresh();
    osDelay(200);
  }
}

/* 设备控制任务 */
void DeviceTask(void const *argument)
{
  Flash_LoadConfig();
  for(;;)
  {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, g_cfg.lamp1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, g_cfg.fan);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, g_cfg.main_power);

    if(g_cfg.need_save)
    {
      Flash_SaveConfig();
      g_cfg.need_save = 0;
    }
    osDelay(100);
  }
}
/* USER CODE END Application */

