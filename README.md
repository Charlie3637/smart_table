Smart Table Service System

CET 2411 – Final Project
Project Purpose

The Smart Table Service System is a project designed to improve customer service in restaurants and it allows customers to request assistance, water, or the bill by pressing a button, it also has LED indicators that display the current request status, while USB serial communication provides information to restaurant staff.

Features

•	Three different customer service requests.
•	Visual status indicators using LEDs.
•	Automatic overdue notification after 30 seconds.
•	Timing operations.
•	Manual reset functionality.
•	USB serial communication.


Hardware Components

•	Raspberry Pi Pico 2 W
•	Four push buttons
•	Three LEDs
•	Three 220Ω resistors
•	Breadboard
•	Jumper wires
•	USB cable

GPIO Assignments

Component	GPIO	Function
Button 1	GP16	Reset
Button 2	GP17	Call waiter
Button 3	GP18	Request bill
Button 4	GP19	Request water
Green LED	GP2	Idle
Yellow LED	GP3	Requested
Red LED	GP4	Overdue

System Operation

The system operates in three different states:

•	IDLE: The green LED is on, indicating that no requests are pending.
•	REQUESTED: The yellow LED is on after a customer submits a request.
•	OVERDUE: The red LED blinks every 500 milliseconds when a request remains unanswered for 30 seconds.

The reset button clears the current request and returns the system to the IDLE state.

Software Design

The application was developed in C++ using the native Raspberry Pi Pico SDK.

The program contains four main classes:

•	BUTTON: Handles physical button inputs.
•	LED: Controls visual indicators.
•	TIMER: Provides timing operations.
•	ServiceController: Manages requests, transitions, and system operation.

Build and Upload Instructions
Create the Pico Project in VS Code
1. Install Visual Studio Code and the Raspberry Pi Pico extension.
2. Open the Raspberry Pi Pico and select New C/C++ Project.
3. Name the project smart_table.
4. Select Raspberry Pi Pico 2 W.
5. Enable
	Generate C++ code
	Use project name as entry point file name
	Console over USB
6. leave unchecked Console over UART.
7. Click create and compile the generated project.

Download the Project files from GitHub
1. Open GitHub repository.
2. Select Code > Download ZIP and extract the downloaded files.
3. Copy the C++ source file .
4. Keep the generated vscode settings and Cmake file.
5. Compile project.

Upload the code to the Pico
1. Hold BOOSTEL button while connecting the Pico to the computer through USB.
2. Copy the UF2 file to the RP2350 drive.
3. Wait for the microcontroller to start.
4. Open serial monitor in VS Code.
4. Select corresponding  USB serial port.


No additional external libraries are required.

Testing

The physical prototype was tested to verify input and output functionality, USB serial communication, state transitions, timing operations, and repeated request and reset operations.

All four testing were completed successfully.

Limitations and Future Improvements

The current prototype supports only one  table and one active request at a time. Future improvements could include Wi-Fi communication that connects multiple table devices to a centralized web applications, each device could have a unique ID and transmit requests through HTTP APIs, a more convenient interface for restaurant staff.

