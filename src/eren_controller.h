// all thsi to setup the header
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/node3d.hpp>
// libraries for camera angle

#ifndef EREN_CONTROLLER_H // ifnotdefined
#define EREN_CONTROLLER_H
// a header guard prevents the header file being processed more than once
// in the same translation unit.
// or can can  prevents the header file being processed in other files which are being processd parallely in the same translation unit.



// for key raycasting
#include <godot_cpp/classes/ray_cast3d.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>




#include <godot_cpp/classes/character_body3d.hpp>




namespace godot
{

    class ErenController : public CharacterBody3D
    {
        GDCLASS(ErenController, CharacterBody3D)

    protected:
        static void _bind_methods();

    private:
        double move_speed = 2.5;
        double gravity = 9.8;

        double mouse_sensitivity = 0.002;
        double camera_pitch = 0.0;

        Node3D *head = nullptr;


        // key raycasting
        RayCast3D *interaction_ray = nullptr;

int collected_keys = 0;
const int required_keys = 3;

void try_collect_key();


// interactive door
void try_interact();
void try_exit_door(Node *door);




    public:
        ErenController();
        ~ErenController();

        void _ready() override;
        void _input(const Ref<InputEvent> &event) override;

        void _physics_process(double delta) override;
    };
}

#endif
