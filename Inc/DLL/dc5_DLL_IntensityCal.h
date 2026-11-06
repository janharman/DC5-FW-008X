/*
 * dc4_DSL_IntensityCal.h
 *
 *  Created on: Dec 18, 2024
 *      Author: harma
 */

#ifndef DSL_DC4_DSL_INTENSITYCAL_H_
#define DSL_DC4_DSL_INTENSITYCAL_H_

#define CALIBR_LVL_TEMP					2
#define CALIBR_LVL_CCT					3
#define CALIBR_LVL_COLOR				4
#define CALIBR_LVL_LEVEL				11

#define CALLVL_TEMP_LOW					0
#define CALLVL_DIF_HIGH					1
#define CALLVL_CCT_3200K				0
#define CALLVL_CCT_4400K				1
#define CALLVL_CCT_5600K				2
#define CALLVL_COLOR_CW					0
#define CALLVL_COLOR_WW					1
#define CALLVL_COLOR_RD					2
#define CALLVL_COLOR_GR					3

#define CALLVL_RDM_BATCH_SIZE			(CALIBR_LVL_COLOR*CALIBR_LVL_LEVEL)
extern const float FLASH_Calibration_Level_Data[CALIBR_LVL_TEMP][CALIBR_LVL_CCT][CALIBR_LVL_COLOR][CALIBR_LVL_LEVEL];
extern const float IntensityCalibrTab3200[4][11];
extern const float IntensityCalibrTab4400[4][11];
extern const float IntensityCalibrTab5600[4][11];

#endif /* DSL_DC4_DSL_INTENSITYCAL_H_ */
