// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <float.h>
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <new>
#include "NiExtraData.h"
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"
#include "shared/SavedContext.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiInterpolator.h"
#include "types/NiBlendInterpolator.h"
#include "types/NiControllerManager.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiStringPalette.h"
#include "types/BSAnimNote.h"
#include "types/NiInterpController.h"
#include "types/NiNode.h"
#include "types/NiDefaultAVObjectPalette.h"

// @f4 0x141c11d00  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2044
namespace ns_NiControllerSequence_CreateClone {
// MemoryManager::UpdateInitState (protected static).
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;


class NiObject {
public:
    virtual ~NiObject();
};

class NiControllerSequence : public NiObject {
protected:
    NiControllerSequence();

public:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiControllerSequence* pkDest, NiCloningProcess& kCloning);

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);

    uint8_t unk08[0xb8 - 8];
};

// src: PC_PDB_2019 0x141c11d00
NiObject* NiControllerSequence::CreateClone(NiCloningProcess& kCloning)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x74;
    NiControllerSequence* pkClone = new NiControllerSequence;
    CopyMembers(pkClone, kCloning);
    etMemContextS = saved.value;
    return pkClone;
}
}   // namespace ns_NiControllerSequence_CreateClone

// @f4 0x141c12d00  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:63
namespace ns_NiControllerSequence_ctor_BSFixedString {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void UpdateInitState(unsigned *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct NiMemObject {
  static MemoryManager &manager() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
  }
  static void *operator new[](size_t bytes) {
    return manager().Allocate(bytes, 0, false);
  }
  static void operator delete[](void *p) { manager().Deallocate(p, false); }
};
class NiObject;
void NiObject_ctor(NiObject *);
class __declspec(novtable) NiObject {
public:
  NiObject() { NiObject_ctor(this); }
  virtual ~NiObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned long newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
  };
  struct IDTag : NiMemObject {
    const char *m_kAVObjectName, *m_kPropertyType, *m_kCtlrType, *m_kCtlrID,
        *m_kInterpolatorID;
    ~IDTag();
    void NiControllerSequence_IDTag_default_ctor_closure();
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;

  float m_fSeqWeight;
  NiPointer<NiObject> m_spTextKeys;
  unsigned m_eCycleType;
  float m_fFrequency, m_fBeginKeyTime, m_fEndKeyTime, m_fLastTime,
      m_fWeightedLastTime, m_fLastScaledTime;
  class NiControllerManager *m_pkOwner;
  unsigned m_eState;
  float m_fOffset, m_fStartTime, m_fEndTime, m_fDestFrame;
  NiControllerSequence *m_pkPartnerSequence;
  BSFixedString m_kAccumRootName;
  class NiAVObject *m_pkAccumRoot;
  NiPointer<NiObject> m_spDeprecatedStringPalette;
  short ssCurAnimNIdx;
  NiPointer<NiObject> *spAnimNotesA;
  unsigned short usNumNotes;
  bool bRemovableObjects;
  virtual ~NiControllerSequence();
  NiControllerSequence(const BSFixedString &, unsigned, unsigned);
};
// src: PC_PDB_2019 0x141c12d00
NiControllerSequence::NiControllerSequence(const BSFixedString &kName,
                                           unsigned uiArraySize,
                                           unsigned uiArrayGrowBy)
    : m_uiArraySize(uiArraySize), m_uiArrayGrowBy(uiArrayGrowBy),
      m_pkInterpArray(0), m_pkIDTagArray(0), m_fSeqWeight(1.0f),
      m_eCycleType(0), m_fFrequency(1.0f), m_fBeginKeyTime(FLT_MAX),
      m_fEndKeyTime(-FLT_MAX), m_fLastTime(-FLT_MAX),
      m_fWeightedLastTime(-FLT_MAX), m_fLastScaledTime(-FLT_MAX), m_pkOwner(0),
      m_eState(0), m_fOffset(-FLT_MAX), m_fStartTime(-FLT_MAX),
      m_fEndTime(-FLT_MAX), m_fDestFrame(-FLT_MAX), m_pkPartnerSequence(0),
      m_pkAccumRoot(0), ssCurAnimNIdx(-1), spAnimNotesA(0), usNumNotes(0),
      bRemovableObjects(false) {
  m_kName = kName;
  if (m_uiArraySize) {
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
  }
}
}   // namespace ns_NiControllerSequence_ctor_BSFixedString

// @f4 0x141c137e0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:275
namespace ns_NiControllerSequence_AddInterpolator_BSFixedString {
// src: PC_PDB_2019 0x141c137e0
// NiControllerSequence::AddInterpolator: fills an IDTag from the five name
// strings and forwards to the IDTag overload of AddInterpolator.



class NiControllerSequence
{
public:
    class IDTag
    {
    public:
        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const BSFixedString& kAVObjectName,
        const BSFixedString& kPropertyType,
        const BSFixedString& kCtlrType,
        const BSFixedString& kCtlrID,
        const BSFixedString& kInterpolatorID);

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator,
        const IDTag& kIDTag,
        unsigned char ucFlags);
};

