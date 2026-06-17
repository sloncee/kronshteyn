#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "krishka.h"

// --- Отверстия в крышке -------------------------------------------------
static void makeLidHoles(tag_t lidBody) {
    logMsg("Creating Lid holes...");

    double lidTopZ = K_BOSS_HEIGHT + KR_HEIGHT;

    double holeRadius = K_BOSS_OUTER_R * 0.72;

    double offsets[4][2] = {
        { 0.0,         holeRadius },
        { 0.0,        -holeRadius },
        { holeRadius,  0.0 },
        {-holeRadius,  0.0 }
    };

    double dir[3] = { 0.0, 0.0, -1.0 }; 

    for (int i = 0; i < 4; i++) {
        double cx = offsets[i][0];
        double cy = K_BOSS_CENTER_Y + offsets[i][1];

        {
            double center[3] = { cx, cy, lidTopZ + 1.0 };
            char sH[32], sD[32];
            d2s(sH, 32, KR_HEIGHT + 2.0);
            d2s(sD, 32, 4.773);
            tag_t feat = NULL_TAG;
            UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat);
        }

        {
            double center[3] = { cx, cy, lidTopZ + 1.0 };
            char sH[32], sD[32];
            d2s(sH, 32, 4.0);   
            d2s(sD, 32, 8.0);
            tag_t feat = NULL_TAG;
            UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat);
        }
    }
}

// --- Главная функция крышки -------------------------------------------------
tag_t buildKrishka() {
    logMsg("Building Krishka...");

    double center[3] = { 0.0, K_BOSS_CENTER_Y, K_BOSS_HEIGHT };
    double dir[3] = { 0.0, 0.0, 1.0 };

    char sHeight[32], sDiamOut[32];

    d2s(sHeight, 32, KR_HEIGHT);

    double lidDiameter = K_BOSS_OUTER_R * 2.0;

    d2s(sDiamOut, 32, lidDiameter);

    tag_t outerCyl = NULL_TAG;
    UF_MODL_create_cyl1(UF_NULLSIGN, center, sHeight, sDiamOut, dir, &outerCyl);

    char sDiamIn[32];

    double innerDiameter =
        K_BOSS_OUTER_R * 1.1;

    d2s(sDiamIn, 32, innerDiameter);
    tag_t innerCyl = NULL_TAG;
    UF_MODL_create_cyl1(UF_NEGATIVE, center, sHeight, sDiamIn, dir, &innerCyl);

    if (outerCyl != NULL_TAG) {
        makeLidHoles(outerCyl);
    }

    logMsg("Krishka OK");
    return outerCyl;
}