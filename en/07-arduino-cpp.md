[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 7. Programming Arduino in C++. Generating code from state machines

In this lesson we will use the C++ language to program Arduino controllers, working in the
Arduino IDE and the Cyberiada IDE. We will see how programs for Arduino differ from other
C++ programs, learn how to add external libraries for Arduino components, and use them in
practical tasks.

## Theoretical part

To get into programming the Arduino controller in C++ and to take the lesson online, you
can study only the theoretical part of the lesson.

### 7.1. Programming the Arduino controller. The Arduino IDE

Since the Arduino controller first appeared, its developers have intended it to be
programmed in C++. To make things easier for beginners, an integrated development
environment (IDE) adapted for programming the controller was created — the Arduino IDE.

![The Arduino IDE screen](images/arduino-ide.png)

The Arduino IDE brings all the stages of program development together in one environment:

1.  Writing the code itself, including working with several files of a program at once.
2.  Downloading and adding extra libraries, for example, to work with a digital display.
3.  Choosing the board model the program will be compiled for and uploaded to, for example,
    the Arduino Uno.
4.  Compiling the code and fixing errors.
5.  Uploading the final program to the board.

This combination of functions makes the IDE the only complete workplace a programmer needs.

The Arduino IDE is free and open-source software. It installs and works the same way on
different operating systems: Linux, Windows, and macOS.

> **Question:** What other development environments do you know? Can they do all the
> programmer's tasks listed above?

Open the Arduino IDE and type in the following program. Save it to a file with the `.ino`
extension, as is customary for Arduino IDE projects.

```cpp
#define LED	2

int light;

void setup()
{
    pinMode(LED, OUTPUT);
    light = LOW;
}

void loop()
{
    digitalWrite(LED, light);
    if (light == HIGH) {
        light = LOW;
    } else {
        light = HIGH;
    }
    delay(1000);
}
```

A program for Arduino is a little different from a typical C++ program. Instead of the
`main` function, it has two required functions:

- `setup` — contains the instructions that initialize the controller;
- `loop` — the main loop of the program; this function runs over and over while the
  controller works.

Port number `2` (set in the `LED` constant), which the LED is connected to, is set to
output (`OUTPUT`) by the `pinMode` call — depending on the program, this port can then have
a high (`HIGH`, or 5 V) or a low voltage (`LOW`, 0 V). Note that in C and C++ the equality
check symbol (`==`) is different from the assignment symbol (`=`), and it is important not
to mix them up! Besides that, the global variable `light` is initialized; it stores the
current value written to the port.

In each loop pass, the program writes the current value of `light` to port 2 with the
special digital port write function `digitalWrite` and then changes the value to the
opposite one. After that, the `delay` function makes a pause of 1000 ms, or 1 s, so the
LED changes its state (lit for 1 s, off for 1 s, and so on) with a period of 2 s.

So the Arduino core, which the Arduino IDE links in when it builds the program, contains
the `main` function, which runs the programmer-defined `setup` function once at startup
and then runs the `loop` function in an endless loop.

> **Self-check task**
>
> Write a C++ program with a `main` function that, in turn, correctly calls the `setup`
> and `loop` functions used in the Arduino IDE.

### 7.2. Compiling and uploading a program to Arduino

Once the program is written, you can compile it with the button
![v](images/arduino-ide-compile.png). Compilation errors are then shown in the message
area at the bottom of the Arduino IDE window. Once all the errors are fixed, the same area
shows the firmware statistics, for example:

```text
Sketch uses 946 bytes (2%) of program storage space. Maximum is 32256 bytes.
Global variables use 11 bytes (0%) of dynamic memory, leaving 2037 bytes for local variables. Maximum is 2048 bytes.
```

You can see that the program in machine code takes only 946 bytes, which is just 2% of the
controller's flash memory available for programs. Besides, the variables used in the
program take only 11 bytes of RAM, which of course fits into the available 2 KB.

Before uploading the program to the controller, make sure that the right controller and its
port are selected in the Tools menu (the port value is given for Linux; on Windows there
will be a different string here):

```text
Board: "Arduino Uno"
Port: "/dev/ttyACM0"
```

The compiled program (firmware) is uploaded to the controller when you press the button
![->](images/arduino-ide-flash.png). During the upload, the built-in `TX` and `RX` LEDs on
the Arduino board will blink. After that, the Arduino IDE shows the message
`Done uploading`, and the program starts on the controller right away. The next time the
Arduino is powered on, the uploaded program will also start running at once.

### 7.3. Adding extra modules when developing programs for Arduino

A lot of peripheral hardware has been developed for the Arduino controller, such as
sensors, screens, and so on. To make some of these devices easier to use, developers
create libraries, which can be called from a program once they are installed in the
Arduino IDE.

In the Arduino IDE, you can open the manager of the available libraries from the menu
`Sketch > Include Library > Manage Libraries…`

![The libraries screen in the Arduino IDE](images/arduino-ide-libraries.png)

In this interface, you can choose and install the library you are interested in. Another
way is to download a zip archive with the library and install it from the menu item
`Sketch > Include Library > Add .ZIP Library…`

In the practical work that follows, we will need a library for an I2C display. If you have
the corresponding hardware, download the ZIP file from the link and install the
[LCD_I2C](https://github.com/blackhack/LCD_I2C/) library.

The installed libraries are then included in a program with the `#include` directive, for
example, like this:

```cpp
#include <LCD_I2C.h>
```

You can also save the library files in the same directory as your program (the `.ino`
file); then they will be treated as part of the project and compiled together with your
main program. Local files and libraries are included in a similar way:

```cpp
#include "LCD_I2C.h"
```

Next, using this digital display library as an example, we will show how to use Arduino
libraries in C++.

### 7.4. Programming a display for Arduino. Working with strings in C++

A digital display lets the controller program show characters and digits, which greatly
extends the possibilities of its user interface. For example, the display can show sensor
readings or interactive menus.

There are many kinds of displays for Arduino; we will look at a display that is connected
to the board via the I2C protocol and comes with the
[LCD_I2C](https://github.com/blackhack/LCD_I2C/) library.

The standard way of working with a display is to initialize it when the program starts and
then to output the necessary information to it as the program runs.

A digital display is a matrix of characters, and a typical size of this matrix is 2 rows
and 16 columns. This is very similar to the byte-by-byte storage of information in memory, which we discussed 
in the previous lesson. Such a display can not only output words and numbers one character at a time, 
but also show interface controls.

The diagram shows the order of the digital display cells:

![Digital display cells](images/lcd.svg)

In C++, the numbering of letters in strings and of data in tables starts from zero, so
here any element of the screen matrix can be accessed by a pair of coordinates `(x; y)`.
The coordinates are counted from the top left corner, which has the coordinates `(0; 0)`.

The [LCD_I2C](https://github.com/blackhack/LCD_I2C/) library provides the programmer with
the `LCD_I2C` class, which has the following useful methods:

- `begin()` — initialize the display;
- `backlight()` — turn on the display backlight;
- `clear()` — clear the whole display;
- `print(const char* s)` — print the string `s` on the display starting from the current
  cursor position; the cursor moves by the number of printed characters. The argument `s`
  is a pointer to the memory area where the string is stored — the typical way of working
  with text data in C and C++; we will come back to this later;
- `setCursor(uint8_t col, uint8_t row)` — move the cursor to the coordinates `(col; row)` on
  the display; the coordinates have the type `uint8_t` (one unsigned byte: values from 0
  to 255, which is more than enough for a two-line display).

Such a simple interface lets you display almost any information. All that remains is to figure out how to convert 
the data the program receives at runtime into character sequences that can be shown on the screen. 
To do this, let's set the display aside for a moment and write a simple C++ program that converts numbers into a string.

> **Electronic stopwatch**
>
> Write a C++ program that prints on the screen the number of seconds elapsed since the
> program started, written as on a stopwatch — MM:SS, where MM is two digits of minutes
> (00–59) and SS is two digits of seconds (00–59).

This program has two parts:

1.  Converting the total number of elapsed seconds into minutes and seconds;
2. Writing those two numbers into a string.

Let us go through them one by one. To get the number of minutes, it is enough to divide
the total number of seconds by 60 as integers (this is how the `/` operation works for
int), and to get the remaining seconds, take the remainder of the division by 60 (here we
need the remainder operation `%` for integers):

```cpp
// suppose time == 127 s, then:
int minutes = time / 60; // minutes == 2
int seconds = time % 60; // seconds == 7
```

We will begin the conversion of numbers into a string by returning to the question of how memory is organized in a C program. 
In the C programming language, you can have two types of
strings: immutable strings, which are defined right in the code and enclosed in double
quotes `"`, and variable strings, which have to be stored in single-byte arrays. Look at
how these strings are stored in memory:

![Strings and pointers in memory in C/C++](images/memory-str.svg)

The pointer `msg` contains the address of the immutable string `Hello, world!` of 13
characters. In C/C++ the type `char` means 1 byte, so each character is encoded with 1
byte. The first 128 values of a byte are encoded with the
[ASCII](https://www.industrialnets.ru/files/misc/ascii.pdf) table (in Russian), while
storing other characters, including Russian letters, requires choosing a particular
encoding, for example, KOI8-R or UTF-8 (in UTF-8, Russian letters are encoded with 2
bytes).

It is important that in C/C++ constant strings end with a zero byte, which is placed right
after the last character of the string. That is why this way of storing strings is called
*null-terminated strings*. As a result, such a string takes 14 bytes in memory. We have already encountered immutable strings 
in `printf` calls, where they held specific messages for the user.

If we need to work with strings that can change, we need a pointer to modifiable memory. 
In this case, instead of a pointer, you can declare an array together with the
size of the memory you need. In C/C++, the following notation is also called an *array
declaration*: `char buffer[20];` — the object `buffer` in the program will stand for a
reserved memory block of 20 bytes (it is automatically converted into a pointer to the
first element of the block), where one can write characters and then overwrite them.
Pointers and arrays in C have similar semantics, but they should not be confused with each other.

Now everything is ready to save the stopwatch into a string to show it later on the screen
or on an LCD display:

```cpp
char buffer[6];

// build the string in the memory that buffer points to
snprintf(buffer, 6, "%02d:%02d", minutes, seconds);

// print the string on the console screen
printf("Time: %s\n", buffer);

// print the string on the LCD display
lcd.print("Time: ");
lcd.print(buffer);
```

In this example, we allocate 6 bytes of memory for the string (5 characters and the
terminating zero), and then use the special function `snprintf` to write the formatted
string `MM:SS` into the `buffer` memory.

The `snprintf` function takes the following arguments:

1.  the address where the string will be written — `buffer`;
2.  the maximum size of the buffer — 6 bytes; note that the 6th byte is needed to store the terminating zero byte;
3.  the format string, which tells how to interpret and print the two numbers (here, 2
    decimal digits per number) — `"%02d:%02d"`, with a colon `:` as the separator between
    them;
4.  and the arguments referenced in the format string — `minutes`, `seconds`.

After the `snprintf` function runs, `buffer` holds a string that can then be shown to the
user by any means available.

Let us put together a program that prints an updating timer on the screen:

```cpp
#include <stdio.h>
// This example needs GNU/Linux, a UNIX-compatible OS, or WSL to run
#include <unistd.h>

int main()
{
    int time = 0;
    
    while (1) {
        char buffer[6];
        int minutes = time / 60;
        int seconds = time % 60;
        snprintf(buffer, 6, "%02d:%02d", minutes % 60, seconds % 60); // 2 digits for min and sec
        printf("Time: %s\n", buffer);
        time++;
        if (time >= 3600) {
            time = 0; // When an hour is reached, we reset the counter
        }
        sleep(1);
    }
}
```

The output of this program will be:

```text
Time: 00:00
Time: 00:01
Time: 00:02
Time: 00:03
Time: 00:04
Time: 00:05
```

and so on.

Later, in the practical part, we will discuss a similar program for an LCD display.

### 7.5. Generating C++ code in the Cyberiada IDE

In the previous lessons, we worked with the Cyberiada IDE, which let us program Arduino
controllers with state machine diagrams.

In fact, behind every such diagram there is C++ code, which will then be uploaded to the
controller. You can use the Cyberiada IDE editor to create a diagram, for example, one
that turns an LED on when a button is pressed:

![Diagram that turns an LED on when a button is pressed](images/led-button-diagram.png)

After that, you can navigate to the **Compiler** tab (*Компилятор*) and see the C++ code
generated for the diagram you have drawn:

![Code generated in the Cyberiada IDE](images/cybide-diagram-code.png)

You can notice that an Arduino Uno project generates C++ code, which will then be compiled
and uploaded to the controller exactly as we uploaded code with the Arduino IDE. You can
note that the Arduino execution loop — `loop` — checks whether events have fired, dispatches
(sends out) events, and so on.

You can also modify the generated code and then upload it to the controller. So you can
quickly prototype the program logic with state machine diagrams and then refine the
resulting C++ code.

Thus, programming with state machines has the same power as programming controllers in C++, 
yet allows you to develop the logic of end applications much faster.

## Practical part

For the practical part, you can use any of the available Arduino-based electronic kits, 
or the controller itself with simple electronic components. 
You can also use the Arduino IDE to write, compile, and upload the program to the controller.

### 7.6. Practice in C++ programming for Arduino

Let us try to run the simple C++ program for Arduino that we discussed above. For this,
let us bring back the simple LED blinking task and the corresponding circuit with an LED
connected to a digital port from the first lesson, "Introduction to digital electronics
and microcontrollers."

> **Blink an LED**
>
> Write a C++ program for Arduino that makes an LED blink regularly: turn on, turn off
> a second later, then turn on again, and so on.

#### Assembling the circuit on Arduino

The figure shows how the components are connected to the Arduino on a breadboard. The LED
is connected to port number 2.

![Wiring diagram of the LED and the Arduino board](images/led-arduino.png)

To assemble the circuit, you will need the following components:

- an Arduino Uno microcontroller;
- a resistor of about 220 Ω — 1 pc.;
- an LED — 1 pc.;
- male-to-male jumper wires — 3 pcs.;
- a breadboard — 1 pc.

#### Writing the program in the Arduino IDE

Open the Arduino IDE and bring back the program you wrote earlier and saved as `led.ino`:

```cpp
#define LED	2

int light;

void setup()
{
    pinMode(LED, OUTPUT);
    light = LOW;
}

void loop()
{
    digitalWrite(LED, light);
    if (light == HIGH) {
        light = LOW;
    } else {
        light = HIGH;
    }
    delay(1000);
}
```

After uploading it to the controller, you will get a working circuit with a blinking LED:

![Arduino with a working LED](images/led-arduino-photo.png)

### 7.7. An example of programming a display for Arduino

The next practical task is about using an LCD display.

> **Electronic stopwatch**
>
> Assemble an Arduino circuit with an LCD display and write a C++ program for Arduino that
> shows on the display the number of seconds elapsed since power-on, written as on a
> stopwatch — MM:SS, where MM is two digits of minutes (00–59) and SS is two digits of
> seconds (00–59).

#### Assembling the circuit on Arduino

To assemble the circuit, you will need the following components:

- an Arduino Uno microcontroller;
- an LCD display with an I2C connection — 1 pc.;
- male-to-male/male-to-female jumper wires — 4 pcs.

The diagram shows what the connection of the display to the controller board may look
like:

![Connecting the LCD screen to Arduino](images/lcd-arduino.png)

The display is connected to the Arduino controller with four wires: to the 5 V power, to
the ground (`GND`), and to two pins for controlling the display and transferring data
(`SCL` and `SDA`).

#### Writing the program in the Arduino IDE

Let us try to program the display, which is connected to the board via the I2C protocol. A
program that shows a stopwatch on an LCD display connected to Arduino may look like this:

```cpp
#include <Wire.h>
#include "LCD_I2C.h"

#define LCD_DEVICE   	0x27
#define LCD_ROWS     	2
#define LCD_COLUMNS  	16

LCD_I2C lcd(LCD_DEVICE, LCD_COLUMNS, LCD_ROWS);

int time;

void setup()
{
    lcd.begin();
    lcd.backlight();
    lcd.clear();
    lcd.print("Hello, World!");
    delay(1000);
    time = 0;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Time: ");
}

void loop()
{
    char buffer[6];
    int minutes = time / 60;
    int seconds = time % 60;
    snprintf(buffer, 6, "%02d:%02d", minutes % 60, seconds % 60); // 2 digits for min and sec
    lcd.setCursor(6, 0);
    lcd.print(buffer);
    time++;
    if (time >= 3600) {
        time = 0; // Reset the counter when an hour is reached
    }
    delay(1000); // Accumulates an error; for accurate timing, better use millis() / 1000
}
```

At startup, the display shows a greeting text line, and after that only the particular
part of the display where the generated time string goes is updated. Note that once an
hour is reached, the seconds counter has to be reset so that neither the minute cells of
the display nor the 2-byte counter variable overflow.

When assembled, it may look like this:

![An LCD screen working with Arduino](images/lcd-arduino-photo.png)

### 7.8. Solving the "Capture the Flag" task in C++

A more complex example of programming Arduino in C++ can be found in the project that
implements the "Capture the Flag" countdown device, which we discussed in the fourth
lesson.

You can try to program this winner detector:

> **Capture the Flag in C++**
>
> Build the device and write a program for the "Capture the Flag" game that implements the following behavior:
>
> - It counts the game session time (5 minutes by default, set in an interactive menu with
>   the display);
> - It counts the flag holding time for each of the two teams, showing the remaining time
>   and the time "score" of each team;
> - It announces the winner by blinking the corresponding LED and showing the final times
>   of the teams on the display.

You can learn more about a full version of this project on GitHub — [the HSM-Box
project](https://github.com/dralex/hsm-box). In this implementation, the device was built
with 2 LEDs and 2 buttons for choosing the leading team, as well as an LCD display and 3
control buttons. The exterior and interior of the device are shown in the photos:

![The device from the outside](images/hsm-complex-box.png)

![The device from the inside](images/hsm-complex-internal.png)

The program implements the following state machine diagram:

![State machine diagram of the device](diagrams/4/hsm-box.svg)

The diagram uses C++ code implemented in separate modules. In almost every state of the
diagram the display is updated (calls of the `hal_display_…` functions). Note that some
function calls are simplified in the diagram itself: the functions `hal_display_setup`,
`hal_display_game`, and `hal_display_final` are called without the proper arguments.

Let us look in more detail at the code of the module that drives the LCD display
(`display.h`).

The program starts by including the headers with the constants and initializing the
display object `lcd`:

```cpp
#include "constants.h"
#include "errors.h"
#include "LCD_I2C.h"

#define LCD_DEVICE   	0x27
#define LCD_ROWS     	2
#define LCD_COLUMNS  	16

LCD_I2C lcd(LCD_DEVICE, LCD_ROWS, LCD_COLUMNS);
```

The following helper function converts the total number of elapsed seconds `sec` into a
string buffer pointed to by `buffer`. The program has to show time as a string in
different places of the interface, so it is convenient to move this code into a separate
function.

```cpp
void time_to_buffer(char* buffer, int sec)
{
    int min = sec / 60;
    sec = sec % 60;
    snprintf(buffer, 6, "%02d:%02d", min, sec);
}
```

Initializing the display includes turning on the display backlight and showing the start
message:

```cpp
void hal_display_init()
{
    lcd.begin();
    lcd.backlight();
    lcd.clear();
    lcd.print("Game Timer Box");
}
```

The game setup menu lets you set the match time. This function shows the current time in
the standard form:

```cpp
void hal_display_setup(int t, int clear)
{
    char buffer[6];
    if (clear) {
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print("Press 'OK'");
    }
    time_to_buffer(buffer, t);
    lcd.setCursor(0, 0);
    lcd.print("SETUP  ");
    lcd.print(buffer);
    lcd.print(" min");
}
```

The start of the match comes with a separate message:

```cpp
void hal_display_game_start()
{
    lcd.clear();
    lcd.print("Starting MATCH..");
}
```

During the match, the display is regularly updated with the total number of elapsed
seconds and the score in seconds of each team. The interface can show which team is
leading:

```cpp
void hal_display_game(uint32_t t, int red,
                      int green, int player, int clear)
{
    char buffer[6];
    if (clear) {
        lcd.clear();
    }
    time_to_buffer(buffer, (int)t); // harmless for time values <=3600
    lcd.setCursor(0, 0);
    if (player == PLAYER_RED) {
        lcd.print("RED  ");
        lcd.print(buffer);
        lcd.print(" Green");
    } else if (player == PLAYER_GREEN) {
        lcd.print("Red  ");
        lcd.print(buffer);
        lcd.print(" GREEN");
    } else {
        lcd.print("Red  ");
        lcd.print(buffer);
        lcd.print(" Green");
    }
    DEBUG_("Display time: ");
    DEBUG(buffer);
    lcd.setCursor(0, 1);
    time_to_buffer(buffer, red);
    lcd.print(buffer);
    lcd.setCursor(11, 1);
    time_to_buffer(buffer, green);
    lcd.print(buffer);
}
```

The end of the game comes with a separate message:

```cpp
void hal_display_final_start()
{
    lcd.clear();
    lcd.print("MATCH is OVER!!!");
}
```

Showing the game results includes naming the winner and the score of each side:

```cpp
void hal_display_final(int winner, int red, int green)
{
    char buffer[6];
    lcd.clear();
    lcd.setCursor(0, 0);
    if (winner == PLAYER_RED) {
        lcd.print("RED WON!!!");
    } else if (winner == PLAYER_GREEN) {
        lcd.print("GREEN WON!!!");
    } else {
        lcd.print("TIE!!!");
    }
    lcd.setCursor(0, 1);
    lcd.print("R");
    time_to_buffer(buffer, red);
    lcd.print(buffer);
    lcd.print(" vs G");
    time_to_buffer(buffer, green);
    lcd.print(buffer);
}
```

For unexpected situations, error messages can be displayed:

```cpp
void hal_display_error(const char* s)
{
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Error:");
    lcd.setCursor(0, 1);
    lcd.print(s);
}
```

This code illustrates what an LCD display can do to implement a complex user interface. 
Depending on the game state, the display allows the system to show messages to the user and 
receive feedback on how the system is operating.

You can also examine the other source files of this project to see the capabilities of C++ 
for controlling microcontrollers and the digital systems based on them.

## Summary

In this lesson, we studied how the C++ language is used to program Arduino controllers. Real
systems often use peripheral and additional devices, such as an LCD display. The lesson
showed how these devices are built into the work of a digital controller.

The next, final lesson will be about controlling external devices — such as relays and
servos, which let an autonomous system solve real tasks.

## Additional materials

- Samek, M. [Practical UML statecharts in C/C++: event-driven programming for embedded
  systems](https://www.state-machine.com/doc/PSiCC2.pdf). Newnes, 2008.
