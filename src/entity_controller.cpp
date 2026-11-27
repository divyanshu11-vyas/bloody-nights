#include "entity_controller.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/math.hpp>

using namespace godot;


void EntityController::_bind_methods()
{
}


EntityController::EntityController()
{
}


EntityController::~EntityController()
{
}


void EntityController::_ready()
{
    if (Engine::get_singleton()->is_editor_hint())
    {
        return;
    }

    // Get the NavigationAgent3D child
    navigation_agent =
        get_node<NavigationAgent3D>("NavigationAgent3D");

    // Eren and Entity are both spawned as children of Backrooms.
    // Eren is spawned first, so find him by his runtime node name.
    Node *player_node =
        get_parent()->get_node_or_null("ErenController");

    player = Object::cast_to<Node3D>(player_node);
}


void EntityController::_physics_process(double delta)
{
    if (Engine::get_singleton()->is_editor_hint())
    {
        return;
    }

    if (!navigation_agent || !player)
    {
        return;
    }

    // eren is always the target
    // the entity does not need the line of sight
    navigation_agent->set_target_position(
        player->get_global_position()
    );

    // asking godo for the next point along the calculated path
    Vector3 next_position =
        navigation_agent->get_next_path_position();

    // stoppinng if the navigation agent has reached its destination
    if (navigation_agent->is_navigation_finished())
    {
        Vector3 velocity = get_velocity();

        velocity.x = 0.0;
        velocity.z = 0.0;

        set_velocity(velocity);
        move_and_slide();

        return;
    }

    Vector3 current_position =
        get_global_position();

    // calculate horizontal direction toward next point
    Vector3 direction =
        next_position - current_position;

    direction.y = 0.0;

    Vector3 velocity = get_velocity();

    if (direction.length() > 0.001)
    {
        direction = direction.normalized();

        velocity.x = direction.x * move_speed;
        velocity.z = direction.z * move_speed;

        // facing the direction where it is travelling
        // godo's forward is -z
        double target_yaw =
            Math::atan2(-direction.x, -direction.z);

        Vector3 rotation = get_rotation();

        rotation.y = target_yaw;

        set_rotation(rotation);
    }
    else
    {
        velocity.x = 0.0;
        velocity.z = 0.0;
    }

    set_velocity(velocity);
    move_and_slide();
}