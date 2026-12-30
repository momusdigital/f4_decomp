// Functions of gamebryo/corelibs/nianimation/NiColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "shared/NiBinaryStream.h"
#include "BSFixedString.h"
#include "shared/NiColorA.h"
#include "fields/NiColorInterpolator.h"
#include "types/NiCloningProcess.h"
#include "types/NiColorData.h"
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
#include "types/NiStream.h"
#include "types/NiColorKey.h"

// @f4 0x141c1ed20  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:230
namespace ns_NiColorInterpolator_CopyMembers {



class NiColorInterpolator;

class NiKeyBasedInterpolator
{
public:
    void NiKeyBasedInterpolator_CopyMembers(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiColorInterpolator*, NiCloningProcess&);

    uint32_t m_kColorValue_r;
    uint32_t m_kColorValue_g;
    uint32_t m_kColorValue_b;
    uint32_t m_kColorValue_a;
    NiPointer<NiColorData> m_spColorData;
    uint32_t m_uiLastIdx;
};


// src: PC_PDB_2019 0x141c1ed20 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiColorInterpolator::CopyMembers(NiColorInterpolator* pkDest, NiCloningProcess& kCloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_CopyMembers(pkDest, kCloning);
    pkDest->m_kColorValue_r = this->m_kColorValue_r;
    pkDest->m_kColorValue_g = this->m_kColorValue_g;
    pkDest->m_kColorValue_b = this->m_kColorValue_b;
    pkDest->m_kColorValue_a = this->m_kColorValue_a;
    pkDest->m_spColorData = this->m_spColorData;
    pkDest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace ns_NiColorInterpolator_CopyMembers

// @f4 0x141c1ed90  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:246
namespace ns_NiColorInterpolator_LoadBinary {
// Reads a color interpolator: its base class's data, its constant color, then the link to its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class NiStream;



class NiStream
{
public:
    NiObject* NiStream_ResolveLinkID();   // the next linked object of the stream being loaded
};

// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_LoadBinary(NiStream& stream);   // reads the color
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_LoadBinary(NiStream& stream);   // NiKeyBasedInterpolator::LoadBinary, the base class's own
};


// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiColorInterpolator_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiPointer<NiColorData> data;
};

void NiColorInterpolator::NiColorInterpolator_LoadBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_LoadBinary(kStream);
    value.NiColorA_LoadBinary(kStream);
    data = static_cast<NiColorData*>(kStream.NiStream_ResolveLinkID());
}
}   // namespace ns_NiColorInterpolator_LoadBinary

// @f4 0x141c1ee00  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:254
void NiKeyBasedInterpolator_LinkObject();

void NiColorInterpolator_LinkObject(void)
{
    NiKeyBasedInterpolator_LinkObject();
    return;
}

// @f4 0x141c1ee10  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:259
namespace ns_NiColorInterpolator_RegisterStreamables {
// Registers a color interpolator with the stream: its base class's objects, then its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;


// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    bool NiKeyBasedInterpolator_RegisterStreamables(NiStream& stream);   // NiKeyBasedInterpolator::RegisterStreamables, the base class's own
};


// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    bool NiColorInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

bool NiColorInterpolator::NiColorInterpolator_RegisterStreamables(NiStream& kStream)
{
    if (!NiKeyBasedInterpolator::NiKeyBasedInterpolator_RegisterStreamables(kStream))
        return false;
    if (data)
        data->RegisterStreamables(kStream);
    return true;
}
}   // namespace ns_NiColorInterpolator_RegisterStreamables

// @f4 0x141c1ee60  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:272
namespace ns_NiColorInterpolator_SaveBinary {
// Writes a color interpolator: its base class's data, its constant color, then a link to its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;





// Layout after CommonLibF4 NiColor.h.
class NiColorA
{
public:
    void NiColorA_LoadBinary(NiStream& stream);   // reads the color
    void NiColorA_SaveBinary(NiStream& stream);   // writes the color

    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (NiKeyBasedInterpolator)
class NiKeyBasedInterpolator : public NiObject
{
public:
    void NiKeyBasedInterpolator_SaveBinary(NiStream& stream);   // NiKeyBasedInterpolator::SaveBinary, the base class's own
};


// src: RTTI (NiColorInterpolator); its fields as the NIF format names them (NifTools nif.xml).
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    void NiColorInterpolator_SaveBinary(NiStream& stream);