unsigned int NiControllerSequence::AddInterpolator(NiInterpolator* pkInterpolator,
    const BSFixedString& kAVObjectName,
    const BSFixedString& kPropertyType,
    const BSFixedString& kCtlrType,
    const BSFixedString& kCtlrID,
    const BSFixedString& kInterpolatorID)
{
    IDTag kIDTag;
    kIDTag.ClearValues();
    kIDTag.m_kAVObjectName = kAVObjectName;
    kIDTag.m_kPropertyType = kPropertyType;
    kIDTag.m_kCtlrType = kCtlrType;
    kIDTag.m_kCtlrID = kCtlrID;
    kIDTag.m_kInterpolatorID = kInterpolatorID;
    return AddInterpolator(pkInterpolator, kIDTag, 0xFF);
}
}   // namespace ns_NiControllerSequence_AddInterpolator_BSFixedString

// @f4 0x141c13f50  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1967
namespace ns_NiControllerSequence_SetArraySize {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
  void Deallocate(void *, bool);
  void UpdateInitState(unsigned *);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
struct NiMemObject {
  static MemoryManager &manager() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
  }
  static void *operator new[](size_t bytes) {
    return manager().Allocate(bytes, 0, false);
  }
  static void operator delete[](void *p) { manager().Deallocate(p, false); }
};
class BSFixedString {
public:
  const char *data;
  BSFixedString() {}
  ~BSFixedString();
  BSFixedString &BSFixedString_operator_assign(const BSFixedString &);
  BSFixedString &operator=(const BSFixedString &s) { return BSFixedString_operator_assign(s); }
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void DecRefCount() {
    unsigned long newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
    InterpArrayItem &NiControllerSequence_InterpArrayItem_operator_assign(const InterpArrayItem &);
  };
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void NiControllerSequence_IDTag_default_ctor_closure();
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(); }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  void SetArraySize(unsigned uiNewArraySize);
};
// src: PC_PDB_2019 0x141c13f50
void NiControllerSequence::SetArraySize(unsigned uiNewArraySize) {
  InterpArrayItem *items = new InterpArrayItem[uiNewArraySize];
  IDTag *tags = new IDTag[uiNewArraySize];
  for (unsigned i = 0; i < uiNewArraySize; ++i) {
    if (i < m_uiArraySize) {
      items[i].NiControllerSequence_InterpArrayItem_operator_assign(m_pkInterpArray[i]);
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = uiNewArraySize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
}
}   // namespace ns_NiControllerSequence_SetArraySize

// @f4 0x141c14240  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:383
namespace ns_NiControllerSequence_GetTimeAt_BSFixedString {
// src: PC_PDB_2019 0x141c14240 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts)

// NiRefObject::ms_uiObjects (src: PDB 1.10.155), the count of live reference-counted objects; a static member the
// shared map does not name
extern unsigned int NiRefObject_ms_uiObjects;

// src: PDB 1.10.155 (members, the constructor, the virtual destructor, DeleteThis); the constructor and destructor keep
// the count of live objects
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject() { _InterlockedDecrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual void DeleteThis();

protected:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (member, the constructors, assignment and the destructor); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

private:
    void* pData;
};

// src: PDB 1.10.155 (base, members, the constructor, the virtual destructor, IsKeyMatch and their parameters)
class NiTextKeyMatch : public NiRefObject
{
public:
    NiTextKeyMatch(const BSFixedString& kMatchKey) { m_kMatchKey = kMatchKey; }
    virtual ~NiTextKeyMatch() {}
    virtual bool IsKeyMatch(const BSFixedString& kTextKey);

private:
    BSFixedString m_kLastKeyMatched;
    BSFixedString m_kMatchKey;
};

// src: PDB 1.10.155 (both GetTimeAt overloads and their parameters)
class NiControllerSequence
{
public:
    float GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime);
    float GetTimeAt(NiTextKeyMatch* pkMatchObject, float fCurrentTime);
};

// The time of the text key kTextKey in this sequence, as seen from fCurrentTime.
float NiControllerSequence::GetTimeAt(const BSFixedString& kTextKey, float fCurrentTime)
{
    NiTextKeyMatch kMatchObject(kTextKey);
    return GetTimeAt(&kMatchObject, fCurrentTime);
}
}   // namespace ns_NiControllerSequence_GetTimeAt_BSFixedString

// @f4 0x141c15ba0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1453
namespace ns_NiControllerSequence_PopulatePoseSequence {

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char str_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


class NiObject : public NiRefObject {
};


class NiInterpController;

namespace NiTimeController {
enum CycleType {
    LOOP,
    REVERSE,
    CLAMP
};
}

// the priority an interpolator slot is reset to
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
// NiInterpController::INVALID_INDEX, which the shared symbol map does not name yet
extern const unsigned short NiInterpController_INVALID_INDEX;

class NiControllerSequence : public NiObject {
public:
    enum AnimState {
        INACTIVE
    };

