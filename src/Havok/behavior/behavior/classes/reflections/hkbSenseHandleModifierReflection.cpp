// Functions of Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include "shared/hkRefObj.h"
#include "shared/hkbClipTrigger.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141de6e20  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:162
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbSenseHandleModifierRange() {
}

// @f4 0x141de6e30  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:168
namespace ns_cleanupLoadedObjecthkbSenseHandleModifierRange {
// src: PC_PDB_2019 0x141de6e30

void target(hkbClipTrigger* p) {
    if (p->m_pntr) {
        p->m_pntr->removeReference();
    }
    p->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbSenseHandleModifierRange

// @f4 0x141de6ea0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:457
namespace ns_finishLoadedObjecthkbSenseHandleModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbSenseHandleModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbSenseHandleModifier(void* p)
{
	if (p)
		hkbSenseHandleModifier_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbSenseHandleModifier

// @f4 0x141de6ec0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:463
namespace ns_cleanupLoadedObjecthkbSenseHandleModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbSenseHandleModifier;

struct hkbSenseHandleModifier
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSenseHandleModifier(hkbSenseHandleModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSenseHandleModifier

// @f4 0x141de6ed0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:467
namespace ns_getVtablehkbSenseHandleModifier {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbSenseHandleModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;
    __int64 m_field19;
    __int64 m_field20;
    __int64 m_field21;
    __int64 m_field22;
    __int64 m_field23;
    __int64 m_field24;
    __int64 m_field25;
    __int64 m_field26;
    __int64 m_field27;
    __int64 m_field28;

    hkbSenseHandleModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de6ed0
void* getVtablehkbSenseHandleModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbSenseHandleModifier u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbSenseHandleModifier

// @f4 0x141de6f00
// src: PC_PDB_2019 0x141de6f00

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}

// @f4 0x141de6f90  Havok/behavior/behavior/modifier/sensehandle/hkbSenseHandleModifier.h:162
namespace ns_hkbSenseHandleModifier_Range_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbSenseHandleModifier_Range_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbSenseHandleModifier_Range_operator_delete

// @f4 0x141de6fd0
namespace ns_hkbSenseHandleModifier_Range_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)


// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack[11];          // 00 hkMemoryRouter::Stack, not used here
    hkMemoryAllocator* m_heap;  // 58
};




// src: Havok (hkbEventBase / hkbEventProperty)
class hkbEventBase
{
public:
    int m_id;                              // 00
    hkRefPtr<hkbEventPayload> m_payload;   // 08
};

class hkbEventProperty : public hkbEventBase
{
};

typedef bool hkBool;

// src: PC_PDB_2019 (hkbSenseHandleModifier)
class hkbSenseHandleModifier
{
public:
    // src: PC_PDB_2019 (hkbSenseHandleModifier::Range)
    struct Range
    {
        static void operator delete(void* p, size_t numBytes)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
        }

        Range* ScalarDeletingDestructor(unsigned int flags);

        hkbEventProperty m_event;   // 00
        float m_minDistance;        // 10
        float m_maxDistance;        // 14
        hkBool m_ignoreHandle;      // 18
    };
};

// src: PC_PDB_2019 0x141de6fd0 (scalar deleting destructor)
hkbSenseHandleModifier::Range* hkbSenseHandleModifier::Range::ScalarDeletingDestructor(unsigned int flags)
{
    this->Range::~Range();
    if (flags & 1)
        operator delete(this, sizeof(Range));
    return this;
}
}   // namespace ns_hkbSenseHandleModifier_Range_scalar_deleting_dtor

// @f4 0x142aff0a0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:400
extern uint64_t hkbSenseHandleModifierSensingModeEnum;
extern uint64_t hkbSenseHandleModifier_Members_13_m_enum;

void init_hkbSenseHandleModifier_Members()
{
    hkbSenseHandleModifier_Members_13_m_enum = hkbSenseHandleModifierSensingModeEnum;
}

// @f4 0x142aff0b0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:447
namespace ns_init_hkbSenseHandleModifierClass {
// src: STRING "hkbSenseHandleModifier" (class name) and RTTI of hkbSenseHandleModifier.
// Fills in the class descriptor of hkbSenseHandleModifier at startup.

// Class descriptor constructor: (descriptor, name, parent, object size, interfaces, interface count,
// enums, enum count, members, member count, defaults, attributes, flags, version).
void hkClass_ctor(void* descriptor, const char* name, const void* parent, int objectSize,
                   const void* interfaces, int interfaceCount, const void* enums, int enumCount,
                   const void* members, int memberCount, const void* defaults, const void* attributes,
                   int flags, int version);

extern char hkbSenseHandleModifierClass[];
extern char hkbModifierClass[];
extern char hkbSenseHandleModifierEnums[];
extern char hkbSenseHandleModifier_Members[];
extern char hkbSenseHandleModifier_Default[];

void RegisterHkbSenseHandleModifierClass() {
    hkClass_ctor(hkbSenseHandleModifierClass, "hkbSenseHandleModifier", hkbModifierClass, 0xf0, nullptr, 0,
                  hkbSenseHandleModifierEnums, 1, hkbSenseHandleModifier_Members, 0x13, hkbSenseHandleModifier_Default, nullptr, 0, 2);
}
}   // namespace ns_init_hkbSenseHandleModifierClass

// @f4 0x142aff130  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:152
namespace ns_init_hkbSenseHandleModifierRangeClass {
extern unsigned char hkbSenseHandleModifier_RangeClass_Members[];
extern unsigned char hkbSenseHandleModifierRange_Default[];
extern unsigned char hkbSenseHandleModifierRangeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSenseHandleModifierRangeClass()
{
    hkClass_ctor(hkbSenseHandleModifierRangeClass, "hkbSenseHandleModifierRange", 0, 32, 0, 0, 0, 0, hkbSenseHandleModifier_RangeClass_Members, 4, hkbSenseHandleModifierRange_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbSenseHandleModifierRangeClass

// @f4 0x142aff1a0  Havok/behavior/behavior/classes/reflections/hkbSenseHandleModifierReflection.cpp:489
extern const void* hkbSenseHandleModifierTypeInfo;
extern const void* hkbSenseHandleModifierTypeInfo_m_scopedName;
extern void (*hkbSenseHandleModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbSenseHandleModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbSenseHandleModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbSenseHandleModifierTypeInfo_m_size;
extern char str_hkbSenseHandleModifier[];
extern char str_hkbSenseHandleModifier_2[];
void* getVtablehkbSenseHandleModifier();
void finishLoadedObjecthkbSenseHandleModifier();
void cleanupLoadedObjecthkbSenseHandleModifier();

void init_hkbSenseHandleModifierTypeInfo()
{
	void* pResult = getVtablehkbSenseHandleModifier();
	hkbSenseHandleModifierTypeInfo = str_hkbSenseHandleModifier;
	hkbSenseHandleModifierTypeInfo_m_scopedName = str_hkbSenseHandleModifier_2;
	hkbSenseHandleModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSenseHandleModifier;
	hkbSenseHandleModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSenseHandleModifier;
	hkbSenseHandleModifierTypeInfo_m_vtable = pResult;
	hkbSenseHandleModifierTypeInfo_m_size = 0xf0;
}