    unsigned char unknown010[0x8];
    NiColorA value;
    NiColorData* data;
};

void NiColorInterpolator::NiColorInterpolator_SaveBinary(NiStream& kStream)
{
    NiKeyBasedInterpolator::NiKeyBasedInterpolator_SaveBinary(kStream);
    value.NiColorA_SaveBinary(kStream);
    kStream.SaveLinkID(data);
}
}   // namespace ns_NiColorInterpolator_SaveBinary

// @f4 0x141c1ef40  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:242
namespace ns_NiColorInterpolator_CreateObject {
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
    kColorInterpolator = 0x74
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


extern const NiColorA NiInterpolator_INVALID_COLORA;



class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiColorInterpolator()
        : m_kColorValue(NiInterpolator_INVALID_COLORA), m_spColorData(nullptr), m_uiLastIdx(0)
    {
    }

    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiColorInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c1ef40
NiObject* NiColorInterpolator::CreateObject()
{
    AutoMemContext context(kColorInterpolator);
    return new NiColorInterpolator;
}
}   // namespace ns_NiColorInterpolator_CreateObject

// @f4 0x141c1f020  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:26
extern uint8_t NiColorInterpolator_vftable[];
extern uint32_t NiInterpolator_INVALID_COLORA;
extern uint32_t NiInterpolator_INVALID_COLORA_g;
extern uint32_t NiInterpolator_INVALID_COLORA_b;
extern uint32_t NiInterpolator_INVALID_COLORA_a;
void NiKeyBasedInterpolator_ctor();

uint64_t * NiColorInterpolator_ctor_NiColorData(uint64_t *self,int64_t pkColorData)

{
  NiKeyBasedInterpolator_ctor();
  *self = (uint64_t)NiColorInterpolator_vftable;
  *(uint32_t *)(self + 3) = NiInterpolator_INVALID_COLORA;
  *(uint32_t *)&((fields::NiColorInterpolator *)self)->m_kColorValue_g = NiInterpolator_INVALID_COLORA_g;
  *(uint32_t *)(self + 4) = NiInterpolator_INVALID_COLORA_b;
  *(uint32_t *)&((fields::NiColorInterpolator *)self)->m_kColorValue_a = NiInterpolator_INVALID_COLORA_a;
  self[5] = pkColorData;
  if (pkColorData != 0) {
        _InterlockedIncrement((long *)((int *)(pkColorData + 8)));
  }
  *(uint32_t *)(self + 6) = 0;
  return self;
}

// @f4 0x141c1f090  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:32
namespace ns_NiColorInterpolator_ctor_NiColorA {
// Vtable stamped into a fresh color interpolator.  src: RTTI (??_7NiColorInterpolator@@6B@)
extern "C" char NiColorInterpolator_vftable;

extern "C" void NiKeyBasedInterpolator_ctor(void* self, void* arg);

// src: RTTI (NiColorInterpolator). Source descriptor for the four color keys.
struct NiColorSource {
    uint32_t keys[4];       // 0x00
};

// src: RTTI (NiColorInterpolator). 0x08..0x17 is owned by the interpolator base.
struct NiColorInterpolator {
    void* vtable;           // 0x00
    uint8_t base[0x10];     // 0x08
    uint32_t keys[4];       // 0x18
    uint64_t z28;           // 0x28
    uint32_t z30;           // 0x30
};

// Constructs a color interpolator from a source descriptor.  src: RTTI
void* NiColorInterpolatorCtor(NiColorInterpolator* self, NiColorSource* kPoseValue)
{
    NiColorInterpolator* obj = self;
    NiKeyBasedInterpolator_ctor(self, kPoseValue);
    obj->vtable = &NiColorInterpolator_vftable;
    obj->keys[0] = kPoseValue->keys[0];
    obj->keys[1] = kPoseValue->keys[1];
    obj->keys[2] = kPoseValue->keys[2];
    obj->keys[3] = kPoseValue->keys[3];
    obj->z28 = 0;
    obj->z30 = 0;
    return self;
}
}   // namespace ns_NiColorInterpolator_ctor_NiColorA

// @f4 0x141c1f250  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:36
// Always true (a trivial override).
bool NiColorInterpolator_IsColorAValueSupported()
{
    return true;
}

