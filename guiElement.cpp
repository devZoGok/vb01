#include "guiElement.h"
#include "vector.h"

using namespace vb01;
using namespace std;

namespace vb01Gui{
    // Could check the type in the constructor by downcasting and set it that way?
    GuiElement::GuiElement(Vector3 p, Vector2 s, GuiElementType type) : pos(p), size(s), elementType(type) {}

    
}