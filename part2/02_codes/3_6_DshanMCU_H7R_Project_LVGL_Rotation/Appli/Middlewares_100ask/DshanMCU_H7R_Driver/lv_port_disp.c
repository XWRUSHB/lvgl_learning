/**
 * @file lv_port_disp_templ.c
 *
 */

/*Copy this file as "lv_port_disp.c" and set this value to "1" to enable content*/
#if 1

/*********************
 *      INCLUDES
 *********************/
#include "lv_port_disp.h"
#include <stdbool.h>
#include <string.h>

#include "ltdc.h"
#include "dma2d.h"

/*********************
 *      DEFINES
 *********************/
#define STM32_DMA2D_MODE 1

// https://lvgl.100ask.net/master/porting/display.html#rotation
#define SET_ROTATION_TEST 1

#define MY_DISP_HOR_RES    LCD_100ASK_W
#define MY_DISP_VER_RES    LCD_100ASK_H

#ifndef MY_DISP_HOR_RES
    #warning Please define or replace the macro MY_DISP_HOR_RES with the actual screen width, default value 320 is used for now.
    #define MY_DISP_HOR_RES    320
#endif

#ifndef MY_DISP_VER_RES
    #warning Please define or replace the macro MY_DISP_VER_RES with the actual screen height, default value 240 is used for now.
    #define MY_DISP_VER_RES    240
#endif

#if STM32_DMA2D_MODE == 1
static void disp_flush_complete (DMA2D_HandleTypeDef*);
#endif

#define BYTE_PER_PIXEL (LV_COLOR_FORMAT_GET_SIZE(LV_COLOR_FORMAT_RGB565)) /*will be 2 for RGB565 */

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void disp_init(void);

static void disp_flush(lv_display_t * disp, const lv_area_t * area, uint8_t * px_map);

#if SET_ROTATION_TEST == 1
static void my_disp_event_cb(lv_event_t * e);

static void my_lv_dropdown_set_rotation(void);
static void dropdown_set_rotation_event_handler(lv_event_t * e);
#endif
/**********************
 *  STATIC VARIABLES
 **********************/

