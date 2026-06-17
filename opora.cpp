#include <uf_modl.h>
#include <uf_curve.h>
#include <uf_obj.h>
#include <string.h>
#include "params.h"
#include "utils.h"
#include "opora.h"

tag_t buildOpora() {
    logMsg("Building Opora with fully parameterized parameters...");

    double zBottom = -(K_SHELF_Z + K_WALL_Z);

    double P1[3] = { 0.0,  0.0,       0.0 };
    double P2[3] = { 0.0,  O_STEP_Y,  0.0 };
    double P3[3] = { 0.0,  O_STEP_Y,  O_STEP_Z };
    double P4[3] = { 0.0,  O_TOTAL_Y, O_STEP_Z };
    double P5[3] = { 0.0,  O_TOTAL_Y, zBottom };
    double P6[3] = { 0.0,  0.0,       zBottom };

    UF_CURVE_line_t ln;
    memset(&ln, 0, sizeof(ln));
    tag_t lines[6] = { NULL_TAG, NULL_TAG, NULL_TAG, NULL_TAG, NULL_TAG, NULL_TAG };

    memcpy(ln.start_point, P1, sizeof(P1)); memcpy(ln.end_point, P2, sizeof(P2));
    UF_CURVE_create_line(&ln, &lines[0]);

    memcpy(ln.start_point, P2, sizeof(P2)); memcpy(ln.end_point, P3, sizeof(P3));
    UF_CURVE_create_line(&ln, &lines[1]);

    memcpy(ln.start_point, P3, sizeof(P3)); memcpy(ln.end_point, P4, sizeof(P4));
    UF_CURVE_create_line(&ln, &lines[2]);

    memcpy(ln.start_point, P4, sizeof(P4)); memcpy(ln.end_point, P5, sizeof(P5));
    UF_CURVE_create_line(&ln, &lines[3]);

    memcpy(ln.start_point, P5, sizeof(P5)); memcpy(ln.end_point, P6, sizeof(P6));
    UF_CURVE_create_line(&ln, &lines[4]);

    memcpy(ln.start_point, P6, sizeof(P6)); memcpy(ln.end_point, P1, sizeof(P1));
    UF_CURVE_create_line(&ln, &lines[5]);

    uf_list_p_t curveList = NULL;
    UF_MODL_create_list(&curveList);
    for (int i = 0; i < 6; i++) {
        UF_MODL_put_list_item(curveList, lines[i]);
    }

    char tapang[8] = "0.0";
    char sStart[32], sEnd[32];
    d2s(sStart, 32, -O_X_HALF);
    d2s(sEnd, 32, O_X_HALF);
    char* limits[2] = { sStart, sEnd };

    double pt[3] = { 0.0, 0.0, 0.0 };
    double dirX[3] = { 1.0, 0.0, 0.0 };

    uf_list_p_t featList = NULL;
    UF_MODL_create_extruded(curveList, tapang, limits, pt, dirX, UF_NULLSIGN, &featList);

    tag_t featTag = NULL_TAG;
    UF_MODL_ask_list_item(featList, 0, &featTag);

    tag_t bodyTag = NULL_TAG;
    if (featTag != NULL_TAG) {
        UF_MODL_ask_feat_body(featTag, &bodyTag);
    }

    UF_MODL_delete_list(&featList);
    UF_MODL_delete_list(&curveList);
    for (int i = 0; i < 6; i++) {
        if (lines[i] != NULL_TAG) UF_OBJ_delete_object(lines[i]);
    }

    logMsg("Creating holes in Opora...");

    double dirY[3] = { 0.0, 1.0, 0.0 };  

    double hThru = O_TOTAL_Y + 10.0;    
    double yStartThru = -5.0;           

    {
        double xCoords[2] = { -25.0, 25.0 };
        for (int i = 0; i < 2; i++) {
            double center[3] = { xCoords[i], yStartThru, -35.0 };
            char sH[32], sD[32];
            d2s(sH, 32, hThru);
            d2s(sD, 32, 11.546);  
            tag_t feat = NULL_TAG;
            UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dirY, &feat);
        }
    }

    {
        double center[3] = { 0.0, -5.0, -110.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 20.0);  
        d2s(sD, 32, 13.546);  
        tag_t feat = NULL_TAG;
        UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dirY, &feat);
    }

    {
        double center[3] = { -25.0, -5.0, -60.0 };
        char sH[32], sD[32];
        d2s(sH, 32, 20.0);    
        d2s(sD, 32, 6.466);   
        tag_t feat = NULL_TAG;
        UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dirY, &feat);
    }

    {
        double center[3] = { 25.0, yStartThru, -110.0 };
        char sH[32], sD[32];
        d2s(sH, 32, hThru);
        d2s(sD, 32, 6.466);   
        tag_t feat = NULL_TAG;
        UF_MODL_create_cyl1(UF_NEGATIVE, center, sH, sD, dirY, &feat);
    }

    logMsg("Opora Parameterized Profile OK");
    return bodyTag;
}