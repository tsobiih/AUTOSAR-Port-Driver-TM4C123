 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.c
 *
 * Description: Source file for TM4C123GH6PM Microcontroller - Port Driver
 *              (AUTOSAR 4.0.3 - Specification of Port Driver)
 *
 * Author: Mohamed Safwat
 ******************************************************************************/

#include "Port.h"
#include "Port_Regs.h"

#if (PORT_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
/* AUTOSAR Version checking between Det and Port Modules */
#if ((DET_AR_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 || (DET_AR_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 || (DET_AR_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Det.h does not match the expected version"
#endif

#endif

/* Access a 32-bit GPIO register using the port base address and the register offset */
#define PORT_REG(BASE_PTR, OFFSET)   (*((volatile uint32 *)((BASE_PTR) + (OFFSET))))

/* Number of bits of each pin field (PMCx) inside the GPIOPCTL register */
#define PORT_PCTL_FIELD_WIDTH        (4U)
#define PORT_PCTL_FIELD_MASK         (0x0000000FUL)

/* Number of GPIO ports in TM4C123GH6PM (PORTA .. PORTF) */
#define PORT_NUMBER_OF_PORTS         (6U)

STATIC const Port_ConfigPin * Port_Pins = NULL_PTR;
STATIC uint8 Port_Status = PORT_NOT_INITIALIZED;

/*******************************************************************************
 *                      Private Functions Prototypes                           *
 *******************************************************************************/
STATIC volatile uint8 * Port_GetPortBase(uint8 PortNum);
STATIC boolean Port_IsJtagPin(uint8 PortNum, uint8 PinNum);
STATIC void Port_ApplyPinMode(volatile uint8 * PortBase, uint8 PinNum, Port_PinModeType Mode);
STATIC void Port_ApplyPinDirection(volatile uint8 * PortBase, const Port_ConfigPin * PinConfig,
                                   Port_PinDirectionType Direction);

/*******************************************************************************
 *                      Private Functions Definitions                          *
 *******************************************************************************/

/************************************************************************************
* Description: Return a pointer to the base address of the required GPIO port.
*              Returns NULL_PTR in case of an invalid port number.
************************************************************************************/
STATIC volatile uint8 * Port_GetPortBase(uint8 PortNum)
{
    volatile uint8 * PortBase = NULL_PTR;

    switch(PortNum)
    {
        case 0:  PortBase = (volatile uint8 *)GPIO_PORTA_BASE_ADDRESS;
                 break;
        case 1:  PortBase = (volatile uint8 *)GPIO_PORTB_BASE_ADDRESS;
                 break;
        case 2:  PortBase = (volatile uint8 *)GPIO_PORTC_BASE_ADDRESS;
                 break;
        case 3:  PortBase = (volatile uint8 *)GPIO_PORTD_BASE_ADDRESS;
                 break;
        case 4:  PortBase = (volatile uint8 *)GPIO_PORTE_BASE_ADDRESS;
                 break;
        case 5:  PortBase = (volatile uint8 *)GPIO_PORTF_BASE_ADDRESS;
                 break;
        default: PortBase = NULL_PTR;
                 break;
    }

    return PortBase;
}

/************************************************************************************
* Description: Check if the pin is one of the JTAG/SWD pins (PC0 .. PC3).
*              These pins are never modified by the driver to keep the debugger alive.
************************************************************************************/
STATIC boolean Port_IsJtagPin(uint8 PortNum, uint8 PinNum)
{
    boolean result = FALSE;

    if((2U == PortNum) && (PinNum <= 3U))
    {
        result = TRUE;
    }
    else
    {
        /* No Action Required */
    }

    return result;
}