// @f4 0x141c1f260  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:158
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f260_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t NiColorInterpolator_SetPoseValue(uint64_t self, uint64_t kPoseValue)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c1f260_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(kPoseValue);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(kPoseValue + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(kPoseValue + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(kPoseValue + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0x24) = value621;
    return value621;
}

// @f4 0x141c1f2c0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:41
namespace ns_NiColorInterpolator_GetKeyChannelCount {
// NiColorInterpolator is not yet in the shared headers; declare only what this
// function needs. RTTI places this member at virtual slot 60.
class NiColorInterpolator {
public:
    virtual int NiColorInterpolator_GetKeyChannelCount();
};

// Constant predicate: always reports true.
int NiColorInterpolator::NiColorInterpolator_GetKeyChannelCount()
{
    return 1;
}
}   // namespace ns_NiColorInterpolator_GetKeyChannelCount

// @f4 0x141c1f2d0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:46
namespace ns_NiColorInterpolator_GetKeyCount {
// Returns the key count of the interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    NiColorKey* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t NiColorInterpolator_GetKeyCount(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::NiColorInterpolator_GetKeyCount(uint16_t usChannel) const
{
    if (data == NULL)
        return 0;
    return data->numKeys;
}
}   // namespace ns_NiColorInterpolator_GetKeyCount

// @f4 0x141c1f2f0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:56
namespace ns_NiColorInterpolator_GetKeyType {
// Returns the key type of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    NiColorKey* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint32_t NiColorInterpolator_GetKeyType(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint32_t NiColorInterpolator::NiColorInterpolator_GetKeyType(uint16_t usChannel) const
{
    if (data == NULL)
        return NiAnimationKey::NOINTERP;
    return data->interpolation;
}
}   // namespace ns_NiColorInterpolator_GetKeyType

// @f4 0x141c1f310  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:70
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int NiColorInterpolator_GetKeyContent()
{
    return 3;
}

// @f4 0x141c1f320  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:77
namespace ns_NiColorInterpolator_GetKeyArray {
// Returns the key array of the interpolator's data (any channel), or null when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    NiColorKey* keys;
    uint32_t interpolation;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void* NiColorInterpolator_GetKeyArray(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void* NiColorInterpolator::NiColorInterpolator_GetKeyArray(uint16_t usChannel) const
{
    if (data == NULL)
        return NULL;
    return data->keys;
}
}   // namespace ns_NiColorInterpolator_GetKeyArray

// @f4 0x141c1f340  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:92
namespace ns_NiColorInterpolator_GetKeyStride {
// Returns the size of one key of the color interpolator's data (any channel), or 0 when it has no data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiColorData); its key group as the NIF format describes it (NifTools nif.xml: Num Keys, Interpolation,
// Keys), with the size in bytes of one key after them.
class NiColorData : public NiObject
{
public:
    uint32_t numKeys;
    unsigned char unknown014[0x4];
    NiColorKey* keys;
    uint32_t interpolation;
    uint8_t keySize;
};

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (NifTools nif.xml).
class NiColorInterpolator : public NiObject
{
public:
    uint8_t NiColorInterpolator_GetKeyStride(uint16_t channel) const;

    unsigned char unknown010[0x18];
    NiColorData* data;
};

uint8_t NiColorInterpolator::NiColorInterpolator_GetKeyStride(uint16_t usChannel) const
{
    if (data == NULL)
        return 0;
    return data->keySize;
}
}   // namespace ns_NiColorInterpolator_GetKeyStride

// @f4 0x141c1f510  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:165
namespace ns_NiColorInterpolator_GuaranteeTimeRange {
// Makes the interpolator's data cover a time range, when it has data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: RTTI (NiColorData); its key group as the NIF format describes it (src: nif.xml (NifTools), KeyGroup: Num Keys,
// Interpolation, Keys).

// Makes a color data's keys cover a time range.
void NiColorData_GuaranteeKeysAtStartAndEnd(NiColorData* data, float start, float end);

// src: RTTI (NiColorInterpolator); the data field as the NIF format names it (src: nif.xml (NifTools)).
class NiColorInterpolator : public NiObject
{
public:
    void NiColorInterpolator_GuaranteeTimeRange(float start, float end);

    unsigned char unknown010[0x18];
    NiColorData* data;
};

void NiColorInterpolator::NiColorInterpolator_GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (data)
        NiColorData_GuaranteeKeysAtStartAndEnd(data, fStartTime, fEndTime);
}
}   // namespace ns_NiColorInterpolator_GuaranteeTimeRange

// @f4 0x141c1f5f0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:242
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorInterpolator_CreateObject();

void CreateNS_NiColorInterpolator_Create(void)
{
    NiColorInterpolator_CreateObject();
    return;
}

// @f4 0x141c1f600
namespace ns_NiColorInterpolator_dtor {
// A ref-counted object whose second virtual slot runs when the count hits zero.
struct NiColorData {
    virtual void reserveSlot() {}
    virtual void onReleased() {}
    volatile long refCount;  // offset 8: vptr(8) then refCount(8)
};

// The owning object stores the ref-counted pointer at offset 0x28.
struct NiColorInterpolator {
    unsigned char pad[0x28];
    NiColorData* m_spColorData;
};

extern "C" void NiKeyBasedInterpolator_dtor(void* owner);

void NiColorInterpolator_dtor(NiColorInterpolator* self)
{
    NiColorData* ref = self->m_spColorData;
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0) {
        ref->onReleased();
    }
    NiKeyBasedInterpolator_dtor(self);
}
}   // namespace ns_NiColorInterpolator_dtor

