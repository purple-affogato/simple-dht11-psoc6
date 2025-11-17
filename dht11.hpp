#ifndef DHT_HPP

#define DHT_HPP

#include "cyhal.h"

 enum DHT11_RESULT {
    SUCCESS,
    TIMEOUT,
    CHECKSUM_ERROR
};

class dht11 {
private:
    uint8_t data[5];
    cyhal_gpio_t dht11_pin;
public:
    dht11(cyhal_gpio_t pin);
    uint8_t get_temp_integral();
    uint8_t get_temp_decimal();
    uint8_t get_humidity_integral();
    uint8_t get_humidity_decimal();
    DHT11_RESULT read_dht11();
};

#endif // DHT_HPP