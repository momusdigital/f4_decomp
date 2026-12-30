// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include <stdint.h>
#include <float.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <string.h>
#include "BSTArray.h"
#include <stddef.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/FixedString.h"
#include "shared/Member10_Object.h"
#include "shared/OwnedRef.h"
#include "shared/NiBinaryStream.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/RefCounted.h"
#include "NiObjectNET.h"
#include "shared/NiTMallocInterface.h"
#include "fields/NiControllerSequence.h"
#include "fields/NiStringPalette.h"
#include "types/NiRTTI.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "types/NiControllerManager.h"
#include "types/BSAnimNote.h"
#include "types/NiInterpolator.h"
#include "types/NiStringPalette.h"
#include "types/NiInterpController.h"
#include "types/NiBlendInterpolator.h"
#include "types/NiTextKeyExtraData.h"

// @f4 0x141c125c0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2551
struct SeqRefObj {
    virtual ~SeqRefObj() {}
    virtual void DeleteThis() {}
    uint32_t refCount; // +8
};

struct SeqSource {
    uint8_t pad[8];
    uint32_t type; // +8
};

struct SeqTarget {
    uint8_t pad0[0x38];
    SeqRefObj* first;      // +0x38
    uint8_t pad1[0x20];
    SeqRefObj* second;     // +0x60
    uint8_t pad2[0x40];
    SeqRefObj** list;      // +0xa8
    uint16_t listCount;    // +0xb0
};

extern void NiObject_LinkObject(SeqTarget* self, SeqSource* src);
extern SeqRefObj* NiStream_GetObjectFromLinkID(SeqSource* src);

void NiControllerSequence_LinkObject(SeqTarget* self, SeqSource* src)
{
    NiObject_LinkObject(self, src);
    SeqRefObj* obj = NiStream_GetObjectFromLinkID(src);
    SeqRefObj* old = self->first;
    if (old != obj) {
        if (obj) _InterlockedIncrement((long*)&obj->refCount);
        self->first = obj;
        if (old) {
            uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
            if (remaining == 0) old->DeleteThis();
        }
    }
    self->second = NiStream_GetObjectFromLinkID(src);
    uint16_t i = 0;
    if (src->type - 0x16 <= 6) {
        NiStream_GetObjectFromLinkID(src);
        self->list = 0;
        self->listCount = i;
    }
    if (src->type > 0x1c && i < self->listCount) {
        do {
            SeqRefObj* item = NiStream_GetObjectFromLinkID(src);
            SeqRefObj** slot = &self->list[i];
            SeqRefObj* cur = *slot;
            if (cur != item) {
                if (item) _InterlockedIncrement((long*)&item->refCount);
                *slot = item;
                if (cur) {
                    uint32_t remaining = _InterlockedDecrement((long*)&cur->refCount);
                    if (remaining == 0) cur->DeleteThis();
                }
            }
            ++i;
        } while (i < self->listCount);
    }
}

// @f4 0x141c126b0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2426
namespace ns_NiControllerSequence_RegisterStreamables {
class NiObject;


class NiObject : public NiRefObject
{
public:
    // Virtual names and order: src: modding community (CommonLibF4 layout); slot positions confirmed by the match.
    virtual const NiRTTI* GetRTTI() const;
    virtual void* IsNode();
    virtual const void* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& a_cloning);
    virtual void LoadBinary(NiStream& a_stream);
    virtual void LinkObject(NiStream& a_stream);
    virtual bool RegisterStreamables(NiStream& a_stream);
    virtual void SaveBinary(NiStream& a_stream);
    virtual bool IsEqual(NiObject* a_object);
};

class NiInterpolator : public NiObject
{
};

class NiInterpController : public NiObject
{
};

class NiBlendInterpolator;
class NiTextKeyExtraData : public NiObject
{
};

class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        NiInterpolator* interpolator;       // 00
        NiInterpController* interpCtlr;     // 08
        NiBlendInterpolator* blendInterp;   // 10
        uint8_t blendIdx;                   // 18
        uint8_t priority;                   // 19
    };

    class IDTag
    {
    public:
        BSFixedString avObjectName;     // 00
        BSFixedString propertyType;     // 08
        BSFixedString ctlrType;         // 10
        BSFixedString ctlrID;           // 18
        BSFixedString interpolatorID;   // 20
    };

    virtual bool RegisterStreamables(NiStream& a_stream);

    BSFixedString name;                 // 10
    uint32_t arraySize;                 // 18
    uint32_t arrayGrowBy;               // 1C
    InterpArrayItem* interpArray;       // 20
    IDTag* idTagArray;                  // 28
    float seqWeight;                    // 30
    NiTextKeyExtraData* textKeys;       // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t m_pkOwner;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t m_pkPartnerSequence;                     // 80
    BSFixedString accumRootName;        // 88
    uint64_t m_pkAccumRoot;                     // 90
    uint64_t m_spDeprecatedStringPalette_m_pObject;                     // 98
    uint64_t unkA0;                     // A0
    NiObject** spAnimNotesA;                   // A8
    uint16_t usNumNotes;                     // B0
};

// src: PC_PDB_2019 0x141c126b0
bool NiControllerSequence::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream)) {
        return false;
    }

    for (uint32_t i = 0; i < arraySize; ++i) {
        InterpArrayItem& item = interpArray[i];
        if (item.interpolator) {
            item.interpolator->RegisterStreamables(kStream);
        }
        if (item.interpCtlr) {
            item.interpCtlr->RegisterStreamables(kStream);
        }

        IDTag& tag = idTagArray[i];
        kStream.RegisterFixedString(tag.avObjectName);
        kStream.RegisterFixedString(tag.propertyType);
        kStream.RegisterFixedString(tag.ctlrType);
        kStream.RegisterFixedString(tag.ctlrID);
        kStream.RegisterFixedString(tag.interpolatorID);
    }

    if (textKeys) {
        textKeys->RegisterStreamables(kStream);
    }

    kStream.RegisterFixedString(name);
    kStream.RegisterFixedString(accumRootName);

    for (uint16_t i = 0; i < usNumNotes; ++i) {
        spAnimNotesA[i]->RegisterStreamables(kStream);
    }

    return true;
}
}   // namespace ns_NiControllerSequence_RegisterStreamables

// @f4 0x141c12810  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2454
namespace ns_NiControllerSequence_SaveBinary {
struct NiBinaryStream {
    struct Methods {
        void* unknown[6];
        size_t (*write)(NiBinaryStream*, const void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Write(const T& value) {
        m_uiAbsoluteCurrentPos += methods->write(this, &value, sizeof(value));
    }
};

struct NiStream {
    struct Methods {
        void* preceding[11];
        void (*saveLink)(NiStream*, const NiObject*);
    };
    const Methods* methods;
    uint8_t unknown08[0x398];
    NiBinaryStream* output;

    void SaveLink(const NiObject* object) { methods->saveLink(this, object); }
};

void NiStream_SaveFixedString(NiStream&, const BSFixedString&);
void NiObject_SaveBinary(NiObject*, NiStream&);


class NiControllerSequence : public NiObject {
public:
    struct InterpArrayItem {
        NiObject* interpolator;
        NiObject* controller;
        NiObject* blendInterpolator;
        uint8_t blendIndex, priority;
    };
    struct IDTag {
        BSFixedString objectName, propertyType, controllerType, controllerID, interpolatorID;
    };
    BSFixedString name;
    uint32_t arraySize, growBy;
    InterpArrayItem* items;
    IDTag* tags;
    float weight;
    NiObject* textKeys;
    uint32_t cycleType;
    float frequency, beginKeyTime, endKeyTime;
    uint8_t timingState[0x10];
    NiObject* owner;
    uint8_t playbackState[0x20];
    BSFixedString accumRootName;
    uint8_t rootState[0x18];
    NiObject** animNotes;
    uint16_t numNotes;

    void SaveBinary(NiStream& stream);
};

static_assert(sizeof(NiControllerSequence::InterpArrayItem) == 0x20, "interpolator slot");
static_assert(sizeof(NiControllerSequence::IDTag) == 0x28, "identifier tag");

// src: NiControllerSequence RTTI and CommonLibF4's sequence and IDTag layouts.
void NiControllerSequence::SaveBinary(NiStream& kStream)
{
    NiObject_SaveBinary(this, kStream);
    NiStream_SaveFixedString(kStream, name);
    kStream.output->Write(arraySize);
    kStream.output->Write(growBy);

    for (uint32_t i = 0; i < arraySize; ++i) {
        const InterpArrayItem& item = items[i];
        kStream.SaveLink(item.interpolator);
        kStream.SaveLink(item.controller);
        kStream.output->Write(item.priority);
        const IDTag& tag = tags[i];
        NiStream_SaveFixedString(kStream, tag.objectName);
        NiStream_SaveFixedString(kStream, tag.propertyType);
        NiStream_SaveFixedString(kStream, tag.controllerType);
        NiStream_SaveFixedString(kStream, tag.controllerID);
        NiStream_SaveFixedString(kStream, tag.interpolatorID);
    }
    kStream.output->Write(weight);
    kStream.SaveLink(textKeys);
    kStream.output->Write(cycleType);
    kStream.output->Write(frequency);
    kStream.output->Write(beginKeyTime);
    kStream.output->Write(endKeyTime);
    kStream.SaveLink(owner);
    NiStream_SaveFixedString(kStream, accumRootName);
    kStream.output->Write(numNotes);
    for (uint16_t i = 0; i < numNotes; ++i)
        kStream.SaveLink(animNotes[i]);
}
}   // namespace ns_NiControllerSequence_SaveBinary

// @f4 0x141c12c70  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2488
namespace ns_NiControllerSequence_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* NiControllerSequence_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0xb8-byte object under TLS tag 0x74.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x74);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0xb8, 0, false);
    if (obj) {
        return NiControllerSequence_ctor(obj);
    }
    return 0;
}
}   // namespace ns_NiControllerSequence_CreateObject

// @f4 0x141c131c0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:152
namespace ns_NiControllerSequence_CreateSequenceFromFile_char {
struct Object;
struct NiControllerSequence;
struct NiRefObject;

struct Object
{
    NiControllerSequence* m0; // +0x0
};

struct NiControllerSequence
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* NiStream_ctor(void*, int, void*);
void* NiStream_dtor(void*);
unsigned char NiStream_Load_char(void*, void*);
void* NiControllerSequence_CreateSequenceFromFile_NiStream(void*, int, void*);

void NiControllerSequence_CreateSequenceFromFile_char(void* pcFilename, unsigned int uiIndex, Object* apArg3)
{
    unsigned char kStream[1792];
    NiRefObject* spTempControllerSequence;
    NiStream_ctor(kStream, uiIndex, apArg3);
    spTempControllerSequence = 0;
    unsigned char result2 = NiStream_Load_char(kStream, pcFilename);
    if (result2 == 0 && apArg3->m0 != 0)
    {
        NiControllerSequence* value3 = apArg3->m0;
        apArg3->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
        }
    }
    NiControllerSequence_CreateSequenceFromFile_NiStream(kStream, uiIndex, &spTempControllerSequence);
    if (apArg3->m0 != (void*)spTempControllerSequence)
    {
        NiControllerSequence* value7 = apArg3->m0;
        if (spTempControllerSequence != 0)
        {
            void* value6 = apArg3->m0;
            _InterlockedIncrement((long*)&spTempControllerSequence->m_uiRefCount);
            value7 = (NiControllerSequence*)value6;
        }
        apArg3->m0 = (NiControllerSequence*)spTempControllerSequence;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m_uiRefCount) == 0)
            {
                value7->DeleteThis();
            }
        }
    }
    if (spTempControllerSequence != 0)
    {
        if (_InterlockedDecrement((long*)&spTempControllerSequence->m_uiRefCount) == 0)
        {
            spTempControllerSequence->DeleteThis();
        }
    }
    NiStream_dtor(kStream);
}
}   // namespace ns_NiControllerSequence_CreateSequenceFromFile_char

// @f4 0x141c133b0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:182
void NiStream_ctor(uint64_t);
void NiStream_dtor(uint64_t);
uint64_t NiStream_Load_char(uint64_t, uint64_t);
uint8_t NiControllerSequence_CreateAllSequencesFromFile_NiStream(uint64_t, uint64_t);

uint8_t NiControllerSequence_CreateAllSequencesFromFile_char(uint64_t pcFilename,uint64_t kSequences)
{
  char value1;
  uint8_t value2;
  uint64_t niStream;
  uint8_t value4 [1792];

  NiStream_ctor((uint64_t)(value4));
  value1 = (char)(NiStream_Load_char((uint64_t)(value4), (uint64_t)(pcFilename)));
  if (value1 == 0) {
    value2 = 0;
  }
  else {
    niStream = NiControllerSequence_CreateAllSequencesFromFile_NiStream((uint64_t)(value4), (uint64_t)(kSequences));
    value2 = (uint8_t)niStream;
  }
  NiStream_dtor((uint64_t)(value4));
  return value2;
}

// @f4 0x141c136f0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2842
namespace ns_NiControllerSequence_SetPhase {
// src: PC_PDB_2019 (class name).  Reasoned field.
class NiInterpolator {
public:
    virtual ~NiInterpolator();

    uint8_t unk08[0x18 - 0x08];
    float m_fLastTime;
};

class NiTextKeyExtraData;


// src: PC_PDB_2019 (class name)
// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
    };

    void SetPhase(float afPhase, bool abUpdateControllers);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// Whether a controller type name is "NiTransformController" (checked by two of its letters).
inline bool IsTransformController(const char* apcType)
{
    return apcType && apcType[2] == 'T' && apcType[7] == 'f';
}

// src: PC_PDB_2019 0x141c136f0
void NiControllerSequence::SetPhase(float afPhase, bool abUpdateControllers)
{
    const float fOffset = afPhase + m_fBeginKeyTime;
    if (abUpdateControllers) {
        for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
            IDTag& kTag = m_pkIDTagArray[ui];
            if (m_pkInterpArray[ui].m_spInterpolator && kTag.m_kCtlrType.QString() &&
                !IsTransformController(kTag.m_kCtlrType.QString())) {
                m_pkInterpArray[ui].m_spInterpolator->m_fLastTime = afPhase;
            }
        }
    }
    m_fOffset = fOffset;
}
}   // namespace ns_NiControllerSequence_SetPhase

// @f4 0x141c138f0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:282
namespace ns_NiControllerSequence_RemoveInterpolator {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct InterpArrayItem {
    RefCounted* ptr;
    char pad08[0x18];
};

struct IDTag {
    char pad[0x28];
};

void NiControllerSequence_InterpArrayItem_ClearValues(InterpArrayItem* slot);
void NiControllerSequence_IDTag_ClearValues(IDTag* slot);

struct NiControllerSequence {
    char pad00[0x20];
    InterpArrayItem* slots;      // 0x20
    IDTag* m_pkIDTagArray;    // 0x28

