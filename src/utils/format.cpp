#include "format.h"
#include <stdio.h>
#include <stdarg.h>



const char* formatStr(char* out, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsnprintf(out, sizeof(out), fmt, args);
    va_end(args);
    return out;
}
