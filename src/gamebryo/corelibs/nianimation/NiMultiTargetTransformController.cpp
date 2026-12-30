// Functions of gamebryo/corelibs/nianimation/NiMultiTargetTransformController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/NiBinaryStream.h"
#include "NiObject.h"
#include "shared/FixedString.h"
#include "NiAVObject.h"
#include "types/NiMultiTargetTransformController.h"
#include "types/NiBlendTransformInterpolator.h"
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
#include "types/NiInterpolator.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"

// @f4 0x141c1c1c0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:280
namespace ns_NiMultiTargetTransformController_CopyMembers {
struct CloningProcess;

// One item of the list; it copies itself into another item.
struct NiBlendTransformInterpolator {
    void NiBlendTransformInterpolator_CreateCloneInPlace(NiBlendTransformInterpolator* destination, CloningProcess* process);

    uint64_t storage[9];
};

struct NiMultiTargetTransformController {
    void NiMultiTargetTransformController_CopyMembers(NiMultiTargetTransformController* destination, CloningProcess* process);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    NiBlendTransformInterpolator* items;
    uint64_t m_ppkTargets;
    uint16_t m_usNumInterps;
};

void NiInterpController_CopyMembers(NiMultiTargetTransformController* owner, NiMultiTargetTransformController* destination, CloningProcess* process);
void NiMultiTargetTransformController_AllocateStorage(NiMultiTargetTransformController* owner, uint16_t itemCount);

// Copies this object into a clone: the base members, then a list of the same length with every item copied.
void NiMultiTargetTransformController::NiMultiTargetTransformController_CopyMembers(NiMultiTargetTransformController* pkDest, CloningProcess* kCloning)
{
    NiInterpController_CopyMembers(this, pkDest, kCloning);
    NiMultiTargetTransformController_AllocateStorage(pkDest, m_usNumInterps);
    for (uint16_t i = 0; i < m_usNumInterps; ++i) {
        items[i].NiBlendTransformInterpolator_CreateCloneInPlace(&pkDest->items[i], kCloning);
    }
}
}   // namespace ns_NiMultiTargetTransformController_CopyMembers

// @f4 0x141c1c250  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:321
namespace ns_NiMultiTargetTransformController_LoadBinary {
// Loads a multi-target transform controller: its base controller's data, the count of extra targets (2 bytes), room
// for them (NiMultiTargetTransformController_AllocateStorage), then each target's link; every target read gets bit 0x80 of its flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


class NiAVObject;

// src: RTTI (NiStream), istr after CommonLibF4 NiStream.h
class NiStream
{
public:
    virtual ~NiStream();

    NiAVObject* NiStream_ResolveLinkID();   // reads one object link

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;   // 398
};

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (NiAVObject), flags after CommonLibF4 NiAVObject.h
class NiAVObject
{
public:
    virtual ~NiAVObject();

    unsigned char unknown008[0x100];
    NiTFlags<uint64_t, NiAVObject> flags;   // 108
};


// src: RTTI (NiInterpController; NiObject's line first)
class NiInterpController : public NiObject
{
public:
    void NiInterpController_LoadBinary(NiStream& stream);   // NiInterpController::LoadBinary (src: CommonLibF4 NiObject.h, slot 1B)

    unsigned char unknown010[0x40];
};

// src: RTTI (NiMultiTargetTransformController; NiInterpController first)
class NiMultiTargetTransformController : public NiInterpController
{
public:
    void LoadBinary(NiStream& stream);   // src: CommonLibF4 NiObject.h (NiObject slot 1B; vtable from the f4decomp symbol map)
    void NiMultiTargetTransformController_AllocateStorage(uint16_t count);   // makes room for the extra targets

