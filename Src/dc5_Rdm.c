/*
 * a2Rdm.c
 *
 *  Created on: 11. 1. 2016
 *      Author: J�n Harman
 */

/* Project includes */
#include "stm32h5xx.h"				// only for debug
#include <string.h>
#include <stdlib.h>
#include "dc5_Globals.h"
#include "dc5_RdmDef.h"
#include "dc5_Rdm.h"
#include "dc5_DisplayConst.h"
#include "dc5_Flash.h"
#include "rdm.h"
#include "dc5_Boot_Glob.h"
#include "dc5_Display.h"
#ifdef DEVICE_CAN_BE_CALIBRATED
#ifdef COMPILATION_FOR__DLL
#include <dc5_DLL_IntensityCal.h>
#endif
#ifdef COMPILATION_FOR__DSL
#include <dc5_DSL_IntensityCal.h>
#endif
#endif

/* Global variables */
unsigned int			RDM_QueuedMessages[QUEUED_MESSAGES_BUFF_MAX];	// Message Queue
unsigned int			RDM_QueuedMsgPtr;			// Pointer to first free message record. If zero, no message is in the queue
int						RDM_WriteCalibrationDataConfirm = 0;
int						RDM_WriteDataError = 0;

#define MR_MESSAGE_IS_NOT_VALID_RDM_PACKET							0
#define MR_MESSAGE_IS_VALID_RDM_PACKET_BUT_NOT_FOR_THIS_DEVICE		1
#define MR_MESSAGE_IS_BROADCAST_TYPE								2
#define MR_MESSAGE_IS_FOR_THIS_DEVICE								3

#define ALL_MANUFACTURERS_UID		0xFFFF
#define ALL_DEVICES_UID				0xFFFFFFFF

#define	DI_RDM_PROTOCOL_VERSION			0x0100
#define	DI_PRODUCT_CATEGORY				E120_PRODUCT_CATEGORY_POWER_CONTROL
#define DI_SOFTWARE_VERSION				((*(int*)FIRMWARE_VERSION)-(*(int*)"0000"))
#define	RDM_WRITE_SN_CC					0x84
#define RDM_WRITE_SN_TRAIL_CODE			0x3B

unsigned short			ManufacturerUID;		// Manufacturer UID
unsigned int			DeviceUID;				// Device UID
unsigned short			ManufacturerUID_SWP;	// Manufacturer UID
unsigned int			DeviceUID_SWP;			// Device UID
int						DeviceIsMuted;			// Muting of the device itself
unsigned short			Remote_ManufactUID;		// Controller Manufacturer UID
unsigned int			Remote_DeviceUID;		// Controller Device UID
unsigned int *			GoToBootloaderCode;		// Code for go to bootloader after restart

//extern void Bytes_To_Hexadecimal(unsigned char * data, unsigned char * arr, unsigned char count, unsigned char byte_delimiter);
void Execute_GET_Command_Class(unsigned char * d, int msg_type);
//extern float eeCalibrationConstants[NUM_OF_CHROMACITIES][NUM_OF_STUDIO_CHANNELS];

int __changeEndian(unsigned int num)
{
	return __builtin_bswap32(num);
//	register int ret = num;
//	__asm(" rev r0, r0");
//	__asm(" bx lr");
//	return ret;
}

unsigned short __swapShort(unsigned short s)
{
	return (s>>8) + (s<<8);
}

int Count_Packet_CRC(char * d, int count)
{
	int crc = 0;
	while (count--) crc += *d++;
	return crc;
}

void writeAndSetDeviceLabel(int cnt, unsigned char * data)
{
	char * label = RdmSetup.DeviceLabel;
	while (cnt--)
		*label++ = *data++;
	*label = 0;
	SaveSetupParametersToFLASH(WRITE_TO_FLASH__RDM_SETTINGS, 0);
}

int UID_in_range(unsigned char * d)
{
	// Low range
	unsigned short mid;
	unsigned int uid;

	mid = __swapShort(*(unsigned short*)d);
	if (mid > ManufacturerUID) return 0;
	if (mid == ManufacturerUID)
	{
			uid = __changeEndian(*(unsigned int*)&d[2]);
			if (uid > DeviceUID) return 0;
	}
	// High range
	mid = __swapShort(*(unsigned short*)&d[6]);
	if (mid < ManufacturerUID) return 0;
	if (mid == ManufacturerUID)
	{
			uid = __changeEndian(*(unsigned int*)&d[8]);
			if (uid < DeviceUID) return 0;
	}
	return 1;
}

void Fill_Default_RDM_DataMessagePlusCRC(int PDL)
{
	unsigned short crc;

	RDM_Packet.StartCode = E120_SC_RDM;
	RDM_Packet.SubStartCode = E120_SC_SUB_MESSAGE;
	RDM_Packet.MessageLength = EMPTY_MESSAGE_LENGTH_WO_CRC + RDM_Packet.ParameterDataLength;
	RDM_Packet.DestinUID.ManufacturerUID = Remote_ManufactUID;
	RDM_Packet.DestinUID.DeviceUID = Remote_DeviceUID;
	RDM_Packet.SourceUID.ManufacturerUID = ManufacturerUID_SWP;
	RDM_Packet.SourceUID.DeviceUID = DeviceUID_SWP;
	RDM_Packet.PortID = 0;
	RDM_Packet.MessageCount = RDM_QueuedMsgPtr;
	RDM_Packet.SubDevice = 0;
	crc = Count_Packet_CRC((char*)&RDM_Packet, RDM_Packet.MessageLength);
	RDM_Packet.Data[RDM_Packet.ParameterDataLength+0] = crc >> 8;
	RDM_Packet.Data[RDM_Packet.ParameterDataLength+1] = crc;
	DmxRS485_RDM_DiscoveryResponse = RDM_Packet.MessageLength+2;
}

