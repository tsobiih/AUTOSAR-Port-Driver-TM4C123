 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port_PBcfg.c
 *
 * Description: Post Build Configuration Source file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Mohamed Safwat
 ******************************************************************************/

#include "Port.h"

/*
 * Module Version 1.0.0
 */
#define PORT_PBCFG_SW_MAJOR_VERSION              (1U)
#define PORT_PBCFG_SW_MINOR_VERSION              (0U)
#define PORT_PBCFG_SW_PATCH_VERSION              (0U)

/*
 * AUTOSAR Version 4.0.3
 */
#define PORT_PBCFG_AR_RELEASE_MAJOR_VERSION     (4U)
#define PORT_PBCFG_AR_RELEASE_MINOR_VERSION     (0U)
#define PORT_PBCFG_AR_RELEASE_PATCH_VERSION     (3U)

/* AUTOSAR Version checking between Port_PBcfg.c and Port.h files */
#if ((PORT_PBCFG_AR_RELEASE_MAJOR_VERSION != PORT_AR_RELEASE_MAJOR_VERSION)\
 ||  (PORT_PBCFG_AR_RELEASE_MINOR_VERSION != PORT_AR_RELEASE_MINOR_VERSION)\
 ||  (PORT_PBCFG_AR_RELEASE_PATCH_VERSION != PORT_AR_RELEASE_PATCH_VERSION))
  #error "The AR version of PBcfg.c does not match the expected version"
#endif

/* Software Version checking between Port_PBcfg.c and Port.h files */
#if ((PORT_PBCFG_SW_MAJOR_VERSION != PORT_SW_MAJOR_VERSION)\
 ||  (PORT_PBCFG_SW_MINOR_VERSION != PORT_SW_MINOR_VERSION)\
 ||  (PORT_PBCFG_SW_PATCH_VERSION != PORT_SW_PATCH_VERSION))
  #error "The SW version of PBcfg.c does not match the expected version"
#endif

/*
 * PB structure used with Port_Init API.
 * One entry per pin, the entry index is the Port_PinType (PortConf_Pxn_PIN_ID_INDEX).
 *
 * Columns: Port, Pin, Direction, Internal Resistor, Initial Level, Initial Mode,
 *          Direction Changeable, Mode Changeable
 *
 * Notes:
 *  - PC0..PC3 are the JTAG/SWD pins. They are kept on their reset configuration and
 *    Port_Init never writes to them, otherwise the debugger connection is lost.
 *  - PD7 and PF0 are locked pins (NMI), Port_Init unlocks them using GPIOLOCK/GPIOCR.
 *  - The application pins (LEDs & Switches) are configured as unchangeable during runtime.
 */
const Port_ConfigType Port_Configuration = {
    {
        { PORT_PORTA_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  0: PA0 - Not used */
        { PORT_PORTA_ID, PORT_PIN1, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  1: PA1 - Not used */
        { PORT_PORTA_ID, PORT_PIN2, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  2: PA2 - Not used */
        { PORT_PORTA_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  3: PA3 - Not used */
        { PORT_PORTA_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  4: PA4 - Not used */
        { PORT_PORTA_ID, PORT_PIN5, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  5: PA5 - Not used */
        { PORT_PORTA_ID, PORT_PIN6, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  6: PA6 - Not used */
        { PORT_PORTA_ID, PORT_PIN7, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  7: PA7 - Not used */
        { PORT_PORTB_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  8: PB0 - Not used */
        { PORT_PORTB_ID, PORT_PIN1, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /*  9: PB1 - Not used */
        { PORT_PORTB_ID, PORT_PIN2, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 10: PB2 - Not used */
        { PORT_PORTB_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 11: PB3 - Not used */
        { PORT_PORTB_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 12: PB4 - Not used */
        { PORT_PORTB_ID, PORT_PIN5, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 13: PB5 - Not used */
        { PORT_PORTB_ID, PORT_PIN6, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 14: PB6 - Not used */
        { PORT_PORTB_ID, PORT_PIN7, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 15: PB7 - Not used */
        { PORT_PORTC_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_ALT1, STD_OFF, STD_OFF }, /* 16: PC0 - JTAG/SWD - never touched by Port_Init */
        { PORT_PORTC_ID, PORT_PIN1, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_ALT1, STD_OFF, STD_OFF }, /* 17: PC1 - JTAG/SWD - never touched by Port_Init */
        { PORT_PORTC_ID, PORT_PIN2, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_ALT1, STD_OFF, STD_OFF }, /* 18: PC2 - JTAG/SWD - never touched by Port_Init */
        { PORT_PORTC_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_ALT1, STD_OFF, STD_OFF }, /* 19: PC3 - JTAG/SWD - never touched by Port_Init */
        { PORT_PORTC_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 20: PC4 - Not used */
        { PORT_PORTC_ID, PORT_PIN5, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 21: PC5 - Not used */
        { PORT_PORTC_ID, PORT_PIN6, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 22: PC6 - Not used */
        { PORT_PORTC_ID, PORT_PIN7, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 23: PC7 - Not used */
        { PORT_PORTD_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 24: PD0 - Not used */
        { PORT_PORTD_ID, PORT_PIN1, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 25: PD1 - Not used */
        { PORT_PORTD_ID, PORT_PIN2, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 26: PD2 - Not used */
        { PORT_PORTD_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 27: PD3 - Not used */
        { PORT_PORTD_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 28: PD4 - Not used */
        { PORT_PORTD_ID, PORT_PIN5, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 29: PD5 - Not used */
        { PORT_PORTD_ID, PORT_PIN6, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 30: PD6 - Not used */
        { PORT_PORTD_ID, PORT_PIN7, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 31: PD7 - Not used */
        { PORT_PORTE_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 32: PE0 - Not used */
        { PORT_PORTE_ID, PORT_PIN1, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 33: PE1 - Not used */
        { PORT_PORTE_ID, PORT_PIN2, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 34: PE2 - Not used */
        { PORT_PORTE_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 35: PE3 - Not used */
        { PORT_PORTE_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 36: PE4 - Not used */
        { PORT_PORTE_ID, PORT_PIN5, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 37: PE5 - Not used */
        { PORT_PORTF_ID, PORT_PIN0, PORT_PIN_IN , PORT_RESISTOR_PULL_UP  , STD_LOW , PORT_PIN_MODE_DIO , STD_OFF, STD_OFF }, /* 38: PF0 - SW2 */
        { PORT_PORTF_ID, PORT_PIN1, PORT_PIN_OUT, PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_OFF, STD_OFF }, /* 39: PF1 - LED1 (Red) */
        { PORT_PORTF_ID, PORT_PIN2, PORT_PIN_OUT, PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_OFF, STD_OFF }, /* 40: PF2 - LED2 (Blue) */
        { PORT_PORTF_ID, PORT_PIN3, PORT_PIN_IN , PORT_RESISTOR_OFF      , STD_LOW , PORT_PIN_MODE_DIO , STD_ON , STD_ON  }, /* 41: PF3 - Green LED (not used by the application) */
        { PORT_PORTF_ID, PORT_PIN4, PORT_PIN_IN , PORT_RESISTOR_PULL_UP  , STD_LOW , PORT_PIN_MODE_DIO , STD_OFF, STD_OFF }  /* 42: PF4 - SW1 */
    }
};