    class InterpArrayItem {
    public:
        void ClearValues();

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucPriority;
        unsigned char m_ucBlendIdx;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = EmptyString(), const BSFixedString& kPropertyType = EmptyString(),
              const BSFixedString& kCtlrType = EmptyString(), const BSFixedString& kCtlrID = EmptyString(),
              const BSFixedString& kInterpolatorID = EmptyString())
        {
            ClearValues();
            m_kAVObjectName = kAVObjectName;
            m_kPropertyType = kPropertyType;
            m_kCtlrType = kCtlrType;
            m_kCtlrID = kCtlrID;
            m_kInterpolatorID = kInterpolatorID;
        }

        void ClearValues();

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                              NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps);
    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

    // Empties one slot and hands back its interpolator; inline in this function, and its result is a copy of the
    // local, not the local itself
    __forceinline NiPointer<NiInterpolator> RemoveInterpolator(unsigned int uiIndex)
    {
        NiPointer<NiInterpolator> spInterp = m_pkInterpArray[uiIndex].m_spInterpolator;
        m_pkInterpArray[uiIndex].ClearValues();
        m_pkIDTagArray[uiIndex].ClearValues();
        return NiPointer<NiInterpolator>(spInterp);
    }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::LOOP || eCycleType == NiTimeController::CLAMP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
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

class NiInterpController : public NiObject {
public:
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
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual void GetInterpolatorCount();
    virtual void GetInterpolatorID();
    virtual void GetInterpolatorIndex();
    virtual unsigned short GetInterpolatorIndexByIDTag(const NiControllerSequence::IDTag* pkIDTag) const;
    virtual void GetInterpolator();
    virtual void SetInterpolator();
    virtual void ResetTimeExtrema();
    virtual void GetCtlrID();
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
};

inline void NiControllerSequence::InterpArrayItem::ClearValues()
{
    m_spInterpolator = 0;
    m_spInterpCtlr = 0;
    m_pkBlendInterp = 0;
    m_ucPriority = NiBlendInterpolator_INVALID_INDEX;
    m_ucBlendIdx = 0xff;
}

// src: PC_PDB_2019 0x141c15ba0
void NiControllerSequence::PopulatePoseSequence(NiControllerSequence* pkPoseSequence, unsigned int uiArraySize,
                                                NiControllerSequence* pkSequenceToSynchronize, bool abRemInterps)
{
    if (abRemInterps) {
        for (unsigned int ui = 0; ui < pkPoseSequence->m_uiArraySize; ui++)
            pkPoseSequence->RemoveInterpolator(ui);
    }
    pkPoseSequence->SetCycleType(m_eCycleType);
    pkPoseSequence->m_fFrequency = m_fFrequency;
    pkPoseSequence->m_fBeginKeyTime = m_fBeginKeyTime;
    pkPoseSequence->m_fEndKeyTime = m_fEndKeyTime;
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        NiInterpolator* pkInterp = kItem.m_spInterpolator;
        NiInterpController* pkInterpCtlr = kItem.m_spInterpCtlr;
        if (pkInterp && pkInterpCtlr) {
            IDTag* pkIDTag = &m_pkIDTagArray[ui];
            unsigned short usIndex = pkInterpCtlr->GetInterpolatorIndexByIDTag(pkIDTag);
            if (usIndex != NiInterpController_INVALID_INDEX) {
                NiInterpolator* pkPoseInterp = pkInterpCtlr->CreatePoseInterpolator(usIndex);
                unsigned int uiNewIndex = pkPoseSequence->AddInterpolator(pkPoseInterp, IDTag(), 0xff);
                InterpArrayItem& kNewItem = pkPoseSequence->m_pkInterpArray[uiNewIndex];
                kNewItem.m_pkBlendInterp = kItem.m_pkBlendInterp;
                kNewItem.m_spInterpCtlr = kItem.m_spInterpCtlr;
                kNewItem.m_ucBlendIdx = kItem.m_ucBlendIdx;
            }
        }
    }
}
}   // namespace ns_NiControllerSequence_PopulatePoseSequence

