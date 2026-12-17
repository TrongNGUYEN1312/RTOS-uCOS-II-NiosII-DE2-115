/*
 *
 * File: LCD.h
 * 
 * Author: originally from Altera
 *         Modifications by Ingo Sander
 * 
 * Date: 2009-11-24
 * 
 * Comment: Adapted for DE2 board
 * 
 */

#ifndef   __LCD_H__
#define   __LCD_H__

//  LCD Module 16*2
#define lcd_write_cmd(base, data)                     IOWR(base, 0, data)
#define lcd_read_cmd(base)                            IORD(base, 1)
#define lcd_write_data(base, data)                    IOWR(base, 2, data)
#define lcd_read_data(base)                           IORD(base, 3) 

//-------------------------------------------------------------------------
void LCD_Init();                 // Intializes the LCD
void LCD_WriteLine1(char* Text); // Writes Line 1
void LCD_WriteLine2(char* Text); // Writes Line 2
void LCD_WriteLine(char* Text);  // Writes current line 
void LCD_MoveToLine1();          // Moves to Line 1 
void LCD_MoveToLine2();          // Moves to Line 2
void LCD_Test();                 // Writes Test Output
//-------------------------------------------------------------------------

#endif
