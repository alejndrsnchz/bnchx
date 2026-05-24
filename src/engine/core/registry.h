#pragma once
#include "../ecs/entity.h"
#include "componentStorage.h"
#include "../ecs/components/components.h"
#include <typeindex>
#include <any>
#include <unordered_map>


struct Registry_t {

  componentStorage_t<Transform_t> transforms;
  componentStorage_t<Velocity_t> velocities;

  template <typename T> componentStorage_t<T> &getStorage() {
        auto type = std::type_index(typeid(T));
        storages.try_emplace(type, componentStorage_t<T>{});
        return std::any_cast<componentStorage_t<T>&>(storages[type]);
    }

    std::unordered_map<std::type_index, std::any> storages;
};

template <typename T>
void addComponent(Registry_t &registry, Entity_t entity, const T &component) {

  registry.getStorage<T>().add(entity, component);
}

template <typename T> T &getComponent(Registry_t &registry, Entity_t entity) {

  return registry.getStorage<T>().get(entity);
}

template <typename T> bool hasComponent(Registry_t &registry, Entity_t entity) {

  return registry.getStorage<T>().has(entity);
}

template <typename T, typename Func>
void each(Registry_t &registry, Func func) {

  auto &storage = registry.getStorage<T>();

  for (auto &[entity, component] : storage.data) {
    func(entity, component);
  }
}
