#include <uf_ui.h>
#include "assembly.h"
#include "korpus.h"
#include "opora.h"  
#include "krishka.h" 

void buildKronshteyn() {
    UF_UI_open_listing_window();
    UF_UI_write_listing_window("=== START BUILD ===\n");

    buildKorpus(); 
    buildOpora(); 
    buildKrishka();

    UF_UI_write_listing_window("=== END BUILD ===\n");
}
