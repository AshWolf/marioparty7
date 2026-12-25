/* from m701DLL/game:fn_1_C26C */
void fn_1_A58(M732_GPLAYER *player, u32 dataNum)
{
    s16 motId = CharMotionCreate(player->charNo, dataNum);
    fn_1_1D18(&player->mots, M732_VecEnd16(&player->mots), 1, &motId);
}
