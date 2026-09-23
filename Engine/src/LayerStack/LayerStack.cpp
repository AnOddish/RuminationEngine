#include "LayerStack/LayerStack.h"
#include "LayerStack/Layer.h"

using namespace RUM;

void LayerStack::Clear() {
    for (auto& layer : mLayers) {
        layer->OnDetach();
    }
    mLayers.clear();
    mLayerInsertIndex = 0;
}

void LayerStack::PushLayer(std::unique_ptr<Layer> layer) {
    auto iterator = mLayers.begin() + mLayerInsertIndex;

    mLayers.emplace(
        iterator,
        std::move(layer)
    );

    layer->OnAttach();
    ++mLayerInsertIndex;
}

void LayerStack::PopLayer(Layer* layer) {
    auto layerEnd = mLayers.begin() + mLayerInsertIndex;

    auto it = std::find_if(
        mLayers.begin(),
        layerEnd,
        [layer](const std::unique_ptr<Layer>& current)
        {
            return current.get() == layer;
        }
    );

    if (it == layerEnd)
        return;

    (*it)->OnDetach();
    mLayers.erase(it);

    --mLayerInsertIndex;
}

void LayerStack::PushOverlay(std::unique_ptr<Layer> overlay) {
    overlay->OnAttach();
    mLayers.push_back(std::move(overlay));
}

void LayerStack::PopOverlay(Layer* layer) {
    auto overlayBegin = mLayers.begin() + mLayerInsertIndex;

    auto it = std::find_if(
        overlayBegin,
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

    --mLayerInsertIndex;
}