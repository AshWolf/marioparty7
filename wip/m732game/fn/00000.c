/* from m716DLL/game:ObjectSetup */
void ObjectSetup(void)
{
    M732_GAME *game = fn_1_12EB0(0x380);
    M732_GAME *made;
    if (game) {
        game = fn_1_5170(game);
    }
    made = game;
    fn_1_2104C(&made->core);
}
