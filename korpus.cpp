#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "korpus.h"

// ─── Cоздание отверстий непосредственно в стойке ────────────────
static void makeWallHoles(tag_t wallBody) {
    logMsg("Creating Wall holes...");

    double xM14[2] = { -25.0, 25.0 };
    for (int i = 0; i < 2; i++) {
        double center[3] = { xM14[i], -30.0, -35.0 };
        double dir[3] = { 0.0, 1.0, 0.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 60.0);
        d2s(sD, 32, 11.546);
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat),
            ((void)0));
    }

    {
        double center[3] = { -25.0, -30.0, -60.0 };
        double dir[3] = { 0.0, 1.0, 0.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 60.0);
        d2s(sD, 32, 6.466);  
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat),
            ((void)0));
    }

    {
        double center[3] = { 25.0, -30.0, -110.0 };
        double dir[3] = { 0.0, 1.0, 0.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 60.0);
        d2s(sD, 32, 6.466);
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat),
            ((void)0));
    }

    {
        double center[3] = { 0.0, -30.0, -110.0 };
        double dir[3] = { 0.0, 1.0, 0.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 60.0);
        d2s(sD, 32, 13.546);   
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat),
            ((void)0));
    }

}

static void makeBossHoles() {
    logMsg("Creating 4xM6 holes in boss...");

    double offsets[4][2] = {
        {  0.0,  30.0 },   
        {  0.0, -30.0 },   
        { 30.0,   0.0 },   
        {-30.0,   0.0 } 
    };

    double dir[3] = { 0.0, 0.0, -1.0 }; 
    char sH[32], sD[32];
    d2s(sH, 32, 7.0);           
    d2s(sD, 32, 4.773);   

    for (int i = 0; i < 4; i++) {
        double center[3] = {
            offsets[i][0],
            K_BOSS_CENTER_Y + offsets[i][1],
            K_BOSS_HEIGHT + 1.0
        };
        tag_t feat = NULL_TAG;
        NX_CHECK(UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dir, &feat),
            ((void)0));
    }
}


// ─── Горизонтальная полка ──────────────────────────────────────
static tag_t buildShelf() {
    logMsg("Building shelf (part 1)...");

    double corner[3] = {
        -K_SHELF_X_HALF,  
        -K_SHELF_Y,       
        -K_SHELF_Z       
    };

    char sX[32], sY[32], sZ[32];
    d2s(sX, 32, 2.0 * K_SHELF_X_HALF);  
    d2s(sY, 32, K_SHELF_Y);              
    d2s(sZ, 32, K_SHELF_Z);              
    char* sz[3] = { sX, sY, sZ };

    tag_t body = NULL_TAG;
    NX_CHECK(UF_MODL_create_block1(UF_NULLSIGN, corner, sz, &body), NULL_TAG);

    logMsg("Shelf OK");
    return body;
}

// ─── Вертикальная стойка ──────────────────────────────────────
static tag_t buildWall() {
    logMsg("Building wall (part 2)...");

    double corner[3] = {
        -K_SHELF_X_HALF,              
        -K_WALL_Y,                    
        -(K_SHELF_Z + K_WALL_Z)        
    };

    char sX[32], sY[32], sZ[32];
    d2s(sX, 32, 2.0 * K_SHELF_X_HALF); 
    d2s(sY, 32, K_WALL_Y);             
    d2s(sZ, 32, K_WALL_Z);               
    char* sz[3] = { sX, sY, sZ };

    tag_t body = NULL_TAG;
    NX_CHECK(UF_MODL_create_block1(UF_NULLSIGN, corner, sz, &body), NULL_TAG);

    if (body != NULL_TAG) {
        makeWallHoles(body);
    }

    logMsg("Wall OK");
    return body;
}

