#pragma once
 
#include <raylib.h>

namespace bnchx::Editor {

struct Layout_t {
    Rectangle topBar;
    Rectangle hierarchy;
    Rectangle viewport;
    Rectangle inspector;
    Rectangle log;
    
    static Layout_t compute();
};

}  // namespace bnchx::Editor
