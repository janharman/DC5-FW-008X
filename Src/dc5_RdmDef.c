/*
 * dc4_RdmDef.c
 *
 *  Created on: Apr 9, 2024
 *      Author: harma
 */

#include "rdm.h"
#include "dc5_Globals.h"
#include "dc5_RdmDef.h"

tRdmSetup					RdmSetup;					// RDM setup parameters rewritable by user
TRMD_Packet 				RDM_Packet;				// Data pro vysilani RDM
const unsigned int			cThisDeviceManufUID = THIS_DEVICE_MANUFACTURER_UID;

#ifdef COMPILATION_FOR__DWL
const tDmxPersonality		DmxPersonality[DMX_MODE_NUMBER_OF_MODES] =
{
		{
		/* Text			*/		"Intensity",
		/* ChNr			*/		1,
		/* SlotInfo		*/		{
				/* 0 		*/		{
				/* LabelID 	*/			SD_INTENSITY_MASTER,
				/* Name		*/			"Intensity",
									},
								},
		},
};

const char SensorDefinition[RDM_SENSOR_COUNT][30]=
{
		{0,		0,		1,		1,		0, 0,	3, 0xE8,		0, 0,		3, 0x52,		0, 	'C', 'h', 'i', 'p', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
};

const short SupportedParameterList[NUM_OF_ALL_SUPPORTED_IDS] =
{
		SWS__(E120_QUEUED_MESSAGE),					// 0020
		SWS__(E120_STATUS_MESSAGES),				// 0030
		SWS__(E120_STATUS_ID_DESCRIPTION),			// 0031
		SWS__(E120_DEVICE_MODEL_DESCRIPTION),		// 0080
		SWS__(E120_MANUFACTURER_LABEL),				// 0081
		SWS__(E120_DEVICE_LABEL),					// 0082
		SWS__(E120_DMX_PERSONALITY_DESCRIPTION),	// 00E1
		SWS__(E120_DMX_PERSONALITY),				// 00E0
		SWS__(E120_SLOT_INFO),						// 0120
		SWS__(E120_SLOT_DESCRIPTION),				// 0121
		SWS__(E120_SENSOR_DEFINITION),				// 0200
		SWS__(E120_SENSOR_VALUE),					// 0201
		SWS__(E120_DEVICE_HOURS),					// 0400
		SWS__(E120_DEVICE_POWER_CYCLES),			// 0405
		/* Manufacturer specific PIDs */
		SWS__(ALP_PID_WORKLIGHT_ENABLED),			// 8000
		SWS__(ALP_PID_WORKLIGHT_LEVEL),				// 8001
		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			// 8100
		SWS__(ALP_PID_FAN_MODE),					// B200
		SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	// 8110
};

const TParameterDescription ParamDescriptor[NUM_OF_MANUFACTURER_SPECIFIC_IDS] =
{
		/* 				PID							PDL 		Data Type		Command Class		Type					Unit				Prefix	Min Value	Max Value	Default V.	Description			*/
		{SWS__(ALP_PID_WORKLIGHT_ENABLED),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x00000000,	"Worklight Enabled"				},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,					0,					0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%]"			},
		{SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Hold Last after DMX Fail"		},
		{SWS__(ALP_PID_FAN_MODE),					1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x82,					0,					0,		0x00000000,	0x03000000,	0x03000000,	"Cooling Fan Mode"				},
		{SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET,		0x80,					0,					0,		0x00000000,	0x01000000,	0x00000000,	"CRMX Wireless DMX Enabled"		},
};

#endif


#ifdef COMPILATION_FOR__DSL
const tDmxPersonality		DmxPersonality[DMX_MODE_NUMBER_OF_MODES] =
{
	{
	/* Text			*/		"Intensity+Chromacity",
	/* ChNr			*/		2,
	/* SlotInfo		*/		{
			/* 0 		*/		{
			/* LabelID 	*/			SD_INTENSITY_MASTER,
			/* Name		*/			"Intensity",
								},
			/* 1 		*/		{
			/* LabelID 	*/			SD_COLOR_CORRECTION,
			/* Name		*/			"Chromacity",
								},
							},
	},
	{
	/* Text			*/		"Int.+Chrom.+Strobo",
	/* ChNr			*/		3,
	/* SlotInfo		*/		{
			/* 0 		*/		{
			/* LabelID 	*/			SD_INTENSITY_MASTER,
			/* Name		*/			"Intensity",
								},
			/* 1 		*/		{
			/* LabelID 	*/			SD_COLOR_CORRECTION,
			/* Name		*/			"Chromacity",
								},
			/* 2 		*/		{
			/* LabelID 	*/			SD_STROBE,
			/* Name		*/			"Strobe",
								},
							},
	},
};

const char SensorDefinition[RDM_SENSOR_COUNT][30]=
{
		{0,		0,		1,		1,		0, 0,	3, 0xE8,		0, 0,		3, 0x52,		0, 	'C', 'h', 'i', 'p', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
		{1,		0,		1,		1,		0, 0,	3, 0xE8,		0, 0,		3, 0x52,		0,	'L', 'E', 'D', 's', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
		{2,		5,		0x0A,	0,		0, 0,	3, 0xE8,		0, 0,		3, 0xE8,		0,	'L', 'E', 'D', 's', ' ', 'P', 'o', 'w', 'e', 'r', ' ', ' ', ' ', ' ', ' ', ' '},
};

const short SupportedParameterList[NUM_OF_ALL_SUPPORTED_IDS] =
{
		SWS__(E120_QUEUED_MESSAGE),					// 0020
		SWS__(E120_STATUS_MESSAGES),				// 0030
		SWS__(E120_DEVICE_MODEL_DESCRIPTION),		// 0080
		SWS__(E120_MANUFACTURER_LABEL),				// 0081
		SWS__(E120_DEVICE_LABEL),					// 0082
		SWS__(E120_DMX_PERSONALITY_DESCRIPTION),	// 00E1
		SWS__(E120_DMX_PERSONALITY),				// 00E0
		SWS__(E120_SLOT_INFO),						// 0120
		SWS__(E120_SLOT_DESCRIPTION),				// 0121
		SWS__(E120_SENSOR_DEFINITION),				// 0200
		SWS__(E120_SENSOR_VALUE),					// 0201
		SWS__(E120_DEVICE_HOURS),					// 0400
		SWS__(E120_DEVICE_POWER_CYCLES),			// 0405
		/* Manufacturer specific PIDs */
		SWS__(ALP_PID_WORKLIGHT_ENABLED),			// 8000
		SWS__(ALP_PID_WORKLIGHT_LEVEL),				// 8001
		SWS__(ALP_PID_WORKLIGHT_LEVEL_CHR),			// 8003
		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			// 8100
		SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	// C000
#ifdef FAN_MENU_IS_INCLUDED
		SWS__(ALP_PID_FAN_MODE),					// B0FA
#endif
};

const TParameterDescription ParamDescriptor[NUM_OF_MANUFACTURER_SPECIFIC_IDS] =
{
		/* 				PID							PDL 		Data Type		Command Class		Type					Unit				Prefix	Min Value	Max Value	Default V.	Description			*/
		{SWS__(ALP_PID_WORKLIGHT_ENABLED),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x00000000,	"Worklight Enabled"				},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,					0,					0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%]"			},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL_CHR),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,					0,					0,		0x01000000,	0x64000000,	0x00000000,	"Worklight Chromacity"			},
		{SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Hold Last after DMX Fail"		},
		{SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET,		0x80,					0,					0,		0x00000000,	0x01000000,	0x00000000,	"CRMX Wireless DMX Enabled"		},
#ifdef FAN_MENU_IS_INCLUDED
		{SWS__(ALP_PID_FAN_MODE),					1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x82,					0,					0,		0x00000000,	0x02000000,	0x02000000,	"Cooling Fan Mode"				},
#endif
};

#endif

#ifdef COMPILATION_FOR__DLL
const tDmxPersonality		DmxPersonality[DMX_MODE_NUMBER_OF_MODES] =
{
	{
	/* Text			*/		"RGBWI",
	/* ChNr			*/		5,
	/* SlotInfo		*/		{
			/* 0 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_RED,
			/* Name		*/			"Red",
								},
			/* 1 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_GREEN,
			/* Name		*/			"Green",
								},
			/* 2 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_BLUE,
			/* Name		*/			"Blue",
								},
			/* 3 		*/		{
			/* LabelID 	*/			SD_COLOR_CORRECTION,
			/* Name		*/			"White",
								},
			/* 4 		*/		{
			/* LabelID 	*/			SD_INTENSITY_MASTER,
			/* Name		*/			"Intensity",
								},
							},
	},
	{
	/* Text			*/		"RGBWIC",
	/* ChNr			*/		6,
	/* SlotInfo		*/		{
			/* 0 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_RED,
			/* Name		*/			"Red",
								},
			/* 1 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_GREEN,
			/* Name		*/			"Green",
								},
			/* 2 		*/		{
			/* LabelID 	*/			SD_COLOR_ADD_BLUE,
			/* Name		*/			"Blue",
								},
			/* 3 		*/		{
			/* LabelID 	*/			SD_COLOR_CORRECTION,
			/* Name		*/			"White",
								},
			/* 4 		*/		{
			/* LabelID 	*/			SD_INTENSITY_MASTER,
			/* Name		*/			"Intensity",
								},
			/* 5 		*/		{
			/* LabelID 	*/			SD_FIXTURE_CONTROL,
			/* Name		*/			"CTRL",
								},
							},
	},
};