/************************************************************************************
* Description: Configure the mode of one pin:
*              - DIO       : Analog off, Alternate function off, PCTL = 0, Digital on.
*              - ALT1..15  : Analog off, Alternate function on, PCTL = Mode, Digital on.
*              - ADC       : Digital off, Alternate function on, PCTL = 0, Analog on.
************************************************************************************/
STATIC void Port_ApplyPinMode(volatile uint8 * PortBase, uint8 PinNum, Port_PinModeType Mode)
{
    uint32 pctl_shift = (uint32)PinNum * PORT_PCTL_FIELD_WIDTH;

    /* Clear the PMCx field of this pin first */
    PORT_REG(PortBase, PORT_CTL_REG_OFFSET) &= ~(PORT_PCTL_FIELD_MASK << pctl_shift);

    if(PORT_PIN_MODE_DIO == Mode)
    {
        CLEAR_BIT(PORT_REG(PortBase, PORT_ANALOG_MODE_SEL_REG_OFFSET), PinNum); /* Disable analog functionality */
        CLEAR_BIT(PORT_REG(PortBase, PORT_ALT_FUNC_REG_OFFSET), PinNum);        /* Disable alternative function */
        SET_BIT(PORT_REG(PortBase, PORT_DIGITAL_ENABLE_REG_OFFSET), PinNum);    /* Enable digital I/O */
    }
    else if(PORT_PIN_MODE_ADC == Mode)
    {
        CLEAR_BIT(PORT_REG(PortBase, PORT_DIGITAL_ENABLE_REG_OFFSET), PinNum);  /* Disable digital I/O */
        SET_BIT(PORT_REG(PortBase, PORT_ALT_FUNC_REG_OFFSET), PinNum);          /* Enable alternative function */
        SET_BIT(PORT_REG(PortBase, PORT_ANALOG_MODE_SEL_REG_OFFSET), PinNum);   /* Enable analog functionality */
    }
    else /* PORT_PIN_MODE_ALT1 .. PORT_PIN_MODE_ALT15 */
    {
        CLEAR_BIT(PORT_REG(PortBase, PORT_ANALOG_MODE_SEL_REG_OFFSET), PinNum); /* Disable analog functionality */
        SET_BIT(PORT_REG(PortBase, PORT_ALT_FUNC_REG_OFFSET), PinNum);          /* Enable alternative function */
        PORT_REG(PortBase, PORT_CTL_REG_OFFSET) |= (((uint32)Mode & PORT_PCTL_FIELD_MASK) << pctl_shift);
        SET_BIT(PORT_REG(PortBase, PORT_DIGITAL_ENABLE_REG_OFFSET), PinNum);    /* Enable digital I/O */
    }
}

/************************************************************************************
* Description: Configure the direction of one pin.
*              - Output: set the DIR bit, internal resistors are disabled.
*              - Input : clear the DIR bit, then apply the configured internal resistor.
************************************************************************************/
STATIC void Port_ApplyPinDirection(volatile uint8 * PortBase, const Port_ConfigPin * PinConfig,
                                   Port_PinDirectionType Direction)
{
    uint8 PinNum = PinConfig->pin_num;

    if(PORT_PIN_OUT == Direction)
    {
        CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_UP_REG_OFFSET), PinNum);
        CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_DOWN_REG_OFFSET), PinNum);
        SET_BIT(PORT_REG(PortBase, PORT_DIR_REG_OFFSET), PinNum);   /* Configure the pin as output */
    }
    else
    {
        CLEAR_BIT(PORT_REG(PortBase, PORT_DIR_REG_OFFSET), PinNum); /* Configure the pin as input */

        if(PORT_RESISTOR_PULL_UP == PinConfig->resistor)
        {
            CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_DOWN_REG_OFFSET), PinNum);
            SET_BIT(PORT_REG(PortBase, PORT_PULL_UP_REG_OFFSET), PinNum);
        }
        else if(PORT_RESISTOR_PULL_DOWN == PinConfig->resistor)
        {
            CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_UP_REG_OFFSET), PinNum);
            SET_BIT(PORT_REG(PortBase, PORT_PULL_DOWN_REG_OFFSET), PinNum);
        }
        else
        {
            CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_UP_REG_OFFSET), PinNum);
            CLEAR_BIT(PORT_REG(PortBase, PORT_PULL_DOWN_REG_OFFSET), PinNum);
        }
    }
}

/*******************************************************************************
 *                      Public Functions Definitions                           *
 *******************************************************************************/

/************************************************************************************
* Service Name: Port_Init
* Service ID[hex]: 0x00
* Sync/Async: Synchronous
* Reentrancy: Non reentrant
* Parameters (in): ConfigPtr - Pointer to configuration set
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to Initialize ALL ports and port pins with the configuration
*              set pointed to by the parameter ConfigPtr:
*              - Enable the clock of the used ports.
*              - Unlock the locked pins (PD7 & PF0).
*              - Setup the mode, direction, internal resistor and initial level.
*              The JTAG/SWD pins (PC0 .. PC3) are skipped.
************************************************************************************/
void Port_Init(const Port_ConfigType * ConfigPtr)
{
    volatile uint8 * PortBase = NULL_PTR;
    const Port_ConfigPin * PinConfig = NULL_PTR;
    uint32 clock_mask = 0U;
    Port_PinType index = 0U;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* check if the input configuration pointer is not a NULL_PTR */
    if (NULL_PTR == ConfigPtr)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_INIT_SID,
                        PORT_E_PARAM_CONFIG);
    }
    else
