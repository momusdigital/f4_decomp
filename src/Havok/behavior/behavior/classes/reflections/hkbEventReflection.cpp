// Functions of Havok/behavior/behavior/classes/reflections/hkbEventReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkRefObj.h"
#include "shared/hkbClipTrigger.h"

// @f4 0x1419cbef0  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:70
void finishLoadedObjecthkbEvent()
{
}

// @f4 0x1419cbf00  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:76
// Nothing to unload for an event.
// src: PC_PDB_2019 0x1419cbf00
void cleanupLoadedObjecthkbEvent()
{
}

// @f4 0x1419cbf10  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:162
// Nothing to finish for an event property.  The generated name is shared with
// 0x1419cbf30, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419cbf10
extern "C" void finishLoadedObjecthkbEventBase()
{
}

// @f4 0x1419cbf20  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:168
// Nothing to unload for an event base.
// src: PC_PDB_2019 0x1419cbf20
void cleanupLoadedObjecthkbEventBase()
{
}

// @f4 0x1419cbf30  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:211
// Nothing to finish for an event property (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419cbf30
extern "C" void finishLoadedObjecthkbEventProperty()
{
}

// @f4 0x1419cbf40  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:217
// src: PC_PDB_2019 0x1419cbf40

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}

// @f4 0x142ae6070  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:152
extern unsigned char hkbEventBase_Default[];
extern unsigned char hkbEventBaseEnums[];
extern unsigned char hkbEventBaseClass_Members[];
extern unsigned char hkbEventBaseClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventBaseClass()
{
    hkClass_ctor(hkbEventBaseClass, "hkbEventBase", 0, 16, 0, 0, hkbEventBaseEnums, 1, hkbEventBaseClass_Members, 2, hkbEventBase_Default, 0, 0, 0);
}

// @f4 0x142ae60e0  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:60
extern unsigned char hkbEvent_Members[];
extern unsigned char hkbEventClass[];
extern unsigned char hkbEventBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEventClass()
{
    hkClass_ctor(hkbEventClass, "hkbEvent", hkbEventBaseClass, 24, 0, 0, 0, 0, hkbEvent_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142ae6150  Havok/behavior/behavior/classes/reflections/hkbEventReflection.cpp:201
extern unsigned char hkbEventBaseClass[];
extern unsigned char hkbEventPropertyClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hkbEventPropertyClass()
{
    hkClass_ctor(hkbEventPropertyClass, "hkbEventProperty", hkbEventBaseClass, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