#define SENS_MAX_TMP	1000		// Max Range Temperature * 10
#define SENS_NOR_TCH	700			// Normal Chip Temperature * 10
#define SENS_NOR_TLD	800			// Normal Leds Temperature * 10
#define SENS_MAX_PWR	1800		// Power Range * 10
#define SENS_NOR_PWR	1500		// Normal Power Range * 10

const char SensorDefinition[RDM_SENSOR_COUNT][30]=
{
	{0,	0,	1,		1,	0, 0, SENS_MAX_TMP>>8, SENS_MAX_TMP&0xFF, 0, 150, SENS_NOR_TCH>>8, SENS_NOR_TCH&0xFF,	0, 	'C', 'h', 'i', 'p', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
	{1,	0,	1,		1,	0, 0, SENS_MAX_TMP>>8, SENS_MAX_TMP&0xFF, 0, 150, SENS_NOR_TLD>>8, SENS_NOR_TLD&0xFF,	0,	'L', 'E', 'D', 's', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
	{2,	5,	0x0A,	1,	0, 0, SENS_MAX_PWR>>8, SENS_MAX_PWR&0xFF, 0, 0,   SENS_NOR_PWR>>8, SENS_NOR_PWR&0xFF,	0,	'L', 'E', 'D', 's', ' ', 'P', 'o', 'w', 'e', 'r', ' ', ' ', ' ', ' ', ' ', ' '},
};

const short SupportedParameterList[NUM_OF_ALL_SUPPORTED_IDS] =
{
		SWS__(E120_QUEUED_MESSAGE),					// 0020
		SWS__(E120_STATUS_MESSAGES),				// 0030
		SWS__(E120_DEVICE_MODEL_DESCRIPTION),		// 0080
		SWS__(E120_MANUFACTURER_LABEL),				// 0081
		SWS__(E120_DEVICE_LABEL),					// 0082
		SWS__(E120_DMX_PERSONALITY_DESCRIPTION),	// 00E1
		SWS__(E120_DMX_PERSONALITY),				// 00E0
		SWS__(E120_SLOT_INFO),						// 0120
		SWS__(E120_SLOT_DESCRIPTION),				// 0121
		SWS__(E120_SENSOR_DEFINITION),				// 0200
		SWS__(E120_SENSOR_VALUE),					// 0201
//		SWS__(E120_DEVICE_HOURS),					// 0400
//		SWS__(E120_DEVICE_POWER_CYCLES),			// 0405
		SWS__(E120_BOOT_SOFTWARE_VERSION_ID),		// 00C1
		SWS__(E120_BOOT_SOFTWARE_VERSION_LABEL),	// 00C2
		/* Manufacturer specific PIDs */
		SWS__(ALP_PID_WORKLIGHT_ENABLED),			// 8000
		SWS__(ALP_PID_WORKLIGHT_LEVEL),				// 8001
		SWS__(ALP_PID_WORKLIGHT_LEVEL_RED),			// 8002
		SWS__(ALP_PID_WORKLIGHT_LEVEL_GRN),			// 8003
		SWS__(ALP_PID_WORKLIGHT_LEVEL_BLU),			// 8004
		SWS__(ALP_PID_WORKLIGHT_LEVEL_WHI),			// 8005
		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			// 8100
		SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	// 8200
		SWS__(ALP_PID_SET_CHROMACITY_324456),		// 8400
#ifdef FAN_MENU_IS_INCLUDED
		SWS__(ALP_PID_FAN_MODE),					// 8500
#endif
};

const TParameterDescription ParamDescriptor[NUM_OF_MANUFACTURER_SPECIFIC_IDS] =
{
		/* 				PID							PDL 		Data Type		Command Class		Type	Unit	Prefix	Min Value	Max Value	Default V.	Description			*/
		{SWS__(ALP_PID_WORKLIGHT_ENABLED),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,	0,		0,		0x00000000,	0x01000000,	0x00000000,	"Worklight Enabled"					},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,	0,		0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%] - INTENSITY"	},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL_RED),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,	0,		0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%] - RED"			},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL_GRN),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,	0,		0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%] - GREEN"		},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL_BLU),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,	0,		0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%] - BLUE"		},
		{SWS__(ALP_PID_WORKLIGHT_LEVEL_WHI),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x81,	0,		0,		0x01000000,	0x64000000,	0x1E000000,	"Worklight Level [%] - WHITE"		},
		{SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,	0,		0,		0x00000000,	0x01000000,	0x01000000,	"Hold Last after DMX Fail"			},
		{SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET,		0x80,	0,		0,		0x00000000,	0x01000000,	0x00000000,	"CRMX Wireless DMX Enabled"			},
		{SWS__(ALP_PID_SET_CHROMACITY_324456),		1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x82,	0,		0,		0x00000000,	0x0200000,	0x00000000,	"Set Chromacity @full"				},
