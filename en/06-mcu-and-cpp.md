[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 6. How a microcontroller works. The C++ language for programming microcontrollers

This lesson takes a deeper look at how digital electronics and programmable microcontrollers
work, using Arduino as an example. During the lesson you will get to know the system
programming languages C and C++, and in the next lesson you will move on to programming the
Arduino controller.

## Theoretical part

To dive into how the Arduino controller works and to learn the basics of C++, the theoretical
part of the lesson alone is enough. We also recommend doing the practical exercises using free
software—the GNU/Linux operating system and the GNU compilers on the command line.

### 6.1. What is inside a microcontroller

In the lesson "Introduction to digital electronics and microcontrollers" we briefly talked
about digital electronics and how a computer works. Recall that every controller is built on
the same architecture as any modern computer:

![Computer architecture with a bus](images/system-bus.svg)

At the heart of any controller is a bus that carries digital control signals. The bus
connects:

1.  the main digital automaton—the **processor** (CPU, *central processing unit*), which
    executes the program;
2.  **memory**; controllers often use the so-called *Harvard architecture*, in which the
    memory for the loaded program (code) and the memory for working data (variables) are
    physically separate and are often built in physically different ways;
3.  external devices, which are connected through **input/output ports**.

Let us take a closer look at the structure of a simple controller such as the ATmega328P,
which is the heart of the Arduino Uno controller board:

![Structure of the ATmega328P controller](images/atmega328p.png)

On the diagram we see the dashed outline of the chip and the pins available around its
perimeter. But the inside of the microcontroller is much more interesting. The diagram shows
the data bus (DATA BUS), drawn in gray, which connects the processor (AVR CPU) with the ROM
(EEPROM), the timers, the ADC, the interfaces (USART, SPI, TWI), and the ports. The flash
memory and the RAM are connected to the processor separately.

The ATmega328P controller has the following parameters that matter to an engineer or a
programmer:

- **processor word size**—8 bits, i.e. the processor operates on 8-bit numbers (registers,
  arithmetic operations), while AVR instructions are 16 bits long (some are 32 bits);
- **clock frequency**—up to 20 MHz (16 MHz on the Arduino Uno board), that is, up to *20
  million* operations per second;
- **RAM size**—2 KB (2,048 bytes); that is how few memory cells are available to a running
  program (for its variables, etc.);
- **flash memory size**—32 KB (32,768 bytes); there is much more of this memory, and it
  stores the uploaded program with its initial parameters and the Arduino bootloader itself;
- **input/output ports**—23 I/O lines are available for connecting external devices (20 of
  them are brought out on the Arduino Uno);
- **analog-to-digital converter** (ADC)—the controller has 6 inputs (in the Arduino Uno
  version) where it converts the incoming analog signal (a continuously changing voltage)
  into a sequence of digital values; the converter resolution is 10 bits, i.e. the analog
  signal is turned into integers in the range from 0 to 1023;
- **power supply**—the supported range is from 1.8 to 5.5 V; what matters to us is that on
  the I/O ports we work with voltages up to 5 V, and a high signal (`HIGH`) at a digital port
  input/output is about 5 V.

> **Question:** Your program has a 60-byte string buffer, 10 numeric variables of 2 bytes
> each, and a set of 250 numbers, each 4 bytes long. Will this data fit into the memory of the
> Arduino Uno controller?

The structure of the controller looks complicated at first glance, but the controller works
in a rather primitive way. If we look inside the central processor, we will see that at each
moment of time (in electronics this is called a *clock cycle*; cycles follow each other at the
clock frequency, see above) the next instruction, called *machine code*, is fed to the input
of the central processor and decoded. The individual 0s and 1s of this code trigger various
actions inside the processor and, most importantly, change its *state*. For example, as a
result of one instruction the processor sends an address over the bus and waits for the value
of the memory cell at that address to appear on the bus. As a result of another instruction
the processor adds two numbers in its internal memory cells, and so on.

The figure shows how machine code is decoded inside the controller and controls its
operation:

![Control by machine codes](images/machine-codes.png)

So a controller is just a complex state machine that receives instruction codes as input;
like events in HSM, these codes may or may not change the current state of the controller.

Programmers find it inconvenient to work with machine codes, so programming languages were
invented. The most primitive languages, assembly languages, are simply letter notations for
machine codes:

![Assembly language and the corresponding machine codes](images/assembler.png)

On the left is a sequence of machine instructions with operands, and on the right is their
machine code in hexadecimal notation. In AVR most instructions take 2 bytes (some take 4
bytes). By the way, if you want to learn assembly programming, we recommend the wonderful game
["Human Resource Machine"](https://tomorrowcorporation.com/humanresourcemachine), available on
Steam.

Writing programs in assembly is slow and hard. Every action in a program has to be broken
down into elementary instructions such as `MOV` ("put a number into a memory cell"), `JMP`
("jump to the given address"), and so on. That is why programmers started to use high-level
languages, which let them pay more attention to the program logic, and then moved on to
visual languages, in which code is generated from diagrams. Next we will get to know the most
popular languages for programming controllers—C and C++.

### 6.2. High-level programming languages. The C programming language

High-level programming languages, such as C or Python, consist of specially constructed
sentences in an artificial language that vaguely resembles English. Below is an example of a
C program that simply prints the string `Hello, World!` on the screen:

```c
#include <stdio.h>

int main()
{
    printf("Hello, World!\n");
    return 0;
}
```

The C language was created in the second half of the 20th century for programming computers
built on different central processors and architectures. The idea of the language was that
you could write a program once and then reuse it without changes on many computers with
different architectures and, accordingly, different machine codes. So once you have written C
code for Arduino, you can use the same program no matter which controller is on your board.
Many programs and operating systems have been written in C, the best known of them being UNIX
and GNU/Linux. Anyone can study the C source code of GNU/Linux.

Making programs portable requires a special way of working: writing a program in C involves
several stages.

![Stages of turning a program from source code into an executable file](images/compilation.svg)

First, the programmer *writes the program text* (the code) and saves the source files to
disk. A program may consist of several modules located in different files. Traditionally, C
uses files with the extensions `.h` (headers) and `.c` (program texts). Besides the code
files, you may need settings files or build instructions (for example, a `Makefile` or `cmake`
configuration files).

Then the programmer needs to *compile the program*, that is, turn the C source code into a set
of machine codes for the chosen hardware platform. This means that the same program for
Arduino, for a smartphone, and for a PC running Windows or GNU/Linux has to be compiled
separately for each of them. During the build, additional code may be generated according to
given rules, and previously compiled code of the required libraries may be added to the
program (this is called linking). The result is an executable file that can be run.

When programming controllers, there is usually one more intermediate step before the program
can be used: uploading the *firmware* to the controller. Firmware is specially packed
executable code that is automatically loaded and starts running when the controller is
switched on.

Next we will look at the C programming language in more detail, write our first program,
compile it, and run it.

## Practical part

For the practical part you will need a command line and the `gcc` compiler. We recommend
using the GNU/Linux operating system or WSL for Windows.

### 6.3. An example of a C program

C has all the elements of popular high-level languages. You can declare variables and do math
operations, control the flow of the program with conditions and loops, and structure the
program with callable functions and modules. Let us look at a simple example of a program
typical for controller programming.

> **Smart greenhouse simulator**
>
> Write a C program that simulates the control of a smart greenhouse by opening and closing
> the windows depending on the time of day.

Imagine that a C program has to control a smart greenhouse and open and close the windows
depending on the time of day: in the morning the windows should open, and for the night they
should close. We will tell day from night by the value of the light sensor (see the previous
lesson). The state machine diagram for controlling the greenhouse is shown in the figure:

![State machine diagram for controlling the smart greenhouse](diagrams/6/greenhouse-sm.svg)

Let us try to write and run a C program without a real controller for now, running the
program on the command line. You can write the program code in any text editor you like. We
will start the program with two functions that replace the interaction with the real
greenhouse hardware:

```c
#include <stdio.h>
#include <math.h>

#define DAY_LIGHT 300
int timer = 0;

/* the function virtually opens and closes the window */
void set_window(int open)
{
    if (open) {
        printf("Time %d: Window opened!\n", timer);
    } else {
        printf("Time %d: Window closed!\n", timer);
    }
}

/* the function returns a virtual light level */
int get_light()
{
    float s = sin((float)timer * M_PI / 180.0);
    return (int)(1000 * s * s);
}
```

At the very beginning of the program we include the libraries we need: standard text
input/output and math.

Before the functions are defined, the constant `DAY_LIGHT` and the integer variable `timer`
are declared. They will come in handy later. You can also see comments in the program—they
are marked with the symbols `/* … */` and contain explanations of the code.

The first function takes an argument and simply prints text messages. The second function
takes no arguments but returns an integer. In C a function is defined as follows:

```c
return_type function_name(type1 argument1, ...)
{
    statements inside the function, separated by ;
    [return return_value;]
}
```

Every function has a name, which must be unique within the program (within the module for
functions marked with the `static` keyword). Functions should return values (yes, just like in
math), and the type of the value returned by the function is given when the function is
defined. The result of the function is then returned with the `return` statement, and the
function stops executing at that moment. The exception is a function defined with the empty
type (`void`): it does not return any particular value.

Functions can have arguments; then the function definition lists them with their types,
separated by commas. A function may have no arguments; then the parentheses stay empty.

Functions are needed to perform some actions, which are described in the body of the function
enclosed in curly braces (`{}`). Each action is described by a statement, which must end with
a semicolon (`;`).

Functions can call functions; in that case the function name is followed by its arguments in
parentheses, separated by commas.

In the example above, the first function calls the standard function `printf`, which prints
the string given in parentheses. In C, strings are written in double quotes. At the end of the
string there is the special character `\n`, which means "move the cursor to a new line". The
variable `timer` is passed to `printf` as the second parameter, and its value replaces the
special code `%d` that appears earlier in the string. So the message about opening or closing
the window will come with the current time.

The `set_window` function is written so that the printed string depends on its argument: if
you pass `1` or any non-zero value as the `open` argument, it prints that the window is open,
otherwise that it is closed. In C, the `if` statement treats a zero value of the argument as
`FALSE` and any non-zero value as `TRUE`.

The second function is more interesting: it returns the result of a calculation. The
calculation is done in two steps. In the first step, the variable `s`, which holds a
fractional number, is assigned the sine (a call of the standard function `sin`) of the global
variable `timer` converted from degrees to radians (i.e. multiplied by the constant pi and
divided by `180`). Then the resulting value is squared and multiplied by `1000`, after which
it is converted to an integer and returned as the result of the function.

The graph below shows what values this function takes depending on the value of the variable
`timer`. The function oscillates in the range from `0` to `1000`, with the maximum at `90`,
`270`, and so on:

![Light level over time](images/time-light-graph.png)

In fact, with this function we have created a simulation of changing light, which lets us test
the program if the variable `timer` keeps growing. By comparing the result of the
`get_light()` function with the constant `DAY_LIGHT`, we can detect the start of day and
night.

> **Question:** Study the light graph simulated in the program. How many times will the state
> machine go from the "Day" state to the "Night" state during 300 seconds of the program's
> operation?

If we redraw the state machine diagram using the functions we have written, we get the
following:

![State machine diagram for controlling the smart greenhouse in C](diagrams/6/greenhouse-c.svg)

Before we bring this state machine "to life", let us deal with one more very important concept
of C and C++, which makes these languages very convenient for programming controllers and at
the same time is called their curse. We are talking about *pointers*, that is, the ability to
store the address of other memory cells in memory and to access them.

The memory of a computer or controller is organized as a large set of cells, each of which
stores a single byte of information. Each such cell has its own sequence number, or *address*.
In the figure below, memory is shown in rows of 16 bytes, and each cell has a 2-byte address
written in hexadecimal notation.

![Pointers in C and C++](images/pointers.svg)

When you declare a variable in a program, the compiler substitutes the address where that
number or string is located every time the variable is used. For example, the variable `timer`
will have the address `0x1012` (by the way, this is exactly how you write a hexadecimal number
in C—with the `0x` prefix). This way the programmer does not have to think about where exactly
the loader or the operating system will place the variable.

In the memory of the ATmega328P microcontroller used in the Arduino Uno, data is stored from
the least significant bytes to the most significant ones (the so-called little-endian order),
so the number `511` (or `0x1ff` in hexadecimal) is stored as 2 consecutive bytes `ff` and
`01`.

But what if you want to store the address itself in a variable? That is possible, because an
address is just another number. Moreover, you can then request the data located at this
address and do any arithmetic operations with the address. Such a variable, which stores the
address of another variable, is called a *pointer*. In the figure above, the variable `t`
stores the address `0x1012` of another variable as a number. Thanks to the special declaration
(`int*`), the compiler knows that this is not just an integer in memory but a pointer to a
variable holding an integer in memory.

In C and C++ the following expressions are used to work with pointers:

| **Pointer operation** | **C/C++ notation** | **Example** |
|----|----|----|
| Declaring a pointer variable | The `*` sign after the type name when declaring the variable | `int* t;` |
| Initializing with a non-existent address | Assign the constant `NULL` to the pointer. This is usually done for pointers that are temporarily unused | `int* t = NULL;` |
| Getting the address of another variable | The `&` sign before a variable name returns its address in memory | `t = &timer;` |
| Getting the contents of the memory cell the pointer points to | The `*` sign before the pointer name returns the value in memory at this address or lets you write a new value at this address | `count = *t;`<br>`*t = 20;` |

The difficulty of working with pointers is that accessing a wrong address can cause a critical
error. For example, if you run the following code:

```c
int *t = NULL;
...
int a = *t;
```

In this case the compiler may not report any error when building the program, while at run
time, at the expression `*t`, the program will suddenly stop or, what may be even worse, the
variable `a` will get an undefined value.

> **Question:** How many bytes are needed to store the decimal integer 60,200 in memory? How
> will this number be stored, byte by byte, in the memory of the Arduino controller?

Where are pointers used most often? Imagine that we need not only to pass an argument to a
function but also to change the value of the passed variable. Compare two ways of defining
and calling a function:

```c
/* 1: defining a function with a number argument */
void next_number(int a)
{
    a++;
}
/* calling the function */
int x = 5;
next_number(x);
/* after the call, x == 5 */
/* 2: defining a function with a pointer-to-number argument */
void next_number_ptr(int* a)
{
    (*a)++;
}
/* calling the function */
int y = 5;
next_number_ptr(&y);
/* after the call, y == 6 */
```

In the first function, the argument—an integer variable—is increased by 1. But this does not
affect the value of the passed variable `x`, because when the function is called, the value of
`x` is copied into the variable `a`. If we use a pointer instead, as in the second example,
the address is copied into the function, so we can directly change the contents of the memory
cells where the variable `y` is located.

Now all that is left is to implement the main loop that drives the state machine. Let us add
the following `main` function:

```c
/* continuation of the program */
#include <unistd.h>

/* increment the counter and wait a second */
void next_second(int* time)
{
    (*time)++;
    sleep(1);
}

#define STATE_INIT  0
#define STATE_DAY   1
#define STATE_NIGHT 2

int main(int argc, char** argv)
{
    int state = STATE_INIT;

    timer = 0;
    while (timer < 300) {
        /* this loop runs once a second */
        switch (state) {
        case STATE_INIT:
            state = STATE_DAY;
            set_window(1);
            break;
        case STATE_DAY:
            if (get_light() < DAY_LIGHT) {
                set_window(0);
                state = STATE_NIGHT;
            }
            break;
        case STATE_NIGHT:
            if (get_light() > DAY_LIGHT) {
                state = STATE_DAY;
                set_window(1);
            }
            break;
        default:
            printf("Unknown state %d!\n", state);
            return 1;
        }
        next_second(&timer);
    }
    return 0;
}
```

Every C program must have a `main` function: program execution starts with it. In this
function we have implemented the main while loop, which runs until the value of the variable
`timer` reaches `300`.

At the end of the loop we call the special function `next_second`, which pauses for `1` second
and increases the variable `timer`, passed by pointer, by `1`. The program should run for only
`300` seconds (unless you interrupt it earlier by pressing `Ctrl+C`). The operating system
passes arguments to the main function: their number and the array of argument strings are
passed in the variables `argc` and `argv`. But we will not need them in this program.

In the body of the loop there is the `switch` selection statement, which performs actions and
checks depending on the value of the variable `state`. You can see that for each state the
guard conditions are checked and, when they are met, the state changes together with the entry
and exit actions.

We had to add the state constant `STATE_INIT` to implement entering the initial state on the
diagram.

Next we will try to compile and run this program on the command line.

### 6.4. Working with the compiler on the command line

Let us try to compile the program by running the compiler on the command line. The GNU/Linux
operating system is convenient for working on the command line; Mac OS X or the WSL subsystem
in Windows will also do. Otherwise, to build the program you will have to install a
development environment such as Visual Studio or MinGW + VS Code.

Suppose you saved the program in a file named `cleverfarm.c`. Then you can compile and link it
into an executable file with the following command:

```sh
$ gcc -Wall -o cleverfarm cleverfarm.c -lm
```

The `gcc` command runs the GNU C Compiler—probably the most widely used C compiler in the
world today, part of the GNU free software collection and of the GNU/Linux operating system.
Several parameters are passed to the command:

- `-Wall` tells the compiler to check the code more thoroughly and to print warnings about
  possible errors and incorrect code;
- `-o cleverfarm` gives the name of the future executable file;
- `cleverfarm.c` gives the name of the file to compile;
- `-lm` links the math library; this is needed because we used the `sin` function from it.

When you run the command, you may get warnings and error messages, or you may get no message
at all. The latter means that everything is fine: in UNIX and GNU/Linux programs by convention
do not say anything unnecessary, so no output usually means success.

A typical compiler error message looks like this:

```text
cleverfarm.c: In function ‘main’:
cleverfarm.c:50:26: error: expected ‘;’ before ‘break’
   40 |         	set_window(1)
      |                      	^
      |                      	;
   41 |         	break;
      |         	~~~~~
```

In this case the programmer forgot to put `;` after the statement on line 40 of the
`cleverfarm.c` program. This is easy to fix.

When everything has worked, you can run the program with the command:

```sh
$ ./cleverfarm
```

What output did you get? What does it start with?

The output of the program looks like this:

```text
Time 0: Window opened!
Time 1: Window closed!
Time 36: Window opened!
Time 145: Window closed!
Time 216: Window opened!
```

You can see that the program starts with a couple of messages that look strange at first
glance, and then settles into the basic sequential logic—it works correctly according to the
graph of the function we showed above.

> **Question:** Why do you think the program produced this output, and how is it related to
> the original state machine diagram we proposed?

We have got to know the simplest features of the C language. In fact, it is a very powerful
language that lets you create fast and elegant programs. At the same time, C is one of the
hardest languages to write and debug programs in: one small mistake, say, accessing a
non-existent memory address, is enough for the program to cause a system exception and stop
running. That is why other popular languages, such as C++, started to replace C for writing
application programs.

### 6.5. The C++ programming language. Object-oriented programming

The C++ language was proposed as an improvement of C that keeps all its flexibility and other
strengths. The name C++ contains a pun that programmers love: the `++` operator in C means
"increase the value of a variable by 1". One of the most important extensions in C++ was
support for *object-oriented programming* (OOP). This popular programming style is based on
defining *objects* and *classes* of objects that store all the necessary information about
themselves, change when special action functions are called, interact with each other this
way, and maintain their internal state. Thanks to OOP, programmers can represent the whole
programmed world as objects and their interactions.

Let us try to "translate" our greenhouse state machine diagram into the language of OOP as
implemented in C++:

![State machine diagram for controlling the smart greenhouse in C++](diagrams/6/greenhouse-c++.svg)

What has changed in this diagram? Controlling the window and getting information from the
sensor are now "packed" into function calls of the objects with the same names, `window` and
`light_sensor`. In C++ you can call predefined functions (or, as they are called in C++, class
*methods*) of objects with the dot symbol (`.`), or with the arrow (`->`) if we call them
through a pointer to the object.

Now let us create a new program, this time in C++, that implements the same functionality.
First, we will write the first part of the program, moving the smart greenhouse functions into
classes:

```cpp
#include <cstdio>
#include <cmath>

// window control class
class Window {
public:
    Window(const int* t):
           time(t) 
    {
    }

    void open()
    {
        printf("Time %d: Window opened!\n", *time);
    }

    void close()
    {
        printf("Time %d: Window closed!\n", *time);
    }
    
private:
    const int* time;
};

// light sensor class
class LightSensor {
public:
    const int DAY_LIGHT = 300;

    LightSensor(const int* t):
        time(t)
    {
    }
    
    bool is_day()
    {
        return get_level() > DAY_LIGHT;
    }
    bool is_night()
    {
        return get_level() < DAY_LIGHT;
    }

private:
    int get_level()
    {
        float s = sin(float(*time) * M_PI / 180.0);
        return int(1000 * s * s);
    }
    const int* time;
};
```

Let us look at how this program differs from the C program.

At the beginning of the program the required libraries are included as well: standard
input/output and math. In C++ the header names of the standard libraries may differ. You may
also notice that C++ has single-line comments marked with two slashes `//` (this kind of
comment has also been available in C since the C99 standard).

Before using objects in C++, you first need to define a class of objects—in fact, to define
your own complex data type with the word `class` and the class name. A class can contain
internal constants and variables as well as functions, or methods, which can access not only
their arguments but also the constants and variables described in the class.

The description of the first class, `Window`, starts with a special function whose name is the
same as the class name. This is the constructor, the function that is called when an object is
initialized. In this case the constructor stores locally a *pointer* to the variable holding
the current time. In C++, as in C, pointers are marked with an asterisk (`*`) after the type
name and are used to work with variables located directly in memory rather than with their
temporary copies. The keyword `const` shows that objects of the `Window` class will only read
the data via the pointer; if the programmer tries to change it by mistake, a compilation error
will occur.

A constructor can use a special form of initializing the object's own variables: a
comma-separated list of variable initializations after the constructor name, the parentheses
with arguments, and a colon: `: time(t)`.

C++ introduced a separate type for logical variables, `bool` (now also available in C), which
can take the values `false` or `true` and, of course, can be used in the conditions of `if` or
`while` statements.

In a C++ class description you can set the visibility of variables and methods. Variables and
methods after `public:` can be accessed from other objects and functions. On the contrary,
everything given after `private:` can be used only inside the methods of the class. So the
calculation of the light level was moved into a private method, which is called in the public
methods `is_day()` and `is_night()` that are accessible from outside.

All that is left is to implement the state machine control and the program start in C++:

```cpp
// continuation of the program

const int STATE_INIT = 0;
const int STATE_DAY = 1;
const int STATE_NIGHT = 2;

// state machine class
class StateMachine {
public:
    StateMachine(const int* t, Window* w, LightSensor* ls):
                 state(STATE_INIT), time(t), window(w), light_sensor(ls)
    {
    }
    
    void step_sec()
    {    
        switch (state) {
        case STATE_INIT:
            set_state(STATE_DAY);
            window->open();
            break;
        case STATE_DAY:
            if (light_sensor->is_night()) {
                window->close();
                set_state(STATE_NIGHT);
            }
            break;
        case STATE_NIGHT:
            if (light_sensor->is_day()) {
                set_state(STATE_DAY);
                window->open();
            }
            break;
        default:
            throw "Unknown state!";
        }
    }
    
private:

    void set_state(int s) { state = s; }

    int state;
    const int* time; // not used at the moment, but may come in handy
    Window* window;
    LightSensor* light_sensor;
};

#include <unistd.h>

int main(int argc, char** argv)
{
    int timer = 0;
    Window window(&timer);
    LightSensor sensor(&timer);
    StateMachine sm(&timer, &window, &sensor);
    
    while (timer < 300) {
        // this loop runs once a second
        try {
            sm.step_sec();
        } catch(const char* e) {
            printf("Error in the program: %s\n", e);
            return 1;
        }
        sleep(1);
        timer++;
    }
    return 0;
}
```

The state machine control code has been moved into a class description that is already
familiar to us—`StateMachine` for the state machine. An interesting new feature here is the
`throw` construct, the C++ way of handling errors neatly, which is called exceptions. At any
moment the program can "throw" an exception using the `throw` operator with some argument.
This is similar to events in a state machine, which can be caught and handled at some higher
levels. The program stops executing at the point where the exception is thrown. The exception
is then handled in the code `try { ... } catch(...) { ... }`.

C++ programs also use the `main` function. In this case the `main` function contains the
declaration of the variable `timer` with the global time in seconds, the declarations of the
window, light sensor, and state machine objects, and the basic program loop.

Let us try to compile the program by running the C++ compiler on the command line. Suppose you
saved the program in a file named `cleverfarm.cpp`. Then you can compile and link it into an
executable file with the following command:

```sh
$ g++ -Wall -o cleverfarm++ cleverfarm.cpp
```

The `g++` command runs the GNU C++ Compiler, part of the GNU free software collection and of
the GNU/Linux operating system. Several parameters are passed to the command:

- `-Wall` tells the compiler to check the code more thoroughly and to print warnings about
  possible errors and incorrect code;
- `-o cleverfarm++` gives the name of the future executable file;
- `cleverfarm.cpp` gives the name of the file to compile.

When you run the command, you may again get warnings and error messages, or you may get no
message at all if there were no errors. Now you can run the new program with the command:

```sh
$ ./cleverfarm++
```

This program produces exactly the same output as the C program, just as we expected.

> **Question:** Imagine that you have to program the movement of a robot in a warehouse in
> C++. What objects and classes of objects would you describe in your robot control program?

## Summary

In this lesson you got to know the structure of a microcontroller more deeply using Arduino as
an example, and you saw what the C and C++ languages can do for writing simple control
programs based on state machine logic. We recommend practicing by writing your own simple
programs and compiling them on the command line before moving on to programming Arduino.

In the next lesson we will move on to the theory and practice of using the C++ programming
language to control the Arduino controller.

## Additional materials

- B. Kernighan, D. Ritchie. *The C Programming Language*. 2nd ed. Moscow: Williams, 2016
  (Russian edition).
- B. Stroustrup. *Programming: Principles and Practice Using C++*. Moscow: Williams, 2015
  (Russian edition).
