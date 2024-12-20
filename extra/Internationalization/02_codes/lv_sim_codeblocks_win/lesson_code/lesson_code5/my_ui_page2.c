/**
 * @file my_ui_page2.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "my_ui_page2.h"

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

/**********************
 *  STATIC VARIABLES
 **********************/
lv_my_ui_page_date_t lv_my_ui_page2_t = {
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
    //lv_label_set_text(label, _("test"));
    lv_label_set_text(label, _("test3"));
    lv_obj_center(label);

    lv_my_ui_page2_t.page_cont = page_cont;

    return 0;
}

static uint16_t page_close(void)
{
    lv_obj_delete(lv_my_ui_page2_t.page_cont);

    return 0;
}


/////

#endif