#ifdef FAN_MENU_IS_INCLUDED
		{SWS__(ALP_PID_FAN_MODE),					1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x82,	0,		0,		0x00000000,	0x02000000,	0x02000000,	"Cooling Fan Mode"					},
#endif
};

#endif


#ifdef COMPILATION_FOR__SPL
const tDmxPersonality		DmxPersonality[DMX_MODE_NUMBER_OF_MODES] =
{
		{
		/* Text			*/		"Channels Switch",
		/* ChNr			*/		4,
		/* SlotInfo		*/		{
				/* 0 		*/		{
				/* LabelID 	*/			SD_INTENSITY,
				/* Name		*/			"Power Ch1",
									},
				/* 1 		*/		{
				/* LabelID 	*/			SD_INTENSITY,
				/* Name		*/			"Power Ch2",
									},
				/* 2 		*/		{
				/* LabelID 	*/			SD_INTENSITY,
				/* Name		*/			"Power Ch3",
									},
				/* 3 		*/		{
				/* LabelID 	*/			SD_INTENSITY,
				/* Name		*/			"Power Ch4",
									},
								},
		}
};

const char SensorDefinition[RDM_SENSOR_COUNT][30]=
{
		{0,		0,		1,		1,		0, 0,	3, 0xE8,		0, 0,		3, 0x52,		0, 	'C', 'h', 'i', 'p', ' ', 'T', 'e', 'm', 'p', 'e', 'r', 'a', 't', 'u', 'r', 'e'},
};

