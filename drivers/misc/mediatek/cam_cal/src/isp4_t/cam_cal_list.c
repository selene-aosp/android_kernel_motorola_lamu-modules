// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 */

#include <linux/kernel.h>
#include "cam_cal_list.h"
#include "eeprom_i2c_common_driver.h"
#include "eeprom_i2c_custom_driver.h"
#include "kd_imgsensor.h"

#ifdef IMGSENSOR_PROJECT_SELENE
/*
 * selene depth sensors (GC02M1B_SUNNY, OV02B1B_OFILM) read their OTP through
 * the sensor driver in imgsensor_isp4_t.ko (EXPORT_SYMBOL_GPL there).
 */
extern unsigned int gc02m1_read_otp_info(struct i2c_client *client,
		unsigned int addr, unsigned char *data, unsigned int size);
extern unsigned int ov02b1b_read_otp_info(struct i2c_client *client,
		unsigned int addr, unsigned char *data, unsigned int size);
#endif

struct stCAM_CAL_LIST_STRUCT g_camCalList[] = {
#ifdef IMGSENSOR_PROJECT_SELENE
	{OV50C40_OFILM_MAIN_SENSOR_ID, 0xA2, Common_read_region},
	{S5KJN1_OFILM_MAIN_SENSOR_ID, 0xA2, Common_read_region},
	{OV50C40_QTECH_MAIN_SENSOR_ID, 0xA2, Common_read_region},
	{GC02M1_MACRO_AAC_SENSOR_ID, 0xA4, Common_read_region},
	{GC02M1_MACRO_SY_SENSOR_ID, 0xA4, Common_read_region},
	{IMX355_SUNNY_ULTRA_SENSOR_ID, 0xA0, Common_read_region},
	{IMX355_AAC_ULTRA_SENSOR_ID, 0xA0, Common_read_region},
	{OV8856_OFILM_FRONT_SENSOR_ID, 0xA2, Common_read_region},
	{OV8856_AAC_FRONT_SENSOR_ID, 0xA2, Common_read_region},
	{GC02M1B_SENSOR_ID1, 0xA2, gc02m1_read_otp_info},
	{OV02B1B_OFILM_SENSOR_ID, 0xA2, ov02b1b_read_otp_info},
	{OV50C40_OFILM_MAIN_SENSOR_INDIA_ID, 0xA2, Common_read_region},
	{S5KJN1_OFILM_MAIN_SENSOR_INDIA_ID, 0xA2, Common_read_region},
	{OV50C40_QTECH_MAIN_SENSOR_INDIA_ID, 0xA2, Common_read_region},
	{GC02M1_MACRO_AAC_SENSOR_INDIA_ID, 0xA4, Common_read_region},
	{GC02M1_MACRO_SY_SENSOR_INDIA_ID, 0xA4, Common_read_region},
	{IMX355_SUNNY_ULTRA_SENSOR_INDIA_ID, 0xA0, Common_read_region},
	{IMX355_AAC_ULTRA_SENSOR_INDIA_ID, 0xA0, Common_read_region},
	{OV8856_OFILM_FRONT_SENSOR_INDIA_ID, 0xA2, Common_read_region},
	{OV8856_AAC_FRONT_SENSOR_INDIA_ID, 0xA2, Common_read_region},
	{GC02M1B_SUNNY_SENSOR_INDIA_ID, 0xA2, gc02m1_read_otp_info},
	{OV02B1B_OFILM_SENSOR_INDIA_ID, 0xA2, ov02b1b_read_otp_info},
	{S5KJN1_OFILM_MAIN_SENSOR_CN_ID, 0xA2, Common_read_region},
	{OV50C40_QTECH_MAIN_SENSOR_CN_ID, 0xA2, Common_read_region},
	{IMX355_SUNNY_ULTRA_SENSOR_CN_ID, 0xA0, Common_read_region},
	{IMX355_AAC_ULTRA_SENSOR_CN_ID, 0xA0, Common_read_region},
#else
	/*Below is commom sensor */
	{S5KJNSSQ_SENSOR_ID, 0xA0, Common_read_region},
	{GC50F6_SENSOR_ID, 0xA0, Common_read_region},
	{GC08A8_SENSOR_ID,   0x62, gc08a8_read_region},
	{OV08D10_SENSOR_ID,  0xA0, Common_read_region},
	{SC820CS_SENSOR_ID,  0x6C, sc820cs_sunwin_read_region},
	{SC820CS_SENSOR_ID,  0x20, sc820cs_sunwin_read_region},
	{GC05A2_SENSOR_ID,   0x7E, gc05a2sub_read_region},
	{SC520CS_SENSOR_ID,  0x6C, sc520cs_read_region},
	{GC08A8SPY_SENSOR_ID,0x62, gc08a8spy_read_region},
#endif
    /*  ADD before this line */
	{0, 0, 0}       /*end of list */
};

unsigned int cam_cal_get_sensor_list(
	struct stCAM_CAL_LIST_STRUCT **ppCamcalList)
{
	if (ppCamcalList == NULL)
		return 1;

	*ppCamcalList = &g_camCalList[0];
	return 0;
}


