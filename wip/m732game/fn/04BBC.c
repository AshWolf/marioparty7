/* from m716DLL/game:fn_1_1414 */
void fn_1_4BBC(M732_FACTORY *factory, M732_EVMSG *msg)
{
    switch (msg->ch) {
        case 0:
            fn_1_4C34(factory, msg);
            break;
        case 2:
            fn_1_4C38(factory, msg);
            break;
    }
}
