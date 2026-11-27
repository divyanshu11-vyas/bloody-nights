#ifndef ENTITY_CONTROLLER_H
#define ENTITY_CONTROLLER_H

#include <godot_cpp/classes/character_body3d.hpp>
#include <godot_cpp/classes/navigation_agent3d.hpp>
#include <godot_cpp/classes/node3d.hpp>

namespace godot
{

class EntityController : public CharacterBody3D
{
    GDCLASS(EntityController, CharacterBody3D)

private:
    NavigationAgent3D *navigation_agent = nullptr;
    Node3D *player = nullptr;

    double move_speed = 2.0;

protected:
    static void _bind_methods();

public:
    EntityController();
    ~EntityController();

    void _ready() override;
    void _physics_process(double delta) override;
};

}

#endif