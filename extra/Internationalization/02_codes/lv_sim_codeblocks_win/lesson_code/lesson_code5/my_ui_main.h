/**
 * @file my_ui_main.h
 *
 */

#ifndef MY_UI_MAIN_H
#define MY_UI_MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#if 1

#include "../../lvgl/lvgl.h"
#include "../translations/lv_i18n.h"

/*********************
 *      DEFINES
 *********************/
/*
打开页面： page_open
关闭页面： page_close
*/
typedef struct{
    lv_obj_t * page_cont;
    uint16_t (*open)(void);
    uint16_t (*close)(void);
}lv_my_ui_page_date_t;




/**********************
 * GLOBAL PROTOTYPES
 **********************/


/**********************
 *      MACROS
 **********************/

void my_ui_main_init(void);

void my_ui_main_go_back_handle(void);

#endif /*LV_USE_BUTTON*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*MY_UI_MAIN_H*/
