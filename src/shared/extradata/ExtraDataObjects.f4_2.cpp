// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <float.h>
#include "TESForm.h"
#include "BSExtraData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "SEX.h"
#include "IAnimationGraphManagerHolder.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "types/BipedAnim.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"
#include "types/BGSBehaviorGraphModel.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMagicShaderParticles.h"

// @f4 0x1400b72e0  shared/extradata/ExtraDataObjects.cpp:203
namespace ns_ExtraDismemberedLimbs_ctor {
// One piece of extra data on a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSExtraData {
public:
    BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The limbs cut off an actor.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ExtraDismemberedLimbs : public BSExtraData {
public:
    ExtraDismemberedLimbs();
    ~ExtraDismemberedLimbs();

    uint32_t limbs;
    bool processed;
    BSTArray data;
    TESForm* weapon;
    int64_t formID;
};

// src: modding community (Buffout 4 PDB)
ExtraDismemberedLimbs::ExtraDismemberedLimbs() : BSExtraData(0x5c), limbs(0), processed(false), weapon(0), formID(-1)
{
}
}   // namespace ns_ExtraDismemberedLimbs_ctor

// @f4 0x1400b7350  shared/extradata/ExtraDataObjects.cpp:207
namespace ns_ExtraDismemberedLimbs_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
    char extraData[16];
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;
};
struct LimbEntry {
    void* part;
    TBO_InstanceData* object;
    ~LimbEntry() {
        TBO_InstanceData* retained = object;
        if (retained && _InterlockedDecrement(&retained->uiRefCount) == 0)
            delete retained;
    }
};
template<class T>
class LimbArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LimbArray() {
        T* item = static_cast<T*>(data);
        if (item) {
            for (unsigned int count = size; count; --count, ++item)
                item->~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct DismemberedLimb {
    struct Entries : BSTArrayHeapAllocator, BSTArrayBase {} entries;
    const char* name;
    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), memory, false);
    }
};
class ExtraDismemberedLimbs : public BSExtraData {
public:
    unsigned short sLimbs, AppliedTo3D;
    bool bEaten;
    LimbArray<DismemberedLimb*> DismemberedLimbs;
    TESForm* pDeathObject;
    int eCauseofDeath, eLastHitLimb;
    virtual ~ExtraDismemberedLimbs();
};

extern void BSFixedString_dtor(const char**);

// src: PC_PDB_2019 0x1400b7350
ExtraDismemberedLimbs::~ExtraDismemberedLimbs()
{
    for (unsigned int i = 0; i < DismemberedLimbs.size; ++i) {
        DismemberedLimb* limb = static_cast<DismemberedLimb**>(DismemberedLimbs.data)[i];
        if (limb) {
            BSFixedString_dtor(&limb->name);
            LimbEntry* item = static_cast<LimbEntry*>(limb->entries.data);
            if (item) {
                const unsigned int size = limb->entries.size;
                for (unsigned int index = 0; index < size; ++index) {
                    item->~LimbEntry();
                    ++item;
                }
                limb->entries.Deallocate();
                limb->entries.size = 0;
            }
            BSTArrayBase_dtor(&limb->entries);
            BSTArrayHeapAllocator_dtor(&limb->entries);
            DismemberedLimb::operator delete(limb);
        }
    }
}
}   // namespace ns_ExtraDismemberedLimbs_dtor

// @f4 0x1400b7490  shared/extradata/ExtraDataObjects.cpp:215
namespace ns_ExtraDismemberedLimbs_Dismember {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};

extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString *self) throw();
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *self,
                                    const BSFixedString &aRhs) throw();

class BSFixedString {
public:
  const char *pString;
  BSFixedString() { BSFixedString_ctor(this); }
  BSFixedString &operator=(const BSFixedString &aRhs) {
    return BSFixedString_operator_assign(this, aRhs);
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  unsigned Add(const T &value) {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

extern bool CompareArrays_BGSObjectInstance(const BSTArray<BGSObjectInstance> &arArray,
                          const BSTArray<BGSObjectInstance> &arOtherArray) throw();
extern void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Clear(BSTArray<BGSObjectInstance> *self,
                          bool abFreeMemory) throw();

struct DismemberedLimb {
  BSTArray<BGSObjectInstance> Objects;
  BSFixedString SeverRoot;
  float fOffset;
  unsigned char eLimb;
  bool bExploded;
  bool bHidden;
  bool bUnused;
  bool bApplied;

  DismemberedLimb()
      : fOffset(0), eLimb(0), bExploded(false), bHidden(false), bUnused(false),
        bApplied(false) {}

  static void *operator new(size_t bytes) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                         bytes, 0, false);
  }
};

extern void BipedAnim_BuildObjectArray(BipedAnim *self,
                          BSTArray<BGSObjectInstance> &arObjectArray) throw();

class TESObjectREFR {
public:
  struct Methods {
    void *baseMethods[162];
    BipedAnim **(*GetBiped)(TESObjectREFR *);
  } *methods;
  char formState[0x12];
  unsigned char formType;
};
class Actor : public TESObjectREFR {
public:
  BipedAnim **GetBiped() throw() { return methods->GetBiped(this); }
};
class PlayerCharacter;
extern PlayerCharacter *pPlayer_2;


namespace BGSBodyPartDefs {
enum LIMB_ENUM {};
}

class ExtraDismemberedLimbs : public BSExtraData {
public:
  unsigned short sLimbs;
  unsigned short AppliedTo3D;
  bool bEaten;
  BSTArray<DismemberedLimb *> DismemberedLimbs;
  TESForm* pDeathObject;
  int eCauseofDeath;
  int eLastHitLimb;

