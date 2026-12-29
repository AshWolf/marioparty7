#include "REL/m737DLL.h"

/* scorebox.cpp: a score box (MgScoreBox) with optional character icons, kept inside bounds. */

void *lbl_1_data_BF8[4] = { NULL, NULL, fn_1_2A6E0, NULL };

static inline s32 M737_IconsWidth(s32 chars)
{
    return chars <= 0 ? 0 : chars * 34 + 5;
}

static inline u32 M737_BoxSize(u32 size)
{
    return size < 0x30 ? 0x30 : size;
}

M737_SCOREBOX *fn_1_2A3F4(M737_SCOREBOX *box, s32 w, s32 h)
{
    box->vtbl = lbl_1_data_BF8;
    box->gid = MgScoreBoxCreate(w + 16, h);
    box->chars = 0;
    box->w = M737_BoxSize((w + 0x1F) & ~0xF);
    box->h = M737_BoxSize((h + 0xF) & ~0xF);
    fn_1_2A648(box);
    return box;
}

M737_SCOREBOX *fn_1_2A4B0(M737_SCOREBOX *box, s32 w, s32 unused, s32 charNo)
{
    box->vtbl = lbl_1_data_BF8;
    box->gid = MgScoreBoxCreateChar(w + 0x2F, 0x30, charNo);
    box->chars = 1;
    box->w = M737_BoxSize((w + 0x3E) & ~0xF);
    box->h = 0x30;
    fn_1_2A648(box);
    return box;
}

M737_SCOREBOX *fn_1_2A564(M737_SCOREBOX *box, s32 w, s32 unused, u8 *charTbl, s32 num)
{
    box->vtbl = lbl_1_data_BF8;
    box->gid = MgScoreBoxCreateCharMulti(w + M737_IconsWidth(num) + 8, 0x30, num, charTbl);
    box->chars = num;
    box->w = M737_BoxSize((w + M737_IconsWidth(num) + 0x17) & ~0xF);
    box->h = 0x30;
    fn_1_2A648(box);
    return box;
}

void fn_1_2A648(M737_SCOREBOX *box)
{
    fn_1_2ACD8(box, 0.0f);
    fn_1_2AB34(box, 16, 560, 40, 440);
    box->x = 0.0f;
    box->y = 0.0f;
    MgScoreBoxPosSet(box->gid, 0.0f, 0.0f);
}

M737_SCOREBOX *fn_1_2A6E0(M737_SCOREBOX *box, s16 del)
{
    if (box) {
        box->vtbl = lbl_1_data_BF8;
        MgScoreBoxKill(box->gid);
        if (del > 0) {
            fn_1_1812C(box);
        }
    }
    return box;
}

float fn_1_2A744(M737_SCOREBOX *box)
{
    return box->y;
}

/* Left edge of the text, after the icons. */
float fn_1_2A74C(M737_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 8 : M737_IconsWidth(box->chars);
    return box->x - box->w / 2 + ofs;
}

/* Right edge of the text. */
float fn_1_2A818(M737_SCOREBOX *box)
{
    return box->x + box->w / 2 - 8.0f;
}

/* Width left for the text. */
s32 fn_1_2A870(M737_SCOREBOX *box)
{
    s32 ofs = box->chars <= 0 ? 16 : M737_IconsWidth(box->chars) + 8;
    return box->w - ofs;
}

void fn_1_2A8E0(M737_SCOREBOX *box, float x, float y)
{
    float xmin = box->xmin < 0 ? x : box->xmin;
    float xmax = box->xmax < 0 ? x : box->xmax;
    float ymin = box->ymin < 0 ? y : box->ymin;
    float ymax = box->ymax < 0 ? y : box->ymax;

    box->x = x < xmin ? xmin : (x > xmax ? xmax : x);
    box->y = y < ymin ? ymin : (y > ymax ? ymax : y);
    MgScoreBoxPosSet(box->gid, box->x, box->y);
}

void fn_1_2AB34(M737_SCOREBOX *box, s32 x0, s32 x1, s32 y0, s32 y1)
{
    fn_1_2AB9C(box, x0);
    fn_1_2ABD8(box, x1);
    fn_1_2AC18(box, y0);
    fn_1_2AC58(box, y1);
}

void fn_1_2AB9C(M737_SCOREBOX *box, s32 x)
{
    box->xmin = x < 0 ? -1 : x + box->w / 2;
}

void fn_1_2ABD8(M737_SCOREBOX *box, s32 x)
{
    box->xmax = x < 0 ? -1 : x - box->w / 2 + 2;
}

void fn_1_2AC18(M737_SCOREBOX *box, s32 y)
{
    box->ymin = y < 0 ? -1 : y + (box->h / 2 - 4);
}

void fn_1_2AC58(M737_SCOREBOX *box, s32 y)
{
    box->ymax = y < 0 ? -1 : y - box->h / 2 + 5;
}

void fn_1_2AC98(M737_SCOREBOX *box, s32 charNo)
{
    MgScoreBoxCharColorSet(box->gid, charNo);
}

void fn_1_2ACD8(M737_SCOREBOX *box, float tpLvl)
{
    MgScoreBoxTPLvlSet(box->gid, tpLvl);
    MgScoreBoxDispSet(box->gid, tpLvl > 0.0f);
}
