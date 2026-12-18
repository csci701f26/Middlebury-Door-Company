# Middlebury Door Company

### Middlebury College, CSCI 701 (Senior Seminar, Fall 2026)

### Danny Smith, Cal Chang

## Abstract

This senior project will build on both hardware and networking security aspects from multiple past CS classes, including Software Dev, Embedded Systems, and more. We will be building a physical system that interfaces with a door handle, and an accompanying application that communicates securely over Wifi to control the device.

As of submitting, we are not 100% finished with the project. See notes on the project poster about future work. We do not have the device permanently installed and in use, which is the long-term goal. This is partially due to the lack of streamlined UX/UI, as well as the fact that currently, the opening sequence is somewhat slow, taking about 10 seconds. We will continue to develop the phone application and streamline the usage, with hopes to use the device with its intended purpose as soon as able.

## Project Poster

![Wiring Diagram Here](images/MDC-Poster.png)

---

## Demo:

See a video demo linked [here](https://youtube.com/shorts/yl-CzsUjoT4?feature=share).

---

## Usage and Installation

While installed, you can operate the system by going to cachang.uk and entering the correct username and password. When you click submit, the server will connect to the mqtt broker and instruct the ESP32 to run the motor. The website is unfortunately unreachable on college WiFi due to being on http instead of https. This was done due to constraints around communicating from secure https to insecure ws (web socket).

To install on a door, put command strips under the handle, so the box sits roughly 12-16 inches underneath the handle. Take the rope or cord from the motor and tie it around the end of the door handle. To get accurate timing and spacing, comment out the `openDoor` function and uncomment `toggleDoor`. This allows you more fine control of the motor to determine the speed and delays needed for your door. We understand this is not the easiest or smoothest installation process, but since the device is specific to our door, it was not made with future installation in mind.

## Bill of Materials

| Item                 | Supplier | Cost        | Store link                            |
| -------------------- | -------- | ----------- | ------------------------------------- |
| Huzzah32 MCU         | Adafruit | $19.95      | https://www.adafruit.com/product/3405 |
| Battery Pack         | Amazon   | $21.99      | https://www.amazon.com/dp/B0F73TBQP8  |
| Motor                | Adafruit | $14.00      | https://www.adafruit.com/product/324  |
| Motor Controller     | Adafruit | $8.95       | https://www.adafruit.com/product/6121 |
| 3x Voltage Regulator | Adafruit | $3.75       | https://www.adafruit.com/product/2165 |
| Accelerometer        | Adafruit | $4.95       | https://www.adafruit.com/product/2809 |
| Rubber Cord          | Amazon   | $12.99      | https://www.amazon.com/dp/B07NYTJ3LP  |
| Mounting Strips      | Amazon   | $24.99      | https://www.amazon.com/dp/B0FD58DP16  |
| Shipping & Handling  | ---      | $16.32      | ---                                   |
| **Total**            | —        | **$113.73** |                                       |

---

## Progress

From the hardware perspective, we started wiring each component individually before creating and designing the enclosure, then combining them. We kept track of the testing and building process, documenting with photos as we went.

Accelerometer wiring:
![accelerometor Wiring](/images/accWiring.jpeg)

Motor + motor controller Wiring:
![Motor wiring](/images/sketchyWiring.jpeg)

Final hardware wiring:
![Hardware wiring](/images/doohickey.JPEG)

Initial Box design:
![First Round of Box](/images/box-with-spool.jpeg)

Final box design:
![Final Box](/images/croppedBox.jpeg)

Installed on door:
![Box on door](/images/boxOnDoor.jpeg)
![Open box on door](/images/OpenBoxonDoor.jpeg)

## License:

This project is licensed under the Apache 2.0 License - see the [LICENSE](LICENSE) file for details.

## Sources:

https://github.com/gin66/FastAccelStepper
https://www.datacamp.com/tutorial/mosquitto-docker
https://www.emqx.com/en/blog/esp32-connects-to-the-free-public-mqtt-broker
http://www.steves-internet-guide.com/publishing-mqtt-data-web-page/
