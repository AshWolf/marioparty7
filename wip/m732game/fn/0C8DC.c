/* from m716DLL/game:fn_1_BF2C */
void fn_1_C8DC(M732_GPLAYER *gp)
{
    M732_STAGE *stage = lbl_1_bss_10;
    HuVecF at;
    HuVecF dir;
    float angle;

    at = fn_1_9CAC(stage);
    PSVECSubtract(&at, &gp->pos, &dir);
    angle = fn_1_CCF8(&dir);
    if (fn_1_CD50(&gp->rotY, &angle, &lbl_1_data_630)) {
        gp->flag58 = 0;
        M732_SETSTATE(gp, lbl_1_data_634);
        M732_PlayerMotion(gp, 0xB00000, 0x40000001);
    }
}
