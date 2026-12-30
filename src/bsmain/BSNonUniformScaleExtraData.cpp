// Functions of bsmain/BSNonUniformScaleExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cff590  bsmain/BSNonUniformScaleExtraData.cpp:34
namespace ns_BSNonUniformScaleExtraData_CreateClone {
class BSNonUniformScaleExtraData;

BSNonUniformScaleExtraData* BSNonUniformScaleExtraData_CreateClone(BSNonUniformScaleExtraData* self)
{
    return self;
}
}   // namespace ns_BSNonUniformScaleExtraData_CreateClone

// @f4 0x141cff5a0  bsmain/BSNonUniformScaleExtraData.cpp:42
namespace ns_BSNonUniformScaleExtraData_CopyMembers {
struct BSNonUniformScaleExtraData;
struct Arg1;

struct BSNonUniformScaleExtraData
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int Scale_z;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

void NiExtraData_CopyMembers();

void BSNonUniformScaleExtraData::CopyMembers(Arg1* pDest)
{
	NiExtraData_CopyMembers();
	pDest->u18 = u18;
	pDest->u1c = u1c;
	unsigned int u202 = Scale_z;
	pDest->u20 = u202;
}
}   // namespace ns_BSNonUniformScaleExtraData_CopyMembers

// @f4 0x141cff5e0  bsmain/BSNonUniformScaleExtraData.cpp:57
extern "C" {
    void NiExtraData_LoadBinary(void* self, void* stream);
    void NiPoint3_LoadBinary(void* param1, void* param2);
}

void BSNonUniformScaleExtraData_LoadBinary(NiExtraData* self, void* stream) {
    NiExtraData_LoadBinary(self, stream);
    NiPoint3_LoadBinary((uint8_t*)self + 0x18, stream);
}

// @f4 0x141cff620  bsmain/BSNonUniformScaleExtraData.cpp:67
void NiExtraData_LinkObject();

void BSNonUniformScaleExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141cff630  bsmain/BSNonUniformScaleExtraData.cpp:77
void NiExtraData_RegisterStreamables();

void BSNonUniformScaleExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141cff640  bsmain/BSNonUniformScaleExtraData.cpp:84
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Member member;

    void BSNonUniformScaleExtraData_SaveBinary(Arg* arg);
};

void NiExtraData_SaveBinary(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::BSNonUniformScaleExtraData_SaveBinary(Arg* arg)
{
    NiExtraData_SaveBinary(this, arg);
    NiPoint3_SaveBinary(&member, arg);
}

// @f4 0x141cff710  bsmain/BSNonUniformScaleExtraData.cpp:108
namespace ns_BSNonUniformScaleExtraData_CreateObject {
struct MemoryManager;
struct FixedString;
struct ScaleExtraData;

struct Scale3
{
    float x;
    float y;
    float z;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BSNonUniformScaleExtraData_vftable[];
extern const FixedString BSNonUniformScaleExtraData_TagS;
extern const Scale3 NiPoint3_UNIT_ALL;
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void NiExtraData_ctor(ScaleExtraData* extra);
void NiExtraData_SetName(ScaleExtraData* extra, const FixedString& name);
void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

struct ScaleExtraData
{
    const void* dispatch;
    uint32_t references;
    void* name;
    Scale3 scale;

    ScaleExtraData* Initialize()
    {
        NiExtraData_ctor(this);
        dispatch = BSNonUniformScaleExtraData_vftable;
        scale.x = NiPoint3_UNIT_ALL.x;
        scale.y = NiPoint3_UNIT_ALL.y;
        scale.z = NiPoint3_UNIT_ALL.z;
        NiExtraData_SetName(this, BSNonUniformScaleExtraData_TagS);
        return this;
    }
};

ScaleExtraData* BSNonUniformScaleExtraData_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScaleExtraData* storage = static_cast<ScaleExtraData*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ScaleExtraData), 0, false));
    ScaleExtraData* extra = storage ? storage->Initialize() : 0;

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(extra, BSFixedString_QEmptyString_empty);
    return extra;
}
}   // namespace ns_BSNonUniformScaleExtraData_CreateObject

// @f4 0x141cff810  bsmain/BSNonUniformScaleExtraData.cpp:116
namespace ns_CreateNS_BSNonUniformScaleExtraData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSNonUniformScaleExtraData_CreateObject();

