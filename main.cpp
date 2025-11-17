/*
* main.cpp
* initializes BSP and infinitely DHT11 reading
*/

#include "cybsp.h"
#include "dht11.hpp"
#include "cy_retarget_io.h"
#include "cyhal.h"

#define DHT_DATA_PIN P13_1 // change this pin if needed

int main(void)
{
    cy_rslt_t result;

    // initialize the device and board peripherals
    result = cybsp_init();
    CY_ASSERT(result == CY_RSLT_SUCCESS);

    // initialize retarget IO for serial output
    result = cy_retarget_io_init_fc(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX,
            CYBSP_DEBUG_UART_CTS,CYBSP_DEBUG_UART_RTS,CY_RETARGET_IO_BAUDRATE);
    CY_ASSERT(result == CY_RSLT_SUCCESS);

     // ANSI escape code for clear screen
    printf("\033[2J\033[H");
    printf("Reading DHT11 data:\r\n");
    dht11 sensor(DHT_DATA_PIN);
    for (;;) {
        DHT11_RESULT res = sensor.read_dht11();
        if (res == TIMEOUT) {
            printf("DHT11 timed out.\r\n");
            CY_ASSERT(0);
        } else if (res == CHECKSUM_ERROR) {
            printf("Checksum error.\r\n");
            CY_ASSERT(0);
        } else {
            // scuffed printf logic since we're avoiding using floats
            printf("%d.%d C and %d.%d RH\r\n", sensor.get_temp_integral(), sensor.get_temp_decimal(), sensor.get_humidity_integral(), sensor.get_humidity_decimal());
            cyhal_system_delay_ms(5000); // wait 5 seconds for the next read
        }
    }
}
