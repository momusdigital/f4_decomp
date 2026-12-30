// Functions of Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141de7100  Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection.cpp:137

// src: PC_PDB_2019 0x141de7100

// The flag every finish-loaded-object constructor takes.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbSetWorldFromModelModifier
{
public:
    hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);
};

void finishLoadedObjecthkbSetWorldFromModelModifier(void* p, bool finishing)
{
    if (p)
        new (p) hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag(finishing));
}