    void NiControllerSequence_RemoveInterpolator(uint32_t index);
};

static inline void Release(RefCounted* p)
{
    if (p) {
        if (AtomicDecrement(&p->refCount) == 0) {
            typedef void (__fastcall *Fn)(void*);
            (*(Fn**)p)[1](p);
        }
    }
}

void NiControllerSequence::NiControllerSequence_RemoveInterpolator(uint32_t uiIndex)
{
    RefCounted* old = slots[uiIndex].ptr;
    if (old)
        _InterlockedIncrement(&old->refCount);
    NiControllerSequence_InterpArrayItem_ClearValues(&slots[uiIndex]);
    NiControllerSequence_IDTag_ClearValues(&m_pkIDTagArray[uiIndex]);
    RefCounted* copy = old;
    if (copy)
        _InterlockedIncrement(&copy->refCount);
    Release(copy);
    Release(old);
}
}   // namespace ns_NiControllerSequence_RemoveInterpolator

// @f4 0x141c13980  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:289
// src: PC_PDB_2019 0x141c13980 (declaration types; members are read and written at byte offsets)

void NiControllerSequence_IDTag_ClearValues(uint8_t*);
void NiControllerSequence_InterpArrayItem_ClearValues(uint8_t*);

void NiControllerSequence_RemoveInterpolator_NiPointer(uint8_t* self, uint32_t uiIndex, uint8_t* aspInterpolator)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    int32_t interlockedDecrement;
    int32_t interlockedDecrement2;
    t0 = *(uint64_t *)&((fields::NiControllerSequence *)self)->m_pkInterpArray;
    t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)((uint64_t)uiIndex << (uint8_t)0x5) + t0));
    if ((t1 != (uint64_t)0)) {
        _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
        v0 = t1;
    } else {
        v0 = (uint64_t)0;
    }
    NiControllerSequence_InterpArrayItem_ClearValues((uint8_t*)(*(uint64_t *)&((fields::NiControllerSequence *)self)->m_pkInterpArray + ((uint64_t)uiIndex << (uint8_t)0x5)));
    NiControllerSequence_IDTag_ClearValues((uint8_t*)(*(uint64_t *)&((fields::NiControllerSequence *)self)->m_pkIDTagArray + (((uint64_t)uiIndex + ((uint64_t)uiIndex * (uint64_t)4)) * (uint64_t)8)));
    t2 = *(uint64_t*)(aspInterpolator);
    if ((t2 != v0)) {
        if ((v0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)v0 + 0x8));
            v1 = v0;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(aspInterpolator) = v1;
        if ((t2 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
            }
        }
        v2 = v1;
    } else {
        v2 = v0;
    }
    if ((v2 != (uint64_t)0)) {
        interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)v2 + 0x8));
        if ((interlockedDecrement2 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)v2) + 0x8))(v2);
        }
        v3 = v2;
    } else {
        v3 = (uint64_t)0;
    }
}

// @f4 0x141c14300  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:390
namespace ns_NiControllerSequence_GetTimeAt_NiTextKeyMatch {
// src: PC_PDB_2019 (class and member names)
class NiTextKeyMatch {
public:
    virtual ~NiTextKeyMatch();
    virtual void VirtualFunction01();
    virtual bool IsKeyMatch(const BSFixedString& kText);   // slot 2
};

// src: PC_PDB_2019 (class and member names)
class NiTextKey {
public:
    float GetTime() const { return m_fTime; }
    const BSFixedString& GetText() const { return m_kText; }

    float m_fTime;
    BSFixedString m_kText;
};

// src: PC_PDB_2019 (class and member names)
class NiTextKeyExtraData {
public:
    NiTextKey* GetKeys(unsigned int& uiNumKeys) const
    {
        uiNumKeys = m_uiNumKeys;
        return m_pKeys;
    }

    uint8_t unk00[0x18];
    unsigned int m_uiNumKeys;
    NiTextKey* m_pKeys;
};


// src: PC_PDB_2019 (class and member names)
class NiControllerSequence {
public:
    enum CycleType {
        LOOP,
        REVERSE,
        CLAMP
    };

    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
    float ComputeScaledTime(float fTime, bool bStoreLastTime);

    uint8_t unk00[0x38];
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t unk50[0x6c - 0x50];
    float m_fOffset;
};

// src: PC_PDB_2019 0x141c14300
float NiControllerSequence::GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime)
{
    float fMatchTime = m_fBeginKeyTime;
    const float fScaledTime = ComputeScaledTime(fCurrentTime + m_fOffset, false);
    bool bFirstMatch = m_eCycleType == LOOP;
    bool bFound = false;
    if (m_spTextKeys) {
        unsigned int uiNumKeys;
        NiTextKey* pkKeys = m_spTextKeys->GetKeys(uiNumKeys);
        bool bAhead = false;
        for (unsigned int ui = 0; ui < uiNumKeys; ui++) {
            if (pkMatchObject->IsKeyMatch(pkKeys[ui].GetText())) {
                const float fKeyTime = pkKeys[ui].GetTime();
                bFound = true;
                if (fKeyTime >= fScaledTime) {
                    fMatchTime = fKeyTime;
                    bAhead = true;
                    break;
                }
                if (bFirstMatch) {
                    fMatchTime = fKeyTime;
                    bFirstMatch = false;
                }
            }
        }
        if (bFound) {
            if (!bAhead && m_eCycleType == LOOP) {
                fMatchTime += m_fEndKeyTime - m_fBeginKeyTime;
            }
            return (fMatchTime - fScaledTime) / m_fFrequency + fCurrentTime;
        }
    }
    return -FLT_MAX;
}
}   // namespace ns_NiControllerSequence_GetTimeAt_NiTextKeyMatch

// @f4 0x141c14430  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:447
namespace ns_NiControllerSequence_GetKeyTimeAt_BSFixedString {
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char real_ff7fffff[];
extern unsigned char str_empty[];
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiTextKeyMatch_vftable[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char BSFixedString_QEmptyString_local_static_guard[];
extern unsigned char NiRefObject_ms_uiObjects[];
void BSFixedString_ctor(__int64);
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSFixedString_operator_assign(__int64, __int64);
void atexit_atonexit(__int64);

struct StackPair1
{
    __int64 v_l40;
    __int64 v_l32;
};

float NiControllerSequence_GetKeyTimeAt_BSFixedString(__int64 self, __int64 kTextKey)
{
    struct { __int64 q[2]; } kMatchObject;
    unsigned int v1007;
    __int64 v1008;

    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1040;
    float v1041;
    __int64 v1044;
    unsigned int v1045;
    __int64 v1046;
    __int64 v_l402;
    __int64 v_l322;
    __int64 v_l323;
    __int64 v1076;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    __int64 v1098;
    unsigned char v1103;
    float v1112;
    __int64 v_l324;
    __int64 v_l403;
    float v1143;
    __int64 v1148;
    __int64 v1149;
    StackPair1 pair1;
    unsigned char t1;
    __int64 t7;
    __int64 t22;
    v1007 = (unsigned int)((int)(*(int*)BSFixedString_QEmptyString_local_static_guard));
    v1008 = (__int64)((__int64)(kTextKey));

    t1 = (unsigned char)((unsigned char)(v1007) & (unsigned char)1);
    if (t1 == (unsigned char)0) {
        v1010 = (unsigned int)(v1007 | (unsigned int)1);
        v1011 = (__int64)((__int64)str_empty);
        v1012 = (__int64)((__int64)BSFixedString_QEmptyString_empty);
        *(int*)BSFixedString_QEmptyString_local_static_guard = (int)(v1010);
        BSFixedString_ctor_char((__int64)(v1012), (__int64)(v1011));
        v1026 = (__int64)((__int64)atexit_BSFixedString_QEmptyString_empty);
        atexit_atonexit((__int64)(v1026));
    }
    v1040 = (__int64)((__int64)(*(__int64*)BSFixedString_QEmptyString_empty));
    if ((__int64)*(__int64*)((char*)(v1008)) == v1040) {
        v1041 = (float)((float)(*(float*)real_ff7fffff));
        return (float)(v1041);
    }
    v1044 = (__int64)((__int64)NiRefObject_vftable);
    v1045 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)&kMatchObject)) = (__int64)(v1044);
    *(int*)((char*)((__int64)&kMatchObject) + 8) = (int)(v1045);
    t7 = (__int64)((__int64)NiRefObject_ms_uiObjects);
    _InterlockedIncrement((long*)(t7));
    v1046 = (__int64)((__int64)NiTextKeyMatch_vftable);
    v_l402 = (__int64)((__int64)&pair1.v_l40);
    *(__int64*)((char*)((__int64)&kMatchObject)) = (__int64)(v1046);
    BSFixedString_ctor((__int64)(v_l402));
    v_l322 = (__int64)((__int64)&pair1.v_l32);
    BSFixedString_ctor((__int64)(v_l322));
    v_l323 = (__int64)((__int64)&pair1.v_l32);
    v1076 = (__int64)(v1008);
    BSFixedString_operator_assign((__int64)(v_l323), (__int64)(v1076));
    v1090 = (__int64)(*(__int64*)((char*)(self) + 56));
    if (v1090 != (__int64)0) {
        v1091 = (unsigned int)(*(int*)((char*)(v1090) + 24));
        v1092 = (__int64)(*(__int64*)((char*)(v1090) + 32));
        if (v1091 != (unsigned int)0) {
            do {
                v1093 = (unsigned int)(v1045);
                v1094 = (__int64)(v1092 + (__int64)8);
                v1095 = (__int64)((__int64)&kMatchObject);
                v1096 = (__int64)(v1093 << (unsigned char)4);
                v1097 = (__int64)(v1094 + v1096);
                v1098 = (__int64)(*(__int64*)((char*)((__int64)&kMatchObject)));
                v1103 = (unsigned char)((unsigned char (*)(__int64, __int64))(*(__int64*)((char*)(v1098) + 16)))((__int64)(v1095), (__int64)(v1097));
                if (v1103 != (unsigned char)0) goto LCopy;
                v1045 = (unsigned int)(v1045 + (unsigned int)1);
            } while (v1045 < v1091);
        }
    }
    v1112 = (float)((float)(*(float*)real_ff7fffff));
    LocalL:;
    v_l324 = (__int64)((__int64)&pair1.v_l32);
    *(__int64*)((char*)((__int64)&kMatchObject)) = (__int64)(v1046);
    BSFixedString_dtor((__int64)(v_l324));
    v_l403 = (__int64)((__int64)&pair1.v_l40);
    BSFixedString_dtor((__int64)(v_l403));
    v1143 = (float)(v1112);
    *(__int64*)((char*)((__int64)&kMatchObject)) = (__int64)(v1044);
    t22 = (__int64)((__int64)NiRefObject_ms_uiObjects);
    _InterlockedDecrement((long*)(t22));
    return (float)(v1143);
    LCopy:;
    v1148 = (unsigned int)(v1045);
    v1149 = (__int64)(v1148 + v1148);
    v1112 = (float)(*(float*)((char*)(v1092) + (v1149)*8));
    goto LocalL;
}
}   // namespace ns_NiControllerSequence_GetKeyTimeAt_BSFixedString

// @f4 0x141c14590  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:460
namespace ns_NiControllerSequence_GetKeyTimeAt_NiTextKeyMatch {
extern float real_ff7fffff;

struct NiTextKeyMatch {
	virtual void unk00();
	virtual void DeleteThis();
	virtual bool Matches(void* entry);
};

struct NiTextKey {
	float m_fTime;
	uint32_t unk04;
	uint8_t key[8];
};

struct NiTextKeyExtraData {
	uint8_t unk00[0x18];
	uint32_t count;
	uint32_t unk1c;
	NiTextKey* pairs;
};

struct NiControllerSequence {
	uint8_t unk00[0x38];
	NiTextKeyExtraData* m_spTextKeys;

	float NiControllerSequence_GetKeyTimeAt_NiTextKeyMatch(NiTextKeyMatch* matcher);
};

float NiControllerSequence::NiControllerSequence_GetKeyTimeAt_NiTextKeyMatch(NiTextKeyMatch* pkMatchObject)
{
	if (pkMatchObject && m_spTextKeys) {
		NiTextKey* pairs = m_spTextKeys->pairs;
		uint32_t count = m_spTextKeys->count;
		for (uint32_t i = 0; i < count; ++i) {
			if (pkMatchObject->Matches(pairs[i].key))
				return pairs[i].m_fTime;
		}
		return real_ff7fffff;
	}
	return real_ff7fffff;
}
}   // namespace ns_NiControllerSequence_GetKeyTimeAt_NiTextKeyMatch

// @f4 0x141c14670  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:346
namespace ns_NiControllerSequence_GetObjectNameAt {
char* BSFixedString_QString(void* entry);
int FormatTextBuffer(char* buffer, unsigned __int64 bufferSize, const char* format, ...);
extern char str_PROP[];
extern char str_s_s_s_4[];

// One 32-byte record in the table that marks which entries are present.
struct InterpArrayItem {
    uint64_t present;
    char reserved[0x18];
};

// One 40-byte text entry: two string references followed by unused fields.
struct IDTag {
    void* first;
    void* second;
    char reserved[0x18];
};

struct NiControllerSequence {
    char reserved0[0x20];
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    void GetObjectNameAt(uint32_t index, char* out);
};

// Builds the display text for the indexed entry into the caller's buffer.
// src: Fallout 4 PC 1.10.163 executable, layout from the access pattern
void NiControllerSequence::GetObjectNameAt(uint32_t uiIndex, char* pcObjectName)
{
    if (pcObjectName == nullptr) {
        return;
    }

    if (m_pkInterpArray[uiIndex].present == 0) {
        *pcObjectName = 0;
        return;
    }

    IDTag* entry = &m_pkIDTagArray[uiIndex];
    size_t size = strlen(BSFixedString_QString(&entry->first)) + 1;

    if (BSFixedString_QString(&entry->second) != nullptr) {
        size += (uint32_t)strlen(BSFixedString_QString(&entry->second)) + 6;
        FormatTextBuffer(pcObjectName, size, str_s_s_s_4,
                         BSFixedString_QString(&entry->first), str_PROP,
                         BSFixedString_QString(&entry->second));
    } else {
        strcpy_s(pcObjectName, size, BSFixedString_QString(&entry->first));
    }
}
}   // namespace ns_NiControllerSequence_GetObjectNameAt

// @f4 0x141c14840  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2300
namespace ns_NiControllerSequence_IDTag_RegisterStreamables {
class NiStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t RegisterFixedString(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t RegisterFixedString(uint64_t) = 0;
};
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t RegisterFixedString(uint64_t) = 0;
};
class DispatchInterface_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t RegisterFixedString(uint64_t) = 0;
};
class DispatchInterface_57 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t RegisterFixedString(uint64_t) = 0;
};

