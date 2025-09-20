 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.c
 *
 * Description: Source file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Omar Hazem
 ******************************************************************************/

#include "Port.h"
#include "tm4c123gh6pm_registers.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
/* AUTOSAR Version checking between Det and Port Modules */
#if ((DET_AR_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 || (DET_AR_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 || (DET_AR_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Det.h does not match the expected version"
#endif

#endif

STATIC const Port_ConfigType * Port_ConfigPtr = NULL_PTR;
STATIC uint8 Port_Status = PORT_NOT_INITIALIZED;

/************************************************************************************
* Service Name: Port_Init
* Service ID[hex]: 0x00
* Sync/Async: Synchronous
* Reentrancy: Non reentrant
* Parameters (in): ConfigPtr - Pointer to configuration set
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Initialize the Port module.
************************************************************************************/
void Port_Init(const Port_ConfigType * ConfigPtr)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* check if the input configuration pointer is not a NULL_PTR */
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID, PORT_E_INIT_FAILED);
        return;
    }
#endif

    Port_ConfigPtr = ConfigPtr;
    Port_Status = PORT_INITIALIZED;

    volatile uint32 * DIR_Ptr = NULL_PTR;
    volatile uint32 * PUR_Ptr = NULL_PTR;
    volatile uint32 * PDR_Ptr = NULL_PTR;
    volatile uint32 * DEN_Ptr = NULL_PTR;
    volatile uint32 * LOCK_Ptr = NULL_PTR;
    volatile uint32 * CR_Ptr = NULL_PTR;
    volatile uint32 * AMSEL_Ptr = NULL_PTR;
    volatile uint32 * PCTL_Ptr = NULL_PTR;
    volatile uint32 * AFSEL_Ptr = NULL_PTR;
    volatile uint32 * DATA_Ptr = NULL_PTR;

    uint8 port_num = ConfigPtr->PortNum;
    uint8 pin_num = ConfigPtr->PinNum;
    uint32 pin_mask = (1u << pin_num);

    /* Enable clock for the port */
    SYSCTL_RCGCGPIO_REG |= (1u << port_num);
    while (!(SYSCTL_PRGPIO_REG & (1u << port_num)));

    /* Select registers based on port */
    switch (port_num)
    {
        case 0: /* PORTA */
            DIR_Ptr = &GPIO_PORTA_DIR_REG;
            PUR_Ptr = &GPIO_PORTA_PUR_REG;
            PDR_Ptr = &GPIO_PORTA_PDR_REG;
            DEN_Ptr = &GPIO_PORTA_DEN_REG;
            LOCK_Ptr = &GPIO_PORTA_LOCK_REG;
            CR_Ptr = &GPIO_PORTA_CR_REG;
            AMSEL_Ptr = &GPIO_PORTA_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTA_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTA_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTA_DATA_REG;
            break;
        case 1: /* PORTB */
            DIR_Ptr = &GPIO_PORTB_DIR_REG;
            PUR_Ptr = &GPIO_PORTB_PUR_REG;
            PDR_Ptr = &GPIO_PORTB_PDR_REG;
            DEN_Ptr = &GPIO_PORTB_DEN_REG;
            LOCK_Ptr = &GPIO_PORTB_LOCK_REG;
            CR_Ptr = &GPIO_PORTB_CR_REG;
            AMSEL_Ptr = &GPIO_PORTB_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTB_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTB_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTB_DATA_REG;
            break;
        case 2: /* PORTC */
            DIR_Ptr = &GPIO_PORTC_DIR_REG;
            PUR_Ptr = &GPIO_PORTC_PUR_REG;
            PDR_Ptr = &GPIO_PORTC_PDR_REG;
            DEN_Ptr = &GPIO_PORTC_DEN_REG;
            LOCK_Ptr = &GPIO_PORTC_LOCK_REG;
            CR_Ptr = &GPIO_PORTC_CR_REG;
            AMSEL_Ptr = &GPIO_PORTC_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTC_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTC_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTC_DATA_REG;
            break;
        case 3: /* PORTD */
            DIR_Ptr = &GPIO_PORTD_DIR_REG;
            PUR_Ptr = &GPIO_PORTD_PUR_REG;
            PDR_Ptr = &GPIO_PORTD_PDR_REG;
            DEN_Ptr = &GPIO_PORTD_DEN_REG;
            LOCK_Ptr = &GPIO_PORTD_LOCK_REG;
            CR_Ptr = &GPIO_PORTD_CR_REG;
            AMSEL_Ptr = &GPIO_PORTD_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTD_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTD_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTD_DATA_REG;
            break;
        case 4: /* PORTE */
            DIR_Ptr = &GPIO_PORTE_DIR_REG;
            PUR_Ptr = &GPIO_PORTE_PUR_REG;
            PDR_Ptr = &GPIO_PORTE_PDR_REG;
            DEN_Ptr = &GPIO_PORTE_DEN_REG;
            LOCK_Ptr = &GPIO_PORTE_LOCK_REG;
            CR_Ptr = &GPIO_PORTE_CR_REG;
            AMSEL_Ptr = &GPIO_PORTE_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTE_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTE_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTE_DATA_REG;
            break;
        case 5: /* PORTF */
            DIR_Ptr = &GPIO_PORTF_DIR_REG;
            PUR_Ptr = &GPIO_PORTF_PUR_REG;
            PDR_Ptr = &GPIO_PORTF_PDR_REG;
            DEN_Ptr = &GPIO_PORTF_DEN_REG;
            LOCK_Ptr = &GPIO_PORTF_LOCK_REG;
            CR_Ptr = &GPIO_PORTF_CR_REG;
            AMSEL_Ptr = &GPIO_PORTF_AMSEL_REG;
            PCTL_Ptr = &GPIO_PORTF_PCTL_REG;
            AFSEL_Ptr = &GPIO_PORTF_AFSEL_REG;
            DATA_Ptr = &GPIO_PORTF_DATA_REG;
            break;
    }

    /* Unlock and commit if necessary (for protected pins like PF0) */
    if ((port_num == 5 && pin_num == 0))
    {
        *LOCK_Ptr = 0x4C4F434B; /* Unlock */
        *CR_Ptr |= pin_mask; /* Commit */
    }

    /* Disable analog */
    *AMSEL_Ptr &= ~pin_mask;

    /* Enable digital */
    *DEN_Ptr |= pin_mask;

    /* Set alternate function */
    if (ConfigPtr->Mode == PORT_PIN_MODE_DIO)
    {
        *AFSEL_Ptr &= ~pin_mask;
    }
    else
    {
        *AFSEL_Ptr |= pin_mask;
    }

    /* Set PCTL (4 bits per pin) */
    *PCTL_Ptr = (*PCTL_Ptr & ~(0xFu << (pin_num * 4))) | ((uint32)ConfigPtr->Mode << (pin_num * 4));

    /* Set direction */
    if (ConfigPtr->Direction == PORT_PIN_OUTPUT)
    {
        *DIR_Ptr |= pin_mask;
    }
    else
    {
        *DIR_Ptr &= ~pin_mask;
    }

    /* Set resistor */
    if (ConfigPtr->Direction == PORT_PIN_INPUT)
    {
        *PUR_Ptr &= ~pin_mask;
        *PDR_Ptr &= ~pin_mask;
        if (ConfigPtr->Resistor == PORT_RESISTOR_PULLUP)
        {
            *PUR_Ptr |= pin_mask;
        }
        else if (ConfigPtr->Resistor == PORT_RESISTOR_PULLDOWN)
        {
            *PDR_Ptr |= pin_mask;
        }
    }

    /* Set initial value for output pins */
    if (ConfigPtr->Direction == PORT_PIN_OUTPUT)
    {
        if (ConfigPtr->InitialValue == STD_HIGH)
        {
            *DATA_Ptr |= pin_mask;
        }
        else
        {
            *DATA_Ptr &= ~pin_mask;
        }
    }
}

