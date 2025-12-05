//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//
//  UG-2864HLBEG01 (2864-68E)
//  UG-2864HSWEG01 (2864-46p)
//  UG-2864HSWEG05 (2864-86E) Reference Code
//
//    Dot Matrix: 128*64
//    Driver IC : SSD1306 (Solomon Systech)
//    Interface : 8-bit 68XX/80XX Parallel, 3-/4-wire Serial
//    Revision  :
//    Date      : 2012/05/01
//    Author    :
//    Editor    : Humphrey Lin
//
//  Copyright (c) WiseChip Semiconductor Inc.
//
//  Tuto knihovnu jsem upravil na STM32F302... na 3-wire SPI komunikaci
//  Procesor bezi na 64MHz
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

#include "stm32h5xx.h"
#include "dc5_Globals.h"
#include "dc5_OLED_Const.h"

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Local Variables
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

char NumberToDispArr[32];		// Obsahuje cisla (0x30..0x39) reprezentujici indexy cisel v poli znaku

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Pin Definition
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//#define SCLK_0			GPIOB->BRR = GPIO_BRR_BR_3				// Serial Clock Input
//#define SCLK_1			GPIOB->BSRR = GPIO_BSRR_BS_3			// Serial Clock Input
//#define SDIN_0			GPIOB->BRR = GPIO_BRR_BR_5				// Serial Data Input
//#define SDIN_1			GPIOB->BSRR = GPIO_BSRR_BS_5			// Serial Data Input
#define CS_0			OLED_CS_0									// Chip Select input
#define CS_1			OLED_CS_1									// Chip Select input
#define RES_0			OLED_RES_0									// Chip Reset Input
#define RES_1			OLED_RES_1									// Chip Reset Input

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Read/Write Sequence
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Write_Command(unsigned char Data)
{
	OLED_DC_0;
	CS_0;
#ifdef DISPLAY_CTRL_3WIRE_SPI
	*(short*)&SPI3->TXDR = Data;
#else
	*(char*)&SPI3->TXDR = Data;
#endif
	while (!(SPI3->SR & SPI_SR_TXC)) {}
	CS_1;
}


void Write_Data(unsigned char Data)
{
	OLED_DC_1;
	CS_0;
#ifdef DISPLAY_CTRL_3WIRE_SPI
	*(short*)&SPI3->TXDR = (short)(0x100 | Data);
#endif
#ifdef DISPLAY_CTRL_4WIRE_SPI
	*(char*)&SPI3->TXDR = Data;
#endif
	while (!(SPI3->SR & SPI_SR_TXC)) {}
	CS_1;
	OLED_DC_0;
}

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Instruction Setting
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Set_Start_Page(unsigned char d)
{
	Write_Command(0xB0|d);			// Set Page Start Address for Page Addressing Mode
						//   Default => 0xB0 (0x00)
}

void Set_Start_Column(unsigned char d)
{
	Write_Command(0x00+d%16);		// Set Lower Column Start Address for Page Addressing Mode
						//   Default => 0x00
	Write_Command(0x10+d/16);		// Set Higher Column Start Address for Page Addressing Mode
						//   Default => 0x10
}

#ifdef DISPLAY_CONTROLLER_SSD1306
void Set_Addressing_Mode(unsigned char d)
{
	Write_Command(0x20);			// Set Memory Addressing Mode
	Write_Command(d);				//   Default => 0x02
									//     0x00 => Horizontal Addressing Mode
									//     0x01 => Vertical Addressing Mode
									//     0x02 => Page Addressing Mode
}

void Set_Column_Address(unsigned char a, unsigned char b)
{
	Write_Command(0x21);			// Set Column Address
	Write_Command(a);			//   Default => 0x00 (Column Start Address)
	Write_Command(b);			//   Default => 0x7F (Column End Address)
}
#endif

#ifdef DISPLAY_CONTROLLER_SH1106
void Set_Page_Address(unsigned char a, unsigned char b)
{
	Write_Command(0xB0 + a);			//   Default => 0x00 (Page Start Address)
}
#endif

#ifdef DISPLAY_CONTROLLER_SSD1306
void Set_Page_Address(unsigned char a, unsigned char b)
{
	Write_Command(0x22);			// Set Page Address
	Write_Command(a);			//   Default => 0x00 (Page Start Address)
	Write_Command(b);			//   Default => 0x07 (Page End Address)
}

void Set_Vertical_AdrMod(unsigned char cs, unsigned char ce, unsigned char ps, unsigned char pe)
{
	Set_Addressing_Mode(1);
	Set_Column_Address(cs, ce);
	Set_Page_Address(ps, pe);
}

