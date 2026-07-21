#include <utils/format.h>
#include <editor/raygui/UI/GUI.h>
#include <raygui.h>
#include <raylib.h>
#include <stdio.h>

namespace AirbotSimulator::Editor {

void guiFloatSlider(Rectangle r, const char *label, float* value, float min, float max) {   
    char buff[32];
    Utils::formatStr(buff, label, *value);
    GuiSliderBar(r, buff, nullptr, value, min, max);

}

void guiFormatLabel(Rectangle r, const char *label, ...){
    va_list args;
    va_start(args, label);

    char buffer[32];
    vsnprintf(buffer, sizeof(buffer), label, args);
    
    va_end(args);

    GuiLabel(r, buffer);
}

}  // namespace AirbotSimulator::Editor
