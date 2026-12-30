// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/SubgraphIdentifier.h"
#include "SEX.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/TESRace.h"
#include "types/EVENT_COLLECT_FILTER.h"
#include "types/SubGraphData.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/IDLE_ANIM_ROOT.h"
#include "types/ClipGeneratorData.h"
#include "types/BoundAnimationData.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSAnimationSubGraphDataSingleton.h"

// @f4 0x140198e80  shared/misc/BGSInteractionUtils.cpp:399
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_CollectInteractionData_IKeywordFormBase {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Appends a copy of the item.
    void Add(const T& arItem)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(arItem);
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};


// src: PC_PDB_2019 (IKeywordFormBase: the keyword holder interface of forms and references)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// src: PC_PDB_2019 (TESObjectREFR: its IKeywordFormBase base at 0x50)
class TESObjectREFR
{
public:
    char cRefrData[0x50];
    IKeywordFormBase kKeywordFormBase;   // 0x50
};




namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

// src: PC_PDB_2019 (IRaceSubGraphDataFunctor)
class IRaceSubGraphDataFunctor
{
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData) = 0;
};

// src: PC_PDB_2019 (BGSAnimationSubGraphDataSingleton)
class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
    };

    void ForEachDataOfRace(uint32_t auiRaceID, const Role& arRole, bool abIncludeShared, IRaceSubGraphDataFunctor& arFunctor) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;   // the singleton


// src: PC_PDB_2019 (CollectQualifyingSubgraphsHelperData: 0x30 bytes, the subgraph at 0x20)
struct CollectQualifyingSubgraphsHelperData
{
    char cKeywordData[0x20];
    SubgraphIdentifier kSubgraph;   // 0x20
    char cData28[8];
};

template <>
BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::~BSTArray();

uint32_t AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(BSScrapArray<SubgraphIdentifier>* apArray, const SubgraphIdentifier& arSubgraph);   // BSScrapArray<SubgraphIdentifier>::AddUnique

namespace InteractionUtils
{
    struct InteractionData;
}

bool GetIdlesAndCreateInteractionData(const TESRace& arRace, SEX aeSex, uint32_t auiFlags, const TESObjectREFR* apTarget, const TESObjectREFR* apOther, const EVENT_COLLECT_FILTER* apFilter, const BSScrapArray<SubgraphIdentifier>& arSubgraphs, BSScrapArray<InteractionUtils::InteractionData>& arInteractions);   // (anon)::GetIdlesAndCreateInteractionData

namespace
{
    // src: PC_PDB_2019 (CollectQualifyingSubgraphsFunctor)
    class CollectQualifyingSubgraphsFunctor : public IRaceSubGraphDataFunctor
    {
    public:
        CollectQualifyingSubgraphsFunctor(const IKeywordFormBase* apKeywordBase, const BSScrapArray<const IKeywordFormBase*>& arKeywordForms, BSScrapArray<SubgraphIdentifier>& arSubgraphs) :
            pKeywordBase(apKeywordBase),
            kKeywords(32),
            pKeywordForms(&arKeywordForms),
            pSubgraphs(&arSubgraphs),
            uiBestScore(0),
            bFound(false)
        {
            if (pKeywordBase)
                pKeywordBase->CollectAllKeywords(kKeywords, 0);
        }

        // Adds each qualifying subgraph once.
        void CollateData()
        {
            for (uint32_t i = 0; i < kData.size; ++i)
                AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(pSubgraphs, kData[i].kSubgraph);
        }

    private:
        BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData);

        const IKeywordFormBase* pKeywordBase;                                          // 0x08
        BSScrapArray<const BGSKeyword*> kKeywords;                                      // 0x10
        const BSScrapArray<const IKeywordFormBase*>* pKeywordForms;                     // 0x30
        BSScrapArray<SubgraphIdentifier>* pSubgraphs;                                   // 0x38
        BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator> kData;    // 0x40
        uint32_t uiBestScore;                                                           // 0x60
        bool bFound;                                                                    // 0x64
    };
}