int Validate_RDM_Data_Packet(TRMD_Packet * rdm, int packet_size)
{
	unsigned int crc, rcrc, uid, crc_offset, uidok, uiddt, uidsn;

	if (packet_size < 26) return MR_MESSAGE_IS_NOT_VALID_RDM_PACKET;
	if (rdm->SubStartCode != E120_SC_SUB_MESSAGE) return MR_MESSAGE_IS_NOT_VALID_RDM_PACKET;
	if (rdm->MessageLength+2 > packet_size) return MR_MESSAGE_IS_NOT_VALID_RDM_PACKET;
	packet_size = rdm->MessageLength;
	crc_offset = packet_size-EMPTY_MESSAGE_LENGTH_WO_CRC;
	crc = Count_Packet_CRC((char *)rdm, packet_size);
	rcrc = (rdm->Data[crc_offset] << 8) + rdm->Data[crc_offset+1];
	if (crc != rcrc) return MR_MESSAGE_IS_NOT_VALID_RDM_PACKET;

	// Check if packet is for this device
	uid = __swapShort(rdm->DestinUID.ManufacturerUID);
	if (uid == ALL_MANUFACTURERS_UID) return MR_MESSAGE_IS_BROADCAST_TYPE;
	if (uid == THIS_DEVICE_MANUFACTURER_UID)
	{
			uid = __changeEndian(rdm->DestinUID.DeviceUID);
			if (uid == ALL_DEVICES_UID) return MR_MESSAGE_IS_BROADCAST_TYPE;
			// this device regular UID
			uidok = uid == DeviceUID;
			if (!uidok)
			{
				if (rdm->ParameterID == SWS__(DC4_PID_GET__HW_FW_INFO))
				{
					// ONLY for DC4_PID_GET__HW_FW_INFO
					// zero serial number -> valid only for one device on line
					// this device type must be same
					uiddt = uid & 0xFFFF0000;
					if ((uiddt && (uiddt == RDM_DEVICE_HIGH_SERIAL_NR)) || (!uiddt))
					{
						uidsn = uid & 0xFFFF;
						if (!uidsn || (uidsn == (DeviceUID & 0xFFFF)))
							uidok = 1;
					}
				}
			}
			if (uidok)
			{
					Remote_ManufactUID = rdm->SourceUID.ManufacturerUID;
					Remote_DeviceUID = rdm->SourceUID.DeviceUID;
					return MR_MESSAGE_IS_FOR_THIS_DEVICE;
			}
	}
	return MR_MESSAGE_IS_VALID_RDM_PACKET_BUT_NOT_FOR_THIS_DEVICE;
}

void Fill_ParameterDescription(unsigned short PID)
{
	int i = 0;
	RDM_Packet.DataS[0] = PID;
	RDM_Packet.ParameterDataLength = sizeof(TParameterDescription);
	while (i < NUM_OF_MANUFACTURER_SPECIFIC_IDS)
	{
		if (ParamDescriptor[i].PID == PID)
		{
			memcpy(RDM_Packet.Data, &ParamDescriptor[i], RDM_Packet.ParameterDataLength);
			return;
		}
		i++;
	}
	RDM_Packet.ParameterDataLength = 0x2;
}

void Fill_SlotInfo_Record(void)
{
	unsigned int mode = DMX_MODE-1;
	if (mode >= DMX_MODE_NUMBER_OF_MODES) mode = 0;
	const tDmxPersonality * per = &DmxPersonality[0];
	int sc = per->ChNr;
	int idx = 0;
	const tSlotInfo * si = per->Slot;
	RDM_Packet.ParameterDataLength = sc * 5;
	char * pd = RDM_Packet.Data;
	while (sc--)
	{
		*pd++ = 0;			// index high = 0
		*pd++ = idx++;
		*pd++ = 0;			// type = 0
		*pd++ = si->LabelId >> 8;
		*pd++ = si->LabelId & 0xFF;
		si++;
	}
}

void Fill_Slot_Description_Data(unsigned short slot)
{
	RDM_Packet.ParameterDataLength = 0;
	unsigned int mode = DMX_MODE-1;
	if (mode >= DMX_MODE_NUMBER_OF_MODES) mode = 0;
	const tDmxPersonality * per = &DmxPersonality[0];
	if (slot > per->ChNr) return;
	RDM_Packet.Data[0] = 0;
	RDM_Packet.Data[1] = slot;
	strcpy(&RDM_Packet.Data[2], per->Slot[slot].Name);
	RDM_Packet.ParameterDataLength = strlen(&RDM_Packet.Data[2])+2;
}

void Fill_SensorValue(int sns_nr)
{
	int value = 0;
	RDM_Packet.Data[0] = sns_nr;
	switch (sns_nr)
	{
	case 0: value = CpuTemperature; break;
	case 1: value = ExternalTemperature; break;
	case 2: value = OutputPowerAfterSharing; break;
	}
	*(unsigned short *)&RDM_Packet.Data[1] = __swapShort(value);
	*(unsigned short *)&RDM_Packet.Data[3] = 0;
	*(unsigned short *)&RDM_Packet.Data[5] = 0;
	*(unsigned short *)&RDM_Packet.Data[7] = 0;
	RDM_Packet.ParameterDataLength = 9;
}

void Write_PID_To_MessageQueue(unsigned short pid)
{
	if (RDM_QueuedMsgPtr >= QUEUED_MESSAGES_BUFF_MAX) RDM_QueuedMsgPtr = 0;
	RDM_QueuedMessages[RDM_QueuedMsgPtr++] = pid;
}

