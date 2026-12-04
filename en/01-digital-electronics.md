[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 1. Introduction to digital electronics and microcontrollers

This lesson opens a series of lessons about digital devices and how to control them by
programming. Digital devices are at the heart of robots and drones, smart homes and smart
farms, medical equipment, and even spacecraft. Thanks to ready-made controllers and visual
programming, controlling such devices is much easier than it may seem.

## Theoretical part

If you want to get acquainted with controller programming and take the lessons online, you
can study only the theoretical part of the lesson.

### 1.1. The invisible helper

Most people today live in an *inexplicable world*. For them, everyday things often seem to
happen by themselves—the phone charges from a wall socket, the robot vacuum cleaner cleans
the right part of the apartment, the kettle switches off when the water boils, the
intercom door opens with a magnetic key. Often a person realizes that they have no idea
how all this works only after leaving the city.

![Robot vacuum cleaner](images/robot-hoover.png)

Electronics appeared in the 20th century and became the basis of everything around
us—from the smoke detectors on the ceiling to the computer screen. Building electronic
devices and programming them lets us look "under the hood" of the smart devices around us,
stop seeing magic in them, and instead rely on engineering and understand how they work.

> **Question:** How many electronic components do you think an ordinary smartphone
> contains? Guess the approximate order of magnitude.

Modern electronics is very complex—a small smartphone "hides" *thousands* of electronic
components and *billions* of logic circuits. If a phone were assembled from simple radio
parts—like the first computers—it would take a whole city to hold it.

![Inside a smartphone](images/phone.jpg)

But we can understand how digital devices work and how they are programmed and used by
examining simple circuits and examples. In this lesson, we will learn to make the
invisible visible and get acquainted with the basics of electronics and smart device
programming.

### 1.2. Getting to know how computers and microcontrollers work

Modern technology is strikingly different from its predecessors. The first computers,
which appeared in the mid-20th century, were huge—they took up entire rooms and weighed
tens of tons, and the punched cards for calculations were changed by hand by typists.

![The first computers](images/first-computer.jpg)

Today, powerful laptops weigh about two kilograms, are easy to carry, and run on battery
for more than ten hours. These changes became possible because components became many
times smaller—for example, modern transistors are smaller than a human erythrocyte (red
blood cell).

![A personal computer—a laptop](images/notebook.png)

The smart systems around us share a common principle and architecture introduced back in
the mid-20th century by John von Neumann: a computer is controlled by a program made of
separate instructions, which is stored in the main memory together with the data, and the
input and output ports not only provide access to long-term storage or the network, but
also make it possible to control any external devices.

![Von Neumann architecture](images/architecture.png)

Thanks to advances in science and technology, computers with this or a similar
architecture (for example, the Harvard architecture, which we will discuss in the sixth
lesson) fit into a tiny chip—a *microcontroller*. Microcontrollers, like computers, are
*universal* control devices and are used in more complex electronic circuits and devices.
We will learn to control various devices and processes with microcontrollers, but first
let's talk about how electronic devices work and what makes them work.

### 1.3. How electronics works

Electronics is based on the laws of physics and the practice of electrical engineering: a
change in the voltage level in a wire or in a track of a circuit board is a signal to act
for the microcontroller and the program inside it. The input and output ports of a
microcontroller control complex systems by representing voltage changes in the circuit as
digital sequences of 0s and 1s.

![Digital signal](images/digital.png)

A digital signal in a conductor is tied to a certain *clock frequency*—how often we can
change the digital value when transmitting data.

Any controller has to control something by supplying current or digital signals to
external devices. Let's try to figure out how electronic circuits are built by assembling
a simple device that controls an LED.

Let's look at an example of the simplest circuit that connects an LED to a power source on
a breadboard. The figure shows a simple electrical circuit:

![Electrical circuit with an LED](images/circuit-led.png)

In the circuit, the LED is connected to a power source (a 9 V "Krona" battery, the
Russian name of the PP3 type) through a button and a resistor (1 kΩ), which is needed to
limit the current flowing through the LED. When the button is pressed, the circuit closes,
current flows through it, and the LED lights up.

To move from "manual" control of the LED with a button press to smarter system behavior,
we will have to get to know the microcontroller and its programming better.

### 1.4. The Arduino microcontroller

The arrival of the Arduino controller (microcontroller board) opened an era of easy access
to building and programming smart devices. Arduino is an open project that combines
hardware (a line of boards, the most common of which is the Arduino UNO based on Atmel AVR
microcontrollers) and software—the Arduino IDE development environment (*Integrated
Development Environment*, or *IDE*), compilers, and so on. Thanks to its openness, the
Arduino board has become the de facto standard for many simple microcontrollers—both
Russian and foreign.

![Arduino controller layout](images/arduino.svg)

The figure shows a controller compatible with the Arduino UNO. Besides the microcontroller
chip, the Arduino board has extra contacts (ports) for connecting external devices, power,
or a computer, as well as service LEDs and a reset button. This makes the board universal
and easy to connect to a breadboard to assemble simple circuits without soldering.

In this lesson, we will build electronic circuits on a breadboard connected to an Arduino
controller and study the programming of electronic systems.

For the microcontroller to really control our system, we have to give it instructions in a
special machine language. Such languages do not allow double meanings, so the system knows
exactly what work to do. Fortunately, modern programmers do not need to learn the
computer's machine language—it is enough to use a programming language that is compiled
into an executable file or firmware containing the executable program in machine code.

In the next section, we will learn more about programming languages.

### 1.5. Programming microcontrollers with state machines

There are over 7,000 natural languages and about 9,000 programming languages in the world.
And while the diversity of human languages is declining, the number of programming
languages, on the contrary, keeps growing. Although only [ten key
languages](https://www.tiobe.com/tiobe-index/) are used for most tasks—for scientific data
analysis, building websites, software maintenance, and so on—new research and experimental
languages appear every year.

In this lesson, we will take our first steps in programming microcontrollers with **state
machine diagrams** (*statecharts*).

To do this, let's look at a new task about an LED:

> **Blink an LED**
>
> Draw a state machine diagram in which the LED blinks periodically: it turns on, turns off
> after a second, then turns on again, and so on.

Note that in this task the LED turns on and off not when a button is pressed, but on a
timer—a small but sure step toward autonomous operation of the device.

We will learn more about the state machine language in the next lessons. But at this stage
it is important to note that it is a visual language—state machines are described with
**diagrams**. To draw a diagram, you first need to answer a few questions:

1.  What operating modes does the device have? What does the device do for a long time?
2.  When does the system switch from one operating mode to another?

Let's draw a sketch for our task that answers these questions:

![LED modes](images/led.jpg)

*Labels: ВЫКЛ — Off; ВКЛ — On; 1с — 1 s.*

The LED works in two modes—when it is off and when it is on, and it switches between them
once a second. Now we need to turn this sketch into a stricter diagram, which is drawn
according to certain rules:

![Two LED states](images/led-states.jpg)

*Labels: ВЫКЛ — Off; ВКЛ — On; entry / выключить светодиод — entry / turn the LED off;
entry / включить светодиод — entry / turn the LED on.*

Operating modes are shown as rectangles with rounded corners, and the commands inside are
written in the format `entry/` (on entry) and `turn the LED off/on`.

> **Question:** Compare the sketch and the diagram—what is the diagram missing to match the
> task?

The condition for changing the mode is missing—an explanation of when to change the state
of the LED! In state machine diagrams, events are placed on the arrows. We have also added
an entry marker (the so-called initial pseudostate) to the diagram—a filled circle whose
arrow shows which mode the device starts in.

![A simple state machine diagram drawn by hand](images/simple-led.jpg)

*Labels: ВЫКЛ — Off; ВКЛ — On; entry / выключить светодиод — entry / turn the LED off;
entry / включить светодиод — entry / turn the LED on; 1с — 1 s.*

![A simple state machine diagram](diagrams/1/simple-diod.svg)

Drawing a diagram on paper helps to get your thinking going and to better understand how
the system works. But it is important to remember that every language has its own
development environment where you can edit and debug code.

In the practical part of the lesson, we will try to move this diagram into the **Cyberiada
IDE** development environment and build a working device on a breadboard.

## Practical part

For the practical part, you can use any available electronics kit based on the Arduino
controller, or the controller itself with simple electronic components. You can also use
the Cyberiada IDE editor to learn how to work with diagrams, and online Arduino simulators
to build your first electronic circuits.

### 1.6. Assembling the circuit

The task for the practical part:

> **Blink an LED (practice)**
>
> Write a program in the HSM language in which the LED blinks: it turns on, turns off after
> a second, then turns on again, and so on. Check that the program works correctly with an
> Arduino microcontroller and a breadboard.

To solve the task, let's build a circuit in which an LED with a resistor is connected to
the Arduino controller. For this, we will need:

- Arduino UNO microcontroller;
- 220 Ω resistor;
- LED;
- male-to-male jumper wires;
- breadboard.

Before building the circuit with the controller, let's get to know the **breadboard**,
which makes it easy to connect electronic components to each other and to the controller
and to build complex circuits without soldering.

![Breadboard](images/breadboard.png)

Inside, a breadboard is a set of horizontal strips—the power rails (usually marked with
red and blue lines)—and vertical strips that are used to connect components.

![Inside a breadboard](images/breadboard-inside.png)

The figure shows how the simple LED circuit discussed above can be assembled on a
breadboard with the components connected. The power source (battery) must be connected to
the power rails of the breadboard. When connecting the LED, it is important not to mix up
its leads—the anode (the long lead, connected to **+**) and the cathode (the short lead,
connected to **-**). If the circuit is assembled correctly, the LED should light up when
the button is pressed.

![Connecting an LED on a breadboard](images/led-breadboard-scheme.png)

Now we can build a circuit in which the LED is controlled by the controller rather than by
pressing a button:

![Connecting an LED to Arduino](images/led-arduino.png)

The figure shows how to connect an LED placed on the breadboard together with a 220 Ω
resistor. Pay attention to how the LED leads are connected—the anode to digital port 2 of
the controller, and the cathode to ground. This connection lets the program apply a high
or low voltage to digital port 2 and thus turn the LED on or off.

Now we can move on to programming the Arduino controller in practice.

### 1.7. Getting to know the Cyberiada IDE

The Cyberiada IDE is a free, open-source Russian development environment for programming
smart systems with *state machines*. You can install the editor by downloading it from
[this link](https://method.insitulab.pro/cyberiada) (page in Russian).

![Cyberiada IDE interface](images/cyberiada-ide.png)

When you create a document, you need to choose a platform (because the Cyberiada IDE is
designed to work with different platforms). Press the **Create…** button (*Создать…*) and
choose the platform you need—Arduino UNO.

![Choosing the controller](images/cybide-controller.png)

The platform contains a set of ready-made components, so to solve the task we will not
need to know special commands and software modules, which will be shown as icons in the
diagram.

### 1.8. Programming in the Cyberiada IDE

#### Step 1. Adding components

First, add the components that the future program will use—an LED and a timer. In the
left sidebar, click the plus next to the **Components** label (*Компоненты*) and choose
**LED** (*Светодиод*) in the drop-down list. In the form, enter a convenient **Name**
(*Название*), for example "LED" (the screenshots show *Светодиод*), and be sure to specify
the connection **Pin** (*Пин*)—pin 2. Add the **Timer** component (*Таймер*) in the same
way.

![Adding a component](images/cybide-menu-components.png)

![Component description](images/cybide-component.png)

Now the left panel should show the added components:

![Component list](images/cybide-menu-components-2.png)

#### Step 2. Creating the key states

The program will have two states (or modes)—when the LED is not lit and when it is lit. To
create the first state, double-click an empty spot on the screen. Then click the pencil
icon in the right corner of the new state and rename the state to `Not lit`.

![The "Not lit" state](images/led-state-off.png)

Now add the action that turns the LED off: double-click the state and press **+**.

![Adding an action](images/cybide-add-action.png)

Then press **+** once more next to the **Do** label (*Делай*). Choose the LED component and
the **Turn off** action (*Погасить*). As the second action, let's start the timer—the
Timer component, the **Start** action (*Старт*), the **Interval** (*Интервал*) "1000"
(measured in milliseconds).

![LED actions](images/cybide-led-action.png)

![Timer actions](images/cybide-timer-action.png)

After choosing the actions you need, press the **Save** (*Сохранить*) and **Close**
(*Закрыть*) buttons.

![The "Not lit" state with actions](images/led-state-off+actions.png)

In the same way, create the `Lit` state and add only the command that turns the LED on
(**Turn on**, *Зажечь*). We do not start the timer again, because in the Cyberiada IDE the
timer is periodic—it is enough to start it only once, and then it fires every chosen
interval.

![The "Lit" state](images/led-state-on.png)

#### Step 3. Connecting the states with transitions

Now let's set the rules for switching between the two states—transitions with events.
Click the `Not lit` state, drag the white plus at the bottom, and pull the arrow to the
`Lit` state. In the window that appears (**Transition editor**, *Редактор перехода*),
choose the Timer component and the **Timeout** event (*Тайм-аут*); you do NOT need to add
conditions or actions. Press the Save button.

![Transition editor](images/cybide-add-transition.png)

![The first timer transition](images/led-transition-1.png)

Add the same transition from the `Lit` state to the `Not lit` state.

![The second timer transition](images/led-transition-2.png)

The program is ready! Now we need to upload it to the Arduino correctly.

#### Step 4. Flashing and testing the program

Connect the Arduino to the computer and upload the firmware from the program file in the
Cyberiada IDE editor:

1. Open the **Compiler** section (*Компилятор*) in the top panel
![Choosing compilation](images/cybide-menu-compiler.png) and
compile the program with the **Compile** button (*Скомпилировать*):

![Compilation parameters](images/cybide-compiler-parameters.png)

2. Then open the **Flasher** section (*Загрузчик*) in the top panel
![Choosing the flasher](images/cybide-menu-flasher.png).

Flasher parameters:

![Flasher parameters](images/cybide-flasher-parameters.png)

3. Press the **Connect board** button (*Подключить плату*) and choose the device you need
from the list:

![Choosing a device](images/cybide-flasher-connect.png)

4. Press the blue **Flash** button (*Прошить*):

![Flash button](images/cybide-flasher-flash.png)

5. Wait for the flashing confirmation in the **Action log** (*Журнал действий*)

6. Check that the program works correctly—the connected LED will turn on and off once a
second.

## Summary

In this lesson, we got acquainted with digital devices, our first electronic circuits, the
breadboard, and the Arduino controller, which can be programmed with state machine
diagrams.

In the next lessons, we will study state machine diagrams for programming controllers in
more detail, learn to use Arduino controllers to create a wide variety of devices, and
develop our own programs as state machine diagrams.

## Additional materials on the topic

- [Introductory course in digital electronics "Basics of circuit design"](https://platform.kruzhok.org/tpost/axxie2oba1-osnovi-shemotehniki)
  (in Russian)
- The module ["From programming to
  cyber-physics"](https://tutor.lektorium.tv/programmirovanie-avtonomnyh-sistem/ot-programmirovaniya-v-igre)
  of the online course "Programming autonomous systems using the game 'Berloga: Apiary
  Defence'" (in Russian)