namespace InteractionUtils
{
    // Collects the interactions of the race's subgraphs that qualify for the keywords of the action reference and the interaction keywords.
    // src: PC_PDB_2019 0x140198e80
    bool CollectInteractionData(const TESRace& arRaceC, SEX aeSexC, bool abFirstC, BGSAnimationSubGraphDataSingleton::Role aeRoleC, uint32_t auiActionC, const TESObjectREFR* apActionRefrC, const IKeywordFormBase* apInteractionKeywordsC, const EVENT_COLLECT_FILTER* apFilterC, BSScrapArray<InteractionData>& arEntryDataA)
    {
        BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
        {
            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(apInteractionKeywordsC);
            const IKeywordFormBase* pTargetKeywords = apActionRefrC ? &apActionRefrC->kKeywordFormBase : 0;
            const uint32_t uiRaceID = arRaceC.iFormID;
            const BGSAnimationSubGraphDataSingleton::Role eRole = aeRoleC;
            CollectQualifyingSubgraphsFunctor kFunctor(pTargetKeywords, targetA, subGraphIDA);
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ForEachDataOfRace(uiRaceID, eRole, abFirstC, kFunctor);
            kFunctor.CollateData();
        }
        return GetIdlesAndCreateInteractionData(arRaceC, aeSexC, auiActionC, apActionRefrC, 0, apFilterC, subGraphIDA, arEntryDataA);
    }
}
}   // namespace ns_InteractionUtils_CollectInteractionData_IKeywordFormBase
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140199140  shared/misc/BGSInteractionUtils.cpp:427
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_CollectInteractionData_BGSInteractionUtils {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, auiReserve, sizeof(T));
    }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Appends an item made from the argument.
    template <class Arg>
    void Add(const Arg& arArg)
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(arArg);
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};


// src: PC_PDB_2019 (IKeywordFormBase: the keyword holder interface of forms and references)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
    virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& arKeywords, const TBO_InstanceData* apInstanceData) const;
};

// The bases of TESObjectREFR between TESForm and IKeywordFormBase (BSHandleRefObject, three event sinks,
// IAnimationGraphManagerHolder): 0x30 bytes.
struct TESObjectREFRBases
{
    virtual ~TESObjectREFRBases();

    char cData[0x28];
};

// src: PC_PDB_2019 (TESObjectREFR: its IKeywordFormBase base at 0x50)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
};




namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

// src: PC_PDB_2019 (IRaceSubGraphDataFunctor)
class IRaceSubGraphDataFunctor
{
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData) = 0;
};

// src: PC_PDB_2019 (BGSAnimationSubGraphDataSingleton)
class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
    };

    void ForEachDataOfRace(uint32_t auiRaceID, const Role& arRole, bool abIncludeShared, IRaceSubGraphDataFunctor& arFunctor) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;   // the singleton


// src: PC_PDB_2019 (CollectQualifyingSubgraphsHelperData: 0x30 bytes, the subgraph at 0x20)
struct CollectQualifyingSubgraphsHelperData
{
    char cKeywordData[0x20];
    SubgraphIdentifier kSubgraph;   // 0x20
    char cData28[8];
};

template <>
BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::~BSTArray();

uint32_t AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(BSScrapArray<SubgraphIdentifier>* apArray, const SubgraphIdentifier& arSubgraph);   // BSScrapArray<SubgraphIdentifier>::AddUnique

namespace InteractionUtils
{
    struct InteractionData;
}

bool GetIdlesAndCreateInteractionData(const TESRace& arRace, SEX aeSex, uint32_t auiFlags, const TESObjectREFR* apTarget, const TESObjectREFR* apOther, const EVENT_COLLECT_FILTER* apFilter, const BSScrapArray<SubgraphIdentifier>& arSubgraphs, BSScrapArray<InteractionUtils::InteractionData>& arInteractions);   // (anon)::GetIdlesAndCreateInteractionData

