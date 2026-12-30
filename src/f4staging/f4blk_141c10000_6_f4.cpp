// src/f4staging/f4blk_141c10000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x141c16ab0
namespace f4m_141c16ab0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
class NiMemObject {
public:
  static void operator delete[](void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
  }
};
class BSFixedString {
public:
  const char *data;
  ~BSFixedString();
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
class NiInterpController : public NiObject {};
class NiCloningProcess;
extern const unsigned char DAT_142e1ee78;
class NiControllerSequence : public NiObject {
public:
  struct IDTag : NiMemObject {
    BSFixedString m_kAVObjectName, m_kPropertyType, m_kCtlrType, m_kCtlrID,
        m_kInterpolatorID;
    void FUN_141c19eb0();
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
      m_ucBlendIdx = DAT_142e1ee78;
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
    m_pkIDTagArray[i].FUN_141c19eb0();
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
}   // namespace f4m_141c16ab0

// @f4 0x141c16cd0
namespace f4m_141c16cd0 {
// src: PC_PDB_2019 0x141c16cd0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)

// src: PDB 1.10.155 (member, the constructor from text, the destructor, QString); a private stand-in until include/
// has it
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    const char* QString() const;

private:
    void* pData;
};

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
extern const NiRTTI DAT_145c0a0f0;

// src: PDB 1.10.155 (the destructor in slot 0, virtual slot 2, both IsKindOf forms and their parameter types); the other
// slots this function does not call are named by their vtable offsets
class NiObject
{
public:
    virtual ~NiObject();
    virtual void unknown008();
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

class NiNode;

// src: PDB 1.10.155 (base, member, virtual slot 46, GetParent); the slots this function does not call are named by
// their vtable offsets
class NiAVObject : public NiObjectNET
{
public:
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual NiAVObject* GetObjectByName(const BSFixedString& kObjectName);

    NiNode* GetParent() const { return m_pkParent; }

private:
    uint8_t unknown008[0x20];
    NiNode* m_pkParent;
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
{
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
        uint8_t unknown008[0x20];
    };

    void SetPriority(unsigned int aiIndex, NiAVObject* apRoot);

private:
    uint8_t unknown000[0x18];
    unsigned int m_uiArraySize;
    uint8_t unknown01c[0x4];
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    uint8_t unknown030[0x60];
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
                if (!pkUserProps && (NiObject::IsKindOf(&DAT_145c0a0f0, pkObject) || !_stricmp(pcName + 6, "NonAccum")))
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
}   // namespace f4m_141c16cd0
