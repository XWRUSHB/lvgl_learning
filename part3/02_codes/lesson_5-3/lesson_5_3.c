/**
 ******************************************************************************
 * @file    lesson_5_3.c
 * @author  百问科技
 * @version V1.0
 * @date    2025-2-14
 * @brief	Lesson 5_3 demo
 ******************************************************************************
 * Change Logs:
 * Date           Author          Notes
 * 2025-2-14     zhouyuebiao     First version
 ******************************************************************************
 * @attention
 *
 * Copyright (C) 2008-2024 深圳百问网科技有限公司<https://www.100ask.net/>
 * All rights reserved
 *
 * 代码配套的视频教程：
 *      B站：   https://www.bilibili.com/video/BV1WE421K75k
 *      百问网：https://fnwcn.xetslk.com/s/39njGj
 *      淘宝：  https://detail.tmall.com/item.htm?id=779667445604
 *
 * 本程序遵循MIT协议, 请遵循协议！
 * 免责声明: 百问网编写的文档, 仅供学员学习使用, 可以转发或引用(请保留作者信息),禁止用于商业用途！
 * 免责声明: 百问网编写的程序, 仅供学习参考，假如被用于商业用途, 但百问网不承担任何后果！
 *
 * 百问网学习平台   : https://www.100ask.net
 * 百问网交流社区   : https://forums.100ask.net
 * 百问网LVGL文档   : https://lvgl.100ask.net
 * 百问网官方B站    : https://space.bilibili.com/275908810
 * 百问网官方淘宝   : https://100ask.taobao.com
 * 百问网微信公众号 ：百问科技 或 baiwenkeji
 * 联系我们(E-mail):  support@100ask.net 或 fae_100ask@163.com
 *
 *                             版权所有，盗版必究。
 ******************************************************************************
 */

/*********************
 *      INCLUDES
 *********************/

#if 1

#include "lesson_5_3.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
static void lesson_5_3(void)
{
	// 拓展学习：https://www.bilibili.com/video/BV17y411e75Z
	lv_font_t *my_font = lv_binfont_create("A:/mnt/UDISK/my_font_bin_24.bin");
	if(my_font == NULL) return;

	lv_obj_t * label = lv_label_create(lv_screen_active());
	lv_obj_center(label);
	lv_obj_set_style_text_font(label, my_font, 0);
	
    // 注意：如果要显示中文，需要将代码文件的编码格式设置为 utf-8！
	lv_label_set_text(label, "你好，百问网DshanMCUH7R，LVGL。");

	/*如果不再需要字体显示文字，则释放字体*/
	//lv_binfont_destroy(my_font);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/


#endif /* LV_USE_LESSON_DEMO_5_3 */