// @f4 0x141c1f630  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiColorData_operator_assign_NiColorInterpolator(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x141c1f680
namespace ns_NiColorInterpolator_scalar_deleting_dtor {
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

// src: RTTI (.?AVNiColorInterpolator@@); the reference it holds at +0x28
struct NiColorInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiRefObject* member;  // 28
};

// src: RTTI (slot 0 of NiColorInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiColorInterpolatorDtorView* object, unsigned int flags)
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
}   // namespace ns_NiColorInterpolator_scalar_deleting_dtor

// @f4 0x141c1f750  gamebryo/corelibs/nianimation/NiColorInterpolator.h:27
namespace ns_NiColorInterpolator_GetRTTI {
extern const NiRTTI NiColorInterpolator_ms_RTTI;

class NiColorInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiColorInterpolator::GetRTTI() const
{
    return &NiColorInterpolator_ms_RTTI;
}
}   // namespace ns_NiColorInterpolator_GetRTTI

// @f4 0x141c1f760  gamebryo/corelibs/nianimation/NiColorInterpolator.inl:22
struct RefObject_141c1f760 {
    void* vtable;
    long refCount;
};

struct RefHolder_141c1f760 {
    uint8_t unk00[0x28];
    RefObject_141c1f760* object;
};

void NiColorInterpolator_SetColorData(RefHolder_141c1f760* holder, RefObject_141c1f760* incoming)
{
    RefObject_141c1f760* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject_141c1f760*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}

// @f4 0x141c1f790  gamebryo/corelibs/nianimation/NiColorInterpolator.h:76
extern "C" bool NiInterpolator_Update(void* self, float time, void* target, float& value);
// src: PC_PDB_2019 0x141c1f790
bool NiColorInterpolator_Update(void* self, float time, void* target, float& value) { return NiInterpolator_Update(self, time, target, value); }

// @f4 0x141c1f7a0  gamebryo/corelibs/nianimation/NiColorInterpolator.h:75
void NiInterpolator_Update_NiPoint3();

void NiColorInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c1f7b0  gamebryo/corelibs/nianimation/NiColorInterpolator.h:74
void NiInterpolator_Update_NiQuatTransform();

void NiColorInterpolator_Update_NiQuatTransform(void)
{
    NiInterpolator_Update_NiQuatTransform();
    return;
}

// @f4 0x141c1f7c0  gamebryo/corelibs/nianimation/NiColorInterpolator.h:77
void NiInterpolator_Update_NiQuaternion();

void NiColorInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c1f7d0  gamebryo/corelibs/nianimation/NiColorInterpolator.h:73
void NiInterpolator_Update_bool();

void NiColorInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af0a80  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:20
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiColorInterpolator_ms_RTTI;
extern TypeInfo NiKeyBasedInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiColorInterpolator type by name.  src: STRING "NiColorInterpolator"
void init_NiColorInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiColorInterpolator_ms_RTTI, "NiColorInterpolator", &NiKeyBasedInterpolator_ms_RTTI);
}