// @f4 0x141c16ab0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2744
namespace ns_NiControllerSequence_CopySequenceMembers {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned int uRefs = _InterlockedDecrement(&m_uiRefCount);
    if (!uRefs)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void assign(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
class NiInterpolator : public NiObject {};
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiControllerSequence : public NiObject {
public:
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void ClearValues();
  };
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiInterpolator> m_spInterpolator;
    NiPointer<NiInterpController> m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
    void Clear() {
      m_spInterpolator.assign(0);
      m_spInterpCtlr.assign(0);
      m_pkBlendInterp = 0;
      m_ucBlendIdx = NiBlendInterpolator_INVALID_INDEX;
      m_ucPriority = 0xff;
    }
  };
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  NiPointer<NiInterpolator> remove(unsigned i) {
    NiPointer<NiInterpolator> old = m_pkInterpArray[i].m_spInterpolator.ptr;
    m_pkInterpArray[i].Clear();
    m_pkIDTagArray[i].ClearValues();
    return old.ptr;
  }
  void CopyMembers(NiControllerSequence *pDest, NiCloningProcess &kCloning);
  void CopySequenceMembers(NiControllerSequence *pDest,
                           NiCloningProcess &kCloning);
};
// src: PC_PDB_2019 0x141c16ab0
void NiControllerSequence::CopySequenceMembers(NiControllerSequence *pDest,
                                               NiCloningProcess &kCloning) {
  for (unsigned i = 0; i < pDest->m_uiArraySize; ++i)
    pDest->remove(i);
  delete[] pDest->m_pkInterpArray;
  delete[] pDest->m_pkIDTagArray;
  CopyMembers(pDest, kCloning);
}
}   // namespace ns_NiControllerSequence_CopySequenceMembers

// @f4 0x141c16cd0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2675
namespace ns_NiControllerSequence_SetPriority {
// src: PC_PDB_2019 0x141c16cd0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)


// src: PDB 1.10.155 (members, GetBaseRTTI): a class's run-time type: its name and its base class's type
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

private:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// BSGeometry::ms_RTTI (src: PDB 1.10.155), a static member the shared map does not name
extern const NiRTTI BSGeometry_ms_RTTI;

// src: PDB 1.10.155 (the destructor in slot 0, virtual slot 2, both IsKindOf forms and their parameter types); the other
// slots this function does not call are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkWanted) const
    {
        const NiRTTI* pkType = GetRTTI();
        while (pkType)
        {
            if (pkType == pkWanted)
                return true;
            pkType = pkType->GetBaseRTTI();
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* pkWanted, const NiObject* pkCandidate)
    {
        if (!pkCandidate)
            return false;
        return pkCandidate->IsKindOf(pkWanted);
    }
};


// src: PDB 1.10.155 (base, GetExtraData)
class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& kName) const;
};

// src: PDB 1.10.155 (base, member, GetValue)
class NiStringExtraData : public NiExtraData
{
public:
    const BSFixedString& GetValue() const { return m_kString; }

private:
    BSFixedString m_kString;
};


// src: PDB 1.10.155 (base, member, virtual slot 46, GetParent); the slots this function does not call are named by
// their vtable offsets
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown018();
    virtual void unknown020();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kObjectName);

    NiNode* GetParent() const { return m_pkParent; }

private:
    uint8_t DeleteThis[0x20];
    NiNode* m_pkParent;
};


// src: PDB 1.10.155 (members, the nested InterpArrayItem and IDTag with GetAVObjectName, SetPriority and its
// parameters)
class NiControllerSequence
{
public:
    class InterpArrayItem
    {
    public:
        uint8_t unknown000[0x19];
        unsigned char m_ucPriority;
        uint8_t unknown01a[0x6];
    };

    class IDTag
    {
    public:
        const BSFixedString& GetAVObjectName() const { return m_kAVObjectName; }

    private:
        BSFixedString m_kAVObjectName;
        uint8_t DeleteThis[0x20];
    };

    void SetPriority(unsigned int aiIndex, NiAVObject* apRoot);

private:
    uint8_t unknown000[0x18];
    unsigned int m_uiArraySize;
    uint8_t unknown01c[0x4];
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    uint8_t IsFadeNode[0x60];
    NiAVObject* m_pkAccumRoot;
};

// The priority of the interpolator at aiIndex, when it has none yet: read from its target object's user properties
// ("BSPriority#<n>" in the "UPB" string extra data), found by name under apRoot (the accumulation root when none is
// given). A geometry object or a "NonAccum" bone without them takes its parent's. No properties give priority 0.
void NiControllerSequence::SetPriority(unsigned int aiIndex, NiAVObject* apRoot)
{
    if (aiIndex >= m_uiArraySize)
        return;

    int priority = 0;
    if (!apRoot)
        apRoot = m_pkAccumRoot;
    if (apRoot)
    {
        const char* pcName = m_pkIDTagArray[aiIndex].GetAVObjectName().QString();
        if (pcName)
        {
            NiAVObject* pkObject = apRoot->GetObjectByName(BSFixedString(pcName));
            if (pkObject)
            {
                NiStringExtraData* pkUserProps = static_cast<NiStringExtraData*>(pkObject->GetExtraData(BSFixedString("UPB")));
                if (!pkUserProps && (NiObject::IsKindOf(&BSGeometry_ms_RTTI, pkObject) || !_stricmp(pcName + 6, "NonAccum")))
                {
                    NiNode* pkParent = pkObject->GetParent();
                    if (pkParent)
                        pkUserProps = static_cast<NiStringExtraData*>(pkParent->GetExtraData(BSFixedString("UPB")));
                }
                if (pkUserProps)
                {
                    const char* pcText = pkUserProps->GetValue().QString();
                    if (pcText)
                    {
                        const char* pcPriority = strstr(pcText, "BSPriority#");
                        if (pcPriority)
                            priority = strtol(pcPriority + 11, NULL, 10);
                    }
                }
            }
        }
    }

    if (m_pkInterpArray[aiIndex].m_ucPriority == 0xff)
        m_pkInterpArray[aiIndex].m_ucPriority = (unsigned char)priority;
}
}   // namespace ns_NiControllerSequence_SetPriority

