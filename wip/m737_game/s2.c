/* ---- file 2: the texture holder, the stage, the game object and its script ---- */

/* A listener with a model hook (vtables at 0x8 and 0x14). */
typedef struct M737_HOOKBASE_s {
    M737_LISTENER listener; /* 0x00 */
    M737_HOOKOBJ hook; /* 0x10 */
} M737_HOOKBASE;

/* The texture holder (its global is lbl_1_bss_14): the game's sprite animations, its models, the
 * stage's six crate models (copied for every crate) and the timer object. It listens on channels
 * 0 and 2. */
typedef struct M737_TEXHOLD_s {
    M737_EVRECV recv; /* 0x00 */
    u32 unk4; /* 0x04 */
    M737_VECTOR anims; /* 0x08: ANIMDATA * */
    M737_VECTOR models; /* 0x14: M737_MODEL * */
    M737_VECTOR kinds; /* 0x20: M737_MODEL *, one per crate kind */
    struct M737_CLOCK_s *clock; /* 0x2C */
} M737_TEXHOLD;

/* The game's world: the event queue, the object manager and the texture holder. */
typedef struct M737_WORLD_s {
    u32 events; /* 0x00 */
    M737_GOBJMAN man; /* 0x04 */
    M737_TEXHOLD hold; /* 0x34 */
} M737_WORLD;

typedef struct M737_GAME_s {
    M737_MGCORE core; /* 0x000 */
    M737_THREAD thread; /* 0x030 */
    M737_WORLD *world; /* 0x368 */
    u32 pad36C; /* 0x36C */
} M737_GAME;

/* The hook base's destructor, called through the hook. */
asm void fn_1_3C84(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_3C9C
}

/* The hook object's draw hook (file 1), called through the hook. */
asm void fn_1_3C8C(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1BC8
}

/* The hook object's destructor (file 1), called through the hook. */
asm void fn_1_3C94(void)
{
    nofralloc;
    subi r3, r3, 0x10;
    b fn_1_1A50
}

/* Hook listener base destructor. */
M737_HOOKBASE *fn_1_3C9C(M737_HOOKBASE *obj, s16 del)
{
    if (obj) {
        obj->listener.vtbl = lbl_1_data_164;
        obj->hook.vtbl = lbl_1_data_164 + 4;
        fn_1_2429C(&obj->hook, 0);
        fn_1_21D90(&obj->listener, 0);
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Destructor of an owner whose global is lbl_1_bss_8. */
void *fn_1_3D1C(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_8 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Load a sprite animation and keep it in memory. */
ANIMDATA *fn_1_3D78(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, 2));
    HuSprAnimLock(anim);
    return anim;
}

/* The texture holder: loads the game's four sprite animations and listens on channels 0 and 2. */
M737_TEXHOLD *fn_1_3DC4(M737_TEXHOLD *hold)
{
    ANIMDATA *anim;

    lbl_1_bss_14 = hold;
    fn_1_1C780(&hold->recv);
    hold->recv.vtbl = lbl_1_data_1B8;
    M737_VecInit(&hold->anims);
    M737_VecInit(&hold->models);
    M737_VecInit(&hold->kinds);
    hold->clock = NULL;
    anim = fn_1_3D78(0x730008);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x730009);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x73000A);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    anim = fn_1_3D78(0x73000B);
    fn_1_54BC(&hold->anims, (u32 *)hold->anims.data + hold->anims.size, 1, (u32 *)&anim);
    fn_1_1C888(&hold->recv, 0);
    fn_1_1C888(&hold->recv, 2);
    return hold;
}