void Set_Horizontal_AdrMod(unsigned char cs, unsigned char ce, unsigned char ps, unsigned char pe)
{
	Set_Addressing_Mode(0);
	Set_Column_Address(cs, ce);
	Set_Page_Address(ps, pe);
}

void Set_Page_AdrMode(unsigned char pg, unsigned char col)
{
	Set_Addressing_Mode(2);
	Set_Page_Address(pg, pg);
	Set_Start_Page(pg);
	Set_Start_Column(col);
	Set_Column_Address(col, 127);
}
#endif

void Set_Start_Line(unsigned char d)
{
	Write_Command(0x40|d);			// Set Display Start Line
									//   Default => 0x40 (0x00)
}


void Set_Contrast_Control(unsigned char d)
{
	Write_Command(0x81);			// Set Contrast Control
	Write_Command(d);			//   Default => 0x7F
}


void Set_Charge_Pump(unsigned char d)
{
	Write_Command(0x8D);			// Set Charge Pump
	Write_Command(d);			//   Default => 0x10
						//     0x10 => Disable Charge Pump
						//     0x14 => Enable Charge Pump
}


void Set_Segment_Remap(unsigned char d)
{
	Write_Command(d);			// Set Segment Re-Map
						//   Default => 0xA0
						//     0xA0 => Column Address 0 Mapped to SEG0
						//     0xA1 => Column Address 0 Mapped to SEG127
}


void Set_Entire_Display(unsigned char d)
{
	Write_Command(d);			// Set Entire Display On / Off
						//   Default => 0xA4
						//     0xA4 => Normal Display
						//     0xA5 => Entire Display On
}


void Set_Inverse_Display(unsigned char d)
{
	Write_Command(d);			// Set Inverse Display On/Off
						//   Default => 0xA6
						//     0xA6 => Normal Display
						//     0xA7 => Inverse Display On
}


void Set_Multiplex_Ratio(unsigned char d)
{
	Write_Command(0xA8);			// Set Multiplex Ratio
	Write_Command(d);			//   Default => 0x3F (1/64 Duty)
}


void Set_Display_On_Off(unsigned char d)	
{
	Write_Command(d);			// Set Display On/Off
						//   Default => 0xAE
						//     0xAE => Display Off
						//     0xAF => Display On
}


/* Sets address = Page and Column in PAGE ADDRESSING MODE */

void Set_Address_in_PAM(unsigned char pg, unsigned char col)
{
	Write_Command(0xB0|pg);			// Set Page Start Address for Page Addressing Mode
	Write_Command(0x00+col%16);		// Set Lower Column Start Address for Page Addressing Mode
	Write_Command(0x10+col/16);		// Set Higher Column Start Address for Page Addressing Mode
}

void Set_Common_Remap(unsigned char d)
{
	Write_Command(d);			// Set COM Output Scan Direction
						//   Default => 0xC0
						//     0xC0 => Scan from COM0 to 63
						//     0xC8 => Scan from COM63 to 0
}


void Set_Display_Offset(unsigned char d)
{
	Write_Command(0xD3);			// Set Display Offset
	Write_Command(d);			//   Default => 0x00
}


void Set_Display_Clock(unsigned char d)
{
	Write_Command(0xD5);			// Set Display Clock Divide Ratio / Oscillator Frequency
	Write_Command(d);			//   Default => 0x80
						//     D[3:0] => Display Clock Divider
						//     D[7:4] => Oscillator Frequency
}


void Set_Precharge_Period(unsigned char d)
{
	Write_Command(0xD9);			// Set Pre-Charge Period
	Write_Command(d);			//   Default => 0x22 (2 Display Clocks [Phase 2] / 2 Display Clocks [Phase 1])
						//     D[3:0] => Phase 1 Period in 1~15 Display Clocks
						//     D[7:4] => Phase 2 Period in 1~15 Display Clocks
}


void Set_Common_Config(unsigned char d)
{
	Write_Command(0xDA);			// Set COM Pins Hardware Configuration
	Write_Command(d);			//   Default => 0x12
						//     Alternative COM Pin Configuration
						//     Disable COM Left/Right Re-Map
}


void Set_VCOMH(unsigned char d)
{
	Write_Command(0xDB);			// Set VCOMH Deselect Level
	Write_Command(d);			//   Default => 0x20 (0.77*VCC)
}


void Set_NOP()
{
	Write_Command(0xE3);			// Command for No Operation
}


