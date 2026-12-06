 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port_Cfg.h
 *
 * Description: Pre-Compile Configuration Header file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Mohamed Safwat
 ******************************************************************************/

#ifndef PORT_CFG_H
#define PORT_CFG_H

/*
 * Module Version 1.0.0
 */
#define PORT_CFG_SW_MAJOR_VERSION              (1U)
#define PORT_CFG_SW_MINOR_VERSION              (0U)
#define PORT_CFG_SW_PATCH_VERSION              (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_CFG_AR_RELEASE_MAJOR_VERSION     (4U)
#define PORT_CFG_AR_RELEASE_MINOR_VERSION     (0U)
#define PORT_CFG_AR_RELEASE_PATCH_VERSION     (3U)

/* Pre-compile option for Development Error Detect */
#define PORT_DEV_ERROR_DETECT                (STD_ON)

/* Pre-compile option for presence of Port_SetPinDirection API */
#define PORT_SET_PIN_DIRECTION_API           (STD_ON)

/* Pre-compile option for presence of Port_SetPinMode API */
#define PORT_SET_PIN_MODE_API                (STD_ON)

/* Pre-compile option for Version Info API */
#define PORT_VERSION_INFO_API                (STD_ON)

/* Number of the configured Port Pins (all GPIO pins of TM4C123GH6PM) */
#define PORT_CONFIGURED_PINS                 (43U)

/* Port IDs (same numbering used by the Dio driver) */
#define PORT_PORTA_ID                        (uint8)0U
#define PORT_PORTB_ID                        (uint8)1U
#define PORT_PORTC_ID                        (uint8)2U
#define PORT_PORTD_ID                        (uint8)3U
#define PORT_PORTE_ID                        (uint8)4U
#define PORT_PORTF_ID                        (uint8)5U

/* Pin numbers inside each port */
#define PORT_PIN0                            (uint8)0U
#define PORT_PIN1                            (uint8)1U
#define PORT_PIN2                            (uint8)2U
#define PORT_PIN3                            (uint8)3U
#define PORT_PIN4                            (uint8)4U
#define PORT_PIN5                            (uint8)5U
#define PORT_PIN6                            (uint8)6U
#define PORT_PIN7                            (uint8)7U

/* Pin Index (Port_PinType) in the array of structures in Port_PBcfg.c */
#define PortConf_PA0_PIN_ID_INDEX            (Port_PinType)0
#define PortConf_PA1_PIN_ID_INDEX            (Port_PinType)1
#define PortConf_PA2_PIN_ID_INDEX            (Port_PinType)2
#define PortConf_PA3_PIN_ID_INDEX            (Port_PinType)3
#define PortConf_PA4_PIN_ID_INDEX            (Port_PinType)4
#define PortConf_PA5_PIN_ID_INDEX            (Port_PinType)5
#define PortConf_PA6_PIN_ID_INDEX            (Port_PinType)6
#define PortConf_PA7_PIN_ID_INDEX            (Port_PinType)7
#define PortConf_PB0_PIN_ID_INDEX            (Port_PinType)8
#define PortConf_PB1_PIN_ID_INDEX            (Port_PinType)9
#define PortConf_PB2_PIN_ID_INDEX            (Port_PinType)10
#define PortConf_PB3_PIN_ID_INDEX            (Port_PinType)11
#define PortConf_PB4_PIN_ID_INDEX            (Port_PinType)12
#define PortConf_PB5_PIN_ID_INDEX            (Port_PinType)13
#define PortConf_PB6_PIN_ID_INDEX            (Port_PinType)14
#define PortConf_PB7_PIN_ID_INDEX            (Port_PinType)15
#define PortConf_PC0_PIN_ID_INDEX            (Port_PinType)16
#define PortConf_PC1_PIN_ID_INDEX            (Port_PinType)17
#define PortConf_PC2_PIN_ID_INDEX            (Port_PinType)18
#define PortConf_PC3_PIN_ID_INDEX            (Port_PinType)19
#define PortConf_PC4_PIN_ID_INDEX            (Port_PinType)20
#define PortConf_PC5_PIN_ID_INDEX            (Port_PinType)21
#define PortConf_PC6_PIN_ID_INDEX            (Port_PinType)22
#define PortConf_PC7_PIN_ID_INDEX            (Port_PinType)23
#define PortConf_PD0_PIN_ID_INDEX            (Port_PinType)24
#define PortConf_PD1_PIN_ID_INDEX            (Port_PinType)25
#define PortConf_PD2_PIN_ID_INDEX            (Port_PinType)26
#define PortConf_PD3_PIN_ID_INDEX            (Port_PinType)27
#define PortConf_PD4_PIN_ID_INDEX            (Port_PinType)28
#define PortConf_PD5_PIN_ID_INDEX            (Port_PinType)29
#define PortConf_PD6_PIN_ID_INDEX            (Port_PinType)30
#define PortConf_PD7_PIN_ID_INDEX            (Port_PinType)31
#define PortConf_PE0_PIN_ID_INDEX            (Port_PinType)32
#define PortConf_PE1_PIN_ID_INDEX            (Port_PinType)33
#define PortConf_PE2_PIN_ID_INDEX            (Port_PinType)34
#define PortConf_PE3_PIN_ID_INDEX            (Port_PinType)35
#define PortConf_PE4_PIN_ID_INDEX            (Port_PinType)36
#define PortConf_PE5_PIN_ID_INDEX            (Port_PinType)37
#define PortConf_PF0_PIN_ID_INDEX            (Port_PinType)38
#define PortConf_PF1_PIN_ID_INDEX            (Port_PinType)39
#define PortConf_PF2_PIN_ID_INDEX            (Port_PinType)40
#define PortConf_PF3_PIN_ID_INDEX            (Port_PinType)41
#define PortConf_PF4_PIN_ID_INDEX            (Port_PinType)42

/* Symbolic names for the pins used by the application (LaunchPad LEDs & Switches) */
#define PortConf_LED1_PIN_ID_INDEX           PortConf_PF1_PIN_ID_INDEX   /* Red LED   */
#define PortConf_LED2_PIN_ID_INDEX           PortConf_PF2_PIN_ID_INDEX   /* Blue LED  */
#define PortConf_SW1_PIN_ID_INDEX            PortConf_PF4_PIN_ID_INDEX   /* SW1       */
#define PortConf_SW2_PIN_ID_INDEX            PortConf_PF0_PIN_ID_INDEX   /* SW2       */

#endif /* PORT_CFG_H */