#endif
    {
        /* Step 1: Enable the clock of all the ports used in the configuration and wait until they are ready */
        for(index = 0U; index < PORT_CONFIGURED_PINS; index++)
        {
            if(ConfigPtr->Pins[index].port_num < PORT_NUMBER_OF_PORTS)
            {
                clock_mask |= ((uint32)1U << ConfigPtr->Pins[index].port_num);
            }
            else
            {
                /* No Action Required */
            }
        }
        SYSCTL_RCGCGPIO_REG |= clock_mask;
        while((SYSCTL_PRGPIO_REG & clock_mask) != clock_mask)
        {
            /* Wait for the clock to start */
        }

        /* Step 2: Configure each pin */
        for(index = 0U; index < PORT_CONFIGURED_PINS; index++)
        {
            PinConfig = &ConfigPtr->Pins[index];
            PortBase  = Port_GetPortBase(PinConfig->port_num);

            if((NULL_PTR != PortBase) && (FALSE == Port_IsJtagPin(PinConfig->port_num, PinConfig->pin_num)))
            {
                /* PD7 and PF0 are locked, unlock them and allow changes using the commit register */
                if(((3U == PinConfig->port_num) && (7U == PinConfig->pin_num)) ||
                   ((5U == PinConfig->port_num) && (0U == PinConfig->pin_num)))
                {
                    PORT_REG(PortBase, PORT_LOCK_REG_OFFSET) = PORT_UNLOCK_VALUE;
                    SET_BIT(PORT_REG(PortBase, PORT_COMMIT_REG_OFFSET), PinConfig->pin_num);
                }
                else
                {
                    /* No need to unlock */
                }

                /* Setup the initial mode of the pin */
                Port_ApplyPinMode(PortBase, PinConfig->pin_num, PinConfig->initial_mode);

                /* Write the initial level before enabling the output to avoid glitches */
                if(PORT_PIN_OUT == PinConfig->direction)
                {
                    if(STD_HIGH == PinConfig->initial_value)
                    {
                        SET_BIT(PORT_REG(PortBase, PORT_DATA_REG_OFFSET), PinConfig->pin_num);
                    }
                    else
                    {
                        CLEAR_BIT(PORT_REG(PortBase, PORT_DATA_REG_OFFSET), PinConfig->pin_num);
                    }
                }
                else
                {
                    /* No Action Required */
                }

                /* Setup the direction and the internal resistor of the pin */
                Port_ApplyPinDirection(PortBase, PinConfig, PinConfig->direction);
            }
            else
            {
                /* Invalid port number or JTAG pin --> skip this pin */
            }
        }

        /*
         * Set the module state to initialized and point to the PB configuration structure using a global pointer.
         * This global pointer is global to be used by other functions to read the PB configuration structures
         */
        Port_Pins   = ConfigPtr->Pins; /* address of the first Pins structure --> Pins[0] */
        Port_Status = PORT_INITIALIZED;
    }
}

