// Functions of gamebryo/corelibs/nianimation/NiBlendBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiObject.h"

// @f4 0x141c31370  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:159
namespace ns_NiBlendBoolInterpolator_CopyMembers {
struct NiBlendBoolInterpolator;
struct Arg1;

struct NiBlendBoolInterpolator
{
	char pad00[0x48];
	unsigned char m_bBoolValue;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x48];
	unsigned char u48;
};

void NiBlendInterpolator_CopyMembers();

void NiBlendBoolInterpolator::CopyMembers(Arg1* pkDest)
{
	NiBlendInterpolator_CopyMembers();
	unsigned char u482 = m_bBoolValue;
	pkDest->u48 = (unsigned char)u482;
}
}   // namespace ns_NiBlendBoolInterpolator_CopyMembers

// @f4 0x141c313a0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:172
namespace ns_NiBlendBoolInterpolator_LoadBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x398.  src: reasoned name
struct NiStream {
    char unknown000[0x398];
    NiBinaryStream* m_pkIstr;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct NiBlendBoolInterpolator {
    char unknown000[0x48];
    uint8_t m_bBoolValue;

    void NiBlendBoolInterpolator_LoadBinary(NiStream& file);
};

void NiBlendInterpolator_LoadBinary(NiBlendBoolInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBlendBoolInterpolator::NiBlendBoolInterpolator_LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_bBoolValue, 1);
}
}   // namespace ns_NiBlendBoolInterpolator_LoadBinary

// @f4 0x141c313f0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:179
void NiBlendInterpolator_LinkObject();

void NiBlendBoolInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}

// @f4 0x141c31400  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:184
void NiBlendInterpolator_RegisterStreamables();

void NiBlendBoolInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}

// @f4 0x141c31410  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:189
namespace ns_NiBlendBoolInterpolator_SaveBinary {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct NiStream {
    char unknown000[0x3a0];
    NiBinaryStream* m_pkOstr;
};

// A record with a 1-byte field at +0x48.  src: reasoned name
struct NiBlendBoolInterpolator {
    char unknown000[0x48];
    uint8_t m_bBoolValue;

    void NiBlendBoolInterpolator_SaveBinary(NiStream& file);
};

void NiBlendInterpolator_SaveBinary(NiBlendBoolInterpolator* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiBlendBoolInterpolator::NiBlendBoolInterpolator_SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_bBoolValue, 1);
}
}   // namespace ns_NiBlendBoolInterpolator_SaveBinary

// @f4 0x141c31460  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:196
namespace ns_NiBlendBoolInterpolator_IsEqual {
// Equal when the base comparison holds and the two values match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;


// src: RTTI (NiBlendInterpolator)
class NiBlendInterpolator : public NiObject
{
public:
    bool NiBlendInterpolator_IsEqual(NiObject* object);   // NiBlendInterpolator::IsEqual, the base class's own

    unsigned char unknown010[0x38];
};

// src: RTTI (NiBlendBoolInterpolator); the value named in our own words.
class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    bool NiBlendBoolInterpolator_IsEqual(NiObject* object);

    bool value;
};

bool NiBlendBoolInterpolator::NiBlendBoolInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::NiBlendInterpolator_IsEqual(pkObject))
        return false;
    NiBlendBoolInterpolator* other = static_cast<NiBlendBoolInterpolator*>(pkObject);
    if (value != other->value)
        return false;
    return true;
}
}   // namespace ns_NiBlendBoolInterpolator_IsEqual

// @f4 0x141c314a0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:169
namespace ns_NiBlendBoolInterpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char NiInterpolator_INVALID_BOOL;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kBlendBoolInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiBlendInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiBlendInterpolator();

private:
    char interpolatorState[56];
};

class NiBlendBoolInterpolator : public NiBlendInterpolator
{
public:
    static NiObject* CreateObject();
    virtual ~NiBlendBoolInterpolator();

private:
    NiBlendBoolInterpolator() : m_bBoolValue(NiInterpolator_INVALID_BOOL) {}

    unsigned char m_bBoolValue;
};

