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

/* Definition of Task Stacks */
#define   TASK_STACKSIZE       2048
OS_STK 	  task_start_stk[TASK_STACKSIZE];
OS_STK    task1_stk[TASK_STACKSIZE];
OS_STK    task2_stk[TASK_STACKSIZE];
OS_STK    task_ver_stk[TASK_STACKSIZE];



/* Definition of Task Priorities */

#define TASK_START_PRIO     1
#define TASK1_PRIORITY      1
#define TASK2_PRIORITY      2
#define TASK_VER			0


/*void task1(void* pdata)
{
   while(1){
	  printf("Hello from task1\n");
	  OSTimeDlyHMSM(0, 0, 1, 0);
  }
}

void task2(void* pdata)
{
  while (1)
  { 
    printf("Hello from task2\n");
    OSTimeDlyHMSM(0, 0, 2, 0);
  }
}
void TaskStart(void *pdata){
	OSStatInit() ;
    OSTaskCreateExt(task1,
                      NULL,
                      (void *)&task1_stk[TASK_STACKSIZE-1],
                      TASK1_PRIORITY,
                      TASK1_PRIORITY,
                      task1_stk,
                      TASK_STACKSIZE,
                      NULL,
                      0);
    OSTaskCreateExt(task2,
                      NULL,
                      (void *)&task2_stk[TASK_STACKSIZE-1],
                      TASK2_PRIORITY,
                      TASK2_PRIORITY,
                      task2_stk,
                      TASK_STACKSIZE,
                      NULL,
                      0);
    while (1)
    {
    	printf("CPU Usage: %u \n | Active Tasks: %u \n | Context Switches per sec : %lu\n "
    			,OSCPUUsage, OSTaskCtr, (unsigned long)OSCtxSwCtr);
    	OSTimeDlyHMSM(0, 0, 0, 500);
    }

}
*/
void TaskVersion(void* pdata)
	{
	    INT16U version;
	    INT8U  err;
	    (void)pdata;

	    while (1)
	    {
	        version = OSVersion();
	        printf("Version de uC/OS-II : %u.%02u \n",
	        		version / 100, version % 100, version);


	        err = OSTaskDel(OS_PRIO_SELF);
	        if (err != OS_NO_ERR)
	        {
	            printf("Erreur OSTaskDel : %u\n", err);
	        }
	    }
	}
/* The main function creates two task and starts multi-tasking */
int main(void)
{
  /*
  OSTaskCreateExt(task1,	// un pointeur vers le code de tache
                  NULL,		// c'est un pointeur qui pointe vers la section de donnee, dans ce cas c'est NULL ctd on n'en a pas besoin
                  (void *)&task1_stk[TASK_STACKSIZE-1],	// c'est un pointeur vers le sommet de la pile de la tache
                  TASK1_PRIORITY,	// la tache priorite
                  TASK1_PRIORITY,	// le nombre ID de la tache
                  task1_stk,		//
                  TASK_STACKSIZE,
                  NULL,
                  0);
              
               
  OSTaskCreateExt(task2,
                  NULL,
                  (void *)&task2_stk[TASK_STACKSIZE-1],
                  TASK2_PRIORITY,
                  TASK2_PRIORITY,
                  task2_stk,
                  TASK_STACKSIZE,
                  NULL,
                  0);
   */
	/*OSTaskCreateExt(TaskStart,
	                  NULL,
	                  (void *)&task_start_stk[TASK_STACKSIZE-1],
	                  0,
	                  0,
	                  task_start_stk,
	                  TASK_STACKSIZE,
	                  NULL,
	                  0);
	*/
	OSTaskCreateExt(TaskVersion,
		                  NULL,
		                  (void *)&task_ver_stk[TASK_STACKSIZE-1],
		                  0,
		                  0,
		                  task_ver_stk,
		                  TASK_STACKSIZE,
		                  NULL,
		                  0);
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