  void Dismember(TESObjectREFR *apRef, BGSBodyPartDefs::LIMB_ENUM aeLimb,
                 bool abExplodedLimb, const BSFixedString &arSeverRoot,
                 float afOffset);
};

// src: PC_PDB_2019 0x1400b7490
void ExtraDismemberedLimbs::Dismember(TESObjectREFR *apRef,
                                      BGSBodyPartDefs::LIMB_ENUM aeLimb,
                                      bool abExplodedLimb,
                                      const BSFixedString &arSeverRoot,
                                      float afOffset) {
  MemoryContextScope context(0x5e);
  if (!(sLimbs & (1 << aeLimb))) {
    sLimbs |= 1 << aeLimb;
    DismemberedLimb *plimb = new DismemberedLimb;
    unsigned index = DismemberedLimbs.Add(plimb);
    plimb->SeverRoot = arSeverRoot;
    plimb->eLimb = static_cast<unsigned char>(aeLimb);
    plimb->bExploded = abExplodedLimb;
    plimb->fOffset = afOffset;
    plimb->bHidden = false;
    if (abExplodedLimb) {
      plimb->bHidden = true;
    } else if (apRef) {
      Actor *pactor =
          apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
      if (pactor && apRef != reinterpret_cast<TESObjectREFR *>(pPlayer_2)) {
        BipedAnim_BuildObjectArray(*pactor->GetBiped(), plimb->Objects);
        if (index) {
          for (int i = index - 1; i >= 0; --i) {
            DismemberedLimb *pother = DismemberedLimbs[i];
            if (!pother->bHidden) {
              if (CompareArrays_BGSObjectInstance(pother->Objects, plimb->Objects)) {
                plimb->bHidden = true;
                BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_Clear(&plimb->Objects, true);
              }
              break;
            }
          }
        }
      }
    }
  }
}
}   // namespace ns_ExtraDismemberedLimbs_Dismember

// @f4 0x1400b9110  shared/extradata/ExtraDataObjects.cpp:1463
namespace ns_ExtraUsedMarkers_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraUsedMarkers : BSExtraData { Arr arr; ExtraUsedMarkers(); virtual ~ExtraUsedMarkers(); };
ExtraUsedMarkers::ExtraUsedMarkers() : BSExtraData(0x12) {}
}   // namespace ns_ExtraUsedMarkers_ctor

// @f4 0x1400b93b0  shared/extradata/ExtraDataObjects.cpp:1546
namespace ns_ExtraReservedMarkers_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraReservedMarkers : BSExtraData { Arr arr; ExtraReservedMarkers(); virtual ~ExtraReservedMarkers(); };
ExtraReservedMarkers::ExtraReservedMarkers() : BSExtraData(0x7e) {}
}   // namespace ns_ExtraReservedMarkers_ctor

// @f4 0x1400ba550  shared/extradata/ExtraDataObjects.cpp:1759
namespace ns_ExtraLinkedRefChildren_dtor {
// The block of a BSTSmallArray while its elements are stored in the object itself.
const uint32_t kBlockIsInline = 0x80000000;

// The destructor of BSTArrayBase is not declared in the image, so it is called by placeholder
// as a free function taking the object pointer.
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);