uint64_t NiControllerSequence_IDTag_RegisterStreamables(uint64_t self, uint64_t kStream)
{
    reinterpret_cast<NiStream*>(kStream)->RegisterFixedString(self);
    reinterpret_cast<DispatchInterface_26*>(kStream)->RegisterFixedString(self + 0x8);
    reinterpret_cast<DispatchInterface_33*>(kStream)->RegisterFixedString(self + 0x10);
    reinterpret_cast<DispatchInterface_40*>(kStream)->RegisterFixedString(self + 0x18);
    return reinterpret_cast<DispatchInterface_57*>(kStream)->RegisterFixedString(self + 0x20);
}
}   // namespace ns_NiControllerSequence_IDTag_RegisterStreamables

// @f4 0x141c148b0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2310
namespace ns_NiControllerSequence_IDTag_SaveBinary {
struct IDTag
{
    uint64_t field00;           // 0x00
    uint64_t field08;           // 0x08
    uint64_t field10;           // 0x10
    uint64_t field18;           // 0x18
    uint64_t field20;           // 0x20
    void SaveBinary(void* stream);
};

void NiStream_SaveFixedString(void* stream, uint64_t* value);

// Streams the five 64-bit fields in order.
void IDTag::SaveBinary(void* kStream)
{
    NiStream_SaveFixedString(kStream, &field00);
    NiStream_SaveFixedString(kStream, &field08);
    NiStream_SaveFixedString(kStream, &field10);
    NiStream_SaveFixedString(kStream, &field18);
    NiStream_SaveFixedString(kStream, &field20);
}
}   // namespace ns_NiControllerSequence_IDTag_SaveBinary

// @f4 0x141c14910  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2320
uint64_t NiStream_LoadFixedString(uint64_t, uint64_t);

uint64_t NiControllerSequence_IDTag_LoadBinary(uint64_t self, uint64_t kStream)
{
    NiStream_LoadFixedString(kStream, self);
    NiStream_LoadFixedString(kStream, self + 0x8);
    NiStream_LoadFixedString(kStream, self + 0x10);
    NiStream_LoadFixedString(kStream, self + 0x18);
    return NiStream_LoadFixedString(kStream, self + 0x20);
}

// @f4 0x141c14970  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2335
uint8_t BSFixedString_ctor(uint8_t *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);
uint8_t * BSFixedString_operator_assign_2(uint8_t *, uint8_t *);

void NiControllerSequence_IDTag_HandleDeprecatedExtraData(uint8_t *self,uint8_t *pkPalette,uint8_t *kStream)
{
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t v4;
    uint8_t *pcBuffer;
    uint32_t home_8 [2];
    uint8_t home_20[8];

    home_8[0] = *(uint32_t *)self;
    v1 = *(uint32_t *)(self + 8);
    v2 = *(uint32_t *)(self + 0x10);
    v3 = *(uint32_t *)(self + 0x18);
    v4 = *(uint32_t *)(self + 0x20);
    BSFixedString_ctor(home_20);
    memcpy_s(self,8,home_20,8);
    memcpy_s(self + 8,8,home_20,8);
    memcpy_s(self + 0x10,8,home_20,8);
    memcpy_s(self + 0x18,8,home_20,8);
    memcpy_s(self + 0x20,8,home_20,8);
    if (home_8[0] != 0xffffffff) {
        pcBuffer = (uint8_t *) BSFixedString_ctor_char((uint8_t *)home_8, (char *)((uint64_t)home_8[0] + *(int64_t *)&((fields::NiStringPalette *)pkPalette)->m_pcBuffer));
        BSFixedString_operator_assign_2(self,pcBuffer);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v1 != 0xffffffff) {
        pcBuffer = (uint8_t *) BSFixedString_ctor_char((uint8_t *)home_8, (char *)((uint64_t)v1 + *(int64_t *)&((fields::NiStringPalette *)pkPalette)->m_pcBuffer));
        BSFixedString_operator_assign_2((uint8_t *)(self + 8),pcBuffer);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v2 != 0xffffffff) {
        pcBuffer = (uint8_t *) BSFixedString_ctor_char((uint8_t *)home_8, (char *)((uint64_t)v2 + *(int64_t *)&((fields::NiStringPalette *)pkPalette)->m_pcBuffer));
        BSFixedString_operator_assign_2((uint8_t *)(self + 0x10),pcBuffer);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v3 != 0xffffffff) {
        pcBuffer = (uint8_t *) BSFixedString_ctor_char((uint8_t *)home_8, (char *)((uint64_t)v3 + *(int64_t *)&((fields::NiStringPalette *)pkPalette)->m_pcBuffer));
        BSFixedString_operator_assign_2((uint8_t *)(self + 0x18),pcBuffer);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    if (v4 != 0xffffffff) {
        pcBuffer = (uint8_t *) BSFixedString_ctor_char((uint8_t *)home_8, (char *)((uint64_t)v4 + *(int64_t *)&((fields::NiStringPalette *)pkPalette)->m_pcBuffer));
        BSFixedString_operator_assign_2((uint8_t *)(self + 0x20),pcBuffer);
        BSFixedString_dtor((uint8_t *)home_8);
    }
    BSFixedString_dtor(home_20);
    return;
}

// @f4 0x141c14b70  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:495
namespace ns_NiControllerSequence_AddInterpolator_IDTag {
struct Slot;

struct Object {
    void* data;
};

struct NiInterpolator {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

struct InterpArrayItem {
    NiInterpolator* m_pkBlendInterp;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t priority;
};

struct IDTag {
    Object name;
    Object unk08;
    Object unk10;
    Object unk18;
    Object unk20;
};

struct NiControllerSequence {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint32_t m_uiArraySize;
    uint32_t m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    int AddInterpolator(NiInterpolator* interpolator, IDTag* tag, uint8_t priority);
};

extern "C" bool NiControllerSequence_ReallocateArrays(NiControllerSequence* sequence);
void BSFixedString_operator_assign(Slot*,const Slot*);

static inline void DecRefCount(NiInterpolator* object)
{
    long remaining = _InterlockedDecrement(&object->m_uiRefCount);
    if (remaining == 0)
        object->DeleteThis();
}

// src: PC_PDB_2019 0x141c14b70
int NiControllerSequence::AddInterpolator(NiInterpolator* pkInterpolator, IDTag* kIDTag, uint8_t ucPriority)
{
    uint32_t count = m_uiArraySize;
    uint32_t index = 0;

    while (index < count && m_pkInterpArray[index].m_pkBlendInterp != 0)
        ++index;

    if (index == count)
    {
        if (!NiControllerSequence_ReallocateArrays(this))
            return -1;
    }

    InterpArrayItem* items = m_pkInterpArray;
    NiInterpolator* previous = items[index].m_pkBlendInterp;
    if (previous != pkInterpolator)
    {
        if (pkInterpolator != 0)
            _InterlockedIncrement(&pkInterpolator->m_uiRefCount);
        items[index].m_pkBlendInterp = pkInterpolator;
        if (previous != 0)
            DecRefCount(previous);
    }

    IDTag* destTag = &m_pkIDTagArray[index];
    BSFixedString_operator_assign((Slot*)&destTag->name, (const Slot*)&kIDTag->name);
    BSFixedString_operator_assign((Slot*)&destTag->unk08, (const Slot*)&kIDTag->unk08);
    BSFixedString_operator_assign((Slot*)&destTag->unk10, (const Slot*)&kIDTag->unk10);
    BSFixedString_operator_assign((Slot*)&destTag->unk18, (const Slot*)&kIDTag->unk18);
    BSFixedString_operator_assign((Slot*)&destTag->unk20, (const Slot*)&kIDTag->unk20);

    m_pkInterpArray[index].priority = ucPriority;
    return (int)index;
}
}   // namespace ns_NiControllerSequence_AddInterpolator_IDTag

// @f4 0x141c15000  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:752
namespace ns_NiControllerSequence_StoreTargets {
class BSFixedString {
public:
    const char* QString() const;
    operator const char*() const { return QString(); }
    bool operator!() const;

    void* pData;
};


class NiRTTI {
public:
    const char* GetName() const { return m_pcName; }
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class BSGeometry;
class NiGeometry;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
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

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const { return (IsKindOf(pkRTTI) ? (NiObject*)this : 0); }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
};

class NiTimeController;

class NiObjectNET : public NiObject {
public:
    void RemoveController(NiTimeController* pkCtlr);
    NiTimeController* GetControllers() const { return m_spControllers; }

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
};

class NiProperty : public NiObjectNET {
};

class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);

    NiExtraDataContainer* m_spExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
};

class NiGeometry : public NiAVObject {
public:
    NiPointer<NiProperty> spProperties[2];
};

class BSGeometry : public NiAVObject {
public:
    void* unk120;
    void* unk128;
    NiPointer<NiProperty> spProperties[2];
};

class NiAVObjectPalette : public NiObject {
public:
    virtual NiAVObject* GetAVObject(const BSFixedString& kName);
};

class NiInterpolator : public NiObject {
public:
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void IsBoolValueSupported();
    virtual void IsFloatValueSupported();
    virtual void IsQuaternionValueSupported();
    virtual void IsPoint3ValueSupported();
    virtual void IsColorAValueSupported();
    virtual void IsTransformValueSupported();
    virtual void Collapse();
    virtual void GuaranteeTimeRange();
    virtual void GetSequenceInterpolator();
    virtual bool ResolveDependents(NiAVObjectPalette* pkPalette);
};

class NiBlendInterpolator : public NiInterpolator {
};

// Q14: NiBlendInterpolator::ms_RTTI and NiInterpController::INVALID_INDEX have no names in the symbol map
extern const NiRTTI NiBlendInterpolator_ms_RTTI;
extern const unsigned short NiInterpController_INVALID_INDEX;

class NiTimeController : public NiObject {
public:
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();

    NiTimeController* GetNext() const { return m_spNext; }
    void SetNext(NiTimeController* pkNext) { m_spNext = pkNext; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
public:
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual void GetInterpolatorIndexFx();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex);
    virtual void ResetTimeExtrema();
    virtual const char* GetCtlrID();
    virtual void CreatePoseInterpolator();
    virtual void SynchronizePoseInterpolator();
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
        float fWeightThreshold, unsigned char ucArraySize) const;

    void SetManagerControlled(bool bManagerControlled)
    {
        if (bManagerControlled)
            m_uFlags |= 0x20;
        else
            m_uFlags &= ~0x20;
    }
};

class BSAnimNoteListener;
class NiControllerManager : public NiTimeController {
public:
    void* unk48;
    void* m_kSequenceArray_m_pBase;
    void* unk58;
    void* m_kActiveSequences_m_pBase;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* m_kStringMap_pTerminator;
    void* unk90;
    void* m_kStringMap_pTable;
    BSAnimNoteListener* pListener;
    bool m_bCumulative;
    void* m_kTempBlendSeqs_m_pBase;
    void* unkB8;
    NiPointer<NiAVObjectPalette> m_spObjectPalette;
};

class NiTextKeyExtraData;
class NiStringPalette;
class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    bool StoreTargets(NiAVObject* pkRoot);

protected:
    bool ResolveTransformInterpolators(NiAVObject* pkRoot, NiAVObjectPalette* pkPalette, unsigned int uiFlags);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiStringPalette* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15000
bool NiControllerSequence::StoreTargets(NiAVObject* pkRoot)
{
    NiAVObjectPalette* pkPalette = m_pkOwner->m_spObjectPalette;
    if (m_kAccumRootName.QString())
        m_pkAccumRoot = pkPalette->GetAVObject(m_kAccumRootName);
    bool bUpdate = ResolveTransformInterpolators(pkRoot, pkPalette, 0);
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        IDTag& kTag = m_pkIDTagArray[ui];
        if (!pkInterp->ResolveDependents(pkPalette))
            continue;
        if (m_pkInterpArray[ui].m_pkBlendInterp)
            continue;
        NiAVObject* pkAVObject = pkPalette->GetAVObject(kTag.m_kAVObjectName);
        NiObjectNET* pkTarget = pkAVObject;
        if (pkAVObject) {
            BSGeometry* pkGeom = pkAVObject->IsGeometry();
            if (kTag.m_kPropertyType.QString() && pkGeom) {
                NiProperty* pkProp = pkGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        NiGeometry* pkNiGeom = pkAVObject ? pkAVObject->IsNiGeometry() : 0;
        if (pkTarget) {
            if (kTag.m_kPropertyType.QString() && pkNiGeom) {
                NiProperty* pkProp = pkNiGeom->spProperties[1];
                if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0) {
                    pkTarget = pkProp;
                } else {
                    pkProp = pkNiGeom->spProperties[0];
                    if (pkProp && strcmp(pkProp->GetRTTI()->GetName(), kTag.m_kPropertyType) == 0)
                        pkTarget = pkProp;
                }
            }
        }
        if (!pkTarget) {
            if (*reinterpret_cast<const unsigned short*>(kTag.m_kAVObjectName.QString()) == 0x2323)
                bRemovableObjects = true;
            continue;
        }
        NiInterpController* pkCtlr = 0;
        NiTimeController* pkTimeCtlr = pkTarget->GetControllers();
        while (pkTimeCtlr) {
            if (strcmp(pkTimeCtlr->GetRTTI()->GetName(), kTag.m_kCtlrType) == 0) {
                const char* pcCtlrID = static_cast<NiInterpController*>(pkTimeCtlr)->GetCtlrID();
                if (!pcCtlrID) {
                    if (!kTag.m_kCtlrID) {
                        pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                        break;
                    }
                } else if (kTag.m_kCtlrID.QString() && strcmp(pcCtlrID, kTag.m_kCtlrID) == 0) {
                    pkCtlr = static_cast<NiInterpController*>(pkTimeCtlr);
                    break;
                }
            }
            pkTimeCtlr = pkTimeCtlr->GetNext();
        }
        if (!pkCtlr) {
            pkCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (!pkCtlr)
                continue;
            pkCtlr->SetTarget(pkTarget);
            bUpdate = true;
            if (pkTarget == m_pkOwner->m_pkTarget) {
                pkTarget->RemoveController(pkCtlr);
                pkCtlr->SetNext(m_pkOwner->GetNext());
                m_pkOwner->SetNext(pkCtlr);
            }
        }
        unsigned short usIndex = pkCtlr->GetInterpolatorIndex(kTag.m_kInterpolatorID);
        if (usIndex == NiInterpController_INVALID_INDEX)
            continue;
        NiBlendInterpolator* pkBlendInterp = static_cast<NiBlendInterpolator*>(NiObject::DynamicCast(&NiBlendInterpolator_ms_RTTI, pkCtlr->GetInterpolator(usIndex)));
        bool bCumulative = false;
        if (m_pkAccumRoot == pkTarget && m_pkOwner->m_bCumulative)
            bCumulative = true;
        if (!pkBlendInterp) {
            pkBlendInterp = pkCtlr->CreateBlendInterpolator(usIndex, true, bCumulative, 0.0f, 2);
            pkCtlr->SetInterpolator(pkBlendInterp, usIndex);
            if (!pkBlendInterp)
                continue;
        }
        pkCtlr->SetManagerControlled(true);
        m_pkInterpArray[ui].m_spInterpCtlr = pkCtlr;
        m_pkInterpArray[ui].m_pkBlendInterp = pkBlendInterp;
    }
    if (bUpdate) {
        bool bSelectiveUpdate;
        bool bRigid;
        static_cast<NiAVObject*>(m_pkOwner->m_pkTarget)->SetSelectiveUpdateFlags(bSelectiveUpdate, true, bRigid);
    }
    return true;
}
}   // namespace ns_NiControllerSequence_StoreTargets

