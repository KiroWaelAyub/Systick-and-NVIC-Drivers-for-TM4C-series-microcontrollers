 /******************************************************************************
 *
 * Module: Systick
 *
 * File Name: systick.c
 *
 * Description: Source file for the Systick's driver
 *
 * Author: Kirollos Wael
 *
 *******************************************************************************/

#include "SysTick.h"
#include "tm4c123gh6pm_registers.h"

static volatile void (*g_callBackPtr)(void) = NULL_PTR;

/*********************************************************************
 * Service Name: SysTick_Init
 * Sync/Async: Synchronous
 * Re-entrancy: Non-Reentrant
 * Parameters (in): a_TimeInMilliSeconds - Time in milliseconds
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to initialize the systick
**********************************************************************/

void SysTick_Init(uint16 a_TimeInMilliSeconds)
{
    /*
     * 1. Disable the SysTick
     * 2. Set the reload value
     * 3. Reset the counter
     * 4. Enable the SysTick (CLK_SRC, INTEN, ENABLE)
     * */

    SYSTICK_CTRL_REG = 0;
    SYSTICK_RELOAD_REG = ((16000000000/a_TimeInMilliSeconds)-1);
    SYSTICK_CURRENT_REG = 0;
    SYSTICK_CTRL_REG |= 0x07;
}

/*********************************************************************
 * Service Name: SysTick_StartBusyWait
 * Sync/Async: Synchronous
 * Re-entrancy: Non-Reentrant
 * Parameters (in): a_TimeInMilliSeconds - Time in milliseconds
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to  initialize the SysTick timer using polling or busy-wait technique
**********************************************************************/

void SysTick_StartBusyWait(uint16 a_TimeInMilliSeconds)
{
    /*
     * 1. Disable the SysTick
     * 2. Set the reload value
     * 3. Reset the counter
     * 4. Enable the SysTick (CLK_SRC, ENABLE)
     * 5. Polling until the flag is raised
     * 6. Disable the SysTick
     * */

    SYSTICK_CTRL_REG = 0;
    SYSTICK_RELOAD_REG = ((16000000000/a_TimeInMilliSeconds)-1);
    SYSTICK_CURRENT_REG = 0;
    SYSTICK_CTRL_REG |= 0x05;
    while (!(SYSTICK_CTRL_REG & (1<<16)));
    SYSTICK_CTRL_REG = 0;
}

/*********************************************************************
 * Service Name: SysTick_Handler
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Handler for SysTick interrupt use to call the call-back function
**********************************************************************/

void SysTick_Handler(void)
{
    /* Check that the callback pointer is not equal NULL and call it */
    if (g_callBackPtr != NULL_PTR)
    {
        (*g_callBackPtr)();
    }
}

/*********************************************************************
 * Service Name: SysTick_SetCallBack
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): *Ptr2Func
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Setup the SysTick Timer call back to be executed in SysTick Handler
**********************************************************************/

void SysTick_SetCallBack(volatile void (*Ptr2Func) (void))
{
    /* Set the Callback function */
    g_callBackPtr = Ptr2Func;
}

/*********************************************************************
 * Service Name: SysTick_Stop
 * Sync/Async: Asynchronous
 * Re-entrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Stop the SysTick timer
**********************************************************************/

void SysTick_Stop(void)
{
    /* Stop the SysTick be reset the EN bit */
    SYSTICK_CTRL_REG &= 0xFFFFFFFE;
}

/*********************************************************************
 * Service Name: SysTick_Start
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): None
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Start the SysTick timer
**********************************************************************/

void SysTick_Start(void)
{
    /* Start the SysTick be set the EN bit */
    SYSTICK_CTRL_REG |= (1<<0);
}

/*********************************************************************
 * Service Name: SysTick_DeInit
 * Sync/Async: Asynchronous
 * Re-entrancy: Reentrant
 * Parameters (in): a_TimeInMilliSeconds - Time in milliseconds
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Function to initialize the systick
**********************************************************************/

void SysTick_DeInit(void)
{
    /* Stop the SysTick
     * 1. Reset the SysTick_CTRL_REG
     * 2. Reset the reload register
     * 3. Reset the counter register
     * */
    SYSTICK_CTRL_REG = 0;
    SYSTICK_RELOAD_REG = 0;
    SYSTICK_CURRENT_REG = 0;
}
