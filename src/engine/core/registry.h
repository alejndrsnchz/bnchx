#pragma once
#include <engine/ecs/entity.h>
#include <engine/core/componentStorage.h>
#include <engine/core/componentTraits.h>

#include <array>
#include <cassert>
#include <bitset>
#include <cstddef>
#include <memory>
#include <vector>

namespace AirbotSimulator::ECS {

inline constexpr std::size_t MAX_COMPONENTS = 64;
using ComponentMask = std::bitset<MAX_COMPONENTS>;
static_assert(
    static_cast<std::size_t>(ComponentID::Count) <= MAX_COMPONENTS,
    "Registered components exceed ComponentMask capacity"
);

struct Registry_t {
    Entity_t createEntity() {
        Entity_t entity = ++nextID;
        masks.resize(static_cast<std::size_t>(entity) + 1);
        return entity;
    }

    template <typename T>
    componentStorage_t<T>& getOrCreateStorage() {
        constexpr std::size_t id = componentID<T>();

        if (!storages[id]) {
            storages[id] = std::make_unique<componentStorage_t<T>>();
        }

        return static_cast<componentStorage_t<T>&>(*storages[id]);
    }

    template <typename T>
    componentStorage_t<T>* tryGetStorage() {
        constexpr std::size_t id = componentID<T>();

        if (!storages[id]) {
            return nullptr;
        }

        return static_cast<componentStorage_t<T>*>(storages[id].get());
    }

    template <typename T>
    void addComponent(Entity_t entity, const T& component) {
        assert(isValidEntityIndex(entity) && "Invalid entity");

        constexpr std::size_t id = componentID<T>();
        auto& storage = getOrCreateStorage<T>();
        if (storage.has(entity)) {
            storage.get(entity) = component;
        } else {
            storage.add(entity, component);
        }

        masks[entity].set(id);
    }

    template <typename T>
    T& getComponent(Entity_t entity) {
        assert(isValidEntityIndex(entity) && "Invalid entity");

        constexpr std::size_t id = componentID<T>();
        assert(masks[entity].test(id) && "Entity does not have this component");

        auto* storage = tryGetStorage<T>();
        assert(storage && "Component storage does not exist");

        return storage->get(entity);
    }

    template <typename T>
    T* tryGetComponent(Entity_t entity) {
        if (!isValidEntityIndex(entity)) return nullptr;

        constexpr std::size_t id = componentID<T>();
        if (!masks[entity].test(id)) return nullptr;

        auto* storage = tryGetStorage<T>();
        if (!storage) return nullptr;

        return &storage->get(entity);
    }

    template <typename T>
    bool hasComponent(Entity_t entity) const {
        if (!isValidEntityIndex(entity)) return false;

        constexpr std::size_t id = componentID<T>();
        return masks[entity].test(id);
    }

    template <typename T, typename Func>
    void each(Func func) {
        auto* storage = tryGetStorage<T>();
        if (!storage) return;

        for (std::size_t i = 0; i < storage->components.size(); ++i) {
            func(storage->entities[i], storage->components[i]);
        }
    }

    void destroyEntity(Entity_t entity) {
        if (!isValidEntityIndex(entity)) return;

        for (auto& storage : storages) {
            if (storage) {
                storage->erase(entity);
            }
        }
        masks[entity].reset();
    }

    ComponentMask getMask(Entity_t entity) const {
        assert(isValidEntityIndex(entity) && "Invalid entity");
        return masks[entity];
    }

private:
    bool isValidEntityIndex(Entity_t entity) const {
        return entity != 0 && static_cast<std::size_t>(entity) < masks.size();
    }

    template <typename T>
    static consteval std::size_t componentID() {
        constexpr std::size_t id =
            static_cast<std::size_t>(ComponentTraits<T>::id);
        static_assert(id < MAX_COMPONENTS, "Component ID exceeds ComponentMask capacity");
        return id;
    }

    std::vector<ComponentMask> masks;
    std::array<std::unique_ptr<IComponentStorage>, MAX_COMPONENTS> storages;
    Entity_t nextID = 0;
};

}  // namespace AirbotSimulator::ECS
