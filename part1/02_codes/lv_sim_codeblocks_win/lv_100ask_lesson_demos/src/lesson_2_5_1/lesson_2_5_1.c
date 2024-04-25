/**
 ******************************************************************************
 * @file    lesson_2_5_1.c
 * @author  百问科技
 * @version V1.0
 * @date    2024-4-25
 * @brief	Lesson 2-5-1 demo
 ******************************************************************************
 * Change Logs:
 * Date           Author          Notes
 * 2024-4-25     zhouyuebiao     First version
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2008-2021 深圳百问网科技有限公司<https://www.100ask.net/>
 * All rights reserved
 *
 ******************************************************************************
 */


/*********************
 *      INCLUDES
 *********************/
#include "../../lv_100ask_lesson_demos.h"

#if LV_USE_LESSON_DEMO_2_5_1

#include "lesson_2_5_1.h"


/*********************
 *      DEFINES
 *********************/


/**********************
 *  STATIC VARIABLES
 **********************/


void lesson_2_5_1(void)
{
    lv_obj_t * obj = lv_obj_create(lv_screen_active());
    //lv_obj_set_x(obj, 200);
    //lv_obj_set_y(obj, -50);
    lv_obj_set_pos(obj, 1300, 600);
    //lv_obj_set_size(obj, 300, 300);
    //lv_obj_set_align(obj, LV_ALIGN_CENTER);
    //lv_obj_align(obj, LV_ALIGN_CENTER, 100, 100);
    //lv_obj_update_layout(obj);

    //lv_obj_t * label = lv_label_create(lv_screen_active());
    //lv_label_set_text(label, "Hello, LVGL!");
    //lv_obj_align_to(label, obj, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);

    //LV_LOG_USER("x:%d\n", lv_obj_get_x(obj));
    //LV_LOG_USER("y:%d\n", lv_obj_get_y(obj));

    //LV_LOG_USER("x2:%d\n", lv_obj_get_x2(obj));
    //LV_LOG_USER("y2:%d\n", lv_obj_get_y2(obj));

    //LV_LOG_USER("x_aligne:%d\n", lv_obj_get_x_aligned(obj));
    //LV_LOG_USER("y_aligne:%d\n", lv_obj_get_y_aligned(obj));
}


#endif /* LV_USE_LESSON_DEMO_2_5_1 */
