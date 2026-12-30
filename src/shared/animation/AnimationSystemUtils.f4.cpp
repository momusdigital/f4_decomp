// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESObjectREFR.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/BSStaticStringT.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/SubgraphIdentifier.h"
#include "BSTEventSink.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/AnimationSpeedContour.h"
#include "shared/BSStringT.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ClipGeneratorData.h"
#include "types/BoundAnimationData.h"
#include "types/BGSBehaviorRootData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSBehaviorGraphModel.h"

// @f4 0x1407ff8f0  shared/animation/AnimationSystemUtils.cpp:224
namespace ns_AnimationSystemUtils_WillEventChangeState {


struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace AnimationSystemUtils
{
    template<class Visitor> struct VisithkbGraphFunctor
    {
        Visitor& visitor;
    };
}

namespace AnimationSystemUtils
{
    struct WillEventChangeStateFunctor
    {
        WillEventChangeStateFunctor(const BSFixedString& name, bool& result) : eventName(name), changesState(result)
        {
            changesState = false;
        }
        const BSFixedString& eventName;
        bool& changesState;
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    // VisitActiveGraph instantiated with the Havok graph visitor adapter.
    void VisitActiveGraph(const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::WillEventChangeStateFunctor>& visitor) const;
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

class TESFileArray;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 0x1407ff8f0
    bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& arEventName)
    {
        bool changesState = false;
        IAnimationGraphManagerHolder::ManagerPtr spmanager;
        if (ref.GetAnimationGraphManager(spmanager)) {
            WillEventChangeStateFunctor willEventChangeFunc(arEventName, changesState);
            VisithkbGraphFunctor<WillEventChangeStateFunctor> myhkbVisitor = { willEventChangeFunc };
            spmanager->VisitActiveGraph(myhkbVisitor);
        }
        return changesState;
    }
}
}   // namespace ns_AnimationSystemUtils_WillEventChangeState

// @f4 0x1407ff980  shared/animation/AnimationSystemUtils.cpp:241
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AnimationSystemUtils_GetClipInfoFromEvent {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}
// AnimationSystemUtils::GetClipInfoFromEvent: the clip that plays an animation event on a reference, if the event
// would change the reference's animation state. Bases and the string handle are the shared headers; the animation
// singletons, the behavior root record, the scrap array body and its iterator are declared here (not in include/ yet).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS




// A scrap-heap array: the allocator's block, then the element count (BSTArray<T, BSScrapArrayAllocator>).
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}

    void Reserve(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }

    void Destroy(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    void Clear()
    {
        if (this->data)
        {
            Destroy(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    ~BSScrapArray()
    {
        Clear();
    }

    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty() ? 0 : static_cast<T*>(this->data) + size); }
    template <class Fn>
    void ForEach(const Fn& aFunc)
    {
        for (iterator it = begin(), last = end(); it != last; ++it)
        {
            if (aFunc(*it) != BSContainer::kContinue)
                break;
        }
    }
};

// The lookup of the clip generator (behavior graph) an event of a subgraph plays on.
namespace AnimationEventLookupSingleton
{
    bool GetClipGeneratorForEvent(const BSFixedString& arEventName, const BSFixedString& arSubGraphName, BSFixedString& arClipGeneratorName);
}

class AnimationClipDataSingleton
{
public:
    // A found clip: its generator data and its bound animation data (16 bytes).
    class AnimationClipData
    {
    public:
        AnimationClipData() : pClipData(0), pAnimData(0) {}
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arSubgraph, const BSFixedString& arClipGeneratorName, AnimationClipData& arClipData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;   // AnimationClipDataSingleton::pinstanceS
namespace AnimationSystemUtils
{
    // The clip data handed back to the caller (32 bytes).
    struct UtilsClipData
    {
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
        float fPlaybackSpeed;
        float fMotionWeight;
        float fCurrentTime;
    };

    bool WillEventChangeState(const TESObjectREFR& arObjectToCheck, const BSFixedString& arEventName);

    // The reference's own virtual slots this function reaches. The shared TESObjectREFR carries no slot list yet; in the
    // reference's table GetBehaviorRootData is slot 151 (the slots before it are named where the symbol map knows them).
    class TESObjectREFRSlotList : public TESObjectREFR
    {
    public:
        virtual void unresolved_vfunc_74();   // TESObjectREFR::Predestroy
        virtual void unresolved_vfunc_75();
        virtual void unresolved_vfunc_76();   // TESObjectREFR::GetEditorLocation
        virtual void unresolved_vfunc_77();   // TESObjectREFR::GetEditorLocation
        virtual void unresolved_vfunc_78();
        virtual void unresolved_vfunc_79();
        virtual void unresolved_vfunc_80();   // TESObjectREFR::Update3DPosition
        virtual void unresolved_vfunc_81();   // TESObjectREFR::UpdateSoundCallBack
        virtual void unresolved_vfunc_82();
        virtual void unresolved_vfunc_83();
        virtual void unresolved_vfunc_84();
        virtual void unresolved_vfunc_85();
        virtual void unresolved_vfunc_86();
        virtual void unresolved_vfunc_87();
        virtual void unresolved_vfunc_88();
        virtual void unresolved_vfunc_89();
        virtual void unresolved_vfunc_90();
        virtual void unresolved_vfunc_91();
        virtual void unresolved_vfunc_92();
        virtual void unresolved_vfunc_93();
        virtual void unresolved_vfunc_94();   // TESObjectREFR::UpdateInDialogue
        virtual void unresolved_vfunc_95();
        virtual void unresolved_vfunc_96();
        virtual void unresolved_vfunc_97();   // TESObjectREFR::StopCurrentDialogue
        virtual void unresolved_vfunc_98();   // TESObjectREFR::FadeCurrentDialogue
        virtual void unresolved_vfunc_99();
        virtual void unresolved_vfunc_100();
        virtual void unresolved_vfunc_101();  // TESObjectREFR::SetActorCause
        virtual void unresolved_vfunc_102();
        virtual void unresolved_vfunc_103();
        virtual void unresolved_vfunc_104();  // TESObjectREFR::GetActorHeightOrRefBound
        virtual void unresolved_vfunc_105();
        virtual void unresolved_vfunc_106();
        virtual void unresolved_vfunc_107();  // TESObjectREFR::SetStartingPosition
        virtual void unresolved_vfunc_108();  // TESObjectREFR::UpdateRefLight
        virtual void unresolved_vfunc_109();  // TESObjectREFR::RemoveItem
        virtual void unresolved_vfunc_110();
        virtual void unresolved_vfunc_111();
        virtual void unresolved_vfunc_112();
        virtual void unresolved_vfunc_113();
        virtual void unresolved_vfunc_114();
        virtual void unresolved_vfunc_115();  // TESObjectREFR::SendContainerChangedEvent
        virtual void unresolved_vfunc_116();
        virtual void unresolved_vfunc_117();  // TESObjectREFR::RemoveAllObjectsWorn
        virtual void unresolved_vfunc_118();  // TESObjectREFR::PostRemoveWornObject
        virtual void unresolved_vfunc_119();
        virtual void unresolved_vfunc_120();
        virtual void unresolved_vfunc_121();
        virtual void unresolved_vfunc_122();  // TESObjectREFR::AddObjecttoContainer
        virtual void unresolved_vfunc_123();  // TESObjectREFR::GetLookingAtLocation
        virtual void unresolved_vfunc_124();  // TESObjectREFR::GetMagicCaster
        virtual void unresolved_vfunc_125();  // TESObjectREFR::GetMagicTarget
        virtual void unresolved_vfunc_126();
        virtual void unresolved_vfunc_127();
        virtual void unresolved_vfunc_128();
        virtual void unresolved_vfunc_129();
        virtual void unresolved_vfunc_130();
        virtual void unresolved_vfunc_131();
        virtual void unresolved_vfunc_132();  // TESObjectREFR::DetachHavok
        virtual void unresolved_vfunc_133();  // TESObjectREFR::InitHavok
        virtual void unresolved_vfunc_134();  // TESObjectREFR::Load3D
        virtual void unresolved_vfunc_135();  // TESObjectREFR::Release3DRelatedData
        virtual void unresolved_vfunc_136();  // TESObjectREFR::Set3D
        virtual void unresolved_vfunc_137();  // TESObjectREFR::ShouldBackgroundClone
        virtual void unresolved_vfunc_138();
        virtual void unresolved_vfunc_139();  // TESObjectREFR::Get3D
        virtual void unresolved_vfunc_140();  // TESObjectREFR::Get3D
        virtual void unresolved_vfunc_141();
        virtual void unresolved_vfunc_142();
        virtual void unresolved_vfunc_143();
        virtual void unresolved_vfunc_144();  // TESObjectREFR::GetTESModel
        virtual void unresolved_vfunc_145();
        virtual void unresolved_vfunc_146();  // TESObjectREFR::GetPhysicsTransform
        virtual void unresolved_vfunc_147();  // TESObjectREFR::GetBoundMin
        virtual void unresolved_vfunc_148();  // TESObjectREFR::GetBoundMax
        virtual void unresolved_vfunc_149();
        virtual void unresolved_vfunc_150();
        virtual bool GetBehaviorRootData(bool abOnlyCollectActiveRoots, BSScrapArray<BGSBehaviorRootData>& arBehaviorRoots) const;   // slot 151
    };

    // src: PC_PDB_2019 0x1407ff980
    bool GetClipInfoFromEvent(const TESObjectREFR& arObjectToCheck, const BSFixedString& arEventName, UtilsClipData& arClipData)
    {
        bool bResult = false;
        BSScrapArray<BGSBehaviorRootData> rootDataA;
        rootDataA.Reserve(16);
        if (static_cast<const TESObjectREFRSlotList&>(arObjectToCheck).GetBehaviorRootData(true, rootDataA))
        {
            rootDataA.ForEach([&](const BGSBehaviorRootData& arRootData) -> BSContainer::ForEachResult
            {
                BSFixedString clipGeneratorName;
                AnimationClipDataSingleton::AnimationClipData clipData;
                bResult = AnimationEventLookupSingleton::GetClipGeneratorForEvent(arRootData.BehaviorRootFilename, arEventName, clipGeneratorName)
                    && BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->GetClipInformation(arRootData.Identifier, clipGeneratorName, clipData);
                if (bResult)
                {
                    arClipData.fMotionWeight = 1.0f;
                    arClipData.fPlaybackSpeed = 1.0f;
                    arClipData.pClipData = clipData.pClipData;
                    arClipData.fCurrentTime = 0.0f;
                    arClipData.pAnimData = clipData.pAnimData;
                }
                return bResult ? BSContainer::kAbort : BSContainer::kContinue;
            });
            if (bResult && WillEventChangeState(arObjectToCheck, arEventName))
                return true;
        }
        return false;
    }
}
}   // namespace ns_AnimationSystemUtils_GetClipInfoFromEvent
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407ffb70  shared/animation/AnimationSystemUtils.cpp:271
namespace ns_AnimationSystemUtils_GetClipInfo {


namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;  // +0x00
    BSFixedString clipName;       // +0x08
    void* pClip;                  // +0x10
    float fWeight;                // +0x18
    float fUnk1c;                 // +0x1c
    float fLocalTime;             // +0x20
    float fDuration;              // +0x24
    uint64_t unk28;               // +0x28
};
}



// A paged arena: pages of N items linked through the pointer after the last item.
template <class T, class Alloc, uint32_t N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}

        T& operator*() const { return *pItem; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++()
        {
            ++pItem;
            if (pItem >= pPage->items + N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pItem = pPage->items;
                }
            }
            return *this;
        }

        T* pItem;
        Page* pPage;
    };

    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr),
          pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    iterator end()
    {
        T* pos = pCurrAddPos;
        if (pCurr && pos >= pCurr->items + N && pCurr->pNext) {
            pos = pCurr->pNext->items;
        }
        return iterator(pos, nullptr);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

template <class T, class Alloc>
class BSTArray {
public:
    template <class A1, class A2, class A3, class A4, class A5>
    uint32_t Add(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5);

    void* pHeap;
    T* pData;
    uint32_t uiCapacity;
    BSTArrayBase base;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afWeightThreshold,
                         BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arClipsA,
                         int aiGraphIndex) const;
};