    NiAVObject** extraTargets;     // 50, src: nif.xml (NifTools) Extra Targets
    uint16_t numExtraTargets;      // 58, src: nif.xml (NifTools) Num Extra Targets
};

void NiMultiTargetTransformController::LoadBinary(NiStream& kStream)
{
    NiInterpController_LoadBinary(kStream);
    kStream.istr->Read(&numExtraTargets, 2);
    NiMultiTargetTransformController_AllocateStorage(numExtraTargets);
    for (uint16_t i = 0; i < numExtraTargets; ++i)
    {
        NiAVObject* target = kStream.NiStream_ResolveLinkID();
        extraTargets[i] = target;
        if (target)
            target->flags.flags |= 0x80;
    }
}
}   // namespace ns_NiMultiTargetTransformController_LoadBinary

// @f4 0x141c1c2f0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:335
namespace ns_NiMultiTargetTransformController_LinkObject {
struct NodeEntry
{
    uint8_t unk000[0x108];
    uint64_t flags;
};

struct NodeList
{
    uint8_t unk00[0x50];
    NodeEntry** items;
    uint16_t count;
};

struct Owner
{
    uint8_t unk00[0x58];
};

void NiInterpController_LinkObject(void* self);

void NiMultiTargetTransformController_LinkObject(void* self)
{
    NiInterpController_LinkObject(self);

    NodeList* list = (NodeList*)self;
    for (uint16_t i = 0; i < list->count; ++i)
    {
        NodeEntry* entry = list->items[i];
        if (entry != 0)
            entry->flags |= 0x80;
    }
}
}   // namespace ns_NiMultiTargetTransformController_LinkObject

// @f4 0x141c1c340  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:350
void NiInterpController_RegisterStreamables();

void NiMultiTargetTransformController_RegisterStreamables(void)
{
    NiInterpController_RegisterStreamables();
    return;
}

// @f4 0x141c1c350  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:355
namespace ns_NiMultiTargetTransformController_SaveBinary {
// src: modding community (NiBinaryStream: Read is slot 5, Write slot 6, both return the byte count; the count so far at +8)
class NiBinaryStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* buffer, size_t bytes);         // slot 5
    virtual size_t Write(const void* buffer, size_t bytes);  // slot 6

    uint64_t bytesDone;  // 08
};

// src: modding community (NiStream: its input stream at +0x398, output stream at +0x3A0)
struct PairStream {
    uint8_t unk000[0x398];
    NiBinaryStream* input;   // 398
    NiBinaryStream* output;  // 3A0
};

// src: modding community (NiStreamLoadBinary / NiStreamSaveBinary, inlined)
template <class T>
inline void PairLoadBinary(PairStream& stream, T& value)
{
    NiBinaryStream* input = stream.input;
    input->bytesDone += input->Read(&value, sizeof(T));
}

template <class T>
inline void PairSaveBinary(PairStream& stream, const T& value)
{
    NiBinaryStream* output = stream.output;
    output->bytesDone += output->Write(&value, sizeof(T));
}


// src: modding community (NiStream: SaveLinkID is vtable slot 11; its output stream at +0x3A0)
class NiStream {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void RegisterFixedString();
    virtual void RegisterSaveObject();
    virtual void ChangeObject();
    virtual void GetLinkIDFromObject();
    virtual void SaveLinkID(NiObject* object);  // slot 11

    uint8_t unk008[0x3a0 - 8];
    NiBinaryStream* output;  // 3A0
};

// src: RTTI (.?AVNiMultiTargetTransformController@@); fields from this function, names from the modding community
struct NiMultiTargetTransformController {
    uint8_t unk00[0x50];
    NiObject** m_ppkTargets;     // 50
    uint16_t targetCount;   // 58
};

void NiInterpController_SaveBinary(NiMultiTargetTransformController* controller, NiStream& stream);  // NiInterpController::SaveBinary

// src: modding community (NiObject::SaveBinary, slot 30, overridden by NiMultiTargetTransformController) and RTTI.
// Saves the base controller, the target count, and a link to each target.
void SaveBinary(NiMultiTargetTransformController* controller, NiStream& kStream)
{
    NiInterpController_SaveBinary(controller, kStream);
    NiBinaryStream* output = kStream.output;
    output->bytesDone += output->Write(&controller->targetCount, sizeof(controller->targetCount));
    for (unsigned short i = 0; i < controller->targetCount; ++i) {
        kStream.SaveLinkID(controller->m_ppkTargets[i]);
    }
}
}   // namespace ns_NiMultiTargetTransformController_SaveBinary

