#pragma once
#include "../ecs/components/transform.h"
#include "../ecs/components/velocity.h"
#include "../ecs/entity.h"
#include "componentStorage.h"

struct Registry_t {

  componentStorage_t<Transform_t> transforms;
  componentStorage_t<Velocity_t> velocities;

  template <typename T> componentStorage_t<T> &getStorage();
};

/* ================= STORAGE SPECIALIZATION ================= */

template <>
inline componentStorage_t<Transform_t> &Registry_t::getStorage<Transform_t>() {
  return transforms;
}

template <>
inline componentStorage_t<Velocity_t> &Registry_t::getStorage<Velocity_t>() {
  return velocities;
}

/* ================= GENERIC FUNCTIONS ================= */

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
