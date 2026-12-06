 /******************************************************************************
 *
 * Module: ModuleTest
 *
 * File Name: Dio_ModuleTest.c
 *
 * Description: Source file for the Port and Dio Test Cases.
 *
 * Author: Mohamed Tarek
 ******************************************************************************/
#include <assert.h>
#include "Port.h"
#include "Dio.h"
#include "Det.h"
#include "tm4c123gh6pm_registers.h"

#define DIO_INVALIDE_CHANNEL_NUM 50
#define PORT_INVALID_PIN_NUM     (Port_PinType)50
#define PORT_INVALID_MODE_NUM    (Port_PinModeType)50

boolean Det_TestLastReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId) 
{
    boolean result = (Det_ModuleId == ModuleId) && (Det_InstanceId == InstanceId) && 
                     (Det_ApiId == ApiId) && (Det_ErrorId == ErrorId);
    Det_ModuleId = 0;
    Det_InstanceId = 0;
    Det_ApiId = 0;
    Det_ErrorId = 0;
    
    return result;
}

/************************************************************************************
* Test ID :TestCase1
* Description: Test for Write, Read and Flip Channel API's report a DIO_E_UNINIT DET 
*              error in case the Dio_Init is not called yet.
* Pre-requisits: Dio Module is not initialized before Run this test case.
* Test Procedure : 1. Call Dio_WriteChannel DET error DIO_E_UNINIT should be reported.
*                  2. Call Dio_ReadChannel DET error DIO_E_UNINIT should be reported.
*                  3. Call Dio_FlipChannel DET error DIO_E_UNINIT should be reported.
*************************************************************************************/
void TestCase1(void)
{
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX,STD_HIGH);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_WRITE_CHANNEL_SID,DIO_E_UNINIT));
    
    Dio_ReadChannel(DioConf_SW1_CHANNEL_ID_INDEX);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_READ_CHANNEL_SID,DIO_E_UNINIT));
    
#if (DIO_FLIP_CHANNEL_API == STD_ON)   
    Dio_FlipChannel(DioConf_LED1_CHANNEL_ID_INDEX);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_FLIP_CHANNEL_SID,DIO_E_UNINIT));
#endif    
}

/************************************************************************************
* Test ID :TestCase2
* Description: Test for Dio_Init and Dio_GetVersionInfo API's report the correct DET 
*              error in case the API called with NULL pointer.
* Pre-requisits: No Need
* Test Procedure : 1. Call Dio_Init DET error DIO_E_PARAM_CONFIG should be reported.
*                  2. Call Dio_GetVersionInfo DET error DIO_E_PARAM_POINTER should be reported.
*************************************************************************************/
void TestCase2(void)
{
    Dio_Init(NULL_PTR);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_INIT_SID,DIO_E_PARAM_CONFIG));
    
#if (DIO_VERSION_INFO_API == STD_ON)
    Dio_GetVersionInfo(NULL_PTR);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_GET_VERSION_INFO_SID,DIO_E_PARAM_POINTER));
#endif    
}

/************************************************************************************
* Test ID :TestCase3
* Description: Test for Write, Read and Flip Channel API's report a 
*              DIO_E_PARAM_INVALID_CHANNEL_ID DET error in case invalid Channel ID.
* Pre-requisits: Dio Module is initialized before Run this test case.
* Test Procedure : 1. Call Dio_WriteChannel DET error DIO_E_PARAM_INVALID_CHANNEL_ID 
*                     should be reported.
*                  2. Call Dio_ReadChannel DET error DIO_E_PARAM_INVALID_CHANNEL_ID 
*                     should be reported.
*                  3. Call Dio_FlipChannel DET error DIO_E_PARAM_INVALID_CHANNEL_ID 
*                     should be reported.
*************************************************************************************/
void TestCase3(void)
{
    Dio_WriteChannel(DIO_INVALIDE_CHANNEL_NUM,STD_HIGH);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_WRITE_CHANNEL_SID,DIO_E_PARAM_INVALID_CHANNEL_ID));
    
    Dio_ReadChannel(DIO_INVALIDE_CHANNEL_NUM);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_READ_CHANNEL_SID,DIO_E_PARAM_INVALID_CHANNEL_ID));
    
