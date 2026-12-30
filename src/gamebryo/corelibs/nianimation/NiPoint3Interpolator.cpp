// Functions of gamebryo/corelibs/nianimation/NiPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "types/NiCloningProcess.h"
#include "types/NiPosData.h"
#include "types/NiPoint3Interpolator.h"

// @f4 0x141c42a00  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:234
namespace ns_NiPoint3Interpolator_CopyMembers {


class NiPoint3Interpolator;

class NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiPoint3Interpolator*, NiCloningProcess&);

    uint32_t m_kPoint3Value_x;
    uint32_t m_kPoint3Value_y;
    uint32_t m_kPoint3Value_z;
    uint8_t unknown024[0x4];
    NiPointer<NiPosData> m_spPoint3Data;
    uint32_t m_uiLastIdx;
};


// src: PC_PDB_2019 0x141c42a00 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiPoint3Interpolator::CopyMembers(NiPoint3Interpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::CopyMembers(pkDest, kCloning);
    pkDest->m_kPoint3Value_x = this->m_kPoint3Value_x;
    pkDest->m_kPoint3Value_y = this->m_kPoint3Value_y;
    pkDest->m_kPoint3Value_z = this->m_kPoint3Value_z;
    pkDest->m_spPoint3Data = this->m_spPoint3Data;
    pkDest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiPoint3Interpolator_CopyMembers

// @f4 0x141c42a70  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:249
namespace ns_NiPoint3Interpolator_LoadBinary {
uint64_t NiKeyBasedInterpolator_LoadBinary();
uint64_t NiPoint3_LoadBinary(uint64_t, uint64_t);
uint64_t NiStream_ResolveLinkID(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiPoint3Interpolator_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiKeyBasedInterpolator_LoadBinary();
    NiPoint3_LoadBinary(self + 0x18, kStream);
    const uint64_t callResult361 = NiStream_ResolveLinkID(kStream);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (value411 == callResult361) {
        return callResult361;
    } else {
        if (!(callResult361 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult361)->value);
        }
        *reinterpret_cast<uint64_t*>(self + 0x28) = callResult361;
        if (value411 == 0) {
            return callResult361;
        } else {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value411)->value));
            if (atomicValue681 != 0) {
                return callResult361;
            } else {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value411);
                const uint64_t callResult771 = reinterpret_cast<NiRefObject*>(value411)->DeleteThis();
                return callResult771;
            }
        }
    }
}
}   // namespace ns_NiPoint3Interpolator_LoadBinary

// @f4 0x141c42ae0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:257
void NiKeyBasedInterpolator_LinkObject();

void NiPoint3Interpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c42af0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:262
namespace ns_NiPoint3Interpolator_RegisterStreamables {
struct NiPoint3Interpolator;
class NiPosData;

struct NiPoint3Interpolator
{
	char pad00[0x28];
	NiPosData* m_spPoint3Data;
};

class NiPosData
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void RegisterStreamables(unsigned __int64);
};

unsigned char NiKeyBasedInterpolator_RegisterStreamables();

unsigned char NiPoint3Interpolator_RegisterStreamables(NiPoint3Interpolator* apThis, unsigned __int64 kStream)
{
	unsigned char registerStreamables = NiKeyBasedInterpolator_RegisterStreamables();
	if (!(unsigned char)registerStreamables)
	{
	return (unsigned char)registerStreamables;
	}
	NiPosData* p282 = apThis->m_spPoint3Data;
	if (p282)
	{
	p282->RegisterStreamables(kStream);
	}
	return 1;
}
}   // namespace ns_NiPoint3Interpolator_RegisterStreamables

// @f4 0x141c42b40  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:275
namespace ns_NiPoint3Interpolator_SaveBinary {
class NiStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void WriteInterpolatorData(const void* data);
};

class NiPosData;
struct NiPoint3Interpolator {
    char unknown0[0x18];
    float value[3];
    char unknown1[4];
    const NiPosData* keyframeData;

    void SaveBinary(NiStream& stream);
};

void NiKeyBasedInterpolator_SaveBinary(NiPoint3Interpolator* interpolator, NiStream* stream);
void NiPoint3_SaveBinary(float* value, NiStream* stream);

void NiPoint3Interpolator::SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator_SaveBinary(this, &kStream);
    NiPoint3_SaveBinary(value, &kStream);
    kStream.WriteInterpolatorData(keyframeData);
}
}   // namespace ns_NiPoint3Interpolator_SaveBinary