class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : pGeneratorData(nullptr), pBoundData(nullptr) {}

        const ClipGeneratorData* pGeneratorData;
        const BoundAnimationData* pBoundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arSubgraph, const BSFixedString& arClipName,
                            AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

namespace AnimationSystemUtils {
struct UtilsClipData;

// src: PC_PDB_2019 0x1407ffb70
bool GetClipInfo(const BSAnimationGraphManager& arGraphManagerToCheck, int aiGraphIndexToCheck,
                 BSScrapArray<UtilsClipData>& arClipData)
{
    bool result = false;
    BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> clipsA;
    if (arGraphManagerToCheck.QueryAnimations(0.0f, clipsA, aiGraphIndexToCheck)) {
        for (auto& clip : clipsA) {
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->GetClipInformation(clip.subgraph, clip.clipName, clipData) && clipData.pBoundData &&
                clipData.pGeneratorData) {
                arClipData.Add(clipData.pGeneratorData, clipData.pBoundData, clip.fWeight, clip.fLocalTime,
                               clip.fDuration);
                result = true;
            }
        }
    }
    return result;
}
}
}   // namespace ns_AnimationSystemUtils_GetClipInfo

// @f4 0x140802140  shared/animation/AnimationSystemUtils.cpp:906
namespace ns_AnimationSystemUtils_GetActiveContourFromHolder {

extern "C" void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier*);

struct BSIntrusiveRefCounted {
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

class AnimationSpeedInformation {
public:
    bool GetContourForStateMachine(const BSFixedString& stateMachine, BSTSmartPointer<AnimationSpeedContour>& contour) const;
};

namespace AnimationSpeedInformationSingleton {
    const AnimationSpeedInformation* GetSpeedInformationForSubgraph(const SubgraphIdentifier& subgraph);
}

namespace AnimationSystemUtils {
    struct GetContourInformationFunctor {
        bool& found;
        SubgraphIdentifier& subgraph;
        BSFixedString& stateMachine;
    };

    template <class Visitor> struct VisithkbGraphFunctor {
        Visitor& visitor;
    };
}


class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
};

extern "C" void BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641(
    const BSAnimationGraphManager*,
    const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::GetContourInformationFunctor>&);

class IAnimationGraphManagerHolder {
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

namespace AnimationSystemUtils {
    inline bool GetContourInformation(const IAnimationGraphManagerHolder& holder, SubgraphIdentifier& subgraph,
                                      BSFixedString& stateMachine)
    {
        bool found = false;
        IAnimationGraphManagerHolder::ManagerPtr manager;
        if (holder.GetAnimationGraphManager(manager)) {
            SubgraphIdentifier defaultSubgraph;
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&defaultSubgraph);
            BSFixedString defaultStateMachine;
            GetContourInformationFunctor getInfo = { found, subgraph, stateMachine };
            VisithkbGraphFunctor<GetContourInformationFunctor> visitor = { getInfo };
            BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641(manager.operator->(), visitor);
        }
        return found;
    }

    // src: PDB 1.10.155
    bool GetActiveContourFromHolder(const IAnimationGraphManagerHolder& arHolder,
                                    BSTSmartPointer<AnimationSpeedContour>& aspContour)
    {
        SubgraphIdentifier identifier;
        SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifier);
        BSFixedString contourName;
        if (GetContourInformation(arHolder, identifier, contourName)) {
            const AnimationSpeedInformation* info = AnimationSpeedInformationSingleton::GetSpeedInformationForSubgraph(identifier);
            return info && info->GetContourForStateMachine(contourName, aspContour);
        }
        return false;
    }
}
}   // namespace ns_AnimationSystemUtils_GetActiveContourFromHolder

