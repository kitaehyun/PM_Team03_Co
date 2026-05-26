#include "entity/Entity.h"

Entity::Entity() : id(0), name("") {}

Entity::Entity(int id, const std::string& name) : id(id), name(name) {}

Entity::~Entity() = default;

int Entity::getId() const {
    return id;
}

const std::string& Entity::getName() const {
    return name;
}
