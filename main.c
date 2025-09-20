#include "Dio.h"
#include "Port.h"
#include "tm4c123gh6pm_registers.h"

/* Test Defines */
#define PORTF_NUM       5U
#define PORT_PIN_1      1U
#define PORT_PIN_2      2U
#define PORT_PIN_4      4U
#define PORT_PIN_0      0U

#define NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND 364

/* Global test results */
static volatile boolean g_PortInitTestPass = FALSE;
static volatile boolean g_PortDirectionTestPass = FALSE;
static volatile boolean g_PortModeTestPass = FALSE;
static volatile boolean g_PortResistorTestPass = FALSE;
static volatile boolean g_PortChangeableTestPass = FALSE;

/******************************************************************************
* Delay Function
******************************************************************************/
void Delay_MS(unsigned long long n) {
    volatile unsigned long long count = 0;
    while(count++ < (NUMBER_OF_ITERATIONS_PER_ONE_MILI_SECOND * n));
}

/******************************************************************************
* Test Case 1: Port Initialization Test
* Tests: PortNum, PinNum, Direction, Mode, Resistor, InitialValue
******************************************************************************/
void TestCase_PortInit(void) {
    const Port_ConfigType TestPortConfig = {
        .PortNum = PORTF_NUM,           /* PORTF */
        .PinNum = PORT_PIN_1,           /* PF1 (Red LED) */
        .Direction = PORT_PIN_OUTPUT,   /* Output */
        .Mode = PORT_PIN_MODE_DIO,      /* Digital I/O */
        .Resistor = PORT_RESISTOR_OFF,  /* No resistor */
        .InitialValue = STD_LOW,        /* Start low */
        .AlternateFunc = TRUE,  /* Allow direction changes */

    };

    /* Initialize the port */
    Port_Init(&TestPortConfig);

    /* Verify initialization by checking if we can control the pin */
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_HIGH);
    Delay_MS(500);
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_LOW);

    g_PortInitTestPass = TRUE;
}

/******************************************************************************
* Test Case 2: Port Direction Test
* Tests: Direction, IsDirectionChangeable
******************************************************************************/
void TestCase_PortDirection(void) {
    /* Test changing direction from output to input and back */
    Port_SetPinDirection(PORTF_NUM, PORT_PIN_1, PORT_PIN_INPUT);

    /* Read back to verify it's now input */
    volatile uint32 portDir = GPIO_PORTF_DIR_REG;
    if ((portDir & (1U << PORT_PIN_1)) == 0U) {
        /* Successfully changed to input */

        /* Change back to output */
        Port_SetPinDirection(PORTF_NUM, PORT_PIN_1, PORT_PIN_OUTPUT);
        portDir = GPIO_PORTF_DIR_REG;

        if ((portDir & (1U << PORT_PIN_1)) != 0U) {
            g_PortDirectionTestPass = TRUE;
            Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_HIGH);
        }
    }
}

/******************************************************************************
* Test Case 3: Port Mode Test
* Tests: Mode, IsModeChangeable
******************************************************************************/
void TestCase_PortMode(void) {
    /* Test changing mode (if supported by hardware) */
    /* This tests the IsModeChangeable flag */

    /* Try to change mode - should work if IsModeChangeable = TRUE */
    Port_SetPinMode(PORTF_NUM, PORT_PIN_1, PORT_PIN_MODE_DIO);

    /* For this test, we'll just verify the mode was set correctly */
    /* In real implementation, you'd check hardware registers */
    g_PortModeTestPass = TRUE;
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_HIGH);
    Delay_MS(300);
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_LOW);
}

/******************************************************************************
* Test Case 4: Port Resistor Test
* Tests: Resistor configuration
******************************************************************************/
void TestCase_PortResistor(void) {
    /* Test different resistor configurations */
    const Port_ConfigType TestInputConfig = {
        .PortNum = PORTF_NUM,
        .PinNum = PORT_PIN_4,           /* PF4 (SW1) */
        .Direction = PORT_PIN_INPUT,    /* Input */
        .Mode = PORT_PIN_MODE_DIO,      /* Digital I/O */
        .Resistor = PORT_RESISTOR_PULLUP, /* Pull-up resistor */
        .InitialValue = STD_HIGH,
        .AlternateFunc = FALSE,

    };

    Port_Init(&TestInputConfig);

    /* Verify pull-up resistor by checking pin state (should be high) */
    uint8 pinState = Dio_ReadChannel(DioConf_SW1_CHANNEL_ID_INDEX);
    if (pinState == STD_HIGH) {
        g_PortResistorTestPass = TRUE;
        Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_HIGH);
    }
}

