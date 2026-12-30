// Functions of bsmain/BSBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include "types/NiStream.h"
#include "NiPoint3.h"

// @f4 0x141cd76e0  bsmain/BSBound.cpp:39
namespace ns_BSBound_CreateClone {
class BSBound;

BSBound* BSBound_CreateClone(BSBound* self)
{
    return self;
}
}   // namespace ns_BSBound_CreateClone

// @f4 0x141cd76f0  bsmain/BSBound.cpp:48
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

struct Arg1
{
	char pad00[0x18];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
};

void NiExtraData_CopyMembers();

void BSBound_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiExtraData_CopyMembers();
	apArg1->u18 = apThis->u18;
	apArg1->u1c = apThis->u1c;
	apArg1->u20 = apThis->u20;
	apArg1->u24 = apThis->u24;
	apArg1->u28 = apThis->u28;
	unsigned int u2c2 = apThis->u2c;
	apArg1->u2c = u2c2;
}

// @f4 0x141cd7740  bsmain/BSBound.cpp:63
namespace ns_BSBound_LoadBinary {
// Reads a bound extra data: its base data, then its center and its dimensions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (BSBound); its fields as the NIF format names them (NifTools nif.xml).
class BSBound : public NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    NiPoint3 center;
    NiPoint3 dimensions;
};

void BSBound::LoadBinary(NiStream& arStream)
{
    NiExtraData::LoadBinary(arStream);
    center.LoadBinary(arStream);
    dimensions.LoadBinary(arStream);
}
}   // namespace ns_BSBound_LoadBinary

// @f4 0x141cd7780  bsmain/BSBound.cpp:75
void NiExtraData_LinkObject();

void BSBound_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141cd7790  bsmain/BSBound.cpp:87
unsigned char NiExtraData_RegisterStreamables();

bool BSBound_RegisterStreamables()
{
    unsigned char result = NiExtraData_RegisterStreamables();
    return result == 0;
}

// @f4 0x141cd77b0  bsmain/BSBound.cpp:96
uint64_t NiExtraData_SaveBinary();
uint64_t NiPoint3_SaveBinary(uint64_t, uint64_t);

uint64_t BSBound_SaveBinary(uint64_t self, uint64_t arStream)
{
    NiExtraData_SaveBinary();
    NiPoint3_SaveBinary(self + 0x18, arStream);
    return NiPoint3_SaveBinary(self + 0x24, arStream);
}

// @f4 0x141cd7880  bsmain/BSBound.cpp:127
namespace ns_BSBound_CreateObject {
extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* NiExtraData_SetName(void*, void*);
void* BSBound_ctor(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void* BSBound_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = BSBound_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    NiExtraData_SetName(value5, BSFixedString_QEmptyString_empty);
    return value5;
}
}   // namespace ns_BSBound_CreateObject

// @f4 0x141cd7920  bsmain/BSBound.cpp:163
namespace ns_BSBound_Find {
// twin propagate: copied from matched 0x141cc6d00 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x141cd7920 (BSBound* BSBound::Find(const NiObjectNET*))
struct RTTIEntry
{
    void*      data;
    RTTIEntry* next;
};

struct NiObjectNET;
struct NiFixedName;

extern RTTIEntry BSBound_ms_RTTI;
extern NiFixedName BSBound_TagS;

struct BSBound
{
    virtual void*      Unknown0();
    virtual void*      DeleteThis() throw();
    virtual RTTIEntry* GetList();
};

BSBound* NiObjectNET_GetExtraData(NiObjectNET* object, NiFixedName* name) throw();

inline bool HasEntry(BSBound* owner)
{
    RTTIEntry* entry = owner->GetList();
    if (entry != nullptr)
    {
        do
        {
            if (entry == &BSBound_ms_RTTI)
                return true;
            entry = entry->next;
        } while (entry);
    }
    return false;
}

inline BSBound* DynamicCast(BSBound* owner)
{
    if (!owner)
        return 0;
    return HasEntry(owner) ? owner : 0;
}

BSBound* BSBound_Find(NiObjectNET* apObject)
{
    BSBound* result = 0;

    if (apObject)
        result = DynamicCast(NiObjectNET_GetExtraData(apObject, &BSBound_TagS));

    return result;
}
}   // namespace ns_BSBound_Find