// src: PC_PDB_2019 0x141c314a0
NiObject* NiBlendBoolInterpolator::CreateObject()
{
    AutoMemContext context(kBlendBoolInterpolator);
    return new NiBlendBoolInterpolator;
}
}   // namespace ns_NiBlendBoolInterpolator_CreateObject

// @f4 0x141c31560  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:28
namespace ns_NiBlendBoolInterpolator_ctor_bool {
struct NiBlendBoolInterpolator;

struct NiBlendBoolInterpolator
{
	void** pVtable;
	char pad08[0x40];
	unsigned char m_bBoolValue;
};

extern unsigned char NiInterpolator_INVALID_BOOL;
extern void* NiBlendBoolInterpolator_vftable[];
void NiBlendInterpolator_ctor_bool();

NiBlendBoolInterpolator* NiBlendBoolInterpolator_ctor_bool(NiBlendBoolInterpolator* apThis)
{
	NiBlendInterpolator_ctor_bool();
	apThis->pVtable = NiBlendBoolInterpolator_vftable;
	apThis->m_bBoolValue = (unsigned char)NiInterpolator_INVALID_BOOL;
	return apThis;
}
}   // namespace ns_NiBlendBoolInterpolator_ctor_bool

// @f4 0x141c31650  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:37
class NiBlendBoolInterpolator;

bool NiBlendBoolInterpolator_IsBoolValueSupported(const NiBlendBoolInterpolator*)
{
    return true;
}

// @f4 0x141c31660  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:33
namespace ns_NiBlendBoolInterpolator_ctor {
struct NiBlendBoolInterpolator;

struct NiBlendBoolInterpolator
{
	void** pVtable;
	char pad08[0x40];
	unsigned char m_bBoolValue;
};

extern unsigned char NiInterpolator_INVALID_BOOL;
extern void* NiBlendBoolInterpolator_vftable[];
void NiBlendInterpolator_ctor();

NiBlendBoolInterpolator* NiBlendBoolInterpolator_ctor(NiBlendBoolInterpolator* apThis)
{
	NiBlendInterpolator_ctor();
	apThis->pVtable = NiBlendBoolInterpolator_vftable;
	apThis->m_bBoolValue = (unsigned char)NiInterpolator_INVALID_BOOL;
	return apThis;
}
}   // namespace ns_NiBlendBoolInterpolator_ctor

// @f4 0x141c316a0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:43
// NiBlendBoolInterpolator_InterpolatorIsCorrectType: calls virtual function 46 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner_141c316a0 {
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
    virtual void Unk2E();  // 170
};

struct Object_141c316a0 {
    uint64_t unk00;  // 00

    void NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object);
};

void Object_141c316a0::NiBlendBoolInterpolator_InterpolatorIsCorrectType(Inner_141c316a0* a_object)
{
    a_object->Unk2E();
}

// @f4 0x141c318b0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:169
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBlendBoolInterpolator_CreateObject();

void CreateNS_NiBlendBoolInterpolator_Create(void)
{
    NiBlendBoolInterpolator_CreateObject();
    return;
}

// @f4 0x141c318d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendBoolInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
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

// @f4 0x141c31930  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:24
namespace ns_NiBlendBoolInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBlendBoolInterpolator_ms_RTTI;

class NiBlendBoolInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendBoolInterpolator::GetRTTI() const
{
    return &NiBlendBoolInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendBoolInterpolator_GetRTTI

// @f4 0x141c31940  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:39
void NiInterpolator_Update();

void NiBlendBoolInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c31950  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:42
void NiInterpolator_Update_NiColorA();

void NiBlendBoolInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c31960  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:41
void NiInterpolator_Update_NiPoint3();

void NiBlendBoolInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c31970  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:43
void NiInterpolator_Update_NiQuatTransform();

void NiBlendBoolInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c31980  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.h:40
void NiInterpolator_Update_NiQuaternion();

void NiBlendBoolInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x142af14a0  gamebryo/corelibs/nianimation/NiBlendBoolInterpolator.cpp:21
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendBoolInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendBoolInterpolator type by name.  src: STRING "NiBlendBoolInterpolator"
void init_NiBlendBoolInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendBoolInterpolator_ms_RTTI, "NiBlendBoolInterpolator", &NiBlendInterpolator_ms_RTTI);
}
