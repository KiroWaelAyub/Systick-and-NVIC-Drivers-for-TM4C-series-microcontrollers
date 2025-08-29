/******************************************************************************
 *
 * Module: NVIC
 *
 * File Name: nvic.c
 *
 * Description: Source file for the NVIC's driver
 *
 * Author: Kirollos Wael
 *
 *******************************************************************************/

#include "NVIC.h"
#include "tm4c123gh6pm_registers.h"

/*********************************************************************
 * Service Name: NVIC_EnableIRQ
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): IRQ_Num - Interrupt number from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Enable Interrupt request for this specific IRQ
 **********************************************************************/

void NVIC_EnableIRQ(NVIC_IRQType IRQ_Num)
{
    /* Set the IRQ's bit from its EN_REG */
    if ((IRQ_Num <= 31))
    {
        NVIC_EN0_REG |= (1<<IRQ_Num);
    }
    else if ((IRQ_Num >= 32) && (IRQ_Num <= 63))
    {
        NVIC_EN1_REG |= (1<<(IRQ_Num-32));
    }
    else if ((IRQ_Num >= 64) && (IRQ_Num <= 95))
    {
        NVIC_EN2_REG |= (1<<(IRQ_Num-64));
    }
    else if ((IRQ_Num >= 96) && (IRQ_Num <= 127))
    {
        NVIC_EN3_REG |= (1<<(IRQ_Num-96));
    }
    else if ((IRQ_Num >= 128) && (IRQ_Num <= 160))
    {
        NVIC_EN3_REG |= (1<<(IRQ_Num-128));
    }
}

/*********************************************************************
 * Service Name: NVIC_DisableIRQ
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): IRQ_Num - Interrupt number from the target vector table
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Disable Interrupt request for this specific IRQ
 **********************************************************************/

void NVIC_DisableIRQ(NVIC_IRQType IRQ_Num)
{
    /* Reset the IRQ's bit from its EN_REG */
    if ((IRQ_Num <= 31))
    {
        NVIC_EN0_REG &= ~(1<<IRQ_Num);
    }
    else if ((IRQ_Num >= 32) && (IRQ_Num <= 63))
    {
        NVIC_EN1_REG &= ~(1<<(IRQ_Num-32));
    }
    else if ((IRQ_Num >= 64) && (IRQ_Num <= 95))
    {
        NVIC_EN2_REG &= ~(1<<(IRQ_Num-64));
    }
    else if ((IRQ_Num >= 96) && (IRQ_Num <= 127))
    {
        NVIC_EN3_REG &= ~(1<<(IRQ_Num-96));
    }
    else if ((IRQ_Num >= 128) && (IRQ_Num <= 138))
    {
        NVIC_EN4_REG &= ~(1<<(IRQ_Num-128));
    }
}

/*********************************************************************
 * Service Name: NVIC_SetPriorityIRQ
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): IRQ_Num - Interrupt number from the target vector table, IRQ_Priority - Priority value for specific IRQ
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Set the priority value for specific IRQ
 **********************************************************************/

