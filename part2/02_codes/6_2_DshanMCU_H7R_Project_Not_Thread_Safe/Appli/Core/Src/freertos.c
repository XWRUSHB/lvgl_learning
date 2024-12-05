/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "cmsis_os2.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "semphr.h"

#include "ux_device_cdc_acm.h"

#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "demos/lv_demos.h"

#include "gt9xx.h"
#include "driver_lcd_backlight.h"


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
static lv_obj_t * g_label;
static SemaphoreHandle_t g_MuxSem_Handle;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for myTaskNotThread */
osThreadId_t myTaskNotThreadHandle;
const osThreadAttr_t myTaskNotThread_attributes = {
  .name = "myTaskNotThread",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTaskNotThreadSaf(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationTickHook(void);

/* USER CODE BEGIN 3 */
void vApplicationTickHook( void )
{
   /* This function will be called by each tick interrupt if
   configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
   added here, but the tick hook is called from an interrupt context, so
   code must not attempt to block, and only the interrupt safe FreeRTOS API
   functions can be used (those that end in FromISR()). */
	lv_tick_inc(1);
}

void my_log_cb(lv_log_level_t level, const char * buf)
{
	ux_device_cdc_acm_printf("%s", buf);
}

/* USER CODE END 3 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  //g_MuxSem_Handle = xSemaphoreCreateMutex();
  //HAL_Delay(1);


  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of myTaskNotThread */
  myTaskNotThreadHandle = osThreadNew(StartTaskNotThreadSaf, NULL, &myTaskNotThread_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  lv_init();

  //lv_tick_set_cb(HAL_GetTick);
  lv_delay_set_cb(osDelay);  // ==> lv_delay_ms(); (osDelay())

  lv_port_disp_init();
  lv_port_indev_init();

  lcd_backlight_init();
  lcd_backlight_set_value(LCD_MAX_BACKLIGHT);

  lv_log_register_print_cb(my_log_cb);

  //HAL_Delay(1000);
  LV_LOG_USER("LV_LOG TEST!");

  lv_demo_widgets();
  //lv_demo_music();
  //lv_demo_benchmark();

  g_label = lv_label_create(lv_screen_active());
  lv_label_set_text(g_label, "Not thread safe test.");
  lv_obj_center(g_label);

  /* Infinite loop */
  for(;;)
  {
#if 0 // 6-2-2
	xSemaphoreTake(g_MuxSem_Handle, portMAX_DELAY);
	lv_timer_handler();
	xSemaphoreGive(g_MuxSem_Handle);
#elif 1 // 6-2-3
	// lv_lock();
	lv_timer_handler();
	// lv_unlock();
#endif

    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTaskNotThreadSaf */
/**
* @brief Function implementing the myTaskNotThread thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTaskNotThreadSaf */
void StartTaskNotThreadSaf(void *argument)
{
  /* USER CODE BEGIN StartTaskNotThreadSaf */
  /* Infinite loop */
  for(;;)
  {
#if 0 // 6-2-2
	  //DHT11_Read();
	  xSemaphoreTake(g_MuxSem_Handle, portMAX_DELAY);
	  lv_label_set_text_fmt(g_label, "Not thread safe test %d %d", lv_rand(0, 10000));
	  xSemaphoreGive(g_MuxSem_Handle);
#elif 1 // 6-2-3
	  if(g_label)
	  {
		  lv_lock();
		  lv_label_set_text_fmt(g_label, "Not thread safe test %d %d", lv_rand(0, 10000));
		  lv_unlock();
	  }
#endif

    osDelay(1);
  }
  /* USER CODE END StartTaskNotThreadSaf */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