//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Global Variables
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Convert signed number (integer = 4 Bytes) to character array
//
//    num: signed integer
//    en_neg: enable negative numbers
//    digits: number of digits. If num is higher then number of digits, ++++ is replaced
//    in string. If num is lower then number of digits -1 minus sign is replaced in result.
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Number_To_Indexed_Array(int num, unsigned int en_neg, unsigned int digits)
{
	int i;
	int zero_suppress = 1;
	int pos = 0;
	int minus = (num < 0) && (en_neg != 0);
	int divisor = 1;
	unsigned char over;
	int digit_nr; // to store original number of digits

	if (digits > 9) digits = 9;
	digit_nr = digits;

	if (minus)
	{
		num = -num;
		pos = 1;
		digits--;
	}
	while (digits-- > 1) divisor = divisor * 10;
	i = num / divisor;
	if (i > 9) // number is too high to display in given number of positions
	{
		if (minus) over = '-'; else over = '+';
		pos = 0;
		while (digit_nr--) NumberToDispArr[pos++] = over;
		divisor = 0;
	}

	while (divisor > 0)
	{
			i = num / divisor;
			num = num - i*divisor;
			if ((i != 0) || (!zero_suppress) || (divisor == 1))
			{
					if (minus)
					{
							NumberToDispArr[pos-1] = '-';
							minus = 0;
					}
					NumberToDispArr[pos] = 0x30 + i;
					zero_suppress = 0;
			}
			else NumberToDispArr[pos] = ' ';
			pos++;
			divisor = divisor / 10;
	}
	NumberToDispArr[pos] = 0;
}


//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show Character (5x7) without address setting
//
//    c: Ascii
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Show_Font57(unsigned char c)
{
unsigned char const * src = Ascii_0[c];
unsigned char i;
	for(i=0;i<5;i++)
		Write_Data(*src++);
	Write_Data(0);
}

void Show_Font57_Inverted(unsigned char c)
{
unsigned char const * src = Ascii_0[c];
unsigned char i;
	for(i=0;i<5;i++)
		Write_Data(~*src++);
	Write_Data(0xFF);
}

void Show_Font57_5c(unsigned char c)
{
unsigned char const * src = Ascii_0[c];
unsigned char i;
	for(i=0;i<5;i++)
		Write_Data(*src++);
}

void Write_XX_Data(unsigned char d, int len)
{
	while (len--)
		Write_Data(d);
}

void _Write_Vertical_Data(unsigned char d, char col, char cols, char pg, char pgs)
{
	for (int p=pg; p<(pg+pgs); p++)
	{
		Set_Page_Address(p, 0);
		Set_Start_Column(col);
		int len = cols;
		while (len--)
			Write_Data(d);
	}
}

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Unsigned Byte to array
//
//    num: unsigned char
//    arr: array to store result
//	  Result is zero supressed, left aligned
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
char * Char_To_CharArr(unsigned char num, char * arr)
{
	int divisor = 100;
	int i;
	int zero_suppress = 1;

	while (divisor > 0)
	{
			i = num / divisor;
			num = num - i*divisor;
			if ((i != 0) || (!zero_suppress) || (divisor == 1))
			{
					*arr++ = 0x30 + i;
					zero_suppress = 0;
			}
			divisor = divisor / 10;
	}
	*arr = 0;
	return arr;
}

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show Character (10x16) without address setting
//  Vertical Addressing Mode Must be SET!!!
//
//    c: Ascii
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Show_BigBoldFont(unsigned char c)
{
	unsigned char const * src = BigFontBold[c-32];
	unsigned char i;
	Write_XX_Data(0, 2);
	for(i=0;i<16;i++)
		Write_Data(*src++);
	Write_XX_Data(0, 2);
}

void Show_BigBoldFont_Inverted(unsigned char c)
{
	unsigned char const * src = BigFontBold[c-32];
	unsigned char i;
	Write_XX_Data(0xff, 2);
	for(i=0;i<16;i++)
		Write_Data(~*src++);
	Write_XX_Data(0xff, 2);
}

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show Character (8x16) without address setting
//  Vertical Addressing Mode Must be SET!!!
//
//    c: Ascii
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void Show_BigNornmalFont(unsigned char c)
{
unsigned char const * src = BigFont[c-32];
unsigned char i;
	for(i=0;i<16;i++)
		Write_Data(*src++);
}

void Show_BigNormalFont_Inverted(unsigned char c)
{
unsigned char const * src = BigFont[c-32];
unsigned char i;
	for(i=0;i<8;i++)
	{
		Write_Data(~*src++);
		Write_Data((~*src++)&0x7f); // u spodniho radku se spodni cara maze aby tam byla mezera mezi napisem a polozkou (kdyz je taky invertovana)
	}
}

void NoZeroSuppression(void)
{
	char * c = NumberToDispArr;
	while (*c == ' ') *c++ = '0';
}

