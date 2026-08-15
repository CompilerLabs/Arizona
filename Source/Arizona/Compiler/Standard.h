#ifndef ARIZONA__standard__buffering
#define ARIZONA__standard__buffering

/* Include */
// anvil
#include "../../Dust.h"

// standard files
#include "../../../BuildTemps/ArizonaPrint.c"
#include "../../../BuildTemps/ArizonaCast.c"
#include "../../../BuildTemps/ArizonaBuffer.c"
#include "../../../BuildTemps/ArizonaCurrent.c"
#include "../../../BuildTemps/ArizonaList.c"
#include "../../../BuildTemps/ArizonaContext.c"
#include "../../../BuildTemps/ArizonaCheck.c"
#include "../../../BuildTemps/ArizonaError.c"
#include "../../../BuildTemps/ArizonaJson.c"
#include "../../../BuildTemps/ArizonaTime.c"
#include "../../../BuildTemps/ArizonaAnvil.c"
#include "../../../BuildTemps/ArizonaCompile.c"
#include "../../../BuildTemps/ArizonaJustRun.c"

/* Turn C Files Into Buffers */
// bufferify any file
ARIZONA__buffer STANDARD__bufferify__any_file(unsigned char* buffer, unsigned int length) {
    return ARIZONA__create__buffer(buffer, ARIZONA__calculate__address_from_buffer_index(buffer, length - 1));
}

#endif
