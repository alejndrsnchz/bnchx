#include <utils/format.h>
#include <stdio.h>
#include <stdarg.h>

namespace AirbotSimulator::Utils {



const char* formatStr(char* out, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vsnprintf(out, sizeof(out), fmt, args);
    va_end(args);
    return out;
}

}  // namespace AirbotSimulator::Utils
