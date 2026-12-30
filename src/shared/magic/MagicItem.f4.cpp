// Functions of shared/magic/MagicItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "shared/EffectSetting.h"
#include "MemoryManager.h"
#include "shared/QueuedFile.h"
#include "NiPointer.h"
#include "types/BGSKeywordForm.h"
#include "types/NiNode.h"
#include "types/EffectItem.h"

// @f4 0x140077740  shared/magic/MagicItem.cpp:106
namespace ns_MagicItem_dtor {
// Destroys a magic item: removes its effects, releases its preloaded file and frees its effect list.

// src: PC_PDB_2019 (class name)
class QueuedFile {
public:
    virtual void DeleteThis(uint32_t flags);

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis(1);
        }
    }

    uint32_t unk08;
    uint16_t unk0C;
    uint8_t unk0E;
    uint8_t cPriority;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    long refCount;
    uint32_t eState;
};

// src: PC_PDB_2019 (class name)
struct BSTSmartPointerGamebryoRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRefCount(); }
    template <class T>
    static void Release(T* object) { object->DecRefCount(); }
};

// src: PC_PDB_2019 (class name)
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object) {
            RefManager::Release(object);
        }
    }

    T* pObject;
};

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    void* pString;
};

// src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};


// src: PC_PDB_2019 (class name)
class TESObject : public TESForm {
};

// src: PC_PDB_2019 (class name)
class TESBoundObject : public TESObject {
public:
    // src: PC_PDB_2019 0x140324400
    virtual ~TESBoundObject();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};

// src: PC_PDB_2019 (class name)
class TESFullName : public BaseFormComponent {
public:
    BSFixedStringCS sFullName;  // src: reasoned name
};




// src: PC_PDB_2019 (layout)
class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    // src: PC_PDB_2019 0x140077740
    virtual ~MagicItem();

    // src: PC_PDB_2019 0x140078cf0
    void RemoveAllEffects();

    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;                 // 98
    int32_t iHostileCount;                                                      // B0
    EffectSetting* pAVEffectSetting;                                            // B8
    uint32_t uiPreloadCount;                                                    // C0
    BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedItem;  // C8
};

// src: PC_PDB_2019 0x140077740
MagicItem::~MagicItem()
{
    RemoveAllEffects();
}
}   // namespace ns_MagicItem_dtor

// @f4 0x140077e20  shared/magic/MagicItem.cpp:398
namespace ns_MagicItem_LoadEffectItemList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, unsigned __int64, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

enum CHUNK_ID { CHUNK_CTDA = 0x41445443, CHUNK_EFID = 0x44494645 };

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *apData, unsigned int auiMaxSize);
  bool NextChunk();
};

class TESForm {
public:
  virtual ~TESForm();
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile);
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};

class EffectItem {
public:
  void *operator new(unsigned __int64 aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
  }
  void operator delete(void *apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMem, false);
  }
  EffectItem(EffectSetting *apEffectSetting, float afMagnitude, int aiArea,
             int aiDuration);
  ~EffectItem();
  bool Load(TESFile *apFile, const char *apSpellName);
  bool IsHostile();

  char data[0x28];
};

extern EffectItem *plasteffect;

class MagicItem {
public:
  char boundObject[0xb0];
  int iHostileCount;
  void AddEffect(EffectItem *apEffect);
  void LoadEffectItemList(TESFile *apFile, const char *apSpellName);
};

// src: PC_PDB_2019 0x140077e20
void MagicItem::LoadEffectItemList(TESFile *apFile, const char *apSpellName) {
  switch (apFile->GetTESChunk()) {
  case CHUNK_EFID: {
    unsigned int ieffectID;
    apFile->GetChunkData(&ieffectID, 4);
    TESForm::AddCompileIndex(ieffectID, apFile);
    EffectSetting *pEffectSetting =
        dynamic_cast<EffectSetting *>(TESForm::GetFormByNumericID(ieffectID));
    if (pEffectSetting) {
      EffectItem *pEffect = new EffectItem(pEffectSetting, 0.0f, 0, 0);
      apFile->NextChunk();
      if (pEffect->Load(apFile, apSpellName)) {
        AddEffect(pEffect);
      } else {
        delete pEffect;
        pEffect = 0;
      }
      plasteffect = pEffect;
    }
    break;
  }
  case CHUNK_CTDA:
    if (plasteffect) {
      plasteffect->Load(apFile, apSpellName);
      if (plasteffect->IsHostile())
        ++iHostileCount;
    }
    break;
  }
}
}   // namespace ns_MagicItem_LoadEffectItemList