/************************************************************************************
* Service Name: Port_SetPinDirection
* Service ID[hex]: 0x01
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): PortNum - Port number, PinNum - Pin number, Direction - Port Pin Direction
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Set the port pin direction
************************************************************************************/
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
void Port_SetPinDirection(uint8 PortNum, uint8 PinNum, Port_PinDirectionType Direction)
{
    boolean error = FALSE;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_DIRECTION_SID, PORT_E_UNINIT);
        error = TRUE;
    }
#endif

    if (FALSE == error)
    {
        volatile uint32 * DIR_Ptr = NULL_PTR;
        uint32 pin_mask = (1u << PinNum);

        /* Get DIR register */
        switch (PortNum)
        {
            case 0: DIR_Ptr = &GPIO_PORTA_DIR_REG; break;
            case 1: DIR_Ptr = &GPIO_PORTB_DIR_REG; break;
            case 2: DIR_Ptr = &GPIO_PORTC_DIR_REG; break;
            case 3: DIR_Ptr = &GPIO_PORTD_DIR_REG; break;
            case 4: DIR_Ptr = &GPIO_PORTE_DIR_REG; break;
            case 5: DIR_Ptr = &GPIO_PORTF_DIR_REG; break;
        }

        if (Direction == PORT_PIN_OUTPUT)
        {
            *DIR_Ptr |= pin_mask;
        }
        else
        {
            *DIR_Ptr &= ~pin_mask;
        }
    }
}
#endif

/************************************************************************************
* Service Name: Port_RefreshPortDirection
* Service ID[hex]: 0x02
* Sync/Async: Synchronous
* Reentrancy: Non reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Refresh port direction.
************************************************************************************/
void Port_RefreshPortDirection(void)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_REFRESH_PORT_DIRECTION_SID, PORT_E_UNINIT);
        return;
    }