namespace
{
    // src: PC_PDB_2019 (CollectQualifyingSubgraphsFunctor)
    class CollectQualifyingSubgraphsFunctor : public IRaceSubGraphDataFunctor
    {
    public:
        CollectQualifyingSubgraphsFunctor(const IKeywordFormBase* apKeywordBase, const BSScrapArray<const IKeywordFormBase*>& arKeywordForms, BSScrapArray<SubgraphIdentifier>& arSubgraphs) :
            pKeywordBase(apKeywordBase),
            kKeywords(32),
            pKeywordForms(&arKeywordForms),
            pSubgraphs(&arSubgraphs),
            uiBestScore(0),
            bFound(false)
        {
            if (pKeywordBase)
                pKeywordBase->CollectAllKeywords(kKeywords, 0);
        }

        // Adds each qualifying subgraph once.
        void CollateData()
        {
            for (uint32_t i = 0; i < kData.size; ++i)
                AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(pSubgraphs, kData[i].kSubgraph);
        }

    private:
        BSContainer::ForEachResult ForEachOperator(const SubGraphData& arData);

        const IKeywordFormBase* pKeywordBase;                                          // 0x08
        BSScrapArray<const BGSKeyword*> kKeywords;                                      // 0x10
        const BSScrapArray<const IKeywordFormBase*>* pKeywordForms;                     // 0x30
        BSScrapArray<SubgraphIdentifier>* pSubgraphs;                                   // 0x38
        BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator> kData;    // 0x40
        uint32_t uiBestScore;                                                           // 0x60
        bool bFound;                                                                    // 0x64
    };
}

namespace InteractionUtils
{
    // Collects the interactions of the race's subgraphs that qualify for the keywords of the action reference and the interaction reference.
    // src: PC_PDB_2019 0x140199140
    bool CollectInteractionData(const TESRace& arRaceC, SEX aeSexC, bool abFirstC, BGSAnimationSubGraphDataSingleton::Role aeRoleC, uint32_t auiActionC, const TESObjectREFR* apActionRefrC, const TESObjectREFR& arInteractionRefrC, const EVENT_COLLECT_FILTER* apFilterC, BSScrapArray<InteractionData>& arEntryDataA)
    {
        BSScrapArray<SubgraphIdentifier> subGraphIDA(16);
        {
            BSScrapArray<const IKeywordFormBase*> targetA(1);
            targetA.Add(&arInteractionRefrC);
            const IKeywordFormBase* pTargetKeywords = apActionRefrC;
            const uint32_t uiRaceID = arRaceC.iFormID;
            const BGSAnimationSubGraphDataSingleton::Role eRole = aeRoleC;
            CollectQualifyingSubgraphsFunctor kFunctor(pTargetKeywords, targetA, subGraphIDA);
            BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ForEachDataOfRace(uiRaceID, eRole, abFirstC, kFunctor);
            kFunctor.CollateData();
        }
        return GetIdlesAndCreateInteractionData(arRaceC, aeSexC, auiActionC, apActionRefrC, &arInteractionRefrC, apFilterC, subGraphIDA, arEntryDataA);
    }
}
}   // namespace ns_InteractionUtils_CollectInteractionData_BGSInteractionUtils
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14019bb20  shared/misc/BGSInteractionUtils.cpp:1280
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_GetFurnitureExitTranslation_TESFurniture {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectREFR { public: float GetScale() const; };
class TESRace;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};
namespace BSStringPool { class Entry; }
class BSFixedString {
public:
    BSStringPool::Entry* pData;
    ~BSFixedString();
};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    explicit BSTArray(unsigned reserve) {
        InitialReserve(BSTArrayAllocatorFunctor<A>(this), reserve, sizeof(T));
    }
    ~BSTArray() { Clear(true); }
    void Clear(bool freeMemory) {
        if (data) {
            DestructItems(0, size);
            if (freeMemory)
                Deallocate();
            size = 0;
        }
    }
    void DestructItems(unsigned start, unsigned count) {
        T* item = static_cast<T*>(data) + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
};
namespace BGSMod { namespace Template {
struct Item;
class Items : public BaseFormComponent { BSTArray<Item*, BSTArrayHeapAllocator> ItemA; };
}}
class BGSSoundTagComponent : public BaseFormComponent {};
class TESBoundObject : public TESForm {
    struct { short BoundMin[3], BoundMax[3]; } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};