// @f4 0x1408022c0  shared/animation/AnimationSystemUtils.cpp:931
namespace ns_AnimationSystemUtils_GetProjectFromForm {




class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;   // guess: name; returns the model path string
    static const char* GetModel(TESForm* apForm);
};



class TESNPC : public TESForm {
public:
    void GetBehaviorGraphName(BSFixedString& arName) const;
};

template <typename T, int N, typename Pol>
class BSStringT {
public:
    BSStringT() : pString(0), uiLength(0) {}
    bool Set(const char* apSrc, size_t aSize);
    BSStringT& operator+=(const char* apSrc);

    char     acBuffer[N];   // fixed-length storage
    char*    pString;
    uint32_t uiLength;
};

template <int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {
};

namespace FilePathUtilities {
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

class TESRace : public TESForm {
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    BGSBehaviorGraphModel kBehaviorGraph[2];   // guess: name; one per sex, the behavior project
};

namespace AnimationSystemUtils {
// src: PC_PDB_2019 0x1408022c0
bool GetProjectFromForm(const TESForm& arForm, BSStaticStringT<260>& arstrProject)
{
    enum FormType { kRACE = 0x11, kNPC_ = 0x2D };   // guess: names from the record signatures (ENUM_FORM_ID)
    FormType eType = static_cast<FormType>(arForm.cFormType);
    switch (eType) {
    case kNPC_: {
        BSFixedString cname;
        static_cast<const TESNPC&>(arForm).GetBehaviorGraphName(cname);
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    case kRACE: {
        BSFixedString cname(static_cast<const TESRace&>(arForm).kBehaviorGraph[0].GetModel());
        arstrProject.Set(cname.QString(), 0);
        return cname.QLength() != 0;
    }
    default: {
        const char* pcModel = TESModel::GetModel(const_cast<TESForm*>(&arForm));
        BSStaticStringT<260> kExt;
        bool bFound = false;
        if (FilePathUtilities::SplitExt(pcModel, arstrProject, kExt)) {
            arstrProject += ".hkx";
            bFound = true;
        }
        return bFound;
    }
    }
}
}
}   // namespace ns_AnimationSystemUtils_GetProjectFromForm

// @f4 0x1408023d0  shared/animation/AnimationSystemUtils.cpp:965
namespace ns_AnimationSystemUtils_GetPotentialFirstPersonProject {
extern bool FilePathUtilities_SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
                          BSStaticStringT<260> &arsFileName);
extern int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT<260> *self, const char *apFormat, ...);
extern bool FilePathUtilities_Join(const char *apDirPathStart, const char *apDirPathEnd,
                          BSStaticStringT<260> &arsReturnPath);
extern bool FilePathUtilities_NormPath(const char *apFilePath, BSStaticStringT<260> &arsNormPath,
                          bool abUseBackslashes);
extern const char *strPlayerCharacterBehavior1stPGraphName_uValue_str;
extern const char *strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str;
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
}
// src: PC_PDB_2019 0x1408023d0
bool AnimationSystemUtils::GetPotentialFirstPersonProject(
    const char *apRaceFormProject, BSFixedString &arFirstPersonProject) {
  const char *suffix = strPlayerCharacterBehavior1stPGraphName_uValue_str;
  BSStaticStringT<260> filepath;
  BSStaticStringT<260> thirdPersonFilename;
  BSStaticStringT<260> temp;
  BSStaticStringT<260> graphName;
  bool result = false;
  if (strlen(apRaceFormProject) && suffix && strlen(suffix) &&
      FilePathUtilities_SplitPath(apRaceFormProject, filepath, thirdPersonFilename)) {
    if (FilePathUtilities_SplitPath(filepath.c_str(), temp, filepath)) {
      BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&graphName, "%s_%s", filepath.c_str(), suffix);
      if (FilePathUtilities_Join(temp.c_str(), filepath.c_str(), filepath) &&
          FilePathUtilities_Join(filepath.c_str(), strPlayerCharacterBehavior1stPGraphPathAddition_uValue_str, filepath) &&
          FilePathUtilities_Join(filepath.c_str(), graphName.c_str(), filepath) &&
          FilePathUtilities_NormPath(filepath.c_str(), filepath, true)) {
        arFirstPersonProject = BSFixedString(filepath.c_str());
        result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_AnimationSystemUtils_GetPotentialFirstPersonProject

// @f4 0x140802770  shared/animation/AnimationSystemUtils.cpp:1161
namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_BSFixedString {
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName);
bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension);
bool Join(const char *apDirPathStart, const char *apDirPathEnd, BSStaticStringT<260> &arsReturnPath);
}
namespace AnimationFileLookupSingleton {
bool GetProjectRootBehavior(const BSFixedString &arProject, BSFixedString &arRootBehavior);
}
namespace AnimationSystemUtils {
bool GetRootBehaviorFilenameFromProject(const char *apProjectFilename, BSFixedString &arFilePath);
}
// src: PC_PDB_2019 0x140802770
bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char *apProjectFilename,
                                                              BSFixedString &arFilePath) {
  BSStaticStringT<260> dirName;
  BSStaticStringT<260> fileName;
  BSStaticStringT<260> rootPath;
  bool result = false;
  if (FilePathUtilities::SplitPath(apProjectFilename, dirName, fileName)) {
    const char *pFile = fileName.c_str();
    const char *pDir = dirName.c_str();
    bool found = false;
    {
      BSStaticStringT<260> rootName;
      BSStaticStringT<260> extension;
      FilePathUtilities::SplitExt(pFile, rootName, extension);
      BSFixedString projectName(rootName.c_str());
      BSFixedString rootBehaviorName;
      if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectName, rootBehaviorName)) {
        FilePathUtilities::Join(pDir, rootBehaviorName.QString(), rootPath);
        found = true;
      }
    }
    if (found) {
      arFilePath = rootPath.c_str();
      result = true;
    }
  }
  return result;
}
}   // namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_BSFixedString

