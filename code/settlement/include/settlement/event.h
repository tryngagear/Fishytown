#ifndef SETTLEMENT_EVENT_H
#define SETTLEMENT_EVENT_H

#include "common.h"

namespace settlement
{
    struct Event
    {

    };

    struct WindowEvent : public Event
    {
        u32 windowId;
    };
}

#endif // SETTLEMENT_EVENT_H