// @f4 0x141c155e0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1231
namespace ns_NiControllerSequence_ClearTargets {
struct NiControllerSequence
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void Deactivate(float, int);
    uint8_t pad8[0x10];
    unsigned int m_uiArraySize;
    uint8_t pad1c[0x4];
    void* m_pkInterpArray;
    uint8_t pad28[0x40];
    int m_eState;
    void ClearTargets(void* extra1, void* extra2, void* extra3);
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

void NiControllerSequence::ClearTargets(void* extra1, void* extra2, void* extra3)
{
    if (m_eState != 0)
    {
        Deactivate(0.0f, 0);
    }
    for (unsigned int cur = 0; cur < m_uiArraySize; cur++)
    {
        NiRefObject* target = (NiRefObject*)(*(void**)((uint8_t*)m_pkInterpArray + ((uint64_t)cur << 5) + 0x8));
        if (target != 0)
        {
            (*(void**)((uint8_t*)m_pkInterpArray + ((uint64_t)cur << 5) + 0x8)) = 0;
            long count = _InterlockedDecrement(&target->m_uiRefCount);
            if (count == 0)
            {
                target->DeleteThis();
            }
        }
        (*(void**)((uint8_t*)m_pkInterpArray + ((uint64_t)cur << 5) + 0x10)) = 0;
    }
}
}   // namespace ns_NiControllerSequence_ClearTargets

// @f4 0x141c15670  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1247
namespace ns_NiControllerSequence_Activate {

class NiTextKeyExtraData;
class NiControllerSequence;

// src: PC_PDB_2019 (class name and member)
class NiControllerManager {
protected:
    friend class NiControllerSequence;
    void NotifySequenceActivate(NiControllerSequence* pkSequence);
};
class BSAnimNote;


// src: PC_PDB_2019 (class layout)
class NiControllerSequence : public NiObject {
public:
    // One interpolator slot (32 bytes).  Reasoned layout.
    struct InterpArrayItem {
        void* m_pkBlendInterp;
        NiPointer<NiInterpolator> m_spInterpolator;
        uint8_t unk10[0x20 - 0x10];
    };

    // The names that bind a slot to its target (40 bytes).  Reasoned layout.
    struct IDTag {
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    enum CycleType {
    };
    enum AnimState {
        INACTIVE,
        ANIMATING,
        EASINGIN,
        EASINGOUT,
        TRANSSOURCE,
        TRANSDEST,
        MORPHSOURCE
    };

    bool Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                  NiControllerSequence* pkTimeSyncSeq, bool bTransition);

protected:
    bool VerifyDependencies(NiControllerSequence* pkSequence)
    {
        NiControllerSequence* pkPartner = pkSequence->m_pkPartnerSequence;
        if (pkPartner) {
            if (pkPartner == this || !VerifyDependencies(pkPartner)) {
                return false;
            }
        }
        return true;
    }
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
    void AttachInterpolators(char cPriority);

    void SetState(AnimState eState)
    {
        bool bNotify = (m_eState == INACTIVE);
        m_eState = eState;
        if (bNotify) {
            m_pkOwner->NotifySequenceActivate(this);
        }
    }

public:

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    AnimState m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c15670
bool NiControllerSequence::Activate(char cPriority, bool bStartOver, float fWeight, float fEaseInTime,
                                    NiControllerSequence* pkTimeSyncSeq, bool bTransition)
{
    if (m_eState != INACTIVE) {
        return false;
    }

    m_pkPartnerSequence = nullptr;
    if (pkTimeSyncSeq) {
        if (!VerifyDependencies(pkTimeSyncSeq) || !VerifyMatchingMorphKeys(pkTimeSyncSeq)) {
            return false;
        }
        m_pkPartnerSequence = pkTimeSyncSeq;
    }

    m_fSeqWeight = fWeight;
    AttachInterpolators(cPriority);

    if (fEaseInTime > 0.0f) {
        if (bTransition) {
            SetState(TRANSDEST);
        } else {
            SetState(EASINGIN);
        }
        m_fStartTime = -3.402823466e+38f;
        m_fEndTime = fEaseInTime;
    } else {
        SetState(ANIMATING);
        m_fStartTime = 0.0f;
    }

    if (bStartOver) {
        m_fOffset = -3.402823466e+38f;
    }
    m_fLastTime = -3.402823466e+38f;
    m_fLastScaledTime = 0.0f;
    return true;
}
}   // namespace ns_NiControllerSequence_Activate

// @f4 0x141c15a50  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1424
namespace ns_NiControllerSequence_StartMorph {
struct NiControllerSequence;
struct Object2;

class NiControllerManager;
struct NiControllerSequence
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void Deactivate(float, unsigned char, int);
    uint8_t pad8[0x58];
    NiControllerManager* m_pkOwner;
    int m_eState;
    bool StartMorph(Object2* apArg2, float apArg3, int apArg4, float apArg5, float apArg6);
};

struct Object2
{
    uint8_t pad0[0x30];
    float m30;
    uint8_t pad34[0x1c];
    unsigned int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    int m68;
    unsigned int m6c;
    unsigned int m70;
    float m74;
    uint8_t pad78[0x8];
    void* m80;
};

extern "C" unsigned char NiControllerSequence_Activate(NiControllerSequence*, unsigned char, void*, float, float, Object2*, unsigned char);
extern "C" void NiControllerSequence_AttachInterpolators(Object2*, unsigned char);
extern "C" void NiControllerManager_NotifySequenceActivate(void*, NiControllerSequence*);

bool NiControllerSequence::StartMorph(Object2* pkDestSequence, float fDuration, int iPriority, float fSourceWeight, float fDestWeight)
{
    Deactivate(0.0f, 1, iPriority);
    if (NiControllerSequence_Activate(this, (unsigned char)iPriority, 0, fSourceWeight, fDuration, pkDestSequence, 1) == 0 || pkDestSequence->m68 != 0)
    {
        return false;
    }
    pkDestSequence->m30 = fDestWeight;
    pkDestSequence->m80 = 0;
    NiControllerSequence_AttachInterpolators(pkDestSequence, (unsigned char)iPriority);
    if (fDuration > 0.0f)
    {
        unsigned char oldState = (unsigned char)(pkDestSequence->m68 == 0);
        pkDestSequence->m68 = 5;
        if (oldState != 0)
        {
            NiControllerManager_NotifySequenceActivate(pkDestSequence->m60, (NiControllerSequence*)(pkDestSequence));
        }
        pkDestSequence->m74 = fDuration;
        pkDestSequence->m70 = 0xff7fffff;
    }
    else
    {
        unsigned char oldState = (unsigned char)(pkDestSequence->m68 == 0);
        pkDestSequence->m68 = 1;
        if (oldState != 0)
        {
            NiControllerManager_NotifySequenceActivate(pkDestSequence->m60, (NiControllerSequence*)(pkDestSequence));
        }
        pkDestSequence->m70 = 0;
    }
    pkDestSequence->m6c = 0xff7fffff;
    pkDestSequence->m50 = 0xff7fffff;
    pkDestSequence->m58 = 0;
    unsigned char oldState2 = (unsigned char)(m_eState == 0);
    m_eState = 6;
    if (oldState2 != 0)
    {
        NiControllerManager_NotifySequenceActivate(m_pkOwner, this);
    }
    return true;
}
}   // namespace ns_NiControllerSequence_StartMorph

// @f4 0x141c15fc0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2027
namespace ns_NiControllerSequence_CanSyncTo {
struct NiControllerSequence
{
    char pad00[0x80];
    NiControllerSequence* m_pkPartnerSequence;               // 0x80
};

struct Owner
{
    bool NiControllerSequence_VerifyDependencies(void* parent);
    bool NiControllerSequence_VerifyMatchingMorphKeys(NiControllerSequence* item);
    bool NiControllerSequence_CanSyncTo(NiControllerSequence* item);
};

bool Owner::NiControllerSequence_CanSyncTo(NiControllerSequence* pkTargetSequence)
{
    if (pkTargetSequence)
    {
        void* parent = pkTargetSequence->m_pkPartnerSequence;
        if (!parent || (parent != this && NiControllerSequence_VerifyDependencies(parent)))
        {
            if (NiControllerSequence_VerifyMatchingMorphKeys(pkTargetSequence))
                return true;
        }
    }
    return false;
}
}   // namespace ns_NiControllerSequence_CanSyncTo

// @f4 0x141c16430  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2123
namespace ns_NiControllerSequence_ProcessClone {
// src: PC_PDB_2019 0x141c16430 (names, layouts, line map; BSTHashMap/BSTScatterTableKernel)
// src: fnv_decomp (CC0) nianimation/nicontrollersequence.cpp:2650 (shape of NiControllerSequence::ProcessClone)
// src: CommonLibF4 include/RE/B/BSTHashMap.h (BSTScatterTableDefaultHashPolicy, BSTScatterTableKernel structure)

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aiSize, unsigned int aiCRC);
}

class NiCloningProcess;

class NiObject : public NiRefObject {
public:
    virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};
class NiTimeController : public NiObject {};
class NiInterpController : public NiTimeController {};
class NiControllerManager : public NiTimeController {};
class NiInterpolator : public NiObject {};
class NiBlendInterpolator : public NiInterpolator {};


template<class K, class V> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template<class K> struct BSTScatterTableDefaultHashPolicy {
    __forceinline unsigned int operator()(K a_key) const {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)a_key, 0);
        return uiCRC;
    }
};

template<class K, class V> class BSTScatterTableKernel {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    __forceinline unsigned int CalcHash(K a_key) const {
        BSTScatterTableDefaultHashPolicy<K> hasher;
        return hasher(a_key);
    }
    __forceinline unsigned int CalcPos(unsigned int a_hash, unsigned int a_size) const {
        return a_hash & (a_size - 1);
    }
    __forceinline Entry* GetEntryAt(Entry* a_table, unsigned int a_pos) const {
        return &a_table[a_pos];
    }
    __forceinline bool IsBucketUsed(const Entry* a_entry) const {
        return a_entry && a_entry->pNext != 0;
    }
    __forceinline bool KeysMatch(K a_lhs, K a_rhs) const {
        return a_lhs == a_rhs;
    }
    __forceinline Entry* AdvanceEntry(const Entry* a_entry) const {
        return a_entry->pNext;
    }
    __forceinline V GetValue(const Entry* a_entry) const {
        return a_entry->value;
    }
};

template<class K, class V> class BSTHashMap : public BSTScatterTableKernel<K, V> {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    unsigned char pad00[0xc];
    unsigned int uiSize;            // 0xc
    unsigned char pad10[0x8];
    Entry* pTerminator;             // 0x18
    unsigned char pad20[0x8];
    Entry* pTable;                  // 0x28

    __forceinline Entry* FindEntry(K pKey) const {
        unsigned int uiCRC = CalcHash(pKey);
        Entry* pItem = 0;
        if (pTable) {
            Entry* p = GetEntryAt(pTable, CalcPos(uiCRC, uiSize));
            if (IsBucketUsed(p)) {
                do {
                    if (KeysMatch(p->key, pKey)) { pItem = p; break; }
                    p = AdvanceEntry(p);
                } while (p && p != pTerminator);
            }
        }
        return pItem;
    }

    bool GetAt(K pKey, V& pVal) const {
        Entry* pItem = FindEntry(pKey);
        bool bFound = pItem != 0;
        if (bFound) pVal = GetValue(pItem);
        return bFound;
    }
};

class NiCloningProcess {
public:
    BSTHashMap<NiObject*, NiObject*> m_kCloneMap;
    __forceinline bool GetClone(NiObject* a_obj, NiObject*& a_clone) const {
        return m_kCloneMap.GetAt(a_obj, a_clone);
    }
};

class NiControllerSequence : public NiObject {
public:
    enum AnimState { INACTIVE = 0 };
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;     // 0x00
        NiPointer<NiInterpController> m_spInterpCtlr;   // 0x08
        NiBlendInterpolator* m_pkBlendInterp;           // 0x10
        unsigned char m_ucBlendIdx;                     // 0x18
        unsigned char m_ucPriority;                     // 0x19
    };

    unsigned char pad10[0x8];
    unsigned int m_uiArraySize;                         // 0x18
    unsigned int m_uiArrayGrowBy;                       // 0x1c
    InterpArrayItem* m_pkInterpArray;                   // 0x20
    unsigned char pad28[0x38];
    NiControllerManager* m_pkOwner;                     // 0x60
    AnimState m_eState;                                 // 0x68
    unsigned char pad6c[0x14];
    NiControllerSequence* m_pkPartnerSequence;          // 0x80
    unsigned char pad88[8];
    NiAVObject* m_pkAccumRoot;                          // 0x90
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

void NiControllerSequence::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessClone(kCloning);
    NiObject* pkClone = 0;
    kCloning.GetClone(this, pkClone);
    NiControllerSequence* pkDest = (NiControllerSequence*)pkClone;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        NiInterpolator* pkInterp = m_pkInterpArray[ui].m_spInterpolator;
        if (!pkInterp)
            continue;
        if (!m_pkOwner) {
            pkInterp->ProcessClone(kCloning);
            NiInterpController* pkCtrl = m_pkInterpArray[ui].m_spInterpCtlr;
            if (pkCtrl)
                pkCtrl->ProcessClone(kCloning);
        } else {
            if (!m_eState) {
                pkInterp->ProcessClone(kCloning);
            } else if (kCloning.GetClone(pkInterp, pkClone)) {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = (NiInterpolator*)pkClone;
            } else {
                pkDest->m_pkInterpArray[ui].m_spInterpolator = m_pkInterpArray[ui].m_spInterpolator;
            }
            if (kCloning.GetClone(m_pkInterpArray[ui].m_spInterpCtlr, pkClone))
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = (NiInterpController*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_spInterpCtlr = m_pkInterpArray[ui].m_spInterpCtlr;
            if (kCloning.GetClone(m_pkInterpArray[ui].m_pkBlendInterp, pkClone))
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = (NiBlendInterpolator*)pkClone;
            else
                pkDest->m_pkInterpArray[ui].m_pkBlendInterp = m_pkInterpArray[ui].m_pkBlendInterp;
        }
    }
    if (kCloning.GetClone(m_pkOwner, pkClone))
        pkDest->m_pkOwner = (NiControllerManager*)pkClone;
    else
        pkDest->m_pkOwner = m_pkOwner;
    if (kCloning.GetClone(m_pkPartnerSequence, pkClone))
        pkDest->m_pkPartnerSequence = (NiControllerSequence*)pkClone;
    else
        pkDest->m_pkPartnerSequence = m_pkPartnerSequence;
    if (kCloning.GetClone(m_pkAccumRoot, pkClone))
        pkDest->m_pkAccumRoot = (NiAVObject*)pkClone;
    else
        pkDest->m_pkAccumRoot = m_pkAccumRoot;
}
}   // namespace ns_NiControllerSequence_ProcessClone

