[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 4. The state machine programming language (HSM) for real devices

This lesson takes a deeper look at the HSM language. We will study the third key
element — the action — and get to know a number of secondary but no less important elements. In
the practical part, we will program a device for the game Capture the Flag.

## Theoretical part

To get into programming the Arduino controller with state machines and to take the lesson
online, you can study only the theoretical part of the lesson.

### 4.1. Actions

Although **actions** of various devices have already appeared many times in our diagrams in
the previous lessons, there is still a lot we can learn about this third most important
element of state machines.

As a rule, we can easily see what our system *does*: it drives off, heats up, lights up, and
so on. These actions are the result of executing **commands** of the device subsystems:
"`move to target`", "`turn_oven_on`", "`turn_lamp_on`". In development environments, actions are
usually composite and can be built by the formula: module/component + command + parameter
(if needed). For example, turning on an LED in the Cyberiada IDE is written like this:
"`LED.Turn on(red)`" (*Светодиод.Зажечь(красный)*). And the action that disables a timer
needs no parameter: "`Timer.Disable`" (*Таймер.Отключить*).

Most often, actions are placed at the **entry** and the **exit** of a state. *Entry actions*
run when the state machine moves ***into*** this state. For example, in the diagram of a
microwave oven with a grill, entering the "`Heating`" state turns on the heater
("`heater_on()`"), and entering "`Door open`" turns on the lamp ("`internal_lamp_on()`"). Note
that these actions follow the slash of the special "`entry/`" mark.

![Microwave with a grill](diagrams/2/microwave.svg)

*Exit actions* are triggered when the current state is ***replaced*** by another one
because of an event. For example, on exit from "`Grilling`" the grilling timer is disarmed
("`disarm_time_event()`"), and on exit from "`Baking`" the temperature is set to 0 °C
("`set_temperature(0)`"). These actions follow the "`exit/`" mark.

Note that in state machine diagrams **entry and exit are not events**, but special
technical notations that let us perform actions when the states switch. An entry or exit
behavior may consist of several commands executed one after another.

Besides entry and exit, actions can also follow events — on transitions and inside states.
Then the actions are written after the event name and the slash character. Let's look at
this using the simplest diagram of a lighthouse.

![Lighthouse](images/lighthouse.jpg)

![Lamp diagram](diagrams/4/lamp-1.svg)

The lighthouse has two basic states: "`Shining`", when it is night and ships need the light to
find their way, and "`Daytime break`", when the lighthouse light cannot be seen because of the
sun, so it makes sense to turn it off. This program is similar to the smart lamp from the
previous lesson: the actions that turn the lamp on and off are performed inside the
corresponding states. However, this program can be built in a different way too:

![Lamp diagram 2](diagrams/4/lamp-2.svg)

In the second case, the lamp is turned off on exit from the "`Shining`" state, and the
"`Daytime break`" state stays empty. This organization of the program is very logical from the
point of view of state management: we finish all the actions in the old state so that in the
new one we can perform completely new commands.

There is even a third way to structure this diagram, where the lamp is turned off not inside
the states, but on the transition after the "`ButtonOFF`" trigger.

![Lamp diagram 3](diagrams/4/lamp-3.svg)

All three programs implement the same system behavior. So the programmer who creates a state
machine diagram can choose the way of describing the actions in the program that suits the
task best and is convenient and concise.

### 4.2. Other HSM elements

As we mentioned in the previous lessons, HSM has three key elements: states, events, and
actions. However, there are a few more important elements that let you create complex and
interesting programs.

#### Guard conditions

Transitions can have **guard conditions**: a filter that lets the machine ignore triggers if
the condition is not met. Conditions are written in square brackets after the event name.

Guard conditions are handy in combination with regular timer events to perform actions when
some parameter of the device reaches a threshold value (the distance to a target, the battery
charge level, the distance traveled, etc.).

For example, our lighthouse can be switched on and off not manually, but by automatically
monitoring the light level.

![Lamp diagram 4](diagrams/4/lamp-4.svg)

To do this, the transition between the states will happen on the "`TIMER_30MIN`" trigger with
the guard conditions "`light_level > 30%`" and "`light_level < 30%`". This means that every 30
minutes the system checks the outside light level. When it rises above 30% (day comes), the
lighthouse turns off, and when it drops below (night comes), the lighthouse turns on. If the
threshold value is not reached, the transition will not happen: the trigger will be ignored.

#### Choice pseudostate

Another interesting element is the **choice pseudostate**. It lets you implement
branching — when the system has different operating scenarios depending on some parameter. The
choice pseudostate is drawn as a diamond with arrows going from it to the corresponding
states.

For example, imagine that in bad weather, when ships cannot moor in the port, our lighthouse
must show a red light, and in all other cases it must shine white. To avoid creating
separate states and extra transitions with guard conditions, we will use a choice
pseudostate.

![Lighthouse diagram](diagrams/4/lighthouse.svg)

If there is a storm warning at sea (the "`wind_force>=7`" condition), the machine moves to the
"`Shining::Unsafe`" state and the red light turns on. Otherwise (the "`else`" condition), the
white light turns on.

#### Initial and final states

The **initial** and **final** states are a way to mark the beginning and the end of the
state machine's work in a diagram. We have already met the *initial* state in our programs:
it is the state that becomes active when the state machine starts or when the parent state is
entered. It is drawn as an arrow from a filled circle and is present in *every* diagram:
without it, the program simply will not start.

![Initial state](images/initial.png)

It is useful to set the initial state not only at the beginning of the program, but also
inside every parent state: this makes the transitions simpler. In the last lighthouse
diagram, the "`Shining`" state has an initial pseudostate: this lets the transition lead to the
state without pointing to a specific child state and still keeps the program correct.

A state machine may also have a *final state*, although in practice it is not always added.
It ends the work of the state machine, or of the composite state that contains it, for good,
and it is drawn as a filled circle surrounded by another circle.

![Final state](images/final.png)

### 4.3. Programming a real device

#### How does a computer remember everything?

Autonomous systems, just like people, have *memory*: a special storage where data is kept
for later use. It uses a special language — binary encoding, which means that everything is
written as ones and zeros. This is needed so that the processor (the brain of the system) can
read data from memory and write data to it. Programs use ***variables*** to access memory.

A variable is a memory cell that stores certain data. In state machines, the Counter module
(*Счетчик*) is often used for such cells. With it, you can store values and perform
mathematical operations on them — first of all, addition and subtraction.

At the beginning, it is important to *initialize* the counter: give it an initial value
before the program starts, usually "0". If you don't, the program may produce an error or
use random data from memory.

#### Solving the problem

Now let's use what we know about all the new elements and try to solve a problem of
programming a real device: a winner detector for the game Capture the Flag.

Capture the Flag is a team competition whose goal is to hold the flag as long as possible. As
soon as the flag passes to one of the teams, that team presses a special clock similar to a
chess clock, except that it uses a stopwatch instead of a countdown timer. A standard game
lasts about 3 minutes, and the team that held the flag for the longer time wins.

![Chess clock](images/chess-clock.png)

Let's try to program such a winner detector:

> **Capture the Flag**
>
> Design a program for a winner detector of the game Capture the Flag that makes the
> system work as follows:
>
> - counts the time of the game session (3 minutes by default);
> - counts the flag holding time for each of the two teams;
> - announces the winner by turning on the corresponding LED.

A small hint: the holding time should be counted with a variable. We recommend that you
first try to solve the problem on your own and only then look at our solution.

From the problem statement, we can pick out three key operating modes of the future system:

1.  Waiting for start;
2.  Game — starting the timer and counting how long each team holds the flag;
3.  Results — announcing the winner of this game session.

Based on these modes, we can draw the following state machine diagram:

![State machine diagram for the game](diagrams/4/hsm-box-simple.svg)

A short commentary on the diagram:

| **State** | **How it works** |
|----|----|
| "`Waiting for start`" | An empty state for waiting. As soon as the start button is pressed, the 3-minute timer starts and the machine moves to the next state, "`Game`". |
| "`Game`" | The parent state that contains three child states: "`Waiting for capture`", "`Reds`", and "`Greens`".<br>When the game session time is over, the machine moves to the choice pseudostate in the "`Results`" state. |
| "`Waiting for capture`" | The game starts in this state, because neither team holds the flag yet.<br>The transition out of the state occurs if one of the teams presses its button for the first time. |
| "`Reds`" | On entry to the state, the red lamp turns on. Once a second, the red counter is updated by adding one.<br>The transition out of the state occurs if the green team presses its button. |
| "`Greens`" | On entry to the state, the green lamp turns on and the red one turns off. Once a second, the green counter is updated by adding one.<br>The transition out of the state occurs if the red team presses its button. |
| "`Results`" | The machine enters the state when the timer expires. The state contains a choice pseudostate that compares the counter values of the two teams. |
| "`Reds won`" | If the red counter is greater than the green counter, the machine moves to this state. On entry, the red lamp blinks. |
| "`Greens won`" | If the green counter is greater than the red counter, the machine moves to this state. On entry, the green lamp blinks. |
| "`Draw`" | If the counter values are equal, the machine moves to this state, and both lamps blink. |

Note that this version of the diagram uses almost all the elements we have studied: states,
internal and external transitions, events and triggers, actions, the initial pseudostate, 
guard conditions, the choice pseudostate, and the state hierarchy.

In the practical part, we will build a complete winner detector device from this diagram.

## Practical part

For the practical part, you can use any of the available electronics kits based on the
Arduino controller, or the controller itself with simple electronic components. You can also
use the Cyberiada IDE editor to learn how to work with diagrams, and online Arduino
simulators to build electronic circuits.

### 4.4. Assembling the device

You will need the following components:

- Arduino Uno microcontroller;
- 3 tactile buttons;
- 2 LEDs;
- 2 resistors of about 220 Ω;
- 3 resistors of about 10 kΩ;
- 1 breadboard.

Then build the following circuit with the Arduino:

![Connecting to the Arduino](images/hsm-box-arduino.png)

It corresponds to this circuit diagram:

![Circuit diagram for the game](images/hsm-box-scheme.jpg)

### 4.5. Moving the diagram to the Cyberiada IDE editor

Open the Cyberiada IDE editor and create a new file for the Arduino Uno platform. Add the
necessary components to the program:

- Start button
- Reds button
- Greens button
- Session timer
- One-second timer
- Red LED
- Green LED
- Red counter
- Green counter

Since we add many components of the same type (two counters, two LEDs, two timers, three
buttons), it may be hard to recognize them quickly in the diagram. To avoid mistakes, you can
add a label (*Подпись*): a caption of up to 3 characters in a color of your choice. The
label can be set when you create or edit a component.

![Adding a component in the Cyberiada IDE](images/cybide-add-component.png)

The list of the added LED components, Reds (*Красные*) and Greens (*Зеленые*):

![List of the added components](images/cybide-components-list.png)

The list of the added counter components, Red score (*Очки красных*) and Green score
(*Очки зеленых*):

![List of the added counter components](images/cybide-components-counters-list.png)

Then create the following program:

![Simple diagram](images/hsm-simple-diagram.png)

More detailed screenshots of individual states:

![Diagram states 1](images/hsm-simple-diagram-1.png)

![Diagram states 2](images/hsm-simple-diagram-2.png)

![Diagram states 3](images/hsm-simple-diagram-3.png)

If you like, you can implement a more interesting and complex program for the winner
detector. The countdown, the current team scores, and the results should be shown on a mini
display (LCD1602 with an I2C connection). The Cyberiada IDE has no such component yet, but
try to modify the diagram on paper or in an electronic editor.

The following diagram can serve as an example of a solution:

![Diagram for the Capture the Flag game](diagrams/4/hsm-box.svg)

In addition, the device itself can be put into a plastic case:

![Case for the device](images/hsm-complex-box.png)

![Inside the device](images/hsm-complex-internal.png)

You can learn more about the documentation of this project in the [GitHub
repository](https://github.com/dralex/hsm-box).

In the lesson on programming Arduino controllers with HSM and C++, this example will be
discussed in more detail.

## Summary

In this lesson, you have finished learning all the most important elements of HSM. Now you
can create programs with smarter logic: a complex organization of states, branching in the
operating scenarios, condition checks on transitions, and actions placed in different parts
of the diagram. This lesson is coming to an end, but you can continue learning in the next
lesson, which continues programming Arduino controllers with HSM and C++.

A short test to check what you have learned is waiting for you. We believe you will do
great :)

## Additional materials

- [Introduction to finite automata and state
  diagrams](https://cyberphys.ru/t/vvedenie-v-konechnye-avtomaty-i-diagrammy-sostoyanij/20)
  (in Russian)
- [The standard of the extended hierarchical state machine programming
  language](https://journal.kruzhok.org/tpost/cfgv6yn3v1-almanah-kiberfiziki-vipusk-1) (in Russian) //
  Cyber-Physics Almanac: Issue 1, 2024 / Eds.: A. I. Fedoseev, O. E. Kuskova. Moscow:
  Association of Technology Club Participants, the National Cyber-Physical Platform, 2025.
- Voevodin, I. G., Voevodina, A. I., Tsyrulnikov, E. S., Shumak, K. A. [Fundamentals of
  event-driven programming and extended hierarchical state machine programming
  (HSM)](https://journal.kruzhok.org/tpost/8ci7m845y1-osnovi-sobitiinogo-programmirovaniya-i-p) (in
  Russian). Moscow: Association of Technology Club Participants, 2024.