const short SupportedParameterList[NUM_OF_ALL_SUPPORTED_IDS] =
{
		SWS__(E120_QUEUED_MESSAGE),					// 0020
		SWS__(E120_STATUS_MESSAGES),				// 0030
		SWS__(E120_STATUS_ID_DESCRIPTION),			// 0031
		SWS__(E120_DEVICE_MODEL_DESCRIPTION),		// 0080
		SWS__(E120_MANUFACTURER_LABEL),				// 0081
		SWS__(E120_DEVICE_LABEL),					// 0082
		SWS__(E120_DMX_PERSONALITY_DESCRIPTION),	// 00E1
		SWS__(E120_DMX_PERSONALITY),				// 00E0
		SWS__(E120_SLOT_INFO),						// 0120
		SWS__(E120_SLOT_DESCRIPTION),				// 0121
		SWS__(E137_DMX_FAIL_MODE),					// 0141
		SWS__(E120_SENSOR_DEFINITION),				// 0200
		SWS__(E120_SENSOR_VALUE),					// 0201
		SWS__(E120_DEVICE_HOURS),					// 0400
		SWS__(E120_DEVICE_POWER_CYCLES),			// 0405
		/* Manufacturer specific PIDs */
		SWS__(ALP_PID_ALWAYS_ON__CH1),				// 8080
		SWS__(ALP_PID_ALWAYS_ON__CH2),				// 8081
		SWS__(ALP_PID_ALWAYS_ON__CH3),				// 8082
		SWS__(ALP_PID_ALWAYS_ON__CH4),				// 8083
		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			// 8100
		SWS__(ALP_PID_FAN_MODE),					// B200
		SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	// 8110
};

