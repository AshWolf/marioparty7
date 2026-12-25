/* from m782DLL/game:fn_1_1C9C */
M732_GAME *fn_1_5288(M732_GAME *game, s16 del)
{
    M732_WORLD *world;

    if (game) {
        game->core.vtbl = lbl_1_data_288;
        game->thread.vtbl = lbl_1_data_288 + 6;
        if (&game->world) {
            world = game->world;
            if (world) {
                fn_1_46DC(&world->factory, -1);
                fn_1_1E018(&world->man, -1);
                fn_1_18234(&world->events, -1);
                fn_1_12FB0(world);
            }
        }
        if (&game->timer) {
            fn_1_2792C(game->timer, 1);
        }
        fn_1_27268(&game->thread, 0);
        fn_1_20EC0(&game->core, 0);
        if (del > 0) {
            fn_1_12FB0(game);
        }
    }
    return game;
}