typedef struct
{
	unsigned int *	Adr;
	unsigned int 	Pid;
} tsAdrToPid;

#ifdef COMPILATION_FOR__DSL

#define NUM_OF_PARAMETERS_TO_QUEUE		(6+MANUF_SPEC_PID_FAN_MENU)

const tsAdrToPid AdrPid[NUM_OF_PARAMETERS_TO_QUEUE] = {
		{&UnitSettings.DmxAddress,		SWS__(E120_DMX_START_ADDRESS)},
		{&UnitSettings.WorklightEn,		SWS__(ALP_PID_WORKLIGHT_ENABLED)},
		{&UnitSettings.WorklightLvl[0],	SWS__(ALP_PID_WORKLIGHT_LEVEL)},
		{&UnitSettings.WorklightLvl[1],	SWS__(ALP_PID_WORKLIGHT_LEVEL_CHR)},
		{&UnitSettings.WifiEna,			SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED)},
		{&UnitSettings.HoldLast,		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL)},
#ifdef FAN_MENU_IS_INCLUDED
		{&UnitSettings.FanMode,			SWS__(ALP_PID_FAN_MODE)},
#endif
};
#endif

#ifdef COMPILATION_FOR__DLL

#define NUM_OF_PARAMETERS_TO_QUEUE		(9+MANUF_SPEC_PID_FAN_MENU)

const tsAdrToPid AdrPid[NUM_OF_PARAMETERS_TO_QUEUE] = {
		{&UnitSettings.DmxAddress,		SWS__(E120_DMX_START_ADDRESS)},
		{&UnitSettings.WorklightEn,		SWS__(ALP_PID_WORKLIGHT_ENABLED)},
		{&UnitSettings.WorklightLvl[0],	SWS__(ALP_PID_WORKLIGHT_LEVEL)},
		{&UnitSettings.WorklightLvl[1],	SWS__(ALP_PID_WORKLIGHT_LEVEL_RED)},
		{&UnitSettings.WorklightLvl[2],	SWS__(ALP_PID_WORKLIGHT_LEVEL_GRN)},
		{&UnitSettings.WorklightLvl[3],	SWS__(ALP_PID_WORKLIGHT_LEVEL_BLU)},
		{&UnitSettings.WorklightLvl[4],	SWS__(ALP_PID_WORKLIGHT_LEVEL_WHI)},
		{&UnitSettings.WifiEna,			SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED)},
		{&UnitSettings.HoldLast,		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL)},
#ifdef FAN_MENU_IS_INCLUDED
		{&UnitSettings.FanMode,			SWS__(ALP_PID_FAN_MODE)},
#endif
};
#endif

#ifdef COMPILATION_FOR__DWL

#define NUM_OF_PARAMETERS_TO_QUEUE		(5+MANUF_SPEC_PID_FAN_MENU)

const tsAdrToPid AdrPid[NUM_OF_PARAMETERS_TO_QUEUE] = {
		{&UnitSettings.DmxAddress,		SWS__(E120_DMX_START_ADDRESS)},
		{&UnitSettings.WorklightEn,		SWS__(ALP_PID_WORKLIGHT_ENABLED)},
		{&UnitSettings.WorklightLvl[0],	SWS__(ALP_PID_WORKLIGHT_LEVEL)},
		{&UnitSettings.WifiEna,			SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED)},
		{&UnitSettings.HoldLast,		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL)},
#ifdef FAN_MENU_IS_INCLUDED
		{&UnitSettings.FanMode,			SWS__(ALP_PID_FAN_MODE)},
#endif
};
#endif

#ifdef COMPILATION_FOR__SPL

#define NUM_OF_PARAMETERS_TO_QUEUE		(4+MANUF_SPEC_PID_FAN_MENU)

const tsAdrToPid AdrPid[NUM_OF_PARAMETERS_TO_QUEUE] = {
		{&UnitSettings.DmxAddress,		SWS__(E120_DMX_START_ADDRESS)},
		{&UnitSettings.WorklightEn,		SWS__(ALP_PID_WORKLIGHT_ENABLED)},
		{&UnitSettings.WifiEna,			SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED)},
		{&UnitSettings.HoldLast,		SWS__(ALP_PID_HOLD_LAST_DMX_FAIL)},
#ifdef FAN_MENU_IS_INCLUDED
		{&UnitSettings.FanMode,			SWS__(ALP_PID_FAN_MODE)},
#endif
};
#endif

void Write_To_MessageQueue_by_VarAddress(unsigned int * varaddr)
{
	for (int i=0; i<NUM_OF_PARAMETERS_TO_QUEUE; i++)
		if (AdrPid[i].Adr == varaddr)
		{
			Write_PID_To_MessageQueue(AdrPid[i].Pid);
			break;
		}
}

void Process_Queued_Message(void)
{
	unsigned int msg = 0;
	if (!RDM_QueuedMsgPtr)
		msg = SWS__(E120_STATUS_MESSAGES);
	else
	{
		RDM_QueuedMsgPtr--;
		msg = RDM_QueuedMessages[RDM_QueuedMsgPtr];
	}
	Execute_GET_Command_Class((unsigned char *)&msg, 0);
}