void CreateNS_BSNonUniformScaleExtraData_Create(void)
{
    BSNonUniformScaleExtraData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSNonUniformScaleExtraData_Create

// @f4 0x141cff820  bsmain/BSNonUniformScaleExtraData.h:45
namespace ns_BSNonUniformScaleExtraData_ctor {
struct BSNonUniformScaleExtraData;

struct BSNonUniformScaleExtraData
{
	void** pVtable;
	char pad08[0x10];
	float Scale_x;
	float Scale_y;
	float Scale_z;
};

extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern char BSNonUniformScaleExtraData_TagS[];
extern void* BSNonUniformScaleExtraData_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSNonUniformScaleExtraData*, void*);

BSNonUniformScaleExtraData* BSNonUniformScaleExtraData_ctor(BSNonUniformScaleExtraData* apThis)
{
	NiExtraData_ctor();
	apThis->pVtable = BSNonUniformScaleExtraData_vftable;
	apThis->Scale_x = NiPoint3_UNIT_ALL;
	float v0 = NiPoint3_UNIT_ALL_y;
	apThis->Scale_y = v0;
	float v1 = NiPoint3_UNIT_ALL_z;
	apThis->Scale_z = v1;
	NiExtraData_SetName(apThis, BSNonUniformScaleExtraData_TagS);
	return apThis;
}
}   // namespace ns_BSNonUniformScaleExtraData_ctor

// @f4 0x141cff890
namespace ns_BSNonUniformScaleExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (BSNonUniformScaleExtraData, vtable slot 0 is its scalar deleting destructor)
class BSNonUniformScaleExtraData
{
public:
	virtual ~BSNonUniformScaleExtraData() { NiExtraData_dtor(this); }

	void* BSNonUniformScaleExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* BSNonUniformScaleExtraData::BSNonUniformScaleExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSNonUniformScaleExtraData::~BSNonUniformScaleExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSNonUniformScaleExtraData_scalar_deleting_dtor

// @f4 0x141cff8f0  bsmain/BSNonUniformScaleExtraData.h:39
namespace ns_BSNonUniformScaleExtraData_GetRTTI {
class NiRTTI;
class BSNonUniformScaleExtraData;
extern const NiRTTI BSNonUniformScaleExtraData_ms_RTTI;

// src: RTTI identifies the receiver of BSNonUniformScaleExtraData_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNonUniformScaleExtraData_GetRTTI(const BSNonUniformScaleExtraData*)
{
    return &BSNonUniformScaleExtraData_ms_RTTI;
}
}   // namespace ns_BSNonUniformScaleExtraData_GetRTTI

// @f4 0x141cff900  bsmain/BSNonUniformScaleExtraData.h:50
namespace ns_BSNonUniformScaleExtraData_QTag {
extern char BSNonUniformScaleExtraData_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSNonUniformScaleExtraData_QTag() const;
};

const void* BGSProcedureRangeExecState::BSNonUniformScaleExtraData_QTag() const
{
    return &BSNonUniformScaleExtraData_TagS;
}
}   // namespace ns_BSNonUniformScaleExtraData_QTag

// @f4 0x142af5a00  bsmain/BSNonUniformScaleExtraData.cpp:27
namespace ns_init_BSNonUniformScaleExtraData_TagS {
class BSFixedString;

extern BSFixedString BSNonUniformScaleExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSNonUniformScaleExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSNUScaleFixedString()
{
    BSFixedString_ctor_char(&BSNonUniformScaleExtraData_TagS, "BSNUScale");
    atexit_atonexit(atexit_BSNonUniformScaleExtraData_TagS);
}
}   // namespace ns_init_BSNonUniformScaleExtraData_TagS

// @f4 0x142af5a30  bsmain/BSNonUniformScaleExtraData.cpp:24
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNonUniformScaleExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNonUniformScaleExtraData type by name.  src: STRING "BSNonUniformScaleExtraData"
void init_BSNonUniformScaleExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSNonUniformScaleExtraData_ms_RTTI, "BSNonUniformScaleExtraData", &NiExtraData_ms_RTTI);
}

// @f4 0x142bfec50
namespace ns_atexit_BSNonUniformScaleExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSNonUniformScaleExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSNonUniformScaleExtraData_TagS() { BSFixedString_dtor(&BSNonUniformScaleExtraData_TagS); }
}   // namespace ns_atexit_BSNonUniformScaleExtraData_TagS
