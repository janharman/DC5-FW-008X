/*
 * dc5_OLED_286446p.h
 *
 *  Created on: 12. 2. 2019
 *      Author: J�n Harman
 */

#ifndef DC4_OLED_286446P_H_
#define DC4_OLED_286446P_H_

void Show_HEX_Number(const unsigned char * d, unsigned char posx, unsigned char posy, unsigned char w);
void Show_Number_As_IP_Addr(unsigned long nr, unsigned char posx, unsigned char posy);
void Draw_VerticalBar(unsigned int num, unsigned char col);
void Draw_Horizontal_Bar(unsigned int level, unsigned char pg, unsigned char col, unsigned char w);
void Draw_Chromacity_Bar(unsigned int level, unsigned char pg, unsigned char col, unsigned char w, unsigned int typ);
//void Clear_Area(char pat, unsigned char pg, unsigned char col, unsigned char w, unsigned char h);
//void Draw_Frame(int type, unsigned char pg, unsigned char col, unsigned char w, unsigned char h);
void Show_Number_31(int num,  unsigned char pg, unsigned char col, char c);
void Show_SmallNumber_32(int num,  unsigned char pg, unsigned char col);
void Draw_Icon_16x16(unsigned int icon, unsigned char pg, unsigned char col);
void Write_Bold_Number_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len);
void Write_Number_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len);
void Write_SmallNumber_To_Pos(unsigned int num, unsigned char pg, unsigned char col, unsigned char len);
void Vertical_Line(char pat, unsigned char pgs, unsigned char pge, unsigned char col);
void Show_Normal_String(const char *str, unsigned char pg, unsigned char col, unsigned char len);
void Show_Bold_String(const char *str, unsigned char pg, unsigned char col, unsigned char len);
void Show_XXL_Number(unsigned int num, unsigned char pg, unsigned char col);
void Show_Small_String(char *str, unsigned char pg, unsigned char col, unsigned char len);
void Show_Pattern(const char patIdx, unsigned char pg, unsigned char pgs, unsigned char col, unsigned char cols);
void Clear_Screen(char ptrn);
void OLED_Init_E(void);
void GoToReset(void);
void TurnDisplayOff(void);

#endif /* DC4_OLED_286446P_H_ */