void Execute_DISCOVERY_Command_Class(unsigned char * d, int msg_type)
{
	unsigned short crc;
	char * disc_resp = (char *)&RDM_Packet;

	if (*d++) return;	// High byte must be zero!
	switch (*d) // Parameter ID LOW BYTE
	{
	case E120_DISC_UNIQUE_BRANCH:
			if (DeviceIsMuted) return;
			if (d[1] != 0x0C) return;
			if (!UID_in_range(&d[2])) return;
			DmxRS485_RDM_DiscoveryResponse = 24;
			// Tady se TRMD_Packet naplni bezhlave polem char. Protoze tato odpoved
			// (DISC_UNIQUE_BRANCH_RESPONSE) ma uplne jinou strukturu nez normalni RDM packet.
			*(int *)&disc_resp[0] = 0xFEFEFEFEUL;
			*(int *)&disc_resp[4] = 0xAAFEFEFEUL;
			disc_resp[8] = (ManufacturerUID >> 8) | 0xAA;
			disc_resp[9] = (ManufacturerUID >> 8) | 0x55;
			disc_resp[10] = ManufacturerUID | 0xAA;
			disc_resp[11] = ManufacturerUID | 0x55;
			disc_resp[12] = (DeviceUID >> 24) | 0xAA;
			disc_resp[13] = (DeviceUID >> 24) | 0x55;
			disc_resp[14] = (DeviceUID >> 16) | 0xAA;
			disc_resp[15] = (DeviceUID >> 16) | 0x55;
			disc_resp[16] = (DeviceUID >> 8) | 0xAA;
			disc_resp[17] = (DeviceUID >> 8) | 0x55;
			disc_resp[18] = DeviceUID | 0xAA;
			disc_resp[19] = DeviceUID | 0x55;
			crc = Count_Packet_CRC(&disc_resp[8], 12);
			disc_resp[20] = (crc >> 8) | 0xAA;
			disc_resp[21] = (crc >> 8) | 0x55;
			disc_resp[22] = crc | 0xAA;
			disc_resp[23] = crc | 0x55;
			break;
	case E120_DISC_MUTE:
			if (DeviceIsMuted) return;
			DeviceIsMuted = 1;
			if (msg_type == MR_MESSAGE_IS_BROADCAST_TYPE) return;
 			RDM_Packet.CommandClass = E120_DISCOVERY_COMMAND_RESPONSE;
			RDM_Packet.ParameterID = SWS__(E120_DISC_MUTE);
			RDM_Packet.ParameterDataLength = 2;
			RDM_Packet.DataS[0] = 0;
			RDM_Packet.TransactionNr = d[-7];
			Fill_Default_RDM_DataMessagePlusCRC(2);
			break;
	case E120_DISC_UN_MUTE:
			DeviceIsMuted = 0;
			if (msg_type == MR_MESSAGE_IS_BROADCAST_TYPE) return;
			RDM_Packet.CommandClass = E120_DISCOVERY_COMMAND_RESPONSE;
			RDM_Packet.ParameterID = SWS__(E120_DISC_UN_MUTE);
			RDM_Packet.ParameterDataLength = 2;
			RDM_Packet.DataS[0] = 0;
			RDM_Packet.TransactionNr = d[-7];
			Fill_Default_RDM_DataMessagePlusCRC(2);
			break;
	}
}

#ifdef DEVICE_CAN_BE_CALIBRATED
void _fill_device_calibration_runtime_data(void)
{
	char i = ServiceModeActive;
	if (CALIBRATION_PROCESS) i |= 2;
	if (MaxPowerAchieved) i |= 4;
	if (WritingToFlashOK)
	{
		WritingToFlashOK--;
		i |= 8;
	}
	if (WritingToFlashError)
	{
		i |= 16;
		WritingToFlashError--;
	}
	if (Display_fan_output)
		i |= 32;
	if (Display_fan_tacho)
		i |= 64;
	if (UnitSettings.Output20kHz)
		i |= 128;

	RDM_Packet.DataS[0] = i;
	RDM_Packet.DataS[1] = CpuTemperature;
	RDM_Packet.DataS[2] = ExternalTemperature;
	RDM_Packet.DataS[3] = TotalPowerBeforeSharingX10;
}

int _fill_precision_calibration(int cct)
{
	RDM_Packet.Data[8] = cct;
	RDM_Packet.Data[9] = 255;
	RDM_Packet.Data[10] = 255;
	RDM_Packet.Data[11] = 255;
	char * bt = &RDM_Packet.Data[12];
	short * shr = (short*)bt; // this is at RDM_Packet.Data[12]
	for (int c=0; c<CALIBR_LVL_COLOR; c++)
		for (int l=1; l<CALIBR_LVL_LEVEL; l++)
		{
			*shr++ = FLASH_Calibration_Level_Data[CALLVL_TEMP_LOW][cct][c][l] * 10000;
			*shr++ = FLASH_Calibration_Level_Data[CALLVL_DIF_HIGH][cct][c][l] * 10000;
		}
	return 160+4;
}

void _fill_precision_cal_data_to_write_to_flash(int cct, short * sh)
{
	memcpy(FlashWrBuf, FLASH_Calibration_Level_Data, sizeof(FLASH_Calibration_Level_Data));
	float * dst = (float *)FlashWrBuf;
	dst += cct * 44;
	for (int c = 0; c<4; c++)
	{
		dst[0] = 1.0;
		dst[132] = 0.0;
		for (int lv=1; lv<11; lv++)
		{
			dst[lv] = *sh++ / 10000.0;
			dst[lv+132] = *sh++ / 10000.0;
		}
		dst += 11;
	}
}
#endif

