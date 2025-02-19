/**
 ******************************************************************************
 * @file    lesson_6_2.c
 * @author  百问科技
 * @version V1.0
 * @date    2025-2-19
 * @brief	Lesson 5_3 demo
 ******************************************************************************
 * Change Logs:
 * Date           Author          Notes
 * 2025-2-19     zhouyuebiao     First version
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2008-2024 深圳百问网科技有限公司<https://www.100ask.net/>
 * All rights reserved
 *
 * 代码配套的视频教程：
 *      B站：   https://www.bilibili.com/video/BV1WE421K75k
 *      百问网：https://fnwcn.xetslk.com/s/39njGj
 *      淘宝：  https://detail.tmall.com/item.htm?id=779667445604
 *
 * 本程序遵循MIT协议, 请遵循协议！
 * 免责声明: 百问网编写的文档, 仅供学员学习使用, 可以转发或引用(请保留作者信息),禁止用于商业用途！
 * 免责声明: 百问网编写的程序, 仅供学习参考，假如被用于商业用途, 但百问网不承担任何后果！
 *
 * 百问网学习平台   : https://www.100ask.net
 * 百问网交流社区   : https://forums.100ask.net
 * 百问网LVGL文档   : https://lvgl.100ask.net
 * 百问网官方B站    : https://space.bilibili.com/275908810
 * 百问网官方淘宝   : https://100ask.taobao.com
 * 百问网微信公众号 ：百问科技 或 baiwenkeji
 * 联系我们(E-mail):  support@100ask.net 或 fae_100ask@163.com
 *
 *                             版权所有，盗版必究。
 ******************************************************************************
 */

/*********************
 *      INCLUDES
 *********************/

#if 1

#include "lesson_6_2.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/


 static lv_obj_t * g_label_6_1_test;
 static pthread_mutex_t g_lock;

 static void * linux_lesson_6_2_thread_function(void *arg)
 {
     while(1)
     {
         pthread_mutex_lock(&g_lock);
         lv_label_set_text_fmt(g_label_6_1_test, "Not thread safe test.%d", lv_rand(0, 10000));
         pthread_mutex_unlock(&g_lock);
 
         usleep(1000);
     }
     
 }
 
 void linux_lesson_6_2(void)
 {
     if (pthread_mutex_init(&g_lock, NULL) != 0) { 
         LV_LOG_ERROR("\n mutex init has failed!"); 
         return 1; 
     } 
     
     g_label_6_1_test = lv_label_create(lv_screen_active());
     lv_label_set_text(g_label_6_1_test, "Not thread safe test.");
     lv_obj_center(g_label_6_1_test);
 
     pthread_t thread_id;
     pthread_create(&thread_id, NULL, linux_lesson_6_1_thread_function, NULL);
 }
 

/**********************
 *   STATIC FUNCTIONS
 **********************/


#endif /* LV_USE_LESSON_DEMO_5_3 */
