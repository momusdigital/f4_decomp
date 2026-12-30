// Functions of gamebryo/corelibs/nianimation/NiLightColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/NiBinaryStream.h"
#include "shared/NiTFlags.h"
#include "types/NiStream.h"
#include "types/NiLightColorController.h"
#include "types/NiRTTI.h"

// @f4 0x141c3c200  gamebryo/corelibs/nianimation/NiLightColorController.cpp:136
namespace ns_NiLightColorController_CopyMembers {
struct NiLightColorController;
struct Arg1;

struct NiLightColorController
{
	char pad00[0x50];
	unsigned short m_uFlags;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x50];
	unsigned short u50;
};

void NiPoint3InterpController_CopyMembers();

void NiLightColorController::CopyMembers(Arg1* pkDest)
{
	NiPoint3InterpController_CopyMembers();
	unsigned short u502 = m_uFlags;
	pkDest->u50 = (unsigned short)u502;
}
}   // namespace ns_NiLightColorController_CopyMembers

// @f4 0x141c3c230  gamebryo/corelibs/nianimation/NiLightColorController.cpp:148
namespace ns_NiLightColorController_LoadBinary {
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

// A record with a 2-byte field at +0x50.  src: reasoned name
struct NiLightColorController {
    char unknown000[0x50];
    uint16_t m_uFlags;

    void NiLightColorController_LoadBinary(NiStream& file);
};

void NiPoint3InterpController_LoadBinary(NiLightColorController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiLightColorController::NiLightColorController_LoadBinary(NiStream& kStream)
{
    NiPoint3InterpController_LoadBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkIstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_uFlags, 2);
}
}   // namespace ns_NiLightColorController_LoadBinary

// @f4 0x141c3c280  gamebryo/corelibs/nianimation/NiLightColorController.cpp:155
void NiPoint3InterpController_LinkObject();

void NiLightColorController_LinkObject(void)
{
    NiPoint3InterpController_LinkObject();
    return;
}

// @f4 0x141c3c290  gamebryo/corelibs/nianimation/NiLightColorController.cpp:160
unsigned char NiPoint3InterpController_RegisterStreamables();

bool NiLightColorController_RegisterStreamables()
{
    unsigned char result = NiPoint3InterpController_RegisterStreamables();
    return result != 0;
}

// @f4 0x141c3c2b0  gamebryo/corelibs/nianimation/NiLightColorController.cpp:168
namespace ns_NiLightColorController_SaveBinary {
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

// A record with a 2-byte field at +0x50.  src: reasoned name
struct NiLightColorController {
    char unknown000[0x50];
    uint16_t m_uFlags;

    void NiLightColorController_SaveBinary(NiStream& file);
};

void NiPoint3InterpController_SaveBinary(NiLightColorController* record, NiStream* file);

// Reads the field from the file after the shared setup.
void NiLightColorController::NiLightColorController_SaveBinary(NiStream& kStream)
{
    NiPoint3InterpController_SaveBinary(this, &kStream);
    NiBinaryStream* s = kStream.m_pkOstr;
    s->m_uiAbsoluteCurrentPos += s->Read(&m_uFlags, 2);
}
}   // namespace ns_NiLightColorController_SaveBinary

// @f4 0x141c3c300  gamebryo/corelibs/nianimation/NiLightColorController.cpp:175
namespace ns_NiLightColorController_IsEqual {
class NiLightColorController;
bool NiPoint3InterpController_IsEqual(NiLightColorController* self, NiLightColorController* other);

class NiLightColorController
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual bool IsEqual(NiLightColorController* other);

    bool GetAmbient() const { return (flags & 1) != 0; }

    char pad08[0x50 - 0x8];
    uint8_t flags;   // 0x50
};

bool NiLightColorController::IsEqual(NiLightColorController* pkObject)
{
    if (!NiPoint3InterpController_IsEqual(this, pkObject))
        return false;
    if (GetAmbient() != pkObject->GetAmbient())
        return false;
    return true;
}
}   // namespace ns_NiLightColorController_IsEqual

// @f4 0x141c3c340  gamebryo/corelibs/nianimation/NiLightColorController.cpp:145
namespace ns_NiLightColorController_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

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
    kLightColorController = 0x74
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

class NiPoint3InterpController : public NiObject
{
protected:
    __declspec(nothrow) NiPoint3InterpController();

private:
    char controllerState[64];
};


class NiLightColorController : public NiPoint3InterpController
{
public:
    static NiObject* CreateObject();
    virtual ~NiLightColorController();

private:
    NiLightColorController() : m_uFlags() {}

    NiTFlags<unsigned short, NiLightColorController> m_uFlags;
};

