// Functions of bsmain/BSWArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include "shared/NiIntegersExtraData.h"

// @f4 0x141cfcd00  bsmain/BSWArray.cpp:55
namespace ns_BSWArray_CreateClone {
class BSWArray;

BSWArray* BSWArray_CreateClone(BSWArray* self)
{
    return self;
}
}   // namespace ns_BSWArray_CreateClone

// @f4 0x141cfcd10  bsmain/BSWArray.cpp:62
void NiIntegersExtraData_CopyMembers();

void BSWArray_CopyMembers(void)
{
    NiIntegersExtraData_CopyMembers();
    return;
}

// @f4 0x141cfcd20  bsmain/BSWArray.cpp:72
void NiIntegersExtraData_LoadBinary();

void BSWArray_LoadBinary(void)
{
    NiIntegersExtraData_LoadBinary();
    return;
}

// @f4 0x141cfcd30  bsmain/BSWArray.cpp:79
void NiIntegersExtraData_LinkObject();

void BSWArray_LinkObject(void)
{
    NiIntegersExtraData_LinkObject();
    return;
}

// @f4 0x141cfcd40  bsmain/BSWArray.cpp:89
unsigned char NiIntegersExtraData_RegisterStreamables();

bool BSWArray_RegisterStreamables()
{
    unsigned char result = NiIntegersExtraData_RegisterStreamables();
    return result == 0;
}

// @f4 0x141cfcd60  bsmain/BSWArray.cpp:96
void NiIntegersExtraData_SaveBinary();

void BSWArray_SaveBinary(void)
{
    NiIntegersExtraData_SaveBinary();
    return;
}

// @f4 0x141cfcd70  bsmain/BSWArray.cpp:104
void NiIntegersExtraData_IsEqual();

void BSWArray_IsEqual(void)
{
    NiIntegersExtraData_IsEqual();
    return;
}

// @f4 0x141cfcd80  bsmain/BSWArray.cpp:113
namespace ns_BSWArray_CreateObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSWArray_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSWArray_TagS[];
Object* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* NiExtraData_ctor(Object*);
void* NiExtraData_SetName(Object*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

Object* BSWArray_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object* result2 = (Object*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
    Object* value6;
    if (result2 != 0)
    {
        NiExtraData_ctor(result2);
        result2->m0 = BSWArray_vftable;
        result2->m20 = 0;
        result2->m18 = 0;
        NiExtraData_SetName(result2, BSWArray_TagS);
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
}   // namespace ns_BSWArray_CreateObject

// @f4 0x141cfce50  bsmain/BSWArray.cpp:33
namespace ns_BSWArray_ctor {
struct BSWArray;

struct BSWArray
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_uiSize;
	char pad1c[0x4];
	unsigned __int64 m_piValue;
};

extern char BSWArray_TagS[];
extern void* BSWArray_vftable[];
void NiExtraData_ctor();
void NiExtraData_SetName(BSWArray*, void*);

BSWArray* BSWArray_ctor(BSWArray* apThis)
{
	NiExtraData_ctor();
	apThis->m_piValue = 0;
	apThis->m_uiSize = 0;
	apThis->pVtable = BSWArray_vftable;
	NiExtraData_SetName(apThis, BSWArray_TagS);
	return apThis;
}
}   // namespace ns_BSWArray_ctor

// @f4 0x141cfce90  bsmain/BSWArray.cpp:40
namespace ns_BSWArray_ctor_uint {
struct BSWArray;

struct BSWArray
{
	void** pVtable;
};

extern char BSWArray_TagS[];
extern void* BSWArray_vftable[];
void NiIntegersExtraData_ctor_uint();
void NiExtraData_SetName(BSWArray*, void*);

BSWArray* BSWArray_ctor_uint(BSWArray* apThis)
{
	NiIntegersExtraData_ctor_uint();
	apThis->pVtable = BSWArray_vftable;
	NiExtraData_SetName(apThis, BSWArray_TagS);
	return apThis;
}
}   // namespace ns_BSWArray_ctor_uint

// @f4 0x141cfced0  bsmain/BSWArray.cpp:46
namespace ns_BSWArray_dtor {
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);

extern "C" void BSWArray_dtor(NiIntegersExtraData* self)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
}
}   // namespace ns_BSWArray_dtor

