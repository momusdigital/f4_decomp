// Functions of bsmain/BSXFlags in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include "types/NiRTTI.h"
#include "types/BSXFlags.h"

// @f4 0x141cadd00  bsmain/BSXFlags.cpp:63
namespace ns_BSXFlags_CreateClone {
class BSXFlags;

BSXFlags* BSXFlags_CreateClone(BSXFlags* self)
{
    return self;
}
}   // namespace ns_BSXFlags_CreateClone

// @f4 0x141cadd10  bsmain/BSXFlags.cpp:72
void NiIntegerExtraData_CopyMembers();

void BSXFlags_CopyMembers(void)
{
    NiIntegerExtraData_CopyMembers();
    return;
}

// @f4 0x141cadd20  bsmain/BSXFlags.cpp:84
void NiIntegerExtraData_LoadBinary();

void BSXFlags_LoadBinary(void)
{
    NiIntegerExtraData_LoadBinary();
    return;
}

// @f4 0x141cadd30  bsmain/BSXFlags.cpp:93
void NiIntegerExtraData_LinkObject();

void BSXFlags_LinkObject(void)
{
    NiIntegerExtraData_LinkObject();
    return;
}

// @f4 0x141cadd40  bsmain/BSXFlags.cpp:105
unsigned char NiIntegerExtraData_RegisterStreamables();

bool BSXFlags_RegisterStreamables()
{
    unsigned char result = NiIntegerExtraData_RegisterStreamables();
    return result == 0;
}

// @f4 0x141cadd60  bsmain/BSXFlags.cpp:114
void NiIntegerExtraData_SaveBinary();

void BSXFlags_SaveBinary(void)
{
    NiIntegerExtraData_SaveBinary();
    return;
}

// @f4 0x141cadd70  bsmain/BSXFlags.cpp:124
void NiIntegerExtraData_IsEqual();

void BSXFlags_IsEqual(void)
{
    NiIntegerExtraData_IsEqual();
    return;
}

// @f4 0x141cadd80  bsmain/BSXFlags.cpp:135
namespace ns_BSXFlags_CreateObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSXFlags_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSXFlags_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

Object* BSXFlags_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = BSXFlags_vftable;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSXFlags_TagS);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(value6, BSFixedString_QEmptyString_empty);
    return value6;
}
}   // namespace ns_BSXFlags_CreateObject

// @f4 0x141cade40  bsmain/BSXFlags.cpp:35
namespace ns_BSXFlags_ctor {
struct BSXFlags;

struct BSXFlags
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_iValue;
};

extern char BSXFlags_TagS[];
extern void* BSXFlags_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSXFlags*, void*);

BSXFlags* BSXFlags_ctor(BSXFlags* apThis)
{
	NiExtraData_ctor();
	apThis->m_iValue = 0;
	apThis->pVtable = BSXFlags_vftable;
	NiExtraData_SetName(apThis, BSXFlags_TagS);
	return apThis;
}
}   // namespace ns_BSXFlags_ctor

// @f4 0x141cade80  bsmain/BSXFlags.cpp:44
namespace ns_BSXFlags_ctor_int {
struct BSXFlags;

struct BSXFlags
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_iValue;
};

extern char BSXFlags_TagS[];
extern void* BSXFlags_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSXFlags*, void*);

BSXFlags* BSXFlags_ctor_int(BSXFlags* apThis, int aValue)
{
	NiExtraData_ctor();
	apThis->pVtable = BSXFlags_vftable;
	apThis->m_iValue = (unsigned int)aValue;
	NiExtraData_SetName(apThis, BSXFlags_TagS);
	return apThis;
}
}   // namespace ns_BSXFlags_ctor_int

// @f4 0x141cadef0  bsmain/BSXFlags.cpp:188
extern char BSXFlags_TagS;

void* NiObjectNET_GetExtraData(void* object, void* table);

