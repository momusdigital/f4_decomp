// Functions of gamebryo/corelibs/nianimation/NiLookAtInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "types/NiCloningProcess.h"
#include "NiAVObject.h"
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
#include "types/NiControllerManager.h"
#include "types/NiQuatTransform.h"
#include "types/NiObjectGroup.h"

// @f4 0x141c3e0b0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:315
namespace ns_NiLookAtInterpolator_CopyMembers {
// src: PC_PDB_2019 0x141c3e0b0
// NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)

class BSFixedString {
public:
    const char* pData;
    void BSFixedString_ctor_char(const char* text);
    void BSFixedString_operator_assign(const BSFixedString& other);
};
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" const char str_empty[];
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit(void (*)());

struct NiInterpolator {
    virtual void v0();
    virtual void DeleteThis();
    long m_uiRefCount;
    NiInterpolator* NiObject_Clone();
};
struct Ptr {
    NiInterpolator* value;
    Ptr& operator=(NiInterpolator* p) {
        NiInterpolator* old = value;
        if (old != p) {
            if (p) _InterlockedIncrement(&p->m_uiRefCount);
            value = p;
            if (old) {
                uint32_t newRefCount = _InterlockedDecrement(&old->m_uiRefCount);
                if (newRefCount == 0) old->DeleteThis();
            }
        }
        return *this;
    }
};

union Flags {
    unsigned short w;
    struct {
        unsigned short bit0 : 1;
        unsigned short mid : 2;
        unsigned short rest : 13;
    } f;
    void SetBit(bool b, unsigned short m) { if (b) w |= m; else w &= ~m; }
};
class NiLookAtInterpolator {
public:
    void* field00;
    void* field08;
    void* field10;
    Flags flags;
    unsigned short field1a;
    unsigned field1c;
    NiAVObject* m_pkLookAt;
    BSFixedString name;
    NiQuatTransform transform;
    Ptr refs[3];
    void NiInterpolator_CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone);
    void CopyMembers(NiLookAtInterpolator* dest, NiCloningProcess& clone); // src: PC_PDB_2019 0x141c3e0b0
};

void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator_CopyMembers(pkDest, kCloning);
    pkDest->flags.w = flags.w;
    pkDest->flags.SetBit((flags.w & 1) != 0, 1);
    pkDest->flags.f.mid = flags.f.mid;
    pkDest->m_pkLookAt = m_pkLookAt;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString_ctor_char(str_empty);
        atexit(&atexit_BSFixedString_QEmptyString_empty);
    }
    pkDest->name.BSFixedString_operator_assign(BSFixedString_QEmptyString_empty);
    pkDest->transform = transform;
    for (int i = 0; i < 3; ++i)
        if (refs[i].value)
            pkDest->refs[i] = refs[i].value->NiObject_Clone();
}
}   // namespace ns_NiLookAtInterpolator_CopyMembers

// @f4 0x141c3e1e0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:362
extern "C" void NiInterpolator_LoadBinary(void* self);
extern "C" void* NiStream_ResolveLinkID(void* self);
extern "C" void NiStream_LoadFixedString(void* self, void* out);
extern "C" void NiQuatTransform_LoadBinary(void* self, void* src);

struct Cls_141c3e1e0 {
    uint8_t unk00[0x18];
    uint8_t unk18[0x08];
    void* unk20;
    uint8_t unk28[0x08];
    uint8_t unk30[0x20];
};