// @f4 0x141c17040  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:522
namespace ns_NiControllerSequence_SortByBlendInterpolator {
// src: PC_PDB_2019 0x141c17040 (function name, local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global array new over the memory manager, and its parameter)
inline void* operator new[](unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (constructors, destructor, assignment, QEmptyString and its static); a private stand-in until
// include/ has it
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arOther);

    static const BSFixedString& QEmptyString()
    {
        static BSFixedString empty("");
        return empty;
    }

private:
    void* pData;
};

// src: PDB 1.10.155 (members, virtual slots 0 and 1, IncRefCount, DecRefCount); the decremented count in a named local
// as CommonLibF4 NiRefObject.h spells it
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};


// src: PDB 1.10.155 (base, slot 26 CreateClone, CopyMembers, CreateSharedClone and their parameters); the slots this
// function does not call are named by their vtable offsets
class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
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
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    NiObject* CreateSharedClone(NiCloningProcess& kCloning);
};

// src: PDB 1.10.155 (base)
class NiInterpolator : public NiObject
{
};


// src: PDB 1.10.155 (base)
class NiTextKeyExtraData : public NiObject
{
};



extern const unsigned char NiBlendInterpolator_INVALID_INDEX;   // NiBlendInterpolator::INVALID_INDEX (src: PDB 1.10.155)

// src: PDB 1.10.155 (the cycle types)
class NiTimeController
{
public:
    enum CycleType
    {
        LOOP = 0,
        REVERSE = 1,
        CLAMP = 2,
        MAX_CYCLE_TYPES = 3
    };
};

// src: PDB 1.10.155 (base, members, the nested InterpArrayItem and IDTag with their constructors and assignment,
// SortByBlendInterpolator)
class NiControllerSequence : public NiObject
{
public:
    class InterpArrayItem
    {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}

        // no interpolator, controller or blend slot, the lowest priority
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_spInterpCtlr = 0;
            m_pkBlendInterp = 0;
            m_ucBlendIdx = NiBlendInterpolator_INVALID_INDEX;
            m_ucPriority = 0xff;
        }


        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag
    {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
              const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
              const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
              const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString());

        IDTag(const IDTag& kTag) { *this = kTag; }

        IDTag& operator=(const IDTag& kTag)
        {
            m_kAVObjectName = kTag.m_kAVObjectName;
            m_kPropertyType = kTag.m_kPropertyType;
            m_kCtlrType = kTag.m_kCtlrType;
            m_kCtlrID = kTag.m_kCtlrID;
            m_kInterpolatorID = kTag.m_kInterpolatorID;
            return *this;
        }


    private:
        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void SortByBlendInterpolator();

private:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t IsTriShape[0x10];
    NiControllerManager* m_pkOwner;
    uint8_t IsSubIndexTriShape[0x20];
    BSFixedString m_kAccumRootName;
    uint8_t IsParticleSystem[0x10];
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
};

// Sorts the items, with their ID tags, by the address of their blend interpolator, lowest first (an insertion sort).
void NiControllerSequence::SortByBlendInterpolator()
{
    for (unsigned int index = 0; index < m_uiArraySize; index++)
    {
        // the held item's sort key, kept apart from the held copy
        NiBlendInterpolator* blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
        InterpArrayItem kTempItem = m_pkInterpArray[index];
        IDTag kTempIDTag = m_pkIDTagArray[index];
        for (unsigned int earlier = 0; earlier < index; earlier++)
        {
            if (m_pkInterpArray[earlier].m_pkBlendInterp > blendInterp)
            {
                // the earlier item moves up, the held one takes its place, and the moved one is held next
                m_pkInterpArray[index] = m_pkInterpArray[earlier];
                m_pkIDTagArray[index] = m_pkIDTagArray[earlier];
                m_pkInterpArray[earlier] = kTempItem;
                m_pkIDTagArray[earlier] = kTempIDTag;
                blendInterp = m_pkInterpArray[index].m_pkBlendInterp;
                kTempItem = m_pkInterpArray[index];
                kTempIDTag = m_pkIDTagArray[index];
            }
        }
    }
}
}   // namespace ns_NiControllerSequence_SortByBlendInterpolator

