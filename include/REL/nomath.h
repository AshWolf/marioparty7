#ifndef _REL_NOMATH_H
#define _REL_NOMATH_H
/* Include this FIRST in a REL source file whose .rodata does not start with math.h's
   sqrtf static doubles (.5 and 3.0). It keeps math.h out and declares what the game
   headers need. Files that call sqrtf define their own (see docs/minigame_playbook.md). */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
double fabs(double x);
double acos(double x);
#endif
