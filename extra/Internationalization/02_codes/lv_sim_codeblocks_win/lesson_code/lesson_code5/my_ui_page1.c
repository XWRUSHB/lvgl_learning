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

static void dd_event_handler(lv_event_t * e);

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

    /*Create a normal drop down list*/
    lv_obj_t * dd = lv_dropdown_create(page_cont);
    lv_dropdown_set_options(dd, "English\n"
                                "简体中文"
                            );

    lv_obj_align(dd, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_add_event_cb(dd, dd_event_handler, LV_EVENT_VALUE_CHANGED, NULL);

    lv_obj_t * label = lv_label_create(page_cont);
    lv_label_set_text(label, _("test"));
    lv_obj_center(label);

    lv_my_ui_page1_t.page_cont = page_cont;

    return 0;
}

static uint16_t page_close(void)
{
    lv_obj_delete(lv_my_ui_page1_t.page_cont);

    return 0;
}


/////
static void dd_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * dd = lv_event_get_target(e);
    lv_obj_t * label = lv_event_get_user_data(e);

    if(code == LV_EVENT_VALUE_CHANGED) {
        switch (lv_dropdown_get_selected(dd))
        {
        case 0:
            lv_i18n_set_locale("en");
            break;
        case 1:
            lv_i18n_set_locale("zh-cn");
            break;

        default:
            break;
        }
        page_close();
        page_open();
    }
}


#endif
