// Functions of gamebryo/corelibs/nimain/NiStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/Member18_Object.h"
#include "shared/NiBinaryStream.h"
#include "NiExtraData.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"

// @f4 0x141ba9ed0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:40
namespace ns_NiStringExtraData_CopyMembers {
struct NiStringExtraData;
struct Arg1;

struct NiStringExtraData
{
	char pad00[0x18];
	Member18_Object k18;
    void CopyMembers(Arg1* apArg1);
};


struct Arg1
{
	char pad00[0x18];
	BSFixedString k18;
};

void NiExtraData_CopyMembers();
void BSFixedString_operator_assign(void*, void*);

void NiStringExtraData::CopyMembers(Arg1* pDest)
{
	NiExtraData_CopyMembers();
	BSFixedString_operator_assign(&pDest->k18, &k18);
}
}   // namespace ns_NiStringExtraData_CopyMembers

// @f4 0x141ba9f10  gamebryo/corelibs/nimain/NiStringExtraData.cpp:52
namespace ns_NiStringExtraData_LoadBinary {
// Reads string extra data: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class NiStream
{
public:
    void NiStream_LoadFixedString(BSFixedString& string);   // reads a string of the stream being loaded
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    void NiStringExtraData_LoadBinary(NiStream& stream);

    BSFixedString stringData;
};

void NiStringExtraData::NiStringExtraData_LoadBinary(NiStream& stream)
{
    NiExtraData::LoadBinary(stream);
    stream.NiStream_LoadFixedString(stringData);
}
}   // namespace ns_NiStringExtraData_LoadBinary

// @f4 0x141ba9f50  gamebryo/corelibs/nimain/NiStringExtraData.cpp:58
void NiExtraData_LinkObject();

void NiStringExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141ba9f60  gamebryo/corelibs/nimain/NiStringExtraData.cpp:63
namespace ns_NiStringExtraData_RegisterStreamables {
// Registers string extra data with the stream: its base data, then its string.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;



// src: RTTI (NiExtraData)
class NiExtraData : public NiObject
{
public:
    bool NiExtraData_RegisterStreamables(NiStream& stream);   // NiExtraData::RegisterStreamables, the base class's own
};

// src: RTTI (NiStringExtraData); the string field as the NIF format names it (NifTools nif.xml).
class NiStringExtraData : public NiExtraData
{
public:
    bool NiStringExtraData_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x8];
    BSFixedString stringData;
};

bool NiStringExtraData::NiStringExtraData_RegisterStreamables(NiStream& stream)
{
    if (!NiExtraData::NiExtraData_RegisterStreamables(stream))
        return false;
    stream.RegisterFixedString(stringData);
    return true;
}
}   // namespace ns_NiStringExtraData_RegisterStreamables

// @f4 0x141ba9fb0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:73
uint64_t NiExtraData_SaveBinary();
uint64_t NiStream_SaveFixedString(uint64_t, uint64_t);

uint64_t NiStringExtraData_SaveBinary(uint64_t self, uint64_t stream)
{
    NiExtraData_SaveBinary();
    return NiStream_SaveFixedString(stream, self + 0x18);
}

// @f4 0x141ba9ff0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:79
namespace ns_NiStringExtraData_IsEqual {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiStringExtraData); the field as the NIF format names it (src: nif.xml (NifTools), String Data).
class NiStringExtraData : public NiExtraData
{
public:
    bool NiStringExtraData_IsEqual(NiObject* object);

    BSFixedString stringData;   // 018
};

bool NiStringExtraData::NiStringExtraData_IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;
    if (stringData.pData != static_cast<NiStringExtraData*>(pObject)->stringData.pData)
        return false;
    return true;
}
}   // namespace ns_NiStringExtraData_IsEqual

// @f4 0x141baa0d0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:23
namespace ns_NiStringExtraData_ctor_BSFixedString {
// src: PDB 1.10.155
struct NiExtraData {
    void* vtable;
    uint32_t refCount;
    uint32_t pad0C;
    BSFixedString m_kName;
};

extern const unsigned char NiStringExtraData_vftable[];

void* NiExtraData_ctor(void*);
void* BSFixedString_ctor(void*);
void* BSFixedString_operator_assign(void*, const void*);

// src: PDB 1.10.155
struct NiStringExtraData : NiExtraData {
    BSFixedString m_kString;

