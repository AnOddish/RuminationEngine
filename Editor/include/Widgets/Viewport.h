
#include "Widgets/Widget.h"

#include <Core/Renderer.h>

class Viewport : public Widget{
public:
    void OnImGuiRender() override;
};

