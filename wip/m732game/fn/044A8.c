/* from m716DLL/game:fn_1_70AC */
ANIMDATA *fn_1_44A8(u32 dataNum)
{
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    return anim;
}