struct RefCounted_141c3e1e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Src_141c3e1e0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void NiLookAtInterpolator_LoadBinary(Cls_141c3e1e0* self, Src_141c3e1e0* src)
{
    NiInterpolator_LoadBinary(self);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    void* rax = reinterpret_cast<void*(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk18, 2);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) =
        reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8)) + reinterpret_cast<uintptr_t>(rax));
    void* r = NiStream_ResolveLinkID(src);
    self->unk20 = r;
    NiStream_LoadFixedString(src, &self->unk28);
    NiQuatTransform_LoadBinary(&self->unk30, src);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x50;
    uint64_t count = 3;
    do {
        void* rax2 = NiStream_ResolveLinkID(src);
        void* rcx = *reinterpret_cast<void**>(p);
        if (rcx != rax2) {
            if (rax2 != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rax2)->refCount);
            }
            *reinterpret_cast<void**>(p) = rax2;
            if (rcx != nullptr) {
                long count50 = _InterlockedDecrement(&reinterpret_cast<RefCounted_141c3e1e0*>(rcx)->refCount);
                if (count50 == 0) {
                    void** vtbl2 = *reinterpret_cast<void***>(rcx);
                    reinterpret_cast<void(*)(void*)>(vtbl2[1])(rcx);
                }
            }
        }
        p += 8;
        --count;
    } while (count != 0);
}

// @f4 0x141c3e2a0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:378
void NiInterpolator_LinkObject();

void NiLookAtInterpolator_LinkObject(void)
{
    NiInterpolator_LinkObject();
    return;
}

// @f4 0x141c3e2b0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:383
namespace ns_NiLookAtInterpolator_RegisterStreamables {
// Registers the look-at interpolator with the stream: its base class's objects, its three interpolators (stops
// with false when one fails), then the name of its look-at target.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;




// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    bool NiInterpolator_RegisterStreamables(NiStream& stream);   // NiInterpolator::RegisterStreamables, the base class's own
};

// src: RTTI (NiLookAtInterpolator); a private stand-in until include/ has the type.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    bool NiLookAtInterpolator_RegisterStreamables(NiStream& stream);

    unsigned char unknown010[0x18];
    BSFixedString lookAtName;
    unsigned char unknown030[0x20];
    NiInterpolator* interpolators[3];
};

bool NiLookAtInterpolator::NiLookAtInterpolator_RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpolator::NiInterpolator_RegisterStreamables(kStream))
        return false;
    for (uint32_t i = 0; i < 3; ++i)
    {
        NiInterpolator* interpolator = interpolators[i];
        if (interpolator && !interpolator->RegisterStreamables(kStream))
            return false;
    }
    kStream.RegisterFixedString(lookAtName);
    return true;
}
}   // namespace ns_NiLookAtInterpolator_RegisterStreamables