// @f4 0x141c42c10  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:246
namespace ns_NiPoint3Interpolator_CreateObject {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;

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
    kPoint3Interpolator = 0x74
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

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");


template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    NiPoint3Interpolator() : NiKeyBasedInterpolator()
    {
        m_kPoint3Value.x = NiInterpolator_INVALID_POINT3;
        m_kPoint3Value.y = NiInterpolator_INVALID_POINT3_y;
        m_kPoint3Value.z = NiInterpolator_INVALID_POINT3_z;
        m_spPoint3Data = nullptr;
        (&m_uiLastIdx)[0] = 0;
    }

    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiPoint3Interpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c42c10
NiObject* NiPoint3Interpolator::CreateObject()
{
    AutoMemContext context(kPoint3Interpolator);
    return new NiPoint3Interpolator;
}
}   // namespace ns_NiPoint3Interpolator_CreateObject

// @f4 0x141c42cf0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:26
namespace ns_NiPoint3Interpolator_ctor_NiPosData {
uint64_t NiKeyBasedInterpolator_ctor();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char NiPoint3Interpolator_vftable[];
extern float NiInterpolator_INVALID_POINT3;
extern float NiInterpolator_INVALID_POINT3_y;
extern float NiInterpolator_INVALID_POINT3_z;

uint64_t NiPoint3Interpolator_ctor_NiPosData(NiPoint3Interpolator* self, uint64_t pkPoint3Data)
{
    NiKeyBasedInterpolator_ctor();
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self)) = reinterpret_cast<uintptr_t>(NiPoint3Interpolator_vftable);
    const float value3 = NiInterpolator_INVALID_POINT3;
    self->m_kPoint3Value.x = value3;
    const float value5 = NiInterpolator_INVALID_POINT3_y;
    self->m_kPoint3Value.y = value5;
    const float value7 = NiInterpolator_INVALID_POINT3_z;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self) + 0x28) = pkPoint3Data;
    self->m_kPoint3Value.z = value7;
    if (pkPoint3Data == 0) {
        self->m_uiLastIdx = 0;
        return reinterpret_cast<uint64_t>(self);
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(pkPoint3Data)->value);
    self->m_uiLastIdx = 0;
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_NiPoint3Interpolator_ctor_NiPosData

// @f4 0x141c42d60  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:32
namespace ns_NiPoint3Interpolator_ctor_NiPoint3 {
struct NiPoint3Interpolator;
struct Arg1;

struct NiPoint3Interpolator
{
	void** pVtable;
	char pad08[0x10];
	unsigned int m_kPoint3Value_x;
	unsigned int m_kPoint3Value_y;
	unsigned int m_kPoint3Value_z;
	char pad24[0x4];
	unsigned __int64 m_spPoint3Data;
	unsigned int m_uiLastIdx;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

extern void* NiPoint3Interpolator_vftable[];
void NiKeyBasedInterpolator_ctor();

NiPoint3Interpolator* NiPoint3Interpolator_ctor_NiPoint3(NiPoint3Interpolator* apThis, Arg1* kPoseValue)
{
	NiKeyBasedInterpolator_ctor();
	apThis->pVtable = NiPoint3Interpolator_vftable;
	apThis->m_kPoint3Value_x = kPoseValue->u0;
	apThis->m_kPoint3Value_y = kPoseValue->u4;
	unsigned int v0 = kPoseValue->u8;
	apThis->m_kPoint3Value_z = v0;
	apThis->m_spPoint3Data = 0;
	apThis->m_uiLastIdx = 0;
	return apThis;
}
}   // namespace ns_NiPoint3Interpolator_ctor_NiPoint3

// @f4 0x141c42ed0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:36
class NiPoint3Interpolator;

bool NiPoint3Interpolator_IsPoint3ValueSupported(const NiPoint3Interpolator*)
{
    return true;
}

// @f4 0x141c42ee0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:159
namespace ns_NiPoint3Interpolator_SetPoseValue {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint32_t NiPoint3Interpolator_SetPoseValue(uint64_t self, uint64_t kPoseValue)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(kPoseValue);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(kPoseValue + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(kPoseValue + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value561;
    return value561;
}
}   // namespace ns_NiPoint3Interpolator_SetPoseValue

// @f4 0x141c42f30  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:41
class NiPoint3Interpolator;

unsigned int NiPoint3Interpolator_GetKeyChannelCount(const NiPoint3Interpolator*)
{
    return 1u;
}

// @f4 0x141c42f40  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:47
struct Inner28 { uint64_t pad[2]; uint32_t v; };
struct Outer28 { uint64_t pad[5]; Inner28* inner; };
uint32_t NiPoint3Interpolator_GetKeyCount(const Outer28* o) { Inner28* p = o->inner; if (!p) return 0; return p->v; }

// @f4 0x141c42f60  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:57
struct LinkedData
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned int m_value;
};

struct DataOwner
{
	unsigned long long m_unk00;
	unsigned long long m_unk08;
	unsigned long long m_unk10;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	LinkedData* m_data;

