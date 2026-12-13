#include "REL/nomath.h"
#include "REL/m766dll.h"

#define ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define CLAMP(x, lo, hi) ((x) > (hi) ? (hi) : ((x) < (lo) ? (lo) : (x)))

HuVecF lbl_1_data_50 = { 0.0f, 1000.0f, 1.0f };
HuVecF lbl_1_data_5C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_68[2] = { { 0xFF, 0x00, 0x00, 0xFF } };

void fn_1_2664(M766_EFFECT *effect);
void fn_1_2978(M766_EFFECT *effect);
void fn_1_2D5C(M766_EFFECT *effect);
void fn_1_31B8(M766_EFFSUB *sub, M766_EFFECT *effect);
void fn_1_32B4(M766_EFFSUB *sub);
void fn_1_32F4(M766_EFFSUB *sub);
void fn_1_38B8(M766_HITENT *a, M766_HITENT *b);
void fn_1_3A00(M766_EFFOBJ *a, M766_EFFOBJ *b);
void fn_1_3F54(M766_PLAYER *player, M766_EFFOBJ *obj);
void fn_1_47B4(M766_EFFSUB *sub, M766_EFFOBJ *obj);
void fn_1_4C50(M766_PLAYER *player, M766_EFFSUB *sub);

void fn_1_186C(M766_EFFECT *effect, M766_WORK *work)
{
    M766_WORK *w = work;
    M766_STAGE *stage = &w->stage;
    M766_CAMERA *camera = &w->camera;
    HU3D_MODELID mdlId;
    s32 i;
    s32 rnd;
    HuVecF dir;
    memset(effect, 0, sizeof(M766_EFFECT));
    effect->work = work;
    rnd = frand() % 3;
    switch (rnd) {
        case 0:
            effect->mode = 0;
            break;
        case 1:
            effect->mode = 10;
            break;
        case 2:
            effect->mode = 20;
            break;
    }
    effect->time = 0;
    effect->mdlId30 = mdlId = Hu3DModelCreateData(0x900000);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    effect->mdlId32 = mdlId = Hu3DModelCreateData(0x900001);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(mdlId);
    effect->mdlId34 = mdlId = Hu3DModelCreateData(0x900002);
    Hu3DModelPosSet(mdlId, 0.0f, 2.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    effect->mdlId36 = mdlId = Hu3DModelCreateData(0x900003);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 2; i++) {
        (&effect->mdlId4C)[i] = mdlId = (i == 0) ? Hu3DModelCreateData(0x900004) : Hu3DModelLink(effect->mdlId4C);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    }
    Hu3DMotionTimeSet(effect->mdlId4C, 0.0f);
    Hu3DMotionTimeSet(effect->mdlId4E, 0.0f);
    Hu3DModelRotSet(effect->mdlId4E, 0.0f, 180.0f, 0.0f);
    for (i = 0; i < 16; i++) {
        fn_1_A1F4(&effect->obj[i], i, effect);
    }
    for (i = 0; i < 15; i++) {
        effect->mdlId7D4[i] = mdlId = Hu3DModelCreateData(0x900022);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdlId, 0.4f, 0.4f, 0.4f);
        Hu3DModelCameraSet(mdlId, w->camera.cameraBit);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DMotionSpeedSet(mdlId, 1.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    }
    effect->anim = HuSprAnimDataRead(0x90002F);
    for (i = 0; i < 16; i++) {
        fn_1_C8AC(&effect->b[i], effect);
    }
    dir = (HuVecF) { -lbl_1_data_50.x, -lbl_1_data_50.y, -lbl_1_data_50.z };
    PSVECNormalize(&dir, &lbl_1_data_5C);
    effect->lightId = Hu3DGLightCreateV(&lbl_1_data_50, &lbl_1_data_5C, &lbl_1_data_68[0]);
    Hu3DGLightStaticSet(effect->lightId, 1);
    Hu3DGLightSpotSet(effect->lightId, 45.0f, 2);
    Hu3DGLightColorSet(effect->lightId, 0, 0, 0, 0);
    fn_1_31B8(&effect->sub, effect);
    effect->unkD00 = frand() & 0xF;
    fn_1_ED54(&effect->hitList, 18);
    fn_1_EE24(&effect->hitList, fn_1_38B8);
    effect->seNo = -1;
}