// @f4 0x141c16910  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2573
namespace ns_NiControllerSequence_PostLinkObject {
struct BinaryStream;

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiStringPalette
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct IDTag
{
    char data[0x28];
};

void NiControllerSequence_IDTag_HandleDeprecatedExtraData(IDTag* item, NiStringPalette* palette, BinaryStream* stream);

struct NiControllerSequence
{
    virtual void v00();
    char pad08[0x10];
    uint32_t m_uiArraySize;                 // 0x18
    char pad1c[0x28 - 0x1c];
    IDTag* m_pkIDTagArray;              // 0x28
    char pad30[0x98 - 0x30];
    NiStringPalette* m_spDeprecatedStringPalette;   // 0x98

    void NiControllerSequence_PostLinkObject(BinaryStream* stream);
};

void NiObject_PostLinkObject(NiControllerSequence* self, BinaryStream* stream);

void NiControllerSequence::NiControllerSequence_PostLinkObject(BinaryStream* kStream)
{
    NiObject_PostLinkObject(this, kStream);
    if (m_spDeprecatedStringPalette)
    {
        for (uint32_t i = 0; i < m_uiArraySize; ++i)
            NiControllerSequence_IDTag_HandleDeprecatedExtraData(&m_pkIDTagArray[i], m_spDeprecatedStringPalette, kStream);
        NiStringPalette* held = m_spDeprecatedStringPalette;
        if (held)
        {
            m_spDeprecatedStringPalette = 0;
            if (AtomicDecrement(&held->refCount) == 0)
                held->DeleteThis();
        }
    }
}
}   // namespace ns_NiControllerSequence_PostLinkObject

// @f4 0x141c169a0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1013
namespace ns_NiControllerSequence_ChangeBlendInterpolator {
class NiTimeController;
class NiInterpolator;
struct IDTag;
struct InterpArrayItem;


struct BlendItem
{
    char data[0x48];
};

class NiTimeController
{
public:
    void** vtable;
    volatile long refCount;
    char pad10[0x38];
    BlendItem* blendArray;
    void** interpolators;
    unsigned short numInterpolators;
};

struct NiAVObjectPalette
{
    void** vtable;
};

struct IDTag
{
    char name[0x28];
};

struct InterpArrayItem
{
    char pad0[0x10];
    NiInterpolator* interpolator;
    char pad18[0x8];
};

class NiControllerManager
{
public:
    char pad0[0xc0];
    NiAVObjectPalette* target;
};

class NiTextKeyExtraData;
class NiControllerSequence
{
public:
    void** vtable;
    volatile long refCount;
    void* m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiTextKeyExtraData* m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    char extraPad[8];

    // src: PC_PDB_2019 0x141c169a0
    void ChangeBlendInterpolator(NiAVObject* apRoot);
};

extern "C" NiRTTI NiMultiTargetTransformController_ms_RTTI;
extern "C" unsigned short NiInterpController_INVALID_INDEX;

extern "C" NiTimeController* NiObjectNET_GetController(NiAVObject* obj, const NiRTTI* type);

static inline void add_ref(NiTimeController* p)
{
    _InterlockedIncrement(&p->refCount);
}

static inline void release_ref(NiTimeController* p)
{
    long count0 = _InterlockedDecrement(&p->refCount);
    if (count0 == 0)
        ((void(*)(NiTimeController*))p->vtable[1])(p);
}

// src: PC_PDB_2019 0x141c169a0
void NiControllerSequence::ChangeBlendInterpolator(NiAVObject* apRoot)
{
    NiTimeController* controller = NiObjectNET_GetController(apRoot, &NiMultiTargetTransformController_ms_RTTI);
    if (controller)
    {
        add_ref(controller);
        NiAVObjectPalette* target = m_pkOwner->target;
        unsigned int i = 0;
        if (i < m_uiArraySize)
        {
            void* savedR14;
            savedR14 = nullptr;
            do
            {
                IDTag* tag = &m_pkIDTagArray[i];
                void* found = ((void*(*)(NiAVObjectPalette*, IDTag*))target->vtable[0x140/8])(target, tag);
                if (found)
                {
                    int n = controller->numInterpolators;
                    unsigned short j = 0;
                    if (n > 0)
                    {
                        for (; j < n; ++j)
                        {
                            if (controller->interpolators[j] == found)
                            {
                                if (j != NiInterpController_INVALID_INDEX)
                                    m_pkInterpArray[i].interpolator =
                                        (NiInterpolator*)&controller->blendArray[j];
                                break;
                            }
                        }
                    }
                }
                ++i;
            } while (i < m_uiArraySize);
        }
        release_ref(controller);
    }
}
}   // namespace ns_NiControllerSequence_ChangeBlendInterpolator

// @f4 0x141c16e80  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:130
namespace ns_NiControllerSequence_SetupSequenceFromLoadedData {
void NiControllerManager_NotifySequenceActivate(void* owner, void* self);

class NiControllerManager;
struct NiControllerSequence {
    char pad0[0x50];
    float m_fLastTime;
    float m_fWeightedLastTime;
    char pad58[8];
    NiControllerManager* m_pkOwner;
    unsigned int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;

    void NiControllerSequence_ComputeScaledTime(float t, bool b);
    void NiControllerSequence_SetupSequenceFromLoadedData(float a, float b, float c, float d, unsigned int* mode);
};

void NiControllerSequence::NiControllerSequence_SetupSequenceFromLoadedData(float afTime, float afLastTime, float afWeightedLastTime, float afDestFrame, unsigned int* areState)
{
    unsigned int newState = *areState;
    bool changed = (m_eState == 0 && newState != 0);
    m_eState = newState;
    if (changed)
        NiControllerManager_NotifySequenceActivate(m_pkOwner, this);
    if (newState == 1)
        m_fStartTime = 0.0f;
    m_fLastTime = afLastTime;
    m_fWeightedLastTime = afWeightedLastTime;
    m_fStartTime = -3.402823466e+38f;
    m_fEndTime = -3.402823466e+38f;
    m_fDestFrame = afDestFrame;
    if (m_eState - 1 <= 2)
        NiControllerSequence_ComputeScaledTime(afTime + m_fOffset, true);
}
}   // namespace ns_NiControllerSequence_SetupSequenceFromLoadedData

// @f4 0x141c16f50  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:88
namespace ns_NiControllerSequence_ctor {
struct NiControllerSequence;

struct NiControllerSequence
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x7];
    void* m18;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    int m_fSeqWeight;
    uint8_t pad34[0x4];
    void* m_spTextKeys;
    int m_eCycleType;
    int m_fFrequency;
    int m_fBeginKeyTime;
    unsigned int m_fEndKeyTime;
    unsigned int m_fLastTime;
    unsigned int m_fWeightedLastTime;
    unsigned int m_fLastScaledTime;
    uint8_t pad5c[0x4];
    void* m_pkOwner;
    int m_eState;
    unsigned int m_fOffset;
    unsigned int m_fStartTime;
    unsigned int m_fEndTime;
    unsigned int m_fDestFrame;
    uint8_t pad7c[0x4];
    void* m_pkPartnerSequence;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m_pkAccumRoot;
    void* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    uint8_t pada2[0x6];
    void* spAnimNotesA;
    unsigned short usNumNotes;
    unsigned char bRemovableObjects;
};

extern "C" unsigned char NiControllerSequence_vftable[];
extern "C" void BSFixedString_ctor(void*);
extern "C" void NiObject_ctor(void*);

void* NiControllerSequence_ctor(NiControllerSequence* apArg1)
{
    uintptr_t zero = 0;

    NiObject_ctor(apArg1);
    apArg1->m0 = &NiControllerSequence_vftable;
    BSFixedString_ctor(&apArg1->m10);
    apArg1->m_fSeqWeight = 0x3f800000;
    apArg1->m18 = (void*)zero;
    apArg1->m_pkInterpArray = (void*)zero;
    apArg1->m_pkIDTagArray = (void*)zero;
    (&apArg1->m_spTextKeys)[0] = (void*)zero;
    apArg1->m_eCycleType = NiTimeController::LOOP;
    apArg1->m_fFrequency = 0x3f800000;
    apArg1->m_fBeginKeyTime = 0x7f7fffff;
    apArg1->m_fEndKeyTime = 0xff7fffff;
    apArg1->m_fLastTime = 0xff7fffff;
    apArg1->m_fWeightedLastTime = 0xff7fffff;
    apArg1->m_fLastScaledTime = 0xff7fffff;
    apArg1->m_pkOwner = (void*)zero;
    apArg1->m_eState = 0;
    apArg1->m_fOffset = 0xff7fffff;
    apArg1->m_fStartTime = 0xff7fffff;
    apArg1->m_fEndTime = 0xff7fffff;
    apArg1->m_fDestFrame = 0xff7fffff;
    apArg1->m_pkPartnerSequence = (void*)zero;
    BSFixedString_ctor(&apArg1->m88);
    apArg1->m_pkAccumRoot = (void*)zero;
    (&apArg1->m_spDeprecatedStringPalette)[0] = (void*)zero;
    apArg1->ssCurAnimNIdx = -1;
    apArg1->spAnimNotesA = (void*)zero;
    apArg1->usNumNotes = (unsigned short)zero;
    apArg1->bRemovableObjects = (unsigned char)zero;
    return apArg1;
}
}   // namespace ns_NiControllerSequence_ctor

// @f4 0x141c17490  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2237
namespace ns_NiControllerSequence_InterpArrayItem_RegisterStreamables {
struct InterpArrayItem;
class NiInterpolator;
class NiInterpController;

struct InterpArrayItem
{
	NiInterpolator* p0;
	NiInterpController* p8;
    void RegisterStreamables(unsigned __int64 auiArg1);
};

class NiInterpolator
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
	virtual void RegisterStreamables();
};

class NiInterpController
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