/* Texture holder destructor: kill the animations, delete the models and the clock, free the lists. */
M737_TEXHOLD *fn_1_4028(M737_TEXHOLD *hold, s16 del)
{
    void (*kill)(ANIMDATA *);
    ANIMDATA **it;
    ANIMDATA **end;

    if (hold) {
        hold->recv.vtbl = lbl_1_data_1B8;
        kill = HuSprAnimKill;
        end = (ANIMDATA **)hold->anims.data + hold->anims.size;
        for (it = (ANIMDATA **)hold->anims.data; it != end; it++) {
            kill(*it);
        }
        fn_1_58D0(&hold->models);
        fn_1_58D0(&hold->kinds);
        if (&hold->clock) {
            fn_1_FE00(hold->clock, 1);
        }
        if (&hold->kinds && &hold->kinds && &hold->kinds && M737_VecData(&hold->kinds)) {
            M737_VecFree(&hold->kinds);
        }
        if (&hold->models && &hold->models && &hold->models && M737_VecData(&hold->models)) {
            M737_VecFree(&hold->models);
        }
        if (&hold->anims && &hold->anims && &hold->anims && M737_VecData(&hold->anims)) {
            M737_VecFree(&hold->anims);
        }
        fn_1_1C79C(&hold->recv, 0);
        if (hold) {
            lbl_1_bss_14 = NULL;
        }
        if (del > 0) {
            fn_1_1812C(hold);
        }
    }
    return hold;
}

/* Make the stage camera (file 4). */
void fn_1_4224(M737_TEXHOLD *hold)
{
    void *obj = fn_1_1802C(0x98);
    if (obj) {
        obj = fn_1_7D64(obj);
    }
}

/* Make the scoreboard (file 3). */
void fn_1_4268(M737_TEXHOLD *hold)
{
    void *obj = fn_1_1802C(0x1A4);
    if (obj) {
        obj = fn_1_7690(obj);
    }
}

