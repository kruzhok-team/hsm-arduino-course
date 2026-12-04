[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 2. State machines for controlling a traffic light on Arduino

This lesson will teach you to talk to devices in the way that suits them best—through a
control program. And although there are many approaches and programming languages, a
real programmer can always tell them apart and choose the one that best fits each
particular system.

## Theoretical part

If you want to dive into programming the Arduino controller with state machines and take
the lesson online, you can study just the theoretical part of the lesson.

### 2.1. Control programs

We live in a world of complex systems. Even on the way to school we meet plenty of
them—elevators, traffic lights, street lamps, entrance turnstiles. They are often
controlled automatically, without any human involvement: for example, street lamps are no
longer lit by hand—instead, light sensors switch the lamps on at night by themselves. This
level of automation is the achievement of programmers who developed special **control
programs** for such devices.

#### What are control programs?

A program fully controls how a system works. Devices cannot think for themselves—they
execute only the commands written in the program, and only in the order in which they are
written.

> **Interactive:** Try to write instructions for a robot that has to make fried eggs from
> three eggs.
>
> Recipes can also be seen as *control programs*. They are written for people, though, not
> for robots. So while the following instructions may be enough for a person:
>
> 1.  Get the ingredients ready: 3 eggs, salt (to taste), a piece of butter.
> 2.  Heat the frying pan, greasing it with butter.
> 3.  Carefully pour in the eggs and salt them.
> 4.  Fry over medium heat for 2–3 minutes until the egg white sets.
>
> a robot cannot cope with this clear sequence of actions. It hides a lot of things that
> are not clear at all:
>
> - What does "get ready" mean? Get ready where? In what?
> - How much is "salt to taste" or "a piece of butter"?
> - How do you heat the pan? Where do you grease it with butter?
> - Where do you pour the eggs? How do you do that if they are in their shells?
> - What is "medium heat"? What does "the egg white sets" mean?
>
> A person reading a recipe has experience that helps them understand **what is not
> written directly**—for example, that the eggs have to be *cracked first* and added to a
> pan *heated on the stove*. A robot has no such experience, so the actions for it must be
> described extremely precisely. For example, like this:
>
> 1.  Put 3 eggs on the kitchen table. Scoop 0.5 grams of salt into a teaspoon. Scoop
>     10 grams of butter into a tablespoon.
> 2.  Put the frying pan on the lower right burner of the electric stove. Turn on the
>     stove and set the heat of the lower right burner to "6".
> 3.  Using a spatula, cover the whole inner surface of the pan with a thin layer of
>     butter. Set a timer for 30 seconds.
> 4.  Crack 3 eggs into a separate cup, separating the shells from the white and the yolk.
>     Throw the empty shells away.
> 5.  When the timer goes off, pour the eggs from the separate cup into the pan and cover
>     it with a lid. Set a timer for 2 minutes.
> 6.  When the timer goes off, turn off the stove.
>
> The more detailed your instructions are, the more precisely the robot can carry out your
> task.
>
> **Question:** Could a robot cook fried eggs by following your instructions? What
> clarifications would be useful to add?

### 2.2. Key programming paradigms

#### What programming paradigms are there?

In programming, as in many fields of science, there are *paradigms*—sets of rules that
define a general view of how devices should be controlled and code should be organized,
without being tied to a particular language or program. We can single out two different
**paradigms**, which are discussed below.

The paradigm based on strictly following instructions is called **imperative** (*an
imperative is an order, a command*). The egg-frying task from the previous step belongs
to it—there are specific steps that the robot must follow exactly. Another example is a
washing machine, which also has a clear algorithm: fill with water → turn the drum for X
minutes → drain the water → spin.

The picture shows an example of a simple LEGO cooking robot:

![LEGO cooking robot](images/lego-cooker.png)

However, there are situations when it is impossible to write precise instructions for a
device. For example, when scientists send spacecraft to Mars, there is a lot they do not
know: where exactly the vehicle will land, when the rover's battery will run down, what
the weather on the planet will be like. Because of this uncertainty, the system cannot be
given a strict sequence of actions: drive to point A, take a soil sample, return to base,
unfold the solar panels, and switch to charging mode—this could simply destroy the
expensive vehicle if a dust storm is raging on Mars at that moment.

A selfie of the Curiosity rover:

![The Curiosity rover](images/curiosity.png)

Such uncertain situations are common on Earth too: just look at an elevator in a
high-rise building. Its work cannot be described strictly either, because we never know
for sure which floor the elevator will be called to next, where the passengers will go,
and whether other residents will call it at the same time along the way. **So how do we
program such devices?**

**Event-driven programming** is a great fit for such complex systems. In this paradigm,
instead of giving precise instructions, we set general rules so that the system can
switch to the right operating mode by itself depending on external factors. For example,
if a Mars rover receives a message from Earth, it changes its operating mode no matter
what it was doing at that moment. And this is not a hypothetical situation, but a [real
case](https://embeddedonlineconference.com/session/Mars_Perseverance_Software).

Thus, the imperative approach is convenient for programs that carry out specific known
steps, and the event-driven approach is convenient for controlling autonomous systems in a
poorly defined environment, for example, when they interact with people or other
autonomous systems. In this lesson, we will take a closer look at the more
flexible—event-driven—programming paradigm.

> **Question:** Can one device be programmed with both event-driven and imperative logic?
> If so, which device and why?

### 2.3. State machines

#### What are state machines?

State machines are one of the common implementations of the event-driven paradigm. The
name itself reveals the logic of this approach—we give the machine (a device or a system)
**states** that it can be in and *switch* between. This means that we need to find
*special operating modes* in the work of the system: in each of them, the system reacts
to events differently or performs actions typical of that mode. For example, for frying
eggs we can identify two big states—"Preparation" and "Frying". The first one will
include all the actions of preparing the ingredients and the cookware, and the second one,
the cooking of the eggs itself.

Let's look at one more example—the program of a microwave oven with a grill, presented as
a state machine:

![State machine for a microwave oven](diagrams/2/microwave.svg)

> **Question:** Doesn't the way the program is presented here seem unusual to you? What
> looks unfamiliar?

State machines are described with **diagrams**. A diagram is a visual way of representing
a program in which every element has its own meaning:

| **Element** | **What does it look like in the program?** | **Example in the program** | **Features** |
|----|----|----|----|
| States | Rectangles with rounded corners | `Heating`, `Grilling`, `Baking`, `Door_open` | States have names that describe the behavior of the system in that state.<br>Every state machine has an initial state—the one in which the execution of the state machine begins. The initial state is marked with an arrow coming from a filled circle. |
| Events | Placed on the transition arrows between states | `OPEN_DOOR`, `CLOSE_DOOR`, `GRILL`, `BAKE` | A change in the system and the world around it that matters to the control program.<br>There are *external events*—the ones that lead to a change of state.<br>The direction of the arrow shows FROM which state TO which state the switch happens. |
| Actions | Written inside states after the keywords `entry/` and `exit/` (on entering and on exiting the state) | `heater_on()` \[turn the oven on\], `set_temperature(0)` \[set the temperature to 0°\], `internal_lamp_off()` \[turn the lamp off\] | In state diagrams, we most often meet actions performed on entering and on exiting a state. |

Now, looking at the diagram with fresh eyes, let's reconstruct how the whole microwave
works. The initial state is `Heating`; right after entering it, the state machine goes to
the `Grilling` state. If the door is opened and the corresponding event occurs, the
heater is turned off for safety.

Note that the `Grilling` and `Baking` states are inside the `Heating` state; this is
called a **state hierarchy**. It means that `Heating` is the parent state, and `Grilling`
and `Baking` are its child states.

### 2.4. Programming a traffic light

To better understand how diagrams are built, let's solve the following problem:

> **Traffic light**
>
> Draw a state machine diagram for a traffic light that switches between the red, yellow,
> and green signals in turn during the day and blinks yellow at night.

We suggest that you first try to solve the problem yourself, and only then look at our
solution.

We recommend drawing diagrams on paper or on a whiteboard first, before using visual
editors or development environments.

All solutions are imperfect, and it is scientifically proven that learning from your own
mistakes is useful :)

#### Step 1. How the system works

As discussed in the previous lesson, the first thing to do is to draw a scheme of how the
system being programmed should work.

In our case, the problem statement itself describes how the traffic light should work.
There is a day mode, in which the red, yellow, and green LEDs light up one after another,
with an intermediate mode when two colors are lit. There is also a night mode, in which
the yellow LED turns on and off once a second. The switch between the modes happens when
the time of day changes.

![A traffic light by day and by night](images/semaphore-scheme.png)

*Labels: День — Day; Ночь — Night; кр. — red; желт. — yellow; зел. — green; 1с — 1 s;
мигает 1 раз в сек — blinks once a second.*

Below, we will look at a simpler version of the traffic light, without the intermediate
"red + yellow" mode that you can see on the streets in Russia.

#### Step 2. The state machine diagram

From the system description, we can identify two big states—`Day` and `Night`. The `Day`
state is divided into three more states by the LED colors—`Red`, `Yellow`, and `Green`.
The simplest event to switch between day and night can be a button press. Drawing all of
this on paper, we get the following diagram:

![Hand-drawn state machine diagram for the traffic light](images/semaphore-hsm-drawing.png)

*Labels: ДЕНЬ — DAY; НОЧЬ — NIGHT; КРАСНЫЙ — Red; ЖЕЛТЫЙ — Yellow; ЗЕЛЕНЫЙ — Green;
ВЫКЛ — Off; вход / вкл (кр) — entry / on(RED); вход / вкл (жел) — entry / on(YEL);
вход / вкл (зел) — entry / on(GRN); выход / выкл — exit / off; вход / выкл — entry / off;
1с — 1 s; КНОПКА_НАЖАТА — BUTTON_PRESSED.*

![State machine diagram for the traffic light](diagrams/2/semaphore-hierarchy.svg)

In the practical part, we will build the traffic light program on a breadboard.

### 2.5. State hierarchy

Hierarchy is found in many areas—from the behavior of pack animals to the career ladder at
work, from running a school to governing a country, from website domain names to the
organization of a computer's file system. But wherever we meet a hierarchy, it is always a
special order of relations between the elements of a system in which **lower levels are
subordinate to higher ones**.

For state machines, hierarchy plays an important role—it makes it possible to implement
**generalized behavior**. For example, it lets the program go to the `Night` state on the
`BUTTON_PRESSED` event no matter which of the child states of `Day`—`Red`, `Yellow`, or
`Green`—the program was in before. If we decided to draw the diagram without hierarchy, we
would have to draw an extra transition from each of the day states, which would clutter
the diagram a lot:

![Hand-drawn state machine diagram for the traffic light, without hierarchy](images/semaphore-hsm-drawing-2.jpg)

*Labels: КРАСНЫЙ — Red; ЖЕЛТЫЙ — Yellow; ЗЕЛЕНЫЙ — Green; Желтый-ночь — Yellow-night;
ВЫКЛ — Off; вход / вкл (кр) — entry / on(RED); вход / вкл (жел) — entry / on(YEL);
вход / вкл (зел) — entry / on(GRN); выход / выкл — exit / off; вход / выкл — entry / off;
1с — 1 s; КНОПКА_НАЖАТА — BUTTON_PRESSED.*

![State machine diagram for the traffic light, without hierarchy](diagrams/2/semaphore.svg)

And in more complex programs, with many times more states, the diagram would become
bulky and hard to understand without hierarchy. So hierarchy lets us reduce the number of
transition arrows in a diagram and make it more readable and concise.

The picture shows a well-designed hierarchy in the state machine diagram of a dog on a
walk:

![State machine diagram for a dog on a walk](images/dog.png)

## Practical part

For the practical part, you can use any available electronics kit based on the Arduino
controller, or the controller itself with simple electronic components. You can also use
the Cyberiada IDE editor to learn how to work with diagrams, and online Arduino simulators
to assemble electronic circuits.

### 2.6. Assembling the circuit

The task for the practical part:

> **Traffic light on Arduino**
>
> Write a program for a traffic light that switches between the red, yellow, and green
> signals in turn during the day and blinks yellow at night. Then build this traffic light
> based on the Arduino microcontroller.

First, let's assemble the circuit on a breadboard. For this, we will need:

- an Arduino UNO microcontroller;
- 1 tactile button;
- 3 resistors of about 220 Ω (180–300 Ω);
- 1 resistor of about 10 kΩ;
- 3 LEDs (1 red, 1 yellow, 1 green);
- 10 male-to-male jumper wires;
- 1 breadboard.

![Connecting the traffic light to Arduino](images/semaphore-arduino.png)

### 2.7. Moving the diagram to the Cyberiada IDE editor

Moving an intermediate diagram from paper to the editor is a great opportunity to rethink
it. If you watch a real traffic light more closely, you will notice that we missed one
more important state—the red and yellow signals lit at the same time. Let's add it to the
digital diagram.

Open the Cyberiada IDE editor and create a new file for the "Arduino UNO" platform. Add
the necessary components to the program:

- a Timer (*Таймер*) for the day mode;
- a Timer for the night mode;
- a red LED (*Светодиод*) (do not forget to choose the pin the LED will be connected to);
- a yellow LED (do not forget to choose the pin the LED will be connected to);
- a green LED (do not forget to choose the pin the LED will be connected to);
- a Button (*Кнопка*) (do not forget to choose the pin the button will be connected to
  and the pull-down, to ground).

Then create the following program:

| **State** | **Explanation** |
|----|:---|
| "Day mode" | The `Day mode` state is the initial one; in it, the program switches in turn between the following child states:<br>• the red LED lit<br>• the red and yellow LEDs lit<br>• the green LED lit<br>• the yellow LED lit. On exit, we stop the timer. |

The state machine for the day mode:

![State machine for the traffic light: the Day state](images/semaphore-diagram-day_new.png)

| **State** | **Explanation** |
|----|----|
| "Night mode" | If the button was pressed, we go to the `Night mode` state, which has two child states:<br>• the yellow LED lit<br>• the LED turned off<br>The transition between them happens on the `Timer.Timeout` (*Таймер.Тайм-аут*) event. On exit, we stop the timer. <br>Note that we already built a similar program in the previous lesson.|

The state machine for the night mode:

![State machine for the traffic light: the Night state](images/semaphore-diagram-night_new.png)

The complete program will look like this:

![State machine diagram for the traffic light](images/semaphore-diagram_new.png)

Check that the program works correctly: the LEDs switch once a second (red, red + yellow,
green, yellow), and pressing the button switches to the night mode with the yellow LED
blinking.

## Summing up

In this lesson, we got to know two programming paradigms—imperative (the commands are
given in a strict sequence) and event-driven (all possible states and the rules of
transitions between them are given). We also dived into state machines—the language that
will be our main one both in the following lessons and for solving the problems of the NTO
Junior olympiad (the junior track of the Russian National Technology Olympiad).

The next lesson will take a deeper dive into the HSM language for programming smart
devices with state machines and the event-driven programming paradigm.

## Additional materials

- [The standard of the extended hierarchical state machine programming
  language](https://kruzhok.org/tpost/cfgv6yn3v1-almanah-kiberfiziki-vipusk-1) (in
  Russian) // Almanac of Cyber-Physics: Issue 1, 2024 / Eds.: A. I. Fedoseev, O. E.
  Kuskova—Moscow: Association of Technology Club Participants, National Cyber-Physical
  Platform, 2025.
- [The "Technology and Cyber-Physics" educational course for the NTO Junior
  track](https://orbita.education/ru/RU/events/101/488/7590) (in Russian) (2025–2026
  school year);
- [The "States"
  module](https://tutor.lektorium.tv/programmirovanie-avtonomnyh-sistem/sostoyaniya) (in
  Russian) of the online course "Programming autonomous systems with the example of the
  game 'Berloga: Apiary Defence'";
- [The "Events"
  module](https://tutor.lektorium.tv/programmirovanie-avtonomnyh-sistem/sobytiya) (in
  Russian) of the online course "Programming autonomous systems with the example of the
  game 'Berloga: Apiary Defence'".