void InterpArrayItem::RegisterStreamables(unsigned __int64 kStream)
{
	NiInterpolator* v0 = p0;
	if (v0)
	{
	v0->RegisterStreamables();
	}
	NiInterpController* v1 = p8;
	if (v1)
	{
	v1->RegisterStreamables(kStream);
	}
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_RegisterStreamables

// @f4 0x141c174e0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2249
namespace ns_NiControllerSequence_InterpArrayItem_SaveBinary {
class NiStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SaveLinkID(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SaveLinkID(uint64_t) = 0;
};
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t NiControllerSequence_InterpArrayItem_SaveBinary(uint64_t self, uint64_t kStream)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    reinterpret_cast<NiStream*>(kStream)->SaveLinkID(value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    reinterpret_cast<DispatchInterface_26*>(kStream)->SaveLinkID(value5);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<NiBinaryStream*>(value7)->DoWrite(self + 0x19, 1);
    *reinterpret_cast<uint64_t*>(value7 + 0x8) = (*reinterpret_cast<const uint64_t*>(value7 + 0x8) + callResult3);
    return callResult3;
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_SaveBinary

// @f4 0x141c17540  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2264
namespace ns_NiControllerSequence_InterpArrayItem_LoadBinary {
inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

class NiObject {
public:
    virtual void UnusedSlot0();
    virtual void DeleteThis();
    volatile long refCount;
};

class NiBinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* data, uint32_t size);

    size_t position;
};

class NiStream {
public:
    NiObject* ResolveLinkID();

    char unknown[0x398];
    NiBinaryStream* istr;
};

struct InterpArrayItem {
    NiObject* spInterpolator;
    NiObject* spInterpCtlr;
    void* pBlendInterp;
    uint8_t ucBlendIdx;
    uint8_t ucPriority;

    void LoadBinary(NiStream& kStream);
};

static inline void AssignPointer(NiObject*& slot, NiObject* next)
{
    NiObject* previous = slot;
    if (previous != next) {
        if (next)
            _InterlockedIncrement(&next->refCount);
        slot = next;
        if (previous && AtomicDecrement(&previous->refCount) == 0)
            previous->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141c17540
void InterpArrayItem::LoadBinary(NiStream& kStream)
{
    AssignPointer(spInterpolator, kStream.ResolveLinkID());
    AssignPointer(spInterpCtlr, kStream.ResolveLinkID());
    NiBinaryStream* istr = kStream.istr;
    istr->position += istr->Read(&ucPriority, 1);
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_LoadBinary

// @f4 0x141c175f0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2272
namespace ns_NiControllerSequence_InterpArrayItem_IsEqual {
// src: PC_PDB_2019 0x141c175f0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)


// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiControllerSequence
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(const InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };
};

// True when kDest holds an equal interpolator and an equal controller (or neither, like this one) at the same priority.
bool NiControllerSequence::InterpArrayItem::IsEqual(const InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does, and two are equal
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator) ||
        (m_spInterpolator && kDest.m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator)))
    {
        return false;
    }

    // the same for the controller
    if ((m_spInterpCtlr && !kDest.m_spInterpCtlr) || (!m_spInterpCtlr && kDest.m_spInterpCtlr))
    {
        return false;
    }
    if (m_spInterpCtlr && kDest.m_spInterpCtlr && !m_spInterpCtlr->IsEqual(kDest.m_spInterpCtlr))
    {
        return false;
    }

    if (m_ucPriority != kDest.m_ucPriority)
    {
        return false;
    }

    return true;
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_IsEqual

// @f4 0x141c17690  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1499
namespace ns_NiControllerSequence_AttachInterpolators {
// One entry of the array walked here: a pointer, a callback object, a result byte and a
// selector byte.
struct InterpArrayItem {
    void*         m_spInterpolator;    // 0x00: first argument of the virtual call (may be null)
    unsigned __int64 m_spInterpCtlr;  // 0x08
    void*         m_pkBlendInterp;   // 0x10: object whose virtual slot 0x1e0 is called (may be null)
    unsigned char m_ucBlendIdx;      // 0x18: result of the virtual call
    unsigned char m_ucPriority;    // 0x19: selector byte, 0xff means "use the incoming flag"
    unsigned char unk1a;     // 0x1a
    unsigned char unk1b;     // 0x1b
    unsigned char unk1c;     // 0x1c
    unsigned char unk1d;     // 0x1d
    unsigned char unk1e;     // 0x1e
    unsigned char unk1f;     // 0x1f
};

// Stand-in for the array-owning object.
struct NiControllerSequence {
    unsigned __int64 unk00;   // 0x00
    unsigned __int64 unk08;   // 0x08
    unsigned __int64 m_kName;   // 0x10
    unsigned int     m_uiArraySize; // 0x18: number of entries
    unsigned int     m_uiArrayGrowBy;   // 0x1c
    InterpArrayItem*           m_pkInterpArray;   // 0x20: entry array
    unsigned __int64 m_pkIDTagArray;   // 0x28
    float            m_fSeqWeight;     // 0x30: float passed to the virtual call
    void AttachInterpolators(char flag);
};

// Stand-in for the object reached through Entry::field10; only slot 0x1e0 is known.
struct NiBlendInterpolator {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void vm53();
    virtual void vm54();
    virtual void vm55();
    virtual void vm56();
    virtual void vm57();
    virtual void vm58();
    virtual void vm59();
    virtual bool vm60(void* a, float b, unsigned char c, float d); // 0x1e0
};

extern float real_3f800000;

// Walks the entry array. For every live entry the selector byte picks the index passed to
// the entry's virtual slot 0x1e0; a selector of 0xff falls back to the incoming flag. The
// call result is kept in the entry's own byte.
void NiControllerSequence::AttachInterpolators(char cPriority)
{
    unsigned i = 0;
    if (i < m_uiArraySize) {
        float scale = real_3f800000;
        do {
            InterpArrayItem* e = &m_pkInterpArray[i];
            if (e->m_spInterpolator && e->m_pkBlendInterp) {
                int idx = e->m_ucPriority == 0xff ? cPriority : e->m_ucPriority;
                e->m_ucBlendIdx = ((NiBlendInterpolator*)e->m_pkBlendInterp)->vm60(e->m_spInterpolator, m_fSeqWeight,
                                                          (unsigned char)idx, scale);
            }
            ++i;
        } while (i < m_uiArraySize);
    }
}
}   // namespace ns_NiControllerSequence_AttachInterpolators

// @f4 0x141c17730  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1521
struct ListenerEntry;

struct ListenerTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8(uint8_t flag);
};

struct ListenerEntry {
    uint64_t unk00;
    uint64_t unk08;
    ListenerTarget* target;
    uint8_t flag;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint32_t unk1c;
};

struct ListenerOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    ListenerEntry* entries;
};

void NiControllerSequence_DetachInterpolators(ListenerOwner* owner)
{
    for (uint32_t i = 0; i < owner->unk18; ++i) {
        ListenerEntry* entry = &owner->entries[i];
        if (entry->target != 0)
            entry->target->unk1e8(entry->flag);
    }
}

// @f4 0x141c17ca0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1846
namespace ns_NiControllerSequence_SetInterpsWeightAndTime {
struct Slot
{
	char pad0[8];
	float f08;          // 0x08
	char pad1[8];
	float f14;          // 0x14
	float f18;          // 0x18
	char pad2[4];
};

struct NiBlendInterpolator
{
	char pad0[0x18];
	uint8_t m_uFlags;      // 0x18
	char m_ucArraySize;
	uint8_t kind;       // 0x1a
	uint8_t index;      // 0x1b
	char pad2[4];
	Slot* slots;  // 0x20
	char pad3[0x34 - 0x28];
	float m_fSingleTime;        // 0x34
	union { struct { float minX, minY, minZ; }; float min[3]; };  // 0x38
	void SetDirty() { m_uFlags |= 4; }
};

struct InterpArrayItem
{
	char pad[0x10];
	NiBlendInterpolator* m_pkBlendInterp;   // 0x10
	uint8_t index;              // 0x18
	char pad2[7];
};

struct NiControllerSequence
{
	char pad[0x18];
	uint32_t m_uiArraySize;             // 0x18
	uint32_t m_uiArrayGrowBy;
	InterpArrayItem* m_pkInterpArray;   // 0x20

	void NiControllerSequence_SetInterpsWeightAndTime(float a, float b, float c);
};

void NiControllerSequence::NiControllerSequence_SetInterpsWeightAndTime(float fWeight, float fEaseSpinner, float fTime)
{
	for (uint32_t i = 0; i < m_uiArraySize; ++i) {
		InterpArrayItem* entry = &m_pkInterpArray[i];
		NiBlendInterpolator* target = entry->m_pkBlendInterp;
		if (!target)
			continue;
		uint8_t index = entry->index;
		if (target->kind == 1 && index == target->index) {
			target->m_fSingleTime = fTime;
		} else {
			target->slots[index].f18 = fTime;
			target->slots[index].f08 = fWeight;
			target->slots[index].f14 = fEaseSpinner;
			target->min[0] = -FLT_MAX;
			target->min[1] = -FLT_MAX;
			target->min[2] = -FLT_MAX;
			target->m_uFlags |= 4;
		}
	}
}
}   // namespace ns_NiControllerSequence_SetInterpsWeightAndTime

// @f4 0x141c17d30  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1865
namespace ns_NiControllerSequence_VerifyDependencies {
class NiControllerSequence
{
public:
    uint8_t unknown000[0x80];
    NiControllerSequence* m_pkPartnerSequence;
public:
    bool VerifyDependencies(NiControllerSequence* node);
};

bool NiControllerSequence::VerifyDependencies(NiControllerSequence* pkSequence)
{
    NiControllerSequence* current = pkSequence->m_pkPartnerSequence;
    while (current != NULL)
    {
        if (current == this)
            return false;
        current = current->m_pkPartnerSequence;
    }
    return true;
}
}   // namespace ns_NiControllerSequence_VerifyDependencies

// @f4 0x141c17d60  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1884
namespace ns_NiControllerSequence_VerifyMatchingMorphKeys {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

const char* BSFixedString_QString(const BSFixedString* name);

extern const char* NiControllerSequence_pMorphTag;
extern unsigned int NiControllerSequence_uiMorphTagLen;

// src: Gamebryo 2.6 NiTextKey
struct NiTextKey
{
    float m_fTime;
    BSFixedString m_kText;
    const char* GetText() const { return BSFixedString_QString(&m_kText); }
};

// src: Gamebryo 2.6 NiTextKeyExtraData
struct NiTextKeyExtraData
{
    char pad_00[0x18];
    unsigned int m_uiNumKeys;
    char pad_1c[4];
    NiTextKey* m_pkKeys;
};

class NiControllerSequence
{
public:
    bool VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq);
protected:
    char pad_00[0x38];
    NiTextKeyExtraData* m_spTextKeys;
};

// src: PC_PDB_2019 0x141c17d60
// src: Gamebryo 2.6 source NiControllerSequence.cpp
bool NiControllerSequence::VerifyMatchingMorphKeys(NiControllerSequence* pkTimeSyncSeq)
{
    NiTextKeyExtraData* pkTextKeys2;
    pkTextKeys2 = m_spTextKeys;
    if (pkTextKeys2 == NULL || pkTimeSyncSeq->m_spTextKeys == NULL)
    {
        return false;
    }
    NiTextKeyExtraData* pkTextKeys1 = pkTimeSyncSeq->m_spTextKeys;

    const NiTextKey* pkKeys1 = pkTextKeys1->m_pkKeys;
    unsigned int uiNumKeys1 = pkTextKeys1->m_uiNumKeys;
    unsigned int uiNumKeys2 = pkTextKeys2->m_uiNumKeys;
    NiTextKey* pkKeys2 = pkTextKeys2->m_pkKeys;

    bool bMorphKeysExist1 = false;
    unsigned int ui;
    for (ui = 0; ui < uiNumKeys1; ui++)
    {
        const char* pcText1 = pkKeys1[ui].GetText();
        if (_strnicmp(pcText1, NiControllerSequence_pMorphTag, NiControllerSequence_uiMorphTagLen) == 0)
        {
            bMorphKeysExist1 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys2; uj++)
            {
                const char* pcText2 = pkKeys2[uj].GetText();
                if (strcmp(pcText1, pcText2) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist1)
    {
        return false;
    }

    bool bMorphKeysExist2 = false;
    for (ui = 0; ui < uiNumKeys2; ui++)
    {
        const char* pcText2 = pkKeys2[ui].GetText();
        unsigned int n = NiControllerSequence_uiMorphTagLen;
        if (_strnicmp(pcText2, NiControllerSequence_pMorphTag, n) == 0)
        {
            bMorphKeysExist2 = true;
            bool bFound = false;
            for (unsigned int uj = 0; uj < uiNumKeys1; uj++)
            {
                const char* pcText1 = pkKeys1[uj].GetText();
                if (strcmp(pcText2, pcText1) == 0)
                {
                    bFound = true;
                    break;
                }
            }
            if (!bFound)
            {
                return false;
            }
        }
    }
    if (!bMorphKeysExist2)
    {
        return false;
    }

    return true;
}
}   // namespace ns_NiControllerSequence_VerifyMatchingMorphKeys

// @f4 0x141c189e0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2488
// Same code as 0x14019c020 (matched). Original name unknown.
void NiControllerSequence_CreateObject();

void CreateNS_NiControllerSequence_Create(void)
{
    NiControllerSequence_CreateObject();
    return;
}

// @f4 0x141c189f0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:77
namespace ns_NiBinaryStreamLoadEnum_NiTimeController_CycleType {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoadEnum_NiTimeController_CycleType(NiBinaryStream* is, void* pValue)
{
	is->m_uiAbsoluteCurrentPos += is->Read(pValue, 4);
}
}   // namespace ns_NiBinaryStreamLoadEnum_NiTimeController_CycleType

// @f4 0x141c18a10  gamebryo/corelibs/nisystem/nibinaryloadsave.h:130
struct PositionTrackingStream {
    typedef size_t (*Transfer)(PositionTrackingStream*, void*, size_t);

    const Transfer* dispatch;
    size_t position;
};

// src: reasoned name from transferring four bytes and advancing by the actual transfer count.
void TransferStreamWord(PositionTrackingStream* stream, void* buffer)
{
    const size_t transferred = stream->dispatch[6](stream, buffer, 4);
    stream->position += transferred;
}

// @f4 0x141c18a30  gamebryo/corelibs/nimain/NiStream.inl:42
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void NiStreamLoadEnum_NiTimeController_CycleType(char* apThis, void* apValue)
{
	Stream* pStream = *reinterpret_cast<Stream**>(apThis + 0x398);
	pStream->iPos += pStream->Read(apValue, 4);
}

// @f4 0x141c18a60  gamebryo/corelibs/nimain/NiStream.inl:69
struct Virtual7
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual __int64 F6(void* apArg, int aiSize);
};

void NiStreamSaveEnum_NiTimeController_CycleType(char* apThis, void* apArg)
{
	Virtual7* pStream = *reinterpret_cast<Virtual7**>(apThis + 0x3a0);
	*reinterpret_cast<__int64*>(reinterpret_cast<char*>(pStream) + 8) += pStream->F6(apArg, 4);
}

// @f4 0x141c18bb0  gamebryo/corelibs/nimain/nitset.inl:230
namespace ns_NiTPrimitiveSet_unsigned_int_ctor {
void* NiMalloc_uint64(uint64_t size);

struct AllocatedData
{
    void* data;
    uint32_t count;
    uint32_t unknown00c;
};

AllocatedData* NiTPrimitiveSet_unsigned_int_ctor(AllocatedData* object, uint32_t uiInitialSize)
{
    if (uiInitialSize != 0)
        object->data = NiMalloc_uint64(static_cast<uint64_t>(uiInitialSize) << 2);
    else
        object->data = NULL;
    object->count = uiInitialSize;
    object->unknown00c = 0;
    return object;
}
}   // namespace ns_NiTPrimitiveSet_unsigned_int_ctor

// @f4 0x141c18c00  gamebryo/corelibs/nimain/nitset.inl:19
namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_ctor {
struct IndexStorage
{
    uint32_t* entries;
    uint32_t capacity;
    uint32_t count;
};

void* NiMalloc_uint64(size_t size);

IndexStorage* NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_ctor(IndexStorage* storage, uint32_t uiInitialSize)
{
    if (uiInitialSize)
        storage->entries = static_cast<uint32_t*>(NiMalloc_uint64(static_cast<size_t>(uiInitialSize) * sizeof(uint32_t)));
    else
        storage->entries = 0;
    storage->capacity = uiInitialSize;
    storage->count = 0;
    return storage;
}
}   // namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_ctor

// @f4 0x141c18c50  gamebryo/corelibs/nianimation/NiControllerSequence.inl:66
namespace ns_NiControllerSequence_IDTag_ctor {

struct IDTag
{
    BSFixedString slots[5];
};

void BSFixedString_ctor(BSFixedString* slot);
void BSFixedString_operator_assign(BSFixedString* dst, const BSFixedString* src);

IDTag* NiControllerSequence_IDTag_ctor(IDTag* dst, const IDTag* kOther)
{
    BSFixedString_ctor(&dst->slots[0]);
    BSFixedString_ctor(&dst->slots[1]);
    BSFixedString_ctor(&dst->slots[2]);
    BSFixedString_ctor(&dst->slots[3]);
    BSFixedString_ctor(&dst->slots[4]);
    BSFixedString_operator_assign(&dst->slots[0], &kOther->slots[0]);
    BSFixedString_operator_assign(&dst->slots[1], &kOther->slots[1]);
    BSFixedString_operator_assign(&dst->slots[2], &kOther->slots[2]);
    BSFixedString_operator_assign(&dst->slots[3], &kOther->slots[3]);
    BSFixedString_operator_assign(&dst->slots[4], &kOther->slots[4]);
    return dst;
}
}   // namespace ns_NiControllerSequence_IDTag_ctor

// @f4 0x141c18d00  gamebryo/corelibs/nianimation/NiControllerSequence.inl:56
namespace ns_NiControllerSequence_IDTag_ctor_BSFixedString {
struct Slot;

struct BSFixedString {
    uint64_t pData;
};

struct IDTag {
    BSFixedString slots[5];
};
void BSFixedString_ctor(Slot*);
void NiControllerSequence_IDTag_ClearValues(IDTag* object);
void BSFixedString_operator_assign(Slot*,const Slot*);

IDTag* NiControllerSequence_IDTag_ctor_BSFixedString(IDTag* object, void* kAVObjectName, void* kPropertyType, void* kCtlrType, void* kCtlrID, void* kInterpolatorID)
{
    BSFixedString_ctor((Slot*)(&object->slots[0]));
    BSFixedString_ctor((Slot*)(&object->slots[1]));
    BSFixedString_ctor((Slot*)(&object->slots[2]));
    BSFixedString_ctor((Slot*)(&object->slots[3]));
    BSFixedString_ctor((Slot*)(&object->slots[4]));
    NiControllerSequence_IDTag_ClearValues(object);
    BSFixedString_operator_assign((Slot*)(&object->slots[0]), (const Slot*)kAVObjectName);
    BSFixedString_operator_assign((Slot*)(&object->slots[1]), (const Slot*)kPropertyType);
    BSFixedString_operator_assign((Slot*)(&object->slots[2]), (const Slot*)kCtlrType);
    BSFixedString_operator_assign((Slot*)(&object->slots[3]), (const Slot*)kCtlrID);
    BSFixedString_operator_assign((Slot*)(&object->slots[4]), (const Slot*)kInterpolatorID);
    return object;
}
}   // namespace ns_NiControllerSequence_IDTag_ctor_BSFixedString

// @f4 0x141c18e30  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.inl:24
namespace ns_NiMultiTargetTransformController_ctor_ushort {
struct NiMultiTargetTransformController;

void NiInterpController_ctor(NiMultiTargetTransformController* controller);
void NiMultiTargetTransformController_AllocateStorage(NiMultiTargetTransformController* controller, uint16_t value);

extern const char NiMultiTargetTransformController_vftable;

struct NiMultiTargetTransformController {
    const void* vtable;
    uint8_t unk08[0x48 - 0x08];
    uint64_t m_pkBlendInterps;
    uint64_t m_ppkTargets;
    uint16_t m_usNumInterps;
};

NiMultiTargetTransformController* NiMultiTargetTransformController_ctor_ushort(NiMultiTargetTransformController* controller, uint16_t usCount)
{
    NiInterpController_ctor(controller);
    controller->vtable = &NiMultiTargetTransformController_vftable;
    controller->m_pkBlendInterps = 0;
    controller->m_ppkTargets = 0;
    controller->m_usNumInterps = 0;
    NiMultiTargetTransformController_AllocateStorage(controller, usCount);
    return controller;
}
}   // namespace ns_NiMultiTargetTransformController_ctor_ushort

// @f4 0x141c18e80  gamebryo/corelibs/nianimation/NiTextKeyMatch.inl:17
uint64_t BSFixedString_ctor(uint64_t);
uint64_t BSFixedString_operator_assign(uint64_t, uint64_t);

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char NiTextKeyMatch_vftable[];

uint64_t NiTextKeyMatch_ctor(uint64_t self, uint64_t kMatchKey)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>((self + 16) - 0x10) = reinterpret_cast<uintptr_t>(NiTextKeyMatch_vftable);
    BSFixedString_ctor((self + 16));
    BSFixedString_ctor(self + 0x18);
    BSFixedString_operator_assign(self + 0x18, kMatchKey);
    return self;
}