    NiStringExtraData(const BSFixedString* kString);
};

// src: PDB 1.10.155
NiStringExtraData::NiStringExtraData(const BSFixedString* kString)
{
    NiExtraData_ctor(this);
    *(const void**)this = NiStringExtraData_vftable;
    BSFixedString_ctor(&this->m_kString);
    BSFixedString_operator_assign(&this->m_kString, kString);
}
}   // namespace ns_NiStringExtraData_ctor_BSFixedString

// @f4 0x141baa150  gamebryo/corelibs/nimain/NiStringExtraData.inl:18
namespace ns_NiStringExtraData_ctor {
// The vtable installed by the string-extra-data constructor.  src: RTTI
extern "C" char NiStringExtraData_vftable[];   // ??_7NiStringExtraData@@6B@

// The base constructor and the string member constructor.  src: reasoned name
extern "C" void NiExtraData_ctor(void* self);
extern "C" void BSFixedString_ctor(void* member);

// A string-valued extra data block.  src: RTTI (class key)
struct NiStringExtraData {
    void* m_vptr;            // 0x00
    uint8_t m_pad08[0x10];   // 0x08
    void* m_pString;         // 0x18
};

// Builds the extra-data block and its string member.  src: reasoned name
NiStringExtraData* NiStringExtraData_ctor(NiStringExtraData* self)
{
    NiExtraData_ctor(self);
    self->m_vptr = NiStringExtraData_vftable;
    BSFixedString_ctor(&self->m_pString);
    return self;
}
}   // namespace ns_NiStringExtraData_ctor

// @f4 0x141baa180  gamebryo/corelibs/nimain/NiStringExtraData.inl:22
namespace ns_NiStringExtraData_dtor {
void BSFixedString_dtor(void* string) throw();
void NiExtraData_dtor(void* extraData) throw();

// BSFixedString as a member destructor sees it.  src: modding community
struct BSFixedString {
    ~BSFixedString() throw() { BSFixedString_dtor(this); }

    const char* data;
};


// src: RTTI
class NiStringExtraData : public NiExtraData {
public:
    virtual ~NiStringExtraData() throw();

    BSFixedString value;  // 18
};

// src: RTTI (class); releases the string, then the NiExtraData base
NiStringExtraData::~NiStringExtraData() throw()
{
}
}   // namespace ns_NiStringExtraData_dtor

// @f4 0x141baa1b0
namespace ns_NiStringExtraData_scalar_deleting_dtor {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* pool, int* initFlag);
void MemoryManager_Deallocate(LocalMemoryManager* pool, void* block, int flags);
void BSFixedString_dtor(void** str);       // BSFixedString destructor
void NiExtraData_dtor(void* extraData); // NiExtraData destructor

extern const void* const NiStringExtraData_vftable[]; // NiStringExtraData::`vftable'

// src: RTTI NiStringExtraData
struct NiStringExtraData {
    const void* const* vtable;
    uint32_t refCount;
    void* name;
    void* value;
};

// src: RTTI NiStringExtraData (scalar deleting destructor)
NiStringExtraData* NiStringExtraData_ScalarDelete(NiStringExtraData* data, unsigned int flags)
{
    data->vtable = NiStringExtraData_vftable;
    BSFixedString_dtor(&data->value);
    NiExtraData_dtor(data);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
    }
    return data;
}
}   // namespace ns_NiStringExtraData_scalar_deleting_dtor

// @f4 0x141baa220  gamebryo/corelibs/nimain/NiStringExtraData.h:23
namespace ns_NiStringExtraData_GetRTTI {
extern const NiRTTI NiStringExtraData_ms_RTTI;

class NiStringExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiStringExtraData::GetRTTI() const
{
    return &NiStringExtraData_ms_RTTI;
}
}   // namespace ns_NiStringExtraData_GetRTTI

// @f4 0x142aeeee0  gamebryo/corelibs/nimain/NiStringExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiStringExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiStringExtraData type by name.  src: STRING "NiStringExtraData"
void init_NiStringExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiStringExtraData_ms_RTTI, "NiStringExtraData", &NiExtraData_ms_RTTI);
}