// ─── Треугольное ребро жёсткости ──────────────────────────────
static tag_t buildRib() {
    logMsg("Building rib (part 3)...");

    double P1[3] = { 0.0, -K_SHELF_Y,                  -K_SHELF_Z };
    double P2[3] = { 0.0, -(K_SHELF_Y - K_RIB_HORIZ),   -K_SHELF_Z };
    double P3[3] = { 0.0, -K_WALL_Y,                   -(K_SHELF_Z + K_RIB_STEP_Z) };
    double P4[3] = { 0.0, -K_WALL_Y,                   -(K_SHELF_Z + K_RIB_STEP_Z + K_RIB_HEIGHT) };
    double P5[3] = { 0.0, -K_SHELF_Y,                  -(K_SHELF_Z + K_RIB_OVERHANG) };

    UF_CURVE_line_t ln;
    memset(&ln, 0, sizeof(ln));
    tag_t lines[5] = { NULL_TAG, NULL_TAG, NULL_TAG, NULL_TAG, NULL_TAG };

    memcpy(ln.start_point, P1, sizeof(P1)); memcpy(ln.end_point, P2, sizeof(P2));
    NX_CHECK(UF_CURVE_create_line(&ln, &lines[0]), NULL_TAG);

    memcpy(ln.start_point, P2, sizeof(P2)); memcpy(ln.end_point, P3, sizeof(P3));
    NX_CHECK(UF_CURVE_create_line(&ln, &lines[1]), NULL_TAG);

    memcpy(ln.start_point, P3, sizeof(P3)); memcpy(ln.end_point, P4, sizeof(P4));
    NX_CHECK(UF_CURVE_create_line(&ln, &lines[2]), NULL_TAG);

    memcpy(ln.start_point, P4, sizeof(P4)); memcpy(ln.end_point, P5, sizeof(P5));
    NX_CHECK(UF_CURVE_create_line(&ln, &lines[3]), NULL_TAG);

    memcpy(ln.start_point, P5, sizeof(P5)); memcpy(ln.end_point, P1, sizeof(P1));
    NX_CHECK(UF_CURVE_create_line(&ln, &lines[4]), NULL_TAG);

    uf_list_p_t curveList = NULL;
    NX_CHECK(UF_MODL_create_list(&curveList), NULL_TAG);
    for (int i = 0; i < 5; i++) {
        NX_CHECK(UF_MODL_put_list_item(curveList, lines[i]), NULL_TAG);
    }

    char tapang[8] = "0.0";
    char sStart[32], sEnd[32];
    d2s(sStart, 32, -K_RIB_X_HALF);
    d2s(sEnd, 32, K_RIB_X_HALF);
    char* limits[2] = { sStart, sEnd };
    double pt[3] = { 0.0, 0.0, 0.0 };
    double dir[3] = { 1.0, 0.0, 0.0 };

    uf_list_p_t featList = NULL;
    NX_CHECK(UF_MODL_create_extruded(curveList, tapang, limits, pt, dir, UF_NULLSIGN, &featList), NULL_TAG);

    tag_t body = NULL_TAG;
    NX_CHECK(UF_MODL_ask_list_item(featList, 0, &body), NULL_TAG);

    UF_MODL_delete_list(&featList); UF_MODL_delete_list(&curveList);
    for (int i = 0; i < 5; i++) { UF_OBJ_delete_object(lines[i]); }

    logMsg("Rib OK");
    return body;
}

// ─── Внешний цилиндр бобышки ───────────────────────────────────
static tag_t buildBossCylinder() {
    logMsg("Building boss cylinder (part 4)...");

    double center[3] = { 0.0, K_BOSS_CENTER_Y, 0.0 };
    double dir[3] = { 0.0, 0.0, 1.0 };

    char sHeight[32], sDiamOut[32];
    d2s(sHeight, 32, K_BOSS_HEIGHT);
    d2s(sDiamOut, 32, 2.0 * K_BOSS_OUTER_R);

    tag_t outerCyl = NULL_TAG;
    NX_CHECK(UF_MODL_create_cyl1(UF_NULLSIGN, center, sHeight, sDiamOut,
        dir, &outerCyl), NULL_TAG);

    makeBossHoles();

    logMsg("Boss Cylinder OK");
    return outerCyl;
}

// ─── ГЛАВНАЯ ФУНКЦИЯ КОРПУСА ─────────────────────────────────────────────
tag_t buildKorpus() {
    tag_t shelf = buildShelf();
    if (shelf == NULL_TAG) { logMsg("FAIL: shelf"); return NULL_TAG; }

    tag_t wall = buildWall();
    if (wall == NULL_TAG) { logMsg("FAIL: wall"); return NULL_TAG; }

    tag_t rib = buildRib();
    if (rib == NULL_TAG) { logMsg("FAIL: rib"); return NULL_TAG; }

    tag_t boss = buildBossCylinder();
    if (boss == NULL_TAG) { logMsg("FAIL: boss"); return NULL_TAG; }

    double sphereCenter[3] = { 0.0, K_BOSS_CENTER_Y, K_BOSS_HEIGHT };
    char sDiamSphere[32];
    d2s(sDiamSphere, 32, K_BOSS_SPHERE_DIAM);

    tag_t sphereBody = NULL_TAG;
    NX_CHECK(UF_MODL_create_sphere1(UF_NEGATIVE, sphereCenter, sDiamSphere, &sphereBody), NULL_TAG);

    logMsg("Korpus Build Complete (No-Unite Verified Mode).");
    return shelf;
}