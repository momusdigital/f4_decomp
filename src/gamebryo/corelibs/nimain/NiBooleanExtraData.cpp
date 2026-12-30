// Functions of gamebryo/corelibs/nimain/NiBooleanExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "shared/NiBinaryStream.h"
#include "NiExtraData.h"
#include "types/NiRTTI.h"

// @f4 0x141bd0330  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:30
namespace ns_NiBooleanExtraData_CopyMembers {
struct NiBooleanExtraData;
struct Arg1;

struct NiBooleanExtraData
{
	char pad00[0x18];
	unsigned char m_bValue;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x18];
	unsigned char u18;
};

void NiExtraData_CopyMembers();

void NiBooleanExtraData::CopyMembers(Arg1* pDest)
{
	NiExtraData_CopyMembers();
	unsigned char u182 = m_bValue;
	pDest->u18 = (unsigned char)u182;
}
}   // namespace ns_NiBooleanExtraData_CopyMembers

// @f4 0x141bd0360  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:43
namespace ns_NiBooleanExtraData_LoadBinary {
// Reads boolean extra data: its base data, then its value, stored as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); LoadBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_LoadBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    uint8_t bValue;
    kStream.istr->Read(&bValue, sizeof(bValue));
    booleanData = bValue != 0;
}
}   // namespace ns_NiBooleanExtraData_LoadBinary

// @f4 0x141bd03b0  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:51
void NiExtraData_LinkObject();

void NiBooleanExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd03c0  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:56
void NiExtraData_RegisterStreamables();

void NiBooleanExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd03d0  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:61
namespace ns_NiBooleanExtraData_SaveBinary {
// Writes boolean extra data: its base data, then its value as one byte.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiExtraData); SaveBinary is its name in the shared symbol map.
class NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    unsigned char unknown000[0x18];
};

// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiBooleanExtraData : public NiExtraData
{
public:
    void NiBooleanExtraData_SaveBinary(NiStream& stream);

    bool booleanData;
};

void NiBooleanExtraData::NiBooleanExtraData_SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);
    uint8_t bValue = booleanData;
    kStream.ostr->Write(&bValue, sizeof(bValue));
}
}   // namespace ns_NiBooleanExtraData_SaveBinary

// @f4 0x141bd0420  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:68
namespace ns_NiBooleanExtraData_IsEqual {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiBooleanExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Boolean Data).
class NiBooleanExtraData : public NiExtraData
{
public:
    bool NiBooleanExtraData_IsEqual(NiObject* object);

    bool booleanData;   // 018
};

bool NiBooleanExtraData::NiBooleanExtraData_IsEqual(NiObject* pObject)
{
    if (!pObject)
        return false;
    if (booleanData != static_cast<NiBooleanExtraData*>(pObject)->booleanData)
        return false;
    return true;
}
}   // namespace ns_NiBooleanExtraData_IsEqual

// @f4 0x141bd0500  gamebryo/corelibs/nimain/NiBooleanExtraData.inl:18
namespace ns_NiBooleanExtraData_ctor {
struct NiBooleanExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned char m_bValue;
};
extern void* NiBooleanExtraData_vftable[];
void NiExtraData_ctor(NiBooleanExtraData* apThis);

NiBooleanExtraData* NiBooleanExtraData_ctor(NiBooleanExtraData* apThis)
{
	NiExtraData_ctor(apThis);
	apThis->pVtable = NiBooleanExtraData_vftable;
	apThis->m_bValue = 0;
	return apThis;
}
}   // namespace ns_NiBooleanExtraData_ctor

// @f4 0x141bd0540
namespace ns_NiBooleanExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiBooleanExtraData, vtable slot 0 is its scalar deleting destructor)
class NiBooleanExtraData
{
public:
	virtual ~NiBooleanExtraData() { NiExtraData_dtor(this); }

	void* NiBooleanExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* NiBooleanExtraData::NiBooleanExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBooleanExtraData::~NiBooleanExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiBooleanExtraData_scalar_deleting_dtor

// @f4 0x141bd05a0  gamebryo/corelibs/nimain/NiBooleanExtraData.h:23
namespace ns_NiBooleanExtraData_GetRTTI {
extern const NiRTTI NiBooleanExtraData_ms_RTTI;

class NiBooleanExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBooleanExtraData::GetRTTI() const
{
    return &NiBooleanExtraData_ms_RTTI;
}
}   // namespace ns_NiBooleanExtraData_GetRTTI

// @f4 0x142aefe50  gamebryo/corelibs/nimain/NiBooleanExtraData.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBooleanExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBooleanExtraData type by name.  src: STRING "NiBooleanExtraData"
void init_NiBooleanExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiBooleanExtraData_ms_RTTI, "NiBooleanExtraData", &NiExtraData_ms_RTTI);
}