void Execute_GET_Command_Class(unsigned char * d, int msg_type)
{
	int i;
	unsigned short pid = *(unsigned short *)d;
	if (msg_type == MR_MESSAGE_IS_BROADCAST_TYPE) return;
	RDM_Packet.CommandClass = E120_GET_COMMAND_RESPONSE;
	RDM_Packet.ParameterID = pid;
	RDM_Packet.TransactionNr = d[-6];
	switch (pid)
	{
	case SWS__(E120_QUEUED_MESSAGE):
			Process_Queued_Message();
			RDM_Packet.TransactionNr = d[-6];
			break;
	case SWS__(E120_STATUS_MESSAGES):
			// toto nefunguje na DMX CAT
			RDM_Packet.ParameterDataLength = 0; //9;
			RDM_Packet.DataS[0] = 0; // SubDevice ID -> 0 = root device
			RDM_Packet.Data[2] = E120_STATUS_ERROR;
			RDM_Packet.Data[3] = STS_OVERTEMP >> 8;
			RDM_Packet.Data[4] = STS_OVERTEMP & 0xFF;
			RDM_Packet.Data[5] = 0;
			RDM_Packet.Data[6] = 0;
			RDM_Packet.Data[7] = 2;
			RDM_Packet.Data[8] = 45;
			break;
	case SWS__(E120_STATUS_ID_DESCRIPTION):
			// toto nefunguje na DMX CAT
			RDM_Packet.ParameterDataLength = 0; //9;
			i = (d[3] << 8) + d[4];
			if (i == STS_OVERTEMP)
			{
				RDM_Packet.ParameterDataLength = 32;
				memcpy(RDM_Packet.Data, STS_MSG_DEFINITION__OVERTEMP, 32);
			}
			break;
	case SWS__(E120_SUPPORTED_PARAMETERS):
			RDM_Packet.ParameterDataLength = sizeof(SupportedParameterList);
			memcpy(RDM_Packet.DataS, SupportedParameterList, RDM_Packet.ParameterDataLength);
			break;
	case SWS__(E120_PARAMETER_DESCRIPTION):
			Fill_ParameterDescription(*(unsigned short *)&d[3]);
			break;
	case SWS__(E120_DEVICE_INFO):
			RDM_Packet.ParameterDataLength = 0x13;
			RDM_Packet.DataS[0] = SWS__(DI_RDM_PROTOCOL_VERSION);
			RDM_Packet.DataS[1] = SWS__(RDM_DEVICE_MODEL_ID);
			RDM_Packet.DataS[2] = SWS__(DI_PRODUCT_CATEGORY);
			RDM_Packet.DataS[3] = DI_SOFTWARE_VERSION;
			RDM_Packet.DataS[4] = (DI_SOFTWARE_VERSION)>>16;
			RDM_Packet.Data[10] = 0;	// DMX Footprint High byte
			RDM_Packet.Data[11] = RDM_DMX512_FOOTPRINT; // DMX Footprint is different for different DMX mode
			RDM_Packet.Data[12] = DMX_MODE;		// DMX Personality
			RDM_Packet.Data[13] = DMX_MODE_NUMBER_OF_MODES;
			RDM_Packet.DataS[7] = __swapShort(UnitSettings.DmxAddress);		// Start Address
			RDM_Packet.DataS[8] = 0; 							// Sub-Devices Count
			RDM_Packet.Data[18] = RDM_SENSOR_COUNT;				// Sensor Count
			break;
	case SWS__(E120_DEVICE_MODEL_DESCRIPTION):
			strcpy(RDM_Packet.Data, RDM_DEVICE_MODEL_DESCRIPTION);
			RDM_Packet.ParameterDataLength = strlen(RDM_DEVICE_MODEL_DESCRIPTION);
			break;
	case SWS__(E120_MANUFACTURER_LABEL):
			strcpy(RDM_Packet.Data, RDM_MANUFACTURER_LABEL);
			RDM_Packet.ParameterDataLength = strlen(RDM_MANUFACTURER_LABEL);
			break;
	case SWS__(E120_DEVICE_LABEL):
			RdmSetup.DeviceLabel[32] = 0;
			strcpy(RDM_Packet.Data, RdmSetup.DeviceLabel);
			RDM_Packet.ParameterDataLength = strlen(RdmSetup.DeviceLabel);
			break;
	case SWS__(E120_BOOT_SOFTWARE_VERSION_ID):
			RDM_Packet.DataI[0] = BootLdrVer.Version;
			RDM_Packet.ParameterDataLength = 4;
			break;
	case SWS__(E120_BOOT_SOFTWARE_VERSION_LABEL):
			strcpy(RDM_Packet.Data, BootLdrVer.Text);
			RDM_Packet.ParameterDataLength = strlen(BootLdrVer.Text);
			break;
	case SWS__(E120_SOFTWARE_VERSION_LABEL):
			strcpy(RDM_Packet.Data, DC5_HW_VERSION "-");
			strcat(RDM_Packet.Data, APPLICATION_FW_VERSION);
			strcat(RDM_Packet.Data, "-");
			strcat(RDM_Packet.Data, FIRMWARE_DATE_TXT);
			strcat(RDM_Packet.Data, "-");
			strcat(RDM_Packet.Data, RDM_PROTOCOL_VERSION);
			RDM_Packet.ParameterDataLength = strlen(RDM_Packet.Data);
			break;
	case SWS__(E120_DMX_PERSONALITY):
			RDM_Packet.Data[0] = DMX_MODE;
			RDM_Packet.Data[1] = DMX_MODE_NUMBER_OF_MODES;
			RDM_Packet.ParameterDataLength = 2;
			break;
	case SWS__(E120_DMX_PERSONALITY_DESCRIPTION):
			i = d[3]; // Personality index (starts with 1)
			if (i > DMX_MODE_NUMBER_OF_MODES) return;
			RDM_Packet.Data[0] = i;
			i--;
			RDM_Packet.Data[1] = 0;
			RDM_Packet.Data[2] = DmxPersonality[i].ChNr;
			strcpy(&RDM_Packet.Data[3], DmxPersonality[i].Text);
			RDM_Packet.ParameterDataLength = 3 + strlen(DmxPersonality[i].Text);
			break;
	case SWS__(E120_DMX_START_ADDRESS):
			RDM_Packet.DataS[0] = __swapShort(UnitSettings.DmxAddress);
			RDM_Packet.ParameterDataLength = 2;
			break;
	case SWS__(E120_SLOT_INFO):
			Fill_SlotInfo_Record();
			break;
	case SWS__(E120_SLOT_DESCRIPTION):
			Fill_Slot_Description_Data(__swapShort(*(unsigned short *)&d[3]));
			break;
	case SWS__(E137_DMX_FAIL_MODE):
			RDM_Packet.DataS[0] = 0;
			RDM_Packet.DataS[1] = UnitSettings.HoldLast*0xFFFF;
			RDM_Packet.DataS[2] = 0;
			RDM_Packet.DataS[3] = 0;
			RDM_Packet.ParameterDataLength = 7;
			break;
	case SWS__(E120_SENSOR_DEFINITION):
			memcpy(RDM_Packet.Data, SensorDefinition[d[3]], 30);
			RDM_Packet.ParameterDataLength = 30;
			break;
	case SWS__(E120_SENSOR_VALUE):
			Fill_SensorValue(d[3]);
			break;
	case SWS__(E120_DEVICE_HOURS):
			i = WorkHours10min/6;
			*(int*)RDM_Packet.Data = __changeEndian(i);
			RDM_Packet.ParameterDataLength = 4;
			break;
	case SWS__(E120_DEVICE_POWER_CYCLES):
			*(int*)RDM_Packet.Data = __changeEndian(NumberOfStarts);
			RDM_Packet.ParameterDataLength = 4;
			break;
	case SWS__(E120_IDENTIFY_DEVICE):
			RDM_Packet.Data[0] = RDM_Identifiing_Device;
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_WORKLIGHT_ENABLED):
			RDM_Packet.Data[0] = UnitSettings.WorklightEn;
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL):
#ifdef COMPILATION_FOR__DWL
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[0]+1)*10;
#endif
#ifdef COMPILATION_FOR__DSL
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[0]);
#endif
#ifdef COMPILATION_FOR__DLL
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[4]);
#endif
			RDM_Packet.ParameterDataLength = 1;
			break;
