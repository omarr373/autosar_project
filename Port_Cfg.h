 /******************************************************************************
 *
 * Module: Port
 *
 * File Name: Port_Cfg.h
 *
 * Description: Pre-Compile Configuration Header file for TM4C123GH6PM Microcontroller - Port Driver
 *
 * Author: Omar Hazem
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

/* Pre-compile option for Version Info API */
#define PORT_VERSION_INFO_API                (STD_ON)

/* Pre-compile option for Set Pin Direction API */
#define PORT_SET_PIN_DIRECTION_API           (STD_ON)

/* Pre-compile option for Set Pin Mode API */
#define PORT_SET_PIN_MODE_API                (STD_ON)

/* Number of the configured Port Pins */
#define PORT_CONFIGURED_PINS                 (4U)

/* Pin configurations (symbolic for clarity, but used as indices) */
#define PortConf_LED1_PIN_ID_INDEX           (Port_PinType)0x00
#define PortConf_LED2_PIN_ID_INDEX           (Port_PinType)0x01
#define PortConf_SW1_PIN_ID_INDEX            (Port_PinType)0x02
#define PortConf_SW2_PIN_ID_INDEX            (Port_PinType)0x03

/* PORT Configured Port ID's and Pin ID's */
#define PortConf_LED1_PORT_NUM               (uint8)5 /* PORTF */
#define PortConf_LED1_PIN_NUM                (uint8)1 /* PF1 */
#define PortConf_LED1_DIRECTION              PORT_PIN_OUTPUT
#define PortConf_LED1_ALTERNATE_FUNC         TRUE
#define PortConf_LED1_MODE                   PORT_PIN_MODE_DIO
#define PortConf_LED1_INITIAL_VALUE          STD_LOW
#define PortConf_LED1_RESISTOR               PORT_RESISTOR_OFF

#define PortConf_LED2_PORT_NUM               (uint8)5 /* PORTF */
#define PortConf_LED2_PIN_NUM                (uint8)2 /* PF2 */
#define PortConf_LED2_DIRECTION              PORT_PIN_OUTPUT
#define PortConf_LED2_ALTERNATE_FUNC         TRUE
#define PortConf_LED2_MODE                   PORT_PIN_MODE_DIO
#define PortConf_LED2_INITIAL_VALUE          STD_LOW
#define PortConf_LED2_RESISTOR               PORT_RESISTOR_OFF

#define PortConf_SW1_PORT_NUM                (uint8)5 /* PORTF */
#define PortConf_SW1_PIN_NUM                 (uint8)4 /* PF4 */
#define PortConf_SW1_DIRECTION               PORT_PIN_INPUT
#define PortConf_SW1_ALTERNATE_FUNC          FALSE
#define PortConf_SW1_MODE                    PORT_PIN_MODE_DIO
#define PortConf_SW1_INITIAL_VALUE           STD_HIGH
#define PortConf_SW1_RESISTOR                PORT_RESISTOR_PULLUP

#define PortConf_SW2_PORT_NUM                (uint8)5 /* PORTF */
#define PortConf_SW2_PIN_NUM                 (uint8)0 /* PF0 */
#define PortConf_SW2_DIRECTION               PORT_PIN_INPUT
#define PortConf_SW2_ALTERNATE_FUNC          FALSE
#define PortConf_SW2_MODE                    PORT_PIN_MODE_DIO
#define PortConf_SW2_INITIAL_VALUE           STD_HIGH
#define PortConf_SW2_RESISTOR                PORT_RESISTOR_PULLUP

#endif /* PORT_CFG_H */