// The heap block of a BSTSmallArray.  The elements live in the object while uiFlags has the
// inline bit, and on the heap otherwise.
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiFlags;
    union {
        void* data;
        uint64_t inlineBlock[2];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocatorCore allocator;
    BSTArrayBase base;

    ~BSTSmallArray()
    {
        void* block = (allocator.uiFlags & kBlockIsInline) ? allocator.inlineBlock : allocator.data;
        if (block) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint32_t type;
};

class ExtraLinkedRefChildren : public BSExtraData {
public:
    struct LinkedRefChild {
        void* object;
        void* reference;
    };

    virtual ~ExtraLinkedRefChildren();

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// src: PC_PDB_2019 0x1400ba550
ExtraLinkedRefChildren::~ExtraLinkedRefChildren()
{
}
}   // namespace ns_ExtraLinkedRefChildren_dtor

// @f4 0x1400ba710  shared/extradata/ExtraDataObjects.cpp:7283
namespace ns_ExtraPowerLinks_LoadGame {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the allocator's growth.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);




// A BSTArray<ExtraPowerLinks::Element>.  src: f4decomp_symbols.json (Array::Resize)
template <class T>
class Unknown_Array {
public:
    T* Data() { return static_cast<T*>(allocator.data); }

    T* begin()
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return first;
    }
    T* end()
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraPowerLinks : public BSExtraData {
public:
    // src: PC_PDB_2019 ExtraPowerLinks::Element
    struct Element {
        Element(uint32_t auiFormID, uint32_t auiLinkType) : FormID(auiFormID), LinkType(auiLinkType) {}
        Element(const Element& arElement) : FormID(arElement.FormID), LinkType(arElement.LinkType) {}

        uint32_t FormID;
        uint32_t LinkType;
    };

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown_Array<Element> PowerLinksA;
};

// The element array of ExtraPowerLinks.  src: f4decomp_symbols.json (Array::Resize)
class Array : public Unknown_Array<ExtraPowerLinks::Element> {
public:
    bool Resize(uint32_t auiSize);
};

// A BSTArray<unsigned int> on the stack.
class Unknown_FormIDArray {
public:
    Unknown_FormIDArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_FormIDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    uint32_t* Data() { return static_cast<uint32_t*>(allocator.data); }
    uint32_t& operator[](uint32_t index) { return Data()[index]; }

    uint32_t* begin()
    {
        uint32_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    uint32_t* end()
    {
        uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    bool SetSize(uint32_t auiSize)
    {
        if (auiSize && auiSize != base.size && auiSize > allocator.capacity) {
            bool bResult;
            if (allocator.capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(&allocator, auiSize, sizeof(uint32_t));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(&allocator, auiSize, base.size, 0, 0, sizeof(uint32_t));
            }
            if (!bResult) {
                return false;
            }
        }
        base.size = auiSize;
        return true;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads the power links from a save game; saves older than version 63 hold only form IDs.  src: PC_PDB_2019 0x1400ba710
void ExtraPowerLinks::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (apLoadGameBuffer->GetVersion() >= 63) {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        static_cast<Array&>(PowerLinksA).Resize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            Element& element = PowerLinksA.Data()[i];
            apLoadGameBuffer->LoadFormID(element.FormID);
            apLoadGameBuffer->LoadDataEndian(&element.LinkType, 4, 4);
        }
    } else {
        Unknown_FormIDArray formIDA;
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        formIDA.SetSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i) {
            apLoadGameBuffer->LoadFormID(formIDA[i]);
        }
        for (auto& formID : formIDA) {
            if (formID) {
                PowerLinksA.Add(Element(formID, 0));
            }
        }
    }
}
}   // namespace ns_ExtraPowerLinks_LoadGame

// @f4 0x1400baaf0  shared/extradata/ExtraDataObjects.cpp:2197
namespace ns_ExtraActivateRef_Copy {
extern __declspec(thread) uint32_t etMemContextS;


struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) {
        etMemContextS = auiContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

struct REF_ACTIVATE_DATA {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;
    float fActivateDelay;

    REF_ACTIVATE_DATA() : fActivateDelay(0.0f) {
        hActivateRef.iBits = 0;
    }

    void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
};

void FreeActivateList(BSSimpleList<REF_ACTIVATE_DATA*>* apList);

static inline bool IsActivateListEmpty(const BSSimpleList<REF_ACTIVATE_DATA*>* apList) {
    return !apList->m_pkNext && !apList->m_item;
}

static inline void AddHeadActivateList(BSSimpleList<REF_ACTIVATE_DATA*>& arList, REF_ACTIVATE_DATA* const& arItem) {
    // Q14: Pointer order check against null preserves the post-assignment null test emitted by the game.
    if (arItem > 0) {
        if (!arList.m_item) {
            arList.m_item = arItem;
        } else {
            BSSimpleList<REF_ACTIVATE_DATA*>* pNew = static_cast<BSSimpleList<REF_ACTIVATE_DATA*>*>(
                MemoryManager::Instance().Allocate(sizeof(BSSimpleList<REF_ACTIVATE_DATA*>), 0, false));
            if (pNew) {
                pNew->m_item = arList.m_item;
                pNew->m_pkNext = 0;
            } else {
                pNew = 0;
            }
            pNew->m_pkNext = arList.m_pkNext;
            arList.m_pkNext = pNew;
            arList.m_item = arItem;
        }
    }
}

class ExtraActivateRef : public BSExtraData {
public:
    void Copy(BSExtraData* apCopy);

    unsigned char cActivateFlags;
    BSSimpleList<REF_ACTIVATE_DATA*> ParentList;
};

// src: PC_PDB_2019 0x1400baaf0
void ExtraActivateRef::Copy(BSExtraData* apCopy) {
    AutoMemContext kMemContext(0x5e);

    if (cEtype == apCopy->cEtype) {
        ExtraActivateRef* pCopy = static_cast<ExtraActivateRef*>(apCopy);
        FreeActivateList(&ParentList);

        BSSimpleList<REF_ACTIVATE_DATA*>* pNode = &pCopy->ParentList;
        while (pNode && !IsActivateListEmpty(pNode)) {
            REF_ACTIVATE_DATA* pSrc = pNode->m_item;
            pNode = pNode->m_pkNext;
            REF_ACTIVATE_DATA* pNew = new REF_ACTIVATE_DATA();
            *pNew = *pSrc;
            AddHeadActivateList(ParentList, pNew);
        }

        cActivateFlags = pCopy->cActivateFlags;
    }
}
}   // namespace ns_ExtraActivateRef_Copy

// @f4 0x1400bccb0  shared/extradata/ExtraDataObjects.cpp:2937
namespace ns_ExtraFriendHits_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraFriendHits : BSExtraData { Arr arr; ExtraFriendHits(); virtual ~ExtraFriendHits(); };
ExtraFriendHits::ExtraFriendHits() : BSExtraData(0x44) {}
}   // namespace ns_ExtraFriendHits_ctor

// @f4 0x1400bd490  shared/extradata/ExtraDataObjects.cpp:3127
namespace ns_ExtraFactionChanges_dtor {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: RTTI (class name; its destructor is inline and empty)
class BSExtraData {
public:
    virtual ~BSExtraData() {}
    uint8_t pad08[0x18];
};

// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class ExtraFactionChanges : public BSExtraData {
public:
    ~ExtraFactionChanges();
    HeapArray unk20;  // BSTArray  src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x1400bd490
ExtraFactionChanges::~ExtraFactionChanges()
{
}
}   // namespace ns_ExtraFactionChanges_dtor

// @f4 0x1400be100  shared/extradata/ExtraDataObjects.cpp:687
namespace ns_ExtraGuardedRefData_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraGuardedRefData : BSExtraData { Arr arr; ExtraGuardedRefData(); virtual ~ExtraGuardedRefData(); };
ExtraGuardedRefData::ExtraGuardedRefData() : BSExtraData(0x78) {}
}   // namespace ns_ExtraGuardedRefData_ctor