// @f4 0x141c17f40  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1993
namespace ns_NiControllerSequence_ReallocateArrays {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void *operator new[](size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
  }
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};
class BSFixedString {
  const char *data;

public:
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
};
extern void NiControllerSequence_IDTag_default_ctor_closure(void *self);
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;
class NiInterpolator : public NiRefObject {};
class NiControllerSequence {
public:
  class InterpArrayItem : public NiMemObject {
    NiPointer<NiInterpolator> m_spInterpolator;
    NiPointer<NiInterpController> m_spInterpCtlr;
    NiBlendInterpolator *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;

  public:
    InterpArrayItem()
        : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(255) {}
    InterpArrayItem &operator=(const InterpArrayItem &);
  };
  class IDTag : public NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;

  public:
    IDTag() { NiControllerSequence_IDTag_default_ctor_closure(this); }
  };

protected:
  char objectState[16];
  BSFixedString m_kName;
  unsigned m_uiArraySize, m_uiArrayGrowBy;
  InterpArrayItem *m_pkInterpArray;
  IDTag *m_pkIDTagArray;
  bool ReallocateArrays();
};

// src: PC_PDB_2019 0x141c17f40
bool NiControllerSequence::ReallocateArrays() {
  if (!m_uiArrayGrowBy)
    return false;
  unsigned newSize = m_uiArraySize + m_uiArrayGrowBy;
  InterpArrayItem *items = new InterpArrayItem[newSize];
  IDTag *tags = new IDTag[newSize];
  for (unsigned i = 0; i < newSize; ++i) {
    if (i < m_uiArraySize) {
      items[i] = m_pkInterpArray[i];
      tags[i] = m_pkIDTagArray[i];
    }
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  m_uiArraySize = newSize;
  m_pkInterpArray = items;
  m_pkIDTagArray = tags;
  return true;
}
}   // namespace ns_NiControllerSequence_ReallocateArrays

// @f4 0x141c18270  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1047
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_NiControllerSequence_ResolveTransformInterpolators {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

// src: fnv_decomp (CC0) nicontrollersequence.cpp:2297 (NiControllerSequence::ResolveTransformInterpolators, structure)
// src: PC_PDB_2019 0x141c18270 (names, layouts); src: Gamebryo 2.2 structure per fnv_decomp (CC0)

template <class T>
class NiPtr {
public:
    NiPtr() : m_p(0) {}
    NiPtr(T* a_p) : m_p(a_p) { if (m_p) m_p->IncRefCount(); }
    ~NiPtr() { if (m_p) Release(m_p); }
    static void Release(T* a_p) { a_p->DecRefCount(); }
    NiPtr& operator=(T* a_p)
    {
        if (m_p != a_p) {
            T* old = m_p;
            if (a_p)
                a_p->IncRefCount();
            m_p = a_p;
            if (old)
                Release(old);
        }
        return *this;
    }
    NiPtr& operator=(const NiPtr& a_o) { return *this = a_o.m_p; }
    operator T*() const { return m_p; }
    T* operator->() const { return m_p; }
    T* m_p;
};

class NiRTTI {
public:
    const char* name;
    NiRTTI* base;
};

extern NiRTTI NiMultiTargetTransformController_ms_RTTI;   // NiMultiTargetTransformController
extern NiRTTI BSMultiTargetTreadTransfController_ms_RTTI;   // BSMultiTargetTreadTransfController
extern NiRTTI NiDefaultAVObjectPalette_ms_RTTI;   // NiDefaultAVObjectPalette
extern NiRTTI NiTransformController_ms_RTTI;   // interpolator controller on a transform node
extern unsigned short NiInterpController_INVALID_INDEX;
extern BSFixedString NiControllerSequence_IDTag_IsTreadController_pc;
extern unsigned int NiControllerSequence_IDTag_IsTreadController_local_static_guard;
extern void atexit_NiControllerSequence_IDTag_IsTreadController_pc();

class NiAVObject;
class NiTimeController;

class NiObjectNET : public NiRefObject {
public:
    NiTimeController* GetController(const NiRTTI* a_rtti) const;
    void RemoveController(NiTimeController* a_ctrl);
    unsigned char pad_10[0xf8];
    unsigned long long flags;   // 0x108
};

class NiTimeController : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget(NiObjectNET* a_target);   // 0x158

    unsigned short m_usFlags;   // 0x10
    unsigned char pad_12[0x2e];
    NiPtr<NiTimeController> m_spNext;   // 0x40
};

struct BSBlendTreadTransfInterpolator {
    unsigned char pad[0x18];
    unsigned char m_uFlags;   // 0x18
    unsigned char pad2[0x2f];
};

class NiInterpController : public NiTimeController {
protected:
    NiInterpController();
};

