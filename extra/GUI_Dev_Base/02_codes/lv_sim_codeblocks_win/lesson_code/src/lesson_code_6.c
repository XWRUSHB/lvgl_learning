/**
 * @file lesson_code_6.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lesson_code_6.h"

#if 1

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void page_a(void);
static void page_b(void);
static void event_handler(lv_event_t * e);

static void pagea_event_handler(lv_event_t * e);
static void pageb_event_handler(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_obj_t * g_pagea_cont;
static lv_obj_t * g_pageb_cont;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lesson_code_6(void)
{
    //lv_obj_set_style_bg_color(lv_layer_top(), lv_color_hex(0x00ff00), 0);
    //lv_obj_set_style_bg_opa(lv_layer_top(), LV_OPA_COVER, 0);

    page_a();
    //page_b();
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void page_a(void)
{
#if 0 // 6-2
    lv_obj_t * page_cont = lv_button_create(lv_screen_active());
    lv_obj_set_size(page_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(page_cont, lv_color_hex(0x00ff00), 0);

    lv_obj_t * btn = lv_button_create(page_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 40);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[A]");
    lv_obj_center(label);

    //lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
    lv_obj_add_event_cb(btn, pagea_event_handler, LV_EVENT_ALL, label);
#elif 1 // 6-3
    g_pagea_cont = lv_button_create(lv_screen_active());
    lv_obj_set_size(g_pagea_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(g_pagea_cont, lv_color_hex(0x00ff00), 0);

    lv_obj_t * btn = lv_button_create(g_pagea_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 40);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[A]");
    lv_obj_center(label);

    //lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
    lv_obj_add_event_cb(btn, pagea_event_handler, LV_EVENT_ALL, label);
#endif 
}

static void page_b(void)
{
#if 0 // 6-2
    lv_obj_t * page_cont = lv_button_create(lv_screen_active());
    lv_obj_set_size(page_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(page_cont, lv_color_hex(0x0000ff), 0);

    lv_obj_t * btn = lv_button_create(page_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 100);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[B]");
    lv_obj_center(label);

    //lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
    lv_obj_add_event_cb(btn, pageb_event_handler, LV_EVENT_ALL, label);
#elif 1 // 6-3
    g_pageb_cont = lv_button_create(lv_screen_active());
    lv_obj_set_size(g_pageb_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(g_pageb_cont, lv_color_hex(0x0000ff), 0);

    lv_obj_t * btn = lv_button_create(g_pageb_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 100);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[B]");
    lv_obj_center(label);

    //lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
    lv_obj_add_event_cb(btn, pageb_event_handler, LV_EVENT_ALL, label);
#endif    
}


#if 0 // 6-2
static void event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    lv_obj_t * page_cont = lv_obj_get_parent(btn);

    if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("%s", lv_label_get_text(label));       

        if(strcmp(lv_label_get_text(label), "PAGE[B]") == 0)
        {
            page_a();

        }
        else if(strcmp(lv_label_get_text(label), "PAGE[A]") == 0)
        {
            page_b();
        }

        //lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);
        lv_obj_delete(page_cont); // 不用 lv_obj_clean(page_cont); ， 因为他不会删除 page_cont。
    }
}
#elif 1 //6-3 
static void event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    lv_obj_t * page_cont = lv_obj_get_parent(btn);

    if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("%s", lv_label_get_text(label));       

        // 隐藏旧界面
        lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);

        // 显示新界面
        if(strcmp(lv_label_get_text(label), "PAGE[B]") == 0)
        {
            //page_a();
            lv_obj_remove_flag(g_pagea_cont, LV_OBJ_FLAG_HIDDEN);
        }
        else if(strcmp(lv_label_get_text(label), "PAGE[A]") == 0)
        {
            //page_b();
            lv_obj_remove_flag(g_pageb_cont, LV_OBJ_FLAG_HIDDEN);
        }
    }
}
#endif

static void pagea_event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    lv_obj_t * page_cont = lv_obj_get_parent(btn);

    if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("%s", lv_label_get_text(label));       

        page_b();

        //lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);
        lv_obj_delete(page_cont); // 不用 lv_obj_clean(page_cont); ， 因为他不会删除 page_cont。
    }
}


static void pageb_event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    lv_obj_t * page_cont = lv_obj_get_parent(btn);

    if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("%s", lv_label_get_text(label));       

        page_a();

        //lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);
        lv_obj_delete(page_cont); // 不用 lv_obj_clean(page_cont); ， 因为他不会删除 page_cont。
    }
}


#endif