/* The stage: its two models (the second is the collision map), the light and the shadow. */
void fn_1_42AC(M737_TEXHOLD *hold)
{
    M737_MODEL *model;
    M737_MODEL *bg;
    M737_MODEL *col;
    HuVecF lightPos;
    HuVecF target;
    GXColor color;
    HuVecF dir;
    HuVecF pos;
    HuVecF up;
    s16 colId[1];

    Hu3DBGColorSet(0, 0, 0);
    model = fn_1_1802C(sizeof(M737_MODEL));
    if (model) {
        model = fn_1_25984(model, 0x730000);
    }
    bg = model;
    model = fn_1_1802C(sizeof(M737_MODEL));
    if (model) {
        model = fn_1_25984(model, 0x730001);
    }
    col = model;
    fn_1_262E8(bg, 0);
    fn_1_261C4(bg, 1);
    fn_1_261FC(bg, 3);
    fn_1_269B0(bg);
    fn_1_25E30(col, 1);
    fn_1_54BC(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&bg);
    fn_1_54BC(&hold->models, (u32 *)hold->models.data + hold->models.size, 1, (u32 *)&col);
    lightPos = lbl_1_rodata_120;
    target = lbl_1_rodata_12C;
    color = lbl_1_rodata_138;
    PSVECSubtract(&target, &lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DShadowMultiCreate(45.0f, 1.0f, 10000.0f, 3);
    PSVECScale(&dir, &pos, -3000.0f);
    PSVECAdd(&pos, &target, &pos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
    Hu3DShadowMultiColSet(0, 0, 0x40, 3);
    Hu3DShadowMultiTPLvlSet(0.45f, 3);
    colId[0] = col->id;
    MgActorColMapInit(colId, 1, 0x28);
}

/* Make the two players (file 4) in a random order. */
void fn_1_4530(M737_TEXHOLD *hold)
{
    s32 order[2];
    s32 i;

    fn_1_12EE8(order);
    for (i = 0; i < 2; i++) {
        void *obj = fn_1_1802C(0x90);
        if (obj) {
            obj = fn_1_8808(obj, i, order);
        }
    }
}

s32 fn_1_45A0(s32 seNo)
{
    return HuAudFXPlay(seNo);
}

/* The crates: loads the six crate models, sets up two rows of eight lamps along the sides, deals
 * the 18 crates (three of each kind, shuffled) onto two 3x3 grids, one per team, and puts up the
 * four corner posts. */
void fn_1_45C8(M737_TEXHOLD *hold)
{
    s32 i;
    M737_MODEL *model;
    HuVecF rot;
    HuVecF pos;
    float x;
    M737_VECTOR kinds;
    s32 kind;
    u32 *first;
    u32 *last;
    s32 n;
    s32 no;
    s32 team;
    s32 row;
    s32 col;
    HuVecF postPos[4];
    HuVecF postRot[4];

    for (i = 0; i < 6; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25984(model, 0x73000C + i);
        }
        fn_1_25E30(model, 1);
        fn_1_54BC(&hold->kinds, (u32 *)hold->kinds.data + hold->kinds.size, 1, (u32 *)&model);
    }
    rot = lbl_1_rodata_154;
    for (i = 0; i < 8; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25C84(model, *(M737_MODEL **)hold->kinds.data);
        }
        x = (i / 4 != 0) ? 120.00001f : -120.00001f;
        pos.x = x - 750.0f;
        pos.y = 100.0f * (0.1f * (i % 4));
        pos.z = -300.0f;
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_25E68(model, 1);
    }
    for (i = 0; i < 8; i++) {
        model = fn_1_1802C(sizeof(M737_MODEL));
        if (model) {
            model = fn_1_25C84(model, *(M737_MODEL **)hold->kinds.data);
        }
        x = (i / 4 != 0) ? 120.00001f : -120.00001f;
        pos.x = 750.0f + x;
        pos.y = 100.0f * (0.1f * (i % 4));
        pos.z = -300.0f;
        fn_1_25F50(model, &pos);
        fn_1_25FE0(model, &rot);
        fn_1_25E68(model, 1);
    }
    M737_VecInit(&kinds);
    for (i = 0; i < 18; i++) {
        kind = i % 6;
        fn_1_54BC(&kinds, (u32 *)kinds.data + kinds.size, 1, (u32 *)&kind);
    }
    /* random_shuffle */
    last = (u32 *)kinds.data + kinds.size;
    first = kinds.data;
    n = last - first;
    if (n > 1) {
        for (last--; first < last; first++, n--) {
            u32 *other = first + fn_1_29878(n);
            u32 t = *first;
            *first = *other;
            *other = t;
        }
    }
    no = 0;
    for (team = 0; team < 2; team++) {
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 3; col++, no++) {
                void *obj;
                if (no < 9) {
                    pos.x = 100.0f * (2.2f * col) - 550.0f;
                }
                else {
                    pos.x = 550.0f - 100.0f * (2.2f * col);
                }
                pos.y = 0.0f;
                pos.z = 160.0f + 100.0f * (2.6f * row);
                kind = ((s32 *)kinds.data)[no];
                obj = fn_1_1802C(0x94);
                if (obj) {
                    obj = fn_1_11760(obj, ((M737_MODEL **)hold->kinds.data)[kind], no, kind, &pos);
                }
            }
        }
    }
    memcpy(postPos, &lbl_1_rodata_160, sizeof(postPos));
    memcpy(postRot, &lbl_1_rodata_190, sizeof(postRot));
    for (i = 0; i < 4; i++) {
        void *obj = fn_1_1802C(0x60);
        if (obj) {
            obj = fn_1_62CC(obj, i, 0x730003, &postPos[i], &postRot[i]);
        }
    }
    if (kinds.data) {
        fn_1_1812C(kinds.data);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_4DD0(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_4E64(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* The sky (file 1) and the two side screens. */
void fn_1_4EF0(M737_TEXHOLD *hold)
{
    HuVecF pos[2];
    s32 i;
    void *obj = fn_1_1802C(0x44);
    if (obj) {
        obj = fn_1_17C8(obj);
    }
    memcpy(pos, &lbl_1_rodata_1F0, sizeof(pos));
    for (i = 0; i < 2; i++) {
        obj = fn_1_1802C(0x1C);
        if (obj) {
            obj = fn_1_2A50(obj, ((ANIMDATA **)hold->anims.data)[3], &pos[i]);
        }
    }
}

void fn_1_4FD0(M737_TEXHOLD *hold)
{
}

/* Make the clock (file 5) and keep it. */
void fn_1_4FD4(M737_TEXHOLD *hold)
{
    struct M737_CLOCK_s *clock = fn_1_1802C(8);
    if (clock) {
        clock = fn_1_FC0C(clock);
    }
    if (hold->clock != clock) {
        fn_1_FE00(hold->clock, 1);
        hold->clock = clock;
    }
}

/* The texture holder's event handler: channel 0 starts the game, channel 2 shows an effect. */
void fn_1_504C(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_50C4(hold, msg);
            break;
        case 1:
            break;
        case 2:
            fn_1_50C8(hold, msg);
            break;
    }
}

void fn_1_50C4(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
}

/* An effect at a position (p2): a puff (p1 0) or a burst (p1 2). */
void fn_1_50C8(M737_TEXHOLD *hold, M737_EVMSG *msg)
{
    void *obj;

    switch (msg->p1) {
        case 0: {
            HuVecF *pos = (HuVecF *)msg->p2;
            obj = fn_1_1802C(0x1C);
            if (obj) {
                obj = fn_1_1CDC(obj, ((ANIMDATA **)hold->anims.data)[3], pos);
            }
            break;
        }
        case 1:
            break;
        case 2: {
            HuVecF *pos = (HuVecF *)msg->p2;
            obj = fn_1_1802C(0x1C);
            if (obj) {
                obj = fn_1_3414(obj, ((ANIMDATA **)hold->anims.data)[2], pos);
            }
            break;
        }
    }
}

/* Delete the clock a pointer holds. */
struct M737_CLOCK_s **fn_1_51A0(struct M737_CLOCK_s **ptr, s16 del)
{
    if (ptr) {
        fn_1_FE00(*ptr, 1);
        if (del > 0) {
            fn_1_1812C(ptr);
        }
    }
    return ptr;
}

/* Vector destructor. */
M737_VECTOR *fn_1_51F8(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_528C(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_5318(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_53AC(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_5438(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Destructor of an owner whose global is lbl_1_bss_14. */
void *fn_1_5874(void *obj, s16 del)
{
    if (obj) {
        lbl_1_bss_14 = NULL;
        if (del > 0) {
            fn_1_1812C(obj);
        }
    }
    return obj;
}

/* Delete every model in a list and empty it. */
void fn_1_58D0(M737_VECTOR *vec)
{
    M737_MODEL **p = M737_VecData(vec);
    M737_MODEL **end = (M737_MODEL **)M737_VecData(vec) + vec->size;
    M737_MODEL *model;

    while (p != end) {
        model = *p++;
        if (model) {
            if (model) {
                fn_1_25DE8(model, -1);
            }
            fn_1_1812C(model);
        }
    }
    vec->size = 0;
}

M737_GAME *fn_1_596C(M737_GAME *game)
{
    M737_WORLD *world;

    fn_1_24D30(&game->core);
    fn_1_2C6D0(&game->thread, 0x10000);
    game->core.vtbl = lbl_1_data_200;
    game->thread.vtbl = lbl_1_data_200 + 6;
    world = fn_1_1802C(sizeof(M737_WORLD));
    if (world) {
        fn_1_1C054(&world->events);
        fn_1_21DFC(&world->man);
        fn_1_3DC4(&world->hold);
    }
    game->world = world;
    fn_1_29820(OSGetTick());
    fn_1_14008(2, 0x30, 0x50, 1.2f);
    fn_1_14008(1, 0x30, 0x50, 1.2f);
    fn_1_13FD8(0x68, 0x7F, 3000.0f, 1.0f);
    return game;
}

/* Delete the game. */
M737_GAME *fn_1_5A74(M737_GAME *game, s16 del)
{
    M737_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_200;
        game->thread.vtbl = lbl_1_data_200 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_4028(&world->hold, -1);
                fn_1_21F0C(&world->man, -1);
                fn_1_1C128(&world->events, -1);
                fn_1_1812C(world);
            }
        }
        fn_1_2C74C(&game->thread, 0);
        fn_1_24DB4(&game->core, 0);
        if (del > 0) {
            fn_1_1812C(game);
        }
    }
    return game;
}

/* Set up the game: cameras, the stage and its objects, the players, the crates, and the judge. */
void fn_1_5B40(M737_GAME *game)
{
    M737_TEXHOLD *hold = lbl_1_bss_14;
    void *obj;

    fn_1_4224(hold);
    fn_1_4268(hold);
    fn_1_42AC(hold);
    fn_1_45C8(hold);
    fn_1_4530(hold);
    fn_1_4EF0(hold);
    fn_1_4FD0(hold);
    fn_1_4FD4(hold);
    obj = fn_1_1802C(0x50);
    if (obj) {
        obj = fn_1_C5C8(obj);
    }
}

void fn_1_5BF0(M737_GAME *game)
{
    fn_1_2C7F8(&game->thread, 0);
    fn_1_1C22C();
    fn_1_223C0();
    MgActorExec();
}

/* The game's script: the opening, the start signal, the game until the judge says it is over,
 * the result for the winning team (or a draw) and the close. */
void fn_1_5C2C(M737_GAME *game)
{
    s32 i;
    s32 stream;
    u8 *judge;
    s32 wins;
    s32 winner;
    M737_VECTOR players;
    s32 n;

    fn_1_2564C();
    fn_1_1CBA0(0, 0, 0.0f);
    for (i = 0; i < fn_1_626C(0.5); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 1, 0.0f);
    for (i = 0; i < fn_1_626C(2.5); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 2, 0.0f);
    for (i = 0; i < fn_1_626C(1.0); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    stream = HuAudBGMPlay(0x33);
    fn_1_252B0();
    fn_1_1CBA0(0, 3, 0.0f);
    while (!fn_1_25370()) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_1CBA0(0, 7, 0.0f);
    while (!fn_1_6150(game)) {
        fn_1_2C87C(&game->thread, 0);
    }
    HuAudSStreamFadeOut(stream, 1000);
    fn_1_1CBA0(0, 8, 0.0f);
    fn_1_25310();
    for (i = 0; i < fn_1_6280(2); i++) {
        fn_1_2C87C(&game->thread, 0);
    }
    while (!fn_1_6190(game)) {
        fn_1_2C87C(&game->thread, 0);
    }
    judge = (u8 *)lbl_1_bss_2C;
    wins = 0;
    winner = -1;
    for (i = 0; i < 2; i++) {
        u8 won = judge[0x2C + i];
        if (won == 1) {
            wins++;
            winner = i;
        }
    }
    if (wins == 0) {
        winner = -1;
    }
    fn_1_256CC(game ? &game->thread : NULL);
    fn_1_1CBA0(0, 9, 0.0f);
    fn_1_2572C(game ? &game->thread : NULL);
    HuAudJinglePlay(winner != -1 ? 0x68 : 0x6A);
    fn_1_1C8DC(0, 10, (s32)&winner, 0.0f);
    M737_VecInit(&players);
    fn_1_22900(5, &players);
    n = players.size;
    for (i = 0; i < n; i++) {
        fn_1_6BA8(((void **)players.data)[i], winner, 1);
    }
    fn_1_253EC();
    while (!fn_1_25370()) {
        fn_1_2C87C(&game->thread, 0);
    }
    fn_1_256A4();
    while (TRUE) {
        fn_1_2C87C(&game->thread, -1);
    }
}

/* Vector destructor. */
M737_VECTOR *fn_1_6030(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Vector destructor. */
M737_VECTOR *fn_1_60C4(M737_VECTOR *vec, s16 del)
{
    if (vec) {
        if (vec && M737_VecData(vec)) {
            M737_VecFree(vec);
        }
        if (del > 0) {
            fn_1_1812C(vec);
        }
    }
    return vec;
}

/* Whether the judge says the game is over. */
u8 fn_1_6150(M737_GAME *game)
{
    u8 *judge = (u8 *)lbl_1_bss_2C;
    return judge[0x19];
}

void fn_1_618C(M737_GAME *game)
{
}

/* Whether the judge has finished showing the result. */
u8 fn_1_6190(M737_GAME *game)
{
    u8 *judge = (u8 *)lbl_1_bss_2C;
    if (!judge[0x34]) {
        return FALSE;
    }
    return TRUE;
}

/* Delete the world a pointer holds. */
M737_WORLD **fn_1_61E0(M737_WORLD **owner, s16 del)
{
    M737_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_4028(&world->hold, -1);
            fn_1_21F0C(&world->man, -1);
            fn_1_1C128(&world->events, -1);
            fn_1_1812C(world);
        }
        if (del > 0) {
            fn_1_1812C(owner);
        }
    }
    return owner;
}

/* Seconds to frames. */
double fn_1_626C(double sec)
{
    return 60.0 * sec;
}

s32 fn_1_6280(s32 sec)
{
    return sec * 60;
}

/* File 2's static initialiser: header constants (120, 210, 210). */
void fn_1_6288(void)
{
    lbl_1_bss_20 = 120;
    lbl_1_bss_24 = 210;
    lbl_1_bss_28 = 210;
}