// src: PC_PDB_2019 0x141c3c340
NiObject* NiLightColorController::CreateObject()
{
    AutoMemContext context(kLightColorController);
    return new NiLightColorController;
}
}   // namespace ns_NiLightColorController_CreateObject

// @f4 0x141c3c400  gamebryo/corelibs/nianimation/NiLightColorController.cpp:26
namespace ns_NiLightColorController_ctor {
struct NiLightColorController
{
	void** pVtable;
	char pad08[0x48];
	unsigned short m_uFlags;
};
extern void* NiLightColorController_vftable[];
void NiPoint3InterpController_ctor(NiLightColorController* apThis);

NiLightColorController* NiLightColorController_ctor(NiLightColorController* apThis)
{
	NiPoint3InterpController_ctor(apThis);
	apThis->pVtable = NiLightColorController_vftable;
	apThis->m_uFlags = 0;
	return apThis;
}
}   // namespace ns_NiLightColorController_ctor

// @f4 0x141c3c430  gamebryo/corelibs/nianimation/NiLightColorController.cpp:33
namespace ns_NiLightColorController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiLightColorController
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* m_spInterpolator;
};
extern void* NiLightColorController_vftable[];
void NiTimeController_dtor(NiLightColorController* apThis);

void NiLightColorController_dtor(NiLightColorController* apThis)
{
	apThis->pVtable = NiLightColorController_vftable;
	if (NiRefObject* p48 = apThis->m_spInterpolator)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiLightColorController_dtor

// @f4 0x141c3c610  gamebryo/corelibs/nianimation/NiLightColorController.cpp:120
extern unsigned char str_Ambient[];
extern unsigned char str_Diffuse[];

uint64_t NiLightColorController_GetCtlrID(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x50);
    if ((value1 & 1) != 0) {
        return reinterpret_cast<uintptr_t>(str_Ambient);
    }
    return reinterpret_cast<uintptr_t>(str_Diffuse);
}

