// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "types/NiControllerManager.h"

// @f4 0x141c12f40  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:92
namespace ns_NiControllerSequence_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
struct NiMemObject {
  static void operator delete[](void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
};
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
  virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned long count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
};
class NiObject : public NiRefObject {};
template <class T> struct NiPointer : NiMemObject {
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    T *old = ptr;
    if (old)
      old->DecRefCount();
  }
};
extern bool NiControllerManager_StopTransSourceSequence(NiControllerManager *, float);
class NiControllerSequence;
extern void NiControllerSequence_DetachInterpolators(NiControllerSequence *);
class NiControllerSequence : public NiObject {
public:
  struct InterpArrayItem : NiMemObject {
    NiPointer<NiObject> m_spInterpolator, m_spInterpCtlr;
    void *m_pkBlendInterp;
    unsigned char m_ucBlendIdx, m_ucPriority;
  };
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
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
};
// src: PC_PDB_2019 0x141c12f40
NiControllerSequence::~NiControllerSequence() {
  if (m_eState) {
    if (m_fLastTime != -FLT_MAX)
      m_fOffset += m_fWeightedLastTime / m_fFrequency - m_fLastTime;
    if (m_eState == 5 && m_pkOwner)
      NiControllerManager_StopTransSourceSequence(m_pkOwner, 0.0f);
    m_fDestFrame = -FLT_MAX;
    m_eState = 0;
    m_pkPartnerSequence = 0;
    NiControllerSequence_DetachInterpolators(this);
  }
  delete[] m_pkInterpArray;
  delete[] m_pkIDTagArray;
  if (usNumNotes > 0)
    delete[] spAnimNotesA;
}
}   // namespace ns_NiControllerSequence_dtor

// @f4 0x141c15860  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1365
// src: PC_PDB_2019 0x141c15860 (function name)
// src: PDB 1.10.155 (class, method and parameter names, layouts)

// src: PDB 1.10.155 (member, the constructor from a string and the destructor); a private stand-in until include/ has it
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

private:
    void* pData;
};

// src: PDB 1.10.155 (GetKeyTimeAt, both StartBlend overloads and their parameters)
class NiControllerSequence
{
public:
    float GetKeyTimeAt(const BSFixedString& kTextKey) const;

    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration, float fDestFrame, int iPriority,
                    float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
    bool StartBlend(NiControllerSequence* pkDestSequence, float fDuration, const char* pcDestTextKey, int iPriority,
                    float fSourceWeight, float fDestWeight, NiControllerSequence* pkTimeSyncSeq);
};

// Blends into pkDestSequence starting at the time of its text key pcDestTextKey; without a key, or when the
// destination has no such key (the time is -FLT_MAX), it starts at frame 0.
bool NiControllerSequence::StartBlend(NiControllerSequence* pkDestSequence, float fDuration, const char* pcDestTextKey,
                                      int iPriority, float fSourceWeight, float fDestWeight,
                                      NiControllerSequence* pkTimeSyncSeq)
{
    float destFrame = 0.0f;
    if (pcDestTextKey)
    {
        float keyTime = pkDestSequence->GetKeyTimeAt(BSFixedString(pcDestTextKey));
        if (keyTime != -FLT_MAX)
        {
            destFrame = keyTime;
        }
    }

    return StartBlend(pkDestSequence, fDuration, destFrame, iPriority, fSourceWeight, fDestWeight, pkTimeSyncSeq);
}
