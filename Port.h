 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port.h
 *
 * Description: Header file for TM4C123GH6PM Microcontroller - Port Driver
 *              (AUTOSAR 4.0.3 - Specification of Port Driver)
 *
 * Author: Mohamed Safwat
 ******************************************************************************/

#ifndef PORT_H
#define PORT_H

/* Id for the company in the AUTOSAR
 * for example Mohamed Tarek's ID = 1000 :) */
#define PORT_VENDOR_ID    (1000U)

/* Port Module Id */
#define PORT_MODULE_ID    (124U)

/* Port Instance Id */
#define PORT_INSTANCE_ID  (0U)

/*
 * Module Version 1.0.0
 */
#define PORT_SW_MAJOR_VERSION           (1U)
#define PORT_SW_MINOR_VERSION           (0U)
#define PORT_SW_PATCH_VERSION           (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_AR_RELEASE_MAJOR_VERSION   (4U)
#define PORT_AR_RELEASE_MINOR_VERSION   (0U)
#define PORT_AR_RELEASE_PATCH_VERSION   (3U)

/*
 * Macros for Port Status
 */
#define PORT_INITIALIZED                (1U)
#define PORT_NOT_INITIALIZED            (0U)

/* Standard AUTOSAR types */
#include "Std_Types.h"

/* AUTOSAR checking between Std Types and Port Modules */
#if ((STD_TYPES_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 ||  (STD_TYPES_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 ||  (STD_TYPES_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Std_Types.h does not match the expected version"
#endif

/* Port Pre-Compile Configuration Header file */
#include "Port_Cfg.h"

/* AUTOSAR Version checking between Port_Cfg.h and Port.h files */
#if ((PORT_CFG_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 ||  (PORT_CFG_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 ||  (PORT_CFG_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of Port_Cfg.h does not match the expected version"
#endif

/* Software Version checking between Port_Cfg.h and Port.h files */
#if ((PORT_CFG_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION)\
 ||  (PORT_CFG_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION)\
 ||  (PORT_CFG_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION))
  #error "The SW version of Port_Cfg.h does not match the expected version"
#endif

/* Non AUTOSAR files */
#include "Common_Macros.h"

/******************************************************************************
 *                      API Service Id Macros                                 *
 ******************************************************************************/
/* Service ID for PORT Init */
#define PORT_INIT_SID                        (uint8)0x00

/* Service ID for PORT Set Pin Direction */
#define PORT_SET_PIN_DIRECTION_SID           (uint8)0x01

/* Service ID for PORT Refresh Port Direction */
#define PORT_REFRESH_PORT_DIRECTION_SID      (uint8)0x02

/* Service ID for PORT Get Version Info */
#define PORT_GET_VERSION_INFO_SID            (uint8)0x03

/* Service ID for PORT Set Pin Mode */
#define PORT_SET_PIN_MODE_SID                (uint8)0x04

/*******************************************************************************
 *                      DET Error Codes                                        *
 *******************************************************************************/
/* Invalid Port Pin ID requested */
#define PORT_E_PARAM_PIN                     (uint8)0x0A

/* Port Pin not configured as changeable */
#define PORT_E_DIRECTION_UNCHANGEABLE        (uint8)0x0B

/* API Port_Init service called with wrong parameter */
#define PORT_E_PARAM_CONFIG                  (uint8)0x0C

/* API Port_SetPinMode service called when mode is invalid */
#define PORT_E_PARAM_INVALID_MODE            (uint8)0x0D

/* API Port_SetPinMode service called when mode is unchangeable */
#define PORT_E_MODE_UNCHANGEABLE             (uint8)0x0E

/* API service called without module initialization */
#define PORT_E_UNINIT                        (uint8)0x0F

/* APIs called with a Null Pointer */
#define PORT_E_PARAM_POINTER                 (uint8)0x10

/*******************************************************************************
 *                              Module Data Types                              *
 *******************************************************************************/

/* Data type for the symbolic name of a port pin (index in the configuration array) */
typedef uint8 Port_PinType;

/* Possible directions of a port pin */
typedef enum
{
    PORT_PIN_IN,    /* Sets port pin as input  */
    PORT_PIN_OUT    /* Sets port pin as output */
} Port_PinDirectionType;

/* Different port pin modes (implementation specific, see the mode values below) */
typedef uint8 Port_PinModeType;

/* Internal resistor options for an input pin (TM4C123GH6PM specific) */
typedef enum
{
    PORT_RESISTOR_OFF,
    PORT_RESISTOR_PULL_UP,
    PORT_RESISTOR_PULL_DOWN
} Port_InternalResistorType;