/***********************************************************************
 *
 * GLOBAL FUNCTIONS
 *
 ***********************************************************************/

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show Vertical line with given pattern byte
//
//    pat: pattern byte
//    pg: Start Page
//    col: Column (only one column is occupied)
//    pgs: number of pages used for line
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SSD1306
void Vertical_Line(char pat, unsigned char pgs, unsigned char pge, unsigned char col)
{
	Set_Vertical_AdrMod(col, col, pgs, pge);
	Write_XX_Data(pat, pge-pgs+1);
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void Vertical_Line(char pat, unsigned char pgs, unsigned char pge, unsigned char col)
{
	col += 2;
	int len = pge - pgs +1;
	while (len--)
	{
		Set_Page_Address(pgs++, 0);
		Set_Start_Column(col);
		Write_Data(pat);
	}
}
#endif

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show 5x7 CHARACTERS String - fixed length on one page
//
//    str: pointer to first char
//    row: Start Page
//    col: Start Column
//    len: Length of the string
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SSD1306
void Show_Small_String(char *str, unsigned char row, unsigned char col, unsigned char len)
{
	Set_Page_AdrMode(row, col);
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
			Show_Font57_Inverted(*str++);
		return;
	}
	while(len--)
		Show_Font57(*str++);
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void Show_Small_String(char *str, unsigned char row, unsigned char col, unsigned char len)
{
	Set_Start_Column(col+2);
	Set_Page_Address(row, 0);
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
			Show_Font57_Inverted(*str++);
		return;
	}
	while(len--)
		Show_Font57(*str++);
}
#endif


//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show BOLD CHARACTERS String - FIXED LENGTH on two pages
//
//    str: pointer to first char
//    pg: Start Page
//    col: Start Column
//	  len: Number of characters
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SSD1306
void Show_Bold_String(const char *str, unsigned char pg, unsigned char col, unsigned char len)
{
	Set_Vertical_AdrMod(col, col+(10*len)-1, pg, pg+1);
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
			Show_BigBoldFont_Inverted(*str++);
		return;
	}
	while(len--)
		Show_BigBoldFont(*str++);
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void Show_Bold_String(const char *str, unsigned char pg, unsigned char col, unsigned char len)
{
	col += 2;
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
		{
			_Write_Vertical_Data(0xff, col, 2, pg, 2);
			unsigned char const * src = BigFontBold[*str++ -32];
			for (int p=pg; p<(pg+2); p++)
			{
				Set_Page_Address(p, 0);
				Set_Start_Column(col);
				int c = 8;
				while(c--)
				{
					Write_Data(~*src);
					src += 2;
				}
				src -= 15;
			}
			_Write_Vertical_Data(0xff, col+8, 2, pg, 2);
			col += 10;
		}
		return;
	}
	while(len--)
	{
		_Write_Vertical_Data(0, col, 2, pg, 2);
		unsigned char const * src = BigFontBold[*str++ -32];
		for (int p=pg; p<(pg+2); p++)
		{
			Set_Page_Address(p, 0);
			Set_Start_Column(col);
			int c = 8;
			while(c--)
			{
				Write_Data(*src);
				src += 2;
			}
			src -= 15;
		}
		_Write_Vertical_Data(0, col+8, 2, pg, 2);
		col += 10;
	}
}
#endif

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show NORMAL CHARACTERS String - FIXED LENGTH
//
//    str: pointer to first char
//    pg: Start Page
//    col: Start Column
//	  len: Number of characters
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SSD1306
void Show_Normal_String(const char *str, unsigned char pg, unsigned char col, unsigned char len)
{
	Set_Vertical_AdrMod(col, col+(8*len)-1, pg, pg+1);
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
			Show_BigNormalFont_Inverted(*str++);
		return;
	}
	while(len--)
		Show_BigNornmalFont(*str++);
}
#endif

#ifdef DISPLAY_CONTROLLER_SH1106
void Show_Normal_String(const char *str, unsigned char pg, unsigned char col, unsigned char len)
{
	col += 2;
	if (len & 0x80)
	{
		len &= 0x1f;
		while(len--)
		{
			unsigned char const * src = BigFont[*str++ -32];
			for (int p=pg; p<(pg+2); p++)
			{
				Set_Page_Address(p, 0);
				Set_Start_Column(col);
				int c = 8;
				while(c--)
				{
					Write_Data(~*src);
					src += 2;
				}
				src -= 15;
			}
			col += 8;
		}
		return;
	}
	while(len--)
	{
		unsigned char const * src = BigFont[*str++ -32];
		for (int p=pg; p<(pg+2); p++)
		{
			Set_Page_Address(p, 0);
			Set_Start_Column(col);
			int c = 8;
			while(c--)
			{
				Write_Data(*src);
				src += 2;
			}
			src -= 15;
		}
		col += 8;
	}
}
#endif