#if (DIO_FLIP_CHANNEL_API == STD_ON)
    Dio_FlipChannel(DIO_INVALIDE_CHANNEL_NUM);
    assert(Det_TestLastReportError(DIO_MODULE_ID,DIO_INSTANCE_ID,DIO_FLIP_CHANNEL_SID,DIO_E_PARAM_INVALID_CHANNEL_ID));
#endif    
}

/************************************************************************************
* Test ID :TestCase4
* Description: Test for GetVersionInfo API functionality.
* Pre-requisits: No Need
* Test Procedure : Call Dio_GetVersionInfo and get the required information.
*************************************************************************************/
#if (DIO_VERSION_INFO_API == STD_ON)
void TestCase4(void)
{
    Std_VersionInfoType Version_Info;
    Dio_GetVersionInfo(&Version_Info);
    assert(Version_Info.vendorID == DIO_VENDOR_ID);
    assert(Version_Info.moduleID == DIO_MODULE_ID);
    assert(Version_Info.sw_major_version == DIO_SW_MAJOR_VERSION);
    assert(Version_Info.sw_minor_version == DIO_SW_MINOR_VERSION);
    assert(Version_Info.sw_patch_version == DIO_SW_PATCH_VERSION);
}
#endif  
/************************************************************************************
* Test ID :TestCase5
* Description: Test for Write and Read Channel API's functionality.
* Pre-requisits: Dio Module is initialized before Run this test case.
* Test Procedure : 1. Press SW1(PF4) then the Red led(PF1) shall be turned on.
*                  2. Press SW2(PF0) then the Red led(PF1) shall be turned off.
*************************************************************************************/
void TestCase5(void)
{
    uint8 SW1_Value = STD_HIGH;
    uint8 SW2_Value = STD_HIGH;

    /* Wait until the SW1 is pressed */
    while(SW1_Value != STD_LOW)
    {
        SW1_Value = Dio_ReadChannel(DioConf_SW1_CHANNEL_ID_INDEX);
    }

    /* Turn on the Red Led */
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX,STD_HIGH);

    /* Wait until the SW2 is pressed */
    while(SW2_Value != STD_LOW)
    {
        SW2_Value = Dio_ReadChannel(DioConf_SW2_CHANNEL_ID_INDEX);
    }

    /* Turn off the Red Led */
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX,STD_LOW);
}

/************************************************************************************
* Test ID :TestCase6
* Description: Test for Flip and Read Channel API's functionality.
* Pre-requisits: Dio Module is initialized before Run this test case.
* Test Procedure : 1. Press SW1(PF4) then the blue led(PF2) shall be flipped (OFF --> ON).
*                  2. Press SW2(PF0) then the blue led(PF2) shall be flipped (ON --> OFF).
*************************************************************************************/
#if (DIO_FLIP_CHANNEL_API == STD_ON)
void TestCase6(void)
{
    uint8 SW1_Value = STD_HIGH;
    uint8 SW2_Value = STD_HIGH;

    /* Wait until SW1 is pressed */
    while(SW1_Value != STD_LOW)
    {
        SW1_Value = Dio_ReadChannel(DioConf_SW1_CHANNEL_ID_INDEX);
    }
    
    /* Flip the Blue Led */
    Dio_FlipChannel(DioConf_LED2_CHANNEL_ID_INDEX);
    
    /* Wait until SW2 button is pressed */
    while(SW2_Value != STD_LOW)
    {
        SW2_Value = Dio_ReadChannel(DioConf_SW2_CHANNEL_ID_INDEX);
    }
    
    /* Flip the Blue Led */
    Dio_FlipChannel(DioConf_LED2_CHANNEL_ID_INDEX);   
}
#endif

/************************************************************************************
*                               Port Driver Test Cases                              *
*************************************************************************************/

