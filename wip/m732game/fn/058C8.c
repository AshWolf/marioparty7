/* from m716DLL/game:fn_1_2154 */
M732_WORLD **fn_1_58C8(M732_WORLD **owner, s16 del)
{
    M732_WORLD *world;

    if (owner) {
        world = *owner;
        if (world) {
            fn_1_46DC(&world->factory, -1);
            fn_1_1E018(&world->man, -1);
            fn_1_18234(&world->events, -1);
            fn_1_12FB0(world);
        }
        if (del > 0) {
            fn_1_12FB0(owner);
        }
    }
    return owner;
}
