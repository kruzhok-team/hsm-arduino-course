[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# 3. Basics of state machine programming: states and events in a program

In the previous lessons, we got to know state machines intuitively — through the editor
interface and everyday examples. However, to create truly complex and interesting
programs, it is important to understand the basics of the language. This lesson is devoted
to exactly this kind of deeper introduction.

## Theoretical part

To dive into state machine programming and take the lesson online, you can
study just the theoretical part of the lesson.

### 3.1. HSM features

#### Who came up with programming state machines?

Finite automata and state machines are the foundation of computer science. Back in the
first half of the 20th century, the British mathematician Alan Turing formulated the
concept of an ideal machine, later called the *"Turing machine"*, which could perform any
computation. Such a machine is a set of states and rules of transitions between them,
controlled by a sequence of symbols coming to its input. This concept became the basis of
the first computers, which we recalled in the first lesson.

Any central processing unit or controller is a huge and very complex state machine
controlled by machine code — each step of a program changes the internal state of the
controller and/or of the computer's memory. No wonder the concept of state machines
(statecharts) has become widely used for creating programs, even for describing the
behavior of characters in video games!

State machines are used most visibly in the design of complex systems. In the
international standard of visual diagrams for software design — the Unified Modeling
Language (UML) — a whole chapter is devoted to state machines as a visual language for
describing the behavior of complex systems. In Russian, we suggest the abbreviation
"**ПРИМС**", which stands for **П**рограммирование **Р**асширенных **И**ерархических
**М**ашин **С**остояний (extended hierarchical state machine programming). The English
version of the course uses the short form **HSM** (from *hierarchical state machine*)
instead, like the Cyberiada editors.

HSM is an industrial language, like UML. Thanks to the in-depth work of
[international](https://www.state-machine.com/) and
[Russian](https://platform.kruzhok.org/programming) (in Russian) developers, HSM is used
to program very different devices — from Mars rovers to [video
games](https://games.kruzhok.org/courses/1) (in Russian). Since 2024, Russia has adopted
preliminary national standards (ПНСТ) on state machine programming — [PNST
984-2024](https://docs.cntd.ru/document/1310904414) and [PNST
1044-2025](https://docs.cntd.ru/document/1315271883) (both in Russian).

#### What are the key elements of HSM?

> **Question:** Remember the state machine diagrams from the previous lessons. What
> elements did they consist of?

The HSM language has three key elements — states, events, and actions. They appear in
*every* program, no matter what you are programming: a door with an intercom, a game
character, or an elevator. These elements can be compared to kitchenware — they have a
certain function and appearance, but each programmer fills them with their own
ingredients. Let's look at each element in more detail.

### 3.2. States

The very first element we will study is the **state**. A state machine is, in essence, a
set of possible states and the rules for transitions between them.

A state is an operating mode of a system in which certain actions are performed. We often
come across states in the devices around us: microwave ovens and multicookers have
operating modes, and a laptop can go into sleep mode. It is important to note that a state
is a *lasting* complex process (for example, searching or approaching), not a single
command (turn on the scanner or drive to point A).

In diagrams, states are drawn as **rectangles with rounded or beveled corners** and
**must always have a name**. The name should always clearly reflect the process carried
out in this state.

![State machine diagram for a robot vacuum cleaner](diagrams/3/simple-hoover.svg)

> **Question:** Look carefully at the diagram of the robot vacuum cleaner and name all the
> states in the program.

This program has four states — "`Searching for debris`", "`Cleaning up debris`", "`Approach`", and
"`Cleaning`". Moreover, it also shows a state hierarchy — "`Cleaning up debris`" contains two
child states, "`Approach`" and "`Cleaning`".

Let's reconstruct how the whole robot vacuum cleaner works. The program starts in the
"`Searching for debris`" state, where the robot activates its sensor and looks for the
debris nearest to it. When debris is found (the `Sensor.TargetAcquired` trigger), the
program goes to the "`Approach`" state, in which the robot moves toward the detected target.
As soon as the robot is close enough to the debris to pick it up, the
`Vacuum.TargetInRange` trigger is raised, and the program goes to the "`Cleaning`" state,
where the debris is cleaned up. As soon as the debris is removed, the program returns to
where it started.

Note that the robot is always in a single, definite state. This is one of the most
important rules of the state machine language: **at any moment, the system is in only one
state at each level of the hierarchy.**

> **Try it yourself:** Watch [a clip from the cartoon "Nu,
> Pogodi!"](https://disk.360.yandex.ru/i/FxUp524Nxu9-9g) (in Russian; "Well, Just You
> Wait!", a classic Soviet cartoon about a Wolf and a Hare) and write down all the states
> the Hare's red robot was in.
>
> Four key states can be identified in the robot's behavior:
>
> - "`Waiting`" — until the Hare opened the box, the robot did nothing. This is a very
>   common state in many household devices — waiting for an interaction to start.
> - "`Handing over control`" — a short state in which the robot handed the remote control
>   over to the Hare.
> - "`Dancing`" — the robot went into this state twice: when the Hare pressed the button for
>   the first time and after it defeated the Wolf's robot.
> - "`Fighting`" — the state of the sword fight with the Wolf and his robot.
>
> If we draw them as a diagram, we get the following program:
>
> ![Red robot diagram](diagrams/3/red-robot.svg)
>
> Note that the "`Waiting`" state is empty: nothing happens in it — adding commands is not
> required. In the other states, though, you can describe the commands in more detail if
> you like — for example, split the "`dance`" command into "`jump left`" and "`jump
> right`". However, it is important to note that these are separate commands: there is no
> point in making them separate states, because they are one-time actions, not a process.

### 3.3. Events

The second most important element of state machine diagrams is the **event**. While
states denote the operating modes of a device, events are related to changes of those
modes. Hence the name of this programming approach — event-driven.

Events are changes in the system and the world around it that matter to the control
program. They set the dynamics of the program and make it possible to reflect the complex
behavior of an autonomous system in an environment that is not known in advance. Event
names are often phrased as a completed action — for example, "`target lost`", "`timer
expired`", "`door opened`", and so on.

In this course "events" which lead to the change of state - related to occuring transition - 
are called "triggers", following the naming rules in UML 2.5.1.

It is important that two transitions with the same trigger cannot leave one state without
mutually exclusive conditions; otherwise, the state machine would end up in an undefined
state. The exception is transitions with *guard conditions*, which resolve this conflict
and will be discussed later.

Let's distinguish two kinds of transitions — **external** and **internal**.

#### External transitions

External transitions are drawn as lines with arrows labeled with an event, and they *lead
to a change of state*. The direction of the arrow shows *from* which state *to* which
state the program goes when the event occurs.

As an example, let's go back to the diagram of the robot vacuum cleaner. All transitions
in this program are external — they are drawn as arrows and lead to a change of state. For
example, the transition on the `Sensor.TargetAcquired` trigger changes the state from
"`Searching for debris`" to "`Approach`".

![Diagram for the robot vacuum cleaner](diagrams/3/simple-hoover-sm.svg)

#### Internal transitions

Internal transitions, in turn, make it possible to perform actions without changing the
current state. For example, when you need to change the color of the bulb in a smart lamp,
it is inconvenient to create a separate state. It is sensible to put the color change into
the "`On`" state as an internal transition on the "`ColorSwitchChanged`" trigger.

An example of a smart lamp:

![Smart lamp](images/smartlamp.png)

Controlling a smart lamp may look like this:

![Controlling a smart lamp](images/smartlamp-control.png)

*Labels: Цвета — Colors; Огненный — Fiery; Тёплый свет — Warm light; Мягкий свет — Soft light; Белый свет — White light; Дневной свет — Daylight; Холодный свет — Cool light; Туманный — Misty; Небесный — Heavenly; Красный — Red; Коралловый — Coral; Оранжевый — Orange; Жёлтый — Yellow; Салатовый — Lime; Зелёный — Green; Изумрудный — Emerald; Бирюзовый — Turquoise; Лампочка — Lamp; Пульт — Remote; Голосовые команды — Voice commands; Включено — On; Цвет — Color; Яркость — Brightness.*

The diagram for the smart lamp:

![State machine diagram for the smart lamp](diagrams/3/smart-lamp.svg)

As you can see in the diagram, internal transitions are drawn inside the state rectangle,
next to the entry and exit actions. In the text form of a diagram, internal transitions
are written as a name followed by a slash (`/`); the arguments of the corresponding event,
if any, can be given in parentheses.

> **Try it yourself:**
>
> 1.  Look at the diagram and guess which events should be on the transitions:
>
> ![Simple state machine diagram for a dog](images/dog-sleeps.png)
>
> The most logical events linking the sleeping and awake states are "`Woke up`" and
> "`Fell asleep`".
>
> ![Simple state machine diagram with transitions for a dog](images/dog-sleeps-transitions.png)
>
> Your wording may differ slightly. The main thing is to check that your events:
>
> - make sense (can the program really go to the right state on this event?)
> - are phrased as completed actions (answer the question "What has been done?")
>
> 2.  Look at the diagram of a dog's walk. Add the missing events on the
>     external transitions. Guess which events could be inside the "`Walking`" state and
>     what actions they would lead to.
>
> ![Final state for the walk](images/dog-final-state.png)
>
> The transitions between the states are clearly related to moving from place to place,
> so the events on the external transitions could be the following:
>
> ![Final state for the walk with transitions](images/dog-transitions.png)
>
> The internal events, most likely, will be related to the objects and actions the dog
> meets on the street — the main thing is that these events do not change the essence of
> the walk state. Examples of such events could be:
>
> - "`tree_detected`" — sniff it;
> - "`owner_took_out_a_treat`" — follow a command;
> - "`owner_threw_the_ball`" — bring the ball back;
> - "`other_dog_detected`" — play with it;
> - and so on.

### 3.4. Programming a system of traffic lights

To consolidate what we have learned about states and events, let's solve a harder problem
about traffic lights:

> **A system of traffic lights at an intersection**
>
> Draw a state machine diagram for a system at an intersection that consists of a traffic
> light for cars and a traffic light for pedestrians. When there are no pedestrians, the
> light for cars is always green. If a pedestrian has pressed the button, their light
> turns green, and the cars must stop.

We suggest that you first try to solve the problem yourself, and only then look at our
solution.

We recommend drawing diagrams on paper or on a whiteboard first, before using visual
editors or development environments.

Such a traffic light system has three operating modes: 1) when there are no pedestrians;
2) when a pedestrian has come up and is waiting; 3) when the pedestrian may cross the
street. Since we coordinate the work of two traffic lights, the most important thing is to
understand which color each of them shows at every moment.

![How the pedestrian crossing works](images/semaphore-walker.jpg)

A state machine diagram shows this clearly:

- "`No pedestrians`": green for cars, red for pedestrians.
- "`Pedestrian waiting`": for cars, green blinks and then yellow comes on; red for
  pedestrians.
- "`Pedestrian may cross`": red for cars, green for pedestrians.

We can suggest the following state machine diagram:

![State machine diagram for a simple traffic light](diagrams/3/semaphore-crossing.svg)

Note that this diagram uses a state hierarchy. When a pedestrian comes up and presses the
button, the program goes to the "`Pedestrian waiting`" state. This state contains two
more — "`Green blinking`" and "`Yellow`". The program stays in each of the child states for
3 seconds, until the timer fires. On exiting the state, the timer is stopped. The
"`Pedestrian waiting`" state also has its own initial pseudostate. It is needed so that on
entering the state it is clear which child state to start the execution from.

In the proposed simple logic of the pedestrian crossing, the traffic light for cars will
switch to "red" on every button press. Usually more complex logic is used — a special delay
that prevents the pedestrian phase from being turned on again too soon. Let's say crossing
is possible only once every two minutes. Try to modify the scheme so that it implements
this more complex traffic light logic.

An example solution could be the following diagram:

![Complex state machine diagram for the traffic light](diagrams/3/semaphore-crossing-complex.svg)

In the practical part, you can try to build such a traffic light system with Arduino.

## Practical part

For the practical part, you can use any available electronics kit based on the Arduino
controller, or the controller itself with simple electronic components. You can also use
the Cyberiada IDE editor to learn how to work with diagrams, and online Arduino simulators
to assemble electronic circuits.

### 3.5. Assembling the circuit

The task for the practical part:

> **A system of traffic lights at an intersection (practice)**
>
> Write a program for a system at an intersection that consists of a traffic light for
> cars and a traffic light for pedestrians. When there are no pedestrians, the light for
> cars is always green. If a pedestrian has pressed the button, their light turns green,
> and the cars must stop.
>
> Then build this traffic light system based on the Arduino microcontroller.

Let's implement the simple traffic light scheme discussed above. First, let's assemble the
circuit on a breadboard. For this, we will need:

- an Arduino Uno microcontroller;
- 1 tactile button;
- 5 resistors of about 220 Ω (180–300 Ω);
- 1 resistor of about 10 kΩ;
- 5 LEDs (2 red, 1 yellow, 2 green);
- a breadboard.

The wiring diagram of the components and the Arduino controller:

![Wiring diagram of the traffic light and the controller](images/semaphore-3-arduino.png)

The circuit diagram:

![Circuit diagram of the traffic light and the controller](images/semaphore-3-schema.jpg)

### 3.6. Moving the diagram to the Cyberiada IDE editor

Open the Cyberiada IDE editor and create a new file for the "Arduino Uno" platform. Add
the necessary components to the program:

- Timer (*Таймер*)
- Red LED (*Светодиод*) (for cars)
- Red LED (for pedestrians)
- Yellow LED (for cars)
- Green LED (for cars)
- Green LED (for pedestrians)
- Pedestrian button (*Кнопка*)

Then create the following program:

![State machine diagram for the traffic light in Cyberiada IDE](images/semaphore-3-diagram_new.png)

| **State** | **Explanation** |
|----|:---|
| "`No pedestrians`" | Cars always get green, pedestrians get red (on entry, we turn on the corresponding LEDs).<br>The transition to the next state happens on the "`PedestrianButton.Click`" (*КнопкаПешехода.Клик*) trigger |
| "`Pedestrian waiting`" | Consists of two child states:<br>• "`Green blinking`": on entry, the green (car) LED blinks and the timer is started for 3 seconds; on exit, we turn the LED off.<br>• "`Yellow`": on entry, we turn on the yellow (car) LED; on exit, we turn it off.<br>The transition to the next state happens on the "`Timer.Timeout`" (*Таймер.Тайм-аут*) trigger (because timers are periodic — they fire once per the set interval unless they are stopped).<br>On exiting the state, we turn off the red (pedestrian) LED and reset the timer. |
| "`Pedestrian may cross`" | Cars get red, pedestrians get green. In addition, we start the timer for 20 seconds. On exit, we turn off the lit colors and stop the timer. <br>The transition to the initial state happens on the "`Timer.Timeout`" trigger |

## Summing up

In this lesson, you got to know two basic concepts of state machines and event-driven
programming more closely — states and events. Now you can design your own state machines
that control all kinds of processes and use them to program controllers.

The next lesson will introduce other features of the state machine language and look at a
real project that uses this technology to program controllers.

## Additional materials

- [The standard of the extended hierarchical state machine programming
  language](https://kruzhok.org/tpost/cfgv6yn3v1-almanah-kiberfiziki-vipusk-1) (in
  Russian) // Almanac of Cyber-Physics: Issue 1, 2024 / Eds.: A. I. Fedoseev, O. E.
  Kuskova — Moscow: Association of Technology Club Participants, National Cyber-Physical
  Platform, 2025.
- Voevodin, I. G., Voevodina, A. I., Tsyrulnikov, E. S., Shumak, K. A. [Fundamentals of
  event-driven programming and extended hierarchical state machine programming
  (HSM)](https://kruzhok.org/tpost/8ci7m845y1-osnovi-sobitiinogo-programmirovaniya-i-p)
  (in Russian). Moscow: Association of Technology Club Participants, 2024.
- [The online course "Programming autonomous systems with the example of the game
  'Berloga: Apiary Defence'"](https://www.lektorium.tv/programmirovanie-avtonomnyh-sistem)
  (in Russian).