// @f4 0x1400bf040  shared/extradata/ExtraDataObjects.cpp:3591
namespace ns_ExtraAliasInstanceArray_ctor {
class BSExtraData
{
public:
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
    virtual ~BSExtraData();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AliasInstanceArray : ConstructedHeapAllocator, ConstructedArrayBase {};
class BSReadWriteLock
{
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
public:
    BSReadWriteLock();
};
class ExtraAliasInstanceArray : public BSExtraData
{
    AliasInstanceArray pAliasArrayA;
    BSReadWriteLock AliasArrayLock;
public:
    ExtraAliasInstanceArray();
    virtual ~ExtraAliasInstanceArray();
};
// src: PC_PDB_2019 0x1400bf040
ExtraAliasInstanceArray::ExtraAliasInstanceArray() : BSExtraData(0x88), AliasArrayLock(BSReadWriteLock()) {}
}   // namespace ns_ExtraAliasInstanceArray_ctor

// @f4 0x1400c0470  shared/extradata/ExtraDataObjects.cpp:3966
namespace ns_ExtraPromotedRef_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};
struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraPromotedRef : BSExtraData { Arr arr; ExtraPromotedRef(); virtual ~ExtraPromotedRef(); };
ExtraPromotedRef::ExtraPromotedRef() : BSExtraData(0x8c) {}
}   // namespace ns_ExtraPromotedRef_ctor

// @f4 0x1400c0cd0  shared/extradata/ExtraDataObjects.cpp:4699
namespace ns_ExtraTextDisplayData_SetTextPair {
class MemoryManager {
public:
    void* Allocate(size_t, unsigned, bool);
    void MemoryManager_UpdateInitState(unsigned*);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct TextPairFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct TextPair {
    BSFixedString first;
    TESForm* second;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);

class TextPairArray {
public:
    TextPairArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ExtraTextDisplayData {
public:
    void SetTextPair(const BSFixedString& arString, TESForm* apForm);

    char pad00[0x38];
    TextPairArray* pTextPairA;
};

// src: PC_PDB_2019 0x1400c0cd0
void ExtraTextDisplayData::SetTextPair(const BSFixedString& arString, TESForm* apForm)
{
    TextPairArray* array = pTextPairA;
    if (!array) {
        pTextPairA = new TextPairArray;
    } else {
        TextPair* end = 0;
        TextPair* begin = 0;
        if (array->base.size) {
            begin = static_cast<TextPair*>(array->allocator.data);
            end = begin + array->base.size;
        }
        for (TextPair* it = begin; it != end; ++it) {
            if (it->first.data == arString.data) {
                it->second = apForm;
                return;
            }
        }
    }
    TextPair pair;
    pair.first = arString;
    pair.second = apForm;
    array = pTextPairA;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayBase* base = &array->base;
    TextPairFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;
    uint32_t index = base->AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 16);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        TextPair* slot = &static_cast<TextPair*>(array->allocator.data)[index];
        if (slot) {
            new (&slot->first) BSFixedString(pair.first);
            slot->second = pair.second;
        }
    }
}
}   // namespace ns_ExtraTextDisplayData_SetTextPair

// @f4 0x1400c3bc0  shared/extradata/ExtraDataObjects.cpp:5458
namespace ns_ExtraCellGrassData_ctor {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
struct A1 : BSTArrayHeapAllocator { A1() { BSTArrayHeapAllocator_ctor(this); } };
struct B1 : BSTArrayBase { B1() { BSTArrayBase_ctor(this); } };
struct Arr : A1, B1 {};

struct BSExtraData { virtual ~BSExtraData(); BSExtraData* next; unsigned short flags; unsigned char type;
  BSExtraData(unsigned char t) : next(0), flags(0), type(t) {} };
struct ExtraCellGrassData : BSExtraData { Arr arr; void* extra; ExtraCellGrassData(); virtual ~ExtraCellGrassData(); };
ExtraCellGrassData::ExtraCellGrassData() : BSExtraData(0xa7), extra(0) {}
}   // namespace ns_ExtraCellGrassData_ctor

// @f4 0x1400c58a0  shared/extradata/ExtraDataObjects.cpp:5807
namespace ns_ExtraKeywords_SaveGame {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];



// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor, InitialReserve and destructor.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSScrapArray<T> reserved for a number of items.  src: PC_PDB_2019 (BSScrapArray layout)
template <class T>
struct Unknown_ScrapArray {
    explicit Unknown_ScrapArray(uint32_t count)
    {
        allocator.pScrapHeap = nullptr;
        allocator.pBuffer = nullptr;
        allocator.uiAllocSize = 0;
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }
    ~Unknown_ScrapArray()
    {
        if (allocator.pBuffer) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.pBuffer); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};




// The buffer one form's save data is written to.  src: PC_PDB_2019 BGSSaveGameBuffer
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveVariableSizedValue(uint32_t auiValue);
    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);

    void SaveByte(uint8_t value)
    {
        uint32_t newPosition = iBufferPosition + 1;
        if (newPosition > iBufferSize) {
            ExpandBuffer(newPosition);
        }
        Buffer.pBuffer[iBufferPosition] = value;
        iBufferPosition = newPosition;
    }

    BGSSaveLoadBuffer Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;

