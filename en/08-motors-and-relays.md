[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 8. Controlling external devices: using motors and relays

This is the final lesson of the course. In this lesson you will reconstruct the logic of how state
machines run, practice the key concepts of state machines (process, state, event, and
others), and connect the control of an autonomous system with the physical processes in
the surrounding world that the system has to take into account in its work. In the
practical part we will build a prototype of a greenhouse that waters its plants.

## Theoretical part

### 8.1. The smart greenhouse as a cyber-physical system

In the previous lessons (see [Lesson 6 "How a microcontroller works. The C++ language for
programming microcontrollers"](06-mcu-and-cpp.md)), we used the smart greenhouse as an
example for writing a simple program that transitions between the day and night modes.
However, growing crops properly requires a much more complex system made of various
autonomous modules, each with its own function: measuring the environment, controlling
pumps, and so on.

Such systems, which digitally control processes in the physical world, are called
**cyber-physical**. Cyber-physical systems have a number of characteristics shown in the
diagram below:

![Characteristics of a cyber-physical system](images/cybphy-systems.png)

Every cyber-physical system — and the smart greenhouse is no exception — is created and
programmed on the basis of a particular view of the world or, in scientific terms, an
*ontology*. Depending on the ontology, a programmer may create completely different
control programs.

For example, in agriculture we can see two diametrically opposed approaches 
that require very different control systems:

- **Industrial agriculture**, where we need to minimize the variety of living species in
  the area so that no pests or pathogenic bacteria bother the plant. Such a system is
  judged by the biomass it produces.
- **Nature-aligned agriculture**, or *permaculture*, where people grow plants by
  recreating natural ecosystems: for example, they plant several varieties of the same
  plant together and attract natural pest fighters such as birds.

Let us take the smart greenhouse as an example and describe its control with a state
machine.

### 8.2. Infographic of the smart greenhouse operation

**Figure A** shows a diagram of the smart greenhouse:

![A. Diagram of the smart greenhouse](images/greenhouse.svg)

The smart greenhouse is controlled by an autonomous system that relies on data from a
thermometer, a light sensor, and a soil moisture sensor. The system controls ventilation
and soil watering, providing the right conditions for growing the crop.

> **Question:** Which ontology do you think this greenhouse model is based on — industrial
> or nature-aligned? Why?

Here is a task about this greenhouse for you to solve:

> **The smart greenhouse at work**
>
> Here is a greenhouse (Fig. A) programmed in the state machine language. The upper graphs
> (Fig. B) show the readings of the sensors that measure the sunlight brightness, the
> temperature in the greenhouse, the soil moisture, and the amount of water in the tank.
> The lower graphs (Fig. B) show how the greenhouse systems worked: how the windows opened,
> how the fans and the pump were switched on, and so on. Using the available greenhouse
> control commands and the available timer event (Fig. C), draw a state machine diagram
> that can implement this greenhouse control sequence.

#### Additional figures for the task with explanations

The full graph of the smart greenhouse system parameters is shown in **Figure B**:

![B. Graph of the smart greenhouse parameters](images/greenhouse-graphs.svg)

The graph shows how the following parameters change over 2½ days:

- light level;
- air temperature in the greenhouse;
- soil moisture in the greenhouse;
- water level in the tank;
- fan state (on/off);
- window state (fully open/half open/closed);
- pump state (on/off);
- low water indicator (lit/not lit).

**Figure C** shows the legend and the available events and control commands:

![C. State machine diagram legend, events, and commands](images/greenhouse-legend.svg)

Besides the general state machine elements, it shows the commands and the timer event
included in the state machine diagram.

Using the graphs, draw a state machine diagram for this greenhouse. We recommend that you
first try to solve the task on your own and only then look at our solution.

### 8.3. Solving the smart greenhouse task

Drawing on the experience of [Lesson 4](04-hsm-language.md), let us split the solution
into several steps.

#### Step 1. Identifying the basic relations in the greenhouse control system

A first simple way to describe the control process is to identify the links, patterns,
and meaningful recurring blocks of action for the future program. For example, the graphs
show that the fans and the opening of the windows are linked, and these changes happen
only in the daytime — when certain temperature thresholds are reached. Watering, in turn,
happens at night when the soil moisture becomes low.

> **Question:** Look at the smart greenhouse graphs, which include the measured
> environment parameters and the signs of changes in the greenhouse subsystems. Write down
> as many patterns as you can that link individual values on the smart greenhouse graphs.

The patterns (relations between the values on the graphs) can be divided into the
following five types:

1.  A change in physical parameters leads to a control action (for example, when the
    temperature exceeds 30 degrees, the fan switches on, or when the light level drops
    below 30%, the windows close).
2.  Several control actions happen *simultaneously* (for example, the windows open fully
    as the fan switches on).
3.  A control action leads to a change in a physical value (for example, switching on the
    fan changes how the temperature rises and eventually lowers it, or switching on the
    pump raises the soil moisture and lowers the water level in the tank).
4.  A control action lasts for a certain time (for example, the pump runs for 10
    minutes).
5.  There is an additional condition without which the control action does not happen
    (for example, the pump switches on only at night and no earlier than an hour after
    sunset, even if the soil is drier than it should be).

#### Step 2. Linking the system operation with the HSM diagram elements

Each of these types of patterns corresponds to certain elements and structures of the
state machine diagram language. Let us look in more detail at how the diagram elements
may look for each type.

##### Type 1: Transition

The state changes, and certain actions start to run in the new state.

For this, the state machine may use two *states* (the old behavior and the new one), and
an *event* that triggers the change of these states must be defined (possibly with a
condition, written in square brackets). On entry to the new state, the *commands*
associated with this state are executed.

A command or a set of commands can be chosen from the available icons (for example, "Turn
on fan"). But only one event with a condition is available to us — the timer firing.

The most important and creative part here is *choosing the names* of the states, since
they carry the essence of the states that control the greenhouse.

Possible ways of drawing this on a state machine diagram are shown in the table:

| ![](images/hsm-transition-1.png) | ![](images/hsm-transition-2.png) |
|----|----|

##### Type 2: Simultaneous commands

In this case the state machine has a state that combines several different actions. The
commands may run in a certain order or in no particular order. The main thing is that
they must run without delay (for example, switch something on without waiting for it to
finish working).

The table shows examples of more than one command being executed one after another on
entry to a state.

| ![](images/hsm-entry-actions-1.png) | ![](images/hsm-entry-actions-2.png) |
|----|----|

##### Type 3: Effect on reality

This type of dependency is not directly related to the structure of the state machine
diagram. Rather, it says that controlling the greenhouse with the state machine has
resulted in some change in the surrounding world.

The program must contain commands that affect the corresponding measured parameters.

Switching on the fan ![](images/hsm-behaviour-fan.png), as well as an open window
![](images/hsm-behaviour-window.png), lowers the temperature.

Switching on the pump ![](images/hsm-behaviour-pump.png) raises the soil moisture.

##### Type 4: Duration in time

The state is associated with performing some action, which has to end after some time.

For this, the state machine may have two states that change when a timer event fires.

If a command that starts some work was executed on entry to the first state, and this
work was stopped on exit from the state, then the timer firing gives us some work
performed for a given time.

The table shows examples of how a continuing process can be started and stopped:

| ![](images/hsm-process-1.png) | ![](images/hsm-process-2.png) |
|----|----|

##### Type 5: Conditions

Conditions for state changes in a state machine can be implemented in different ways; two
of them are shown below.

We have already looked at the first way above: a guard condition on an event that could
lead to a transition (for example, the timer firing). Actions can also be performed on
the transition.

The table shows examples of using conditions:

| ![](images/hsm-guard-1.png) | ![](images/hsm-guard-2.png) |
|----|----|

The second way is more interesting and typical of state machine programming. Execution
conditions can be set by higher-level states: if the state machine is in a different
parent state, the event will not fire either.

![A state machine variant with two states](images/hsm-two-states.png)

#### Step 3. Building the state machine structure

Drawing a state machine diagram, like any kind of programming, is a creative process.
When building the HSM structure, we recommend following these principles:

1.  **Hierarchy** — states are nested inside each other. Parent states describe the most
    general characteristics of the system operation, child states describe more specific
    ones. The hierarchy should be reflected in the state names as well.
2.  **Reuse** — if two parts of the diagram perform the same actions, it may be worth
    merging them to get a more compact and readable diagram structure.
3.  **Completeness** — the state machine should describe all the control operations that we
    can find on the graphs.

If you followed our recommendations, you might have got the following diagram:

![State machine diagram for the greenhouse with icons](images/greenhouse-diagram.svg)

Alternatively, the same smart greenhouse state machine diagram can be represented like
this:

![State machine diagram for the greenhouse](diagrams/8/greenhouse2.svg)

If your diagram is different, that's fine. The main thing is that running it (even in
your head) does not contradict the graphs and the design of the greenhouse.

### 8.4. Controlling systems in the real world

In theory, controlling a greenhouse looks quite clear. But how are all these processes
implemented in the physical world? Greenhouses use many of the devices we have talked
about — moisture and light sensors, relay-controlled motors, fans, pumps, and so on. Let us
look at a smart greenhouse prototype using two of its functions as an example — watering
and ventilation.

The figure shows an example of automated watering in the real world:

![An example of automated watering](images/greenhouse-example.png)

#### Watering

For automated watering we need two technical components: a pump that pumps water from a
storage tank and a relay. The relay is one of the oldest electrical devices. It is based
on a coil with a magnet that can move thanks to the electromagnetic effect and transition
between two states.

The figure shows how a relay works:

![How a relay works](images/relay.png)

The control circuit (1) at the bottom supplies a small current to the coil, and the
resulting magnetic field attracts the switch and thus closes the circuit (2). This makes
it possible to fully separate the control and load circuits: for example, the control
circuit can run on the 5 V DC of the Arduino, while the load circuit switches on a pump
powered by 220 V AC (as in an ordinary household outlet in Russia).

Thanks to this effect, relays have become widespread in control devices. In the past,
relays were also at the heart of the telegraph and the telephone. The figure below shows
the 1937 Model K relay device, which was a prototype of a machine able to add single bits
of information:

![A relay for 1-bit addition](images/relay-history.png)

A modern relay is a compact device that can switch several channels.

![A modern relay](images/relay-modern.png)

Let us look at a task on using a relay to control watering.

> **Watering with a relay**
>
> Draw a diagram for a greenhouse that waters plants using a relay: when the button is
> pressed, the water flows; when it is released, the water stops.

First try to draw the diagram yourself, and only then look at our solution.

The most logical and simple solution seems to be two states, "`On`" and "`Off`", on entry to
which the pump is switched on and off, respectively. However, we can send such a signal
directly only if we have a special high-level "Pump" component. Imagine that we have no
such component — how then can we start the pump using a relay?

An example of a simple diagram for the pump:

![Diagram for the pump](diagrams/8/pump.svg)

For this we will use a *digital output* on which we will control the voltage. When the
voltage is high (HIGH), the contact inside the relay snaps shut, letting the current flow
to the motor and the pump — watering takes place. Conversely, when the voltage is low
(LOW), the relay stays in place and no current flows — the pump does not work. The updated
diagram looks like this:

![Diagram for voltage control](diagrams/8/pump-power.svg)

In the practical part we will try to build the simplest program that waters greenhouse
plants using a relay.

#### Ventilation

For automatic watering an ordinary relay was enough: it works like a switch (apply
voltage — the pump switches on — watering starts; remove the voltage — the pump switches
off — watering stops). For climate control, however, the task gets harder. How, for
example, can we open the window (vent) of a smart greenhouse exactly halfway or smoothly
adjust the fan speed?

For fine adjustment, engineers use a **servo motor**. An example of a servo:

![A servo](images/servo.png)

While a relay simply supplies or cuts off power, a *servo* continuously controls its own
position using **PWM — pulse-width modulation** technology. PWM controls electronics by
changing the duration of current pulses at a fixed frequency.

##### Pulse-width modulation

Look at the graphs below: they show how PWM controls the brightness of a lamp:

![PWM example](images/pwm-1.png)

In the first graph the PWM duty cycle is only 10%. The current pulses are very narrow, so
the lamp barely glows.

![PWM example 2](images/pwm-2.png)

In the second graph the current flows exactly half the time (50% duty cycle) — the pulse
width equals the pause, and the lamp shines at half power.

![PWM example 3](images/pwm-3.png)

And the third graph shows a 100% duty cycle: there are no pauses, and the current flows
continuously. By changing the width of these pulses, we smoothly dose the energy. A person
physically could not do this by hand — the microsecond switching is handled entirely by
PWM.

It is important to note that a microcontroller cannot smoothly change the value of a
direct current: the pin output is always either 0 or the full 5 V. PWM, however, creates
a steady "comb" of five-volt pulses, and by changing the duration of the pulses it makes
the **average voltage** different:

![Comparison of PWM examples](images/pwm-comparison.png)

For example, in the second graph the controller holds 5 V for exactly 50% of the time and
0 V for the remaining 50%. For the device this becomes equivalent to a constant voltage of
2.5 V. Thus, with PWM we control the *average* voltage by changing the width of the
current pulses.

Today PWM is used everywhere:

- **motor control:** PWM signals smoothly change the speed of computer cooling fans, of
  electric scooter wheels (so that they speed up without dangerous jerks), and even of the
  huge motors of subway trains;
- **power conversion:** phone and laptop chargers run on PWM controllers, and special
  devices (inverters) turn the current of solar panels into the usual 220 V household
  supply;
- **brightness control**: LED strips change their light from dim to bright without color
  distortion. OLED smartphone screens work the same way: at low brightness, the pauses
  between pixel flashes become longer, and sensitive people may notice flickering.

> **Try it yourself:** Let us try to catch PWM with our own eyes. To do this, we will run two
> tests with your smartphone:
>
> 1.  "Pencil fan"
>
> > Turn on a white background on your smartphone (for example, an empty note) and turn
> the brightness down to the very minimum (10–15%). Hold an ordinary pencil or pen by its
> tip and quickly wave it in front of the screen like a fan. If the PWM is strong, you
> will see not a solid blurred trail of the pencil but a "train" of several clearly
> distinguishable pencils. If there is no PWM, the trail will be smoothly blurred.
>
> 2.  Test with another phone's camera
>
> > Take a second smartphone, turn on its camera, and point it at the screen of the phone
> being tested (with the brightness set to the minimum). On the camera screen you will see
> black running stripes — these are exactly the phases when the screen goes completely dark.
> The lower the brightness, the wider and clearer these stripes will be.

##### PWM control in Cyberiada IDE

When you start programming in the HSM language in the Cyberiada IDE editor, you will
notice an amazing thing. The environment has two different components, both of which use
PWM, but they are configured in completely different ways! The point is that PWM can be
used for two fundamentally different tasks:

###### Power control

For this, the PWM component (*ШИМ*) is used: it lets you set a duty cycle from 0 to 255 on
a pin, where 0 means no voltage (0 V) and 255 means the maximum possible voltage (5 V).
The number 255 was chosen because the microcontroller memory stores data in bytes, and one
byte holds a number from 0 to 255. We use this component when we need to smoothly light
up an LED strip, change the fan speed, or start a motor.

![Choosing the PWM component](images/cybide-pwm-component.png)

*Labels: ШИМ — PWM; Это широтно-импульсная модуляция — This is pulse-width modulation; Она используется для регулирования напряжения на пинах — It is used to regulate the voltage on the pins; Это позволяет управлять яркостью светодиодов, скоростью вращения моторов и т.д. — This allows controlling the brightness of LEDs, the rotation speed of motors, etc.*

###### Sending commands

The Servo component (*Сервопривод*) also has a pulse width, but here it is set in
microseconds (from 544 to 2400 µs). A servo has its own motor and control board — it does
not ask the Arduino for operating power over the signal wire (it has a separate power
supply). Instead, PWM is used here as a command: if a short 544-microsecond signal
arrives, the servo must turn to 0 degrees, and if a long 2400-microsecond one arrives, it
must turn to 180 degrees.

![Choosing the Servo component](images/cybide-servo-component.png)

*Labels: Сервопривод — Servo; Компонент для взаимодействия с сервоприводом — Component for interacting with a servo; Параметры — Parameters; Пин [pin] — Pin [pin]; Мин. угол [min] — Min. angle [min]; Макс. угол [max] — Max. angle [max]; Рекомендуемое значение: 544 — Recommended value: 544; Рекомендуемое значение: 2400 — Recommended value: 2400.*

Thus, ordinary PWM delivers power, while servo PWM carries information about the exact
angle of rotation. The first is used in simple devices that control intensity — brighter,
faster, louder (power 0–255). The second is used in smarter devices that have their own
control boards and wait for commands of exact position: where to turn, which way to go,
and so on (microseconds from 544 to 2400).

> **Try it yourself**: In which of the following cases should the PWM value be set in power
> levels (from 0 to 255), and in which in microseconds (from 544 to 2400):
>
> 1.  Smoothly change the rotation speed of an exhaust cooling fan;
> 2.  Turn the frame of a greenhouse window exactly 45 degrees for ventilation;
> 3.  Make a supplementary grow light half as bright;
> 4.  Change the brightness of the emergency indicator for low water in the tank.
>
> The only option here that requires an exact position is the second one. For it, it is
> more correct to set the pulse width in microseconds: an angle of 45° corresponds to a
> pulse width of about 1008 µs.
>
> The other cases control the overall intensity, so they use power levels.

In the practical part we will look more closely at the PWM and Servo components in the
context of applied tasks.

## Practical part

### 8.5. Watering with a relay

Let us solve the following task:

> **Watering on a button press**
>
> Write a program for a greenhouse in which watering is done when a button is pressed.
> Build a prototype of this greenhouse using an Arduino microcontroller.

#### Building on Arduino

To build the greenhouse, you will need the following components:

- an Arduino Uno microcontroller;
- one 5 V relay module (for example, TONGLING JQC-3FF-S-Z);
- one tactile button;
- one resistor of about 10 kΩ;
- one battery pack (with a 3 V output);
- one pump (3 V);
- male-to-male jumper wires;
- one breadboard;
- water and soil for watering.

To test and debug the program, assemble the following circuit on the breadboard:

![Wiring diagram for connecting to Arduino](images/waterpump-arduino.png)

It corresponds to this schematic:

![Schematic of connecting the relay to Arduino](images/waterpump-circuit.jpg)

#### Program in Cyberiada IDE

First try to write the program yourself, and only then look at our solution.

Open the Cyberiada IDE editor and create a new file for the Arduino Uno platform. Add the
necessary components to the program:

- Button (*Кнопка*);
- Digital output (*Цифровой вывод*) (in the program it will appear as RelayPin
  (*ПинРеле*)).

The simplest version of the program has two states:

- "`Off`": on entry, the "`RelayPin`" component performs the "`Set low voltage`" (*В низкое
  напряжение*) action;
- "`On`": on entry, the "`RelayPin`" component performs the "`Set high voltage`" (*В высокое
  напряжение*) action.

The transition from "`Off`" to "`On`" happens when the button is pressed and held, and the
transition back happens when it is released.

The resulting diagram in Cyberiada IDE:

![Diagram for applying voltage to the relay](images/waterpump-diagram.png)

This simple circuit lets us send the required voltage to the relay pin, which in turn
starts the pump. Later the greenhouse automation can be improved — for example, by
connecting sensors (for example, light or soil moisture sensors) and an LCD display that
shows the current soil state, the date of the last watering, and so on.

### 8.6. Lighting control with PWM

Let us solve the following task:

> **LED brightness**
>
> Write a program for a lamp in a smart greenhouse that has three light levels switched by
> pressing a button:
>
> - dimmed;
> - medium;
> - brightest.
>
> Demonstrate the program with an LED using an Arduino microcontroller.

#### Building on Arduino

To build the greenhouse, you will need the following components:

- an Arduino Uno microcontroller;
- one LED;
- one tactile button;
- one 220 Ω resistor;
- one 10 kΩ resistor;
- male-to-male jumper wires;
- one breadboard.

To test and debug the program, assemble the following circuit on the breadboard:

![Wiring diagram for connecting the LED to Arduino](images/pwc-light-arduino.png)

It corresponds to the following schematic:

![Schematic of connecting the LED to Arduino](images/pwc-light-circuit.jpg)

#### Program in Cyberiada IDE

Since the task only requires changing the intensity, we will use the PWM component and
set the required levels by controlling the voltage. And here is a small hint: a step of 51
units is the most convenient, since it equals 1 V.

First try to write the program yourself, and only then look at our solution.

Open the Cyberiada IDE editor and create a new file for the Arduino Uno platform. Add the
necessary components to the program:

- LED (*Светодиод*);
- PWM;
- Button.

A simple version of the program has four states:

- "`Off`": on entry, the "`PWM`" component performs the "`Set (0)`" (*Установить (0)*) action;
- "`Dimmed`": on entry, the "`PWM`" component performs the "`Set (51)`" action;
- "`Medium`": on entry, the "`PWM`" component performs the "`Set (153)`" action;
- "`Brightest`": on entry, the "`PWM`" component performs the "`Set (255)`" action.

The transitions between the states happen on the "`Button.Click`" (*Кнопка.Клик*) trigger.

The final diagram in Cyberiada IDE may look like this:

![Diagram for switching the LED brightness level with
PWM](images/pwc-light-diagram.png)

Note that for the program to work correctly, the PWM and the LED must be connected to the
same PWM-capable pin (on the Arduino Uno these pins are marked with the "~" sign — 3, 5, 6,
9, 10, 11). If needed, you can improve the program by adding a second button that lowers
the brightness.

### 8.7. Turning a window with a servo

Let us solve the following task:

> **Window at 45°**
>
> Write a program for a window in a smart greenhouse that has three opening levels
> switched by pressing a button:
>
> - tightly closed;
> - open 45 degrees;
> - fully open.
>
> Demonstrate the program with a servo using an Arduino microcontroller.

#### Building on Arduino

To build the greenhouse, you will need the following components:

- an Arduino Uno microcontroller;
- one servo;
- one tactile button;
- one 10 kΩ resistor;
- four AAA batteries;
- male-to-male jumper wires;
- one breadboard.

To test and debug the program, assemble the following circuit on the breadboard:

![Wiring diagram for connecting the servo to Arduino](images/servo-arduino.png)

The corresponding schematic:

![Schematic of connecting the servo to Arduino](images/servo-circuit.jpg)

#### Program in Cyberiada IDE

This task is more demanding about the exact angle, so we will not add a separate PWM
component but will work with the Servo component directly.

First try to write the program yourself, and only then look at our solution.

Open the Cyberiada IDE editor and create a new file for the Arduino Uno platform. Add the
necessary components to the program:

- Servo;
- Button.

Since the Servo is a smart module, the program can be implemented in two ways:

##### Setting the angle directly

The servo angle can be set directly with the "`Set angle`" (*Установить угол*) command.
Then the program will consist of three successive states:

- "`Tightly closed`" — 0°;
- "`Open 45 degrees`" — 45°;
- "`Fully open`" — 180°.

A version of the program that sets the angle in degrees:

![Servo control diagram](images/servo-diagram.png)

##### Setting the angle with the pulse width

The second option is to set the angle with the pulse width, using the "`Set period`"
(*Установить период*) command. The recommended values for 0 and 180 degrees given in the
Cyberiada IDE documentation (*Документация*) are 544 and 2400 µs, respectively. All that
remains is to calculate the pulse width needed for 45 degrees:

- Step per degree: (2400-544)/180 ≈ 10.311 µs/degree;
- Calculation for 45°: 544 + (10.311 × 45) = 1008 µs.

Once the calculations are done, it is easy to recreate the program of three states
(modes).

A version of the program that sets the angle with the pulse width:

![Servo control diagram using the pulse width](images/servo-diagram-impulse.png)

## Summary

In this lesson we moved from analyzing a ready-made infographic to modeling and building
a prototype of our own greenhouse. In this course we have gone from the simplest LED
programs to complex concepts such as "cyber-physical systems" and "new engineering
thinking". We hope you will continue on this path with us or on your own. Good luck!

## Additional materials

- [Introductory course on digital electronics "Basics of circuit
  design"](https://platform.kruzhok.org/tpost/axxie2oba1-osnovi-shemotehniki) (in Russian);
- McDonald K. The History of the Relay: How the Computer Emerged from Radio, Telephone,
  and Telegraph. Moscow: DMK Press, 2022 (in Russian).

