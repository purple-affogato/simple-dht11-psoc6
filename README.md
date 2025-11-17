# Simple DHT11 program for PSOC6

Written using GPIO drivers from the [PSoC 6 HAL](https://infineon.github.io/psoc6hal/html/index.html).

Simple program that reads temperature & humidity data from a DHT11 sensor using GPIO and prints that data to serial output. Specifically, the DHT11 sensor uses a serial interface on a single two-way data pin along with a pull-up resistor. Started this using the empty project template from Infineon's ModusToolbox.

Board: PSoC 6 WiFi-BT Pioneer Kit (CY8CKIT-062-WiFi-BT)

## Resources I used

- [DHT11 datasheet](https://www.mouser.com/datasheet/2/758/DHT11-Technical-Data-Sheet-Translated-Version-1143054.pdf)
- [GPIO HAL Drivers Documentation](https://infineon.github.io/psoc6hal/html/group__group__hal__gpio.html)
- [CY8CKIT-062-WiFi-BT Guide](https://www.infineon.com/assets/row/public/documents/cross-divisions/44/infineon-cy8ckit-062-wifi-bt-psoc-6-wifi-bt-pioneer-kit-guide-usermanual-en.pdf?fileId=8ac78c8c7d0d8da4017d0f003bc5175b)