// @f4 0x141cfcf10  bsmain/BSWArray.cpp:150
namespace ns_BSWArray_Find {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cfcf10 (BSWArray* BSWArray::Find(NiObjectNET* apObject))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSWArray_ms_RTTI;
extern NiFixedName BSWArray_TagS;

struct BSWArray
{
    virtual void*      Unknown0();
    virtual void*      DeleteThis() throw();
    virtual RTTIEntry* GetList();
};

BSWArray* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(BSWArray* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSWArray_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline BSWArray* DynamicCast(BSWArray* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

BSWArray* BSWArray_Find(NiObjectNET* apObject)
{
    BSWArray* result = 0;

    if (apObject)
        result = DynamicCast(NiObjectNET_GetExtraData(apObject, &BSWArray_TagS));

    return result;
}
}   // namespace ns_BSWArray_Find

// @f4 0x141cfcfb0  bsmain/BSWArray.cpp:120
namespace ns_CreateNS_BSWArray_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSWArray_CreateObject();

void CreateNS_BSWArray_Create(void)
{
    BSWArray_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSWArray_Create

// @f4 0x141cfcfc0
namespace ns_BSWArray_scalar_deleting_dtor {
extern "C" void* NiIntegersExtraData_vftable;
extern "C" void NiFree_NiMemoryDefines(void* ptr);
extern "C" void NiExtraData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" NiIntegersExtraData* BSWArray_scalar_deleting_dtor(NiIntegersExtraData* self, uint32_t flags)
{
    self->vtable = &NiIntegersExtraData_vftable;
    NiFree_NiMemoryDefines(self->unk20);
    self->unk20 = nullptr;
    NiExtraData_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSWArray_scalar_deleting_dtor

// @f4 0x141cfd040  bsmain/BSWArray.h:43
namespace ns_BSWArray_GetRTTI {
class NiRTTI;
class BSWArray;
extern const NiRTTI BSWArray_ms_RTTI;

// src: RTTI identifies the receiver of BSWArray_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSWArray_GetRTTI(const BSWArray*)
{
    return &BSWArray_ms_RTTI;
}
}   // namespace ns_BSWArray_GetRTTI

// @f4 0x141cfd050  bsmain/BSWArray.h:55
namespace ns_BSWArray_Tag {
extern char BSWArray_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSWArray_Tag() const;
};

const void* BGSProcedureRangeExecState::BSWArray_Tag() const
{
    return &BSWArray_TagS;
}
}   // namespace ns_BSWArray_Tag

// @f4 0x142af5910  bsmain/BSWArray.cpp:29
namespace ns_init_BSWArray_TagS {
class BSFixedString;

extern BSFixedString BSWArray_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSWArray_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBSWFixedString()
{
    BSFixedString_ctor_char(&BSWArray_TagS, "BSW");
    atexit_atonexit(atexit_BSWArray_TagS);
}
}   // namespace ns_init_BSWArray_TagS

// @f4 0x142af5940  bsmain/BSWArray.cpp:24
namespace ns_init_BSWArray_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSWArray_ms_RTTI;
extern TypeInfo NiIntegersExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWArray type by name.  src: STRING "BSWArray"
void init_BSWArray_ms_RTTI()
{
    NiRTTI_ctor(&BSWArray_ms_RTTI, "BSWArray", &NiIntegersExtraData_ms_RTTI);
}
}   // namespace ns_init_BSWArray_ms_RTTI

// @f4 0x142bfec40
namespace ns_atexit_BSWArray_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSWArray_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSWArray_TagS() { BSFixedString_dtor(&BSWArray_TagS); }
}   // namespace ns_atexit_BSWArray_TagS