// @f4 0x140078740  shared/magic/MagicItem.cpp:618
namespace ns_MagicItem_RemoveEffect {
class Effect
{
public:
    bool EffectItem_IsHostile() const;
};

class EffectItem : public Effect
{
};


namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiRemaining = size - auiIndex - auiCount;
        uint32_t uiMove = (uiRemaining < auiCount) ? uiRemaining : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FindFunctorRoot
{
public:
    virtual ~FindFunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem);
    virtual bool Matches(T aItem) = 0;

    struct Result
    {
        uint32_t uiFoundIndex;
        uint32_t uiUnused;
    };
    FindFunctorRoot() : kResult() {}
    Result kResult;
};

template <class T>
class FindFunctorBase : public FindFunctorRoot<T>
{
public:
    FindFunctorBase() : uiCurrentIndex(0) { this->kResult.uiFoundIndex = 0xFFFFFFFF; }
    virtual ~FindFunctorBase() {}

    uint32_t uiCurrentIndex;
};

class FindEqualsFunctor : public FindFunctorBase<EffectItem*>
{
public:
    FindEqualsFunctor(EffectItem* apTarget) : pTarget(apTarget) {}
    virtual ~FindEqualsFunctor() {}
    virtual bool Matches(EffectItem* apItem);

    EffectItem* pTarget;
};

class MagicItem
{
public:
    void RemoveEffect(EffectItem* apEffect);

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
    int iHostileCount;
    EffectSetting* pAVEffectSetting;
};

// src: PC_PDB_2019 0x140078740
void MagicItem::RemoveEffect(EffectItem* apEffect)
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    uint32_t uiIndex = findItem.kResult.uiFoundIndex;
    if (uiIndex < listOfEffects.size)
    {
        BSTArray<EffectItem*>& rList = listOfEffects;
        rList.RemoveFast(uiIndex);
        if (apEffect->EffectItem_IsHostile())
            --iHostileCount;
    }
    pAVEffectSetting = 0;
}
}   // namespace ns_MagicItem_RemoveEffect

// @f4 0x140079080  shared/magic/MagicItem.cpp:873
namespace ns_MagicItem_GetCostliestEffect {
class EffectItem;
namespace MagicSystem { enum Delivery { DELIVERY_SELF = 0 }; }

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class GetCostliestEffectFunctor : public FunctorRoot<EffectItem*>
{
public:
    GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly)
        : pCostliest(0), iHighestCost(-1), eDelivery(aeDelivery), bAreaOnly(abAreaOnly) {}
    virtual ~GetCostliestEffectFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);

    EffectItem* pCostliest;
    int32_t iHighestCost;
    MagicSystem::Delivery eDelivery;
    bool bAreaOnly;
};

class MagicItem
{
public:
    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079080
EffectItem* MagicItem::GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const
{
    GetCostliestEffectFunctor findHighestCost(aeDelivery, abAreaOnly);
    listOfEffects.ForEach(findHighestCost);
    return findHighestCost.pCostliest;
}
}   // namespace ns_MagicItem_GetCostliestEffect

// @f4 0x1400791e0  shared/magic/MagicItem.cpp:968
namespace ns_MagicItem_GetLongestDuration {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LongestDurationFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LongestDurationFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLongestDuration() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x1400791e0
int MagicItem::GetLongestDuration() const
{
    LongestDurationFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace ns_MagicItem_GetLongestDuration

// @f4 0x140079270  shared/magic/MagicItem.cpp:996
namespace ns_MagicItem_GetLargestArea {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FunctorRoot
{
public:
    virtual ~FunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem) = 0;

    struct Result
    {
        int32_t iValue;
        uint32_t uiUnused;
    };
    FunctorRoot() : kResult() {}
    Result kResult;
};

class LargestAreaFunctor : public FunctorRoot<EffectItem*>
{
public:
    virtual ~LargestAreaFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apItem);
};

class MagicItem
{
public:
    int GetLargestArea() const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079270
int MagicItem::GetLargestArea() const
{
    LargestAreaFunctor functor;
    listOfEffects.ForEach(functor);
    return functor.kResult.iValue;
}
}   // namespace ns_MagicItem_GetLargestArea

// @f4 0x140079300  shared/magic/MagicItem.cpp:884
namespace ns_MagicItem_GetEffectItemIndex {
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::FER_CONTINUE)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }
};

template <class T>
class FindFunctorRoot
{
public:
    virtual ~FindFunctorRoot() {}
    virtual BSContainer::ForEachResult operator()(T aItem);
    virtual bool Matches(T aItem) = 0;