// @f4 0x141cd79a0  bsmain/BSBound.cpp:135
namespace ns_CreateNS_BSBound_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBound_CreateObject();

void CreateNS_BSBound_Create(void)
{
    BSBound_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSBound_Create

// @f4 0x141cd79b0  bsmain/BSBound.h:57
namespace ns_BSBound_ctor {
// The bounding volume constructed here.  src: RTTI (BSBound)
struct BSBound {
    void* vtable;      // +0x00
    char pad08[0x10];
    float minX;        // +0x18
    float minY;        // +0x1c
    float minZ;        // +0x20
    float maxX;        // +0x24
    float maxY;        // +0x28
    float maxZ;        // +0x2c
};

// BSBound vtable.  src: RTTI
extern "C" void* BSBound_vftable[];

// The bound name passed to the base constructor.  src: reasoned name
extern "C" char BSBound_TagS[];

// The unit-extent values.  src: reasoned name
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

void NiExtraData_ctor_BSFixedString(void* self, void* name);

// Constructs a unit bounding box.  src: reasoned name
BSBound* BSBound_ctor(BSBound* self)
{
    NiExtraData_ctor_BSFixedString(self, BSBound_TagS);
    self->vtable = BSBound_vftable;

    self->minX = NiPoint3_ZERO;
    self->minY = NiPoint3_ZERO_y;
    self->minZ = NiPoint3_ZERO_z;
    self->maxX = NiPoint3_ZERO;
    self->maxY = NiPoint3_ZERO_y;
    self->maxZ = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_BSBound_ctor

// @f4 0x141cd7a40
namespace ns_BSBound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiExtraData_dtor(void*, int);

void* BSBound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiExtraData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSBound_scalar_deleting_dtor

// @f4 0x141cd7ac0  bsmain/BSBound.h:50
namespace ns_BSBound_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBound_ms_RTTI;

class BSBound {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBound::GetRTTI() const
{
    return &BSBound_ms_RTTI;
}
}   // namespace ns_BSBound_GetRTTI

// @f4 0x141cd7ad0  bsmain/BSBound.h:97
class BSBound;

bool BSBound_KeepForExport(const BSBound*)
{
    return true;
}

// @f4 0x141cd7ae0  bsmain/BSBound.h:65
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void BSBound_SetCenter(TargetStruct* dest, SourceStruct* src)
{
    dest->unk18 = src->unk00;
    dest->unk1c = src->unk04;
    dest->unk20 = src->unk08;
}

// @f4 0x141cd7b00  bsmain/BSBound.h:69
// src: REASONED copies the observed fields in order.
void CopyDword0To24And4To28And8To2C(uint32_t* dest, const uint32_t* src) {
    dest[9] = src[0];
    dest[10] = src[1];
    dest[11] = src[2];
}

// @f4 0x142af4d80  bsmain/BSBound.cpp:29
namespace ns_init_BSBound_TagS {
class BSFixedString;

extern BSFixedString BSBound_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSBound_TagS();

// src: The initializer's string literal supplies the name.
void InitializeBBXFixedString()
{
    BSFixedString_ctor_char(&BSBound_TagS, "BBX");
    atexit_atonexit(atexit_BSBound_TagS);
}
}   // namespace ns_init_BSBound_TagS

// @f4 0x142af4db0  bsmain/BSBound.cpp:24
namespace ns_init_BSBound_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBound_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBound type by name.  src: STRING "BSBound"
void init_BSBound_ms_RTTI()
{
    NiRTTI_ctor(&BSBound_ms_RTTI, "BSBound", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSBound_ms_RTTI

// @f4 0x142bfe730
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSBound_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSBound_TagS() { BSFixedString_dtor(&BSBound_TagS); }