protected:
    void ExpandBuffer(uint32_t auiSize);
};

// A pair.  src: PC_PDB_2019 BSTTuple
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// The keywords of a heap BSTArray.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_KeywordArray {
    BSTTuple<const BGSKeyword*, bool>* Data() const { return static_cast<BSTTuple<const BGSKeyword*, bool>*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// src: PC_PDB_2019 ExtraKeywords
class ExtraKeywords : public BSExtraData {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    Unknown_KeywordArray Overrides;
    mutable BSReadWriteLock KeywordLock;
};

// Saves the overridden keywords: their count and form ids, then the count and the value of each.
// src: PC_PDB_2019 0x1400c58a0
void ExtraKeywords::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(KeywordLock);
    Unknown_ScrapArray<const BGSKeyword*> overrideKeywords(Overrides.base.size);
    Unknown_ScrapArray<bool> overrideValues(Overrides.base.size);
    for (uint32_t i = 0; i < Overrides.base.size; ++i) {
        if (Overrides.Data()[i].first) {
            overrideKeywords.Add(Overrides.Data()[i].first);
            overrideValues.Add(Overrides.Data()[i].second);
        }
    }
    uint32_t keywordCount = overrideKeywords.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(keywordCount);
    for (uint32_t i = 0; i < keywordCount; ++i) {
        apSaveGameBuffer->SaveFormID(overrideKeywords.Data()[i], 0);
    }
    uint32_t valueCount = overrideValues.base.size;
    apSaveGameBuffer->SaveVariableSizedValue(valueCount);
    for (uint32_t i = 0; i < valueCount; ++i) {
        apSaveGameBuffer->SaveByte(overrideValues.Data()[i]);
    }
}
}   // namespace ns_ExtraKeywords_SaveGame

// @f4 0x1400c86e0  shared/extradata/ExtraDataObjects.cpp:7009
namespace ns_ExtraAnimGraphPreload_LoadAnimGraphs {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of its scope under one memory context.
class Unknown_ContextScope {
public:
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pAllocator(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString members)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;

    const char* pData;
};

// The in-place buffer of a fixed-length string.  src: PC_PDB_2019 FixedLengthMemoryManagementPol<char,260>
struct Unknown_Buffer {
    char Buffer[260];
};

// A string kept in a 260-character buffer.  src: PC_PDB_2019 BSStringT<char,260,FixedLengthMemoryManagementPol>
class Unknown_String : public Unknown_Buffer {
public:
    explicit Unknown_String(const char* apString) : pString(nullptr), sLen(0), sMaxLen(0) { BSStringT_char_260_FixedLengthMemoryManagementPol_Set(apString, 0); }
    ~Unknown_String()
    {
        if (pString) {
            pString = nullptr;
        }
    }

    // BSStringT<char,260,FixedLengthMemoryManagementPol>::Set  src: f4decomp_symbols.json
    bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* apString, uint64_t auiMaxLen);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// A fixed-size string.  src: PC_PDB_2019 BSStaticStringT<260>
template <int N>
class BSStaticStringT : public Unknown_String {
public:
    explicit BSStaticStringT(const char* apString) : Unknown_String(apString) {}
    explicit BSStaticStringT(const BSFixedString& aString) : Unknown_String(aString.QString()) {}
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1400c86e0 (callee parameter type)
template <class T>
class BSScrapArray {
public:
    BSScrapArray() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray()
    {
        if (allocator.data) {
            T* item = static_cast<T*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    template <class A0>
    void Add(A0 aP0)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(aP0);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->iHandle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->iHandle = other.iHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->iHandle = other.iHandle;
        return *this;
    }
};


// src: PC_PDB_2019 (CreateBackgroundSimpleManager parameter)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_MID = 3
};

// src: f4decomp_symbols.json (TESObjectREFR::GetHandle)
class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: f4decomp_symbols.json (Actor members)
class Actor : public TESObjectREFR {
public:
    SEX GetAnimationSex() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class PlayerCharacter : public Actor {
};

// The player.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;


// src: PC_PDB_2019 TESRace (pBehaviorGraph at 0x2e8)
class TESRace {
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pSpellData;
    uint64_t unk058;
    uint64_t pFormSkin;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pKeywordsA;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk0a8;
    uint64_t pProperties;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t Data_pOnCrippleExplosion;
    uint64_t Data_pOnCrippleGenericDebris;
    uint64_t Data_pOnCrippleImpactDataSet;
    uint64_t unk220;
    uint64_t Data_pDismemberExplosion;
    uint64_t Data_pDismemberGenericDebris;
    uint64_t Data_pDismemberImpactDataSet;
    uint64_t unk240;
    uint64_t Data_pExplosion;
    uint64_t Data_pExplosionGenericDebris;
    uint64_t Data_pExplosionImpactDataSet;
    uint64_t unk260;
    uint64_t Data_pSubsegmentExplosion;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    BGSBehaviorGraphModel pBehaviorGraph[2];

    const char* GetBehaviorGraphProject(SEX aeSex) const { return pBehaviorGraph[aeSex].GetModel(); }
};

// src: f4decomp_symbols.json (AnimationSystemUtils::GetPotentialFirstPersonProject)
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char* apProjectName, BSFixedString& arFirstPersonProject);
}

// The empty string.
extern const char str_empty[];



// src: PC_PDB_2019 SimpleAnimationGraphManagerHolder
class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
protected:
    bool CreateBackgroundSimpleManager(const BSScrapArray<BSStaticStringT<260> >& arFiles, IO_TASK_PRIORITY aePriority);

public:
    BSAnimationGraphManager* spAnimationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;
};