class NiMultiTargetTransformController : public NiInterpController {
public:
    NiMultiTargetTransformController(unsigned short a_count)
    {
        blends = 0;
        targets = 0;
        count = 0;
        AllocateStorage(a_count);
    }
    void AllocateStorage(unsigned short a_count);
    BSBlendTreadTransfInterpolator* blends;   // 0x48 (72-byte elements)
    NiAVObject** targets;   // 0x50
    unsigned short count;   // 0x58
};

class BSTreadTransfInterpolator {
public:
    struct LinkInfo;
};
typedef BSTreadTransfInterpolator::LinkInfo LinkInfo;

class BSMultiTargetTreadTransfController : public NiTimeController {
public:
    BSMultiTargetTreadTransfController(unsigned short a_a, unsigned short a_b);
    unsigned short GetInterpolatorTargetIndex(NiAVObject* a_obj);
    unsigned short AddInterpolatorTarget(NiAVObject* a_obj, unsigned short a_idx, LinkInfo* a_info);
    void SetInterpolatorTarget(unsigned short a_slot, NiAVObject* a_obj, unsigned short a_idx, LinkInfo* a_info);
};
BSBlendTreadTransfInterpolator* BSMultiTargetTreadTransfController_GetBlendInterpolator(BSMultiTargetTreadTransfController* a_ctrl, unsigned short a_idx);

class NiAVObject : public NiObjectNET {
};

struct IDTag {
    unsigned char pad[0x10];
    BSFixedString name;   // 0x10
    unsigned char pad2[0x10];
};

struct InterpItem {
    unsigned char pad[0x40];
    unsigned char name[8];   // 0x40 (passed by address)
};

struct InterpData : public NiRefObject {
    unsigned char pad[0x8];
    InterpItem* items;   // 0x18
    unsigned int itemCount;   // 0x20
};

struct InterpArrayItem {
    InterpData* m_spInterpolator;   // 0x0
    NiPtr<NiTimeController> ctrl;   // 0x8
    BSBlendTreadTransfInterpolator* m_pkBlendInterp;   // 0x10
    void* pad;
};


class NiAVObjectPalette {
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI();   // 0x10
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
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual NiAVObject* FindObject(IDTag* a_tag);   // 0x140
};

struct NiControllerManager {
    unsigned char pad[0x38];
    NiAVObject* m_pkTarget;   // 0x38
    NiPtr<NiTimeController> controller;   // 0x40
    unsigned char pad2[0x60];
    bool m_bCumulative;   // 0xa8
};

class NiControllerSequence : public NiRefObject {
public:
    bool ResolveTransformInterpolators(NiObjectNET* a_target, NiAVObjectPalette* a_palette, unsigned int a_count);

    unsigned char pad_10[0x8];
    unsigned int numBlocks;   // 0x18
    InterpArrayItem* entries;   // 0x20
    IDTag* tags;   // 0x28
    unsigned char pad_30[0x30];
    NiControllerManager* manager;   // 0x60
    unsigned char pad_68[0x28];
    NiAVObject* accumRoot;   // 0x90
};

static inline const BSFixedString& TreadName()
{
    if (!(NiControllerSequence_IDTag_IsTreadController_local_static_guard & 1)) {
        NiControllerSequence_IDTag_IsTreadController_local_static_guard |= 1;
        new (&NiControllerSequence_IDTag_IsTreadController_pc) BSFixedString("BSTreadTransfController");
        atexit(atexit_NiControllerSequence_IDTag_IsTreadController_pc);
    }
    return NiControllerSequence_IDTag_IsTreadController_pc;
}

static inline bool IsTransformTag(const BSFixedString& a_name)
{
    const char* s;
    return a_name.QString() && (s = a_name.QString()) && s[2] == 'T' && s[7] == 'f';
}

static inline bool IsTreadTag(const BSFixedString& a_name)
{
    return a_name.QString() && TreadName().pData == a_name.pData;
}

inline bool IsPaletteKind(NiAVObjectPalette* a_palette)
{
    for (const NiRTTI* r = a_palette->GetRTTI(); r; r = r->base) {
        if (r == &NiDefaultAVObjectPalette_ms_RTTI)
            return true;
    }
    return false;
}

inline unsigned short FindTarget(NiMultiTargetTransformController* a_ctrl, NiAVObject* a_obj)
{
    for (unsigned short i = 0; i < a_ctrl->count; i++) {
        if (a_ctrl->targets[i] == a_obj)
            return i;
    }
    return NiInterpController_INVALID_INDEX;
}

inline unsigned short AddTarget(NiMultiTargetTransformController* a_ctrl, NiAVObject* a_obj)
{
    for (unsigned short i = 0; i < a_ctrl->count; i++) {
        if (!a_ctrl->targets[i]) {
            a_ctrl->targets[i] = a_obj;
            a_obj->flags |= 0x80;
            return i;
        }
    }
    return NiInterpController_INVALID_INDEX;
}

