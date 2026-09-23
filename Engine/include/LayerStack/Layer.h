#pragma once

namespace RUM{
    class Layer {
    public:
        virtual ~Layer() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}

        virtual void OnUpdate(const float& dt) {}
        virtual void OnRender() {} 
        virtual void OnImGuiRender() {}
    };
}