// src: PC_PDB_2019 ExtraAnimGraphPreload
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    bool LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture);

    uint64_t SubGraphHandleA_pBuffer;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t DefaultIdleManagerRootsA_pHead;
    uint64_t DefaultIdleManagerRootsA_ppTail;
    uint64_t DefaultIdleManagerRootsA_pCurr;
    uint64_t DefaultIdleManagerRootsA_pAvail;
    uint64_t DefaultIdleManagerRootsA_pCurrAddPos;
    uint64_t DefaultIdleManagerRootsA_pCurrHeadPos;
    uint64_t unk078;
    uint64_t WeaponIdleManagerRootsA_pHead;
    uint64_t WeaponIdleManagerRootsA_ppTail;
    uint64_t WeaponIdleManagerRootsA_pCurr;
    uint64_t WeaponIdleManagerRootsA_pAvail;
    uint64_t WeaponIdleManagerRootsA_pCurrAddPos;
    uint64_t WeaponIdleManagerRootsA_pCurrHeadPos;
    uint64_t unk0b0;
    uint64_t FurnitureIdleManagerRootsA_pHead;
    uint64_t FurnitureIdleManagerRootsA_ppTail;
    uint64_t FurnitureIdleManagerRootsA_pCurr;
    uint64_t FurnitureIdleManagerRootsA_pAvail;
    uint64_t FurnitureIdleManagerRootsA_pCurrAddPos;
    uint64_t FurnitureIdleManagerRootsA_pCurrHeadPos;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    BSPointerHandle<TESObjectREFR> hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    TESRace* pRace;
    BSPointerHandle<Actor> hActor;
    bool bTaskCompleted;
};

// Starts loading the race's behaviour graph for the actor's sex (and the first-person one for the player).
// src: PC_PDB_2019 0x1400c86e0
bool ExtraAnimGraphPreload::LoadAnimGraphs(Actor& arActor, TESObjectREFR* apFurniture)
{
    Unknown_ContextScope scope(0x73);
    BSScrapArray<BSStaticStringT<260> > projectToLoadA;
    projectToLoadA.InitialReserve(2);
    const char* pProjectName;
    if (pRace) {
        pProjectName = pRace->GetBehaviorGraphProject(arActor.GetAnimationSex());
        if (pProjectName && *pProjectName) {
            projectToLoadA.Add(pProjectName);
        }
    } else {
        pProjectName = str_empty;
    }
    if (&arActor == TESObjectREFR_pPlayerRefr) {
        BSFixedString firstPersonGraphName;
        AnimationSystemUtils::GetPotentialFirstPersonProject(pProjectName, firstPersonGraphName);
        projectToLoadA.Add<const BSFixedString&>(firstPersonGraphName);
    }
    hActor = arActor.GetActorHandle();
    if (apFurniture) {
        hFurniture = apFurniture->GetHandle();
    }
    return CreateBackgroundSimpleManager(projectToLoadA, IO_TASK_PRIORITY_MID);
}
}   // namespace ns_ExtraAnimGraphPreload_LoadAnimGraphs

// @f4 0x1400c8a50  shared/extradata/ExtraDataObjects.cpp:7120
namespace ns_ExtraAnimGraphPreload_ReloadWeaponGraph {
// Preloaded animation graphs: releases the weapon sub-graphs and requests them again for the actor's current weapons.

// The out-of-line constructor, destructor and first reservation of the array base (see BSTArray.h).
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : allocator(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* allocator;  // src: reasoned name
    void* data;
    uint32_t capacity;
};

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserveCount)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserveCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t reserveCount) : BSTArray<T, BSScrapArrayAllocator>(reserveCount) {}
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

// src: PC_PDB_2019 (class key)
struct BSIntrusiveRefCounted {
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The reference-count policy of BSTSmartPointer.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// src: PC_PDB_2019 (class key)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager::Release(pObject);
        }
    }

    T* pObject;
};


// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    // Slot 0, the deleting destructor; called with 1 to destroy and free.  src: reasoned name
    virtual void DeleteThis(uint32_t flags);
};

// src: PC_PDB_2019 (class name)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
};

// src: PC_PDB_2019 (class name)
struct SubgraphHandle {
    uint64_t ulHandle;
};

// src: PC_PDB_2019 (class name)
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

class TESRace;
class IKeywordFormBase;

// src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple;

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaHeapAlloc;

// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t PAGE_COUNT>
class BSTObjectArena {
public:
    uint64_t unk00;
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 (enum name)
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_3 = 3
};

// src: PC_PDB_2019 (class name)
class BGSAnimationSubGraphDataSingleton {
public:
    // src: PC_PDB_2019 (enum name)
    enum Role {
        ROLE_1 = 1
    };
};

typedef BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> IdleManagerRootArena;

namespace AnimationSystemUtils {
    // src: PC_PDB_2019 0x140803be0
    void ReleaseSubGraph(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA);
}

namespace MiddleHighUtil {
    // src: PC_PDB_2019 0x140e85020
    void AddActorWeaponsToTargetKeywords(const Actor& arActor, BSScrapArray<const IKeywordFormBase*>& arTargetA);
}

namespace BGSAnimationSystemUtils {
    // src: PC_PDB_2019 0x140f91c10
    bool RequestAnimationSubGraph(const Actor& arActorC, const TESRace& arRaceC, const BSAnimationGraphManager& arAnimationGraphManager,
                                  const BGSAnimationSubGraphDataSingleton::Role& areRole, const BSScrapArray<const IKeywordFormBase*>& arTargetA,
                                  const IO_TASK_PRIORITY& arePriorityC, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                                  BSTSmallArray<SubgraphIdentifier, 2>& arSubGraphIDA, IdleManagerRootArena* apIdleManagerRootsA);
}


