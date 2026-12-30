// Functions of game/savegame/BGSSaveLoadGlobalFunc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "Actor.h"
#include <string.h>
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140ce84e0  game/savegame/BGSSaveLoadGlobalFunc.cpp:44
namespace ns_BSLoadGameAVObject {
class NiNode;
class NiRTTI;
class TESObjectCELL;
class BGSInventoryList;
class ExtraDataList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019 (BSFixedString: a pooled string handle); the constructor and destructor are out of line
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;
};

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_name;   // 0x10
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiNode: the child array NiTObjectArray<NiPointer<NiAVObject> > at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetEffectiveSize() const { return m_usESize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char cPad018[0x108];
    void* m_kChildren_vtbl;     // 0x120
    NiAVObject** m_pBase;       // 0x128
    unsigned short m_usMaxSize; // 0x130
    unsigned short m_usSize;    // 0x132
    unsigned short m_usESize;   // 0x134
    unsigned short m_usGrowBy;  // 0x136
};



template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460), reasoned name
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

public:
    TESObjectCELL* pParentCell;                   // 0xb8
    OBJ_REFR data;                                // 0xc0
    LOADED_REF_DATA* pLoadedData;                 // 0xf0
    BGSInventoryList* pInventoryList;             // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList;   // 0x100
    unsigned short usRefScale;                    // 0x108
    unsigned char eModelState;                    // 0x10a
    bool bPredestroyed;                           // 0x10b
};


class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
    bool LoadFormID(unsigned int& arFormID);
    void LoadStringA(BSFixedString& arString);   // BGSLoadGameBuffer::LoadString (no map name)
};

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID
int GetObjectCountInSceneGraph(NiAVObject* apObject, bool abIgnoreDecal, bool abIgnoreSkinnedDecal);
NiAVObject* GetObjectByIndexInSceneGraph(NiAVObject* apObject, int aiIndex, bool abIgnoreDecal, bool abIgnoreSkinnedDecal);

// src: PC_PDB_2019 0x140ce84e0
bool BSLoadGameAVObject(BGSLoadGameBuffer* apLoadGameBuffer, NiAVObject*& aprObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal)
{
    bool valid;
    apLoadGameBuffer->LoadDataEndian(&valid, 1, 1);
    if (valid)
    {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uiFormID));
        BSFixedString childName;
        apLoadGameBuffer->LoadStringA(childName);
        int itemCount = 0;
        apLoadGameBuffer->LoadDataEndian(&itemCount, 4, 4);
        int index = 0;
        apLoadGameBuffer->LoadDataEndian(&index, 4, 4);

        if (pRef)
        {
            NiAVObject* p3D = pRef->Get3D();
            if (p3D)
            {
                if (index < 0)
                {
                    aprObject = p3D;
                }
                else
                {
                    // Find the one child of the root with the saved name, then the saved object under it.
                    bool bUnique = true;
                    NiAVObject* pFound = 0;
                    NiNode* pNode = p3D->IsNode();
                    if (pNode)
                    {
                        for (unsigned int i = 0; i < pNode->GetEffectiveSize(); ++i)
                        {
                            NiAVObject* pChild = pNode->GetAt(i);
                            if (pChild && pChild->m_name == childName)
                            {
                                if (pFound)
                                    bUnique = false;
                                pFound = pChild;
                            }
                        }
                    }
                    if (!bUnique)
                        aprObject = 0;
                    else if (pFound)
                    {
                        if (GetObjectCountInSceneGraph(pFound, aIgnoreDecal, aIgnoreSkinnedDecal) == itemCount)
                            aprObject = GetObjectByIndexInSceneGraph(pFound, index, aIgnoreDecal, aIgnoreSkinnedDecal);
                        else
                            aprObject = 0;
                    }
                }
            }
            else
            {
                aprObject = 0;
            }
        }
        else
        {
            aprObject = 0;
        }
    }
    else
    {
        aprObject = 0;
    }
    return aprObject == 0;
}
}   // namespace ns_BSLoadGameAVObject

