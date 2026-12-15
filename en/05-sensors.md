[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 5. Control with sensors: analog and digital ports

Now that we have learned the basics of HSM and simple Arduino programs, we are ready to
move on! This lesson opens the second part of our course, devoted to deeper and more
applied programming of the Arduino microcontroller: working with external sensors, learning
the basics of the C++ language, connecting a relay and a servo. With enough practice, you
will be able to build automatic systems even at home.

## Theoretical part

To get into programming the Arduino controller with state machines and C++, and to take the
lesson online, you can study just the theoretical part of the lesson.

### 5.1. What are sensors?

Today it is hard to find a home without "smart" appliances:

- a *kitchen stove* that automatically stops heating as soon as the pan is taken off;
- a *fitness tracker* or a *smartphone* that reads your heart rate, counts your steps, and
  even tracks your sleep phases;
- a *robot vacuum cleaner* that stores a map of the room so that it does not bump into
  obstacles while cleaning;
- and so on.

![Kitchen stove](images/stove.jpg)

![Smartphone](images/smartphone.jpg)

The list could go on for quite a while, and every year there are more and more such
intelligent devices. This became possible thanks to the progress of electronics, in
particular of various kinds of **sensors**.

People have been building automatic control devices for centuries. Even before electronics
appeared, there were the first machines *with feedback*, for example, the famous Watt
governor. This invention ushered in the industrial era: the automatic governor changed the
angle of the valve that let steam from the boiler to the piston all by itself. Like the gas
pedal in a modern car, this system regulated the amount of energy turned into motion. Such
automatic devices made it easy to control complex production and made machines more precise.

![Watt governor](images/watt_machine.png)

The faster the shaft spins, the less steam has to be fed to the piston, and vice versa. As a
result, the speed of the shaft stabilized at a certain value. You can think of this mechanical
machine as "taking the speed of the shaft into account", just as modern controllers rely on
sensor readings when they make decisions.

Most modern automated control systems are unthinkable without sensors. It is sensors that
tell the controller where to stop the work right away and where, on the contrary, to start
some processes. The main superpower of sensors is the ability to translate the language of
physical phenomena into the language of electrical signals. Let's take a closer look at
this ability.

### 5.2. The threshold in sensor operation

Every object and process in the world has many facets and dimensions. For example, the sun
gives light, heat, and ultraviolet radiation, it is linked to magnetic storms, and so on.
However, for a smart lamp or a lighthouse to work automatically, a single parameter of the
sun is enough — the *light level*. Relying on one particular characteristic of an object or
process while discarding all the other, insignificant parameters is called **modeling**.

The figure shows an example of a state machine diagram of an automated greenhouse:

![State machine diagram of an automated greenhouse](diagrams/5/greenhouse.svg)

The developer of a system models reality inside the program by picking out the most
significant parameters and thus solves the hard task of matching the physical world with
the digital control system. For example, the light level is a *continuous* physical
quantity (measured in lux), while "day" or "night" as an operating mode is a *binary*
parameter (a strict choice between two options), and it becomes unclear how to match them:
at what lux value should the program switch the time of day?

Therefore, to transition correctly between the operating modes, we have to set a
**threshold** — a value of the measured characteristic; when the value crosses it, the program
clearly decides what time of day it is.

![Light level graph and the threshold light level](images/threshold.png)

<!-- Опять mode как режим -->
For example, when the light level drops to 50% of normal, we will consider that dusk has
fallen, and the system should transition to the night mode. Conversely, when the value rises
above the threshold of 50% of normal, the system should transition to the day mode.

One of the simplest sensors for detecting the light level is the **photoresistor**. The main
feature of a photoresistor is that its resistance changes with the ambient light: the darker
it is, the higher the resistance, and vice versa.

The figures show the symbol of a photoresistor in circuit diagrams and what it looks like:

![Photoresistor symbol in a circuit diagram](images/photo-resistor-scheme.png)

![What a photoresistor looks like](images/photo-resistor.png)

With a photoresistor, we can take light level readings and process them in the control
program in two ways — through an **analog** or a **digital** port.

### 5.3. Analog and digital input: the differences

#### Analog input

In the next lesson, we will talk in more detail about how controllers work inside. For now,
it is enough to say that controllers can handle two types of input information: *digital*
and *analog*.

![Digital signal](images/signal-digital.svg)

![Analog signal](images/signal-analog.svg)

We already met the digital representation of a signal in the previous lesson — this is how
information is represented in a computer. An analog signal is usually connected with the
real world — with some physical quantity, such as temperature, light level, or sound volume.

Modern controllers can convert a measured analog signal into a digital value, but they do
it with a certain precision, because any number in computer memory has to be stored as a
finite set of zeros and ones.

| Original analog signal ![](images/signal-analog.svg) | Digitized signal ![](images/signal-digitalized.svg) |
|----|----|

Therefore, before the program can work with the measured signal, the signal has to be
digitized — turned into a sequence of numbers with a given *frequency* (how often we take
"samples") and *precision* (how many levels we can "split" the signal value into).

The Arduino controller supports this conversion. It is done through *analog ports*: the
controller measures the current voltage level at the port, which as a rule depends on the
measured quantity, and turns this level into a number. The Arduino Uno controller has a
10-bit analog-to-digital converter, so at any moment you can read a number from 0 to 1023
from an analog port.

Let's try to apply this to measuring the light level.

The Cyberiada IDE lets us display light level data right inside the editor. To do this, we
will write a special program that measures the voltage level on the photoresistor and
prints the resulting analog value on the screen:

![Diagram that prints the analog value](images/cybide-output-value-diagram.png)

At a given interval (0.1 s), the component for sending and reading data over the serial
port transmits the current value from the photoresistor. In the serial monitor
(*Монитор порта*), it looks like this:

![Output window of the serial port](images/cybide-output-value.png)

*Labels: Компилятор — Compiler; Скомпилировать — Compile; Статус: Готово — Status: Ready; Монитор порта — Serial monitor; Выбрать устройство — Select device; Автопрокрутка — Autoscroll; Очистить — Clear; Бод — Baud; Отключиться — Disconnect; Открыт монитор порта! — Serial monitor opened!*

> **Question:** What do the numbers on the screen mean? What quantities do they stand for?

As we have already discussed, the natural answer to this question is the light level. But
what units is it measured in? It is unlikely to be the voltage on the wire, because the
photoresistor was supplied with 5 V, not hundreds of volts.

We have already said above that the Arduino controller converts the measured voltage into
arbitrary units in the range from 0 to 1023. So 0 corresponds to a voltage of 0 V, and 1023
to a voltage of 5 V. This way we can find out the measured voltage — it gradually drops from
3 V to 1.6 V. But what does this tell us about the light level?

We cannot answer this question without looking at how the sensor itself works. In our case,
the photoresistor changed its resistance depending on the light level. In fact, the
technical documentation of the photoresistor states how this resistance changes with the
light level, which lets us write a formula and calculate the original value of the physical
quantity.

#### Digital input

A digital input has been a key element of every controller or processor since the
architecture of the first computers invented by von Neumann. The input receives digital
signals, 0 or 1, which are interpreted by the running program. A digital input can be
connected to various devices — communication channels, storage devices or, as in our case,
sensors.

An important difference between a digital input and an analog one is that it has preset
levels, the so-called high ("`HIGH`") and low ("`LOW`") levels. A voltage above the high level
is interpreted as 1, while a voltage below the low level is taken as 0. A voltage that does
not fall within the preset levels is considered an undefined value.

Thus, when reading data from a digital input of the controller, the program can get only
one of two values — "`LOW`" or "`HIGH`" — depending on the current level of the input signal.

![Signal level graph](images/sin-levels.png)

When it takes the same voltage values from a photoresistor connected to a digital port, the
program checks the transition conditions not against a threshold set in arbitrary units,
but through the "`HIGH`" (1) and "`LOW`" (0) levels, as in the program below:

![State machine diagram with switching by a threshold](images/threshold-diagram.png)

So how does the program determine which voltage level is high and which is low? A digital
input tells logical 0 from logical 1 by threshold voltage levels that are hard-wired into
the physical architecture of the chip. For the Arduino Uno, the thresholds are as follows:

- **Logical 0 ("`LOW`"):** the input voltage must be **below 1.5 V** (if you output a LOW
  level, the voltage will be 0 V).
- **Logical 1 ("`HIGH`"):** the input voltage must be **above 3.0 V** (if you output a HIGH
  level, the voltage will be 5 V).
- **Uncertainty zone:** the range **from 1.5 V to 3.0 V**. If the voltage on a pin falls
  into this range, the Arduino may read it as a random 0 or 1.

#### Sensor calibration

It is important to note that, whatever input is used, sensors need *calibration*. Simply
put, this is a check of the device's accuracy: we link the digital measurements to reality
to make sure that the instrument is accurate, and correct the error if there is one.

To calibrate a photoresistor, you can compare different lighting, the voltage at the output
of the sensor, and the numbers the program gets. For example, it is important to check how
the value in the serial monitor changes if we cover the photoresistor with a hand or,
conversely, shine a bright flashlight on it. You can take a series of measurements under
known conditions (direct sunlight, a room lamp, complete darkness, and so on) and make a
table that matches the resulting average values with descriptions of the conditions.

> **Tip:** Always calibrate your sensors before you start working.

However, it happens that the sensor works fine, but the system makes chaotic "jumps" from
state to state. This may be caused by **contact bounce**.

### 5.4. The bounce problem

#### What is bounce?

> **Try it yourself:** Below is a fragment of a program for a chain of 4 LEDs that light up one
> at a time in sequence when a limit switch is pressed. When this program runs, the LEDs
> "skip": they light up in the wrong order.
>
> Answer the following questions:
>
> - Does the program use an analog or a digital input? What makes you think so?
> - What are the conditions for transition between the "`Off`" and "`On`" states?
>
> ![Diagram of a chain of 4 LEDs](images/4leds-diagram.png)
>
> The program uses a *digital* input, as the transition conditions show. Remember that a
> digital input has two levels — "`HIGH`" (1) and "`LOW`" (0) — and a change between them (a change
> of the voltage level) changes the states. Since this is the only transition condition,
> the fast transitioning of the states is caused precisely by the signal jumping between these
> levels. This effect is called **bounce**.

**Bounce** is caused by the elastic rebound of mechanical contacts when they hit each other.
When rigid contacts touch, a series of vibrations can occur, which open the circuit again
and again. As a result of these openings, we get a whole series of pulses, which can be
illustrated like this:

![A signal and a signal with bounce](images/graphs-contacts.png)

Besides watching bounce directly, there is also a special instrument that can catch voltage
oscillations — an *oscilloscope*.

![Bounce on the oscilloscope screen](images/oscillogram.png)

*The bounce effect in the oscilloscope data*

On the graph, you can see a picket fence of chaotic pulses (the signal jumps up and down
many times). This is exactly what causes the abrupt transitioning between states.

Imagine what would happen if complex systems with many states — for example, a washing
machine or a microwave — transition between the states at random. This could lead to extremely
dangerous situations. That is why it is important to *suppress* bounce.

#### Ways to fight bounce

In real systems, bounce is overcome by *hardware* or by *software*. The hardware way is to
make components with much better contact quality and a lower chance of vibrations, and to
use special electronic circuits with flip-flops. Software solutions suppress bounce with
special delays — they can be called a *software filter* against bounce. In the practical part
of our lesson, we will try to build such a filter.

## Practical part

For the practical part, you can use any available electronics kit based on the Arduino
controller, or the controller itself and simple electronic components. You can also use the
Cyberiada IDE editor to learn how to work with diagrams, and online Arduino simulators to
assemble electronic circuits.

### 5.5. Meet the new components

The task for the practical part is as follows:

> **LED chain**
>
> Write a program for a chain of four LEDs that light up one after another each time a limit
> switch is pressed, using the Digital input component (*Цифровой ввод*). Add a debounce
> filter to the program.
>
> Then assemble the circuit on a breadboard with an Arduino microcontroller and test the
> program.

Before you start on the solution, you need to get to know two important components — the
**limit switch** and the **shift register**.

#### Limit switch

Since bounce is quite a common problem, many manufacturers try to reduce it by changing the
geometry, the materials, and the internal mechanics. So, to observe the bounce effect, we
will use the simplest device — a *microswitch*, which is also called a *limit switch*.

What a microswitch looks like outside and inside:

![Limit switch](images/button.png)

![Inside a limit switch](images/button-internals.png)

Like a tactile button, a limit switch is an electromechanical device that closes and opens
an electric circuit. Its special feature is an internal spring mechanism: when you press
it, energy builds up, and then the spring instantly "snaps" the contacts into the new
position. This design is very durable — microswitches withstand more than 1 million cycles,
and heavy-duty models up to 10 million cycles.

#### Shift register

When we worked with the traffic light, it was convenient to connect the LEDs to the Arduino
directly. But this time, using four pins at once for a direct connection would not be
sensible. To reduce the number of pins in use while keeping the required number of LEDs, we
can use a special component — a *shift register*.

The functional diagram of the register and what it looks like:

![Shift register diagram](images/shiftreg-scheme.png)

![What a shift register looks like](images/shiftreg-view.png)

In microprocessor systems, a shift register is used as an input/output port expander. If a
microcontroller does not have enough physical pins of its own to control many peripheral
devices (for example, LEDs), the register lets it control 8 outputs with only 2 signal lines
of the controller.

This works by converting a serial code (the bits are sent one after another) into a
parallel one (all the bits are output at once). Information arrives at the input pin
(`Data`), and when a clock pulse (`Clock`) comes, the register takes the bit from the input
and "pushes" it into its first memory cell. If there was already something there, it moves
to the second cell, the content of the second cell moves to the third, and so on. Such a
shift is called a **bitwise** shift.

Below is the state machine of a shift register with a serial input. Note that the shift
"arrows" fire simultaneously, not one after another. When the shift register is powered on
(the "`Entry`" action), its cells get values from the internal physical configuration of the
register, which depends on many random factors, so do not expect the register pins to be
zeros at the start.

The diagram shows the logic of the bitwise shift:

![Bitwise shift logic](images/shiftreg.png)

The Cyberiada IDE editor has a separate Shift register component (*Сдвиговый регистр*) — this
is the one to use when you create the program.

![Choosing the bitwise shift component](images/cybide-shiftreg-element.png)

#### Building the circuit with Arduino

To build the circuit, you will need the following components:

- an Arduino Uno microcontroller;
- a DM-03P microswitch (limit switch) — 1 piece;
- a CD4015BE shift register — 1 piece;
- a resistor of about 10 kΩ — 1 piece;
- resistors of about 220 Ω — 4 pieces;
- LEDs — 4 pieces;
- male-to-male jumper wires — 20 pieces;
- a breadboard — 1 piece.

To test and debug the program, assemble the following circuit on a breadboard:

![Connecting the shift register on a breadboard](images/shiftreg-arduino.png)

![Circuit diagram with the shift register](images/shiftreg-circuit.png)

> **Question:** How can we get rid of the bounce problem? Which modules of the Cyberiada IDE
> help to do this?

To overcome bounce, we need to wait until the voltage clearly settles, so we have to check
how the value changes over time. Timers can be used for this kind of monitoring.

Now try to create a test program in the Cyberiada IDE on your own. We recommend looking at
our solution only after you have made your own attempt.

#### Solution for the basic program

Open the Cyberiada IDE editor and create a new file for the Arduino Uno platform. Add the
necessary components to the program:

- Timer (*Таймер*) — you will need two of them: a long one and a fast one (we recommend
  giving each of them a label (*Подпись*) so that you can easily tell them apart in the
  program)
- Digital input (*Цифровой ввод*)
- Serial port (*Последовательный порт*) with a baud rate of 9600
- Calculator (integers) (*Калькулятор (целые числа)*), called "`Bit field`" (*Битовое поле*)
  further in the program
- Shift register (data input 4, clock 7, strobe 0, bit order: first bit)
- Custom events: two User signal components (*Свой сигнал*), "`Bit field shifted`"
  (*Битовое поле сдвинуто*) and "`Init done`" (*Иниц. Завершена*) (we recommend giving each
  of them a label so that you can easily tell them apart in the program)

Then create the following program in the editor, going through these stages.

##### Stage 1: Initialization

Initialize the sequence in the bit field:

![Diagram for initializing the sequence](images/shiftreg-diagram-1_new.png)

On entry to the "`Initialization`" state, add:

- component "`Bit field`" — action "`Set`" (*Установить*) — value "1";
- component "`Init done`" — action "`Call`" (*Вызов*).

On the "`Call`" trigger of the "`Init done`" component, a transition to the next state is made.

##### Stage 2: Turning the LEDs off

Create a state in which all the LEDs are turned off:

![Adding the shift action](images/cybide-shiftreg-add-action.png)

![Diagram for turning the LEDs off](images/shiftreg-diagram-2.png)

On entry to the "`Off`" state, add:

- component "`Shift register`" — action "`Shift`" (*Сдвиг*) — parameter "0";
- component "`Long timer`" (*Долгий таймер*) — action "`Start`" (*Старт*) — interval (*Интервал*)
  200 ms.

On exit from the state, add:

- component "`Long timer`" — action "`Disable`" (*Отключить*).

On the "`Timeout`" trigger (*Тайм-аут*) of the "`Long timer`" component, with a guard condition
on the voltage level of the digital input (equal to 1), a transition to the "`Filter on`"
state is made.

##### Stage 3: Filter state

Create the first filter state:

![Diagram with the filter state](images/shiftreg-diagram-3.png)

On entry to the "`Filter on`" state, add:

- component "`Long timer`" — action "`Start`" — interval 100 ms;
- component "`Fast timer`" (*Быстрый таймер*) — action "`Start`" — interval 2 ms.

On exit from the state, add:

- component "`Long timer`" — action "`Disable`";
- component "`Fast timer`" — action "`Disable`".

On the "`Timeout`" trigger of the "`Fast timer`" component, with a guard on the voltage level of
the digital input (equal to zero), a transition back to the "`Off`" state is made.

On the "`Timeout`" trigger of the "`Long timer`" component, a transition to the next state, "`On`",
is made. Here the "`Fast timer`" watches for the release of the
button: every 2 ms it checks whether the contacts have come apart. If they have, the
program returns to the "`Off`" state.

If the "`Long timer`" expires successfully, a transition to the next state, "`On`", is made.

##### Stage 4: Next LED

Create a state in which the next LED in the chain lights up:

![Diagram of the state that lights the LEDs](images/shiftreg-diagram-4.png)

Controlling the shift register:

![Adding the shift action](images/cybide-shiftreg-add-action-2.png)

*Labels: Выберите действие — Choose action; Сдвиговый регистр — Shift register; Сдвиг — Shift; Параметры — Parameters; Байт — Byte; Битовое поле — Bit field; Результат — Result; Закрыть — Close; Сохранить — Save.*

Shifting the value of the bit field:

![Adding an action for the bit field](images/cybide-bitshift-add-action.png)

*Labels: Выберите действие — Choose action; Битовое поле — Bit field; Битовый сдвиг влево — Bitwise shift left; Параметры — Parameters; Сдвиг — Shift; Закрыть — Close; Сохранить — Save.*

![Adding a guard condition on the transition](images/cybide-bitshift-guard.png)

*Labels: Редактор события: — Event editor:; Когда — When; Битовое поле сдвинут — Bit field shifted; Вызов — Call; Если — If; Убрать условие — Remove condition; Битовое поле — Bit field; Результат — Result; Делай — Do; Битовое поле.Установить(1) — Bit field.Set(1); Закрыть — Close; Сохранить — Save.*

The state at this point:

![Diagram of the state with the shift](images/shiftreg-diagram-5_new.png)

On entry to the "`On`" state, add:

- component "`Long timer`" — action "`Start`" — interval 200 ms;
- component "`Shift register`" — action "`Shift`" — the parameter comes from the "`Bit field`"
  component, attribute "`Result`" (*Результат*) — we pass the current bit sequence to the shift
  register to light the corresponding LED;
- component "`Bit field`" — action "`Bitwise shift left`" (*Битовый сдвиг влево*) — parameter
  "1" — we move on to the next LED;
- component "`Bit field shifted`" — action "`Call`" (*Вызвать*).

On the trigger "`Call`" of the "`Bit field shifted`" component, a guard condition with
the "`Bit field`" component, the "`Result`" attribute, and the parameter "`>= 0b10000`" is
checked. If it is true, the bit field returns to its initial value (parameter "1"), which
corresponds to the first LED. If the condition is false, the bit sequence has not yet gone
past the fourth LED in the chain.

On the "`Timeout`" trigger of the "`Long timer`" component, a guard condition with the `Digital
input` component, the "`Voltage`" attribute (*Напряжение*), and the parameter "0" is checked.
If the condition is true, a transition to the next state is made. On exit, we disable the
timer.

##### Stage 5: Second filter state

Create the second filter state:

![Diagram of the second filter state](images/shiftreg-diagram-6.png)

On entry to the "`Filter off`" state, add:

- component "`Long timer`" — action "`Start`" — interval 100 ms;
- component "`Fast timer`" — action "`Start`" — interval 2 ms.

On exit from the state, add:

- component "`Long timer`" — action "`Disable`";
- component "`Fast timer`" — action "`Disable`".

On the "`Timeout`" trigger of the "`Fast timer`" component, with a guard on the voltage level of
the digital input (equal to one), a transition back to the "`On`" state is made.

On the "`Timeout`" trigger of the "`Long timer`" component, a transition to the next state, "`Off`",
is made.

##### Stage 6: Transition events (triggers)

Create the transition events (triggers):

![Diagram with the transitions](images/shiftreg-diagram-7.png)

The transitions between the states are made on the "`Timeout`" trigger with guards on the
voltage level of the digital input.

On the "`Off`" → "`On`" transition, the voltage must be equal to one ("`HIGH`"), and on the
transition back, to zero ("`LOW`").

##### Stage 7: Enclosing state

Add an enclosing state to monitor the change of the variable:

![Monitoring state](images/shiftreg-diagram-8.png)

Adding the action that writes to the serial port:

![Writing to the serial port](images/cybide-shiftreg-add-log-action.png)

*Labels: Редактор события: — Event editor:; Когда — When; Цифровой ввод — Digital input; Изменение — Change; Если — If; Добавить условие — Add condition; Делай — Do; QHsmSerial.Вывод с переносом(...) — QHsmSerial.Print with newline(...); Закрыть — Close; Сохранить — Save.*

The parameter of the write action that prints the variable:

![Printing the value of the variable to the port](images/cybide-shiftreg-serial-param.png)

*Labels: Выберите действие — Choose action; Вывод с переносом — Print with newline; Параметры — Parameters; Данные — Data; Цифровой ввод — Digital input; Напряжение — Voltage; Закрыть — Close; Сохранить — Save.*

In the parent state "`Switching with filter`", on the "`Change`" trigger (*Изменение*) of the
"`Digital input`" component, add:

- component "`Serial port`" — action "`Print with newline`" (*Вывод с переносом*) — parameter
  "`Voltage`" from the "`Digital input`" component.

This update is used to print the current voltage to the serial monitor.

##### Final result

The final diagram of the debounce filter:

![Diagram of the debounce filter](images/shiftreg-diagram-final.png)

## Summary

In this lesson, we did not just study HSM but used it as a tool to control real devices. To
match the physical reality with a digital program, you learned the differences between
analog and digital input and worked with a photoresistor, a limit switch, and a shift
register.

Next, we will turn to two other languages that can also be used to program microcontrollers — C and C++.

## Additional materials

- [Introductory course on digital electronics "Fundamentals of circuit
  design"](https://platform.kruzhok.org/tpost/axxie2oba1-osnovi-shemotehniki) (in Russian)

