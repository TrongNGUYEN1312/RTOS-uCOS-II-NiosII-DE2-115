/*
 * 
 * File: LCD.c
 *
 * Originally from Altera, modified by Ingo Sander 
 *
 */

#include <stdio.h>
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include "sys/alt_irq.h"
#include "sys/alt_alarm.h"
#include <string.h>
#include <unistd.h>
#include "LCD.h"
#define DEBUG 0

void LCD_Init();                 // Intializes the LCD
void LCD_WriteLine1(char* Text); // Writes Line 1
void LCD_WriteLine2(char* Text); // Writes Line 2
void LCD_WriteLine(char* Text);  // Writes current line 
void LCD_MoveToLine1();          // Moves to Line 1 
void LCD_MoveToLine2();          // Moves to Line 2
void LCD_Test();                 // Writes Test Output

//-------------------------------------------------------------------------
void LCD_Init()
{
  lcd_write_cmd(LCD_BASE,0x38);
  usleep(2000);
  lcd_write_cmd(LCD_BASE,0x0C);
  usleep(2000);
  lcd_write_cmd(LCD_BASE,0x01);
  usleep(2000);
  lcd_write_cmd(LCD_BASE,0x06);
  usleep(2000);
  lcd_write_cmd(LCD_BASE,0x80);
  usleep(2000);
}

//-------------------------------------------------------------------------
void LCD_WriteLine1(char* Text)
{
  char* emptyLine="                ";
  LCD_MoveToLine1(); 
  LCD_WriteLine(emptyLine);
  LCD_MoveToLine1();
  LCD_WriteLine(Text);
}

//-------------------------------------------------------------------------
void LCD_WriteLine2(char* Text)
{
  char* emptyLine="                ";
  LCD_MoveToLine2(); 
  LCD_WriteLine(emptyLine);
  LCD_MoveToLine2();
  LCD_WriteLine(Text);
}

//-------------------------------------------------------------------------
void LCD_WriteLine(char* Text)
{
  int i;
  for(i=0;i<strlen(Text);i++)
  {
    lcd_write_data(LCD_BASE,Text[i]);
    usleep(2000);
  }
}

//-------------------------------------------------------------------------
void LCD_MoveToLine1()
{
  lcd_write_cmd(LCD_BASE,0x80);
  usleep(2000);
}

//-------------------------------------------------------------------------
void LCD_MoveToLine2()
{
  lcd_write_cmd(LCD_BASE,0xC0);
  usleep(2000);
}

//-------------------------------------------------------------------------
void LCD_Test()
{
  char Text1[16] = "Line1";
  char Text2[16] = "Line2";
  //  Initial LCD
  LCD_Init();
  //  Show Text to LCD
  LCD_WriteLine(Text1);
  //  Change Line2
  LCD_MoveToLine2();
  //  Show Text to LCD
  LCD_WriteLine(Text2);
}
//-------------------------------------------------------------------------