#endif
    /* This implementation assumes a single pin configuration per init; adjust if multiple pins are needed */
    if (Port_ConfigPtr->Direction == PORT_PIN_OUTPUT)
    {
        volatile uint32 * DIR_Ptr = NULL_PTR;
        switch (Port_ConfigPtr->PortNum)
        {
            case 0: DIR_Ptr = &GPIO_PORTA_DIR_REG; break;
            case 1: DIR_Ptr = &GPIO_PORTB_DIR_REG; break;
            case 2: DIR_Ptr = &GPIO_PORTC_DIR_REG; break;
            case 3: DIR_Ptr = &GPIO_PORTD_DIR_REG; break;
            case 4: DIR_Ptr = &GPIO_PORTE_DIR_REG; break;
            case 5: DIR_Ptr = &GPIO_PORTF_DIR_REG; break;
        }
        *DIR_Ptr |= (1u << Port_ConfigPtr->PinNum);
    }
    else
    {
        volatile uint32 * DIR_Ptr = NULL_PTR;
        switch (Port_ConfigPtr->PortNum)
        {
            case 0: DIR_Ptr = &GPIO_PORTA_DIR_REG; break;
            case 1: DIR_Ptr = &GPIO_PORTB_DIR_REG; break;
            case 2: DIR_Ptr = &GPIO_PORTC_DIR_REG; break;
            case 3: DIR_Ptr = &GPIO_PORTD_DIR_REG; break;
            case 4: DIR_Ptr = &GPIO_PORTE_DIR_REG; break;
            case 5: DIR_Ptr = &GPIO_PORTF_DIR_REG; break;
        }
        *DIR_Ptr &= ~(1u << Port_ConfigPtr->PinNum);
    }
}

/************************************************************************************
* Service Name: Port_GetVersionInfo
* Service ID[hex]: 0x03
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): versioninfo - Pointer to where to store the version information of this module.
* Return value: None
* Description: Function to get the version information of this module.
************************************************************************************/
#if (PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if input pointer is not Null pointer */
    if(NULL_PTR == versioninfo)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_GET_VERSION_INFO_SID, PORT_E_PARAM_POINTER);
        return;
    }
#endif /* (PORT_DEV_ERROR_DETECT == STD_ON) */

    /* Copy the vendor Id */
    versioninfo->vendorID = (uint16)PORT_VENDOR_ID;
    /* Copy the module Id */
    versioninfo->moduleID = (uint16)PORT_MODULE_ID;
    /* Copy Software Major Version */
    versioninfo->sw_major_version = (uint8)PORT_SW_MAJOR_VERSION;
    /* Copy Software Minor Version */
    versioninfo->sw_minor_version = (uint8)PORT_SW_MINOR_VERSION;
    /* Copy Software Patch Version */
    versioninfo->sw_patch_version = (uint8)PORT_SW_PATCH_VERSION;
}
#endif

/************************************************************************************
* Service Name: Port_SetPinMode
* Service ID[hex]: 0x04
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): PortNum - Port number, PinNum - Pin number, Mode - New Port Pin mode to be set on port pin.
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Set the port pin mode.
************************************************************************************/
#if (PORT_SET_PIN_MODE_API == STD_ON)
void Port_SetPinMode(uint8 PortNum, uint8 PinNum, Port_PinModeType Mode)
{
    boolean error = FALSE;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SET_PIN_MODE_SID, PORT_E_UNINIT);
        error = TRUE;
    }
#endif

    if (FALSE == error)
    {
        volatile uint32 * AFSEL_Ptr = NULL_PTR;
        volatile uint32 * PCTL_Ptr = NULL_PTR;
        volatile uint32 * DEN_Ptr = NULL_PTR;
        uint32 pin_mask = (1u << PinNum);

        /* Get registers */
        switch (PortNum)
        {
            case 0:
                AFSEL_Ptr = &GPIO_PORTA_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTA_PCTL_REG;
                DEN_Ptr = &GPIO_PORTA_DEN_REG;
                break;
            case 1:
                AFSEL_Ptr = &GPIO_PORTB_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTB_PCTL_REG;
                DEN_Ptr = &GPIO_PORTB_DEN_REG;
                break;
            case 2:
                AFSEL_Ptr = &GPIO_PORTC_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTC_PCTL_REG;
                DEN_Ptr = &GPIO_PORTC_DEN_REG;
                break;
            case 3:
                AFSEL_Ptr = &GPIO_PORTD_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTD_PCTL_REG;
                DEN_Ptr = &GPIO_PORTD_DEN_REG;
                break;
            case 4:
                AFSEL_Ptr = &GPIO_PORTE_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTE_PCTL_REG;
                DEN_Ptr = &GPIO_PORTE_DEN_REG;
                break;
            case 5:
                AFSEL_Ptr = &GPIO_PORTF_AFSEL_REG;
                PCTL_Ptr = &GPIO_PORTF_PCTL_REG;
                DEN_Ptr = &GPIO_PORTF_DEN_REG;
                break;
        }

        /* Set AFSEL */
        if (Mode == PORT_PIN_MODE_DIO)
        {
            *AFSEL_Ptr &= ~pin_mask;
            *DEN_Ptr |= pin_mask; /* Ensure digital for GPIO */
        }
        else
        {
            *AFSEL_Ptr |= pin_mask;
        }

        /* Set PCTL */
        *PCTL_Ptr = (*PCTL_Ptr & ~(0xFu << (PinNum * 4))) | ((uint32)Mode << (PinNum * 4));
    }
}
#endif