bool NiControllerSequence::ResolveTransformInterpolators(NiObjectNET* pkRoot, NiAVObjectPalette* pkObjectPalette, unsigned int a_count)
{
    bool bAdded = false;
    NiPtr<NiMultiTargetTransformController> spCtlr((NiMultiTargetTransformController*)pkRoot->GetController(&NiMultiTargetTransformController_ms_RTTI));
    NiPtr<BSMultiTargetTreadTransfController> spTread((BSMultiTargetTreadTransfController*)pkRoot->GetController(&BSMultiTargetTreadTransfController_ms_RTTI));

    unsigned short treadEntries = 0;
    unsigned short treadTargets = 0;
    for (unsigned int i = 0; i < numBlocks; i++) {
        if (IsTreadTag(tags[i].name)) {
            treadTargets += (unsigned short)entries[i].m_spInterpolator->itemCount;
            treadEntries++;
        }
    }

    if (!spCtlr || (!spTread && treadEntries)) {
        unsigned short xformCount = 0;
        NiDefaultAVObjectPalette* pal = 0;
        if (pkObjectPalette)
            pal = IsPaletteKind(pkObjectPalette) ? (NiDefaultAVObjectPalette*)pkObjectPalette : 0;
        if (pal) {
            xformCount = (unsigned short)(pal->GetObjectCount() - treadTargets);
        } else {
            for (unsigned int i = 0; i < numBlocks; i++) {
                if (IsTransformTag(tags[i].name))
                    xformCount++;
            }
        }
        if (!xformCount && !treadEntries) {
            return false;
        }
        if (xformCount && !spCtlr) {
            void* mem = MemoryManager::Instance().Allocate(0x60, 0, false);
            if (mem) {
                NiMultiTargetTransformController* p = new (mem) NiMultiTargetTransformController(xformCount);
                spCtlr = p;
            }
            spCtlr->SetTarget(pkRoot);
            spCtlr->m_usFlags |= 0x20;
            bAdded = true;
            if (pkRoot == manager->m_pkTarget) {
                pkRoot->RemoveController(spCtlr);
                spCtlr->m_spNext = manager->controller;
                manager->controller = spCtlr;
            }
        }
        if (treadEntries && !spTread) {
            void* mem = MemoryManager::Instance().Allocate(0x68, 0, false);
            BSMultiTargetTreadTransfController* p = 0;
            if (mem)
                p = new (mem) BSMultiTargetTreadTransfController(treadEntries, treadTargets);
            if (p) {
                spTread = p;
            }
            spTread->SetTarget(pkRoot);
            spTread->m_usFlags |= 0x20;
            bAdded = true;
            if (pkRoot == manager->m_pkTarget) {
                pkRoot->RemoveController(spTread);
                spTread->m_spNext = manager->controller;
                manager->controller = spTread;
            }
        }
    }

    unsigned short idx = 0;
    for (unsigned int i = 0; i < numBlocks; i++) {
        InterpArrayItem& entry = entries[i];
        IDTag& tag = tags[i];
        if (IsTransformTag(tag.name)) {
            NiAVObject* obj = pkObjectPalette->FindObject(&tag);
            if (!obj || (accumRoot == obj && manager->m_bCumulative))
                continue;
            NiTimeController* z = obj->GetController(&NiTransformController_ms_RTTI);
            unsigned short s = FindTarget(spCtlr, obj);
            if (s == NiInterpController_INVALID_INDEX) {
                s = AddTarget(spCtlr, obj);
                if (s == NiInterpController_INVALID_INDEX)
                    continue;
            } else {
                spCtlr->targets[s] = obj;
                obj->flags |= 0x80;
            }
            obj->RemoveController(z);
            entry.ctrl = spCtlr;
            entry.m_pkBlendInterp = &spCtlr->blends[s];
            entry.m_pkBlendInterp->m_uFlags |= 1;
        } else if (IsTreadTag(tag.name)) {
            InterpData* interp = entry.m_spInterpolator;
            for (unsigned int j = 0; j < interp->itemCount; j++) {
                InterpItem* item = &interp->items[j];
                NiAVObject* obj = pkObjectPalette->FindObject((IDTag*)item->name);
                unsigned short slot = spTread->GetInterpolatorTargetIndex(obj);
                if (slot == NiInterpController_INVALID_INDEX)
                    spTread->AddInterpolatorTarget(obj, idx, (LinkInfo*)item);
                else
                    spTread->SetInterpolatorTarget(slot, obj, idx, (LinkInfo*)item);
            }
            entry.ctrl = spTread;
            entry.m_pkBlendInterp = BSMultiTargetTreadTransfController_GetBlendInterpolator(spTread, idx);
            idx++;
            entry.m_pkBlendInterp->m_uFlags |= 1;
        }
    }

    return bAdded;
}
}   // namespace ns_NiControllerSequence_ResolveTransformInterpolators
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
