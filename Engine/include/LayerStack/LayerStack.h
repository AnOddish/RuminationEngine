#pragma once

#include "LayerStack/Layer.h"

namespace RUM {
    class LayerStack {
    public:
        ~LayerStack() {
            Clear();
        };

        void Clear();

        void PushLayer(std::unique_ptr<Layer> layer);
        void PopLayer(Layer* layer);

        auto begin()  { return mLayers.begin(); }
        auto end()    { return mLayers.end(); }
        auto rbegin() { return mLayers.rbegin(); }
        auto rend()   { return mLayers.rend(); }
    private:
        std::vector<std::unique_ptr<Layer>> mLayers;
    };
}