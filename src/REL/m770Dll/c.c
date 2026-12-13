#include "REL/m770Dll.h"

/* d.c */
void fn_1_A0DC(OMOBJ *obj);
void fn_1_A114(OMOBJ *obj);
void fn_1_A954(OMOBJ *obj);
void fn_1_B74C(OMOBJ *obj);

extern M770_MOTDATA lbl_1_data_35C[];

/* This table is used by d.c, but it sits in c.c's .data: d.c's .data has to start on an
   8-byte boundary (0x508). */
M770_OBJDATA lbl_1_data_3D4[7] = {
    { 1, 0, 2, 0, 4, 0, 0, -1, NULL, NULL, 0.0f, fn_1_A954 },
    { 1, 0, 0, 0, 1, 0x40000001, 2, 0x940011, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 1, 1, 0, 0, 0x940012, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 2, 6, 0x40000001, 0, 0x940013, NULL, NULL, 0.0f, fn_1_A0DC },
    { 1, 0, 0, 3, 2, 0x40000001, 2, 0x940014, NULL, NULL, 0.0f, fn_1_A114 },
    { 1, 0, 4, 0, 4, 0, 1, 0x940000, lbl_1_data_35C, NULL, 0.0f, fn_1_B74C },
    { -1 },
};