// src: reasoned; NiObjectNET_GetExtraData against the global table, or null without an object. Name unknown.
void* BSXFlags_Find(void* object)
{
    if (object) {
        return NiObjectNET_GetExtraData(object, &BSXFlags_TagS);
    }
    return 0;
}

// @f4 0x141cadf10  bsmain/BSXFlags.cpp:178
namespace ns_BSXFlags_Init {
class BSXFlags;
extern unsigned char BSXFlags_TagS[];
void NiExtraData_SetName(void*, void*);

void BSXFlags_Init(BSXFlags* apArg1)
{
    NiExtraData_SetName(apArg1, BSXFlags_TagS);
}
}   // namespace ns_BSXFlags_Init

// @f4 0x141cadf30  bsmain/BSXFlags.cpp:143
namespace ns_CreateNS_BSXFlags_Create {
void BSXFlags_CreateObject();

void CreateNS_BSXFlags_Create(void)
{
    BSXFlags_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSXFlags_Create

// @f4 0x141cadf40  gamebryo/corelibs/nimain/NiIntegerExtraData.inl:23
namespace ns_NiIntegerExtraData_ctor_int {
struct NiIntegerExtraData;

struct NiIntegerExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_iValue;
};

extern void* NiIntegerExtraData_vftable[];
void NiExtraData_ctor();

NiIntegerExtraData* NiIntegerExtraData_ctor(NiIntegerExtraData* apThis, int iValue)
{
	NiExtraData_ctor();
	apThis->m_iValue = (unsigned int)iValue;
	apThis->pVtable = NiIntegerExtraData_vftable;
	return apThis;
}
}   // namespace ns_NiIntegerExtraData_ctor_int

// @f4 0x141cadf70
namespace ns_BSXFlags_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiIntegerExtraData, vtable slot 0 is its scalar deleting destructor)
class NiIntegerExtraData
{
public:
	virtual ~NiIntegerExtraData() { NiExtraData_dtor(this); }

	void* BSXFlags_scalar_deleting_dtor(unsigned int flags);
};

void* NiIntegerExtraData::BSXFlags_scalar_deleting_dtor(unsigned int flags)
{
	this->NiIntegerExtraData::~NiIntegerExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSXFlags_scalar_deleting_dtor

// @f4 0x141cadfd0  bsmain/BSXFlags.h:44
extern const NiRTTI BSXFlags_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSXFlags::GetRTTI() const
{
    return &BSXFlags_ms_RTTI;
}

// @f4 0x141cadfe0  bsmain/BSXFlags.h:143
namespace ns_BSXFlags_KeepForExport {
class BSXFlags;

bool BSXFlags_KeepForExport(const BSXFlags*)
{
    return true;
}
}   // namespace ns_BSXFlags_KeepForExport

// @f4 0x142af4660  bsmain/BSXFlags.cpp:29
namespace ns_init_BSXFlags_TagS {
class BSFixedString;

extern BSFixedString BSXFlags_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSXFlags_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSXFixedString()
{
    BSFixedString_ctor_char(&BSXFlags_TagS, "BSX");
    atexit_atonexit(atexit_BSXFlags_TagS);
}
}   // namespace ns_init_BSXFlags_TagS

// @f4 0x142af4690  bsmain/BSXFlags.cpp:24
namespace ns_init_BSXFlags_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSXFlags_ms_RTTI;
extern TypeInfo NiIntegerExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSXFlags type by name.  src: STRING "BSXFlags"
void init_BSXFlags_ms_RTTI()
{
    NiRTTI_ctor(&BSXFlags_ms_RTTI, "BSXFlags", &NiIntegerExtraData_ms_RTTI);
}
}   // namespace ns_init_BSXFlags_ms_RTTI

// @f4 0x142bfe4e0
namespace ns_atexit_BSXFlags_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSXFlags_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSXFlags_TagS() { BSFixedString_dtor(&BSXFlags_TagS); }
}   // namespace ns_atexit_BSXFlags_TagS