//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show Pattern - VERTICAL ADDRESS MODE IS SET
//
//    str: pointer to first char
//    pg: Start Page
//	  pgs: Number of pages
//    col: Start Column
//	  cols: Number of characters
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SH1106
void Show_Pattern(const char patIdx, unsigned char pg, unsigned char pgs, unsigned char col, unsigned char cols)
{
	char const * str = Logo_ArtLighting; col = 57; cols = 73;
	unsigned int len = pgs*cols;
//	Set_Vertical_AdrMod(col, col+cols-1, pg, pg+pgs-1);

	for (int p=pg; p<(pg+pgs); p++)
	{
		char const * d = str + p;
		Set_Page_Address(p, 0);
		Set_Start_Column(col);
		len = cols;
		while(len--)
		{
			Write_Data(*d);
			d += pgs;
		}
	}
}
#endif
#ifdef DISPLAY_CONTROLLER_SSD1306
void Show_Pattern(const char patIdx, unsigned char pg, unsigned char pgs, unsigned char col, unsigned char cols)
{
	char const * str = Logo_MainScreen;
	unsigned int len = pgs*cols;
	Set_Vertical_AdrMod(col, col+cols-1, pg, pg+pgs-1);
	while(len--)
		Write_Data(*str++);
}
#endif


//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Show XXL Number - VERTICAL ADDRESS MODE IS SET
//
//    leading zeroes are supressed
//    characters are 38x56 px
//
//    num: number to show
//    pg: Start Page
//    col: Start Column
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#ifdef DISPLAY_CONTROLLER_SSD1306
void Show_XXL_Number(unsigned int num, unsigned char pg, unsigned char col)
{
	char const * src;
	int len, zn;
	char const * a = NumberToDispArr;
	Set_Vertical_AdrMod(col, col+35*3-2, pg, pg+6);
	Number_To_Indexed_Array(num, 0, 3);
	for (zn=0;zn<3;zn++)
	{
			Write_XX_Data(0, 14);
			if (*a!=' '){
				src = XXL_Font[*a-'0'];
				len = 224;
				while(len--)
					Write_Data(*src++);
			} else
				Write_XX_Data(0, 224);
			if (zn<2)
				Write_XX_Data(0, 7);
			a++;
	}
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void _clear_cols(char col, char cols, char pg, char pgs)
{
	for (int p=pg; p<(pg+pgs); p++)
	{
		Set_Page_Address(p, 0);
		Set_Start_Column(col);
		int len = cols;
		while (len--)
			Write_Data(0);
	}
}
void Show_XXL_Number(unsigned int num, unsigned char pg, unsigned char col)
{
	char const * src;
	int len, zn;
	char const * a = NumberToDispArr;
	Number_To_Indexed_Array(num, 0, 3);
	col += 2;
	for (zn=0;zn<3;zn++)
	{
			_clear_cols(col, 2, pg, 7);
			col += 2;
			if (*a!=' '){
				src = XXL_Font[*a-'0'];
				for (int k=pg; k<(pg+7); k++)
				{
					Set_Page_Address(k, 0);
					Set_Start_Column(col);
					char const * d = src + k;
					len = 32;
					while(len--)
					{
						Write_Data(*d);
						d += 7;
					}
				}
			} else
				_clear_cols(col, 32, pg, 7);
			if (zn<2)
				_clear_cols(col, 1, pg, 7);
			col += 32;
			a++;
	}
}
#endif

void Write_SmallNumber_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len)
{
	unsigned int size = len & 0x0F;
	Number_To_Indexed_Array(num, 1, size);
	if (len & 0xf0) // no zero suppression
		NoZeroSuppression();
	Show_Small_String(NumberToDispArr, pg, col, size);
}

void Write_Number_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len)
{
	unsigned int size = len & 0x0F;
	Number_To_Indexed_Array(num, 1, size);
	if (len & 0xf0) // no zero suppression
		NoZeroSuppression();
	Show_Normal_String(NumberToDispArr, pg, col, size);
}

void Write_Bold_Number_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len)
{
	unsigned int size = len & 0x0F;
	Number_To_Indexed_Array(num, 1, size);
	if (len & 0xf0) // no zero suppression
		NoZeroSuppression();
	Show_Bold_String(NumberToDispArr, pg, col, size);
}

