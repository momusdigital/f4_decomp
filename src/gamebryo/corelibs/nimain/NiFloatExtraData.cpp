// Functions of gamebryo/corelibs/nimain/NiFloatExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <new>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"

// @f4 0x141bd1350  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:29
extern "C" {
    void NiExtraData_CopyMembers(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void NiFloatExtraData_CopyMembers(TargetObject* self, SourceObject* source) {
    NiExtraData_CopyMembers(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}

// @f4 0x141bd1380  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:42
namespace ns_NiFloatExtraData_LoadBinary {
// Reads float extra data: its base data, then its float.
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

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void LoadBinary(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);
    kStream.istr->Read(&floatData, sizeof(floatData));
}
}   // namespace ns_NiFloatExtraData_LoadBinary

// @f4 0x141bd13d0  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:48
void NiExtraData_LinkObject();

void NiFloatExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141bd13e0  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:53
void NiExtraData_RegisterStreamables();

void NiFloatExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141bd13f0  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:58
// Writes float extra data: its base data, then its float.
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

// src: RTTI (NiFloatExtraData); the field as the NIF format names it (NifTools nif.xml).
class NiFloatExtraData : public NiExtraData
{
public:
    void SaveBinary(NiStream& stream);

    float floatData;
};

void NiFloatExtraData::SaveBinary(NiStream& stream)
{
    NiExtraData::SaveBinary(stream);
    stream.ostr->Write(&floatData, sizeof(floatData));
}

// @f4 0x141bd1520  gamebryo/corelibs/nimain/NiFloatExtraData.inl:18
namespace ns_NiFloatExtraData_ctor {
// The constructor of NiFloatExtraData: builds the base part, sets its own vtable and clears the 32-bit value at +0x18.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141b965e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiExtraData_ctor(); }
    virtual ~Base();

    void NiExtraData_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// src: RTTI
class NiFloatExtraData : public Base {
public:
    NiFloatExtraData();
    virtual ~NiFloatExtraData();

    uint32_t value;  // 18
};

NiFloatExtraData::NiFloatExtraData() : value(0)
{
}
}   // namespace ns_NiFloatExtraData_ctor

// @f4 0x141bd1560
namespace ns_NiFloatExtraData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiExtraData_dtor(void* object);

// src: RTTI (NiFloatExtraData, vtable slot 0 is its scalar deleting destructor)
class NiFloatExtraData
{
public:
	virtual ~NiFloatExtraData() { NiExtraData_dtor(this); }

	void* NiFloatExtraData_scalar_deleting_dtor(unsigned int flags);
};

void* NiFloatExtraData::NiFloatExtraData_scalar_deleting_dtor(unsigned int flags)
{
	this->NiFloatExtraData::~NiFloatExtraData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiFloatExtraData_scalar_deleting_dtor

// @f4 0x141bd15c0  gamebryo/corelibs/nimain/NiFloatExtraData.h:23
namespace ns_NiFloatExtraData_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiFloatExtraData_ms_RTTI;

class NiFloatExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiFloatExtraData::GetRTTI() const
{
    return &NiFloatExtraData_ms_RTTI;
}
}   // namespace ns_NiFloatExtraData_GetRTTI

// @f4 0x142aeff00  gamebryo/corelibs/nimain/NiFloatExtraData.cpp:19
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiFloatExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiFloatExtraData type by name.  src: STRING "NiFloatExtraData"
void init_NiFloatExtraData_ms_RTTI()
{
    NiRTTI_ctor(&NiFloatExtraData_ms_RTTI, "NiFloatExtraData", &NiExtraData_ms_RTTI);
}
