/**
 * @file lesson_code_5.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lesson_code_5.h"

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

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lesson_code_5(void)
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
    lv_obj_t * btn = lv_button_create(lv_screen_active());
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x00ff00), 0);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 40);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[A]");
    lv_obj_center(label);

    lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
}

static void page_b(void)
{
    lv_obj_t * btn = lv_button_create(lv_screen_active());
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x00ff00), 0);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 40);
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);
    lv_obj_set_height(btn, LV_SIZE_CONTENT);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[B]");
    lv_obj_center(label);

    lv_obj_add_event_cb(btn, event_handler, LV_EVENT_ALL, label);
}

static void event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    if(code == LV_EVENT_VALUE_CHANGED) {
        LV_LOG_USER("%s", lv_label_get_text(label));
    }
}

#endif
