#ifndef SETTLEMENT_GAMEPLAY_INPUT_H
#define SETTLEMENT_GAMEPLAY_INPUT_H

#include "common.h"

#include "flecs.h"

namespace settlement
{
    namespace components
    {
        enum class InputStatus
        {
            Up,
            Down,
            Held,
            Released
        };

        /*
        * Base struct for all input components.
        */
        struct Input
        {
            InputStatus status;
            u16 time;
        };

        /*
        * Keyaboard input component.
        */
        struct KeyboardInput : public Input
        {
            u16 keyCode;
        };

        /*
        * Base struct for all action components.
        * The difference between action and input is that input is the raw input from the user
        * meanwhile an action is the game abstraction of the input.
        */
        struct Action {};

        /*
        * Component for action singleton.
        */
        struct ActionSingleton {};
    }

    namespace systems
    {
        /*
        * Input system
        * Handles SDL2 input events
        */
        void InputOnEventSystem(flecs::iter& it, size_t event);
    }

    namespace events
    {

    }
}

#endif // !SETTLEMENT_GAMEPLAY_INPUT_H