// @f4 0x141c1c3e0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:367
namespace ns_NiMultiTargetTransformController_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual bool IsEqual(NiAVObject* other);
};

// src: RTTI (.?AVNiMultiTargetTransformController@@) seen through the members this function compares; a separate
// stand-in name because another function of this file declares the class for its update loop.
struct MultiTargetControllerView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    NiAVObject** targets;   // 50
    uint16_t targetCount;    // 58
};

bool NiInterpController_IsEqual(MultiTargetControllerView* controller, MultiTargetControllerView* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiMultiTargetTransformController) and RTTI. Equal
// when the base is equal, the target counts match and each target pair is equal or both are missing.
bool IsEqual(MultiTargetControllerView* controller, MultiTargetControllerView* pkObject)
{
    if (!NiInterpController_IsEqual(controller, pkObject)) {
        return false;
    }
    if (pkObject->targetCount != controller->targetCount) {
        return false;
    }
    for (uint16_t i = 0; i < controller->targetCount; ++i) {
        if ((controller->targets[i] && !pkObject->targets[i]) || (!controller->targets[i] && pkObject->targets[i])) {
            return false;
        }
        if (controller->targets[i] && !pkObject->targets[i]->IsEqual(controller->targets[i])) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiMultiTargetTransformController_IsEqual

// @f4 0x141c1c560  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:29
namespace ns_NiMultiTargetTransformController_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char NiMultiTargetTransformController_vftable[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiTimeController_dtor(void*);
void NiFree_NiMemoryDefines(void*);


struct NiMultiTargetTransformController {
    void* vtable;
    uint8_t pad8[0x40];
    NiBlendTransformInterpolator* targets;
    void* extra;
};

void NiMultiTargetTransformController_dtor(NiMultiTargetTransformController* self)
{
    ((void**)self)[0] = NiMultiTargetTransformController_vftable;
    NiBlendTransformInterpolator* t = self->targets;
    if (t)
    {
        int* hdr = (int*)((uint8_t*)t - 8);
        if (*hdr != 0)
        {
            ((void (**)(void*, int))*(void***)t)[0](t, 3);
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, hdr, 0);
        }
    }
    NiFree_NiMemoryDefines(self->extra);
    NiTimeController_dtor(self);
}
}   // namespace ns_NiMultiTargetTransformController_dtor

// @f4 0x141c1c7d0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:82
namespace ns_NiMultiTargetTransformController_GetInterpolatorCount {
// NiMultiTargetTransformController is named by the game's RTTI. The shared
// headers do not define it yet, so only the layout this function reads is
// declared here, with the fields named by their offsets.
class NiObjectNET;
class NiTimeController;
class NiBlendTransformInterpolator;
class NiMultiTargetTransformController {
public:
    void* vtable;          // 0x00
    unsigned int m_uiRefCount;    // 0x08
    unsigned int unk0C;    // 0x0C
    void* unk10;           // 0x10
    void* unk18;           // 0x18
    void* unk20;           // 0x20
    void* unk28;           // 0x28
    void* unk30;           // 0x30
    NiObjectNET* m_pkTarget;           // 0x38
    NiTimeController* m_spNext_m_pObject;           // 0x40
    NiBlendTransformInterpolator* m_pkBlendInterps;           // 0x48
    void* m_ppkTargets;           // 0x50
    unsigned short m_usNumInterps;  // 0x58

    unsigned short NiMultiTargetTransformController_GetInterpolatorCount();
};

static_assert(offsetof(NiMultiTargetTransformController, m_usNumInterps) == 0x58, "");

// Returns the 16-bit field at 0x58 (virtual slot 50).
unsigned short NiMultiTargetTransformController::NiMultiTargetTransformController_GetInterpolatorCount()
{
    return m_usNumInterps;
}
}   // namespace ns_NiMultiTargetTransformController_GetInterpolatorCount

// @f4 0x141c1c7e0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:88
namespace ns_NiMultiTargetTransformController_GetInterpolatorID {
// The ID of the interpolator at an index: the name of the extra target at that index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).



// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument)
class BSFixedString
{
public:
    const char* BSFixedString_QString() const;   // the string's text

    void* data;
};

// src: RTTI (NiAVObject; base NiObjectNET); the name field after CommonLibF4 NiObjectNET.h
class NiAVObject : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiMultiTargetTransformController); the targets as the NIF format names them (src: nif.xml (NifTools),
// Extra Targets).
class NiMultiTargetTransformController : public NiObject
{
public:
    const char* NiMultiTargetTransformController_GetInterpolatorID(uint16_t index);

    unsigned char unknown010[0x40];
    NiAVObject** extraTargets;   // 050
};

const char* NiMultiTargetTransformController::NiMultiTargetTransformController_GetInterpolatorID(uint16_t usIndex)
{
    return extraTargets[usIndex]->name.BSFixedString_QString();
}
}   // namespace ns_NiMultiTargetTransformController_GetInterpolatorID

// @f4 0x141c1c800  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:95
namespace ns_NiMultiTargetTransformController_GetInterpolatorIndex {
struct StringEntry;

struct NiAVObject {
    void* dispatch;
    uint32_t m_uiRefCount;
    FixedString name;
};

extern const uint16_t NiInterpController_INVALID_INDEX;
const char* BSFixedString_QString(const FixedString* name);

struct NiMultiTargetTransformController {
    unsigned char controllerState[0x50];
    NiAVObject** targets;
    uint16_t targetCount;

    uint16_t NiMultiTargetTransformController_GetInterpolatorIndex(const char* name) const;
};

uint16_t NiMultiTargetTransformController::NiMultiTargetTransformController_GetInterpolatorIndex(const char* pcID) const
{
    if (!pcID)
        return NiInterpController_INVALID_INDEX;

    for (uint16_t index = 0; index < targetCount; ++index)
    {
        const NiAVObject* target = targets[index];
        if (target && strcmp(BSFixedString_QString(&target->name), pcID) == 0)
            return index;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_NiMultiTargetTransformController_GetInterpolatorIndex

// @f4 0x141c1c8b0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:446
namespace ns_NiMultiTargetTransformController_GetInterpolatorIndexFx {
// The index of the interpolator with an ID: the first extra target with that name, or the invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 BSFixedString.h (RTTI names it as a template argument); compared by its data pointer
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

extern uint16_t NiInterpController_INVALID_INDEX;   // the invalid interpolator index


// src: RTTI (NiAVObject; base NiObjectNET); name after CommonLibF4 NiObjectNET.h
class NiAVObject : public NiObject
{
public:
    BSFixedString name;   // 010
};

// src: RTTI (NiMultiTargetTransformController); the targets as the NIF format names them (src: nif.xml (NifTools),
// Num Extra Targets, Extra Targets).
class NiMultiTargetTransformController : public NiObject
{
public:
    uint16_t NiMultiTargetTransformController_GetInterpolatorIndexFx(const BSFixedString& id) const;

    unsigned char unknown010[0x40];
    NiAVObject** extraTargets;   // 050
    uint16_t numExtraTargets;    // 058
};

uint16_t NiMultiTargetTransformController::NiMultiTargetTransformController_GetInterpolatorIndexFx(const BSFixedString& arName) const
{
    for (uint16_t i = 0; i < numExtraTargets; ++i)
    {
        NiAVObject* target = extraTargets[i];
        if (target && target->name == arName)
            return i;
    }
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_NiMultiTargetTransformController_GetInterpolatorIndexFx

// @f4 0x141c1c8f0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:115
struct TargetEntry_141c1c8f0
{
    uint8_t data[0x48];
};

struct Controller_141c1c8f0
{
    uint8_t pad[0x48];
    TargetEntry_141c1c8f0* entries; // 0x48
};

TargetEntry_141c1c8f0* NiMultiTargetTransformController_GetInterpolator(Controller_141c1c8f0* self, uint16_t index)
{
    return &self->entries[index];
}

// @f4 0x141c1c910  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:121
// Does nothing (an empty override or callback).
void NiMultiTargetTransformController_SetInterpolator()
{
}

// @f4 0x141c1cb30  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:218
namespace ns_NiMultiTargetTransformController_CreatePoseInterpolator {
// NiMultiTargetTransformController_CreatePoseInterpolator - NiMultiTargetTransformController::CreatePoseInterpolator  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
extern void* MemoryManager_Allocate(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern void NiQuaternion_FromRotation(void* aQuaternion, const void* aMatrix);
extern void* NiTransformInterpolator_ctor_NiQuatTransform(void* aInterpolator, const void* aPoseValue);

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiQuatTransform
{
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};





void* NiMultiTargetTransformController_CreatePoseInterpolator(NiMultiTargetTransformController* aController, unsigned __int16 usIndex)
{
    NiAVObject* target = aController->m_ppkTargets[usIndex];

    NiQuaternion kRotate;
    NiQuaternion_FromRotation(&kRotate, &target->m_kLocal.m_Rotate);

    float x = target->m_kLocal.m_Translate.x;
    float y = target->m_kLocal.m_Translate.y;
    float z = target->m_kLocal.m_Translate.z;
    float w = kRotate.m_fW;
    float rx = kRotate.m_fX;
    float ry = kRotate.m_fY;
    float rz = kRotate.m_fZ;
    float scale = target->m_kLocal.m_fScale;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x48, 0, false);
    if (result != nullptr)
    {
        NiQuatTransform pose;
        pose.m_kTranslate.x = x;
        pose.m_kTranslate.y = y;
        pose.m_kTranslate.z = z;
        pose.m_kRotate.m_fW = w;
        pose.m_kRotate.m_fX = rx;
        pose.m_kRotate.m_fY = ry;
        pose.m_kRotate.m_fZ = rz;
        pose.m_fScale = scale;
        return NiTransformInterpolator_ctor_NiQuatTransform(result, &pose);
    }
    return result;
}
}   // namespace ns_NiMultiTargetTransformController_CreatePoseInterpolator

// @f4 0x141c1cc70  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:230
// Does nothing (an empty override or callback).
void NiMultiTargetTransformController_SynchronizePoseInterpolator()
{
}

// @f4 0x141c1cc80  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:242
namespace ns_NiMultiTargetTransformController_CreateBlendInterpolator {
// The blend interpolator for an index: the controller's own one at that index, whatever the other arguments.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).




// src: RTTI (NiMultiTargetTransformController); the array is named in our own words.
class NiMultiTargetTransformController : public NiObject
{
public:
    NiBlendTransformInterpolator* NiMultiTargetTransformController_CreateBlendInterpolator(uint16_t index, bool, bool, float, uint8_t) const;

    unsigned char unknown010[0x38];
    NiBlendTransformInterpolator* blendInterpolators;   // 048
};

NiBlendTransformInterpolator* NiMultiTargetTransformController::NiMultiTargetTransformController_CreateBlendInterpolator(uint16_t usIndex, bool, bool, float,
                                                                               uint8_t) const
{
    return &blendInterpolators[usIndex];
}
}   // namespace ns_NiMultiTargetTransformController_CreateBlendInterpolator

// @f4 0x141c1cca0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:253
namespace ns_NiMultiTargetTransformController_GuaranteeTimeRange {
// src: reasoned. One interpolator held inline by the controller (72 bytes); vtable slot 53 updates it with the time
// and weight the controller was given.
class NiBlendTransformInterpolator {
public:
    virtual ~NiBlendTransformInterpolator();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void Update(float time, float weight);

    void* unk08;
    void* unk10;
    void* unk18;
    void* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    void* unk30;
    void* unk38;
    void* unk40;
};

// src: RTTI (.?AVNiMultiTargetTransformController@@); fields from this function
class NiMultiTargetTransformController {
public:
    virtual ~NiMultiTargetTransformController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext_m_pObject;
    NiBlendTransformInterpolator* interpolators;  // 48
    void* m_ppkTargets;
    uint16_t interpolatorCount;  // 58
};

// src: RTTI (slot 61 of NiMultiTargetTransformController's vtable) and a reasoned name. Passes the update on to every interpolator it holds.
void UpdateInterpolators(NiMultiTargetTransformController* controller, float fStartTime, float fEndTime)
{
    for (uint16_t i = 0; i < controller->interpolatorCount; ++i) {
        controller->interpolators[i].Update(fStartTime, fEndTime);
    }
}
}   // namespace ns_NiMultiTargetTransformController_GuaranteeTimeRange

// @f4 0x141c1cd20  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:268
namespace ns_NiMultiTargetTransformController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct NiMultiTargetTransformController
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool NiMultiTargetTransformController_TargetIsRequiredType(const NiMultiTargetTransformController* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_NiMultiTargetTransformController_TargetIsRequiredType

// @f4 0x141c1cd70  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:294
namespace ns_NiMultiTargetTransformController_ProcessClone {
class NiCloningProcess;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    bool GetAt(K akKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        const bool bFound = pFound != nullptr;
        if (bFound) {
            arValue = pFound->value;
        }
        return bFound;
    }

    uint64_t uiUnk00;
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    void* pAllocator;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class and member names)
class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
};

// src: PC_PDB_2019 (class name)
class NiBlendTransformInterpolator {
public:
    virtual ~NiBlendTransformInterpolator();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void ProcessClone(NiCloningProcess& kCloning);   // slot 32

    uint8_t unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (class name)
class NiTimeController {
public:
    virtual ~NiTimeController();
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk08[0x28 - 0x08];
};

// src: PC_PDB_2019 (class name)
class NiInterpController : public NiTimeController {
};

// src: PC_PDB_2019 (class and member names)
class NiMultiTargetTransformController : public NiInterpController {
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);

    uint8_t unk28[0x48 - 0x28];
    NiBlendTransformInterpolator* m_pkBlendInterps;
    NiAVObject** m_ppkTargets;
    unsigned short m_usNumInterps;
};

// src: PC_PDB_2019 0x141c1cd70
void NiMultiTargetTransformController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    NiObject* pkClone = nullptr;
    kCloning.m_kCloneMap.GetAt(reinterpret_cast<NiObject*>(this), pkClone);
    NiMultiTargetTransformController* pkDest = reinterpret_cast<NiMultiTargetTransformController*>(pkClone);

    for (unsigned short us = 0; us < m_usNumInterps; us++) {
        m_pkBlendInterps[us].ProcessClone(kCloning);
        NiAVObject* pkTarget = m_ppkTargets[us];
        if (pkTarget) {
            pkDest->m_ppkTargets[us] = (kCloning.m_kCloneMap.GetAt(pkTarget, pkClone)) ? reinterpret_cast<NiAVObject*>(pkClone) : nullptr;
        }
    }
}
}   // namespace ns_NiMultiTargetTransformController_ProcessClone

// @f4 0x141c1cee0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:184
extern "C" void* memcpy(void* dst, const void* src, size_t n);
void NiFree(void* p);
void operator_delete_array(void* block) throw();

class Element_141c1cee0
{
public:
    virtual void* Destroy(uint32_t flags);   // slot 0: vector deleting destructor
};

class Array_141c1cee0
{
public:
    void NiMultiTargetTransformController_ReAllocateStorage(uint16_t newSize);
    void NiMultiTargetTransformController_AllocateStorage(uint16_t newSize);

    char pad00[0x48];
    Element_141c1cee0* elements;    // 0x48
    void** data;                    // 0x50
    uint16_t capacity;              // 0x58
};

void Array_141c1cee0::NiMultiTargetTransformController_ReAllocateStorage(uint16_t newSize)
{
    uint16_t oldSize = capacity;
    if (oldSize < newSize)
    {
        void** oldData = data;
        if (elements)
        {
            uint32_t count = ((uint32_t*)elements)[-2];
            if (count)
                elements->Destroy(3);
            else
                operator_delete_array((char*)elements - 8);
        }
        elements = 0;
        data = 0;
        NiMultiTargetTransformController_AllocateStorage(newSize);
        memcpy(data, oldData, (size_t)oldSize << 3);
        NiFree(oldData);
    }
}

// @f4 0x141c1cf80  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:262
namespace ns_NiMultiTargetTransformController_InterpolatorIsCorrectType {
// Tells whether an interpolator suits this controller: asks the interpolator whether it supports transform
// values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    // Slots 0x100-0x190 are not used here; named by their offsets.
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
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
    virtual bool IsTransformValueSupported() const;   // whether the interpolator supports transform values

    unsigned char unknown008[0x8];
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiMultiTargetTransformController)
class NiMultiTargetTransformController : public NiObject
{
public:
    bool NiMultiTargetTransformController_InterpolatorIsCorrectType(NiInterpolator* interpolator, uint16_t index) const;
};

bool NiMultiTargetTransformController::NiMultiTargetTransformController_InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, uint16_t usIndex) const
{
    return pkInterpolator->IsTransformValueSupported();
}
}   // namespace ns_NiMultiTargetTransformController_InterpolatorIsCorrectType

// @f4 0x141c1d0e0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:318
// Same code as 0x14019c020 (matched). Original name unknown.
void NiMultiTargetTransformController_CreateObject();

void CreateNS_NiMultiTargetTransformController_Create(void)
{
    NiMultiTargetTransformController_CreateObject();
    return;
}

// @f4 0x141c1d0f0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.inl:18
namespace ns_NiMultiTargetTransformController_ctor {
struct NiMultiTargetTransformController
{
	void** pVtable;
	char pad08[0x40];
	unsigned __int64 m_pkBlendInterps;
	unsigned __int64 m_ppkTargets;
	unsigned short m_usNumInterps;
};
extern void* NiMultiTargetTransformController_vftable[];
void NiInterpController_ctor(NiMultiTargetTransformController* apThis);

NiMultiTargetTransformController* NiMultiTargetTransformController_ctor(NiMultiTargetTransformController* apThis)
{
	NiInterpController_ctor(apThis);
	apThis->pVtable = NiMultiTargetTransformController_vftable;
	apThis->m_pkBlendInterps = 0;
	apThis->m_ppkTargets = 0;
	apThis->m_usNumInterps = 0;
	return apThis;
}
}   // namespace ns_NiMultiTargetTransformController_ctor

// @f4 0x141c1d170
namespace ns_NiBlendTransformInterpolator_vector_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*,void*);
void MemoryManager_Deallocate(void*,void*,int);
void NiBlendInterpolator_dtor(void* object);


struct ArrayHeader_141c1d170
{
    int32_t count;
    int32_t unk04;
};

static inline void ReleaseBlock_141c1d170(void* block)
{
    if ((*&MemoryManager_Instance_uiinitFence) != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (void*)(&MemoryManager_Instance_uiinitFence));
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

void* NiBlendTransformInterpolator_vector_deleting_dtor(NiBlendTransformInterpolator* elements, uint32_t flags)
{
    if (flags & 2)
    {
        ArrayHeader_141c1d170* header = (ArrayHeader_141c1d170*)elements - 1;
        int32_t count = header->count;
        NiBlendTransformInterpolator* element = elements + count;
        for (count = count - 1; count >= 0; --count)
            NiBlendInterpolator_dtor(--element);
        if (flags & 1)
            ReleaseBlock_141c1d170(header);
        return header;
    }
    NiBlendInterpolator_dtor(elements);
    if (flags & 1)
        ReleaseBlock_141c1d170(elements);
    return elements;
}
}   // namespace ns_NiBlendTransformInterpolator_vector_deleting_dtor

// @f4 0x142af09b0  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.cpp:25
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiMultiTargetTransformController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiMultiTargetTransformController type by name.  src: STRING "NiMultiTargetTransformController"
void init_NiMultiTargetTransformController_ms_RTTI()
{
    NiRTTI_ctor(&NiMultiTargetTransformController_ms_RTTI, "NiMultiTargetTransformController", &NiInterpController_ms_RTTI);
}
