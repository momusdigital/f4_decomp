// Functions of gamebryo/corelibs/nianimation/NiBlendFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"

// @f4 0x141c251b0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:145
// The helper initializes the destination object before its slot is copied.  src: reasoned name from call graph
extern "C" void NiBlendInterpolator_CopyMembers(void* destination, void* source);

// Both arguments point at objects carrying a 32-bit slot at offset 0x48.
struct SlotHolder {
    char before[0x48];
    int slot;
};

// Copies the slot from the source object into the destination object.
int NiBlendFloatInterpolator_CopyMembers(SlotHolder* source, SlotHolder* destination) {
    NiBlendInterpolator_CopyMembers(source, destination);
    int value = source->slot;
    destination->slot = value;
    return value;
}

// @f4 0x141c251e0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:158
namespace ns_NiBlendFloatInterpolator_LoadBinary {
// Reads a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).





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

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void LoadBinary(NiStream& stream);   // NiBlendInterpolator::LoadBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void LoadBinary(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);
    kStream.istr->Read(&value, sizeof(value));
}
}   // namespace ns_NiBlendFloatInterpolator_LoadBinary

// @f4 0x141c25230  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:165
void NiBlendInterpolator_LinkObject();

void NiBlendFloatInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c25240  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:170
void NiBlendInterpolator_RegisterStreamables();

void NiBlendFloatInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c25250  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:175
namespace ns_NiBlendFloatInterpolator_SaveBinary {
// Writes a float blend interpolator: its base data, then its value.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).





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

// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    void SaveBinary(NiStream& stream);   // NiBlendInterpolator::SaveBinary, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendFloatInterpolator); the value as the NIF format names it (NifTools nif.xml).
class NiBlendFloatInterpolator : public NiBlendInterpolator
{
public:
    void SaveBinary(NiStream& stream);

    float value;
};

void NiBlendFloatInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);
    kStream.ostr->Write(&value, sizeof(value));
}
}   // namespace ns_NiBlendFloatInterpolator_SaveBinary

// @f4 0x141c253a0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:28
uint64_t NiBlendInterpolator_ctor_bool();

extern unsigned char NiBlendFloatInterpolator_vftable[];
extern float NiInterpolator_INVALID_FLOAT;

uint64_t NiBlendFloatInterpolator_ctor_bool(uint64_t self)
{
    NiBlendInterpolator_ctor_bool();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiBlendFloatInterpolator_vftable);
    const float value3 = NiInterpolator_INVALID_FLOAT;
    *reinterpret_cast<float*>(self + 0x48) = value3;
    return self;
}

// @f4 0x141c253e0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:116
class NiObjectNET;

// src: RTTI (.?AVNiBlendFloatInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct NiBlendFloatInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool NiBlendFloatInterpolator_StoreSingleValue(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(NiBlendFloatInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool NiBlendFloatInterpolator_BlendValues(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 44, overridden by NiBlendFloatInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(NiBlendFloatInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, float& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = NiBlendFloatInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = NiBlendFloatInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}

// @f4 0x141c25460  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:37
class NiBlendFloatInterpolator;

bool NiBlendFloatInterpolator_IsFloatValueSupported(const NiBlendFloatInterpolator*)
{
    return true;
}

// @f4 0x141c25470  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:33
uint64_t NiBlendInterpolator_ctor();

extern unsigned char NiBlendFloatInterpolator_vftable[];
extern float NiInterpolator_INVALID_FLOAT;

uint64_t NiBlendFloatInterpolator_ctor(uint64_t self)
{
    NiBlendInterpolator_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiBlendFloatInterpolator_vftable);
    const float value3 = NiInterpolator_INVALID_FLOAT;
    *reinterpret_cast<float*>(self + 0x48) = value3;
    return self;
}

// @f4 0x141c254b0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:43
// NiBlendFloatInterpolator_InterpolatorIsCorrectType: calls virtual function 47 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();  // 178
};

struct Object {
    uint64_t unk00;  // 00

    void NiBlendFloatInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::NiBlendFloatInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk2F();
}

// @f4 0x141c256d0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:155
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendFloatInterpolator_CreateObject();

void CreateNS_NiBlendFloatInterpolator_Create(void)
{
    NiBlendFloatInterpolator_CreateObject();
    return;
}

// @f4 0x141c256f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendFloatInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c25750  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:24
namespace ns_NiBlendFloatInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendFloatInterpolator_ms_RTTI;

class NiBlendFloatInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendFloatInterpolator::GetRTTI() const
{
    return &NiBlendFloatInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendFloatInterpolator_GetRTTI

// @f4 0x141c25760  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:43
void NiInterpolator_Update_NiColorA();

void NiBlendFloatInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c25770  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:42
void NiInterpolator_Update_NiPoint3();

void NiBlendFloatInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c25780  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:44
void NiInterpolator_Update_NiQuatTransform();

void NiBlendFloatInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c25790  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:41
void NiInterpolator_Update_NiQuaternion();

void NiBlendFloatInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c257a0  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.h:40
void NiInterpolator_Update_bool();

void NiBlendFloatInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0c10  gamebryo/corelibs/nianimation/NiBlendFloatInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendFloatInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendFloatInterpolator type by name.  src: STRING "NiBlendFloatInterpolator"
void init_NiBlendFloatInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendFloatInterpolator_ms_RTTI, "NiBlendFloatInterpolator", &NiBlendInterpolator_ms_RTTI);
}
