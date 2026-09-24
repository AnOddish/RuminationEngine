
#include "Widgets/Widget.h"

#include <Core/Renderer.h>

class Viewport : public Widget{
public:
    Viewport(RUM::Renderer& renderer);
    void OnImGuiRender() override;

private:
    RUM::Renderer& renderer;
};