class TESFullName : public BaseFormComponent { BSFixedString strFullName; };
class TESModel : public BaseFormComponent {
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};
class TESObjectACTI : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm {};
class TESFurniture : public TESObjectACTI {};
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    TESForm* pObjectArray[394];
};

struct EVENT_COLLECT_FILTER {
    unsigned AnimationFilter;
    bool bDefaultCheckConditions;
    EVENT_COLLECT_FILTER();
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve) : BSTArray<T, BSScrapArrayAllocator>(reserve) {}
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    const struct ClipGeneratorData* pClipData;
    const struct BoundAnimationData* pAnimData;
    float fPlaybackSpeed, fMotionWeight, fCurrentTime;
    ~UtilsClipData();
};
bool GetAnimationEndpoint(float, const BSScrapArray<UtilsClipData>&, NiPoint3&,
                          NiPoint3&, float&, NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&);
}
class TESIdleForm;
struct SubgraphIdentifier { uint64_t ulIdentifier; };
namespace BGSAnimationSubGraphDataSingleton { enum Role : int; }
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
namespace InteractionUtils {
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    SubgraphIdentifier Identifier;
    const BSFixedString DynamicAnimationFilename;
    const TESIdleForm& rIdleToPlay;
};
bool CollectInteractionData(const TESRace&, SEX, bool, BGSAnimationSubGraphDataSingleton::Role,
                            unsigned, const TESObjectREFR*, const IKeywordFormBase*,
                            const EVENT_COLLECT_FILTER*, BSScrapArray<InteractionData>&);

