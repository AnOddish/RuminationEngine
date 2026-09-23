#include "LayerStack/LayerStack.h"
#include "LayerStack/Layer.h"

using namespace RUM;

void LayerStack::Clear() {
    for (auto& layer : mLayers) {
        layer->OnDetach();
    }
    mLayers.clear();
}

void LayerStack::PushLayer(std::unique_ptr<Layer> layer) {

    mLayers.push_back(std::move(layer));

    layer->OnAttach();
}

void LayerStack::PopLayer(Layer* layer) {
    auto it = std::find_if(
        mLayers.begin(),
        mLayers.end(),
        [layer](const std::unique_ptr<Layer>& current)
        {
            return current.get() == layer;
        }
    );

    if (it == mLayers.end())
        return;

    (*it)->OnDetach();
    mLayers.erase(it);

}