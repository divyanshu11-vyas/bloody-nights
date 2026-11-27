#include "eren_controller.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>

#include <godot_cpp/classes/input_event_mouse_motion.hpp>
#include <godot_cpp/classes/input_event_key.hpp>

#include <godot_cpp/core/math.hpp>



// left chick detection
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <godot_cpp/classes/scene_tree.hpp>
using namespace godot;



void ErenController::_bind_methods()
{
}


ErenController::ErenController()
{
}


ErenController::~ErenController()
{ // is your destructor implementation.
}


void ErenController::_physics_process(double delta)
{
    if (Engine::get_singleton()->is_editor_hint())
    {
        return;
    }

    Input *input = Input::get_singleton();

    Vector3 velocity = get_velocity();

    // Apply gravity when Eren is not touching the floor
    if (!is_on_floor())
    {
        velocity.y -= gravity * delta;
    }
    else
    {
        velocity.y = 0.0;
    }

    // Get WASD input
    Vector2 input_direction = input->get_vector(
        "move_left",
        "move_right",
        "move_forward",
        "move_backward"
    );

    // Get Eren's current orientation
    Basis basis = get_global_transform().basis;

    // In Godot, forward is -Z and right is +X
    Vector3 forward = -basis.get_column(2);
    Vector3 right = basis.get_column(0);

    // Movement must remain on the floor
    forward.y = 0.0;
    right.y = 0.0;

    forward = forward.normalized();
    right = right.normalized();

    // Convert WASD into movement relative to Eren's facing direction
    Vector3 direction =
        right * input_direction.x +
        forward * (-input_direction.y);

    if (direction.length() > 0.0)
    {
        direction = direction.normalized();
    }

    // Apply horizontal movement
    velocity.x = direction.x * move_speed;
    velocity.z = direction.z * move_speed;

    set_velocity(velocity);

    // CharacterBody3D handles movement and collisions
    move_and_slide();
}


// But our backrooms.gd is supposed to spawn Eren at runtime. So we shouldn't also have a manually instantiated ErenController sitting there, otherwise we'll potentially get two Erens.

void ErenController::_ready()
{
    if (Engine::get_singleton()->is_editor_hint())
    {
        return;
    }

    head = get_node<Node3D>("head");

    // Find the InteractionRay attached to Eren's camera
    interaction_ray =
        get_node<RayCast3D>("head/Camera3D/InteractionRay");

    Input::get_singleton()->set_mouse_mode(Input::MOUSE_MODE_CAPTURED);
}


void ErenController::_input(const Ref<InputEvent> &event)
{
    if (Engine::get_singleton()->is_editor_hint())
    {
        return;
    }

    Ref<InputEventMouseMotion> mouse_motion = event;

    if (mouse_motion.is_valid())
    {
        Vector2 movement = mouse_motion->get_relative();

        // Horizontal look
        rotate_y(-movement.x * mouse_sensitivity);

        // Vertical look
        camera_pitch -= movement.y * mouse_sensitivity;

        camera_pitch = Math::clamp(
            camera_pitch,
            Math::deg_to_rad(-85.0),
            Math::deg_to_rad(85.0));

        if (head)
        {
            Vector3 rotation = head->get_rotation();
            rotation.x = camera_pitch;
            head->set_rotation(rotation);
        }
    }

    // Detect left mouse button for collecting keys
    Ref<InputEventMouseButton> mouse_button = event;

    if (mouse_button.is_valid())
    {
        if (mouse_button->get_button_index() == MOUSE_BUTTON_LEFT &&
            mouse_button->is_pressed())
        {
            try_interact();
        }
    }
}


// Collect a key when Eren clicks on it
void ErenController::try_collect_key()
{
    if (!interaction_ray)
    {
        return;
    }

    // Update the raycast before checking its collision
    interaction_ray->force_raycast_update();

    if (!interaction_ray->is_colliding())
    {
        return;
    }

    // Find the object Eren is looking at
    Object *hit_object = interaction_ray->get_collider();

    Area3D *key = Object::cast_to<Area3D>(hit_object);

    if (!key)
    {
        return;
    }

    // Only collect objects belonging to the collectible_key group
    if (!key->is_in_group("collectible_key"))
    {
        return;
    }

    // Increase the collected key counter
    collected_keys++;

    UtilityFunctions::print(
        "KEY COLLECTED: ",
        collected_keys,
        "/",
        required_keys
    );

    // Remove the collected key from the scene
    key->queue_free();

    if (collected_keys >= required_keys)
    {
        UtilityFunctions::print(
            "ALL KEYS COLLECTED! EXIT UNLOCKED."
        );
    }
}




void ErenController::try_interact()
{
    if (!interaction_ray)
    {
        return;
    }

    interaction_ray->force_raycast_update();

    if (!interaction_ray->is_colliding())
    {
        return;
    }

    Object *hit_object = interaction_ray->get_collider();

    Node *hit_node = Object::cast_to<Node>(hit_object);

    if (!hit_node)
    {
        return;
    }

    // Collect keys using the existing key collection system
    if (hit_node->is_in_group("collectible_key"))
    {
        try_collect_key();
        return;
    }

    // Check whether Eren is interacting with the exit door
    if (hit_node->is_in_group("exit_door"))
    {
        try_exit_door(hit_node);
        return;
    }
}






void ErenController::try_exit_door(Node *door)
{
    if (collected_keys < required_keys)
    {
        // Tell the Backrooms scene to display the locked-door popup
        get_parent()->call(
            "show_locked_door_popup",
            collected_keys,
            required_keys
        );

        return;
    }

    // All three keys have been collected
    // Tell the Backrooms scene to begin the ending sequence
    get_parent()->call("start_ending_cinematic");
}



