#include "dht11.hpp"
#include "cyhal.h"
#include "cy_retarget_io.h"

dht11::dht11(cyhal_gpio_t pin) {
    cy_rslt_t result;
    result = cyhal_gpio_init(pin, CYHAL_GPIO_DIR_BIDIRECTIONAL, CYHAL_GPIO_DRIVE_PULLUP, true);
    CY_ASSERT(result == CY_RSLT_SUCCESS);
    dht11_pin = pin;
}

DHT11_RESULT dht11::read_dht11() {
    cy_rslt_t result;
    uint8_t stage = 0; // for debugging purposes
    // reset data to 0
    for(uint8_t i=0;i<5;i++) {
        data[i] = 0;
    }
    cyhal_timer_t timer; // initialize timer
    const cyhal_timer_cfg_t timer_cfg = {
        .is_continuous = false,
        .direction = CYHAL_TIMER_DIR_UP,
        .is_compare = false,
        .period = 200,
        .compare_value = 0,
        .value = 0
    };
    result = cyhal_timer_init(&timer, NC, NULL);
    CY_ASSERT(result == CY_RSLT_SUCCESS);
    cyhal_timer_configure(&timer, &timer_cfg);
    cyhal_timer_set_frequency(&timer, 1000000); // counts every 1us
    // send a start signal
    cyhal_gpio_write(dht11_pin, false);
    cyhal_system_delay_ms(18);
    cyhal_gpio_write(dht11_pin, true);
    // wait for DHT11 to pull down voltage
    cyhal_timer_start(&timer);
    while(cyhal_gpio_read(dht11_pin) == true) {
        if (cyhal_timer_read(&timer) > 70) { // waiting 20-40us for falling edge
            printf("stage %d\r\n", stage);
            return TIMEOUT;
        }
    }
    stage++;
    // process for start signal
    cyhal_timer_reset(&timer);
    while(cyhal_gpio_read(dht11_pin) == false) { // dht holds low voltage for ~80us
        if (cyhal_timer_read(&timer) > 90) {
            printf("stage %d\r\n", stage);
            return TIMEOUT;
        }
    }
    stage++;
    cyhal_timer_reset(&timer);
    while(cyhal_gpio_read(dht11_pin) == true) { // dht holds high voltage for ~80us
        if (cyhal_timer_read(&timer) > 90) {
            printf("stage %d\r\n", stage);
            return TIMEOUT;
        }
    }
    stage++;
    // start reading data
    // RH integral data, RH decimal data, T integral, T decimal
    for (uint8_t i=0;i<5;i++) {
        for (uint8_t j=0;j<8;j++) {
            cyhal_timer_reset(&timer);
            while(cyhal_gpio_read(dht11_pin) == false) { // wait 50us on low
                if (cyhal_timer_read(&timer) > 60) {
                    printf("stage %d\r\n", stage);
                    return TIMEOUT;
                }
            }
            cyhal_timer_reset(&timer);
            while(cyhal_gpio_read(dht11_pin) == true) { // 70us = 1, 26-28us = 0
                if (cyhal_timer_read(&timer) > 80) {
                    printf("stage %d\r\n", stage);
                    return TIMEOUT;
                }
            }
            data[i] <<= 1;
            if (cyhal_timer_read(&timer) > 60) { // check if a '1' was read
                data[i] = data[i] | 1;
            }
        }
    }
    // not checking for ending signal, but putting a delay between each communication process mitigates that
    // for reference, each process takes 4ms
    cyhal_timer_free(&timer);
    if (data[0] + data[1] + data[2] + data[3] == data[4])
        return SUCCESS;
    return CHECKSUM_ERROR;
}

uint8_t dht11::get_temp_integral() {
    return data[2];
}
uint8_t dht11::get_temp_decimal() {
    return data[3];
}
uint8_t dht11::get_humidity_integral() {
    return data[0];
}
uint8_t dht11::get_humidity_decimal() {
    return data[1];
}