void NVIC_SetPriorityIRQ(NVIC_IRQType IRQ_Num, NVIC_IRQPriorityType IRQ_Priority)
{
    /*
     * If the IRQ_Num%4 = 0, Set the priority in the 1st priority position
     * Get the PRI_REG of the IRQ
     * */
    if (IRQ_Num%4 == 0)
    {
        switch ((IRQ_Num-16)/4)
        {
        case 0:NVIC_PRI0_REG = (NVIC_PRI0_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 1:NVIC_PRI1_REG = (NVIC_PRI1_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 2:NVIC_PRI2_REG = (NVIC_PRI2_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 3:NVIC_PRI3_REG = (NVIC_PRI3_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 4:NVIC_PRI4_REG = (NVIC_PRI4_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 5:NVIC_PRI5_REG = (NVIC_PRI5_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 6:NVIC_PRI6_REG = (NVIC_PRI6_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 7:NVIC_PRI7_REG = (NVIC_PRI7_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 8:NVIC_PRI8_REG = (NVIC_PRI8_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 9:NVIC_PRI9_REG = (NVIC_PRI9_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 10:NVIC_PRI10_REG = (NVIC_PRI10_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        case 11:NVIC_PRI11_REG = (NVIC_PRI11_REG & 0xFFFFFF1F) | (IRQ_Priority<<5);
        break;
        default:
            break;
        }
    }
    /*
     * If the IRQ_Num%4 = 1, Set the priority in the 2nd priority position
     * Get the PRI_REG of the IRQ
     * */
    else if (IRQ_Num%4 == 1)
    {
        switch ((IRQ_Num-17)/4)
        {
        case 0:NVIC_PRI0_REG = (NVIC_PRI0_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 1:NVIC_PRI1_REG = (NVIC_PRI1_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 2:NVIC_PRI2_REG = (NVIC_PRI2_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 3:NVIC_PRI3_REG = (NVIC_PRI3_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 4:NVIC_PRI4_REG = (NVIC_PRI4_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 5:NVIC_PRI5_REG = (NVIC_PRI5_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 6:NVIC_PRI6_REG = (NVIC_PRI6_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 7:NVIC_PRI7_REG = (NVIC_PRI7_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 8:NVIC_PRI8_REG = (NVIC_PRI8_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 9:NVIC_PRI9_REG = (NVIC_PRI9_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 10:NVIC_PRI10_REG = (NVIC_PRI10_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        case 11:NVIC_PRI11_REG = (NVIC_PRI11_REG & 0xFFFF1FFF) | (IRQ_Priority<<13);
        break;
        default:
            break;
        }
    }
    /*
     * If the IRQ_Num%4 = 2, Set the priority in the 3rd priority position
     * Get the PRI_REG of the IRQ
     *  */
    else if (IRQ_Num%4 == 2)
    {
        switch ((IRQ_Num-18)/4)
        {
        case 0:NVIC_PRI0_REG = (NVIC_PRI0_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 1:NVIC_PRI1_REG = (NVIC_PRI1_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 2:NVIC_PRI2_REG = (NVIC_PRI2_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 3:NVIC_PRI3_REG = (NVIC_PRI3_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 4:NVIC_PRI4_REG = (NVIC_PRI4_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 5:NVIC_PRI5_REG = (NVIC_PRI5_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 6:NVIC_PRI6_REG = (NVIC_PRI6_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 7:NVIC_PRI7_REG = (NVIC_PRI7_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 8:NVIC_PRI8_REG = (NVIC_PRI8_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 9:NVIC_PRI9_REG = (NVIC_PRI9_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 10:NVIC_PRI10_REG = (NVIC_PRI10_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        case 11:NVIC_PRI11_REG = (NVIC_PRI11_REG & 0xFF1FFFFF) | (IRQ_Priority<<21);
        break;
        default:
            break;
        }
    }
    /*
     * If the IRQ_Num%4 = 3, Set the priority in the 4th priority position
     * Get the PRI_REG of the IRQ
     *  */
    else if (IRQ_Num%4 == 3)
    {
        switch ((IRQ_Num-19)/4)
        {
        case 0:NVIC_PRI0_REG = (NVIC_PRI0_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 1:NVIC_PRI1_REG = (NVIC_PRI1_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 2:NVIC_PRI2_REG = (NVIC_PRI2_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 3:NVIC_PRI3_REG = (NVIC_PRI3_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 4:NVIC_PRI4_REG = (NVIC_PRI4_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 5:NVIC_PRI5_REG = (NVIC_PRI5_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 6:NVIC_PRI6_REG = (NVIC_PRI6_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 7:NVIC_PRI7_REG = (NVIC_PRI7_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 8:NVIC_PRI8_REG = (NVIC_PRI8_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 9:NVIC_PRI9_REG = (NVIC_PRI9_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 10:NVIC_PRI10_REG = (NVIC_PRI10_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        case 11:NVIC_PRI11_REG = (NVIC_PRI11_REG & 0x1FFFFFFF) | (IRQ_Priority<<29);
        break;
        default:
            break;
        }
    }
}

/*********************************************************************
 * Service Name: NVIC_EnableException
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): Exception_Num - The number of the exception
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Enable specific ARM system or fault exceptions
 **********************************************************************/

void NVIC_EnableException(NVIC_ExceptionType Exception_Num)
{
    Enable_Exceptions();
    switch (Exception_Num)
    {
    /* Enable the Hard Exception by enabling the faults in assembly */
    case 2: {
        Enable_Faults();
        break;
    }
    /* Enable the Memory Exception by enabling the faults and setting the enable bit of the memory fault */
    case 3: {
        Enable_Faults();
        NVIC_SYSTEM_SYSHNDCTRL |= (1<<16);
        break;
    }
    /* Enable the Bus Exception by enabling the faults and setting the enable bit of the Bus Exception */
    case 4:
    {
        Enable_Faults();
        NVIC_SYSTEM_SYSHNDCTRL |= (1<<17);
        break;
    }
    /* Enable the Usage Exception by enabling the faults and setting the enable bit of the Usage Exception */
    case 5:
    {
        Enable_Faults();
        NVIC_SYSTEM_CFGCTRL |= (1<<3) | (1<<4);
        NVIC_SYSTEM_SYSHNDCTRL |= (1<<18);
        break;
    }
    /* Enable the PENDSV Exception by enabling the faults and setting the enable bit of the PENDSV Exception */
    case 8:
    {
        Enable_Faults();
        NVIC_SYSTEM_INTCTRL |= (1<<28);
        break;
    }
    /* Enable the Systick Exception by enabling the faults and setting the enable bit of the Systcik Exception */
    case 9:
    {
        Enable_Faults();
        SYSTICK_CTRL_REG |= (1<<0);
        break;
    }
    default:
        break;
    }
}

/*********************************************************************
 * Service Name: NVIC_EnableException
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): Exception_Num - The number of the exception
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Enable specific ARM system or fault exceptions
 **********************************************************************/

void NVIC_DisableException(NVIC_ExceptionType Exception_Num)
{
    switch (Exception_Num)
    {
    /* Disable the Memory Exception by enabling the faults and resetting the enable bit of the memory fault */
    case 3: {
        NVIC_SYSTEM_SYSHNDCTRL &= ~(1<<16);
        break;
    }
    /* Disable the Bus Exception by enabling the faults and resetting the enable bit of the Bus Exception */
    case 4:
    {
        NVIC_SYSTEM_SYSHNDCTRL &= ~(1<<17);
        break;
    }
    /* Disable the Usage Exception by enabling the faults and resetting the enable bit of the Usage Exception */
    case 5:
    {
        NVIC_SYSTEM_CFGCTRL &= ~(1<<3) & ~(1<<4);
        NVIC_SYSTEM_SYSHNDCTRL &= ~(1<<18);
        break;
    }
    /* Disable the PENDSV Exception by enabling the faults and resetting the enable bit of the PENDSV Exception */
    case 8:
    {
        NVIC_SYSTEM_INTCTRL |= (1<<27);
        break;
    }
    /* Disable the Systick Exception by enabling the faults and resetting the enable bit of the Systcik Exception */
    case 9:
    {
        SYSTICK_CTRL_REG = 0;
        break;
    }
    default:
        break;
    }
}

/*********************************************************************
 * Service Name: NVIC_SetPriorityException
 * Sync/Async: Synchronous
 * Re-entrancy: Reentrant
 * Parameters (in): Exception_Num - The number of the exception, Exception_Priority - Priority of the exception
 * Parameters (inout): None
 * Parameters (out): None
 * Return value: None
 * Description: Set the priority value for specific ARM system or fault exceptions
 **********************************************************************/

void NVIC_SetPriorityException(NVIC_ExceptionType Exception_Num, NVIC_ExceptionPriorityType Exception_Priority)
{
    /* Get the PRI_REG of the Exception and set in its position */
    switch (Exception_Num)
    {
    /* Set the priority of the Memory Fault */
    case 3: {
        NVIC_SYSTEM_PRI1_REG= (NVIC_SYSTEM_PRI1_REG & 0xFFFFFF1F) | (Exception_Priority<<5);
        break;
    }
    /* Set the priority of the Bus Fault */
    case 4: {
        NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & 0xFFFF1FFF) | (Exception_Priority<<13);
        break;
    }
    /* Set the priority of the Usage Fault */
    case 5:
    {
        NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & 0xFF1FFFFF) | (Exception_Priority<<21);
        break;
    }
    /* Set the priority of the SVC Exception */
    case 6:
    {
        NVIC_SYSTEM_PRI2_REG = (NVIC_SYSTEM_PRI2_REG & 0X1FFFFFFF) | (Exception_Priority<<29);
        break;
    }
    /* Set the priority of the Debug Monitor */
    case 7:
    {
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & 0XFFFFFF1F) | (Exception_Priority<<5);
        break;
    }
    /* Set the priority of the Pend SV */
    case 8:
    {
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & 0XFF1FFFFF) | (Exception_Priority<<21);
        break;
    }
    /* Set the priority of the Systick */
    case 9:
    {
        NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & 0X1FFFFFFF) | (Exception_Priority<<29);
        break;
    }
    default:
        break;
    }
}
