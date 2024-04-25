/**
 ******************************************************************************
 * @file    lesson_2_3_1.c
 * @author  百问科技
 * @version V1.0
 * @date    2024-4-25
 * @brief	Lesson 2-3-1 demo
 ******************************************************************************
 * Change Logs:
 * Date           Author          Notes
 * 2024-4-25     zhouyuebiao     First version
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2008-2024 深圳百问网科技有限公司<https://www.100ask.net/>
 * All rights reserved
 *
 ******************************************************************************
 */


/*********************
 *      INCLUDES
 *********************/
#include "../../lv_100ask_lesson_demos.h"

#if LV_USE_LESSON_DEMO_2_3_1

#include "lesson_2_3_1.h"


/*********************
 *      DEFINES
 *********************/


/**********************
 *  STATIC VARIABLES
 **********************/


void lesson_2_3_1(void)
{
    lv_obj_t * obj;
    lv_obj_t * label;

    obj = lv_obj_create(lv_screen_active());
    lv_obj_set_size(obj, LV_PCT(40), LV_PCT(30));
    lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);

    label = lv_label_create(obj);
    lv_label_set_text_fmt(label, "Hello, LVGL!\nLVGL V%d.%d.%d\nhttps://www.100ask.net", lv_version_major(), lv_version_minor(), lv_version_patch());
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

#if 0
    //obj = lv_obj_create(lv_screen_active());
    //lv_obj_set_size(obj, LV_PCT(30), LV_PCT(30));
    //lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);
    
    obj = lv_obj_create(lv_layer_top());
    lv_obj_set_size(obj, LV_PCT(35), LV_PCT(25));
    lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);

    obj = lv_obj_create(lv_layer_sys());
    lv_obj_set_size(obj, LV_PCT(30), LV_PCT(20));
    lv_obj_align(obj, LV_ALIGN_CENTER, 0, 0);
#endif
}


#endif /* LV_USE_LESSON_DEMO_2_3_1 */
