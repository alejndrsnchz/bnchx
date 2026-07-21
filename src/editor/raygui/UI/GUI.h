#pragma once
#include <raygui.h>

namespace AirbotSimulator::Editor {


void guiFloatSlider(Rectangle r, const char *label, float *value, float min, float max);
void guiFormatLabel(Rectangle r, const char *label, ...);

}  // namespace AirbotSimulator::Editor