// @f4 0x141c18ff0
uint64_t BSFixedString_dtor(uint64_t);

uint64_t NiControllerSequence_IDTag_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x20));
    BSFixedString_dtor(self + 0x18);
    BSFixedString_dtor(self + 0x10);
    BSFixedString_dtor(self + 0x8);
    return BSFixedString_dtor(self);
}

// @f4 0x141c19030
namespace ns_NiControllerSequence_InterpArrayItem_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; NiControllerSequence_InterpArrayItem_dtor releases both, the second first.
struct InterpArrayItem
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void NiControllerSequence_InterpArrayItem_dtor();
};

void InterpArrayItem::NiControllerSequence_InterpArrayItem_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_dtor

// @f4 0x141c19090  gamebryo/corelibs/nianimation/NiTextKeyMatch.inl:23
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char NiTextKeyMatch_vftable[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t NiTextKeyMatch_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = reinterpret_cast<uintptr_t>(NiTextKeyMatch_vftable);
    BSFixedString_dtor((self + 0x18));
    BSFixedString_dtor(self + 0x10);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}

// @f4 0x141c190d0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSAnimNote_operator_assign_NiControllerSequence(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c19110  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSAnimNote_operator_assign_NiControllerSequence_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSAnimNote_operator_assign_NiControllerSequence_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSAnimNote_operator_assign_NiControllerSequence_2

// @f4 0x141c19150  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSMultiTargetTreadTransfController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiTargetTreadTransfController_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSMultiTargetTreadTransfController_operator_assign

// @f4 0x141c19190  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiInterpController_operator_assign_NiControllerSequence(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141c191d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiInterpController_operator_assign_NiControllerSequence_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiInterpController_operator_assign_NiControllerSequence_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiInterpController_operator_assign_NiControllerSequence_2

// @f4 0x141c19210  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_NiInterpolator_operator_assign_NiControllerSequence {
// A reference-counted engine object: its virtual table comes first and its
// reference count sits at +0x08.  src: RTTI (NiRefObject)
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// Takes the reference held by rhs, releasing the one held before.
// src: reasoned name
NiPointer* NiPointer_Assign(NiPointer* self, const NiPointer* arPtr)
{
    NiRefObject* object = arPtr->object;
    NiRefObject* old = self->object;
    if (old != object) {
        if (object != NULL)
            _InterlockedIncrement(&object->refCount);
        self->object = object;
        if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    return self;
}
}   // namespace ns_NiPointer_NiInterpolator_operator_assign_NiControllerSequence

// @f4 0x141c19250  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiInterpolator_operator_assign_NiControllerSequence_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiInterpolator_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiInterpolator_operator_assign_NiControllerSequence_2

// @f4 0x141c19290  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiMultiTargetTransformController_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiMultiTargetTransformController_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiMultiTargetTransformController_operator_assign

// @f4 0x141c192d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiStringPalette_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiStringPalette_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiStringPalette_operator_assign

// @f4 0x141c19310  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: modding community (NiRefObject: reference count at 0x08)
struct LocalNiRefObject
{
    virtual ~LocalNiRefObject();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct LocalNiPointer
{
    LocalNiPointer& NiPointer_NiTextKeyExtraData_operator_assign_NiControllerSequence(const LocalNiPointer& other);

    LocalNiRefObject* object;
};

// Assignment: takes a reference to the other object and releases the current one.
LocalNiPointer& LocalNiPointer::NiPointer_NiTextKeyExtraData_operator_assign_NiControllerSequence(const LocalNiPointer& other)
{
    LocalNiRefObject* previous = object;
    LocalNiRefObject* next = other.object;
    if (previous != next)
    {
        if (next)
        {
            _InterlockedIncrement(&next->refCount);
        }
        object = next;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        {
            previous->DeleteThis();
        }
    }
    return *this;
}

// @f4 0x141c19350  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiTextKeyExtraData_operator_assign_NiControllerSequence_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTextKeyExtraData_operator_assign_NiControllerSequence_2(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiTextKeyExtraData_operator_assign_NiControllerSequence_2

// @f4 0x141c19390  gamebryo/corelibs/nianimation/NiControllerSequence.inl:76
void BSFixedString_operator_assign(void*, void*);

void* NiControllerSequence_IDTag_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign(apArg1, apArg2);
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 8));
    BSFixedString_operator_assign((reinterpret_cast<uintptr_t>(apArg1) + 0x10),
                   (reinterpret_cast<uintptr_t>(apArg2) + 0x10));
    BSFixedString_operator_assign((reinterpret_cast<uintptr_t>(apArg1) + 0x18),
                   (reinterpret_cast<uintptr_t>(apArg2) + 0x18));
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x20));
    return apArg1;
}

// @f4 0x141c193f0
// src: PC_PDB_2019 0x141c193f0 (declaration types; members are read and written at byte offsets)

