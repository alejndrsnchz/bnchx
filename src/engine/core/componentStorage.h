#pragma once
#include "../ecs/entity.h"
#include <unordered_map>

template <typename T> struct componentStorage_t {
  void add(Entity_t entity, const T &component) { data[entity] = component; }
  T &get(Entity_t entity) { return data.at(entity); }

  bool has(Entity_t entity) { return data.contains(entity); }

  std::unordered_map<Entity_t, T> data;
};