// @f4 0x140ce86b0  game/savegame/BGSSaveLoadGlobalFunc.cpp:160
namespace ns_BSSaveGameAVObject {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned int aiUnusuedMetaDataArg);
extern void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      BGSSaveGameBuffer_SaveDataEndian(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      BGSSaveGameBuffer_ExpandBuffer(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
};
class NiNode;
class NiAVObject {
public:
  char objectHeader[0x10];
  BSFixedString m_kName;
  char objectData[0x10];
  NiNode *m_pkParent;
};
class NiNode : public NiAVObject {
public:
  char nodeData[0x128 - 0x30];
  NiAVObject **children;
  unsigned short capacity;
  unsigned short used;
};
class TESObjectREFR : public TESForm {
  struct SceneMethods {
    void *referenceMethods[140];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
  };

public:
  NiAVObject *Get3D() const {
    return (*reinterpret_cast<SceneMethods *const *>(this))->Get3D(this);
  }
  bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
};
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *);
extern bool TESObjectREFR_IsCellAttached(const TESObjectREFR *);
extern int GetObjectIndexInSceneGraph(NiAVObject *, const NiAVObject *, bool, bool);
extern int GetObjectCountInSceneGraph_NiAVObject_bool(NiAVObject *, bool, bool);
extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern void BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer *, const char *, unsigned);
extern const char str_empty[];
static inline bool ValidReference(const TESObjectREFR *ref) {
  struct State {
    bool attached, enabled;
  };
  State state = {TESObjectREFR_IsCellAttached(ref), !ref->IsDisabled()};
  return state.attached && state.enabled;
}
struct SceneName : BSFixedString {
  SceneName(const char *name) { BSFixedString_ctor_char(this, name); }
  ~SceneName() { BSFixedString_dtor(this); }
};
// src: PC_PDB_2019 0x140ce86b0
void BSSaveGameAVObject(BGSSaveGameBuffer *apSaveGameBuffer,
                        const NiAVObject *apObject, bool aIgnoreDecal,
                        bool aIgnoreSkinnedDecal,
                        unsigned aiUnusuedMetaDataArg) {
  TESObjectREFR *ref =
      apObject ? TESObjectREFR_FindReferenceFor3D(const_cast<NiAVObject *>(apObject)) : 0;
  bool valid = ref && ValidReference(ref);
  int itemCount = -1, index = -1;
  NiAVObject *first = 0;
  int rootIndex = ref ? GetObjectIndexInSceneGraph(ref->Get3D(), apObject, true, true) : -1;
  if (rootIndex > 0) {
    first = const_cast<NiAVObject *>(apObject);
    NiAVObject *root = ref->Get3D();
    while (first) {
      NiNode *parent = first->m_pkParent;
      if (parent == root) {
        SceneName firstName(BSFixedString_QString(&first->m_kName));
        for (unsigned i = 0; i < parent->used; ++i) {
          NiAVObject *sibling = parent->children[i];
          if (sibling && sibling != first &&
              sibling->m_kName.pData == firstName.pData) {
            first = 0;
            break;
          }
        }
        break;
      }
      first = parent;
    }
    if (first) {
      itemCount = GetObjectCountInSceneGraph_NiAVObject_bool(first, aIgnoreDecal, aIgnoreSkinnedDecal);
      index = GetObjectIndexInSceneGraph(first, apObject, aIgnoreDecal, aIgnoreSkinnedDecal);
    }
    valid &= itemCount >= 0 && index >= 0;
  } else {
    valid &= rootIndex == 0;
  }
  apSaveGameBuffer->Save(&valid, sizeof(valid), aiUnusuedMetaDataArg);
  if (valid) {
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, ref, aiUnusuedMetaDataArg);
    SceneName str(first ? BSFixedString_QString(&first->m_kName) : str_empty);
    BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&str), aiUnusuedMetaDataArg);
    apSaveGameBuffer->Save(&itemCount, sizeof(itemCount), aiUnusuedMetaDataArg);
    apSaveGameBuffer->Save(&index, sizeof(index), aiUnusuedMetaDataArg);
  }
}
}   // namespace ns_BSSaveGameAVObject