// @f4 0x141c3e340  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:402
namespace ns_NiLookAtInterpolator_SaveBinary {
// Reference: saved FNV nilookatinterpolator.cpp SaveToStream; binary stream and virtual link ABI independently checked, local helper family task0849.
struct NiBinaryStream {virtual void slot0();virtual void slot1();virtual void Seek();virtual void GetPosition();virtual void GetBufferInfo();virtual void DoRead();virtual unsigned __int64 Write(const void*,unsigned __int64);unsigned __int64 position;void BinaryWrite(const void* p,unsigned __int64 bytes){position+=Write(p,bytes);}};
class NiSearchPath;
class BSFixedString;
struct NiStream {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void RegisterFixedString();
virtual void RegisterSaveObject();
virtual void ChangeObject();
virtual void GetLinkIDFromObject();
virtual void RegisterObject(void*);
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
void* fieldd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
void* field128;
void* field130;
void* field138;
void* field140;
void* field148;
void* field150;
void* field158;
void* field160;
void* field168;
void* field170;
void* field178;
void* field180;
void* field188;
void* field190;
void* field198;
void* field1a0;
void* field1a8;
void* field1b0;
void* field1b8;
void* field1c0;
void* field1c8;
void* field1d0;
void* m_kGroups_ExtendedBuffer_Core_Buffer;
void* field1e0;
void* field1e8;
void* field1f0;
void* field1f8;
void* field200;
void* field208;
void* field210;
void* field218;
void* field220;
void* field228;
void* field230;
void* field238;
void* field240;
void* field248;
void* field250;
void* field258;
void* field260;
void* field268;
void* field270;
void* field278;
void* field280;
void* field288;
void* field290;
void* field298;
void* field2a0;
void* field2a8;
void* field2b0;
void* field2b8;
void* field2c0;
void* field2c8;
void* field2d0;
void* field2d8;
void* field2e0;
void* field2e8;
void* field2f0;
void* field2f8;
void* field300;
void* field308;
NiSearchPath* m_pkSearchPath;
void* field318;
void* m_kObjects_m_pBase;
void* field328;
void* field330;
void* field338;
void* m_kObjectSizes_m_pBase;
void* field348;
void* field350;
void* field358;
void* m_kTopObjects_m_pBase;
void* field368;
void* field370;
void* field378;
BSFixedString* m_kFixedStrings_m_pBase;
void* field388;
void* field390;
NiBinaryStream* m_pkIstr;
NiBinaryStream* m_pkOstr;void NiStream_SaveFixedString(const void*);};
struct Name {void* data;};struct Transform {void* field0;void* field8;void* field10;void* field18;void NiQuatTransform_SaveBinary(NiStream*);};
struct NiLookAtInterpolator {void* field0;void* field8;void* field10;unsigned short flags,field1a;unsigned field1c;void* target;Name name;Transform transform;void* children[3];void NiInterpolator_SaveBinary(NiStream*);void NiLookAtInterpolator_SaveBinary(NiStream*);};
void NiLookAtInterpolator::NiLookAtInterpolator_SaveBinary(NiStream* kStream){NiInterpolator_SaveBinary(kStream);kStream->m_pkOstr->BinaryWrite(&flags,sizeof(flags));kStream->RegisterObject(target);kStream->NiStream_SaveFixedString(&name);transform.NiQuatTransform_SaveBinary(kStream);for(unsigned i=0;i<3;++i)kStream->RegisterObject(children[i]);}
}   // namespace ns_NiLookAtInterpolator_SaveBinary

// @f4 0x141c3e3e0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:416
namespace ns_NiLookAtInterpolator_IsEqual {
// src: PC_PDB_2019 0x141c3e3e0
// NiLookAtInterpolator equality: the interpolator base state, the look-at flags,
// the looked-at object, the transform value and the three child interpolator
// slots all have to agree.



// Base class of the interpolators: a plain NiObject with animation state.
class NiInterpolator : public NiObject
{
public:
    bool NiInterpolator_IsEqual(NiObject* pkObject);

    char m_kBase[0x18 - 0x10 - 4];  // 0x10: interpolator state
};

// A quaternion transform: rotation, translation and scale in one value.
class NiQuatTransform
{
public:
    bool operator!=(const NiQuatTransform& kRhs) const;

    float m_afValues[8];        // 0x00
};

// An interpolator that keeps an object pointed at another one.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint16_t m_uFlags;                            // 0x18: look-at flags
    NiObject* m_pkLookAt;                         // 0x20: the looked-at object
    void* m_kLookAtName;                          // 0x28: name of the looked-at node
    NiQuatTransform m_kTransformValue;            // 0x30: current transform
    NiObject* m_aspInterpolators[3];               // 0x50: the child interpolators
};

bool NiLookAtInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiInterpolator_IsEqual(pkObject))
        return false;

    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*)pkObject;

    if (m_uFlags != pkDest->m_uFlags)
        return false;

    if ((m_pkLookAt && !pkDest->m_pkLookAt) || (!m_pkLookAt && pkDest->m_pkLookAt))
        return false;

    if (m_pkLookAt && pkDest->m_pkLookAt && !m_pkLookAt->IsEqual(pkDest->m_pkLookAt))
        return false;

    if (m_kTransformValue != pkDest->m_kTransformValue)
        return false;

    for (uint32_t i = 0; i < 3; ++i)
    {
        NiObject* pkA = m_aspInterpolators[i];
        NiObject* pkB = pkDest->m_aspInterpolators[i];

        // One of the two slots holds an object, or both hold different ones.
        if ((pkA && (!pkB || !pkA->IsEqual(pkB))) || (!pkA && pkB))
            return false;
    }

    return true;
}
}   // namespace ns_NiLookAtInterpolator_IsEqual

