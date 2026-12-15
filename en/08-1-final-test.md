[Introduction to state machine programming (HSM) for Arduino]: #
[Course authors: Alexey Fedoseev aleksey@fedoseev.net, Anita Khodova anita-hodova@inbox.ru, and Gleb Chekmarev gl.chekmarev@yandex.ru]: #
[The text is distributed under the GNU Free Documentation License (version 1.3)]: #

# Final knowledge test

## Question 1

What does an analog signal usually represent?

1.  A physical quantity, such as temperature or light level
2.  A set of program commands
3.  Text information only
4.  Only a sequence of zeros and ones
5.  A memory cell address

## Question 2

What values does a program get when it reads a digital input?

1.  Temperature or light level
2.  Only the voltage in volts
3.  Any real number
4.  LOW or HIGH
5.  Only numbers from 0 to 1023

## Question 3

Is it true that the same C program can run without separate compilation on an Arduino, a
smartphone, Windows, and Linux?

- true
- false

## Question 4

Which features of the C++ language appeared as an extension of the C language?

- the ability to add single-line comments (with //)
- the use of pointer variables that contain the address of another variable
- the printf function for printing text on the screen
- object-oriented programming and the description of object classes

## Question 5

Which of the following functions are used to control a digital port and to create time
delays in an Arduino program? Choose all the correct options:

- `delay`
- `print`
- `digitalWrite`
- `pinMode`

## Question 6

Select which of the diagrams below are state machine diagrams:

1.  ![Diagram 1](images/final-test-1.png)
2.  ![Diagram 2](images/final-test-2.png)
3.  ![Diagram 3](images/final-test-3.png)
4.  ![Diagram 4](images/final-test-4.png)
5.  ![Diagram 5](images/final-test-5.png)

*Diagram 5: screenshot of the Scratch visual programming environment (interface in Russian).*

6.  ![Diagram 6](images/final-test-6.jpg)

*Labels in diagram 6: ОЖИДАНИЕ — WAITING; ДВИЖЕНИЕ — MOVING; ВВЕРХ — UP; ВНИЗ — DOWN;
ВХОД-ВЫХОД — BOARDING (lit. "in–out"); полож — pos (position); цель — target; этаж —
floor; тек — cur (current floor); [п<ц], [п>ц] — [pos < target], [pos > target]; дисплей()
— display(); КН_ВЫЗОВ(ЭТАЖ) — BTN_CALL(FLOOR); КН_КОМАНДА(ЭТАЖ) — BTN_COMMAND(FLOOR);
НОВЫЙ_ЭТАЖ(тек) — NEW_FLOOR(cur); мот_вв() — motor_up(); мот_вниз() — motor_down();
мотор_стоп() — motor_stop(); ТИК — TICK; открыть_дверь() — open_door(); закрыть_дверь() —
close_door(); Таймер(15сек) — Timer(15 s); ГРУЗ_ИЗМЕНИЛСЯ — LOAD_CHANGED; КН_ОТКРЫТЬ —
BTN_OPEN; ТАЙМЕР_СРАБОТАЛ — TIMER_FIRED; КН_ЗАКРЫТЬ — BTN_CLOSE; дверь свободна —
door_clear.*

## Question 7

Identify the errors made when creating this state machine diagram:

![Diagram with errors](images/final-test-errors.png)

## Correct answers

1.  **A physical quantity, such as temperature or light level**
2. **LOW or HIGH**
3. **false**
4. **the ability to add single-line comments (with //)** and **object-oriented
   programming and the description of object classes**
5. `delay`, `digitalWrite`, `pinMode`
6. **1**, **3**, **6**
7. Some of the errors:
  - wrong shape of the states (they must be rectangles with rounded corners);
  - the states have no names;
  - the diagram has no initial pseudostate;
  - the composite state with the choice has no initial pseudostate;
  - wrong shape of the choice pseudostate (it must be a diamond);
  - no incoming transition to the choice pseudostate;
  - the transitions leaving the choice pseudostate must have guard conditions;
  - a conflict between two transitions on the `NUMBER_NOT_IN_DB` trigger: the transition is
    ambiguous;
  - the recommendation to use capital letters for naming events, not actions (as in the
    diagram), is violated.
