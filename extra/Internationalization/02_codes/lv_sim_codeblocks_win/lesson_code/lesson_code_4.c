/**
 * @file lesson_code_4.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lesson_code_4.h"

#include "./translations/lv_i18n.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void dd_event_handler(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lesson_code_4(void)
{
    lv_i18n_init(lv_i18n_language_pack);
    //lv_i18n_set_locale("zh-cn");
    //lv_i18n_set_locale("en");

    /*Create a font*/
    lv_font_t * font = lv_freetype_font_create("D:/100ask/prj/HarmonyOS_Sans_SC_Regular.ttf",
                                               LV_FREETYPE_FONT_RENDER_MODE_BITMAP,
                                               24,
                                               LV_FREETYPE_FONT_STYLE_NORMAL);

    if(!font) {
        LV_LOG_ERROR("freetype font create failed.");
        return;
    }

    /*Create style with the new font*/
    static lv_style_t style;
    lv_style_init(&style);
    lv_style_set_text_font(&style, font);
    //lv_style_set_text_align(&style, LV_TEXT_ALIGN_CENTER);
    /*Create a label with the new style*/
    lv_obj_t * label = lv_label_create(lv_screen_active());
    lv_obj_add_style(label, &style, 0);
    //lv_label_set_text(label, "Hello world\nI'm a font created with FreeType");
    lv_label_set_text(label, _("test5"));
    //lv_label_set_text(label, _("test1"));
    //lv_label_set_text(label, _("test3"));
    lv_obj_center(label);

    /*Create a normal drop down list*/
    lv_obj_t * dd = lv_dropdown_create(lv_screen_active());
    lv_obj_t * dd_list = lv_dropdown_get_list(dd);
    lv_obj_add_style(dd, &style, 0);
    lv_obj_add_style(dd_list, &style, 0);
    lv_dropdown_set_options(dd, "English\n"
                                "简体中文"
                            );

    lv_obj_align(dd, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_add_event_cb(dd, dd_event_handler, LV_EVENT_VALUE_CHANGED, label);

    
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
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
        
        lv_label_set_text(label, _("test"));
    }
}