// src: PC_PDB_2019 0x14019bb20
bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace,
                                 SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture,
                                 NiPoint3& arTranslationOUT) {
    bool result = false;
    BSScrapArray<InteractionData> exitData(9);
    EVENT_COLLECT_FILTER filter;
    bool usePlayerKeyword = false;
    if (abForPlayer) {
        BGSDefaultObjectManager& manager = BGSDefaultObjectManager::QInstance();
        usePlayerKeyword = arFurniture.HasKeyword(static_cast<BGSKeyword*>(manager.pObjectArray[222]), 0);
    }
    CollectInteractionData(arInteractingRace, aInteractingSex, usePlayerKeyword,
                           static_cast<BGSAnimationSubGraphDataSingleton::Role>(::BGSAnimationSubGraphDataSingleton::SGR_FURNITURE), 0x8b,
                           &arInteractingRef, &arFurniture, &filter, exitData);
    if (exitData.size) {
        NiPoint3 endRotation(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        NiPoint3 startVelocity(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        NiPoint3 endVelocity(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        NiPoint3 startRotationSpeed(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        NiPoint3 endRotationSpeed(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        float fendTime = 0.0f;
        float scale = arInteractingRef.GetScale();
        if (AnimationSystemUtils::GetAnimationEndpoint(scale, static_cast<InteractionData*>(exitData.data)->ClipData,
                arTranslationOUT, endRotation, fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
            result = true;
    }
    return result;
}
}
}   // namespace ns_InteractionUtils_GetFurnitureExitTranslation_TESFurniture
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14019c380  shared/misc/BGSInteractionUtils.cpp:246
namespace ns_CreateIdleRootArray {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString constructors and destructor)
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// src: f4decomp_symbols.json (BehaviorNameRemappingSingleton::GetRemappedBehaviorName)
namespace BehaviorNameRemappingSingleton {
bool GetRemappedBehaviorName(BSFixedString& arName);
}


// One behavior root to load.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};




// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

// The animation subgraph data of every race.  src: f4decomp_symbols.json (BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData)
class BGSAnimationSubGraphDataSingleton {
public:
    bool RetrieveSubGraphData(uint32_t auiRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arBehaviorRoot, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPaths) const;
};

extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

// A race.  src: PC_PDB_2019 TESForm (iFormID at 0x14)
class TESFileArray;


// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<SubgraphIdentifier>.
struct Unknown_SubGraphArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSScrapArray<BGSBehaviorRootData>.
struct Unknown_RootArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool GetBaseRootForRaceSex(const TESRace& arRace, SEX aeSex, Unknown_RootArray& arRootA);

// Adds the idle roots of the race's base graph and of each subgraph to arRootA; true when any was added.
// src: PC_PDB_2019 0x14019c380
bool CreateIdleRootArray(const TESRace& arRace, SEX aeSex, const Unknown_SubGraphArray& arSubGraphA, Unknown_RootArray& arRootA)
{
    bool result = GetBaseRootForRaceSex(arRace, aeSex, arRootA);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationPathA;
    for (uint32_t i = 0; i < arSubGraphA.base.size; ++i) {
        BSFixedString subBehaviorRoot;
        const SubgraphIdentifier* subGraphs = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
        if (BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->RetrieveSubGraphData(arRace.iFormID, subGraphs[i], subBehaviorRoot, animationPathA)) {
            BSFixedString idleRootName(subBehaviorRoot);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);
            const SubgraphIdentifier* subGraphIds = static_cast<const SubgraphIdentifier*>(arSubGraphA.allocator.data);
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &arRootA.allocator;
            uint32_t index = arRootA.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arRootA.allocator.capacity, sizeof(BGSBehaviorRootData));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<BGSBehaviorRootData*>(arRootA.allocator.data) + index) BGSBehaviorRootData(idleRootName, subBehaviorRoot, subGraphIds[i], false);
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_CreateIdleRootArray

// @f4 0x14019c530  shared/misc/BGSInteractionUtils.cpp:275
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CollectQualifyingIdlesForBehaviors {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's interned string handle, with the members this needs.  src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    unsigned int QLength() const;

    void* pData;
};

// The engine array template, with the members this needs.  src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItem[i].~T();
    }

    void Clear(bool abFreeMemory = true)
    {
        if (data) {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

    template <class A0, class A1>
    unsigned int Add(A0 a0, A1 a1)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (&static_cast<T*>(data)[uiIndex]) T(a0, a1);
        return uiIndex;
    }

    template <class A0, class A1, class A2, class A3>
    unsigned int Add(A0 a0, A1 a1, A2 a2, A3 a3)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (&static_cast<T*>(data)[uiIndex]) T(a0, a1, a2, a3);
        return uiIndex;
    }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;
};

// A scrap-heap array.  src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiInitialSize)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        this->InitialReserve(kFunctor, auiInitialSize, sizeof(T));
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BGSBehaviorRootData)
struct BGSBehaviorRootData
{
    BSFixedString IdleManagerRootToUse;   // 0x0
    BSFixedString BehaviorRootFilename;   // 0x8
    SubgraphIdentifier Identifier;        // 0x10
    bool bFirstPerson;                    // 0x18
};

class TESIdleForm;
class TESIdleManager;

// src: PC_PDB_2019 (CollectQualifyingIdlesHelperData)
struct CollectQualifyingIdlesHelperData
{
    CollectQualifyingIdlesHelperData(const TESIdleForm& arIdleForm, const BSFixedString& arGraph, const BSFixedString& arFilename, const SubgraphIdentifier& arIdentifier)
        : IdentifierC(arIdentifier), GraphForIdentifierC(arGraph), DynamicAnimationFilenameC(arFilename), rIdleFormC(arIdleForm)
    {
    }

    const SubgraphIdentifier IdentifierC;            // 0x0
    const BSFixedString GraphForIdentifierC;         // 0x8
    const BSFixedString DynamicAnimationFilenameC;   // 0x10
    const TESIdleForm& rIdleFormC;                   // 0x18
};

// src: PC_PDB_2019 (TESIdleForm)
class TESIdleForm
{
public:
    unsigned char pad_000[0x10];
    unsigned int iFormFlags;        // 0x10
    unsigned char pad_014[0x44];
    BSFixedString AnimFileName;     // 0x58
};


enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_NONE = 0
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;

// src: PC_PDB_2019 (TESIdleManager)
class TESIdleManager
{
public:
    IDLE_ANIM_ROOT* GetIdleAnimRoot(const char* apName) const;
    static bool CollectActionIdlesForRoot(unsigned int aeAction, const IDLE_ANIM_ROOT& arRoot, const TESObjectREFR* apActionRef, const TESObjectREFR* apActivatedRef, BSScrapArray<const TESIdleForm*>& arIdleA, const EVENT_COLLECT_FILTER* apFilter, bool abIgnoreConditions);
};

namespace BSSubBehaviorUtils {
bool IDValidForSubGraphData(const SubgraphIdentifier& arIdentifier);
}

namespace AnimationSystemUtils {
bool GetDynamicAnimationFilenameForSubgraphOnly(const BSFixedString& arFilename, const unsigned int& arRaceID, const SubgraphIdentifier& arIdentifier, BSFixedString& arOut);
}

// Makes room for a number of further entries.  src: PC_PDB_2019 AllocateSufficient
template <class T, class Allocator>
inline void AllocateSufficient(BSTArray<T, Allocator>& arArray, unsigned int auiNumToAdd)
{
    if (arArray.size + auiNumToAdd > arArray.capacity)
        arArray.SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(&arArray), arArray.capacity, arArray.size + auiNumToAdd, sizeof(T));
}

namespace {

// src: PC_PDB_2019 0x14019c530
bool CollectQualifyingIdlesForBehaviors(const BSScrapArray<BGSBehaviorRootData>& arRootA, const unsigned int& arRaceIDC, DEFAULT_OBJECT eAction, const TESObjectREFR* apActionRef, const TESObjectREFR* apActivatedRef, const EVENT_COLLECT_FILTER* apFilter, bool abIgnoreConditionsC, BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA)
{
    BSScrapArray<BSTTuple<IDLE_ANIM_ROOT*, unsigned int> > idleRootA(arRootA.size);
    for (unsigned int i = 0; i < arRootA.size; ++i)
        idleRootA.Add(BSTSingletonSDMBase_pinstanceS_TESIdleManager->GetIdleAnimRoot(arRootA[i].IdleManagerRootToUse.QString()), i);

    bool bResult = idleRootA.size != 0;
    if (idleRootA.size) {
        BSScrapArray<const TESIdleForm*> collectedRootIdleA(8);
        bResult = idleRootA[0].first && TESIdleManager::CollectActionIdlesForRoot(eAction, *idleRootA[0].first, apActionRef, apActivatedRef, collectedRootIdleA, apFilter, abIgnoreConditionsC);
        AllocateSufficient(arIdleA, 32);
        BSScrapArray<const TESIdleForm*> collectedIdleA(32);
        for (unsigned int j = 0; j < idleRootA.size; ++j) {
            collectedRootIdleA.CopyTo(collectedIdleA);
            if (j) {
                IDLE_ANIM_ROOT* pRoot = idleRootA[j].first;
                if (pRoot)
                    bResult = TESIdleManager::CollectActionIdlesForRoot(eAction, *pRoot, apActionRef, apActivatedRef, collectedIdleA, apFilter, abIgnoreConditionsC) || bResult;
            }
            for (unsigned int k = 0; k < collectedIdleA.size; ++k) {
                const TESIdleForm* pIdle = collectedIdleA[k];
                // Q14: the deleted flag (bit 5) is spelled as a shifted bit test; the game tests it with shr/test.
                if (pIdle && !static_cast<bool>((pIdle->iFormFlags >> 5) & 1)) {
                    BSFixedString matchedFilename(pIdle->AnimFileName);
                    if (!matchedFilename.QLength() || !BSSubBehaviorUtils::IDValidForSubGraphData(arRootA[idleRootA[j].second].Identifier) ||
                        AnimationSystemUtils::GetDynamicAnimationFilenameForSubgraphOnly(collectedIdleA[k]->AnimFileName, arRaceIDC, arRootA[idleRootA[j].second].Identifier, matchedFilename)) {
                        // Q14: Add is given reference argument types so the helper data is built in place from the
                        // originals, as the game does (no BSFixedString copies before the call).
                        arIdleA.Add<const TESIdleForm&, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&>(*collectedIdleA[k], arRootA[idleRootA[j].second].BehaviorRootFilename, matchedFilename, arRootA[idleRootA[j].second].Identifier);
                    }
                }
            }
            collectedIdleA.Clear(false);
        }
    }
    return bResult;
}

}  // namespace
}   // namespace ns_CollectQualifyingIdlesForBehaviors
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14019cba0  shared/misc/BGSInteractionUtils.cpp:343
namespace ns_CreateRootIdleArray {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

namespace BSStringPool {
struct Entry;
}

// A pooled string.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};


// A behavior root to load.  src: PC_PDB_2019 (layout), f4decomp_symbols.json
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier, bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// A BSScrapArray of behavior roots.  src: PC_PDB_2019 (BSScrapArray<BGSBehaviorRootData>)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void AddRoot(const BSFixedString& arRoot, SubgraphIdentifier aIdentifier, bool abFirstPerson)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSBehaviorRootData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            SubgraphIdentifier identifier = aIdentifier;
            new (static_cast<BGSBehaviorRootData*>(pBuffer) + index) BGSBehaviorRootData(arRoot, arRoot, identifier, abFirstPerson);
        }
    }
};

