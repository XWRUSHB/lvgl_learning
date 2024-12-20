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
static void bottom_drag_event_handler(lv_event_t * e);

static void top_drag_event_handler(lv_event_t * e);
static void drop_down_page_cont_event_handler(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_obj_t * g_page_cont;
static lv_my_ui_page_date_t * g_page_list[APP_SUM] = {
    &lv_my_ui_page1_t,
    &lv_my_ui_page2_t
};

static lv_my_ui_page_date_t * g_cur_page_date;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void my_ui_main_init(void)
{
    lv_obj_t * obj;
    lv_obj_t * img;
    lv_obj_t * label;
    lv_obj_t * btn;

    //
    lv_i18n_init(lv_i18n_language_pack);

    /*Create a font*/
    lv_font_t * font = lv_freetype_font_create("D:/100ask/prj/HarmonyOS_Sans_SC_Regular.ttf",
                                               LV_FREETYPE_FONT_RENDER_MODE_BITMAP,
                                               24,
                                               LV_FREETYPE_FONT_STYLE_NORMAL);

    if(!font) {
        LV_LOG_ERROR("freetype font create failed.");
        return;
    }

#if LV_USE_THEME_DEFAULT
    lv_theme_default_init(NULL, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), LV_THEME_DEFAULT_DARK,
                          font);
#endif

    // 下拉界面
    lv_obj_t * drop_down_page_cont = lv_obj_create(lv_layer_top());
    lv_obj_set_size(drop_down_page_cont, lv_pct(100), lv_pct(100));
    lv_obj_center(drop_down_page_cont); // 很重要，设置的原点
    lv_obj_set_y(drop_down_page_cont, -(lv_display_get_vertical_resolution(NULL)));
    lv_obj_add_event_cb(drop_down_page_cont, drop_down_page_cont_event_handler, LV_EVENT_CLICKED, NULL);
    lv_obj_set_style_bg_color(drop_down_page_cont, lv_color_hex(0xe1e1e1), 0);
    lv_obj_set_style_bg_opa(drop_down_page_cont, LV_OPA_80, 0);

    btn = lv_button_create(drop_down_page_cont);
    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);


    // 下拉界面交互载体
    obj = lv_obj_create(lv_layer_top());
    lv_obj_set_size(obj, lv_pct(100), 20);
    lv_obj_set_align(obj, LV_ALIGN_TOP_MID);
    lv_obj_add_event_cb(obj, top_drag_event_handler, LV_EVENT_PRESSING, drop_down_page_cont);
    lv_obj_add_event_cb(obj, top_drag_event_handler, LV_EVENT_RELEASED, drop_down_page_cont);
    lv_obj_set_style_opa(obj, LV_OPA_0, 0);

    // 滑动返回交互载体
    obj = lv_obj_create(lv_layer_top());
    lv_obj_set_size(obj, lv_pct(100), 20);
    lv_obj_set_align(obj, LV_ALIGN_BOTTOM_MID);
    //lv_obj_set_y(obj, -100);
    lv_obj_add_event_cb(obj, bottom_drag_event_handler, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(obj, bottom_drag_event_handler, LV_EVENT_RELEASED, NULL);
    lv_obj_set_style_opa(obj, LV_OPA_0, 0);

    g_page_cont = lv_obj_create(lv_screen_active());
    lv_obj_set_layout(g_page_cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(g_page_cont, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_size(g_page_cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(g_page_cont, lv_color_hex(0x00ff00), 0);

    for(uint16_t index = 0; index < APP_SUM; index++)
    {
        img = lv_image_create(g_page_cont);
        lv_obj_add_flag(img, LV_OBJ_FLAG_CLICKABLE);
        lv_image_set_src(img, &img_cogwheel_argb);
        lv_obj_set_user_data(img, g_page_list[index]);

        label = lv_label_create(img);
        lv_label_set_text_fmt(label, "PAGE[%d]", index+1);
        lv_obj_center(label);

        lv_obj_add_event_cb(img, event_handler, LV_EVENT_CLICKED, label);
    }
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
        g_cur_page_date = page_date;

        lv_obj_add_flag(page_cont, LV_OBJ_FLAG_HIDDEN);
    }

}

static void drop_down_page_cont_event_handler(lv_event_t * e)
{
    lv_obj_t * drop_down_page_cont = lv_event_get_target(e);
    lv_obj_set_y(drop_down_page_cont, -(lv_display_get_vertical_resolution(NULL)));
}

static void top_drag_event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    lv_obj_t * drop_down_page_cont = lv_event_get_user_data(e);

    if(code == LV_EVENT_PRESSING) {
        lv_indev_t * indev = lv_indev_active();
        if(indev == NULL)  return;

        lv_point_t vect;
        lv_indev_get_vect(indev, &vect);

        int32_t y = lv_obj_get_y_aligned(obj) + vect.y;
        lv_obj_set_y(obj, y);
        lv_obj_set_y(drop_down_page_cont, (y-480));
    }
    else if(code == LV_EVENT_RELEASED) {
        int32_t y = lv_obj_get_y_aligned(obj);
        if(y >= 120)
        {
            LV_LOG_USER("drop page show");
            lv_obj_set_y(drop_down_page_cont, 0);
        }

        lv_obj_set_y(obj, 0);
    }
}


static void bottom_drag_event_handler(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    lv_event_code_t code = lv_event_get_code(e);

    if(code == LV_EVENT_PRESSING) {
        lv_indev_t * indev = lv_indev_active();
        if(indev == NULL)  return;

        lv_point_t vect;
        lv_indev_get_vect(indev, &vect);

        int32_t y = lv_obj_get_y_aligned(obj) + vect.y;
        lv_obj_set_y(obj, y);

    }
    else if(code == LV_EVENT_RELEASED) {
        int32_t y = lv_obj_get_y_aligned(obj);
        if(y <= -120)
        {
            LV_LOG_USER("Page close");
            // 关闭页面
            if(g_cur_page_date) g_cur_page_date->close();
            g_cur_page_date = NULL;

            lv_obj_remove_flag(g_page_cont, LV_OBJ_FLAG_HIDDEN);
        }

        lv_obj_set_y(obj, 0);
    }
}

#endif
