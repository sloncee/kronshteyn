#include <uf.h>
#include "Kronshteyn.hpp"

extern "C" DllExport void ufusr(char* param, int* retcode, int paramLen)
{
    UF_initialize();

    Kronshteyn dlg;
    dlg.Show();

    UF_terminate();
}

extern "C" DllExport int ufusr_ask_unload(void)
{
    return UF_UNLOAD_IMMEDIATELY;
}