// CreateRootIdleArray (anonymous namespace): adds the project's behavior root, when there is one, and then the idle
// manager root.  src: PC_PDB_2019 0x14019cba0
void CreateRootIdleArray(const char* apIdleManagerRootNameC, const char* apProjectBehaviorRootC, const SubgraphIdentifier& arIdentifierC, bool abFirstPersonC, Unknown_Array& arCreatedRootDataA)
{
    if (apProjectBehaviorRootC) {
        BSFixedString projectRoot(apProjectBehaviorRootC);
        arCreatedRootDataA.AddRoot(projectRoot, arIdentifierC, abFirstPersonC);
    }
    BSFixedString idleManagerRoot(apIdleManagerRootNameC);
    arCreatedRootDataA.AddRoot(idleManagerRoot, arIdentifierC, abFirstPersonC);
}
}   // namespace ns_CreateRootIdleArray

// @f4 0x14019e140  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_InteractionCombatData {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];



// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

namespace AnimationClipDataSingleton {

// The clip and animation data of one animation.  src: PC_PDB_2019 AnimationClipDataSingleton::AnimationClipData
struct AnimationClipData {
    AnimationClipData(const AnimationClipData& aRHS) : pClipData(aRHS.pClipData), pAnimData(aRHS.pAnimData) {}

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
};

}


