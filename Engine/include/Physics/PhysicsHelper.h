#pragma once

#include <numbers>

#include <box2d/box2d.h>

namespace RUM{
    class PhysicsHelper{
    public:
        
        static inline float ToMeters(float pixels){
            return pixels / sPixelsPerMeter;
        }

        static inline float ToPixels(float meters) {
            return meters * sPixelsPerMeter;
        }

        static inline float ToRadians(float degrees){
            return degrees * (std::numbers::pi_v<float> / 180.f);
        }

        static inline float ToDegrees(float radians) {
            return radians * (180.f / std::numbers::pi_v<float>);
        }

        static inline b2Vec2 ToBox2D(const glm::vec2& vec){
            return {vec.x, vec.y};
        }

        static inline glm::vec2 ToGlm(const b2Vec2& vec) {
            return {vec.x, vec.y};
        }

        static inline b2Vec2 ToMetersVector(const glm::vec2& pixelsPerSecond) {
            return {
                ToMeters(pixelsPerSecond.x),
                ToMeters(pixelsPerSecond.y)
            };
        }

        static inline glm::vec2 ToPixelsVector(const b2Vec2& metersPerSecond) {
            return {
                ToPixels(metersPerSecond.x),
                ToPixels(metersPerSecond.y)
            };
        }

    private:
        static inline const float sPixelsPerMeter = 100.f;
    };
}