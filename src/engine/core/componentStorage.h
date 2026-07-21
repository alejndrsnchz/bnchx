#pragma once
#include <engine/ecs/entity.h>
#include <vector>

namespace AirbotSimulator::ECS {


struct IComponentStorage {
    virtual void erase(Entity_t entity) = 0;
    virtual ~IComponentStorage() = default;
};


template <typename T>
struct componentStorage_t : IComponentStorage {
    std::vector<T> components;
    std::vector<Entity_t> entities;
    std::vector<int> sparse;  // indexed by entity id
    
    void add(Entity_t entity, const T& component){
        if (entity >= sparse.size()) {
            sparse.resize(entity + 1, -1);  // -1 = no existe
        }
        sparse[entity] = components.size();
        entities.push_back(entity);
        components.push_back(component);
    }

    T& get(Entity_t entity){
        return components[sparse[entity]];
    }

    bool has(Entity_t entity) const{
        return entity < sparse.size() && sparse[entity] != -1;
    }

    void erase(Entity_t entity) override {
        if (entity >= sparse.size() || sparse[entity] == -1) return;
        int index = sparse[entity];
        if (index != -1) {
            // Swap the component to be removed with the last component
            int lastIndex = components.size() - 1;
            std::swap(components[index], components[lastIndex]);
            std::swap(entities[index], entities[lastIndex]);
            
            // Update the sparse array for the swapped entity
            sparse[entities[index]] = index;
            
            // Remove the last component and entity
            components.pop_back();
            entities.pop_back();
            
            // Mark the sparse entry for the removed entity as invalid
            sparse[entity] = -1;
        }
    }
};

}  // namespace AirbotSimulator::ECS