namespace InteractionUtils {

// One animation usable in a combat interaction.  src: PC_PDB_2019 InteractionUtils::InteractionCombatData
struct InteractionCombatData {
    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& aClipData, const SubgraphIdentifier& aIdentifier,
                          const BSFixedString& aEventName, bool abMotionDriven)
        : ClipData(aClipData), Identifier(aIdentifier), EventName(aEventName), bMotionDriven(abMotionDriven)
    {
    }

    AnimationClipDataSingleton::AnimationClipData ClipData;
    SubgraphIdentifier Identifier;
    BSFixedString EventName;
    bool bMotionDriven;
};

}

static_assert(sizeof(InteractionUtils::InteractionCombatData) == 40, "InteractionCombatData");

// A BSScrapArray<InteractionUtils::InteractionCombatData>.
template <class T>
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x14019e140 (BSTArray<InteractionUtils::InteractionCombatData,BSScrapArrayAllocator>::Add)
    template <class A0, class A1, class A2, class A3>
    uint32_t BSTArray_Add_InteractionCombatData(A0 aP0, A1 aP1, A2 aP2, A3 aP3)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2, aP3);
        }
        return index;
    }
};

template uint32_t Unknown_Array<InteractionUtils::InteractionCombatData>::BSTArray_Add_InteractionCombatData<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    const AnimationClipDataSingleton::AnimationClipData& aP0, const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3);
}   // namespace ns_BSTArray_Add_InteractionCombatData

// @f4 0x14019e200  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_BGSInteractionUtils {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3, class A4>
    uint32_t Add(A1 first, A2 second, A3 third, A4 fourth);
};


// src: PC_PDB_2019
struct BGSBehaviorRootData {
public:
    // src: PC_PDB_2019
    BGSBehaviorRootData(const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, bool);

    uint64_t IdleManagerRootToUse_pData;
    uint64_t BehaviorRootFilename_pData;
    uint64_t Identifier_ulIdentifier;
    uint64_t unk18;
};

