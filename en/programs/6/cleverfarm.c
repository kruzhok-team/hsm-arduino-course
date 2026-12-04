#include <stdio.h>
#include <math.h>
/* The M_PI constant may be undefined on your system; in this case add
   -D_DEFAULT_SOURCE (GCC/glibc) or -D_USE_MATH_DEFINES (MSVC/MinGW) to the compiler
   options or redefine this variable */

#define DAY_LIGHT 300
int timer = 0;

/* the function opens and closes the window */
void set_window(int open)
{
    if (open) {
        printf("Time %d: Window opened!\n", timer);
    } else {
        printf("Time %d: Window closed!\n", timer);
    }
}

/* the function returns the light level */
int get_light()
{
    float s = sin((float)timer * M_PI / 180.0);
    return (int)(1000 * s * s);
}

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
    while (timer < 600) {
        /* this loop runs once a second for 10 minutes */        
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