// @f4 0x141c3c630  gamebryo/corelibs/nianimation/NiLightColorController.cpp:38
namespace ns_NiLightColorController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiLight_ms_RTTI;
struct NiObjectNET { virtual void slot0(); virtual void DeleteThis(); virtual TypeInfo* getType(); };
struct NiLightColorController { bool NiLightColorController_InterpTargetIsCorrectType(NiObjectNET* object) const; };
// Checks the object's runtime type and its ancestors.
bool NiLightColorController::NiLightColorController_InterpTargetIsCorrectType(NiObjectNET* pkTarget) const {
 if(pkTarget) {
  TypeInfo* type=pkTarget->getType();
  if(type) { do { if(type==&NiLight_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_NiLightColorController_InterpTargetIsCorrectType

// @f4 0x141c3c680  gamebryo/corelibs/nianimation/NiLightColorController.cpp:99
namespace ns_NiLightColorController_GetTargetPoint3Value {
class NiLightColorData
{
public:
    char pad00[0x120];
    float target0[3];
    float target1[3];
};

class NiLightColorController
{
public:
    virtual void GetTargetPoint3Value(NiPoint3& kValue);

private:
    char pad00[0x30];
    NiLightColorData* data;
    char pad40[0x10];
    unsigned short flags;
};

// src: PC_PDB_2019 0x141c3c680
void NiLightColorController::GetTargetPoint3Value(NiPoint3& kValue)
{
    NiLightColorData* lightData = data;
    if (lightData != 0)
    {
        if ((flags & 1) != 0)
        {
            NiPoint3 value;
            value.x = lightData->target0[0];
            value.y = lightData->target0[1];
            value.z = lightData->target0[2];
            kValue = value;
        }
        else
        {
            NiPoint3 value;
            value.x = lightData->target1[0];
            value.y = lightData->target1[1];
            value.z = lightData->target1[2];
            kValue = value;
        }
    }
}
}   // namespace ns_NiLightColorController_GetTargetPoint3Value

// @f4 0x141c3c6f0  gamebryo/corelibs/nianimation/NiLightColorController.cpp:145
void NiLightColorController_CreateObject();

void CreateNS_NiLightColorController_Create(void)
{
    NiLightColorController_CreateObject();
    return;
}

// @f4 0x141c3c700  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLightColorController {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLightColorController(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLightColorController

// @f4 0x141c3c720  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamSave<NiTFlags<uint16_t, NiLightColorController>>(NiBinaryStream& stream, NiTFlags<uint16_t, NiLightColorController>* values, uint32_t count)
{
    uint32_t elementSize = sizeof(NiTFlags<uint16_t, NiLightColorController>);
    stream.Write(values, count * elementSize);
}

// @f4 0x141c3c740  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLightColorController {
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

// The reader's stream sits at +0x398.  src: reasoned name
struct Reader {
    char unknown000[0x398];
    NiBinaryStream* stream;

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiLightColorController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiLightColorController(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLightColorController

// @f4 0x141c3c770  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLightColorController {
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

// The reader's stream sits at +0x3a0.  src: reasoned name
struct Reader {
    char unknown000[0x3a0];
    NiBinaryStream* stream;

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiLightColorController(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiLightColorController(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLightColorController

// @f4 0x141c3c7b0
namespace ns_NiPoint3InterpController_dtor {
struct NiInterpolator
{
	virtual ~NiInterpolator() {}
	virtual void DeleteThis() {}
	long m_uiRefCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &m_uiRefCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct NiPoint3InterpController
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t m_pkTarget;
	uint64_t m_spNext;
	NiInterpolator* m_spInterpolator;
};

extern "C" void NiTimeController_dtor(void* param);

void NiPoint3InterpController_dtor(NiPoint3InterpController* container)
{
	NiInterpolator* ptr = container->m_spInterpolator;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_NiPoint3InterpController_dtor

// @f4 0x141c3c7f0
namespace ns_NiLightColorController_scalar_deleting_dtor {
extern const unsigned char NiLightColorController_vftable[]; // NiLightColorController vftable
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);
void NiTimeController_dtor(void* self); // NiTimeController::~NiTimeController // src: PDB 1.10.155

// NiInterpolator intrusive-refcount base. // src: PDB 1.10.155
struct NiInterpolator
{
    virtual void dtr_NiRefObject(); // vtable slot 0
    virtual void DeleteThis();      // vtable slot 1
    volatile long m_uiRefCount;     // +0x08
};

// NiLightColorController, only the fields this destructor touches. // src: PDB 1.10.155
struct NiLightColorController
{
    const unsigned char* vftable;      // +0x00
    char pad[0x40];                    // +0x08..+0x47
    NiInterpolator* m_spInterpolator;  // +0x48
};

// NiLightColorController::`scalar deleting destructor' // src: PDB 1.10.155
NiLightColorController* NiLightColorController_scalar_deleting_dtor(NiLightColorController* thisObj, int flags)
{
    thisObj->vftable = NiLightColorController_vftable;

    NiInterpolator* interpolator = thisObj->m_spInterpolator;
    if (interpolator != nullptr && _InterlockedDecrement(&interpolator->m_uiRefCount) == 0)
        interpolator->DeleteThis();

    NiTimeController_dtor(thisObj);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisObj, false);
    }

    return thisObj;
}
}   // namespace ns_NiLightColorController_scalar_deleting_dtor

// @f4 0x141c3c8b0  gamebryo/corelibs/nianimation/NiLightColorController.h:27
namespace ns_NiLightColorController_GetRTTI {
extern const NiRTTI NiLightColorController_ms_RTTI;

class NiLightColorController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightColorController::GetRTTI() const
{
    return &NiLightColorController_ms_RTTI;
}
}   // namespace ns_NiLightColorController_GetRTTI

// @f4 0x141c3c8c0  gamebryo/corelibs/nianimation/NiLightColorController.inl:17
// An object with 16-bit flags at +0x50.  src: reasoned name
struct Flags {
    char unknown000[0x50];
    uint16_t bits;

    void NiLightColorController_SetAmbient(bool on);
};

// Turns flag 0x1 on or off.
void Flags::NiLightColorController_SetAmbient(bool on)
{
    if (on)
        bits |= 0x1;
    else
        bits &= ~0x1;
}

// @f4 0x141c3c8e0  gamebryo/corelibs/nimain/niflags.h:43
// src: REASONED sets or clears the bits selected by the caller.
void UpdateWordBitsAt0(uint16_t* fields, bool enabled, uint16_t mask) {
    if (enabled) {
        fields[0] |= mask;
    } else {
        fields[0] &= ~mask;
    }
}

// @f4 0x141c3c900  gamebryo/corelibs/nianimation/NiLightColorController.h:31
// An object carrying a word of option bits.  src: reasoned name
struct FlaggedObject {
    unsigned char unknown00[0x50];
    uint16_t flags;  // +0x50
};

// Sets or clears the given bits.  src: reasoned name
void FlaggedObject_SetBits(FlaggedObject* self, bool aSet, uint16_t aBits)
{
    if (aSet)
        self->flags |= aBits;
    else
        self->flags &= ~aBits;
}

// @f4 0x142af1880  gamebryo/corelibs/nianimation/NiLightColorController.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightColorController_ms_RTTI;
extern TypeInfo NiPoint3InterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightColorController type by name.  src: STRING "NiLightColorController"
void init_NiLightColorController_ms_RTTI()
{
    NiRTTI_ctor(&NiLightColorController_ms_RTTI, "NiLightColorController", &NiPoint3InterpController_ms_RTTI);
}
