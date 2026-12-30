#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/CombatPathIntrusiveObject.h"

// Pointer to it; the copy takes a reference through the source pointer.  src: reasoned
struct CombatPathIntrusivePointer {
    CombatPathIntrusivePointer(const CombatPathIntrusivePointer& other) : object(other.object)
    {
        if (other.object) _InterlockedIncrement(&other.object->refCount);
    }
    CombatPathIntrusiveObject* object;
};