uint8_t* NiControllerSequence_InterpArrayItem_operator_assign(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t interlockedDecrement;
    uint64_t t3;
    uint64_t t4;
    int32_t interlockedDecrement2;
    t0 = *(uint64_t*)(a1);
    t1 = *(uint64_t*)(self);
    if ((t1 != t0)) {
        if ((t0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            v0 = t0;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self) = v0;
        if ((t1 != (uint64_t)0)) {
            interlockedDecrement = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((interlockedDecrement == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x8);
    t4 = *(uint64_t*)(a1 + 0x8);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x8) = v1;
        if ((t3 != (uint64_t)0)) {
            interlockedDecrement2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((interlockedDecrement2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    *(uint8_t*)(self + 0x18) = (uint8_t)*(uint8_t*)(a1 + 0x18);
    *(uint8_t*)(self + 0x19) = (uint8_t)*(uint8_t*)(a1 + 0x19);
    return self;
}

// @f4 0x141c195b0
namespace ns_NiPointer_BSAnimNote_vector_deleting_dtor {
// src: PC_PDB_2019 0x14282c700

extern "C" char MemoryManager_Instance_cbuffer[];        // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

struct NiTexture
{
    void** vtbl;
    volatile long m_uiRefCount;
};

struct NiPointer
{
    NiTexture* m_pObject;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* buf, unsigned int* fence);

public:
    void Deallocate(void* p, bool b);

    static void FreeBlock(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

static inline void Release(NiTexture* o)
{
    if (o)
    {
        long r = _InterlockedDecrement(&o->m_uiRefCount);
        if (!r)
        {
            void** vt = o->vtbl;
            ((void (*)(NiTexture*))vt[1])(o);
        }
    }
}

void* NiPointer_BSAnimNote_vector_deleting_dtor(NiPointer* self, unsigned int flags)
{
    if (flags & 2)
    {
        char* header = (char*)self - 8;
        int count = *(int*)header;
        NiPointer* p = self + count;
        while (--count >= 0)
            Release((--p)->m_pObject);
        if (flags & 1)
            MemoryManager::FreeBlock(header);
        return header;
    }
    Release(self->m_pObject);
    if (flags & 1)
        MemoryManager::FreeBlock(self);
    return self;
}
}   // namespace ns_NiPointer_BSAnimNote_vector_deleting_dtor

// @f4 0x141c19900
namespace ns_NiControllerSequence_IDTag_default_ctor_closure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor(void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* NiControllerSequence_IDTag_ClearValues(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void NiControllerSequence_IDTag_default_ctor_closure(Object* apArg1)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
            if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
                BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
                atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
                if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
                {
                    BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
                    BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
                    atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
                    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
                    {
                        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
                        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
                        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
                    }
                }
            }
        }
    }
    BSFixedString_ctor(apArg1);
    BSFixedString_ctor(&apArg1->m8);
    BSFixedString_ctor(&apArg1->m10);
    BSFixedString_ctor(&apArg1->m18);
    BSFixedString_ctor(&apArg1->m20);
    NiControllerSequence_IDTag_ClearValues(apArg1);
    BSFixedString_operator_assign(apArg1, BSFixedString_QEmptyString_empty);
    BSFixedString_operator_assign(&apArg1->m8, BSFixedString_QEmptyString_empty);
    BSFixedString_operator_assign(&apArg1->m10, BSFixedString_QEmptyString_empty);
    BSFixedString_operator_assign(&apArg1->m18, BSFixedString_QEmptyString_empty);
    BSFixedString_operator_assign(&apArg1->m20, BSFixedString_QEmptyString_empty);
}
}   // namespace ns_NiControllerSequence_IDTag_default_ctor_closure

// @f4 0x141c19ac0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiControllerSequence_dtor(void*, int);

void* NiControllerSequence_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiControllerSequence_dtor(apArg1, apArg2);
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

// @f4 0x141c19b20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiMultiTargetTransformController_dtor(void*, int);

void* NiMultiTargetTransformController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiMultiTargetTransformController_dtor(apArg1, apArg2);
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

// @f4 0x141c19b80
namespace ns_NiTextKeyMatch_scalar_deleting_dtor {
struct NiTextKeyMatch;

struct NiTextKeyMatch
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char NiTextKeyMatch_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* NiTextKeyMatch_scalar_deleting_dtor(NiTextKeyMatch* apArg1, int apArg2)
{
    apArg1->m0 = NiTextKeyMatch_vftable;
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_NiTextKeyMatch_scalar_deleting_dtor

// @f4 0x141c19c70  gamebryo/corelibs/nimain/NiTArray.inl:203
namespace ns_NiTArray_Add_NiControllerSequence {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t unknown010;
    uint16_t unknown012;
    uint8_t unknown014[0x2];
    uint16_t unknown016;
};

void NiTArray_SetSize_NiControllerSequence(Object* object, uint32_t count, uint16_t capacity);
void NiTArray_SetAt_NiControllerSequence(Object* object, uint32_t count, void* source);

uint32_t NiTArray_Add_NiControllerSequence(Object* object, void* element)
{
    uint32_t count = object->unknown012;
    uint16_t capacity = object->unknown010;
    if (count >= capacity)
        NiTArray_SetSize_NiControllerSequence(object, count + object->unknown016, capacity);
    NiTArray_SetAt_NiControllerSequence(object, count, element);
    return count;
}
}   // namespace ns_NiTArray_Add_NiControllerSequence

// @f4 0x141c19cc0  gamebryo/corelibs/nimain/nitset.inl:73
namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Add {
struct IntArray
{
    uint32_t* data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t size;          // 0x0c

    void NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Realloc(uint32_t newCapacity);
    void NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Add(const uint32_t* value);
};

void IntArray::NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Add(const uint32_t* element)
{
    if (size == capacity)
        NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Realloc(capacity ? capacity * 2 : 1);
    data[size] = *element;
    ++size;
}
}   // namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Add

// @f4 0x141c19d10  gamebryo/corelibs/nimain/nitset.inl:73
namespace ns_NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_Add {
// A growing array of eight-byte values.  src: reasoned name
struct GrowArray
{
    void* m_pData;             // +0x00
    unsigned int m_uiCapacity; // +0x08
    unsigned int m_uiSize;     // +0x0C
};

// Grows the array's block to the requested capacity.  src: reasoned name
void NiTSet_Realloc_NiTMallocInterface(GrowArray* self, unsigned int aCapacity);

// Appends a copy of one value, growing the block when it is full.
// src: reasoned name
void NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_Add(GrowArray* self, unsigned long long* element)
{
    unsigned int capacity = self->m_uiCapacity;
    if (self->m_uiSize == capacity)
    {
        NiTSet_Realloc_NiTMallocInterface(self, capacity ? capacity * 2 : 1);
    }
    ((unsigned long long*)self->m_pData)[self->m_uiSize] = *element;
    ++self->m_uiSize;
}
}   // namespace ns_NiTSet_NiControllerSequence_NiTMallocInterface_NiControllerSequence_Add

// @f4 0x141c19db0  gamebryo/corelibs/nimain/nitset.inl:88
namespace ns_NiTSet_AddUnique {
class NiControllerSequence;


template <class T, class ALLOC>
class NiTSet
{
public:
    unsigned int FindIndex(T const & element) const;
    void AddUnique(T const & element);

protected:
    void Realloc(unsigned int uiNewSize);

    T * m_pkArray;
    unsigned int m_uiSize;
    unsigned int m_uiCount;
};

template <class T, class ALLOC>
unsigned int NiTSet<T, ALLOC>::FindIndex(T const & element) const
{
    for (unsigned int i = 0; i < m_uiCount; i++)
    {
        if (m_pkArray[i] == element)
        {
            return i;
        }
    }
    return (unsigned int)-1;
}

template <class T, class ALLOC>
void NiTSet<T, ALLOC>::AddUnique(T const & element)
{
    if (FindIndex(element) == (unsigned int)-1)
    {
        if (m_uiCount == m_uiSize)
        {
            Realloc(m_uiSize ? m_uiSize * 2 : 1);
        }
        m_pkArray[m_uiCount++] = element;
    }
}

// src: PC_PDB_2019 0x141c19db0
template void NiTSet<NiControllerSequence *, NiTMallocInterface<NiControllerSequence *> >::AddUnique(
    NiControllerSequence * const & element);
}   // namespace ns_NiTSet_AddUnique

// @f4 0x141c19e20  gamebryo/corelibs/nianimation/NiControllerSequence.inl:153
// Five names that must all be resolved.
struct NameSet
{
    FixedString names[5];

    bool NiControllerSequence_IDTag_AreValuesClear();
};

bool operator_eq_BSFixedString_char(FixedString* name, bool create);

// True when every one of the five names resolves.
bool NameSet::NiControllerSequence_IDTag_AreValuesClear()
{
    return operator_eq_BSFixedString_char(&names[0], false) && operator_eq_BSFixedString_char(&names[1], false) && operator_eq_BSFixedString_char(&names[2], false) &&
           operator_eq_BSFixedString_char(&names[3], false) && operator_eq_BSFixedString_char(&names[4], false);
}

// @f4 0x141c19eb0  gamebryo/corelibs/nianimation/NiControllerSequence.inl:144
namespace ns_NiControllerSequence_IDTag_ClearValues {

struct IDTag {
    BSFixedString field0;
    BSFixedString field8;
    BSFixedString field10;
    BSFixedString field18;
    BSFixedString field20;
    void ClearValues();
};

BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);
void BSFixedString_dtor(BSFixedString* self);
void BSFixedString_operator_assign_2(void* target, const BSFixedString* value);

void IDTag::ClearValues()
{
    BSFixedString temp;
    BSFixedString_operator_assign_2(this, BSFixedString_ctor_char(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_operator_assign_2(&field8, BSFixedString_ctor_char(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_operator_assign_2(&field10, BSFixedString_ctor_char(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_operator_assign_2(&field18, BSFixedString_ctor_char(&temp, 0));
    BSFixedString_dtor(&temp);

    BSFixedString_operator_assign_2(&field20, BSFixedString_ctor_char(&temp, 0));
    BSFixedString_dtor(&temp);
}
}   // namespace ns_NiControllerSequence_IDTag_ClearValues

// @f4 0x141c19f70  gamebryo/corelibs/nianimation/NiControllerSequence.inl:30
namespace ns_NiControllerSequence_InterpArrayItem_ClearValues {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint8_t NiBlendInterpolator_INVALID_INDEX;

uint32_t NiControllerSequence_InterpArrayItem_ClearValues(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self) = 0;
        const uint32_t atomicValue281 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue281 != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (!(value401 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value401)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value401);
            reinterpret_cast<DispatchInterface_42*>(value401)->DeleteThis();
        }
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = 0;
    const uint8_t value771 = NiBlendInterpolator_INVALID_INDEX;
    *reinterpret_cast<uint8_t*>(self + 0x19) = 0xff;
    *reinterpret_cast<uint8_t*>(self + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value771));
    return static_cast<uint32_t>(value771);
}
}   // namespace ns_NiControllerSequence_InterpArrayItem_ClearValues

// @f4 0x141c1a150  gamebryo/corelibs/nianimation/NiControllerSequence.h:63
namespace ns_NiControllerSequence_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiControllerSequence_ms_RTTI;

class NiControllerSequence {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiControllerSequence::GetRTTI() const
{
    return &NiControllerSequence_ms_RTTI;
}
}   // namespace ns_NiControllerSequence_GetRTTI

// @f4 0x141c1a160  gamebryo/corelibs/nianimation/NiMultiTargetTransformController.h:33
namespace ns_NiMultiTargetTransformController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiMultiTargetTransformController_ms_RTTI;

class NiMultiTargetTransformController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiMultiTargetTransformController::GetRTTI() const
{
    return &NiMultiTargetTransformController_ms_RTTI;
}
}   // namespace ns_NiMultiTargetTransformController_GetRTTI

// @f4 0x141c1a170  gamebryo/corelibs/nimain/NiTArray.inl:53
namespace ns_NiTArray_char_NiTMallocInterface_char_GetSize {
// Object whose 16-bit field at offset 0x12 this getter reads. Only the
// fields up to the accessed offset are laid out here.
class Unk {
public:
    unsigned short NiTArray_char_NiTMallocInterface_char_GetSize() const;

    void* unk00;
    unsigned int unk08;
    unsigned short unk0C;
    unsigned short unk0E;
    unsigned short unk10;
    unsigned short unk12;
};

static_assert(offsetof(Unk, unk12) == 0x12, "field offset");

// Returns the 16-bit field at offset 0x12, zero-extended.
unsigned short Unk::NiTArray_char_NiTMallocInterface_char_GetSize() const
{
    return unk12;
}
}   // namespace ns_NiTArray_char_NiTMallocInterface_char_GetSize

// @f4 0x141c1a180  gamebryo/corelibs/nimain/nitset.inl:43
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};
int NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_GetSize(const UnknownRecord* record)
{
    return record->unk0c;
}

// @f4 0x141c1a190  gamebryo/corelibs/nianimation/NiSequence.inl:37
namespace ns_NiSequence_GetTextKeys {
// Object read by the getter below; only the accessed field is known.
// Fields are named placeholders at their offsets.
class NiTextKeyExtraData;
class NiSequence {
public:
    NiTextKeyExtraData* NiSequence_GetTextKeys();

    void* unk00;
    void* unk08;
    void* m_pcName;
    void* unk18;
    void* m_kObjectName_m_pBase;
    void* unk28;
    void* unk30;
    void* m_kCtrl_m_pBase;
    void* unk40;
    NiTextKeyExtraData* m_spTextKeys;
};

static_assert(offsetof(NiSequence, m_spTextKeys) == 0x48, "field offset");

// Returns the pointer stored at offset 0x48.
NiTextKeyExtraData* NiSequence::NiSequence_GetTextKeys()
{
    return m_spTextKeys;
}
}   // namespace ns_NiSequence_GetTextKeys

// @f4 0x141c1a1a0  gamebryo/corelibs/nianimation/NiTextKeyMatch.inl:28
uint64_t BSFixedString_operator_assign(uint64_t);

uint8_t NiTextKeyMatch_IsKeyMatch(uint64_t self, uint64_t kTextKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(kTextKey);
    if (!(value2 != value1)) {
        BSFixedString_operator_assign((self + 16));
        return 1;
    }
    return 0;
}

// @f4 0x141c1a1d0  gamebryo/corelibs/nianimation/NiControllerSequence.h:260
namespace ns_NiControllerSequence_IDTag_IsTransformController {
struct IDTag;
struct Result0;

struct IDTag
{
	char pad00[0x10];
	Member10_Object k10;
    unsigned char IsTransformController();
};

struct Result0
{
	char pad00[0x2];
	unsigned char u2;
	char pad03[0x4];
	unsigned char u7;
};

Result0* BSFixedString_QString(void*);

unsigned char IDTag::IsTransformController()
{
	Result0* k102 = BSFixedString_QString(&k10);
	Result0* v0 = k102;
	if (v0)
	{
	if (v0->u2 == 0x54)
	{
	if (v0->u7 == 0x66)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_NiControllerSequence_IDTag_IsTransformController

// @f4 0x141c1a200  gamebryo/corelibs/nianimation/NiControllerSequence.h:262
namespace ns_NiControllerSequence_IDTag_IsTreadController {
// Stand-in for the engine's interned string.  The constructor writes the interned
// pointer into the object at rcx (src: BSFixedString constructor symbol in the executable).
struct BSFixedString {
    void BSFixedString_ctor_char(const char* text);
    const char* data;
};

// Object whose controller name is compared with the lazily built static name.
struct IDTag {
    void* m_kAVObjectName;                        // 0x00
    uint64_t m_kPropertyType;                // 0x08
    BSFixedString m_kCtlrType;       // 0x10
    bool IsTreadController();
};

extern uint32_t NiControllerSequence_IDTag_IsTreadController_local_static_guard;          // one-time initialization flag
extern BSFixedString NiControllerSequence_IDTag_IsTreadController_pc;     // lazily constructed static controller name
extern char atexit_NiControllerSequence_IDTag_IsTreadController_pc[];            // manager passed to the registration call

void atexit_atonexit(void* manager);

// Returns whether this controller's name is the "BSTreadTransfController" singleton.
bool IDTag::IsTreadController()
{
    uint32_t flags = NiControllerSequence_IDTag_IsTreadController_local_static_guard;
    if (!(flags & 1)) {
        NiControllerSequence_IDTag_IsTreadController_local_static_guard = flags | 1;
        NiControllerSequence_IDTag_IsTreadController_pc.BSFixedString_ctor_char("BSTreadTransfController");
        atexit_atonexit(atexit_NiControllerSequence_IDTag_IsTreadController_pc);
    }
    return NiControllerSequence_IDTag_IsTreadController_pc.data == m_kCtlrType.data;
}
}   // namespace ns_NiControllerSequence_IDTag_IsTreadController

// @f4 0x141c1a250  gamebryo/corelibs/nianimation/NiControllerManager.inl:179
namespace ns_NiControllerManager_NotifySequenceActivate {
class NiControllerSequence;
struct PointerList {
    void** data;
    uint32_t capacity;
    uint32_t size;

    uint32_t Find(void* item) const
    {
        for (uint32_t i = 0; i < size; ++i) {
            if (data[i] == item) {
                return i;
            }
        }
        return 0xFFFFFFFF;
    }
};

struct NiControllerManager {
    char pad[0x60];
    PointerList m_kActiveSequences;
    void NotifySequenceActivate(NiControllerSequence* item);
};

void NiTSet_Realloc_NiTMallocInterface(PointerList* list, uint32_t newCapacity);

void NiControllerManager::NotifySequenceActivate(NiControllerSequence* pkSequence)
{
    PointerList* list = &m_kActiveSequences;
    if (list->Find(pkSequence) != 0xFFFFFFFF) {
        return;
    }
    uint32_t capacity = list->capacity;
    if (list->size == capacity) {
        NiTSet_Realloc_NiTMallocInterface(list, capacity != 0 ? capacity * 2 : 1);
    }
    list->data[list->size] = pkSequence;
    ++list->size;
}
}   // namespace ns_NiControllerManager_NotifySequenceActivate

// @f4 0x141c1a300  gamebryo/corelibs/nimain/nitset.inl:192
namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Realloc {
struct IntArray {
    uint32_t* data;
    uint32_t capacity;
    uint32_t size;
};

void* NiMalloc_uint64(uint64_t bytes);
void NiFree(void* ptr);

void NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Realloc(IntArray* array, uint32_t uiNewSize)
{
    if (uiNewSize == array->capacity)
        return;

    uint32_t* newData;
    if (uiNewSize != 0)
    {
        uint64_t bytes = (uint64_t)uiNewSize << 2;
        newData = (uint32_t*)NiMalloc_uint64(bytes);
        uint32_t i = 0;
        if (array->size > 0)
        {
            do
            {
                newData[i] = array->data[i];
                ++i;
            } while (i < array->size);
        }
    }
    else
    {
        newData = 0;
    }

    NiFree(array->data);
    array->data = newData;
    array->capacity = uiNewSize;
}
}   // namespace ns_NiTSet_unsigned_int_NiTMallocInterface_unsigned_int_Realloc

// @f4 0x141c1a390  gamebryo/corelibs/nimain/nitset.inl:192
namespace ns_NiTSet_Realloc_NiTMallocInterface {
extern "C" void* NiMalloc_uint64(size_t size);
extern "C" void NiFree_NiMemoryDefines(void* block);

// A dynamic array of pointers.  src: reasoned name
struct PointerArray
{
    void** m_pData;       // 0x00
    uint32_t m_uSize;     // 0x08
    uint32_t m_uCount;    // 0x0c
};

// src: reasoned name — reallocates the array for the requested size.
void NiTSet_Realloc_NiTMallocInterface(PointerArray* self, uint32_t uiNewSize)
{
    if (uiNewSize == self->m_uSize)
        return;

    void** data;
    if (uiNewSize)
    {
        data = (void**)NiMalloc_uint64((size_t)uiNewSize * 8);
        for (uint32_t i = 0; i < self->m_uCount; ++i)
            data[i] = self->m_pData[i];
    }
    else
    {
        data = NULL;
    }

    NiFree_NiMemoryDefines(self->m_pData);
    self->m_pData = data;
    self->m_uSize = uiNewSize;
}
}   // namespace ns_NiTSet_Realloc_NiTMallocInterface

// @f4 0x141c1a690  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:110
struct NiControllerSequence
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t unk18;
    uint64_t m_pkInterpArray;
    uint64_t m_pkIDTagArray;
    uint64_t unk30;
    uint64_t m_spTextKeys;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    NiControllerManager* m_pkOwner;
    uint32_t m_eState;
    uint32_t m_fOffset;
    uint32_t m_fStartTime;
    void SetState(uint32_t mode);
};

void NiControllerManager_NotifySequenceActivate(void* target, NiControllerSequence* owner);

void NiControllerSequence::SetState(uint32_t mode)
{
    bool changed = m_eState == 0 && mode != 0;
    m_eState = mode;

    if (changed)
        NiControllerManager_NotifySequenceActivate(m_pkOwner, this);

    if (mode == 1)
        m_fStartTime = 0;
}

// @f4 0x142af07e0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:36
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiControllerSequence_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiControllerSequence type by name.  src: STRING "NiControllerSequence"
void init_NiControllerSequence_ms_RTTI()
{
    NiRTTI_ctor(&NiControllerSequence_ms_RTTI, "NiControllerSequence", &NiObject_ms_RTTI);
}

// @f4 0x142bfe1e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NiControllerSequence_IDTag_IsTreadController_pc;
void BSFixedString_dtor(void *object);

void atexit_NiControllerSequence_IDTag_IsTreadController_pc() { BSFixedString_dtor(&NiControllerSequence_IDTag_IsTreadController_pc); }
