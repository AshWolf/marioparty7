/* from m716DLL/game:fn_1_C994 */
u8 fn_1_CD50(float *angle, float *target, float *speed)
{
    float t;
    float diff;
    s32 dir;
    float rate;
    float step;

    *angle = fmod(*angle, 360.0);
    if (*angle > 180.0f) {
        *angle -= 360.0f;
    } else if (*angle <= -180.0f) {
        *angle += 360.0f;
    }
    t = fmod(*target, 360.0);
    if (t > 180.0f) {
        t -= 360.0f;
    } else if (t <= -180.0f) {
        t += 360.0f;
    }
    if (*angle == t) {
        return 1;
    }
    diff = fabs(*angle - t);
    dir = 1;
    if (*angle < t) {
        dir *= -1;
    }
    if (diff > 180.0f) {
        dir *= -1;
    }
    rate = 0.0f;
    if (diff > 180.0f) {
        rate = (360.0 - fabs(*angle - t)) / 180.0;
    } else {
        rate = fabs(*angle - t) / 180.0;
    }
    if (rate < 0.2f) {
        rate = 0.2f;
    }
    step = *speed * rate;
    if (diff > step) {
        *angle -= step * dir;
        return 0;
    }
    *angle = t;
    return 1;
}