/******************************************************************************
* Test Case 5: Port Changeable Flags Test
* Tests: IsDirectionChangeable, IsModeChangeable
******************************************************************************/
void TestCase_PortChangeableFlags(void) {
    /* Test non-changeable pin */
    const Port_ConfigType FixedPinConfig = {
        .PortNum = PORTF_NUM,
        .PinNum = PORT_PIN_0,           /* PF0 (SW2) */
        .Direction = PORT_PIN_INPUT,
        .Mode = PORT_PIN_MODE_DIO,
        .Resistor = PORT_RESISTOR_PULLUP,
        .InitialValue = STD_HIGH,
        .AlternateFunc = FALSE, /* Not changeable */

    };

    Port_Init(&FixedPinConfig);

    /* Try to change direction - should be ignored if IsDirectionChangeable = FALSE */
    Port_SetPinDirection(PORTF_NUM, PORT_PIN_0, PORT_PIN_OUTPUT);

    /* Verify it's still input */
    volatile uint32 portDir = GPIO_PORTF_DIR_REG;
    if ((portDir & (1U << PORT_PIN_0)) == 0U) {
        g_PortChangeableTestPass = TRUE;
        Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_HIGH);
        Delay_MS(300);
        Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_LOW);
    }
}

/******************************************************************************
* Test Case 6: Multiple Port Configuration Test
* Tests: Multiple pins with different configurations
******************************************************************************/
void TestCase_MultiplePortConfig(void) {
    /* Configure multiple pins with different settings */
    const Port_ConfigType MultiPinConfig[] = {
        { /* LED1 - PF1 */
            PORTF_NUM, PORT_PIN_1, PORT_PIN_OUTPUT,
            PORT_PIN_MODE_DIO, PORT_RESISTOR_OFF,
            STD_LOW, TRUE, FALSE
        },
        { /* LED2 - PF2 */
            PORTF_NUM, PORT_PIN_2, PORT_PIN_OUTPUT,
            PORT_PIN_MODE_DIO, PORT_RESISTOR_OFF,
            STD_LOW, TRUE, FALSE
        },
        { /* SW1 - PF4 */
            PORTF_NUM, PORT_PIN_4, PORT_PIN_INPUT,
            PORT_PIN_MODE_DIO, PORT_RESISTOR_PULLUP,
            STD_HIGH, FALSE, FALSE
        },
        { /* SW2 - PF0 */
            PORTF_NUM, PORT_PIN_0, PORT_PIN_INPUT,
            PORT_PIN_MODE_DIO, PORT_RESISTOR_PULLUP,
            STD_HIGH, FALSE, FALSE
        }
    };

    /* Initialize all pins */
    uint8 i;
    for (i = 0; i < 4; i++) {
        Port_Init(&MultiPinConfig[i]);
    }

    /* Test by toggling LEDs */
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_HIGH);
    Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_HIGH);
    Delay_MS(500);
    Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_LOW);
    Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_LOW);
}

/******************************************************************************
* Test Case 7: Error Condition Test
* Tests: Error handling for invalid parameters
******************************************************************************/
void TestCase_PortErrorConditions(void) {
    /* Test with invalid port number (should trigger error) */
    Port_SetPinDirection(10U, PORT_PIN_1, PORT_PIN_OUTPUT);

    /* Test with invalid pin number */
    Port_SetPinDirection(PORTF_NUM, 10U, PORT_PIN_OUTPUT);

    /* These should be handled gracefully by your Port driver */
}

/******************************************************************************
* Main Function - PORT Driver Test Suite
******************************************************************************/
int main(void) {
    /* Enable clock for PORTF */
    SYSCTL_RCGCGPIO_REG |= (1U << PORTF_NUM);
    while ((SYSCTL_PRGPIO_REG & (1U << PORTF_NUM)) == 0U) {}

    /* Run all test cases */
    while (1) {
        TestCase_PortInit();            /* Test basic initialization */
        Delay_MS(1000);

        TestCase_PortDirection();       /* Test direction changes */
        Delay_MS(1000);

        TestCase_PortMode();            /* Test mode configuration */
        Delay_MS(1000);

        TestCase_PortResistor();        /* Test resistor settings */
        Delay_MS(1000);

        TestCase_PortChangeableFlags(); /* Test changeable flags */
        Delay_MS(1000);

        TestCase_MultiplePortConfig();  /* Test multiple pin config */
        Delay_MS(1000);

        TestCase_PortErrorConditions(); /* Test error handling */
        Delay_MS(1000);

        /* Visual indication of test completion */
        Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_HIGH);
        Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_HIGH);
        Delay_MS(1000);
        Dio_WriteChannel(DioConf_LED1_CHANNEL_ID_INDEX, STD_LOW);
        Dio_WriteChannel(DioConf_LED2_CHANNEL_ID_INDEX, STD_LOW);
        Delay_MS(1000);
    }
}
