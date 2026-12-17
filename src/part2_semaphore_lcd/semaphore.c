/*************************************************************************
* Copyright (c) 2004 Altera Corporation, San Jose, California, USA.      *
* All rights reserved. All use of this software and documentation is     *
* subject to the License Agreement located at the end of this file below.*
**************************************************************************
* Description:                                                           *
* The following is a simple hello world program running MicroC/OS-II.The * 
* purpose of the design is to be a very simple application that just     *
* demonstrates MicroC/OS-II running on NIOS II.The design doesn't account*
* for issues such as checking system call return codes. etc.             *
*                                                                        *
* Requirements:                                                          *
*   -Supported Example Hardware Platforms                                *
*     Standard                                                           *
*     Full Featured                                                      *
*     Low Cost                                                           *
*   -Supported Development Boards                                        *
*     Nios II Development Board, Stratix II Edition                      *
*     Nios Development Board, Stratix Professional Edition               *
*     Nios Development Board, Stratix Edition                            *
*     Nios Development Board, Cyclone Edition                            *
*   -System Library Settings                                             *
*     RTOS Type - MicroC/OS-II                                           *
*     Periodic System Timer                                              *
*   -Know Issues                                                         *
*     If this design is run on the ISS, terminal output will take several*
*     minutes per iteration.                                             *
**************************************************************************/


#include <stdio.h>
#include "includes.h"
#include "LCD.h"

/* Definition of Task Stacks */
#define   TASK_STACKSIZE       2048

OS_STK    task_Riri_stk[TASK_STACKSIZE];
OS_STK    task_Loulou_stk[TASK_STACKSIZE];
OS_STK    task_Fifi_stk[TASK_STACKSIZE];
OS_EVENT *LCDSem;
/* Definition of Task Priorities */

#define TASK1_PRIORITY
#define TASK_Riri_PRIORITY      1
#define TASK_Loulou_PRIORITY    3
#define TASK_Fifi_PRIORITY      2
/* Prints "Hello World" and sleeps for three seconds */
void task1(void* pdata)
{
	 while (1)
	  {
	printf("Hello from task1\n");
    OSTimeDlyHMSM(0, 0, 3, 0);
  }
}
void taskRiri(void* pdata)
{
    (void)pdata;
    while (1)
    {
        if (OSSemAccept(LCDSem) > 0)
        {
            LCD_WriteLine1("Riri");
            LCD_WriteLine2("tout va bien...");
            OSTimeDlyHMSM(0, 0, 1, 0);
            OSSemPost(LCDSem);
        }

        printf("Hello from task Riri\n");
        OSTimeDlyHMSM(0, 0, 3, 0);
    }
}

void taskFifi(void* pdata)
{
    (void)pdata;
    while (1)
    {
        if (OSSemAccept(LCDSem) > 0)
        {
            LCD_WriteLine1("Fifi");
            LCD_WriteLine2("tout va bien...");
            OSTimeDlyHMSM(0, 0, 1, 0);
            OSSemPost(LCDSem);
        }

        printf("Hello from task Fifi\n");
        OSTimeDlyHMSM(0, 0, 3, 0);
    }
}

void taskLoulou(void* pdata)
{
    (void)pdata;
    while (1)
    {
        if (OSSemAccept(LCDSem) > 0)
        {
            LCD_WriteLine1("Loulou");
            LCD_WriteLine2("tout va bien...");
            OSTimeDlyHMSM(0, 0, 1, 0);
            OSSemPost(LCDSem);
        }

        printf("Hello from task Loulou\n");
        OSTimeDlyHMSM(0, 0, 3, 0);
    }
}

int main(void)
{
    LCD_Init();
    LCDSem = OSSemCreate(1);

    OSTaskCreateExt(taskRiri, NULL, (void *)&task_Riri_stk[TASK_STACKSIZE - 1],
                    TASK_Riri_PRIORITY, TASK_Riri_PRIORITY, task_Riri_stk, TASK_STACKSIZE, NULL, 0);

    OSTaskCreateExt(taskFifi, NULL, (void *)&task_Fifi_stk[TASK_STACKSIZE - 1],
                    TASK_Fifi_PRIORITY, TASK_Fifi_PRIORITY, task_Fifi_stk, TASK_STACKSIZE, NULL, 0);

    OSTaskCreateExt(taskLoulou, NULL, (void *)&task_Loulou_stk[TASK_STACKSIZE - 1],
                    TASK_Loulou_PRIORITY, TASK_Loulou_PRIORITY, task_Loulou_stk, TASK_STACKSIZE, NULL, 0);

    OSStart();
    return 0;
}

/******************************************************************************
*                                                                             *
* License Agreement                                                           *
*                                                                             *
* Copyright (c) 2004 Altera Corporation, San Jose, California, USA.           *
* All rights reserved.                                                        *
*                                                                             *
* Permission is hereby granted, free of charge, to any person obtaining a     *
* copy of this software and associated documentation files (the "Software"),  *
* to deal in the Software without restriction, including without limitation   *
* the rights to use, copy, modify, merge, publish, distribute, sublicense,    *
* and/or sell copies of the Software, and to permit persons to whom the       *
* Software is furnished to do so, subject to the following conditions:        *
*                                                                             *
* The above copyright notice and this permission notice shall be included in  *
* all copies or substantial portions of the Software.                         *
*                                                                             *
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR  *
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,    *
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE *
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER      *
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING     *
* FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER         *
* DEALINGS IN THE SOFTWARE.                                                   *
*                                                                             *
* This agreement shall be governed in all respects by the laws of the State   *
* of California and by the laws of the United States of America.              *
* Altera does not recommend, suggest or require that this reference design    *
* file be used in conjunction or combination with any other product.          *
******************************************************************************/