// @f4 0x140802910  shared/animation/AnimationSystemUtils.cpp:1177
namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_BSStaticStringT {
// src: PC_PDB_2019 0x140802910 (AnimationSystemUtils::GetRootBehaviorFilenameFromProject, Shared/Animation/AnimationSystemUtils.cpp)

extern const char str_empty[];  // ""





namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arsName, BSStaticStringT<260>& arsExtension);
    bool Join(const char* apPath1, const char* apPath2, BSStaticStringT<260>& arsResult);
}

namespace AnimationFileLookupSingleton
{
    bool GetProjectRootBehavior(const BSFixedString& arProjectName, BSFixedString& arRootBehavior);
}

namespace AnimationSystemUtils
{
    bool GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath);
}

bool AnimationSystemUtils::GetRootBehaviorFilenameFromProject(const char* apRootDir, const char* apProjectFilename, BSStaticStringT<260>& arsFilePath)
{
    BSStaticStringT<260> projectName;
    BSStaticStringT<260> extention;
    bool result = false;
    FilePathUtilities::SplitExt(apProjectFilename, projectName, extention);
    BSFixedString projectNameFixed(projectName.c_str());
    BSFixedString rootBehaviorName;
    if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectNameFixed, rootBehaviorName)) {
        FilePathUtilities::Join(apRootDir, rootBehaviorName.QString(), arsFilePath);
        result = true;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_GetRootBehaviorFilenameFromProject_BSStaticStringT

// @f4 0x140802a30  shared/animation/AnimationSystemUtils.cpp:1249
namespace ns_AnimationSystemUtils_IsActiveGraphInTransition {
struct BSAnimationGraphManager
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ref
{
    Ref() throw() : ptr(0) {}
    ~Ref() throw()
    {
        BSAnimationGraphManager* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    BSAnimationGraphManager* ptr;
};

struct Functor
{
    uint8_t* flag;
};

void BSAnimationGraphManager_VisitActiveGraph_GraphInTransitionFunctor(BSAnimationGraphManager* object, Functor* functor) throw();

class IAnimationGraphManagerHolder
{
public:
    virtual void v0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(BSAnimationGraphManager** out);
};

class TESObjectREFR
{
public:
    uint8_t AnimationSystemUtils_IsActiveGraphInTransition();

    char pad00[0x48];
    IAnimationGraphManagerHolder source;    // 0x48
};

uint8_t TESObjectREFR::AnimationSystemUtils_IsActiveGraphInTransition()
{
    uint8_t result = 0;
    Ref spmanager;
    if (source.Get(&spmanager.ptr))
    {
        Functor myhkbVisitor;
        uint8_t flag = result;
        myhkbVisitor.flag = &flag;
        BSAnimationGraphManager_VisitActiveGraph_GraphInTransitionFunctor(spmanager.ptr, &myhkbVisitor);
        result = flag;
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_IsActiveGraphInTransition

// @f4 0x140802eb0  shared/animation/AnimationSystemUtils.cpp:1409
namespace ns_AnimationSystemUtils_InitSDM {
// The memory context of the current thread.
extern __declspec(thread) uint32_t etMemContextS;

// Files the allocations of a scope under a memory context.
struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~Unknown_ContextScope() { etMemContextS = previousContext; }

    uint32_t previousContext;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> > and BSTArrayBase::IAllocatorFunctor vtables.
// src: f4decomp_symbols.json
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The block of a BSTSmallArray: up to 32 bytes kept in place, more on the heap.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocator<32>)
class Unknown_Allocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        const char* localStrings[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray of up to four strings kept in place.
class Unknown_Array {
public:
    uint32_t GetCapacity() const { return allocator.capacity & 0x7fffffff; }
    BSFixedString* GetData() { return static_cast<BSFixedString*>((allocator.capacity & 0x80000000) ? static_cast<void*>(&allocator.heap) : allocator.heap); }

    void Add(const BSFixedString& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), GetCapacity(), sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BSFixedString* slot = GetData() + index;
            if (slot) {
                new (slot) BSFixedString(item);
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The singletons the animation system sets up.  src: f4decomp_symbols.json (constructors)
class AnimationClipDataSingleton {
public:
    AnimationClipDataSingleton();
};
class BGSSynchronizedAnimationManager {
public:
    BGSSynchronizedAnimationManager();
};
class BGSGamebryoSequenceGeneratorHolderSingleton {
public:
    BGSGamebryoSequenceGeneratorHolderSingleton();
};
class BSLimbIKModifierUtility {
public:
    BSLimbIKModifierUtility();
};
class BGSAnimationSubGraphDataSingleton {
public:
    BGSAnimationSubGraphDataSingleton();
};
class BSiStateTaggingListenerSingleton {
public:
    BSiStateTaggingListenerSingleton();
};
class BSStateMachineCallbackSingleton {
public:
    BSStateMachineCallbackSingleton();
};

// src: f4decomp_symbols.json (the InitSDM functions)
namespace AnimationFileLookupSingleton {
    void InitSDM();
}
namespace AnimationEventLookupSingleton {
    void InitSDM();
}
namespace DynamicIdleDataSingleton {
    void InitSDM();
}
class BGSFootIkRaycastInterfaceDB {
public:
    static void InitSDM();
};
class BSBehaviorGraphSwapSingleton {
public:
    static void InitSDM();
};
class BSSubBehaviorGraphSingleton {
public:
    static void InitSDM();
};
namespace BSBehaviorGraphSwapUtils {
    void InitSDM();
}
namespace AnimationSpeedInformationConcreteClasses {
    void InitSDM();
}
namespace AnimationSpeedInformationSingleton {
    void InitSDM();
}
namespace AnimationStanceDataUtils {
    void InitSDM();
}
namespace AnimationStanceDataSingleton {
    void InitSDM();
}

// src: f4decomp_symbols.json
void SharedObject_EnsureCreated();
void BShkVisibilityControllerForceRef();

// src: f4decomp_symbols.json (hkbRagdollDriver::setPhysicsToAnimationScale)
class hkbRagdollDriver {
public:
    static void setPhysicsToAnimationScale(float scale);
};

// An event sent to an animation graph.  src: f4decomp_symbols.json (BSAnimationGraphEvent)
struct BSAnimationGraphEvent {
    BSFixedString name;
};

namespace AnimationSystemUtils {
    // src: f4decomp_symbols.json
    const BSAnimationGraphEvent& QMotionDrivenEvent();
    const BSAnimationGraphEvent& QAnimationDrivenEvent();
    const BSAnimationGraphEvent& QAllowRotationEvent();

    void InitSDM();
}

// The singleton instances and their storage.
extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
extern AnimationClipDataSingleton BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager;
extern BGSGamebryoSequenceGeneratorHolderSingleton* BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
extern BGSGamebryoSequenceGeneratorHolderSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton;
extern BGSGamebryoSequenceGeneratorHolderSingleton* IGamebryoSequenceGeneratorHolderSingleton_pInstance;
extern BSLimbIKModifierUtility* BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
extern BSLimbIKModifierUtility BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer;
extern BSLimbIKModifierUtility* BSILimbIKModifierSingleton_pInstanceS;
extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton;
extern BSiStateTaggingListenerSingleton* BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
extern BSiStateTaggingListenerSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton;
extern BSiStateTaggingListenerSingleton* IiStateTaggingListenerSingleton_pInstance;
extern BSStateMachineCallbackSingleton* BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
extern BSStateMachineCallbackSingleton BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton;
extern BSStateMachineCallbackSingleton* IStateMachineCallbackSingleton_pInstance;

// The physics-to-animation scale of ragdolls.
extern float fHk2BSScaleSC_AnimationSystemUtils;

// Animation graph event names, and the array they are collected in.
extern Unknown_Array SyncPointEventNames;
extern BSFixedString FixedStrings_strSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSyncFootRightEvent;
extern BSFixedString FixedStrings_strSecondSyncFootLeftEvent;
extern BSFixedString FixedStrings_strSecondSyncFootRightEvent;

// Creates the singletons of the animation system, each under its own memory context, and collects the names of the
// animation graph events.
// src: PC_PDB_2019 0x140802eb0
void AnimationSystemUtils::InitSDM()
{
    {
        Unknown_ContextScope context(0x75);
        if (!BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton) {
            BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton = new (&BSTSingletonSDMOpStaticBuffer_AnimationClipDataSingleton_QBuffer_cBuffer) AnimationClipDataSingleton;
        }
    }
    {
        Unknown_ContextScope context(0x76);
        AnimationFileLookupSingleton::InitSDM();
    }
    {
        Unknown_ContextScope context(0x77);
        if (!BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager) {
            BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSSynchronizedAnimationManager) BGSSynchronizedAnimationManager;
        }
    }
    {
        Unknown_ContextScope context(0x78);
        AnimationEventLookupSingleton::InitSDM();
        DynamicIdleDataSingleton::InitSDM();
    }
    Unknown_ContextScope context(0x73);
    if (!BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSGamebryoSequenceGeneratorHolderSingleton) BGSGamebryoSequenceGeneratorHolderSingleton;
    }
    IGamebryoSequenceGeneratorHolderSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_BGSGamebryoSequenceGeneratorHolderSingleton;
    BGSFootIkRaycastInterfaceDB::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility) {
        BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility = new (&BSTSingletonSDMOpStaticBuffer_BSLimbIKModifierUtility_QBuffer_cBuffer) BSLimbIKModifierUtility;
    }
    BSILimbIKModifierSingleton_pInstanceS = BSTSingletonSDMBase_pinstanceS_BSLimbIKModifierUtility;
    if (!BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton) {
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAnimationSubGraphDataSingleton) BGSAnimationSubGraphDataSingleton;
    }
    SharedObject_EnsureCreated();
    BSBehaviorGraphSwapSingleton::InitSDM();
    BSSubBehaviorGraphSingleton::InitSDM();
    BSBehaviorGraphSwapUtils::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSiStateTaggingListenerSingleton) BSiStateTaggingListenerSingleton;
    }
    IiStateTaggingListenerSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_BSiStateTaggingListenerSingleton;
    AnimationSpeedInformationConcreteClasses::InitSDM();
    AnimationSpeedInformationSingleton::InitSDM();
    AnimationStanceDataUtils::InitSDM();
    AnimationStanceDataSingleton::InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton) {
        BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSStateMachineCallbackSingleton) BSStateMachineCallbackSingleton;
    }
    IStateMachineCallbackSingleton_pInstance = BSTSingletonSDMBase_pinstanceS_BSStateMachineCallbackSingleton;
    BShkVisibilityControllerForceRef();
    hkbRagdollDriver::setPhysicsToAnimationScale(fHk2BSScaleSC_AnimationSystemUtils);
    QMotionDrivenEvent();
    QAnimationDrivenEvent();
    QAllowRotationEvent();
    SyncPointEventNames.Add(FixedStrings_strSyncFootLeftEvent);
    SyncPointEventNames.Add(FixedStrings_strSyncFootRightEvent);
    SyncPointEventNames.Add(FixedStrings_strSecondSyncFootLeftEvent);
    SyncPointEventNames.Add(FixedStrings_strSecondSyncFootRightEvent);
}
}   // namespace ns_AnimationSystemUtils_InitSDM