#ifdef COMPILATION_FOR__DSL
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_CHR):
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[1]);
			RDM_Packet.ParameterDataLength = 1;
			break;
#endif
#ifdef COMPILATION_FOR__DLL
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_RED):
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[0]);
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_GRN):
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[1]);
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_BLU):
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[2]);
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_WHI):
			RDM_Packet.Data[0] = (UnitSettings.WorklightLvl[3]);
			RDM_Packet.ParameterDataLength = 1;
			break;
#endif

#ifdef COMPILATION_FOR__SPL
	case SWS__(ALP_PID_ALWAYS_ON__CH1):
			RDM_Packet.Data[0] = UnitSettings.ChannelAlwOn[0];
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH2):
			RDM_Packet.Data[0] = UnitSettings.ChannelAlwOn[1];
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH3):
			RDM_Packet.Data[0] = UnitSettings.ChannelAlwOn[2];
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH4):
			RDM_Packet.Data[0] = UnitSettings.ChannelAlwOn[3];
			RDM_Packet.ParameterDataLength = 1;
			break;
#endif
	case SWS__(ALP_PID_HOLD_LAST_DMX_FAIL):
			RDM_Packet.Data[0] = UnitSettings.HoldLast;
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_FAN_MODE):
			RDM_Packet.Data[0] = UnitSettings.FanMode;
			RDM_Packet.ParameterDataLength = 1;
			break;
	case SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED):
			RDM_Packet.Data[0] = UnitSettings.WifiEna;
			RDM_Packet.ParameterDataLength = 1;
			break;
#ifdef COMPILATION_FOR__DLL
	case SWS__(ALP_PID_SET_CHROMACITY_324456):
			RDM_Packet.Data[0] = UnitSettings.CCT;
			RDM_Packet.ParameterDataLength = 1;
			break;
#endif
#ifdef DEVICE_CAN_BE_CALIBRATED
	case SWS__(DC4_PID_GET_FLASH_PRECISION_CALIBRATION):
			_fill_device_calibration_runtime_data();
			i = _fill_precision_calibration(d[3]);
			RDM_Packet.ParameterDataLength = i+8;
			break;
	case SWS__(DC4_PID_GET_DEVICE_RUNTIME_DATA):
			RDM_Packet.ParameterDataLength = 8;
			_fill_device_calibration_runtime_data();
			break;
	case SWS__(DC4_PID_GET_FLASH_CALIBRATION_DATA):											// ---- DC4_PID_GET_FLASH_CALIBRATION_DATA
			_fill_device_calibration_runtime_data();
			memcpy(&RDM_Packet.Data[8], FLASH_Calibration_Data, FLASH_CALIBRATION_ARR_SIZE);
			RDM_Packet.ParameterDataLength = FLASH_CALIBRATION_ARR_SIZE+8;
			break;
#endif
	case SWS__(DC4_PID_GET__HW_FW_INFO):
			RDM_Packet.ParameterDataLength = 8*4;
			RDM_Packet.DataI[0] = DC5_BOOTLOADER_VERSION;
			RDM_Packet.DataI[1] = DC5_BOOTLOADER_DATE;
			memcpy(&RDM_Packet.DataI[2], &FLASH_FirmwareInfo, 24);
			break;
	default:
			RDM_Packet.ParameterDataLength = 0;
			return;
	}
	if (msg_type) Fill_Default_RDM_DataMessagePlusCRC(0);
}