/************************************************************************************
* Service Name: Port_SetPinDirection
* Service ID[hex]: 0x01
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): Pin - Port Pin ID number
*                  Direction - Port Pin Direction
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to set the port pin direction during runtime.
************************************************************************************/
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction)
{
    volatile uint8 * PortBase = NULL_PTR;
    boolean error = FALSE;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_DIRECTION_SID, PORT_E_UNINIT);
        error = TRUE;
    }
    /* Check if the used pin is within the valid range */
    else if (PORT_CONFIGURED_PINS <= Pin)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_DIRECTION_SID, PORT_E_PARAM_PIN);
        error = TRUE;
    }
    /* Check if the pin direction is configured as changeable */
    else if (STD_OFF == Port_Pins[Pin].direction_changeable)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_DIRECTION_SID, PORT_E_DIRECTION_UNCHANGEABLE);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif

    /* In-case there are no errors */
    if(FALSE == error)
    {
        PortBase = Port_GetPortBase(Port_Pins[Pin].port_num);

        if((NULL_PTR != PortBase) && (FALSE == Port_IsJtagPin(Port_Pins[Pin].port_num, Port_Pins[Pin].pin_num)))
        {
            Port_ApplyPinDirection(PortBase, &Port_Pins[Pin], Direction);
        }
        else
        {
            /* No Action Required */
        }
    }
    else
    {
        /* No Action Required */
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
* Description: Function to refresh the direction of all configured ports to the
*              configured direction (excluding the pins configured as direction
*              changeable during runtime).
************************************************************************************/
void Port_RefreshPortDirection(void)
{
    volatile uint8 * PortBase = NULL_PTR;
    Port_PinType index = 0U;
    boolean error = FALSE;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_REFRESH_PORT_DIRECTION_SID, PORT_E_UNINIT);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif

    /* In-case there are no errors */
    if(FALSE == error)
    {
        for(index = 0U; index < PORT_CONFIGURED_PINS; index++)
        {
            PortBase = Port_GetPortBase(Port_Pins[index].port_num);

            if((NULL_PTR != PortBase) &&
               (STD_OFF == Port_Pins[index].direction_changeable) &&
               (FALSE == Port_IsJtagPin(Port_Pins[index].port_num, Port_Pins[index].pin_num)))
            {
                /* Refresh the direction bit only (the DIR register), without touching the pin level */
                if(PORT_PIN_OUT == Port_Pins[index].direction)
                {
                    SET_BIT(PORT_REG(PortBase, PORT_DIR_REG_OFFSET), Port_Pins[index].pin_num);
                }
                else
                {
                    CLEAR_BIT(PORT_REG(PortBase, PORT_DIR_REG_OFFSET), Port_Pins[index].pin_num);
                }
            }
            else
            {
                /* Direction changeable pin, JTAG pin or invalid port --> skip */
            }
        }
    }
    else
    {
        /* No Action Required */
    }
}

/************************************************************************************
* Service Name: Port_GetVersionInfo
* Service ID[hex]: 0x03
* Sync/Async: Synchronous
* Reentrancy: Non reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): versioninfo - Pointer to where to store the version information of this module.
* Return value: None
* Description: Function to get the version information of this module.
************************************************************************************/
#if (PORT_VERSION_INFO_API == STD_ON)
void Port_GetVersionInfo(Std_VersionInfoType * versioninfo)
{
#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if input pointer is not Null pointer */
    if(NULL_PTR == versioninfo)
    {
        /* Report to DET  */
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_GET_VERSION_INFO_SID, PORT_E_PARAM_POINTER);
    }
    else
#endif /* (PORT_DEV_ERROR_DETECT == STD_ON) */
    {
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
}
#endif

/************************************************************************************
* Service Name: Port_SetPinMode
* Service ID[hex]: 0x04
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): Pin - Port Pin ID number
*                  Mode - New Port Pin mode to be set on port pin
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to set the port pin mode during runtime.
************************************************************************************/
#if (PORT_SET_PIN_MODE_API == STD_ON)
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode)
{
    volatile uint8 * PortBase = NULL_PTR;
    boolean error = FALSE;

#if (PORT_DEV_ERROR_DETECT == STD_ON)
    /* Check if the Driver is initialized before using this function */
    if (PORT_NOT_INITIALIZED == Port_Status)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_MODE_SID, PORT_E_UNINIT);
        error = TRUE;
    }
    /* Check if the used pin is within the valid range */
    else if (PORT_CONFIGURED_PINS <= Pin)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_MODE_SID, PORT_E_PARAM_PIN);
        error = TRUE;
    }
    /* Check if the requested mode is valid */
    else if (PORT_PIN_MODE_MAX < Mode)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_MODE_SID, PORT_E_PARAM_INVALID_MODE);
        error = TRUE;
    }
    /* Check if the pin mode is configured as changeable */
    else if (STD_OFF == Port_Pins[Pin].mode_changeable)
    {
        Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID,
                        PORT_SET_PIN_MODE_SID, PORT_E_MODE_UNCHANGEABLE);
        error = TRUE;
    }
    else
    {
        /* No Action Required */
    }
#endif

    /* In-case there are no errors */
    if(FALSE == error)
    {
        PortBase = Port_GetPortBase(Port_Pins[Pin].port_num);

        if((NULL_PTR != PortBase) && (FALSE == Port_IsJtagPin(Port_Pins[Pin].port_num, Port_Pins[Pin].pin_num)))
        {
            Port_ApplyPinMode(PortBase, Port_Pins[Pin].pin_num, Mode);
        }
        else
        {
            /* No Action Required */
        }
    }
    else
    {
        /* No Action Required */
    }
}
#endif
