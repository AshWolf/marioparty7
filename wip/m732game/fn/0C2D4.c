/* from m716DLL/game:fn_1_B85C */
void fn_1_C2D4(M732_GPLAYER *gp, u32 dataNum, u8 loop, float shift)
{
    u32 attr;

    if (gp->motion != dataNum) {
        if (loop) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        fn_1_16D58(&gp->player.chr, dataNum, shift, 0.0f, attr);
        gp->motion = dataNum;
    }
}