/*
 * Port Pin Mode values (implementation specific).
 *  - PORT_PIN_MODE_DIO           : Normal digital GPIO, controlled by the Dio driver.
 *  - PORT_PIN_MODE_ALT1..ALT15   : Alternate digital function. The value is written
 *                                  directly in the pin's PMCx field of GPIOPCTL.
 *                                  Check the "GPIO Pins and Alternate Functions" table
 *                                  in the TM4C123GH6PM datasheet for the meaning of each
 *                                  value on each pin (e.g. ALT1 on PA0/PA1 = UART0).
 *  - PORT_PIN_MODE_ADC           : Analog function (ADC input / Analog comparator).
 */
#define PORT_PIN_MODE_DIO                    (Port_PinModeType)0U
#define PORT_PIN_MODE_ALT1                   (Port_PinModeType)1U
#define PORT_PIN_MODE_ALT2                   (Port_PinModeType)2U
#define PORT_PIN_MODE_ALT3                   (Port_PinModeType)3U
#define PORT_PIN_MODE_ALT4                   (Port_PinModeType)4U
#define PORT_PIN_MODE_ALT5                   (Port_PinModeType)5U
#define PORT_PIN_MODE_ALT6                   (Port_PinModeType)6U
#define PORT_PIN_MODE_ALT7                   (Port_PinModeType)7U
#define PORT_PIN_MODE_ALT8                   (Port_PinModeType)8U
#define PORT_PIN_MODE_ALT9                   (Port_PinModeType)9U
#define PORT_PIN_MODE_ALT10                  (Port_PinModeType)10U
#define PORT_PIN_MODE_ALT11                  (Port_PinModeType)11U
#define PORT_PIN_MODE_ALT12                  (Port_PinModeType)12U
#define PORT_PIN_MODE_ALT13                  (Port_PinModeType)13U
#define PORT_PIN_MODE_ALT14                  (Port_PinModeType)14U
#define PORT_PIN_MODE_ALT15                  (Port_PinModeType)15U
#define PORT_PIN_MODE_ADC                    (Port_PinModeType)16U

/* Highest valid mode value, used for the PORT_E_PARAM_INVALID_MODE check */
#define PORT_PIN_MODE_MAX                    PORT_PIN_MODE_ADC

/* Description: Structure to configure each individual PIN:
 *  1. the PORT Which the pin belongs to. 0, 1, 2, 3, 4 or 5 (PORTA .. PORTF)
 *  2. the number of the pin in the PORT.
 *  3. the direction of pin --> INPUT or OUTPUT
 *  4. the internal resistor --> Disable, Pull up or Pull down (input pins only)
 *  5. the initial level of the pin --> STD_HIGH or STD_LOW (output pins only)
 *  6. the initial mode of the pin --> DIO, ALT1..ALT15 or ADC
 *  7. is the pin direction changeable during runtime --> STD_ON / STD_OFF
 *  8. is the pin mode changeable during runtime      --> STD_ON / STD_OFF
 */
typedef struct
{
    uint8                     port_num;
    uint8                     pin_num;
    Port_PinDirectionType     direction;
    Port_InternalResistorType resistor;
    uint8                     initial_value;
    Port_PinModeType          initial_mode;
    uint8                     direction_changeable;
    uint8                     mode_changeable;
} Port_ConfigPin;

/* Data Structure required for initializing the Port Driver */
typedef struct Port_ConfigType
{
    Port_ConfigPin Pins[PORT_CONFIGURED_PINS];
} Port_ConfigType;

/*******************************************************************************
 *                      Function Prototypes                                    *
 *******************************************************************************/

/* Function for PORT Initialization API */
void Port_Init(const Port_ConfigType * ConfigPtr);

#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
/* Function for PORT Set Pin Direction API */
void Port_SetPinDirection(Port_PinType Pin, Port_PinDirectionType Direction);
#endif

/* Function for PORT Refresh Port Direction API */
void Port_RefreshPortDirection(void);

#if (PORT_VERSION_INFO_API == STD_ON)
/* Function for PORT Get Version Info API */
void Port_GetVersionInfo(Std_VersionInfoType * versioninfo);
#endif

#if (PORT_SET_PIN_MODE_API == STD_ON)
/* Function for PORT Set Pin Mode API */
void Port_SetPinMode(Port_PinType Pin, Port_PinModeType Mode);
#endif

/*******************************************************************************
 *                       External Variables                                    *
 *******************************************************************************/

/* Extern PB structures to be used by Port and other modules */
extern const Port_ConfigType Port_Configuration;

#endif /* PORT_H */