#ifdef DISPLAY_CONTROLLER_SSD1306
void Clear_Area(char pat, unsigned char pg, unsigned char col, unsigned char w, unsigned char h)
{
	Set_Vertical_AdrMod(col, col+w-1, pg, pg+h-1);
	Write_XX_Data(pat,  w*h);
}
#endif

#ifdef DISPLAY_CONTROLLER_SH1106
void Clear_Area(char pat, unsigned char pg, unsigned char col, unsigned char w, unsigned char h)
{
	col += 2;
	for (int i=0; i<h; i++)
	{
		Set_Start_Column(col);
		Set_Page_Address(i, 0);
		Write_XX_Data(pat,  w);
	}
}
#endif

void Clear_Screen(char ptrn)
{
	Clear_Area(0, 0, 0, 128, 8);
}

#ifdef DISPLAY_CONTROLLER_SSD1306
void Draw_Icon_16x16(unsigned int icon, unsigned char pg, unsigned char col)
{
	int len = 32;
	const char * str = Icons_16x16[icon];
	Set_Vertical_AdrMod(col, col+15, pg, pg+1);
	while(len--)
		Write_Data(*str++);
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void Draw_Icon_16x16(unsigned int icon, unsigned char pg, unsigned char col)
{
	const char * str = Icons_16x16[icon];
	col += 2;
	for (int p=pg; p<(pg+2); p++)
	{
		Set_Page_Address(p, 0);
		Set_Start_Column(col);
		int len = 16;
		while(len--)
		{
			Write_Data(*str);
			str += 2;
		}
		str -= 31;
	}
}
#endif

void Show_Number_31(int num,  unsigned char pg, unsigned char col, char c)
{
	if (num >= 0)
	{
		Number_To_Indexed_Array(num/10, 0, 3);
		NumberToDispArr[3]='.';
		NumberToDispArr[4]='0'+(num%10);
	}
	else
	{
		for (num=0;num<4;num++)
			NumberToDispArr[num] = ' ';
		NumberToDispArr[4] = '?';
	}
	NumberToDispArr[5]=c;
	Show_Normal_String(NumberToDispArr, pg, col, (c)?6:5);
}

void Show_SmallNumber_32(int num,  unsigned char pg, unsigned char col)
{
	Number_To_Indexed_Array(num/100, 0, 3);
	NumberToDispArr[3]='.';
	num = num%100;
	NumberToDispArr[4]='0'+(num/10);
	NumberToDispArr[5]='0'+(num%10);
	Show_Small_String(NumberToDispArr, pg, col, 6);
}

void Draw_Chromacity_Bar(unsigned int level, unsigned char pg, unsigned char col, unsigned char w, unsigned int typ)
{
	unsigned int d, i;
	unsigned int msk = 0x81;
	unsigned int pos;
	int on = level & 0x10000;
	level &= 0xFFFF;
	if (typ) pos = level * w / 255;
	else pos = level * (w-2) / 255;

#ifdef DISPLAY_CONTROLLER_SSD1306
	Set_Page_AdrMode(pg, col);
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
	Set_Page_Address(pg, 0);
	Set_Start_Column(col+2);
#endif
	for (i=0;i<w;i++)
	{
		d = 0;
		switch (typ)
		{
		case 0:	// point
			if (i == pos) d = 0x3c;
			if (i == (pos+1)) d = 0x3c;
			break;
		case 1: // thick bar
			if (i < pos) d = 0x3c;
			break;
		case 2: // thin bar
			if (i < pos) d = 0x20;
			if (on) d |= 0x0c;
			break;
		}
		Write_Data(d | msk);
		msk ^= 0x81;
	}
}

void Draw_Horizontal_Bar(unsigned int level, unsigned char pg, unsigned char col, unsigned char w)
{
	unsigned int msk = 0x81;
	unsigned int bot = level & 0xff;
	unsigned int top = level >> 16;
	unsigned int d, i;
#ifdef DISPLAY_CONTROLLER_SSD1306
	Set_Page_AdrMode(pg, col);
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
	Set_Page_Address(pg, 0);
	Set_Start_Column(col+2);
#endif
	for (i=0;i<w;i++)
	{
		d = 0;
		if (top > i) d |= 0x04;
		if (bot > i) d |= 0x30;
		Write_Data(d | msk);
		msk ^= 0x81;
	}
}

#ifdef DISPLAY_CONTROLLER_SSD1306
void Draw_VerticalBar(unsigned int num, unsigned char col)
{
	unsigned int y = 7;
	unsigned int h = 55;
	unsigned int val = num * h / 100;
	unsigned int i;
	char msk;
	char out;
	Set_Horizontal_AdrMod(col, col+6, 0, 6);

	while (y--)
	{
		msk = 0x01;
		out = 0;
		while (h)
		{
			if (val >= h) out |= msk;
			msk <<= 1;
			h--;
			if (!msk) break;
		}
		for (i=0;i<7;i++)
			Write_Data(out);
	}
}
#endif
#ifdef DISPLAY_CONTROLLER_SH1106
void Draw_VerticalBar(unsigned int num, unsigned char col)
{
	unsigned int y = 7;
	unsigned int h = 55;
	unsigned int val = num * h / 100;
	unsigned int i;
	char msk;
	char out;

	int p = 0;
	col += 2;
	while (y--)
	{
		Set_Page_Address(p++, 0);
		Set_Start_Column(col);
		msk = 0x01;
		out = 0;
		while (h)
		{
			if (val >= h) out |= msk;
			msk <<= 1;
			h--;
			if (!msk) break;
		}
		for (i=0;i<7;i++)
			Write_Data(out);
	}
}
#endif

//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Nakresli ramecek - dvojity
//
//    type: zatim nepouzito
//    pg: Start Page
//    col: Start Column
//	  w: sirka prostoru uvnitr ramecku (cista sirka)
//	  h: pocet pg volnych uvnitr ramecku
//
//	w je cista sirka kde by mel byt obsah. Ramecek navic opticky pridava 2 body k okraji
//  Navic vlevo od ramecku se dva sloupce mazou, vpravo se nemaze nic. Ramecek je proto designovany na umisteni uplne vpravo.
//-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//void Draw_Frame(int type, unsigned char pg, unsigned char col, unsigned char w, unsigned char h)
//{
//	int i, y;
//	unsigned char const * src = Ascii_0[3];
//	Set_Page_AdrMode(pg, col);
//	// levy horni roh
//	for(i=0;i<7;i++) Write_Data(*src++);
//	// horni linka
//	Write_XX_Data(*src, w);
//	// pravy horni roh
//	src = Ascii_0[5];
//	for(i=0;i<5;i++) Write_Data(*src++);
//	// leva strana + prava strana
//	pg++;
//	for(y=0;y<h;y++)
//	{
//		Set_Page_AdrMode(pg++, col);
//		src = Ascii_0[6];
//		for(i=0;i<7;i++) Write_Data(*src++);
//		Set_Start_Column(col+w+7);
//		src = Ascii_0[7];
//		for(i=0;i<5;i++) Write_Data(*src++);
//	}
//	// levy dolni roh
//	Set_Page_AdrMode(pg, col);
//	src = Ascii_0[8];
//	for(i=0;i<7;i++) Write_Data(*src++);
//	// dolni linka
//	Write_XX_Data(*src, w);
//	// pravy dolni roh
//	src = Ascii_0[10];
//	for(i=0;i<5;i++) Write_Data(*src++);
//}

void Show_Number_As_IP_Addr(unsigned long nr, unsigned char posx, unsigned char posy)
{
	int i;
	char * uc = NumberToDispArr;
	char * pnr = 4+(char *)&nr;
	for (i=0;i<4;i++)
	{
			pnr--;
			uc = Char_To_CharArr(*pnr, uc);
			*uc++ = '.';
	}
	*--uc = 0;
	Show_Small_String(NumberToDispArr, posy, posx, uc-NumberToDispArr);
}

void Show_HEX_Number(const unsigned char * d, unsigned char posx, unsigned char posy, unsigned char w)
{
	char * uc = NumberToDispArr;
	unsigned char c;
	int ci = w >> 1;
	if (w & 1) ci++;
	d += ci;
	for (int i=0;i<ci;i++)
	{
			c = *--d;
			*uc++ = HexConstChar[c >> 4];
			*uc++ = HexConstChar[c & 0x0F];
	}
	*uc = 0;
	uc = NumberToDispArr;
	if (w & 1) uc++;
	Show_Normal_String(uc, posy, posx, w);
}

//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
//  Initialization
//=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void OLED_Init_E(void)				// VCC Supplied Externally
{
	RES_1;
	for (int i=0; i<15000; i++)
		{__asm volatile ("nop");};
#ifdef DISPLAY_CONTROLLER_SSD1306
	Set_Display_On_Off(0xAE);						// Display Off (0xAE/0xAF)
	Set_Display_Clock(0x80);						// Set Clock as 100 Frames/Sec
	Set_Multiplex_Ratio(64-1);		// 1/64 Duty (0x0F~0x3F)
	Set_Display_Offset(0x00);						// Shift Mapping RAM Counter (0x00~0x3F)
	Set_Start_Line(0x00);							// Set Mapping RAM Display Start Line (0x00~0x3F)
	Set_Charge_Pump(0x14);							// Disable Built-in DC/DC Converter (0x10/0x14)
	Set_Addressing_Mode(0x02);		// Set Page Addressing Mode (0x00/0x01/0x02)
	Set_Segment_Remap(0xA1);		// Set SEG/Column Mapping (0xA0/0xA1) -->  otaci sloupce 0 <--> 127
	Set_Common_Remap(0xC8);			// Set COM/Row Scan Direction (0xC0/0xC8) -->  otaci radky 0 <--> 31
	Set_Common_Config(0x12);		// Set Sequential Configuration (0x02/0x12)
	Set_Contrast_Control(0xCF);						// Set SEG Output Current
	Set_Precharge_Period(0x22);						// Set Pre-Charge as 2 Clocks & Discharge as 2 Clocks
	Set_VCOMH(0x40);								// Set VCOM Deselect Level
	Set_Entire_Display(0xA4);						// Disable Entire Display On/Off (0xA4/0xA5)
	Set_Inverse_Display(0xA6);						// Disable Inverse Display On/Off (0xA6/0xA7)
//	Clear_Screen(0x00);								// Clear Screen
	Set_Display_On_Off(0xAF);						// Display On (0xAE/0xAF)
#endif

#ifdef DISPLAY_CONTROLLER_SH1106
	Set_Display_On_Off(0xAE);		// Display Off (0xAE/0xAF)
	Set_Display_Clock(0x80);		// Set Clock as 100 Frames/Sec
	Set_Multiplex_Ratio(0x3F);		// 1/64 Duty (0x0F~0x3F)
	Set_Display_Offset(0x00);		// Shift Mapping RAM Counter (0x00~0x3F)
	Set_Start_Line(0x00);			// Set Mapping RAM Display Start Line (0x00~0x3F)
	Set_Charge_Pump(0x10);			// Disable Built-in DC/DC Converter (0x10/0x14)
	Set_Segment_Remap(0xA1);		// Set SEG/Column Mapping (0xA0/0xA1)
	Set_Common_Remap(0xC8);			// Set COM/Row Scan Direction (0xC0/0xC8)
	Set_Common_Config(0x12);		// Set Sequential Configuration (0x02/0x12)
	Set_Contrast_Control(0xCF);		// Set SEG Output Current
	Set_Precharge_Period(0x22);		// Set Pre-Charge as 2 Clocks & Discharge as 2 Clocks
	Set_VCOMH(0x40);				// Set VCOM Deselect Level
	Set_Entire_Display(0xA4);		// Disable Entire Display On (0xA4/0xA5)
	Set_Inverse_Display(0xA6);		// Disable Inverse Display On (0xA6/0xA7)
	Clear_Screen(0x00);				// Clear Screen
	Set_Display_On_Off(0xAF);		// Display On (0xAE/0xAF)
#endif

	//	Set_Display_On_Off(0xAE);		// Display Off (0xAE/0xAF)
//	Set_Display_Clock(0x80);		// Set Clock as 100 Frames/Sec
//	Set_Multiplex_Ratio(0x3F);		// 1/64 Duty (0x0F~0x3F)
//	Set_Display_Offset(0x00);		// Shift Mapping RAM Counter (0x00~0x3F)
//	Set_Start_Line(0x00);			// Set Mapping RAM Display Start Line (0x00~0x3F)
//	Set_Charge_Pump(0x10);			// Disable Built-in DC/DC Converter (0x10/0x14)
//	Set_Addressing_Mode(0x02);		// Set Page Addressing Mode (0x00/0x01/0x02)
//	Set_Segment_Remap(0xA1);		// Set SEG/Column Mapping (0xA0/0xA1)
//	Set_Common_Remap(0xC8);			// Set COM/Row Scan Direction (0xC0/0xC8)
//	Set_Common_Config(0x12);		// Set Sequential Configuration (0x02/0x12)
//	Set_Contrast_Control(0xCF);		// Set SEG Output Current
//	Set_Precharge_Period(0x22);		// Set Pre-Charge as 2 Clocks & Discharge as 2 Clocks
//	Set_VCOMH(0x40);				// Set VCOM Deselect Level
//	Set_Entire_Display(0xA4);		// Disable Entire Display On (0xA4/0xA5)
//	Set_Inverse_Display(0xA6);		// Disable Inverse Display On (0xA6/0xA7)
//	Clear_Screen(0x00);				// Clear Screen
//	Set_Display_On_Off(0xAF);		// Display On (0xAE/0xAF)
}

void TurnDisplayOff(void)
{
	Set_Display_On_Off(0xAE);		// Display Off (0xAE/0xAF)
}

void GoToReset(void)
{
	RES_0;
}
