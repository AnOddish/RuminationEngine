#pragma once

#include <typeindex>

namespace RUM{
    // note this is non owning
    class ServiceLocator{
    public:
        template<typename T>
        static void Register(std::shared_ptr<T>& service) {
            sServices[typeid(T)] = service;
        }

        template<typename T>
        static T& Get() {
            auto it = sServices.find(typeid(T));
            if (it == sServices.end()) {
                throw std::runtime_error("Service not registered");
            }
            auto service = it->second.lock();
            if (!service){
                throw std::runtime_error("Service has expired");
            }
            return *static_cast<T*>(service.get());
        }

        template<typename T>
        static void Remove() {
            sServices.erase(typeid(T));
        }

    private:
        inline static std::unordered_map<std::type_index, std::weak_ptr<void>> sServices;
    };
}