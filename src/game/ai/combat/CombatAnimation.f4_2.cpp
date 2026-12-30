// Functions of game/ai/combat/CombatAnimation in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ClipGeneratorData.h"
#include "types/BoundAnimationData.h"
#include "TESObjectREFR.h"
#include "types/BGSAction.h"
#include "types/ActionInput.h"
#include "types/ActionOutput.h"
#include "types/BGSActionData.h"
#include "types/TESActionData.h"
#include "types/ScrapHeap.h"

// @f4 0x140ffa4a0  game/ai/combat/CombatAnimation.cpp:435
namespace ns_CombatAnimation_CalculateEventTime {
namespace BSStringPool {
struct Entry;
}


namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;
    BSFixedString clipName;
    BSFixedString bindingName;
    float playbackSpeed;
    float weight;
    float duration;
    float localTime;
    bool looping;
};
}




template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        explicit Iterator(T* endItem) : item(endItem), page(nullptr) {}

        Iterator(Page* currentPage, T* currentItem)
        {
            page = currentPage;
            item = currentPage ? currentItem : nullptr;
        }

        T* item;
        Page* page;

        const T& operator*() const { return *item; }
        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }

        Iterator& operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page)
                    item = page->items;
            }
            return *this;
        }
    };

    BSTObjectArena()
        : head(nullptr), tailLink(&head), tail(nullptr), spare(nullptr),
          writeCursor(nullptr), readCursor(nullptr), size(0)
    {}

    ~BSTObjectArena();

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head, readCursor);
    }

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next)
            item = tail->next->items;
        return Iterator(item);
    }

private:
    Page* head;
    Page** tailLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    unsigned size;
};

typedef BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> AnimationArena;

// src: PC_PDB_2019 query declaration, reasoned reference count layout
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    bool QueryAnimations(float time, AnimationArena& arena, int graphIndex) const;

    long refCount;
};

// src: PC_PDB_2019 smart pointer and reference-counting policy names
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> AnimationGraphManagerPtr;

// src: RTTI base order, PC_PDB_2019 animation graph interface, reasoned virtual slot names
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void SetAnimationGraphManagerImpl(const AnimationGraphManagerPtr& manager);
    virtual bool CreateAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager);
    virtual bool GetAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager) const;

    bool GetAnimationGraphManager(AnimationGraphManagerPtr& manager) const
    {
        return GetAnimationGraphManagerImpl(manager);
    }
};

class TESFile;


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}


class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {};


// src: PC_PDB_2019 lookup declarations, reasoned clip data fields
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : generatorData(nullptr), boundData(nullptr) {}
        bool GetEventTime(const BSFixedString& event, float& eventTime) const;

    private:
        const ClipGeneratorData* generatorData;
        const BoundAnimationData* boundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& subgraph, const BSFixedString& clipName,
                            AnimationClipData& clipData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern const float real_7f7fffff;

class CombatAnimation {
public:
    static float CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent);
};

// src: PC_PDB_2019 0x140ffa4a0
float CombatAnimation::CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent)
{
    float eventTime = real_7f7fffff;
    AnimationGraphManagerPtr spmanager;
    AnimationArena animationArena;

    if (arActor.GetAnimationGraphManager(spmanager) &&
        spmanager->QueryAnimations(0.0f, animationArena, -1)) {
        for (AnimationArena::Iterator it = animationArena.begin(), end = animationArena.end();
             it != end; ++it) {
            const AnimationGraphData::WeightedClipData& clip = *it;
            const AnimationClipDataSingleton* singleton = BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (singleton->GetClipInformation(clip.subgraph, clip.clipName, clipData)) {
                float feventTime = 0.0f;
                if (clipData.GetEventTime(arEvent, feventTime) && feventTime > clip.localTime) {
                    float time = (feventTime - clip.localTime) / clip.playbackSpeed;
                    if (time <= eventTime)
                        eventTime = time;
                }
            }
        }
    }
    return eventTime;
}
}   // namespace ns_CombatAnimation_CalculateEventTime

// @f4 0x140ffa6b0  game/ai/combat/CombatAnimation.cpp:191
namespace ns_CombatAnimation_LoadClipData {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESIdleForm;





namespace AnimationSystemUtils {

// One animation clip an event plays.  src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData
struct UtilsClipData {
    UtilsClipData();
    ~UtilsClipData();