    struct Result
    {
        uint32_t uiFoundIndex;
        uint32_t uiUnused;
    };
    FindFunctorRoot() : kResult() {}
    Result kResult;
};

template <class T>
class FindFunctorBase : public FindFunctorRoot<T>
{
public:
    FindFunctorBase() : uiCurrentIndex(0) { this->kResult.uiFoundIndex = 0xFFFFFFFF; }
    virtual ~FindFunctorBase() {}

    uint32_t uiCurrentIndex;
};

class FindEqualsFunctor : public FindFunctorBase<EffectItem*>
{
public:
    FindEqualsFunctor(EffectItem* apTarget) : pTarget(apTarget) {}
    virtual ~FindEqualsFunctor() {}
    virtual bool Matches(EffectItem* apItem);

    EffectItem* pTarget;
};

class MagicItem
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;

    uint8_t pad00[0x98];
    BSTArray<EffectItem*> listOfEffects;
};

// src: PC_PDB_2019 0x140079300
unsigned int MagicItem::GetEffectItemIndex(EffectItem* apEffect) const
{
    FindEqualsFunctor findItem(apEffect);
    listOfEffects.ForEach(findItem);
    return findItem.kResult.uiFoundIndex;
}
}   // namespace ns_MagicItem_GetEffectItemIndex

// @f4 0x14007a0e0  shared/animation/AnimationSystemFileLoadUtils.h:63
namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_ctor {
enum IO_TASK_PRIORITY
{
};


namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class Traits>
    class EntryDB;
}

namespace BSModelDB
{
    struct DBTraits;
}

// src: PC_PDB_2019 (BSQueuedResourceCollectionBase, reduced)
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    virtual ~BSQueuedResourceCollectionBase();

    char unk68[0x88 - 0x68];
};

// src: PC_PDB_2019 (BSTSmallArray allocator: inline storage for N handles, the top bit marks it local)
template <class T, unsigned int N>
struct BSTSmallArrayHeapAllocator
{
    BSTSmallArrayHeapAllocator() : uiCapacityAndLocal(0x80000000) {}

    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[N * sizeof(T)];
    };
};

// BSTArrayBase::BSTArrayBase (out of line; the shared header declares no constructor)
void BSTArrayBase_ctor(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSTSmallArray<T,N>: inline storage for N elements, then the element count)
template <class T, unsigned int N>
struct BSTSmallArray : BSTSmallArrayHeapAllocator<T, N>
{
    BSTSmallArray() { BSTArrayBase_ctor(&Base); }

    BSTArrayBase Base;
};

// src: PC_PDB_2019 (BSQueuedResourceCollection<T,N>, reduced)
template <class DB, unsigned int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
public:
    struct Handle
    {
        void* pEntry;
        void* pData;
        unsigned int uiID;
    };

    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : BSQueuedResourceCollectionBase(aePriority, apParent, true)
    {
    }
    virtual ~BSQueuedResourceCollection();

    BSTSmallArray<Handle, N> Handles;  // 88
};

// src: PC_PDB_2019 (TESModelDB::TESQueuedHandles)
class TESModelDB
{
public:
    class TESQueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
            : BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>(aePriority, apParent), iIndex(-1)
        {
        }
        virtual ~TESQueuedHandles();

        int iIndex;  // c8
    };
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::TESModelAndAnimationHandles)
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    public:
        typedef void function(void* apArg);

        TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
        virtual ~TESModelAndAnimationHandles();

        void* pArg;           // d0
        function* pCallback;  // d8
    };

    // src: PC_PDB_2019 0x14007a0e0
    TESModelAndAnimationHandles::TESModelAndAnimationHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
        : TESModelDB::TESQueuedHandles(aePriority, apParent), pArg(0), pCallback(0)
    {
    }
}
}   // namespace ns_AnimationSystemUtils_TESModelAndAnimationHandles_ctor

// @f4 0x14007afa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSModelDB_48 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSModelDB::DBTraits> {
public:
    uint8_t unk00[0x88700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x14007afa0
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSModelDB_48

// @f4 0x14007b0c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSModelDB_2 {
namespace BSModelDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_NiNode(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x88700];
    struct {
        ReleaseQueue Buckets[512];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 511;
            BSResource_EntryQueue_Push_NiNode(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSModelDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 511);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>::HandleEntry ModelHandleEntry;

template <>
// src: PC_PDB_2019 0x14007b0c0
void BSTArray<ModelHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ModelHandleEntry* items = static_cast<ModelHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    ModelHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~ModelHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSModelDB_2
