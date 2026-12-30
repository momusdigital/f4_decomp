// Functions of Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedde0  Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection.cpp:98
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbClientCharacterState_ctor(void* apThis);

void finishLoadedObjecthkbClientCharacterState(void* apThis)
{
	if (apThis)
		hkbClientCharacterState_ctor(apThis);
}

// @f4 0x141dede00  Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection.cpp:104
namespace ns_cleanupLoadedObjecthkbClientCharacterState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbClientCharacterState;

struct hkbClientCharacterState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClientCharacterState(hkbClientCharacterState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbClientCharacterState

// @f4 0x141dede10  Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection.cpp:108
namespace ns_getVtablehkbClientCharacterState {
// src: REASONED 0x141dede10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbClientCharacterState
{
public:
	hkbClientCharacterState(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x118];
};

void* getVtablehkbClientCharacterState()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbClientCharacterState u(flag);
	return *(void**)(&u);
}
}   // namespace ns_getVtablehkbClientCharacterState

// @f4 0x142b03d40  Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection.cpp:88
extern unsigned char hkbClientCharacterStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClientCharacterStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbClientCharacterStateClass()
{
    hkClass_ctor(hkbClientCharacterStateClass, "hkbClientCharacterState", hkReferencedObjectClass_2, 288, 0, 0, 0, 0, hkbClientCharacterStateClass_Members, 21, 0, 0, 0, 2);
}

// @f4 0x142b03db0  Havok/behavior/utilities/classes/reflections/hkbBehaviorClientReflection.cpp:130
extern const char* hkbClientCharacterStateTypeInfo;
extern const char* hkbClientCharacterStateTypeInfo_m_scopedName;
extern void* hkbClientCharacterStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClientCharacterStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClientCharacterStateTypeInfo_m_vtable;
extern unsigned __int64 hkbClientCharacterStateTypeInfo_m_size;
void* getVtablehkbClientCharacterState();
void finishLoadedObjecthkbClientCharacterState(void* apObject);
void cleanupLoadedObjecthkbClientCharacterState(void* apObject);

void init_hkbClientCharacterStateTypeInfo()
{
	void* pType = getVtablehkbClientCharacterState();
	hkbClientCharacterStateTypeInfo = "hkbClientCharacterState";
	hkbClientCharacterStateTypeInfo_m_scopedName = "!hkbClientCharacterState";
	hkbClientCharacterStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClientCharacterState;
	hkbClientCharacterStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClientCharacterState;
	hkbClientCharacterStateTypeInfo_m_vtable = pType;
	hkbClientCharacterStateTypeInfo_m_size = 0x120;
}
