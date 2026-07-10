#pragma once
#include <raylib.h>

struct Layout_t {
    Rectangle topBar;
    Rectangle hierarchy;
    Rectangle viewport;
    Rectangle inspector;
    Rectangle log;
    
    static Layout_t compute();
};