void Execute_SET_Command_Class(unsigned char * d, int msg_type)
{
	unsigned short pid = *(unsigned short *)d;
	unsigned int adr, ui, c;
	int x;
	unsigned int * pui;
#ifdef DEVICE_CAN_BE_CALIBRATED
	unsigned int * cd;
#endif
	if (msg_type == MR_MESSAGE_IS_BROADCAST_TYPE) return;
	RDM_Packet.CommandClass = E120_SET_COMMAND_RESPONSE;
	RDM_Packet.ParameterID = pid;
	RDM_Packet.ParameterDataLength = 0;
	switch (pid)
	{
	case SWS__(E120_DMX_PERSONALITY):
#ifdef COMPILATION_FOR__DSL
			x = d[3]-1;
			if ((x != UnitSettings.StroboEnabled) && (x < DMX_MODE_NUMBER_OF_MODES))
			{
				UnitSettings.StroboEnabled = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
#endif
#ifdef COMPILATION_FOR__DLL
			x = d[3]-1;
			if ((x != UnitSettings.CtrlChEnabled) && (x < 2))
			{
				UnitSettings.CtrlChEnabled = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
#endif
			break;
	case SWS__(E120_DMX_START_ADDRESS):
			adr = (d[3] << 8) + d[4];
			if ((!adr) | (adr > MAX_SETUPABLE_DMX_ADDRESS)) return;
			UnitSettings.DmxAddress = adr;
			SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			break;
	case SWS__(E120_DEVICE_LABEL):
			writeAndSetDeviceLabel(d[2], &d[3]);
			break;
	case SWS__(E137_DMX_FAIL_MODE):
			x = (d[5] == 0xFF) && (d[6] == 0xFF);
			if (x != UnitSettings.HoldLast)
			{
				UnitSettings.HoldLast = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(E120_IDENTIFY_DEVICE):
			RDM_Identifiing_Device = d[3];
			break;
	case SWS__(ALP_PID_WORKLIGHT_ENABLED):
			x = !!d[3];
			if (x != UnitSettings.WorklightEn)
			{
				UnitSettings.WorklightEn = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL):
#ifdef COMPILATION_FOR__DWL
			x = d[3]/10-1;
			pui = &UnitSettings.WorklightLvl[0];
#endif
#ifdef COMPILATION_FOR__DSL
			x = d[3];
			pui = &UnitSettings.WorklightLvl[0];
#endif
#ifdef COMPILATION_FOR__DLL
			x = d[3];
			pui = &UnitSettings.WorklightLvl[4];
#endif
#ifdef COMPILATION_FOR__SPL
			break;
#endif
			if (*pui != x)
			{
				*pui = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#ifdef COMPILATION_FOR__DLL
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_RED):
			x = d[3];
			pui = &UnitSettings.WorklightLvl[0];
			if (*pui != x)
			{
				*pui = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_GRN):
			x = d[3];
			pui = &UnitSettings.WorklightLvl[1];
			if (*pui != x)
			{
				*pui = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_BLU):
			x = d[3];
			pui = &UnitSettings.WorklightLvl[2];
			if (*pui != x)
			{
				*pui = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_WHI):
			x = d[3];
			pui = &UnitSettings.WorklightLvl[3];
			if (*pui != x)
			{
				*pui = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#endif
#ifdef COMPILATION_FOR__DSL
	case SWS__(ALP_PID_WORKLIGHT_LEVEL_CHR):
			x = d[3];
			if (UnitSettings.WorklightLvl[1] != x)
			{
				UnitSettings.WorklightLvl[1] = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#endif
#ifdef COMPILATION_FOR__SPL
	case SWS__(ALP_PID_ALWAYS_ON__CH1):
			x = !!d[3];
			if (x != UnitSettings.ChannelAlwOn[0])
			{
				UnitSettings.ChannelAlwOn[0] = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH2):
			x = !!d[3];
			if (x != UnitSettings.ChannelAlwOn[1])
			{
				UnitSettings.ChannelAlwOn[1] = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH3):
			x = !!d[3];
			if (x != UnitSettings.ChannelAlwOn[2])
			{
				UnitSettings.ChannelAlwOn[2] = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_ALWAYS_ON__CH4):
			x = !!d[3];
			if (x != UnitSettings.ChannelAlwOn[3])
			{
				UnitSettings.ChannelAlwOn[3] = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#endif
	case SWS__(ALP_PID_HOLD_LAST_DMX_FAIL):
			x = !!d[3];
			if (x != UnitSettings.HoldLast)
			{
				UnitSettings.HoldLast = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#ifdef COMPILATION_FOR__DLL
	case SWS__(ALP_PID_SET_CHROMACITY_324456):
			x = d[3];
			if ((x != UnitSettings.CCT) && (x < NUMBER_OF_CCT_VALUES))
			{
				UnitSettings.CCT = x;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
#endif
	case SWS__(ALP_PID_FAN_MODE):
			ui = d[3];
			if (ui != UnitSettings.FanMode)
			{
				if (ui >= NUM_OF_FAN_MODES) ui = NUM_OF_FAN_MODES-1;
				UnitSettings.FanMode = ui;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(ALP_PID_CRMX_WIRELESS_DMX_ENABLED):
			ui = !!d[3];
			if (ui != UnitSettings.WifiEna)
			{
				UnitSettings.WifiEna = ui;
//				if (!UnitSettings.WifiEna)
//					UnitSettings.WifiToXLR = 0;
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__UNIT_SETTINGS, 0);
			}
			break;
	case SWS__(AII_PID_FIXTURE_SERIAL_NUMBER):
			if (d[3] == RDM_WRITE_SN_CC)
				if (d[8] == RDM_WRITE_SN_TRAIL_CODE)
				{
					DeviceUID = (d[6] << 8) + d[7] + RDM_DEVICE_HIGH_SERIAL_NR;
					DeviceUID_SWP = __changeEndian(DeviceUID);
					RdmSetup.DeviceSerialNr = DeviceUID;
					SaveSetupParametersToFLASH(WRITE_TO_FLASH__RDM_SETTINGS, 0);
				}
			RDM_Packet.ParameterDataLength = 4;
			*(unsigned int *)&RDM_Packet.Data[0] = DeviceUID_SWP;
			break;
	case SWS__(DC4_PID_GO_TO_BOOTLOADER):													// ---- DC4_PID_GO_TO_BOOTLOADER
			GoToBootloaderCode = FlashWrBuf;
			c = GO_TO_BOOTLOADER_CODE;
			for (int i=0; i<4; i++){
				GoToBootloaderCode[i] = c;
				c += GO_TO_BOOTLOADER_CODE_ADD;
			}
			// no break
	case SWS__(DC4_PID_RESET_DEVICE):														// ---- DC4_PID_RESET_DEVICE
			NVIC_SystemReset();
			return;
#ifdef DEVICE_CAN_BE_CALIBRATED
	case SWS__(DC4_PID_SET_CALIBRATION_MODE):												// ---- DC4_PID_SET_CALIBRATION_MODE
			if ((d[3] == 0xDC) && ServiceModeActive)
				Actual_Screen_Number = DISP_NR_CCT_CALIBRATION;
			else
			if (CALIBRATION_PROCESS)
				Actual_Screen_Number = DISP_NR_MAIN_SCREEN;
			RDM_Packet.ParameterDataLength = 8;
			_fill_device_calibration_runtime_data();
			break;
	case SWS__(DC4_PID_SET_LIVE_CALIBR_CHAN_VALUES):										// ---- DC4_PID_SET_LIVE_CALIBR_CHAN_VALUES
			cd = (unsigned int*)&d[7];
			for (x=0; x<4; x++)
			{
				// Recived channel data
				RDM_Calibration_Data_4CH[x] = *cd++;
				// Output channel data
				RDM_Packet.DataI[2+x] = CWGR_Output_PWM_for_PC[x];
			}
			RDM_Packet.ParameterDataLength = 24; // 4 x 4
			_fill_device_calibration_runtime_data();
			if (CALIBRATION_PROCESS) DispTimeoutCounter = 50000;
			break;
	case SWS__(DC4_PID_SAVE_ALL_CALIBRATION_DATA):
			RDM_Packet.ParameterDataLength = 8;
			if (CALIBRATION_PROCESS)
			{
				cd = (unsigned int*)&d[3];
				if (cd[0] != 1) return;
				if (cd[27] != 0xA5016190) return;
				memcpy(FlashWrBuf, &d[7], CALIBRATION_DATA_ARR_SIZE*4);
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__CALIBRATION_DATA, 0);
				WritingToFlashOK = 50;
			}
			else WritingToFlashError = 50;
			_fill_device_calibration_runtime_data();
			break;
	case SWS__(DC4_PID_SAVE_PRECISION_CALIBRATION_DATA):
			RDM_Packet.ParameterDataLength = 8;
			if (CALIBRATION_PROCESS && (d[3] < 3))
			{
				_fill_precision_cal_data_to_write_to_flash(d[3], (short*)&d[5]);
				SaveSetupParametersToFLASH(WRITE_TO_FLASH__PRECISION_CALIBR, 0);
				WritingToFlashOK = 50;
			}
			else WritingToFlashError = 50;
			_fill_device_calibration_runtime_data();
			break;
#endif
	}
	Fill_Default_RDM_DataMessagePlusCRC(0);
}

void Process_valid_RDM_message(unsigned char * d, int msg_type)
{
	switch (d[RPF_COMMAND_CLASS])
	{
	case E120_DISCOVERY_COMMAND:
			Execute_DISCOVERY_Command_Class(&d[RPF_PARAMETER_ID], msg_type);
			break;
	case E120_GET_COMMAND:
			Execute_GET_Command_Class(&d[RPF_PARAMETER_ID], msg_type);
			break;
	case E120_SET_COMMAND:
			Execute_SET_Command_Class(&d[RPF_PARAMETER_ID], msg_type);
			break;
	}
	GlobRdmPresentKillCnt_Xlr = 50;
}

void Process_DMX_RS485_RDM_Data_Packet(void)
{
	int v = Validate_RDM_Data_Packet((TRMD_Packet*)DMX_XLR_RecBuffer, DmxRS485_RDM_DataToProcess);
	DmxRS485_RDM_DataToProcess = 0;
	if (!v) return;
	*DMX_XLR_RecBuffer = 255;	// To know UART that it is processed
	DMX_Is_Present |= GLOB_DMX_PRESENT_RDM;
	GlobRdmPresentKillCnt_Xlr = 45;	// 3600 ms --> killing is in a2SignalProcess

	// RDM message is valid -> process message if it is for this device
	if (v > MR_MESSAGE_IS_VALID_RDM_PACKET_BUT_NOT_FOR_THIS_DEVICE)
			Process_valid_RDM_message(DMX_XLR_RecBuffer, v);
}

void Initialization_RDM(void)
{
	DeviceIsMuted =
	RDM_Identifiing_Device =
	DmxRS485_RDM_DiscoveryResponse =
	RDM_QueuedMsgPtr = 0;
	ManufacturerUID = THIS_DEVICE_MANUFACTURER_UID;
	ManufacturerUID_SWP = __swapShort(THIS_DEVICE_MANUFACTURER_UID);
	DeviceUID = RdmSetup.DeviceSerialNr + RDM_DEVICE_HIGH_SERIAL_NR;
	DeviceUID_SWP = __changeEndian(DeviceUID);
	WritingToFlashOK = 0;
	WritingToFlashError = 0;
}