// @f4 0x141c3f030  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:44
class NiLookAtInterpolator;

bool NiLookAtInterpolator_IsTransformValueSupported(const NiLookAtInterpolator*)
{
    return true;
}

// @f4 0x141c3f040  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:49
namespace ns_NiLookAtInterpolator_Collapse {
// Collapses each of the three child interpolators that exists, in turn.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiSwitchNode;
class NiTriStrips;
class NiTriBasedGeom;
class NiTriShape;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiStream;


// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();   // collapses the interpolator
};

// src: RTTI (NiLookAtInterpolator); the three child interpolators named in our own words.
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void Collapse();

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];
};

void NiLookAtInterpolator::Collapse()
{
    for (int i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->Collapse();
    }
}
}   // namespace ns_NiLookAtInterpolator_Collapse

// @f4 0x141c3f080  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:335
namespace ns_NiLookAtInterpolator_ProcessClone {
// NiLookAtInterpolator::ProcessClone (vtable slot 32): the clone takes the
// cloned field object (no null test here), else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiObject_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiLookAtInterpolator {
    char pad00[0x20];
    NiObject* lookAt;   // +0x20
};

void NiLookAtInterpolator_ProcessClone(NiLookAtInterpolator* self, NiCloningProcess& kCloning)
{
    NiObject_ProcessClone((NiObject*)self, &kCloning);
    NiObject* clone = 0;
    kCloning.cloneMap.Lookup((NiObject*)self, clone);
    NiLookAtInterpolator* dest = (NiLookAtInterpolator*)clone;
    NiObject* lookAtClone;
    bool cloned = kCloning.cloneMap.Lookup(self->lookAt, lookAtClone);
    dest->lookAt = cloned ? lookAtClone : self->lookAt;
}
}   // namespace ns_NiLookAtInterpolator_ProcessClone

// @f4 0x141c3f190  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:270
namespace ns_NiLookAtInterpolator_ResolveDependencies {
class NiAVObjectPalette {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void* GetAVObject(void* name);
};

struct NiLookAtInterpolator {
    char unk00[0x20];
    void* m_pkLookAt;    // 20
    char name[8];    // 28
};

// src: reasoned; resolves the target by name (slot 40 of the argument) once; false when it cannot. Name unknown.
bool NiLookAtInterpolator_ResolveDependencies(NiLookAtInterpolator* controller, NiAVObjectPalette* pkPalette)
{
    if (controller->m_pkLookAt) {
        return true;
    }
    void* target = pkPalette->GetAVObject(controller->name);
    if (target) {
        controller->m_pkLookAt = target;
        return true;
    }
    return false;
}
}   // namespace ns_NiLookAtInterpolator_ResolveDependencies

// @f4 0x141c3f270  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:61
namespace ns_NiLookAtInterpolator_GuaranteeTimeRange {
// Makes the look-at interpolator's three child interpolators cover a time range, each that exists.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiSwitchNode;
class NiTriStrips;
class NiTriBasedGeom;
class NiTriShape;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiStream;


// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange(float start, float end);
};

// src: RTTI (NiLookAtInterpolator); its three child interpolators (nif.xml (NifTools): Interpolator: Translation,
// Roll, Scale) held as one array named in our own words
class NiLookAtInterpolator : public NiInterpolator
{
public:
    void GuaranteeTimeRange(float start, float end);   // GuaranteeTimeRange

    unsigned char unknown010[0x40];
    NiInterpolator* interpolators[3];   // 050
};

void NiLookAtInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    for (int32_t i = 0; i < 3; ++i)
    {
        if (interpolators[i])
            interpolators[i]->GuaranteeTimeRange(fStartTime, fEndTime);
    }
}
}   // namespace ns_NiLookAtInterpolator_GuaranteeTimeRange

// @f4 0x141c3f2d0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:77
namespace ns_NiLookAtInterpolator_GetSequenceInterpolator {
// Reference: saved FNV nilookatinterpolator.cpp interval-clone method. Target adds null-result guard and retained child replacement; method identity unknown.
struct NiInterpolator {virtual void slot0();virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual void IsEqual();
virtual void ProcessClone();
virtual void PostLinkObject();
virtual void StreamCanSkip();
virtual void GetStreamableRTTI();
virtual void GetBlockAllocationSize();
virtual void GetGroup();
virtual void SetGroup();
virtual void IsNiControllerManager();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void IsBoolValueSupported();
virtual void IsFloatValueSupported();
virtual void IsQuaternionValueSupported();
virtual void IsPoint3ValueSupported();
virtual void IsColorAValueSupported();
virtual void IsTransformValueSupported();
virtual void Collapse();
virtual void GuaranteeTimeRange();
virtual NiInterpolator* GetInterval(float,float);long references;};
struct Ptr {NiInterpolator* data;Ptr& operator=(NiInterpolator* replacement){NiInterpolator* old=data;if(old!=replacement){if(replacement)_InterlockedIncrement(&replacement->references);data=replacement;if(old && !_InterlockedDecrement(&old->references))old->DeleteThis();}return *this;}};
class NiAVObject;
struct NiLookAtInterpolator:NiInterpolator {
void* field10;
void* field18;
NiAVObject* m_pkLookAt;
void* m_kLookAtName;
void* field30;
void* field38;
void* field40;
void* field48;
Ptr children[3];NiLookAtInterpolator* NiInterpolator_GetSequenceInterpolator(float,float);NiLookAtInterpolator* NiLookAtInterpolator_GetSequenceInterpolator(float,float);};
NiLookAtInterpolator* NiLookAtInterpolator::NiLookAtInterpolator_GetSequenceInterpolator(float aStartTime,float aEndTime){NiLookAtInterpolator* result=NiInterpolator_GetSequenceInterpolator(aStartTime,aEndTime);if(result){for(int i=0;i<3;++i)if(children[i].data)result->children[i]=children[i].data->GetInterval(aStartTime,aEndTime);}return result;}
}   // namespace ns_NiLookAtInterpolator_GetSequenceInterpolator

// @f4 0x141c3f380  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:304
class NiLookAtInterpolator;

bool NiLookAtInterpolator_AlwaysUpdate(const NiLookAtInterpolator*)
{
    return true;
}

// @f4 0x141c3f390  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:264
namespace ns_NiLookAtInterpolator_SetLookAtName {
struct NiLookAtInterpolator;

struct NiLookAtInterpolator
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    void SetLookAtName();
};

void BSFixedString_operator_assign(void*);

void NiLookAtInterpolator::SetLookAtName()
{
    BSFixedString_operator_assign(&m28);
}
}   // namespace ns_NiLookAtInterpolator_SetLookAtName

// @f4 0x141c3f460  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:359
// Same code as 0x14019c020 (matched). Original name unknown.
void NiLookAtInterpolator_CreateObject();

void CreateNS_NiLookAtInterpolator_Create(void)
{
    NiLookAtInterpolator_CreateObject();
    return;
}

// @f4 0x141c3f470  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

void NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, static_cast<unsigned __int64>(auiNumEls) * 2);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f490  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator {
class NiBinaryStream
{
public:
    virtual void v00(); virtual void v01(); virtual void Seek();
    virtual void GetPosition(); virtual void GetBufferInfo(); virtual void DoRead();
    virtual uint64_t Write(const void* buffer, uint64_t size);    // 0x30
    void NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator(const void* buffer, uint32_t count);
    uint64_t m_uiAbsoluteCurrentPos;     // 0x08
};
void NiBinaryStream::NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator(const void* pValue, uint32_t uiNumEls)
{
    m_uiAbsoluteCurrentPos += Write(pValue, uiNumEls * 2);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f4b0  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

    void NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f4e0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator {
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

    void NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* buffer);
};

// Reads 2 bytes and moves the stream on by what was read.
void Reader::NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator(void* value)
{
    NiBinaryStream* s = stream;
    s->m_uiAbsoluteCurrentPos += s->Read(value, 2);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_short_NiLookAtInterpolator

// @f4 0x141c3f530
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiLookAtInterpolator_dtor(void*, int);

void* NiLookAtInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiLookAtInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c3f600  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:26
namespace ns_NiLookAtInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLookAtInterpolator_ms_RTTI;

class NiLookAtInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLookAtInterpolator::GetRTTI() const
{
    return &NiLookAtInterpolator_ms_RTTI;
}
}   // namespace ns_NiLookAtInterpolator_GetRTTI

// @f4 0x141c3f610  gamebryo/corelibs/nianimation/NiLookAtInterpolator.inl:97
namespace ns_NiLookAtInterpolator_GetRollInterpolator {
struct NiLookAtInterpolator {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    long long value;
    long long GetRollInterpolator();
};

// src: reasoned - trivial 8-byte field getter at offset 0x58
long long NiLookAtInterpolator::GetRollInterpolator()
{
    return value;
}
}   // namespace ns_NiLookAtInterpolator_GetRollInterpolator

// @f4 0x141c3f620  gamebryo/corelibs/nianimation/NiLookAtInterpolator.inl:103
namespace ns_NiLookAtInterpolator_GetScaleInterpolator {
class NiInterpolator;
struct NiLookAtInterpolator {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long unk50, unk58;
    void* value; // 0x60
    void* GetScaleInterpolator();
};

// src: reasoned â€” returns the pointer member at +0x60.
void* NiLookAtInterpolator::GetScaleInterpolator()
{
    return value;
}
}   // namespace ns_NiLookAtInterpolator_GetScaleInterpolator

// @f4 0x141c3f630  gamebryo/corelibs/nianimation/NiLookAtInterpolator.inl:91
// src: reasoned â€” getter for the 8-byte field at offset 0x50
struct C {
    long long unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    long long value;
};

long long NiLookAtInterpolator_GetTranslateInterpolator(C* self)
{
    return self->value;
}

// @f4 0x141c3f640  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:86
void NiInterpolator_Update();

void NiLookAtInterpolator_Update(void)
{
    NiInterpolator_Update();
    return;
}

// @f4 0x141c3f650  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:88
void NiInterpolator_Update_NiColorA();

void NiLookAtInterpolator_Update_NiColorA(void)
{
    NiInterpolator_Update_NiColorA();
    return;
}

// @f4 0x141c3f660  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:87
void NiInterpolator_Update_NiPoint3();

void NiLookAtInterpolator_Update_NiPoint3(void)
{
    NiInterpolator_Update_NiPoint3();
    return;
}

// @f4 0x141c3f670  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:89
void NiInterpolator_Update_NiQuaternion();

void NiLookAtInterpolator_Update_NiQuaternion(void)
{
    NiInterpolator_Update_NiQuaternion();
    return;
}

// @f4 0x141c3f680  gamebryo/corelibs/nianimation/NiLookAtInterpolator.h:85
void NiInterpolator_Update_bool();

void NiLookAtInterpolator_Update_bool(void)
{
    NiInterpolator_Update_bool();
    return;
}

// @f4 0x142af1a40  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:23
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLookAtInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLookAtInterpolator type by name.  src: STRING "NiLookAtInterpolator"
void init_NiLookAtInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiLookAtInterpolator_ms_RTTI, "NiLookAtInterpolator", &NiInterpolator_ms_RTTI);
}
