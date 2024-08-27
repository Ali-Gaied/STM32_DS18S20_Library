# STM32 DS18S20 Temperature Sensor Library

This repository contains a library for interfacing the DS18S20 temperature sensor with STM32 microcontrollers. The library is based on the [OneWire library](https://github.com/PaulStoffregen/OneWire) by Paul Stoffregen, modified to support the unique requirements of the STM32 architecture.

## Features
- Supports DS18S20 temperature sensor
- Utilizes OneWire protocol for communication
- Strong pull-up mechanism for reliable conversion
- Designed for STM32 microcontrollers

## Hardware Requirements

### Components:
- STM32 microcontroller (e.g., STM32F407)
- DS18S20 temperature sensor
- NPN transistor (for strong pull-up)
- Resistors and capacitors as specified in the DS18S20 datasheet

### Wiring Diagram:

For reliable communication and accurate temperature conversion, the DS18S20 requires a strong pull-up during the conversion process. This is achieved by using an NPN transistor connected to the sensor. The library uses two GPIO pins:
1. **Communication Pin:** Connect to the DS18S20 data line.
2. **Pull-Up Control Pin:** Connect to the base of the NPN transistor.

Refer to the DS18S20 datasheet for the exact circuit configuration.

### Example Wiring:
![Wiring Diagram](images/Wiring_Diagram.jpeg)

## Installation

1. Clone this repository to your local machine:
    ```bash
    git clone https://github.com/yourusername/STM32_DS18S20_Library.git
    ```
2. Include the library files in your STM32 project.
3. Configure the GPIO pins as per your hardware setup.

## Usage

Here's a basic example of how to use the library:

```c
#include "ds18s20.h"

int main(void) {
    // Initialize your STM32 system
    SystemInit();
    
    // Initialize the DS18S20 sensor
    DS18S20_Init(GPIO_Pin_X, GPIO_Pin_Y);  // Replace with your pin configuration
    
    while (1) {
        float temperature = DS18S20_GetTemperature();
        // Use the temperature value as needed
    }
}
```
## Testing and Verification

To ensure proper communication and functionality, it's recommended to verify the signals using an oscilloscope. Below are images showing the oscilloscope output during data transmission and the correct pull-up behavior during conversion:

### Oscilloscope Verification:
![Wiring Diagram](images/Oscilloscope_Verification.jpeg)

## Important Notes

- Ensure that the pull-up mechanism is correctly implemented using the NPN transistor. The DS18S20 sensor relies on this for proper operation during temperature conversion.
- Always refer to the DS18S20 datasheet for specific details regarding the circuit setup.

 ### License
This library is open-source and distributed under the MIT License. See LICENSE for more details.

## Acknowledgments
- Based on the OneWire library by Paul Stoffregen.
- A special thanks to Oussama Bzeouich, who has been a tremendous help throughout this project. As an experienced engineer and a former senior of mine from engineering school, Oussama generously shared his expertise in embedded systems. His insights and support have been invaluable, and I’m grateful for his guidance and encouragement. You can connect with Oussama on LinkedIn: https://www.linkedin.com/in/oussama-bzeouich/.
