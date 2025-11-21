#pragma once

#ifdef _WIN32
#include <conio.h>
#define INPUT_ARROW_DOWN  80
#define INPUT_ARROW_UP    72
#define INPUT_ARROW_LEFT  75
#define INPUT_ARROW_RIGHT 77
#define INPUT_ENTER       13
#else
#include <ncurses.h>
#define INPUT_ARROW_DOWN  KEY_DOWN
#define INPUT_ARROW_UP    KEY_UP
#define INPUT_ARROW_LEFT  KEY_LEFT
#define INPUT_ARROW_RIGHT KEY_RIGHT
#define INPUT_ENTER       '\n'
#endif