/************************************************************************************
* Test ID :Port_TestCase1
* Description: Test for SetPinDirection, SetPinMode and RefreshPortDirection API's
*              report a PORT_E_UNINIT DET error in case the Port_Init is not called yet.
* Pre-requisits: Port Module is not initialized before Run this test case.
* Test Procedure : 1. Call Port_SetPinDirection DET error PORT_E_UNINIT should be reported.
*                  2. Call Port_SetPinMode DET error PORT_E_UNINIT should be reported.
*                  3. Call Port_RefreshPortDirection DET error PORT_E_UNINIT should be reported.
*************************************************************************************/
void Port_TestCase1(void)
{
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    Port_SetPinDirection(PortConf_LED1_PIN_ID_INDEX,PORT_PIN_OUT);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_DIRECTION_SID,PORT_E_UNINIT));
#endif

#if (PORT_SET_PIN_MODE_API == STD_ON)
    Port_SetPinMode(PortConf_LED1_PIN_ID_INDEX,PORT_PIN_MODE_DIO);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_MODE_SID,PORT_E_UNINIT));
#endif

    Port_RefreshPortDirection();
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_REFRESH_PORT_DIRECTION_SID,PORT_E_UNINIT));
}

/************************************************************************************
* Test ID :Port_TestCase2
* Description: Test for Port_Init and Port_GetVersionInfo API's report the correct DET
*              error in case the API called with NULL pointer.
* Pre-requisits: No Need
* Test Procedure : 1. Call Port_Init DET error PORT_E_PARAM_CONFIG should be reported.
*                  2. Call Port_GetVersionInfo DET error PORT_E_PARAM_POINTER should be reported.
*************************************************************************************/
void Port_TestCase2(void)
{
    Port_Init(NULL_PTR);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_INIT_SID,PORT_E_PARAM_CONFIG));

#if (PORT_VERSION_INFO_API == STD_ON)
    Port_GetVersionInfo(NULL_PTR);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_GET_VERSION_INFO_SID,PORT_E_PARAM_POINTER));
#endif
}

/************************************************************************************
* Test ID :Port_TestCase3
* Description: Test for SetPinDirection and SetPinMode API's report a PORT_E_PARAM_PIN
*              DET error in case of invalid Pin ID.
* Pre-requisits: Port Module is initialized before Run this test case.
* Test Procedure : 1. Call Port_SetPinDirection DET error PORT_E_PARAM_PIN should be reported.
*                  2. Call Port_SetPinMode DET error PORT_E_PARAM_PIN should be reported.
*************************************************************************************/
void Port_TestCase3(void)
{
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    Port_SetPinDirection(PORT_INVALID_PIN_NUM,PORT_PIN_OUT);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_DIRECTION_SID,PORT_E_PARAM_PIN));
#endif

#if (PORT_SET_PIN_MODE_API == STD_ON)
    Port_SetPinMode(PORT_INVALID_PIN_NUM,PORT_PIN_MODE_DIO);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_MODE_SID,PORT_E_PARAM_PIN));
#endif
}

/************************************************************************************
* Test ID :Port_TestCase4
* Description: Test for the unchangeable pins and the invalid mode DET errors.
* Pre-requisits: Port Module is initialized before Run this test case.
* Test Procedure : 1. Call Port_SetPinDirection on LED1 (direction unchangeable)
*                     DET error PORT_E_DIRECTION_UNCHANGEABLE should be reported.
*                  2. Call Port_SetPinMode on LED1 (mode unchangeable)
*                     DET error PORT_E_MODE_UNCHANGEABLE should be reported.
*                  3. Call Port_SetPinMode with invalid mode
*                     DET error PORT_E_PARAM_INVALID_MODE should be reported.
*************************************************************************************/
void Port_TestCase4(void)
{
#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    Port_SetPinDirection(PortConf_LED1_PIN_ID_INDEX,PORT_PIN_IN);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_DIRECTION_SID,PORT_E_DIRECTION_UNCHANGEABLE));
#endif

#if (PORT_SET_PIN_MODE_API == STD_ON)
    Port_SetPinMode(PortConf_LED1_PIN_ID_INDEX,PORT_PIN_MODE_ALT1);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_MODE_SID,PORT_E_MODE_UNCHANGEABLE));

    Port_SetPinMode(PortConf_PF3_PIN_ID_INDEX,PORT_INVALID_MODE_NUM);
    assert(Det_TestLastReportError(PORT_MODULE_ID,PORT_INSTANCE_ID,PORT_SET_PIN_MODE_SID,PORT_E_PARAM_INVALID_MODE));