// src: PC_PDB_2019 0x14019e200
template <>
template <>
uint32_t BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&, const bool>(const BSFixedString& first, const BSFixedString& second, const SubgraphIdentifier& third, const bool fourth)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(first, second, third, fourth);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInteractionUtils

// @f4 0x14019e340  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_BGSInteractionUtils_3 {

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};


// A behavior graph root and the idle manager root that goes with it.  src: PC_PDB_2019 BGSBehaviorRootData
class BGSBehaviorRootData {
public:
    BGSBehaviorRootData(const BSFixedString& arIdleManagerRoot, const BSFixedString& arBehaviorRoot, const SubgraphIdentifier& arIdentifier,
                        bool abFirstPerson);

    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    SubgraphIdentifier Identifier;
    bool bFirstPerson;
};

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::Add<const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>.
    // src: PC_PDB_2019 0x14019e340
    uint32_t BSTArray_Add_BGSInteractionUtils_2(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3);

    void ConstructItem(uint32_t index, const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, bool aP3)
    {
        new (static_cast<BGSBehaviorRootData*>(data) + index) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
    }
};

uint32_t Unknown_Array::BSTArray_Add_BGSInteractionUtils_2(const BSFixedString& aP0, const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSBehaviorRootData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0, aP1, aP2, aP3);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSInteractionUtils_3

// @f4 0x14019eb30  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_InteractionCombatData {
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        const class ClipGeneratorData* pClipData;
        const class BoundAnimationData* pAnimData;
    };
};

namespace InteractionUtils {
struct InteractionCombatData {
    AnimationClipDataSingleton::AnimationClipData clip;
    SubgraphIdentifier subgraph;
    BSFixedString event;
    bool firstPerson;

    InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData& clipData,
                          const SubgraphIdentifier& id, const BSFixedString& eventName, bool first)
        : clip(clipData), subgraph(id), event(eventName), firstPerson(first) {}
};
}

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019eb30
void BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>::ConstructItems<
    const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(
    unsigned aiStartIndex, unsigned aiCount, const AnimationClipDataSingleton::AnimationClipData& aP0,
    const SubgraphIdentifier& aP1, const BSFixedString& aP2, bool aP3)
{
    InteractionUtils::InteractionCombatData* next = static_cast<InteractionUtils::InteractionCombatData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InteractionUtils::InteractionCombatData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_InteractionCombatData

// @f4 0x14019ee20  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_CollectQualifyingIdlesHelperData {
class TESIdleForm;
class BSFixedString {
    const void* pData;
public:
    BSFixedString(const BSFixedString&);
};
struct CollectQualifyingIdlesHelperData {
    SubgraphIdentifier identifier;
    BSFixedString graph, event;
    const TESIdleForm* idle;
    CollectQualifyingIdlesHelperData(const TESIdleForm& form, const BSFixedString& graphName,
        const BSFixedString& eventName, const SubgraphIdentifier& id)
        : identifier(id), graph(graphName), event(eventName), idle(&form) {}
};

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ee20
void BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>::ConstructItems<
    const TESIdleForm&, const BSFixedString&, const BSFixedString&, const SubgraphIdentifier&>(
    unsigned aiStartIndex, unsigned aiCount, const TESIdleForm& aP0,
    const BSFixedString& aP1, const BSFixedString& aP2, const SubgraphIdentifier& aP3)
{
    CollectQualifyingIdlesHelperData* next = static_cast<CollectQualifyingIdlesHelperData*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CollectQualifyingIdlesHelperData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_CollectQualifyingIdlesHelperData

// @f4 0x142b594a0
// src: PC_PDB_2019 0x1429aecb0: fFurnitureCurbHeightPerc. One definition, two functions: its dynamic initializer 0x1429aecb0 and its atexit
// destructor 0x142b594a0.
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);

// @f4 0x142b594e0
// src: PC_PDB_2019 0x1429aed20: fFurnitureUprightAngle. One definition, two functions: its dynamic initializer 0x1429aed20 and its atexit
// destructor 0x142b594e0.
SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