void fn_1_2034(M766_EFFECT *effect)
{
    s32 i;
    fn_1_EDD0(&effect->hitList);
    fn_1_32B4(&effect->sub);
    Hu3DGLightKill(effect->lightId);
    for (i = 0; i < 16; i++) {
        fn_1_C9F8(&effect->b[i]);
    }
    for (i = 0; i < 15; i++) {
        Hu3DModelKill(effect->mdlId7D4[i]);
    }
    for (i = 0; i < 16; i++) {
        fn_1_A504(&effect->obj[i]);
    }
    for (i = 0; i < 2; i++) {
        Hu3DModelKill((&effect->mdlId4C)[i]);
    }
    Hu3DModelKill(effect->mdlId36);
    Hu3DModelKill(effect->mdlId34);
    Hu3DModelKill(effect->mdlId32);
    Hu3DModelKill(effect->mdlId30);
    memset(effect, 0, sizeof(M766_EFFECT));
}

s32 fn_1_213C(M766_EFFECT *effect)
{
    M766_WORK *work = effect->work;
    M766_CAMERA *camera = &work->camera;
    M766_STAGE *stage = &work->stage;
    M766_PLAYER *player = &work->player[0];
    s32 result = 0;
    s32 sum;
    s32 i;
    M766_EFFOBJ *obj;
    float radius;
    float t;
    HuVecF pos;
    GXColor color;
    if (work->mode == 4) {
        if (effect->mode >= 0 && effect->mode < 10) {
            fn_1_2664(effect);
        }
        else if (effect->mode >= 10 && effect->mode < 20) {
            fn_1_2978(effect);
        }
        else if (effect->mode >= 20 && effect->mode < 30) {
            fn_1_2D5C(effect);
        }
    }
    else if (effect->seNo >= 0) {
        fn_1_614(effect->seNo);
        effect->seNo = -1;
    }
    for (i = 0; i < 16; i++) {
        obj = &effect->obj[i];
        fn_1_A584(obj);
        if (obj->unk14) {
            pos = obj->pos;
            pos.y += 60.0f;
            radius = 60.0f;
            fn_1_EE74(&effect->hitList, 1, 0, &pos, radius, obj);
        }
    }
    radius = 75.0f;
    if (player->unk5C) {
        pos = *player->unk60;
    }
    else {
        pos = *player->pos;
    }
    pos.y += radius;
    fn_1_EE74(&effect->hitList, 0, 0, &pos, radius, player);
    if (effect->sub.mode) {
        pos = effect->sub.pos;
        pos.y += 60.0f;
        radius = 60.0f;
        fn_1_EE74(&effect->hitList, 2, 0, &pos, radius, &effect->sub);
    }
    fn_1_EE2C(&effect->hitList);
    for (i = 0; i < 15; i++) {
        if (effect->timer[i]) {
            if (effect->timer[i]++ > 35) {
                Hu3DModelAttrSet(effect->mdlId7D4[i], HU3D_ATTR_DISPOFF);
                effect->timer[i] = 0;
            }
        }
        else {
            Hu3DModelAttrSet(effect->mdlId7D4[i], HU3D_ATTR_DISPOFF);
        }
    }
    sum = 0;
    for (i = 0; i < 16; i++) {
        effect->b[i].unk14 = 1;
        fn_1_CA28(&effect->b[i]);
        sum += effect->b[i].unk48;
    }
    t = (s16)sum / 96.0f;
    t = CLAMP(t, 0.0f, 1.0f);
    color.r = lbl_1_data_68[0].r * t;
    color.g = lbl_1_data_68[0].g * t;
    color.b = lbl_1_data_68[0].b * t;
    color.a = lbl_1_data_68[0].a * t;
    Hu3DGLightColorSet(effect->lightId, color.r, color.g, color.b, color.a);
    fn_1_32F4(&effect->sub);
    effect->unk8++;
    effect->unk50++;
    return result;
}

