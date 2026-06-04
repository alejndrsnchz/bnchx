#pragma once
#include "../ecs/entity.h"
#include "componentStorage.h"
#include <typeindex>
#include <any>
#include <unordered_map>
#include <iostream>

struct Registry_t {
    Entity_t createEntity() {
        std::cout << "Created" << nextID << "\n";
        return ++nextID;
    }
    template <typename T> componentStorage_t<T> &getStorage() {
        auto type = std::type_index(typeid(T));
        storages.try_emplace(type, componentStorage_t<T>{});
        return std::any_cast<componentStorage_t<T>&>(storages[type]);
    }

    template <typename T> void addComponent(Entity_t entity, const T &component) {
        getStorage<T>().add(entity, component);
    }

    template <typename T> T &getComponent(Entity_t entity) {
        return getStorage<T>().get(entity);
    }

    template <typename T> bool hasComponent(Entity_t entity) {
        return getStorage<T>().has(entity);
    }

    template <typename T, typename Func>
    void each(Func func) {
        auto &storage = getStorage<T>();
        for (auto &[entity, component] : storage.data) {
            func(entity, component);
        }
    }
    
    // TODO: Refactor storage management to avoid the overhead of std::any and std::type_index, possibly using a more efficient data structure or design pattern.
    

    std::unordered_map<std::type_index, std::any> storages;
    Entity_t nextID = 0;
};
