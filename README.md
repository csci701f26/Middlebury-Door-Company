# Middlebury Door Company

## Middlebury College, CSCI 701 (Senior Seminar, Fall 2026)

## Danny Smith, Cal Chang

This senior project will build on both hardware and networking security aspects from multiple past CS classes, including Software Dev, Embedded Systems, and more. We will be building a physical system that interfaces with a door handle, and an accompanying application that communicates securely over Wifi to control the device.

## Project Poster

![Wiring Diagram Here](images/MDC-Poster.png)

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

From the hardware perspective, we started wiring each component individually before creating and designing the enclosure, then combining them.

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

## Demo:

See a video demo linked [here](https://youtube.com/shorts/yl-CzsUjoT4?feature=share).

---

## Usage and Installation

While installed, you can operate the system by going to cachang.uk and entering the correct username and password. When you click submit, the server will connect to the mqtt broker and instruct the ESP32 to run the motor. The website is unfortunately unreachable on college WiFi due to being on http instead of https. This was done due to constraints around communicating from secure https to insecure ws (web socket).

To install on a door, put command strips under the handle, so the box sits roughly 12-16 inches underneath the handle. Take the rope or cord from the motor and tie it around the end of the door handle. To get accurate timing and spacing, comment out the `openDoor` function and uncomment `toggleDoor`. This allows you more fine control of the motor to determine the speed and delays needed for your door. We understand this is not the easiest or smoothest installation process, but since the device is specific to our door, it was not made with future installation in mind.

---

1. `checks.yml`: A workflow that runs anytime a PR is opened, or a new commit is pushed to a branch with an open PR. At some point in the semester, please modify/add steps for the checks you wish to run (e.g. adding checks for tests & style). Your repository is configured to require all status checks to pass before merging a PR.

2. `merge.yml`: A workflow that runs when a commit is pushed to the `main` branch, like when a Pull Request is merged. If you need to deploy your project, you should add some steps in this file.

In general, your development workflow will be to open one (or more) Issues in any given week, write the code in the coming week, and then open and merge one (or more) PRs that address the corresponding Issue(s) from the previous week. When opening an Issue & Pull Request, please complete the relevant fields in the description (the templates are defined in the `.github` directory).

## Sources:

https://github.com/gin66/FastAccelStepper