// src: PC_PDB_2019 (class name)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    // src: modding community
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

// src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
public:
    uint64_t spAnimationGraphManager_pPtr;
    uint64_t spLoadingTask_m_pObject;
};

// src: PC_PDB_2019 (class name)
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder {
public:
    void ReloadWeaponGraph(Actor& arActor);

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> subgraphHandles;  // 30
    uint64_t DefaultIdleManagerRootsA_pHead;
    uint64_t DefaultIdleManagerRootsA_ppTail;
    uint64_t DefaultIdleManagerRootsA_pCurr;
    uint64_t DefaultIdleManagerRootsA_pAvail;
    uint64_t DefaultIdleManagerRootsA_pCurrAddPos;
    uint64_t DefaultIdleManagerRootsA_pCurrHeadPos;
    uint64_t unk78;
    IdleManagerRootArena idleManagerRoots;  // 80
    uint64_t FurnitureIdleManagerRootsA_pHead;
    uint64_t FurnitureIdleManagerRootsA_ppTail;
    uint64_t FurnitureIdleManagerRootsA_pCurr;
    uint64_t FurnitureIdleManagerRootsA_pAvail;
    uint64_t FurnitureIdleManagerRootsA_pCurrAddPos;
    uint64_t FurnitureIdleManagerRootsA_pCurrHeadPos;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    BSTSmallArray<SubgraphIdentifier, 2> subgraphIDs;  // 110
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    TESRace* race;  // 158
    uint32_t hActor_iBits;
    bool weaponGraphLoaded;  // 164
};

// src: PC_PDB_2019 0x1400c8a50
void ExtraAnimGraphPreload::ReloadWeaponGraph(Actor& arActor)
{
    if (weaponGraphLoaded) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spanimGraphMgr;
        if (GetAnimationGraphManagerImpl(spanimGraphMgr)) {
            AnimationSystemUtils::ReleaseSubGraph(spanimGraphMgr, subgraphHandles[2]);
            BSScrapArray<const IKeywordFormBase*> keywordBaseA(2);
            MiddleHighUtil::AddActorWeaponsToTargetKeywords(arActor, keywordBaseA);
            IO_TASK_PRIORITY priority = IO_TASK_PRIORITY_3;
            BGSAnimationSubGraphDataSingleton::Role role = BGSAnimationSubGraphDataSingleton::ROLE_1;
            BGSAnimationSystemUtils::RequestAnimationSubGraph(arActor, *race, *spanimGraphMgr.pObject, role, keywordBaseA, priority,
                                                              subgraphHandles[2], subgraphIDs, &idleManagerRoots);
        }
    }
}
}   // namespace ns_ExtraAnimGraphPreload_ReloadWeaponGraph