    // src: PC_PDB_2019 0x1407ff850 (AnimationSystemUtils::UtilsClipData::operator=, folded with the copy constructor)
    UtilsClipData& AnimationSystemUtils_UtilsClipData_ctor(const UtilsClipData& arCopy);

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};

// src: f4decomp_symbols.json
bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arClipData);

}

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray<AnimationSystemUtils::UtilsClipData>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_ClipArray {
    void Add(const AnimationSystemUtils::UtilsClipData& aValue)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(AnimationSystemUtils::UtilsClipData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            AnimationSystemUtils::UtilsClipData* slot = static_cast<AnimationSystemUtils::UtilsClipData*>(allocator.data) + index;
            if (slot) {
                slot->AnimationSystemUtils_UtilsClipData_ctor(aValue);
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// An attack or move animation combat plays.  src: PC_PDB_2019 CombatAnimation
class CombatAnimation {
public:
    enum STATE {
        STATE_NONE = 0,
        STATE_LOADED = 1,
        STATE_FAILED = 2
    };

    // Looks up the clips of the action's animation event once; false when that failed.
    // src: PC_PDB_2019 0x140ffa6b0
    bool LoadClipData();

    TESActionData ActionData;
    Unknown_ClipArray ClipData;
    STATE eState;
};

bool CombatAnimation::LoadClipData()
{
    if (eState == STATE_NONE) {
        AnimationSystemUtils::UtilsClipData utilClipData;
        const TESObjectREFR& ref = *ActionData.spRef;
        eState = AnimationSystemUtils::GetClipInfoFromEvent(ref, ActionData.AnimEvent, utilClipData) ? STATE_LOADED : STATE_FAILED;
        if (eState == STATE_LOADED) {
            ClipData.Add(utilClipData);
        }
    }
    return eState != STATE_FAILED;
}
}   // namespace ns_CombatAnimation_LoadClipData

// @f4 0x140ffad90  game/ai/combat/CombatAnimation.cpp:375
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatAnimation_FindAnimation_lambda_0dd91ace {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its assignment)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    void* pData;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    // Destroys the items and empties the array, keeping its block.
    void Clear()
    {
        if (Allocator::QBuffer())
        {
            DestroyItems();
            size = 0;
        }
    }

    void DestroyItems()
    {
        const uint32_t uiCount = size;
        T* pItem = static_cast<T*>(Allocator::QBuffer());
        for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
            pItem->~T();
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 (AnimationSystemUtils::UtilsClipData, 32 bytes)
    struct UtilsClipData
    {
        ~UtilsClipData();

        char cData[0x20];
    };
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PC_PDB_2019 (TESIdleForm: its animation event name at 0x50)
class TESIdleForm
{
public:
    char cData00[0x50];
    BSFixedString AnimEventName;   // 0x50
};

// src: PC_PDB_2019 (BGSActionData)
class BGSActionData
{
public:
    char cData00[0x28];
    BSFixedString strAnimEvent;   // 0x28: the animation event the action plays
    char cData30[0x30];
};

// src: PC_PDB_2019 (TESActionData, 96 bytes)
class TESActionData : public BGSActionData
{
};

// src: PC_PDB_2019 (TESIdleManager::CollectIdles)
class TESIdleManager
{
public:
    bool CollectIdles(BGSActionData& arAction, BSScrapArray<const TESIdleForm*>& arIdles);
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;   // TESIdleManager::pinstanceS

// src: PC_PDB_2019 (CombatAnimation, 136 bytes)
class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE = 0,
    };

    template <class F>
    bool FindAnimation(const F& arFunctor);

    bool LoadClipData();

    TESActionData ActionData;                                     // 0x00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // 0x60
    STATE eState;                                                 // 0x80
};

// The lambda CombatAnimation::FindAnimation is used with: tries one idle and reports whether its clip data loads.
class lambda_0dd91ace56884174836ae4572f3998c9
{
public:
    bool operator()(CombatAnimation& arAnimation, const TESIdleForm* apIdle) const
    {
        arAnimation.ActionData.strAnimEvent = apIdle->AnimEventName;
        arAnimation.ClipData.Clear();
        arAnimation.eState = CombatAnimation::STATE_NONE;
        return arAnimation.LoadClipData();
    }
};

// Collects the action's idles, shuffles them and tries them in that order until the functor accepts one.
// src: PC_PDB_2019 0x140ffad90
template <class F>
bool CombatAnimation::FindAnimation(const F& arFunctor)
{
    bool bFound = false;
    BSScrapArray<const TESIdleForm*> idleArray;
    if (BSTSingletonSDMBase_pinstanceS_TESIdleManager->CollectIdles(ActionData, idleArray))
    {
        if (idleArray.QSize() > 1)
        {
            for (uint32_t i = idleArray.QSize() - 1; i > 0; --i)
            {
                const uint32_t j = BSRandom::UnsignedInt(i + 1);
                const TESIdleForm*& rpFirst = idleArray[i];
                const TESIdleForm*& rpSecond = idleArray[j];
                const TESIdleForm* pIdle = rpFirst;
                rpFirst = rpSecond;
                rpSecond = pIdle;
            }
        }
        for (uint32_t i = 0; i < idleArray.QSize() && !bFound; ++i)
            bFound = arFunctor(*this, idleArray[i]);
    }
    return bFound;
}

template bool CombatAnimation::FindAnimation<lambda_0dd91ace56884174836ae4572f3998c9>(const lambda_0dd91ace56884174836ae4572f3998c9& arFunctor);
}   // namespace ns_CombatAnimation_FindAnimation_lambda_0dd91ace
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