const TParameterDescription ParamDescriptor[NUM_OF_MANUFACTURER_SPECIFIC_IDS] =
{
		/* 				PID							PDL 		Data Type		Command Class		Type					Unit				Prefix	Min Value	Max Value	Default V.	Description			*/
		{SWS__(ALP_PID_ALWAYS_ON__CH1),				1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Ch 1 Always ON"				},
		{SWS__(ALP_PID_ALWAYS_ON__CH2),				1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Ch 2 Always ON"				},
		{SWS__(ALP_PID_ALWAYS_ON__CH3),				1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Ch 3 Always ON"				},
		{SWS__(ALP_PID_ALWAYS_ON__CH4),				1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Ch 4 Always ON"				},
		{SWS__(ALP_PID_HOLD_LAST_DMX_FAIL),			1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x80,					0,					0,		0x00000000,	0x01000000,	0x01000000,	"Hold Last after DMX Fail"		},
		{SWS__(ALP_PID_FAN_MODE),					1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET_SET,	0x82,					0,					0,		0x00000000,	0x03000000,	0x03000000,	"Cooling Fan Mode"				},
		{SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED),	1,	E120_DS_UNSIGNED_BYTE,	E120_CC_GET,		0x80,					0,					0,		0x00000000,	0x01000000,	0x00000000,	"CRMX Wireless DMX Enabled"		},
};

#endif

__attribute__((section(".flash_Rdm")))
const tRdmSetup 				FLASH_RdmSetup =
{
	RDM_DEVICE_DEFAULT_SERIAL_NR,		// DeviceSerialNr
	RDM_DEVICE_DEFAULT_LABEL
};

// FLASH_PAGE --> FLASH_PRGADR
/* Start of this segment is loaded by addresses directly in *.ld file. */
__attribute__((section(".flash_PrgAdr")))
const tFirmwareInfo				FLASH_FirmwareInfo =
{
	/* Model ID			*/		RDM_DEVICE_MODEL_ID,
	/* Fw Version		*/		FIRMWARE_VERSION_HEX,
	/* Hw Version		*/		DC5_HW_VERSION_HEX,
	/* Fw Date			*/		FIRMWARE_DATE,
	/* Configuration	*/		CONFIGURATION_STRING,
	/* FwTxt			*/		APPLICATION_FW_VERSION,
	/* HwTxt			*/		DC5_HW_VERSION,
	/* DtTxt			*/		FIRMWARE_DATE_TXT
};