// @f4 0x1400c9ff0  shared/extradata/ExtraDataObjects.cpp:6487
namespace ns_ExtraDataObjects_lambda_41d616da_operator_call {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class BGSMaterialType {
public:
    char pad[0x50];
    BGSMaterialType* pParent;
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

extern const BSFixedString& BGSMaterialType_GetModelForBreakableFX(const BGSMaterialType* self);
extern unsigned BSFixedString_QLength(const BSFixedString* self);
extern void BSCRC32_GenerateCRC_uint64(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern BSFixedString& BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& aRhs);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern BSMagicShaderParticles* BSMagicShaderParticles_ctor(void* self);
extern void BSMagicShaderParticles_Load(BSMagicShaderParticles* self, const char* apSourceNIF, bool abForce);
void* AllocateDefaultAlignedBytes(unsigned __int64 size);

static inline void* AllocateValue(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

class BSTSmallArrayParticles : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase {
public:
    __forceinline BSTSmallArrayParticles()
    {
        capacity = 0x80000000;
        BSTArrayBase_ctor(this);
        {
            size = 0;
            BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > functor(this);
            if (BSTArrayBase_InitialReserve(this, functor, 5, 8))
                size = 5;
        }
    }
    BSMagicShaderParticles*& At(size_t offset)
    {
        char* buffer = (capacity & 0x80000000u) ? reinterpret_cast<char*>(local) : reinterpret_cast<char*>(heap);
        return *reinterpret_cast<BSMagicShaderParticles**>(buffer + offset);
    }
};

// Q14: null-preserving form of the walk's start; the plain copy stores the parameter register instead of the walk register
static __forceinline const BGSMaterialType* GetWalkStart(const BGSMaterialType* apMaterialType)
{
    if (!apMaterialType)
        return 0;
    return apMaterialType;
}

struct Entry {
    const BGSMaterialType* key;
    BSTSmallArrayParticles* value;
    Entry* next;
};
struct Kernel;
extern bool BSTScatterTableKernel_SetAt_ExtraDataObjects(Kernel* self, Entry* apTable, unsigned auiHashValue, const BGSMaterialType* const& aKey, BSTSmallArrayParticles* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSMagicShaderParticles(Kernel* self);

struct Kernel {
    unsigned flags, capacity, freeCount, lastFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    __forceinline Entry* Find(const BGSMaterialType* key)
    {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)key, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    __forceinline bool Lookup(const BGSMaterialType* key, BSTSmallArrayParticles*& out)
    {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            out = e->value;
        return hit;
    }
    __forceinline void SetAt(const BGSMaterialType* hashKey, const BGSMaterialType* const& key, BSTSmallArrayParticles* const& value)
    {
        unsigned hash;
        BSCRC32_GenerateCRC_uint64(hash, (unsigned __int64)hashKey, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_ExtraDataObjects(this, entries, hashValue, key, value, handler))
            BSTScatterTableBase_Rehash_BSMagicShaderParticles(this);
    }
};

extern Kernel BreakableFXManager_LoadedBreakableFXMap_at_8;

struct lambda_41d616da5f1e99a5fc907ff0b36b7749 {
    int operator()(const BGSMaterialType* apForm) const;
};

// src: PC_PDB_2019 0x1400c9ff0
int lambda_41d616da5f1e99a5fc907ff0b36b7749::operator()(const BGSMaterialType* apForm) const
{
    BSTSmallArrayParticles* pnewMaterialTypeFXA = 0;
    const BGSMaterialType* pmaterialType = apForm;
    BSFixedString breakableFXFilePath(BGSMaterialType_GetModelForBreakableFX(apForm));
    BSTSmallArrayParticles* pparentMaterialTypeFXA;
    if (BSFixedString_QLength(&breakableFXFilePath) && !BreakableFXManager_LoadedBreakableFXMap_at_8.Find(apForm)) {
        void* mem = AllocateValue(0x38);
        pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
        pparentMaterialTypeFXA = pnewMaterialTypeFXA;
        BreakableFXManager_LoadedBreakableFXMap_at_8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
    } else {
        const BGSMaterialType* pcurrentMaterial = GetWalkStart(apForm);
        const BGSMaterialType* pparentMaterial = pcurrentMaterial;
        while (pcurrentMaterial && !BSFixedString_QLength(&BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial))) {
            pcurrentMaterial = pcurrentMaterial->pParent;
            pparentMaterial = pcurrentMaterial;
        }
        if (pcurrentMaterial && BSFixedString_QLength(&BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial))) {
            BSFixedString_operator_assign(&breakableFXFilePath, BGSMaterialType_GetModelForBreakableFX(pcurrentMaterial));
            if (!BreakableFXManager_LoadedBreakableFXMap_at_8.Lookup(pcurrentMaterial, pparentMaterialTypeFXA)) {
                void* mem = AllocateDefaultAlignedBytes(0x38);
                pnewMaterialTypeFXA = mem ? new (mem) BSTSmallArrayParticles() : 0;
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
                BreakableFXManager_LoadedBreakableFXMap_at_8.SetAt(pcurrentMaterial, pparentMaterial, pparentMaterialTypeFXA);
                pparentMaterialTypeFXA = pnewMaterialTypeFXA;
            }
            BreakableFXManager_LoadedBreakableFXMap_at_8.SetAt(apForm, pmaterialType, pparentMaterialTypeFXA);
        }
    }
    if (pnewMaterialTypeFXA) {
        size_t offset = 0;
        for (unsigned i = 0; i < 5; ++i, offset += sizeof(void*)) {
            void* mem = AllocateValue(0x20);
            pnewMaterialTypeFXA->At(offset) = mem ? BSMagicShaderParticles_ctor(mem) : 0;
            const char* path = BSFixedString_QString(&breakableFXFilePath);
            BSMagicShaderParticles_Load(pnewMaterialTypeFXA->At(offset), path, false);
        }
    }
    return 1;
}
}   // namespace ns_ExtraDataObjects_lambda_41d616da_operator_call

// @f4 0x1400d3dc0
namespace ns_ExtraLinkedRef_dtor {
// addr: 0x1400d3dc0
// src: RTTI


extern void* BSExtraData_vftable[];
void BSTArrayBase_dtor(BSTArrayBase* base);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    union
    {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class LocalBSTArray : public Allocator, public BSTArrayBase
{
public:
    ~LocalBSTArray()
    {
        void* buffer = this->bLocal ? this->Local : this->pHeap;
        if (buffer)
        {
            uint32_t count = this->size;
            T* items = (T*)buffer;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public LocalBSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

struct BSExtraData
{
    void* vftable;
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;

    ~BSExtraData()
    {
        vftable = BSExtraData_vftable;
    }
};

struct LinkedRef
{
    void* pKeyword;
    void* pRef;
};

struct ExtraLinkedRef : BSExtraData
{
    BSTSmallArray<LinkedRef, 1> LinkedRefsA;
    bool bTransientRefs;
};

void ExtraLinkedRef_dtor(ExtraLinkedRef* self)
{
    self->~ExtraLinkedRef();
}
}   // namespace ns_ExtraLinkedRef_dtor

// @f4 0x1400d6aa0
namespace ns_ExtraLinkedRefChildren_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1400d6aa0
// Shared/ExtraData/ExtraDataObjects.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? acLocal : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};


// src: modding community (CommonLibF4 field names)
class BSExtraData
{
public:
    virtual ~BSExtraData() {}

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cType;
};

class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        unsigned int hChild;     // ObjectRefHandle
        BGSKeyword* pKeyword;
    };

    virtual ~ExtraLinkedRefChildren() {}

    BSTSmallArray<LinkedRefChild, 1> LinkedChildrenA;
};

// ExtraLinkedRefChildren::`scalar deleting destructor'
void* ExtraLinkedRefChildren_scalar_deleting_dtor(ExtraLinkedRefChildren* p, unsigned int uiFlags)
{
    p->ExtraLinkedRefChildren::~ExtraLinkedRefChildren();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_ExtraLinkedRefChildren_scalar_deleting_dtor
