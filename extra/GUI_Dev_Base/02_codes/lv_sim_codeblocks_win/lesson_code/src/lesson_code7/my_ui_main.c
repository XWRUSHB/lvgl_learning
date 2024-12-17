/**
 * @file my_ui_main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "my_ui_main.h"

#if 1

#include "my_ui_page1.h"
#include "my_ui_page2.h"

/*********************
 *      DEFINES
 *********************/
#define APP_SUM  2

extern lv_my_ui_page_date_t lv_my_ui_page1_t;
extern lv_my_ui_page_date_t lv_my_ui_page2_t;

LV_IMAGE_DECLARE(img_cogwheel_argb);

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void event_handler(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_obj_t * g_page_cont;
static lv_my_ui_page_date_t * g_page_list[APP_SUM] = {
    &lv_my_ui_page1_t,
    &lv_my_ui_page2_t
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void my_ui_main_init(void)
{
    g_page_cont = lv_obj_create(lv_screen_active());
    lv_obj_set_size(g_page_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(g_page_cont, lv_color_hex(0x00ff00), 0);

    lv_obj_t * img;
    lv_obj_t * label;

    for(uint16_t index = 0; index < APP_SUM; index++)
    {
        img = lv_image_create(g_page_cont);
        lv_obj_add_flag(img, LV_OBJ_FLAG_CLICKABLE);
        lv_image_set_src(img, &img_cogwheel_argb);
        lv_obj_set_user_data(img, g_page_list[index]);
        lv_obj_align(img, LV_ALIGN_TOP_MID, 0, index*120);

        label = lv_label_create(img);
        lv_label_set_text_fmt(label, "PAGE[%d]", index+1);
        lv_obj_center(label);

        lv_obj_add_event_cb(img, event_handler, LV_EVENT_CLICKED, label);
    }
}

void my_ui_main_go_back_handle(void)
{
    lv_obj_remove_flag(g_page_cont, LV_OBJ_FLAG_HIDDEN);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    lv_obj_t * page_cont = lv_obj_get_parent(btn);

    lv_my_ui_page_date_t * page_date = lv_obj_get_user_data(btn);

    if(code == LV_EVENT_CLICKED) {
        LV_LOG_USER("%s", lv_label_get_text(label));

        //lv_my_ui_page1_t.open();
        page_date->open();

        lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);
    }

}

#endif