#if SET_ROTATION_TEST == 0
static uint8_t * buf_1 = (uint8_t *)(uint32_t) 0xC0000000;
static uint8_t * buf_2 = (uint8_t *)(uint32_t) 0xC0100000;
#else
static uint8_t * buf_3 = (uint8_t *)(uint32_t) 0xC0200000;
#endif
/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_port_disp_init(void)
{
    /*-------------------------
     * Initialize your display
     * -----------------------*/
    disp_init();

    /*------------------------------------
     * Create a display and set a flush_cb
     * -----------------------------------*/
    lv_display_t * disp = lv_display_create(MY_DISP_HOR_RES, MY_DISP_VER_RES);
    lv_display_set_flush_cb(disp, disp_flush);

#if SET_ROTATION_TEST == 1
    //lv_display_set_rotation(NULL, LV_DISPLAY_ROTATION_0);
    lv_display_add_event_cb(disp, my_disp_event_cb, LV_EVENT_RESOLUTION_CHANGED, NULL);
    my_lv_dropdown_set_rotation();
#endif

#if STM32_DMA2D_MODE == 0
    /* Example 1
     * One buffer for partial rendering*/
    //LV_ATTRIBUTE_MEM_ALIGN
    //static uint8_t buf_1_1[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];            /*A buffer for 10 rows*/
    //lv_display_set_buffers(disp, buf_1_1, NULL, sizeof(buf_1_1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    //lv_display_set_buffers(disp, (uint8_t*) ((uint32_t) 0xC0000000), NULL, (MY_DISP_HOR_RES*MY_DISP_VER_RES*BYTE_PER_PIXEL), LV_DISPLAY_RENDER_MODE_FULL);
    //lv_display_set_buffers(disp, buf_2, NULL, (MY_DISP_HOR_RES*MY_DISP_VER_RES*BYTE_PER_PIXEL), LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_buffers(disp, buf_1, buf_2, (MY_DISP_HOR_RES*MY_DISP_VER_RES*BYTE_PER_PIXEL), LV_DISPLAY_RENDER_MODE_DIRECT);
#else
    // 使用SDRAM
    //lv_display_set_buffers(disp, buf_2, NULL, (MY_DISP_HOR_RES*MY_DISP_VER_RES*BYTE_PER_PIXEL), LV_DISPLAY_RENDER_MODE_PARTIAL);

    // 使用内部RAM
    __attribute__((section(".lv_ram"))) static uint8_t buf1[256*1024];
    lv_display_set_buffers(disp, (void*) buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* DMA2D传输完成的回调中断 */
	hdma2d.XferCpltCallback = disp_flush_complete;
#endif

#if 0
    /* Example 2
     * Two buffers for partial rendering
     * In flush_cb DMA or similar hardware should be used to update the display in the background.*/
    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf_2_1[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];

    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf_2_2[MY_DISP_HOR_RES * 10 * BYTE_PER_PIXEL];
    lv_display_set_buffers(disp, buf_2_1, buf_2_2, sizeof(buf_2_1), LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Example 3
     * Two buffers screen sized buffer for double buffering.
     * Both LV_DISPLAY_RENDER_MODE_DIRECT and LV_DISPLAY_RENDER_MODE_FULL works, see their comments*/
    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf_3_1[MY_DISP_HOR_RES * MY_DISP_VER_RES * BYTE_PER_PIXEL];

    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf_3_2[MY_DISP_HOR_RES * MY_DISP_VER_RES * BYTE_PER_PIXEL];
    lv_display_set_buffers(disp, buf_3_1, buf_3_2, sizeof(buf_3_1), LV_DISPLAY_RENDER_MODE_DIRECT);
#endif
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/*Initialize your display and the required peripherals.*/
static void disp_init(void)
{
    /*You code here*/
}

volatile bool disp_flush_enabled = true;

/* Enable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_enable_update(void)
{
    disp_flush_enabled = true;
}

/* Disable updating the screen (the flushing process) when disp_flush() is called by LVGL
 */
void disp_disable_update(void)
{
    disp_flush_enabled = false;
}

/*Flush the content of the internal buffer the specific area on the display.
 *`px_map` contains the rendered image as raw pixel map and it should be copied to `area` on the display.
 *You can use DMA or any hardware acceleration to do this operation in the background but
 *'lv_display_flush_ready()' has to be called when it's finished.*/
static void disp_flush(lv_display_t * disp_drv, const lv_area_t * area, uint8_t * px_map)
{
    if(disp_flush_enabled) {
        /*The most simple case (but also the slowest) to put all pixels to the screen one-by-one*/
#if 0
        int32_t x;
        int32_t y;
        for(y = area->y1; y <= area->y2; y++) {
            for(x = area->x1; x <= area->x2; x++) {
                /*Put a pixel to the display. For example:*/
                /*put_px(x, y, *px_map)*/
                px_map++;
            }
        }
#endif

#if STM32_DMA2D_MODE == 0
#if SET_ROTATION_TEST == 0
        if(lv_display_flush_is_last(disp_drv))
		{
			SCB_CleanInvalidateDCache();
			while (!(LTDC->CDSR & LTDC_CDSR_VSYNCS));
			//memcpy(buf_1, buf_2, (MY_DISP_HOR_RES*MY_DISP_VER_RES*BYTE_PER_PIXEL));
			HAL_LTDC_SetAddress(&hltdc, (uint32_t)(lv_display_get_buf_active(lv_display_get_default())->data), LTDC_LAYER_1);
		}
#else

        if(lv_display_flush_is_last(disp_drv))
		{
			SCB_CleanInvalidateDCache();
			while (!(LTDC->CDSR & LTDC_CDSR_VSYNCS));


			lv_display_rotation_t rotation = lv_display_get_rotation(lv_display_get_default());
			lv_draw_sw_rotate((lv_display_get_buf_active(lv_display_get_default())->data), buf_3, \
							  LCD_100ASK_W, LCD_100ASK_H, LCD_100ASK_W * 2, LCD_100ASK_W * 2, \
							  rotation, LV_COLOR_FORMAT_RGB565);

			HAL_LTDC_SetAddress(&hltdc, buf_3, LTDC_LAYER_1);
		}
#endif


#else

#if SET_ROTATION_TEST == 0
    	lv_coord_t width = lv_area_get_width(area);
    	lv_coord_t height = lv_area_get_height(area);

    	SCB_CleanInvalidateDCache();

    	DMA2D->CR = 0x0U << DMA2D_CR_MODE_Pos;
    	DMA2D->FGPFCCR = DMA2D_INPUT_RGB565;	// 设置前景色颜色格式
    	DMA2D->FGMAR = (uint32_t)px_map;		// 设置前景数据内存地址
    	DMA2D->FGOR = 0;						// 设置前景数据传输偏移
    	DMA2D->OPFCCR = DMA2D_OUTPUT_RGB565;	// 设置颜色格式
    	DMA2D->OMAR = hltdc.LayerCfg[0].FBStartAdress + 2 * \
    				(area->y1 * MY_DISP_HOR_RES + area->x1); // 填充区域的起始内存地址
    	DMA2D->OOR = MY_DISP_HOR_RES - width;	// 行偏移，即每行多少像素（以像素为单位）
    	DMA2D->NLR = (width << DMA2D_NLR_PL_Pos) | (height << DMA2D_NLR_NL_Pos); // 设置填充区域的宽和高（单位：像素）
    	DMA2D->IFCR = 0x3FU;		 /* 设置DMA2D中断标志清除寄存器 */
    	DMA2D->CR |= DMA2D_CR_TCIE;
    	DMA2D->CR |= DMA2D_CR_START; /* 启动传输 */

#else
    	lv_display_rotation_t rotation = lv_display_get_rotation(lv_display_get_default());

    	lv_area_t my_area;
    	memcpy(&my_area, area, sizeof(lv_area_t));
    	lv_display_rotate_area(lv_display_get_default(), &my_area);

    	lv_coord_t width = lv_area_get_width(area);
    	lv_coord_t height = lv_area_get_height(area);

    	if((rotation == LV_DISPLAY_ROTATION_90) ||\
		   (rotation == LV_DISPLAY_ROTATION_270))
		{
			lv_draw_sw_rotate(px_map, buf_3, \
							  width, height, width * 2,  height * 2, \
							  rotation, LV_COLOR_FORMAT_RGB565);
		}
		else
		{
			lv_draw_sw_rotate(px_map, buf_3, \
							  width, height, width * 2,  width * 2, \
							  rotation, LV_COLOR_FORMAT_RGB565);
		}

    	width = lv_area_get_width(&my_area);
    	height = lv_area_get_height(&my_area);

    	SCB_CleanInvalidateDCache();

		DMA2D->CR = 0x0U << DMA2D_CR_MODE_Pos;
		DMA2D->FGPFCCR = DMA2D_INPUT_RGB565;	// 设置前景色颜色格式

		DMA2D->FGMAR = (uint32_t)px_map;		// 设置前景数据内存地址
		if((rotation == LV_DISPLAY_ROTATION_90)  ||\
		   (rotation == LV_DISPLAY_ROTATION_180) ||\
		   (rotation == LV_DISPLAY_ROTATION_270))
		{
			DMA2D->FGMAR = (uint32_t)buf_3;		// 设置前景数据内存地址
		}

		DMA2D->FGOR = 0;						// 设置前景数据传输偏移
		DMA2D->OPFCCR = DMA2D_OUTPUT_RGB565;	// 设置颜色格式
		DMA2D->OMAR = hltdc.LayerCfg[0].FBStartAdress + 2 * \
					(my_area.y1 * MY_DISP_HOR_RES + my_area.x1); // 填充区域的起始内存地址
		DMA2D->OOR = MY_DISP_HOR_RES - width;	// 行偏移，即每行多少像素（以像素为单位）
		DMA2D->NLR = (width << DMA2D_NLR_PL_Pos) | (height << DMA2D_NLR_NL_Pos); // 设置填充区域的宽和高（单位：像素）
		DMA2D->IFCR = 0x3FU;		 /* 设置DMA2D中断标志清除寄存器 */
		DMA2D->CR |= DMA2D_CR_TCIE;
		DMA2D->CR |= DMA2D_CR_START; /* 启动传输 */

#endif

#endif

    }

#if STM32_DMA2D_MODE == 0
    /*IMPORTANT!!!
     *Inform the graphics library that you are ready with the flushing*/
    lv_display_flush_ready(disp_drv);
#endif
}


#if STM32_DMA2D_MODE == 1

static void disp_flush_complete (DMA2D_HandleTypeDef *hdma2d)
{
  lv_display_flush_ready(lv_display_get_default());
}

#endif

#if SET_ROTATION_TEST == 1
static void my_disp_event_cb(lv_event_t * e)
{
    //lv_event_code_t code = lv_event_get_code(e);
    lv_display_t * disp = lv_event_get_target(e);

    LV_LOG_USER("Set hardware rotation here!");

    lv_display_rotation_t rotation = lv_display_get_rotation(disp);
    switch(rotation) {
	   case LV_DISPLAY_ROTATION_0:
		   LV_LOG_USER("Set LV_DISPLAY_ROTATION_0");
		   // 调用函数，设置硬件旋转
		   break;
	   case LV_DISPLAY_ROTATION_90:
		   LV_LOG_USER("Set LV_DISPLAY_ROTATION_90");
		   // 调用函数，设置硬件旋转
		   break;
	   case LV_DISPLAY_ROTATION_180:
		   LV_LOG_USER("Set LV_DISPLAY_ROTATION_180");
		   // 调用函数，设置硬件旋转
		   break;
	   case LV_DISPLAY_ROTATION_270:
		   LV_LOG_USER("Set LV_DISPLAY_ROTATION_270");
		   // 调用函数，设置硬件旋转
		   break;
	   default:
		   LV_LOG_USER("Set LV_DISPLAY_ROTATION_0");
		   // 调用函数，设置硬件旋转
		   break;
   }
}

static void my_lv_dropdown_set_rotation(void)
{

    /*Create a normal drop down list*/
    lv_obj_t * dd = lv_dropdown_create(lv_layer_sys());
    lv_dropdown_set_options(dd, "ROTATION_0\n"
								"ROTATION_90\n"
								"ROTATION_180\n"
								"ROTATION_270");

    lv_obj_align(dd, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_event_cb(dd, dropdown_set_rotation_event_handler, LV_EVENT_VALUE_CHANGED, NULL);
}

static void dropdown_set_rotation_event_handler(lv_event_t * e)
{
    //lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);

	char buf[32];
	lv_dropdown_get_selected_str(obj, buf, sizeof(buf));
	//LV_LOG_USER("Option: %s", buf);

	if(strcmp(buf, "ROTATION_0")   == 0)
	{
		lv_display_set_rotation(NULL, LV_DISPLAY_ROTATION_0);
		LV_LOG_USER("Set LV_DISPLAY_ROTATION_0");
	}
	else if(strcmp(buf, "ROTATION_90")  == 0)
	{
		lv_display_set_rotation(NULL, LV_DISPLAY_ROTATION_90);
		LV_LOG_USER("Set LV_DISPLAY_ROTATION_90");
	}
	else if(strcmp(buf, "ROTATION_180") == 0)
	{
		lv_display_set_rotation(NULL, LV_DISPLAY_ROTATION_180);
		LV_LOG_USER("Set LV_DISPLAY_ROTATION_180");
	}
	else if(strcmp(buf, "ROTATION_270") == 0)
	{
		lv_display_set_rotation(NULL, LV_DISPLAY_ROTATION_270);
		LV_LOG_USER("Set LV_DISPLAY_ROTATION_270");
	}

}


#endif

#else /*Enable this file at the top*/

/*This dummy typedef exists purely to silence -Wpedantic.*/
typedef int keep_pedantic_happy;
#endif