	unsigned int NiPoint3Interpolator_GetKeyType();
};

unsigned int DataOwner::NiPoint3Interpolator_GetKeyType()
{
	if (!m_data)
		return 0;
	return m_data->m_value;
}

// @f4 0x141c42f80  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:71
class NiPoint3Interpolator;

unsigned int NiPoint3Interpolator_GetKeyContent(const NiPoint3Interpolator*)
{
    return 1u;
}

// @f4 0x141c42f90  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:78
struct Inner28b { uint64_t pad[3]; void* v; };
struct Outer28b { uint64_t pad[5]; Inner28b* inner; };
void* NiPoint3Interpolator_GetKeyArray(const Outer28b* o) { Inner28b* p = o->inner; if (!p) return 0; return p->v; }

// @f4 0x141c42fb0  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:93
namespace ns_NiPoint3Interpolator_GetKeyStride {
// Flag record owned by the interpolator; the flag of interest sits at 0x24.
struct NiPosData {
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0C;
    int m_uiNumKeys;
    int unk14;
    int unk18;
    int unk1C;
    int m_eType;
    bool m_ucKeySize; // 0x24
};

// NiPoint3Interpolator -- src: RTTI, virtual function slot 65.
struct NiPoint3Interpolator {
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0C;
    int m_fLastTime;
    int unk14;
    int m_kPoint3Value_x;
    int m_kPoint3Value_y;
    int m_kPoint3Value_z;
    int unk24;
    NiPosData* flags; // 0x28

    bool GetPoint3Valid() const;
};

bool NiPoint3Interpolator::GetPoint3Valid() const {
    if (flags == nullptr)
        return false;
    return flags->m_ucKeySize;
}
}   // namespace ns_NiPoint3Interpolator_GetKeyStride

// @f4 0x141c43150  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:166
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* data;
};
extern void NiPosData_GuaranteeKeysAtStartAndEnd(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void UpdateOptionalData(Record* record, float first, float second)
{
    if (record->data)
        NiPosData_GuaranteeKeysAtStartAndEnd(record->data, first, second);
}

// @f4 0x141c43230  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:246
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPoint3Interpolator_CreateObject();

void CreateNS_NiPoint3Interpolator_Create(void)
{
    NiPoint3Interpolator_CreateObject();
    return;
}

// @f4 0x141c43240
namespace ns_NiPoint3Interpolator_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct NiPoint3Interpolator
{
	char pad00[0x28];
	NiRefObject* m_spPoint3Data;
};
void NiKeyBasedInterpolator_dtor(NiPoint3Interpolator* apThis);

void NiPoint3Interpolator_dtor(NiPoint3Interpolator* apThis)
{
	if (NiRefObject* p28 = apThis->m_spPoint3Data)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	NiKeyBasedInterpolator_dtor(apThis);
}
}   // namespace ns_NiPoint3Interpolator_dtor

// @f4 0x141c43270
namespace ns_NiPoint3Interpolator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void NiKeyBasedInterpolator_dtor(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiPoint3Interpolator@@); the reference it holds at +0x28
struct NiPoint3InterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiRefObject* member;  // 28
};

// src: RTTI (slot 0 of NiPoint3Interpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpolatorDtorView* object, unsigned int flags)
{
    NiRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    NiKeyBasedInterpolator_dtor(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiPoint3Interpolator_scalar_deleting_dtor

// @f4 0x141c43310  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:27
namespace ns_NiPoint3Interpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPoint3Interpolator_ms_RTTI;

class NiPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3Interpolator::GetRTTI() const
{
    return &NiPoint3Interpolator_ms_RTTI;
}
}   // namespace ns_NiPoint3Interpolator_GetRTTI

// @f4 0x141c43320  gamebryo/corelibs/nianimation/NiPoint3Interpolator.inl:22
struct RefObject {
    void* vtable;
    long refCount;
};

struct RefHolder {
    uint8_t unk00[0x28];
    RefObject* object;
};

void NiPoint3Interpolator_SetPoint3Data(RefHolder* holder, RefObject* incoming)
{
    RefObject* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}

// @f4 0x141c43350  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:76
void NiInterpolator_Update();

void NiPoint3Interpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c43360  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:77
void NiInterpolator_Update_NiColorA();

void NiPoint3Interpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c43370  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:75
void NiInterpolator_Update_NiQuatTransform();

void NiPoint3Interpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c43380  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:78
void NiInterpolator_Update_NiQuaternion();

void NiPoint3Interpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c43390  gamebryo/corelibs/nianimation/NiPoint3Interpolator.h:74
void NiInterpolator_Update_bool();

void NiPoint3Interpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1b40  gamebryo/corelibs/nianimation/NiPoint3Interpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPoint3Interpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPoint3Interpolator type by name.  src: STRING "NiPoint3Interpolator"
void init_NiPoint3Interpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiPoint3Interpolator_ms_RTTI, "NiPoint3Interpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
