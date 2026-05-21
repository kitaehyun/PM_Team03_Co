#pragma once

#include <iosfwd>
#include <string>

class Player;

class Entity {
public:
    Entity();
    Entity(int id, const std::string& name);

    virtual void update() = 0;
    virtual void interact(Player& player) = 0;

    virtual void save(std::ostream& out) const = 0;
    virtual void load(std::istream& in) = 0;

    virtual ~Entity();

    int getId() const;
    const std::string& getName() const;

protected:
    int id;
    std::string name;
};