// @f4 0x1408037f0  shared/animation/AnimationSystemUtils.cpp:1708
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_AnimationSystemUtils_GetDynamicAnimationFilenameForSubgraphOnly {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1408037f0



template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T Entries[N];  // guessed name
        Page* pNext;  // guessed name
    };

    struct Iterator {
        Iterator(const T* apEntry, const Page* apPage) : pEntry(apEntry), pPage(apPage) {}
        const T& operator*() const { return *pEntry; }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Iterator& operator++()
        {
            ++pEntry;
            if (pEntry >= pPage->Entries + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Entries;
            }
            return *this;
        }
        const T* pEntry;  // guessed name
        const Page* pPage;  // guessed name
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator end() const
    {
        const T* pEntry = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr && pEntry >= pCurr->Entries + N && pCurr->pNext)
            pEntry = pCurr->pNext->Entries;
        return Iterator(pEntry, 0);
    }
    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class FixedLengthMemoryManagementPol {
public:
    char Buffer[260];  // guessed name: inline storage written by Set and Join
};

template <class T, unsigned int N, class Pol>
class BSStringT : public Pol {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    bool Set(const T* apString, unsigned __int64 auiLength);
    operator const T*() const { return pString ? pString : ""; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    T* pString;  // meaning unknown
    unsigned short sLen;  // meaning unknown
    unsigned short sMaxLen;  // meaning unknown
};

template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(unsigned int auiRaceID, const SubgraphIdentifier& arIdentifier,
                              BSFixedString& arGraphName,
                              BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arFiles) const;
};

