/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
#include "main.h"
#include "flash.h"
#include "i2c.h"
#include "ltdc.h"
#include "tim.h"
#include "usb_otg.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
// reference: https://github.com/STMicroelectronics/stm32-usbx-examples/tree/main/Projects/NUCLEO-H723ZG/Applications/USBX/Ux_Device_CDC_ACM
#include "ux_device_cdc_acm.h"

#include "gt9xx.h"

#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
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

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void my_log_cb(lv_log_level_t level, const char * buf)
{
	ux_device_cdc_acm_printf("%s", buf);
}

static void anim_x_cb(void * var, int32_t v)
{
    lv_obj_set_x(var, v);
}

static void anim_size_cb(void * var, int32_t v)
{
    lv_obj_set_size(var, v, v);
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
#ifdef USE_100ASK_SDRAM_RUN
  __enable_irq();	// SDRAM boot
#endif

  HAL_StatusTypeDef err;
  /* USER CODE END 1 */

  /* Enable the CPU Cache */

  /* Enable I-Cache---------------------------------------------------------*/
  SCB_EnableICache();

  /* Enable D-Cache---------------------------------------------------------*/
  SCB_EnableDCache();

  /* MCU Configuration--------------------------------------------------------*/

  /* Update SystemCoreClock variable according to RCC registers values. */
  SystemCoreClockUpdate();

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_LTDC_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_TIM2_Init();
  MX_FLASH_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);

  lv_init();

  lv_tick_set_cb(HAL_GetTick);
  lv_delay_set_cb(HAL_Delay);  // ==> lv_delay_ms(); (HAL_Delay())

  lv_port_disp_init();
  lv_port_indev_init();

  lv_log_register_print_cb(my_log_cb);

  LV_LOG_USER("LV_LOG TEST!");

#if 1
  /* 课程示例代码，一般同时只运行�?�? */
  //lesson_2_3_1();         // 基础对象(lv_obj)�?"Hello, LVGL
  //lesson_2_4_1();         // 基础对象的大�?(size)
  //lesson_2_5_1();         // 基础对象的位�?(position)
  //lesson_2_6_1();         // 基础对象的盒子模�?(border-box)
  //lesson_2_7_1();         // 基础对象的样�?(styles)
  //lesson_2_8_1();         // 基础对象的事�?(events)、事件冒�?
  //lesson_2_9_1();         // LVGL的定时器(lv_timer)-入门

  //lesson_3_1_1();         // 标签控件(lv_label)的用�?
  //lesson_3_2_1();         // 按钮控件(lv_button)的用�?
  //lesson_3_3_1();         // 进度条控�?(lv_bar)的用�?
  //lesson_3_4_1();         // 滑动条控�?(lv_slider)的用�?
  //lesson_3_5_1();         // 圆弧控件(lv_arc)的用�?
  //lesson_3_6_1();         // 环形加载器控�?(lv_spinner)的用�?
  //lesson_3_7_1();         // 矩阵按钮控件(lv_btnmatrix)的用�?
  //lesson_3_8_1();         // 列表控件(lv_list)的用�?
  //lesson_3_9_1();         // �?关控�?(lv_switch)的用�?
  //lesson_3_10_1();        // 复�?�框控件(lv_checkbox)的用�?
  //lesson_3_11_1();        // 线条控件(lv_line)的用�?
  //lesson_3_12_1();        // LED控件(lv_led)的用�?
  //lesson_3_13_1();        // 下拉列表控件(lv_dropdown)的用�?
  //lesson_3_14_1();        // 滚轮控件(lv_roller)的用�?
  //lesson_3_15_1();        // 消息框控件lv_msgbox的用�?
  //lesson_3_16_1();        // 富文本控�?(lv_span)的用�?
  //lesson_3_17_1();        // 文本框控�?(lv_textarea)的用�?
  //lesson_3_18_1();        // 键盘控件(lv_keyboard)的用�?
  //lesson_3_19_1();        // 微调框控�?(lv_spinbox)的用�?
  //lesson_3_20_1();        // 表格控件(lv_table)的用�?
  //lesson_3_21_1();        // 标尺控件lv_scale的用�?
  //lesson_3_22_1();        // 图表控件(lv_chart)的用�?
  //lesson_3_23_1();        // 日历控件(lv_calendar)的用�?
  //lesson_3_24_1();        // 图像控件(lv_image)的用�?
  //lesson_3_25_1();        // 图像按钮控件(lv_imagebutton)的用�?
  //lesson_3_26_1();        // 动画图像控件(lv_animimg)用法
  //lesson_3_27_1();        // 画布控件(lv_canvas)的用�?
  //lesson_3_28_1();        // 选项卡控�?(lv_tabview)的用�?
  //lesson_3_29_1();        // 平铺视图控件(lv_tileview)的用�?
  //lesson_3_30_1();        // 菜单控件(lv_menu)的用�?
  //lesson_3_31_1();        // 窗口控件(lv_win)的用�?
  //lesson_3_32_1();        // Lottie控件(lv_lottie)的用�?

  //lesson_4_1();           // Flex（弹性）布局的用�?
  //lesson_4_2();           // Grid（弹性）布局的用�?
  //lesson_4_3();           // Flex（弹性）和Grid（网格）布局的区�?

  //lesson_5_1();           // LVGL文件系统模块的用�?
  //lesson_5_2();           // 通过LVGL文件系统模块的显示图片文�?
  //lesson_5_3();           // FreeType控件（lv_freetype）的用法
  //lesson_5_4();           // 二维码控�?(lv_qrcode)的用�?
  //lesson_5_5();           // 条形码控�?(lv_barcode)的用�?

  //lesson_6_1();           // 文件资源管理器控件（lv_file_explorer）的用法
  //lesson_6_2();           // 拼音输入法控件（lv_ime_pinyin）的用法
  //lesson_6_3();           // 快照控件（lv_snapshot）的用法
  //lesson_6_4();           // Monkey测试（压力测试）的用�?

  //lesson_7_1();           // 更进�?步理解LVGL的定时器
  //lesson_7_2();           // 动画的用�?
  //lesson_7_3();           // 动画时间线的用法
  //lesson_7_4();           // 动画的本质是定时器处�?
  //lesson_7_5();           // 为什么创建出来的不同控件会不�?样？
  //lesson_7_6(); // 不支�?  // 物理按键代替触摸（鼠标模仿编码器�?
  //lesson_7_7(); // 不支�?  // Windows HOOK拦截键盘输入模拟按键输入

  //lesson_8_1();           // 基于FontAwesome 添加新SYMBOLS
  //lesson_8_2();           // 调试方法之LV_LOG
  //lesson_8_3();           // 调试方法之LV_SYSMON(system monitor)

  //lesson_9_1();           // 移植适配 lv_lib_100ask
  //lesson_9_2();           // 移植适配 lv_100ask_ui

  //lesson_10_1();           // LVGL的编码风�?
  //lesson_10_2();           // 如何阅读Changelog
  //lesson_10_3();           // 如何阅读Roadmap
  //lesson_10_4();           // 如何参与LVGL�?�?-为LVGL库做贡献
#endif
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  uint16_t x = 0xFFFF;
  uint16_t y = 0xFFFF;
  uint16_t *fb_addr = (uint16_t*) ((uint32_t) 0xC0000000);
  while (1) {
	lv_timer_handler();
	HAL_Delay(1);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
	/* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1) {
	}
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