#endif
}

/************************************************************************************
* Test ID :Port_TestCase5
* Description: Test for Port_GetVersionInfo API functionality.
* Pre-requisits: No Need
* Test Procedure : Call Port_GetVersionInfo and check the returned information.
*************************************************************************************/
#if (PORT_VERSION_INFO_API == STD_ON)
void Port_TestCase5(void)
{
    Std_VersionInfoType Version_Info;
    Port_GetVersionInfo(&Version_Info);
    assert(Version_Info.vendorID == PORT_VENDOR_ID);
    assert(Version_Info.moduleID == PORT_MODULE_ID);
    assert(Version_Info.sw_major_version == PORT_SW_MAJOR_VERSION);
    assert(Version_Info.sw_minor_version == PORT_SW_MINOR_VERSION);
    assert(Version_Info.sw_patch_version == PORT_SW_PATCH_VERSION);
}
#endif

/************************************************************************************
* Test ID :Port_TestCase6
* Description: Test for Port_Init, Port_SetPinDirection and Port_RefreshPortDirection
*              functionality using the registers values.
* Pre-requisits: Port Module is initialized before Run this test case.
* Test Procedure : 1. Check LED1 & LED2 (PF1, PF2) are digital outputs and SW1 & SW2
*                     (PF4, PF0) are digital inputs with pull-up.
*                  2. Change PF3 (direction changeable) to output then refresh the
*                     directions: PF3 shall stay output and no DET error is reported.
*                  3. Return PF3 to input.
*************************************************************************************/
void Port_TestCase6(void)
{
    /* Port_Init configuration */
    assert((GPIO_PORTF_DIR_REG & 0x17) == 0x06);   /* PF1, PF2 output - PF0, PF4 input */
    assert((GPIO_PORTF_PUR_REG & 0x11) == 0x11);   /* Pull-up on PF0 and PF4 */
    assert((GPIO_PORTF_DEN_REG & 0x17) == 0x17);   /* Digital enable on PF0, PF1, PF2 and PF4 */
    assert((GPIO_PORTF_AFSEL_REG & 0x17) == 0x00); /* No alternative function */

#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
    Port_SetPinDirection(PortConf_PF3_PIN_ID_INDEX,PORT_PIN_OUT);
    assert(GPIO_PORTF_DIR_REG & (1<<3));

    Port_RefreshPortDirection();
    assert(Det_TestLastReportError(0,0,0,0));      /* No DET error */
    assert(GPIO_PORTF_DIR_REG & (1<<3));           /* Changeable pin is not refreshed */
    assert((GPIO_PORTF_DIR_REG & 0x17) == 0x06);   /* Unchangeable pins kept their configured direction */

    Port_SetPinDirection(PortConf_PF3_PIN_ID_INDEX,PORT_PIN_IN);
    assert(!(GPIO_PORTF_DIR_REG & (1<<3)));
#endif
}

int main(void)
{
    /* Run the Port Test Cases that need the Port Driver to be not initialized */
    Port_TestCase1();
    Port_TestCase2();

    /* Initialize all the MCU pins using the Port Driver (replaces the old GPIO_Pins_Init function) */
    Port_Init(&Port_Configuration);

    /* Run the rest of the Port Test Cases */
    Port_TestCase3();
    Port_TestCase4();
#if (PORT_VERSION_INFO_API == STD_ON)
    Port_TestCase5();
#endif
    Port_TestCase6();

    /* Run the First Test Case */
    TestCase1();

    /* Initialize the Dio Driver */
    Dio_Init(&Dio_Configuration);
    
    /* Run the Second Test Case */
    TestCase2();
    
    /* Run the Third Test Case */
    TestCase3();
    
#if (DIO_VERSION_INFO_API == STD_ON)
    /* Run the Forth Test Case */
    TestCase4();
#endif

    /* Run the Fifth Test Case */
    TestCase5();
    
#if (DIO_FLIP_CHANNEL_API == STD_ON)
    /* Run the Sixth Test Case */
    TestCase6();
#endif
}
