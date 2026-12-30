// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de7070  Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection.cpp:71
namespace ns_finishLoadedObjecthkbSequenceInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbSequenceInternalState_vftable;

void finishLoadedObjecthkbSequenceInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSequenceInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSequenceInternalState

// @f4 0x141de7090  Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection.cpp:77
namespace ns_cleanupLoadedObjecthkbSequenceInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbSequenceInternalState;

struct hkbSequenceInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceInternalState(hkbSequenceInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSequenceInternalState

// @f4 0x141de70a0  Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection.cpp:81
namespace ns_getVtablehkbSequenceInternalState {
extern unsigned char hkbSequenceInternalState_vftable[];

void* getVtablehkbSequenceInternalState()
{
    return hkbSequenceInternalState_vftable;
}
}   // namespace ns_getVtablehkbSequenceInternalState

// @f4 0x141de70b0  Havok/behavior/behavior/sequence/hkbSequenceInternalState.h:33
namespace ns_hkbSequenceInternalState_ctor {
struct hkbSequenceInternalState;

struct hkbSequenceInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbSequenceInternalState_vftable[];

hkbSequenceInternalState* hkbSequenceInternalState_ctor(hkbSequenceInternalState* apArg1)
{
    apArg1->m0 = hkbSequenceInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbSequenceInternalState_ctor

// @f4 0x141de70c0  Havok/behavior/behavior/sequence/hkbSequenceInternalState.h:24
class hkbSequenceInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbSequenceInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142aff200  Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection.cpp:61
extern unsigned char hkbSequenceInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSequenceInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbSequenceInternalStateClass()
{
    hkClass_ctor(hkbSequenceInternalStateClass, "hkbSequenceInternalState", hkReferencedObjectClass_2, 88, 0, 0, 0, 0, hkbSequenceInternalStateClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142aff270  Havok/behavior/behavior/classes/reflections/hkbSequenceInternalStateReflection.cpp:103
namespace ns_init_hkbSequenceInternalStateTypeInfo {
extern const void* hkbSequenceInternalStateTypeInfo;
extern const void* hkbSequenceInternalStateTypeInfo_m_scopedName;
extern void (*hkbSequenceInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbSequenceInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbSequenceInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbSequenceInternalStateTypeInfo_m_size;
extern char str_hkbSequenceInternalState[];
extern char str_hkbSequenceInternalState_2[];
void* getVtablehkbSequenceInternalState();
void finishLoadedObjecthkbSequenceInternalState();
void cleanupLoadedObjecthkbSequenceInternalState();

void init_hkbSequenceInternalStateTypeInfo()
{
	void* pResult = getVtablehkbSequenceInternalState();
	hkbSequenceInternalStateTypeInfo = str_hkbSequenceInternalState;
	hkbSequenceInternalStateTypeInfo_m_scopedName = str_hkbSequenceInternalState_2;
	hkbSequenceInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSequenceInternalState;
	hkbSequenceInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSequenceInternalState;
	hkbSequenceInternalStateTypeInfo_m_vtable = pResult;
	hkbSequenceInternalStateTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkbSequenceInternalStateTypeInfo
