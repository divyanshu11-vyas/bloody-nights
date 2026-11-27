#include "register_types.h"
#include "eren_controller.h"
#include <godot_cpp/core/class_db.hpp>
#include "entity_controller.h"
#include <godot_cpp/godot.hpp> // GDExtension initialization

using namespace godot;
// bloody_nights_library_init(...) this is the entry point godot will call when it loads out eventual bloody_nights.dll

void initialize_bloody_nights_module(ModuleInitializationLevel p_level)
{
    // godot had many initialization in which i used the p level (to tell us which stage we're currently at)

    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
    {
        // checking if the current initialization is the current scene of the game or not if not then immediately escape the function
        return;
    } // bekoz erencrontrooler class is playing in the scene

    ClassDB::register_class<ErenController>();

    
    ClassDB::register_class<EntityController>();
    // adding my cpp classes erencrontroller to the class system
}

void uninitialize_bloody_nights_module(ModuleInitializationLevel p_level)
{

    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
    {
        return;
    }
}
// why the hech we uninitialize it?
// it because

extern "C"
{ // name mangling
    /* example if the source code has void hello(int x);
    now the "hello" will becode a symbol but c++ suports operator overloading

    but godot need to find the specific entry function in DLL.*/

    GDExtensionBool GDE_EXPORT bloody_nights_library_init( // this is like the entry door to the DLL
                                                           // bcz gogot need an entry point to initialize the gdextention
        GDExtensionInterfaceGetProcAddress p_get_proc_address,
        GDExtensionClassLibraryPtr p_library,
        GDExtensionInitialization *r_initialization)
    // GDE_EXPORT tells the build that the function needs to be exported from a native library

    {

        GDExtensionBinding::InitObject init_obj(
            p_get_proc_address,
            p_library,
            r_initialization);

        init_obj.register_initializer(initialize_bloody_nights_module);// giving InitObject a function to call during initialization.
        init_obj.register_terminator(uninitialize_bloody_nights_module);

        init_obj.set_minimum_library_initialization_level(
            // tells the extension initialization machinery that our extension needs initialization through the Scene level.
            MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init(); // we return whether the initialization succeeded according to the binding initialization routine
    }
}

/*

EXTENSION START
      │
      ▼
initializer
      │
      ▼
initialize_bloody_nights_module()


EXTENSION END
      │
      ▼
terminator
      │
      ▼
uninitialize_bloody_nights_module()


*/