/**
 ******************************************************************************
 * @file    lesson_2_4_1.c
 * @author  百问科技
 * @version V1.0
 * @date    2024-4-25
 * @brief	Lesson 2-4-1 demo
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

#if LV_USE_LESSON_DEMO_2_4_1

#include "lesson_2_4_1.h"


/*********************
 *      DEFINES
 *********************/


/**********************
 *  STATIC VARIABLES
 **********************/


void lesson_2_4_1(void)
{
    lv_obj_t * obj = lv_obj_create(lv_screen_active());
    //lv_obj_set_width(obj, 300);
    //lv_obj_set_height(obj, 500);
    //lv_obj_set_size(obj,300, 300);
    //lv_obj_update_layout(obj);

    //LV_LOG_USER("w:%d\n", lv_obj_get_width(obj));
    //LV_LOG_USER("h:%d\n", lv_obj_get_height(obj));
    //LV_LOG_USER("content_w:%d", lv_obj_get_content_width(obj));
    //LV_LOG_USER("content_h:%d", lv_obj_get_content_height(obj));
}


#endif /* LV_USE_LESSON_DEMO_2_4_1 */