#define OBJ_LOOP_ON()                       \
    for (i = 0; i < 16; i++) {              \
        obj = &effect->obj[i];              \
        if (obj->unk14) {                   \
            obj->unk68 = 1;                 \
        }                                   \
    }                                       \
    if (effect->seNo < 0) {                 \
        effect->seNo = fn_1_5EC(0x6F0);     \
    }

#define OBJ_LOOP_OFF()                      \
    if (effect->seNo >= 0) {                \
        fn_1_614(effect->seNo);             \
        effect->seNo = -1;                  \
    }                                       \
    for (i = 0; i < 16; i++) {              \
        obj = &effect->obj[i];              \
        if (obj->unk14) {                   \
            obj->unk68 = 0;                 \
        }                                   \
    }

void fn_1_2664(M766_EFFECT *effect)
{
    M766_WORK *work = effect->work;
    M766_CAMERA *camera = &work->camera;
    M766_STAGE *stage = &work->stage;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    M766_EFFOBJ *obj;
    switch (effect->mode) {
        case 0:
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                obj->mode = 10;
                obj->unk30 = 0;
            }
            effect->dir = (frand() & 1) ? 1 : -1;
            effect->mode++;
            effect->time = 0;
        case 1:
            effect->maxTime = (frand() % 60) + 180;
            effect->dir = (effect->dir == -1) ? 1 : -1;
            effect->mode++;
            effect->time = 0;
        case 2:
            effect->unk14 += effect->dir;
            if (effect->time >= effect->maxTime) {
                effect->mode = 1;
                effect->time = 0;
            }
            break;
    }
    effect->time++;
    switch (effect->mode2) {
        case 0:
            if (work->unkF50 >= 120 && work->unkF50 < 1680 && player->unk68 == 0 && player->mode != 10) {
                OBJ_LOOP_ON();
                effect->unk2C = (frand() % 30) + 60;
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 1:
            if (effect->time2 > effect->unk2C) {
                for (i = 0; i < 16; i++) {
                    obj = &effect->obj[i];
                    if (obj->unk14) {
                        obj->unk68 = 0;
                    }
                }
                if (effect->seNo >= 0) {
                    fn_1_614(effect->seNo);
                    effect->seNo = -1;
                }
                effect->unk2C = (frand() % 120) + 240;
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 2:
            if (effect->time2 > effect->unk2C) {
                effect->mode2 = 0;
                effect->time2 = 0;
            }
            break;
    }
    effect->time2++;
}

void fn_1_2978(M766_EFFECT *effect)
{
    M766_WORK *work = effect->work;
    M766_CAMERA *camera = &work->camera;
    M766_STAGE *stage = &work->stage;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    M766_EFFOBJ *obj;
    switch (effect->mode) {
        case 10:
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                obj->mode = 20;
                obj->unk30 = 0;
            }
            effect->mode++;
            effect->time = 0;
        case 11:
            effect->maxTime = (frand() % 120) + 240;
            effect->dir = (effect->dir == -1) ? 1 : -1;
            effect->mode++;
            effect->time = 0;
        case 12:
            effect->unk2C = 0;
            effect->unk14 += effect->dir;
            if (effect->time >= effect->maxTime) {
                effect->mode++;
                effect->time = 0;
            }
            break;
        case 13:
            effect->unk2C = 0;
            effect->unk14 += effect->dir;
            if (work->unkF50 % 240 == 60 || work->unkF50 % 240 == 180) {
                effect->unk2C = 1;
                effect->mode++;
                effect->time = 0;
            }
            break;
        case 14:
            effect->unk14 += effect->dir;
            if (work->unkF50 % 240 == 60 || work->unkF50 % 240 == 180) {
                effect->unk2C = 0;
                effect->mode = 11;
                effect->time = 0;
            }
            break;
    }
    effect->time++;
    switch (effect->mode2) {
        case 0:
            if (effect->unk2C && work->unkF50 >= 120 && work->unkF50 < 1680 && player->unk68 == 0 && player->mode != 10) {
                OBJ_LOOP_ON();
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 1:
            if (!effect->unk2C) {
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 2:
            if (effect->time2 > 60) {
                OBJ_LOOP_OFF();
                effect->mode2 = 0;
                effect->time2 = 0;
            }
            break;
    }
    effect->time2++;
}

void fn_1_2D5C(M766_EFFECT *effect)
{
    M766_WORK *work = effect->work;
    M766_CAMERA *camera = &work->camera;
    M766_STAGE *stage = &work->stage;
    M766_PLAYER *player = &work->player[0];
    s32 i;
    M766_EFFOBJ *obj;
    switch (effect->mode) {
        case 20:
            for (i = 0; i < 16; i++) {
                obj = &effect->obj[i];
                obj->mode = 30;
                obj->unk30 = 0;
            }
            effect->dir = (frand() & 1) ? 1 : -1;
            effect->dir2 = (frand() & 1) ? 1 : -1;
            effect->mode++;
            effect->time = 0;
        case 21:
            effect->unk2C = 0;
            effect->maxTime = (frand() % 120) + 300;
            effect->dir = (effect->dir == -1) ? 1 : -1;
            effect->mode++;
            effect->time = 0;
        case 22:
            if (effect->time == 0) {
                effect->unk2C = 1;
            }
            else if (effect->time == 90) {
                effect->unk2C = 0;
            }
            effect->unk14 += effect->dir;
            if (effect->time >= effect->maxTime) {
                effect->unk2C = 0;
                effect->dir2 = (effect->dir2 == -1) ? 1 : -1;
                effect->mode++;
                effect->time = 0;
            }
            break;
        case 23:
            effect->unk20 += effect->dir2;
            effect->unk20 = CLAMP(effect->unk20, -30, 30);
            if (((effect->unk20 >= 0) ? effect->unk20 : -effect->unk20) >= 30) {
                effect->mode = 21;
                effect->time = 0;
            }
            break;
    }
    effect->time++;
    switch (effect->mode2) {
        case 0:
            if (effect->unk2C && work->unkF50 >= 120 && work->unkF50 < 1680 && player->unk68 == 0 && player->mode != 10) {
                OBJ_LOOP_ON();
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 1:
            if (!effect->unk2C) {
                effect->mode2++;
                effect->time2 = 0;
            }
            break;
        case 2:
            if (effect->time2 > 60) {
                OBJ_LOOP_OFF();
                effect->mode2 = 0;
                effect->time2 = 0;
            }
            break;
    }
    effect->time2++;
}

M766_EFFB *fn_1_3130(M766_EFFECT *effect, M766_EFFOBJ *obj)
{
    M766_EFFB *b;
    s32 i;
    for (i = 0; i < 16; i++) {
        b = &effect->b[i];
        if (!b->unkC && !b->unk8) {
            b->unk8 = 1;
            b->pos = obj->pos;
            b->unk2C = obj->unk5C;
            return b;
        }
    }
    return NULL;
}

void fn_1_31B8(M766_EFFSUB *sub, M766_EFFECT *effect)
{
    M766_EFFECT *e = effect;
    M766_WORK *work = e->work;
    M766_CAMERA *camera = &work->camera;
    HU3D_MODELID mdlId;
    memset(sub, 0, sizeof(M766_EFFSUB));
    sub->effect = effect;
    mdlId = Hu3DModelCreateData(0x90000B);
    sub->mdlId = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, camera->cameraBit);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
}

void fn_1_32B4(M766_EFFSUB *sub)
{
    Hu3DModelKill(sub->mdlId);
    memset(sub, 0, sizeof(M766_EFFSUB));
}

void fn_1_32F4(M766_EFFSUB *sub)
{
    M766_EFFECT *effect = sub->effect;
    M766_WORK *work = effect->work;
    M766_PLAYER *player = &work->player[0];
    M766_CAMERA *camera = &work->camera;
    float t;
    switch (sub->mode) {
        case 0:
            Hu3DModelAttrSet(sub->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 10:
            Hu3DModelScaleSet(sub->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(sub->mdlId, HU3D_ATTR_DISPOFF);
            sub->vel = sqrtf(450.0f);
            fn_1_5EC(0x6EA);
            sub->pos.y = 70.0f;
            sub->mode++;
            sub->time = 0;
        case 11:
            t = sub->time / 15.0f;
            t = CLAMP(t, 0.0f, 1.0f);
            Hu3DModelScaleSet(sub->mdlId, 0.25f * t, 0.25f * t, 0.25f * t);
            sub->rot.y += 30.0f;
            sub->vel -= 0.45000002f;
            sub->pos.y += sub->vel;
            if (sub->pos.y <= 70.0) {
                sub->rot.y = 0.0f;
                sub->pos.y = 70.0f;
                sub->mode = 20;
                sub->time = 0;
            }
            if (work->unkF4C % 6 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 20:
            if (work->unkF4C % 24 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
        case 30:
            if (work->unkF4C % 12 == 0) {
                CharEffectCoinGlowCreate(camera->cameraBit, &sub->pos);
            }
            break;
    }
    if (player->mode < 40 && player->unk70 && !player->unk6C && player->mgPlayer->mode != 1 && sub->mode >= 10 && sub->mode <= 20) {
        player->modeTime = 0;
        player->mode = 40;
        player->time = 0;
        player->subMode = 0;
    }
    if (!player->unk80 && work->mode == 4) {
        sub->pos.x = CLAMP(sub->pos.x, -600.0f, 600.0f);
        sub->pos.z = CLAMP(sub->pos.z, -600.0f, 600.0f);
    }
    Hu3DModelPosSetV(sub->mdlId, &sub->pos);
    Hu3DModelRotSetV(sub->mdlId, &sub->rot);
    sub->time++;
}

void fn_1_38B8(M766_HITENT *a, M766_HITENT *b)
{
    if (a->type == 1 && b->type == 1) {
        fn_1_3A00(a->ptr, b->ptr);
    }
    else if (a->type == 0 && b->type == 1) {
        fn_1_3F54(a->ptr, b->ptr);
    }
    else if (a->type == 1 && b->type == 0) {
        fn_1_3F54(b->ptr, a->ptr);
    }
    else if (a->type == 2 && b->type == 1) {
        fn_1_47B4(a->ptr, b->ptr);
    }
    else if (a->type == 1 && b->type == 2) {
        fn_1_47B4(b->ptr, a->ptr);
    }
    else if (a->type == 0 && b->type == 2) {
        fn_1_4C50(a->ptr, b->ptr);
    }
    else if (a->type == 2 && b->type == 0) {
        fn_1_4C50(b->ptr, a->ptr);
    }
}

#define OVERLAP(a0, a1, b0, b1) (((a1) == (b1) && (a0) == (b0)) || ((a1) <= (b1) && (a1) >= (b0)) || ((a0) <= (b1) && (a0) >= (b0)) || ((b1) <= (a1) && (b1) >= (a0)) || ((b0) <= (a1) && (b0) >= (a0)))

#define PUSH_SETUP(dist, len)                                     \
    if ((dist) < (len)) {                                         \
        if (dir.x || dir.z) {                                     \
            PSVECNormalize(&dir, &dir);                           \
        }                                                         \
        else {                                                    \
            dir.x = 0.0f;                                         \
            dir.z = 1.0f;                                         \
        }                                                         \
        PSVECScale(&dir, &dir, (len) - (dist));

#define PUSH_RATE(a0, a1, b0, b1)                                 \
    aMid = 0.5f * ((a0) + (a1));                                  \
    bMid = 0.5f * ((b0) + (b1));                                  \
    aH = ABS(aMid - (a0));                                        \
    bH = ABS(bMid - (b0));                                        \
    maxH = (aH > bH) ? aH : bH;                                   \
    minH = (aH > bH) ? bH : aH;                                   \
    midDist = ABS(aMid - bMid);                                   \
    t = (midDist < maxH) ? 1.0f : 1.0f - (midDist - maxH) / minH;

void fn_1_3A00(M766_EFFOBJ *a, M766_EFFOBJ *b)
{
    float aY0 = a->pos.y;
    float aY1 = 120.0f + aY0;
    float bY0 = b->pos.y;
    float bY1 = 120.0f + bY0;
    HuVecF dir;
    float dist;
    float t;
    float aMid;
    float bMid;
    float aH;
    float bH;
    float maxH;
    float minH;
    float midDist;
    if (a->unk14 && b->unk14) {
        if ((aY0 >= bY0 && aY1 <= bY1) || (aY0 <= bY0 && aY1 >= bY1) || (aY1 >= bY0 && aY1 <= bY1)) {
            dir.x = a->pos.x - b->pos.x;
            dir.y = 0.0f;
            dir.z = a->pos.z - b->pos.z;
            dist = PSVECMag(&dir);
            PUSH_SETUP(dist, 80.0f)
                PUSH_RATE(aY0, aY1, bY0, bY1)
                if (a->mode >= 60 && a->mode < 70) {
                    if (ABS(a->pos.x) < ABS(b->pos.x)) {
                        a->pos.x += 0.5f * dir.x * t;
                        a->pos.z += 0.5f * dir.z * t;
                    }
                    else {
                        b->pos.x -= 0.5f * dir.x * t;
                        b->pos.z -= 0.5f * dir.z * t;
                    }
                }
                else {
                    a->pos.x += 0.5f * dir.x * t;
                    a->pos.z += 0.5f * dir.z * t;
                    b->pos.x -= 0.5f * dir.x * t;
                    b->pos.z -= 0.5f * dir.z * t;
                }
            }
        }
    }
}

void fn_1_3F54(M766_PLAYER *player, M766_EFFOBJ *obj)
{
    M766_EFFECT *effect = obj->effect;
    M766_WORK *work = effect->work;
    float aY0 = player->unk60->y;
    float aY1 = 150.0f + aY0;
    float bY0 = obj->pos.y;
    float bY1 = 120.0f + bY0;
    HuVecF dir;
    float dist;
    float t;
    float aMid;
    float bMid;
    float aH;
    float bH;
    float maxH;
    float minH;
    float midDist;
    HuVecF pos;
    s32 i;
    if (obj->unk14) {
        if (OVERLAP(aY0, aY1, bY0, bY1)) {
            dir.x = player->unk60->x - obj->pos.x;
            dir.y = 0.0f;
            dir.z = player->unk60->z - obj->pos.z;
            dist = PSVECMag(&dir);
            PUSH_SETUP(dist, 100.0f)
                if (dist > 20.0f) {
                    PSVECScale(&dir, &dir, 20.0f / dist);
                }
                PUSH_RATE(aY0, aY1, bY0, bY1)
                player->unk60->x += 0.5f * dir.x * t;
                player->unk60->z += 0.5f * dir.z * t;
                if (!player->unk5C) {
                    player->pos->x += 0.5f * dir.x * t;
                    player->pos->z += 0.5f * dir.z * t;
                }
                obj->pos.x -= 0.5f * dir.x * t;
                obj->pos.z -= 0.5f * dir.z * t;
                if (obj->unk62 == 7 && player->mode == 0 && player->unk68 == 0) {
                    player->time = 0;
                    player->subMode = 0;
                    player->modeTime = 0;
                    player->mode = 10;
                }
                if (aY0 > bMid && dist < 80.0f && obj->mode < 40 && player->mgPlayer->mode == 1 && player->mgPlayer->actor->velY < 0.0f) {
                    player->mgPlayer->actor->velY = (player->mgPlayer->actor->gravity) ? player->mgPlayer->actor->gravity + player->mgPlayer->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (15000.0f / player->mgPlayer->actor->gravity))) / 2.0f) : 0.0f;
                    omVibrate(player->no, 10, 7, 3);
                    if (player->mode == 0 && obj->unk62 != 7) {
                        obj->mode = 40;
                        obj->time = 0;
                        for (i = 0; i < 15; i++) {
                            if (!effect->timer[i]) {
                                pos = obj->pos;
                                pos.z -= 10.0f;
                                Hu3DModelPosSetV(effect->mdlId7D4[i], &pos);
                                Hu3DMotionTimeSet(effect->mdlId7D4[i], 0.0f);
                                Hu3DModelAttrReset(effect->mdlId7D4[i], HU3D_ATTR_DISPOFF);
                                effect->timer[i] = 1;
                                break;
                            }
                        }
                    }
                    else if (player->mode == 0 && player->unk68 == 0) {
                        player->time = 0;
                        player->subMode = 0;
                        player->modeTime = 0;
                        player->mode = 10;
                    }
                }
            }
        }
    }
}

void fn_1_47B4(M766_EFFSUB *sub, M766_EFFOBJ *obj)
{
    M766_EFFECT *effect = obj->effect;
    M766_WORK *work = effect->work;
    float aY0 = sub->pos.y;
    float aY1 = 120.0f + aY0;
    float bY0 = obj->pos.y;
    float bY1 = 120.0f + bY0;
    HuVecF dir;
    float dist;
    float t;
    float aMid;
    float bMid;
    float aH;
    float bH;
    float maxH;
    float minH;
    float midDist;
    if (obj->unk14 && work->mode != 1) {
        if (OVERLAP(aY0, aY1, bY0, bY1)) {
            dir.x = sub->pos.x - obj->pos.x;
            dir.y = 0.0f;
            dir.z = sub->pos.z - obj->pos.z;
            dist = PSVECMag(&dir);
            PUSH_SETUP(dist, 80.0f)
                if (dist > 20.0f) {
                    PSVECScale(&dir, &dir, 20.0f / dist);
                }
                PUSH_RATE(aY0, aY1, bY0, bY1)
                sub->pos.x += 0.5f * dir.x * t;
                sub->pos.z += 0.5f * dir.z * t;
                obj->pos.x -= 0.5f * dir.x * t;
                obj->pos.z -= 0.5f * dir.z * t;
            }
        }
    }
}

void fn_1_4C50(M766_PLAYER *player, M766_EFFSUB *sub)
{
    M766_EFFECT *effect = sub->effect;
    M766_WORK *work = effect->work;
    float aY0 = player->unk60->y;
    float aY1 = 150.0f + aY0;
    float bY0 = sub->pos.y;
    float bY1 = 120.0f + bY0;
    HuVecF dir;
    float dist;
    float t;
    float aMid;
    float bMid;
    float aH;
    float bH;
    float maxH;
    float minH;
    float midDist;
    if (sub->mode && !player->unk80) {
        if (OVERLAP(aY0, aY1, bY0, bY1)) {
            dir.x = player->unk60->x - sub->pos.x;
            dir.y = 0.0f;
            dir.z = player->unk60->z - sub->pos.z;
            dist = PSVECMag(&dir);
            PUSH_SETUP(dist, 100.0f)
                if (dist > 20.0f) {
                    PSVECScale(&dir, &dir, 20.0f / dist);
                }
                PUSH_RATE(aY0, aY1, bY0, bY1)
                player->unk60->x += 0.5f * dir.x * t;
                player->unk60->z += 0.5f * dir.z * t;
                if (!player->unk5C) {
                    player->pos->x += 0.5f * dir.x * t;
                    player->pos->z += 0.5f * dir.z * t;
                }
                sub->pos.x -= 0.5f * dir.x * t;
                sub->pos.z -= 0.5f * dir.z * t;
            }
        }
    }
}
