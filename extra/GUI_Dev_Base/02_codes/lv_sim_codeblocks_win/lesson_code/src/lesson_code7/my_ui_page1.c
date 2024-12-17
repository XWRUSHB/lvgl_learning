/**
 * @file my_ui_page1.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "my_ui_page1.h"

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
static uint16_t page_open(void);
static uint16_t page_close(void);

static void page_close_event_handler(lv_event_t * e);
static void pagea_timer(lv_timer_t * timer);

/**********************
 *  STATIC VARIABLES
 **********************/
lv_my_ui_page_date_t lv_my_ui_page1_t = {
    .page_cont = NULL,
    .open = page_open,
    .close = page_close
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/**********************
 *   STATIC FUNCTIONS
 **********************/
static uint16_t page_open(void)
{
    lv_obj_t * page_cont = lv_obj_create(lv_screen_active());
    lv_obj_set_size(page_cont, lv_pct(100), lv_pct(100));

    lv_obj_t * btn = lv_button_create(page_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "PAGE[1]");
    lv_obj_center(label);

    lv_obj_add_event_cb(btn, page_close_event_handler, LV_EVENT_CLICKED, NULL);

    label = lv_label_create(page_cont);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
    lv_label_set_text_fmt(label, "%d", lv_rand(0,1000));
    lv_timer_t * timer = lv_timer_create(pagea_timer, 1000, label);
    lv_obj_set_user_data(page_cont, timer);


    lv_my_ui_page1_t.page_cont = page_cont;

    return 0;
}

static uint16_t page_close(void)
{
    lv_timer_delete(lv_obj_get_user_data(lv_my_ui_page1_t.page_cont));
    lv_obj_delete(lv_my_ui_page1_t.page_cont);

    my_ui_main_go_back_handle();
    return 0;
}


/////
static void page_close_event_handler(lv_event_t * e)
{
    lv_obj_t * btn = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_CLICKED) {
        page_close();
    }
}

static void pagea_timer(lv_timer_t * timer)
{
    lv_obj_t * label = lv_timer_get_user_data(timer);
  LV_LOG_USER("page a timer running");  

  lv_label_set_text_fmt(label, "%d", lv_rand(0,1000));
}

#endif
