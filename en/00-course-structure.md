[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# Course structure

Course authors: Anita Khodova, Alexey Fedoseev, and Gleb Chekmarev

This mini-course is an introduction to programming autonomous digital devices in the HSM
visual language and in C++. Eight lessons lie ahead of us:

1.  [Introduction to digital electronics and microcontrollers](01-digital-electronics.md)
2.  [State machines for controlling a traffic light on Arduino](02-traffic-light-sm.md)
3.  [Basics of state machine programming: states and events in a program](03-states-and-events.md)
4.  [The state machine programming language (HSM) for real devices](04-hsm-language.md) and [the intermediate test of the course](04-1-intermediate-test.md).
5.  [Control with sensors: analog and digital ports](05-sensors.md)
6.  [How a microcontroller works. The C++ language for programming microcontrollers](06-mcu-and-cpp.md)
7.  [Programming Arduino in C++. Generating code from state machines](07-arduino-cpp.md)
8.  [Controlling external devices: using motors and
    relays](08-motors-and-relays.md) and [the final test of the course](08-1-final-test.md)

Each lesson consists of two parts. The **theoretical** part will help you dive into the
basics of programming in HSM and C++—we will learn the main elements of the languages and
create our first programs in the corresponding editors. The **practical** part is devoted
to working with hardware—how to connect components on a breadboard and how to flash the
Arduino microcontroller. The course takes 16 academic hours in total (an academic hour is
45 minutes).

## Hardware

The practical part of the lessons needs the following typical set of hardware:

- Arduino Uno microcontroller;
- resistors—220 Ω, 10 kΩ;
- LEDs—red, yellow, green;
- tactile buttons;
- CD4015BE shift register;
- GL5516 photoresistor;
- DM-03P microswitch (limit switch);
- relay;
- servo;
- male-to-male jumper wires;
- breadboard.

If you do not have the hardware, don't worry—you do not have to solve the tasks of the
practical part to complete the course in full.

## Recommended software

- [Cyberiada IDE](https://method.insitulab.pro/cyberiada) (site in Russian), a Russian
  development environment for programming smart systems with *state machines*;
- [CyberiadaPro](https://github.com/dralex/CyberiadaHSM-Editor), a professional Russian
  development environment;
- Arduino IDE;
- Any available online Arduino simulator—for example, [Robotics
  Lesson](https://урокробототехники.рф/) (in Russian) or Wokwi.

## Additional materials compatible with this course

- **Online courses:**
  - [Programming autonomous systems using the game "Berloga: Apiary
    Defence"](https://www.lektorium.tv/programmirovanie-avtonomnyh-sistem) (in Russian)
  - [Programming an autonomous character in video games](https://games.kruzhok.org/courses/1)
    (in Russian)
  - [Educational course for the "Technology and Cyber-Physics" track of NTO Junior
    (2025–2026 school year)](https://orbita.education/ru/RU/events/101/488/7590) (in
    Russian; NTO Junior is the junior track of the Russian National Technology Olympiad)
- **Teaching materials:**
  - [Introductory course in digital electronics "Basics of circuit
    design"](https://platform.kruzhok.org/tpost/axxie2oba1-osnovi-shemotehniki) (in Russian)
  - Voevodin, I.G., Voevodina, A.I., Tsyrulnikov, E.S., Shumak, K.A. [Basics of
    event-driven programming and extended hierarchical state machine programming
    (HSM).](https://kruzhok.org/tpost/8ci7m845y1-osnovi-sobitiinogo-programmirovaniya-i-p)
    Moscow: Association of Technology Club Participants, 2024. (In Russian.)
- **Further reading:**
  - [Introduction to finite automata and state
    diagrams](https://cyberphys.ru/t/vvedenie-v-konechnye-avtomaty-i-diagrammy-sostoyanij/20)
    (in Russian)
  - [The standard of the extended hierarchical state machine programming
    language](https://kruzhok.org/tpost/cfgv6yn3v1-almanah-kiberfiziki-vipusk-1) //
    Almanac of Cyber-Physics: Issue 1, 2024 / Eds. A. I. Fedoseev, O. E. Kuskova. Moscow:
    Association of Technology Club Participants, National Cyber-Physical Platform, 2025.
    (In Russian.)
  - Fedoseev A.I. [From programming to cyber-physics: developing thinking, not a new
    literacy](https://kruzhok.org/tpost/cfgv6yn3v1-almanah-kiberfiziki-vipusk-1) //
    Almanac of Cyber-Physics: Issue 1, 2024 / Eds. A. I. Fedoseev, O. E. Kuskova. Moscow:
    Association of Technology Club Participants, National Cyber-Physical Platform, 2025.
    (In Russian.)
  - Harel, D. [Statecharts: A visual formalism for complex systems. Science of computer
    programming](https://dubroy.com/refs/Statecharts_a_visual_formalism_for_complex_systems.pdf) 8.3 (1987): 231–274.
  - Samek, M. [Practical UML statecharts in C/C++: event-driven programming for embedded
    systems](https://www.state-machine.com/psicc2). Newnes, 2008.