namespace DynamicIdleDataSingleton {
    const char QReplaceSymbol();
    const BSFixedString& QSubgraphString();
}

namespace FilePathUtilities {
    bool Join(const char* apPath, const char* apFile, BSStaticStringT<260>& arResult);
}

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;  // singleton pointer

namespace AnimationSystemUtils {
    bool IsFileInHkxDB(const char* apFilePath);
    bool GetDynamicAnimationFilenameForSubgraphOnly(const BSFixedString& arFilepathWithSymbolsC, const unsigned int& arRaceIDC, const SubgraphIdentifier& arIdentifierC, BSFixedString& arMatchedFilePath);
}

bool AnimationSystemUtils::GetDynamicAnimationFilenameForSubgraphOnly(
    const BSFixedString& arFilepathWithSymbolsC, const unsigned int& arRaceIDC,
    const SubgraphIdentifier& arIdentifierC, BSFixedString& arMatchedFilePath)
{
    bool bFound = false;
    arMatchedFilePath = BSShaderDataEmptyPath();
    if (arFilepathWithSymbolsC.QLength()) {
        if (arFilepathWithSymbolsC.QLength() > DynamicIdleDataSingleton::QSubgraphString().QLength()
            && arFilepathWithSymbolsC.QString()[0] == DynamicIdleDataSingleton::QReplaceSymbol()) {
            const char* pSubgraph = DynamicIdleDataSingleton::QSubgraphString().QString();
            const char* pPathWithoutSymbol = arFilepathWithSymbolsC.QString() + 1;
            if (_strnicmp(pPathWithoutSymbol, pSubgraph, DynamicIdleDataSingleton::QSubgraphString().QLength()))
                goto useOriginalPath;

            BSFixedString unusedGraphName;
            BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationFilePathA;
            if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(arRaceIDC, arIdentifierC, unusedGraphName, animationFilePathA)) {
                const char* pPath = arFilepathWithSymbolsC.QString();
                const char* pFileName = &pPath[DynamicIdleDataSingleton::QSubgraphString().QLength()] + 2;
                for (const BSFixedString& animationPath : animationFilePathA) {
                    if (arMatchedFilePath.QLength())
                        break;
                    const char* pAnimationPath = animationPath.QString();
                    BSStaticStringT<260> testHKXAnimPath;
                    testHKXAnimPath.Set(pAnimationPath, 0);
                    FilePathUtilities::Join(testHKXAnimPath, pFileName, testHKXAnimPath);
                    if (testHKXAnimPath.QLength() && AnimationSystemUtils::IsFileInHkxDB(testHKXAnimPath)) {
                        arMatchedFilePath = testHKXAnimPath;
                        bFound = true;
                    }
                }
            }
        } else {
        useOriginalPath:
            arMatchedFilePath = arFilepathWithSymbolsC;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_AnimationSystemUtils_GetDynamicAnimationFilenameForSubgraphOnly
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140803cc0  shared/animation/AnimationSystemUtils.cpp:246
namespace ns_AnimationSystemUtils_lambda_9f7e6d3f_operator_call {
void BSFixedString_ctor(BSFixedString* str);


struct LookupResult
{
    void* first;
    void* second;
};

struct MatchedTarget
{
    void* first;
    void* second;
    float unk10;
    float unk14;
    uint32_t unk18;
};

struct TargetItem
{
    void* unk00;
    uint8_t keyData;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint32_t unk0C;
    uint8_t lookupData;
};

bool AnimationEventLookupSingleton_GetClipGeneratorForEvent(uint8_t* key, void* context, BSFixedString* name);
bool AnimationClipDataSingleton_GetClipInformation(void* manager, uint8_t* data, BSFixedString* name, LookupResult* result);
extern void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

// Visitor capture: found flag, lookup context and the target to fill.
struct TargetVisitor
{
    bool* found;
    void* context;
    MatchedTarget* target;

    int AnimationSystemUtils_lambda_9f7e6d3f_operator_call(TargetItem* item);
};

// Resolves the item's name and lookup data; on success fills the target and stops the visit.
int TargetVisitor::AnimationSystemUtils_lambda_9f7e6d3f_operator_call(TargetItem* arRootData)
{
    BSFixedString clipGenerator;
    LookupResult clipData;
    clipData.first = 0;
    clipData.second = 0;
    *found = AnimationEventLookupSingleton_GetClipGeneratorForEvent(&arRootData->keyData, context, &clipGenerator) && AnimationClipDataSingleton_GetClipInformation(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, &arRootData->lookupData, &clipGenerator, &clipData);
    if (*found)
    {
        target->first = clipData.first;
        target->second = clipData.second;
        target->unk14 = 1.0f;
        target->unk10 = 1.0f;
        target->unk18 = 0;
    }
    return *found ? 0 : 1;
}
}   // namespace ns_AnimationSystemUtils_lambda_9f7e6d3f_operator_call

// @f4 0x140804da0  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetSyncInfoFunctor {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetSyncInfoFunctor(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
    void VisitActiveGraph(void* target);
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager::VisitActiveGraph(void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&lock);
    uint32_t index = uiActiveGraph;
    if (index < spGraphA_iSize) {
        uint64_t* entries = (capacityAndFlags & 0x80000000) ? localEntries : spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GetSyncInfoFunctor(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GetSyncInfoFunctor

// @f4 0x140804e60  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_GraphInTransitionFunctor {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_GraphInTransitionFunctor(BSAnimationGraphManager* self, void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_GraphInTransitionFunctor(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_GraphInTransitionFunctor

// @f4 0x140804f20  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_WillEventChangeStateFunctor {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_operator_call_WillEventChangeStateFunctor(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
    void VisitActiveGraph(void* target);
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager::VisitActiveGraph(void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&lock);
    uint32_t index = uiActiveGraph;
    if (index < spGraphA_iSize) {
        uint64_t* entries = (capacityAndFlags & 0x80000000) ? localEntries : spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_VisithkbGraphFunctor_operator_call_WillEventChangeStateFunctor(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_WillEventChangeStateFunctor

// @f4 0x140804fe0  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641(BSAnimationGraphManager* self, void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&self->lock);
    uint32_t index = self->uiActiveGraph;
    if (index < self->spGraphA_iSize) {
        uint64_t* entries = (self->capacityAndFlags & 0x80000000) ? self->localEntries : self->spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationSystemUtils_VisithkbGraphFunctor_lambda_a3494641_operator_call(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_a3494641

// @f4 0x140806170  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Add {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? localData : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<32 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};


// src: PC_PDB_2019 0x140806170
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32 >>::Add(const BSFixedString& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x142a6c200  shared/animation/AnimationSystemUtils.cpp:120
namespace ns_init_strPlayerCharacterBehavior1stPGraphName {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace ns_init_strPlayerCharacterBehavior1stPGraphName

// @f4 0x142a6c260  shared/animation/AnimationSystemUtils.cpp:119
namespace ns_init_strPlayerCharacterBehavior1stPGraphPathAddition {
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
}   // namespace ns_init_strPlayerCharacterBehavior1stPGraphPathAddition

// @f4 0x142bc2710
namespace ns_atexit_strPlayerCharacterBehavior1stPGraphName {
// src: PC_PDB_2019 0x142a6c200: strPlayerCharacterBehavior1stPGraphName. One definition, two functions: its dynamic initializer 0x142a6c200 and its atexit
// destructor 0x142bc2710.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation", "FirstPersonBase.hkx");
}   // namespace ns_atexit_strPlayerCharacterBehavior1stPGraphName

// @f4 0x142bc2750
// src: PC_PDB_2019 0x142a6c260: strPlayerCharacterBehavior1stPGraphPathAddition. One definition, two functions: its dynamic initializer 0x142a6c260 and its atexit
// destructor 0x142bc2750.
SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation", "_1stPerson\\");
