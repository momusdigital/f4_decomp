// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "NiPoint4.h"
#include "OBJ_REFR.h"
#include <new>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <atomic>
#include "shared/ArrayCount.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "SEX.h"
#include "NiPoint3A.h"
#include "shared/FixedString.h"
#include "fields/TESFurniture.h"
#include "types/ScrapHeap.h"
#include "types/TESRace.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BGSKeyword.h"
#include "types/hkRefCountedProperties.h"
#include "types/CollectQualifyingIdlesHelperData.h"
#include "IKeywordFormBase.h"
#include "types/BGSBehaviorRootData.h"
#include "enums/BSContainer.h"
#include "types/BGSAnimationSubGraphDataSingleton.h"

// @f4 0x140198cb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInteractionUtils_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInteractionUtils_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInteractionUtils_lambda_3917b636_operator_call

// @f4 0x140198d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInteractionUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInteractionUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInteractionUtils_lambda_4b841932_operator_call

// @f4 0x140198d70  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSInteractionUtils_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140198dd0  bsmain/Setting.h:728
namespace ns_BGSInteractionUtils_lambda_8070c6ed_operator_call {
// BGSInteractionUtils_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t BGSInteractionUtils_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSInteractionUtils_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInteractionUtils_lambda_8070c6ed_operator_call

// @f4 0x140198e10  shared/misc/BGSInteractionUtils.cpp:360
namespace ns_InteractionUtils_InteractionData_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t InteractionUtils_InteractionData_ctor(uint64_t self, uint64_t arIdleToPlayC, uint64_t arDynamicAnimationFilenameC, const SubgraphIdentifier* arIdentifierC)
{
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((self + 0x18));
    const uint64_t value5 = arIdentifierC->ulIdentifier;
    *reinterpret_cast<uint64_t*>(self + 0x20) = value5;
    BSFixedString_ctor_2(self + 0x28, arDynamicAnimationFilenameC);
    *reinterpret_cast<uint64_t*>(self + 0x30) = arIdleToPlayC;
    return self;
}
}   // namespace ns_InteractionUtils_InteractionData_ctor

// @f4 0x140199d70  shared/misc/BGSInteractionUtils.cpp:600
namespace ns_InteractionUtils_InteractionCombatData_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct InteractionCombatData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" InteractionCombatData* InteractionUtils_InteractionCombatData_ctor(InteractionCombatData* self, const uint64_t* arClipData, const uint64_t* arIdentifier, const void* arEventName, bool abMotionDriven)
{
    self->unk00 = arClipData[0];
    self->unk08 = arClipData[1];
    self->unk10 = arIdentifier[0];
    BSFixedString_ctor_2(&self->unk18, arEventName);
    self->unk20 = abMotionDriven;
    return self;
}
}   // namespace ns_InteractionUtils_InteractionCombatData_ctor

// @f4 0x140199dc0  shared/misc/BGSInteractionUtils.cpp:611
namespace ns_InteractionUtils_CollectCombatData_IKeywordFormBase {
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t) throw();
void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSScrapArrayAllocator_Deallocate(void*) throw();
void CollectQualifyingSubgraphsForRaceHelper(uint32_t, int, int, void*, void*, void*) throw();
bool CreateIdleRootArray(void*, uint32_t, void*, void*) throw();
void AnimationEventLookupSingleton_ForEachImportantEventData(void*, void*) throw();
void IAnimationEventDataForEachFunctor_dtor(void*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

template <typename T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t initialCapacity) {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray() throw() {
        if (data) {
            T* p = static_cast<T*>(data);
            if (size) {
                uint64_t count = size;
                do {
                    p->~T();
                    ++p;
                    --count;
                } while (count);
            }
            BSScrapArrayAllocator_Deallocate(static_cast<BSScrapArrayAllocator*>(this));
            size = 0;
        }
        BSTArrayBase_dtor(static_cast<BSTArrayBase*>(this));
    }

    void Reserve(uint32_t newCapacity) {
        if (newCapacity > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            BSTArrayBase_SetAllocSize(static_cast<BSTArrayBase*>(this), &functor, capacity, newCapacity, sizeof(T));
        }
    }
};

struct Entry {
    BSFixedString str1;
    BSFixedString str2;
    void* ptr;
    uint64_t unk18;
};

struct OutEntry {
    uint64_t data[5];
};

struct InteractionCombatDataCollectFunctor {
    virtual void Run() {}
    void* ptr;
    void* out;
    bool found;
};


bool InteractionUtils_CollectCombatData_IKeywordFormBase(TESRace* arRace, uint32_t aeSex, void* apActor, void* arWeaponA, BSScrapArray<OutEntry>* arCombatData)
{
    bool result = false;
    BSScrapArray<void*> subGraphIDA(0x10);
    BSScrapArray<Entry> rootDataA(0x10);

    CollectQualifyingSubgraphsForRaceHelper(arRace->iFormID, 1, 0, apActor, arWeaponA, &subGraphIDA);
    if (CreateIdleRootArray(arRace, aeSex, &subGraphIDA, &rootDataA)) {
        arCombatData->Reserve(arCombatData->size + 0x20);
        for (uint32_t i = 0; i < rootDataA.size; ++i) {
            Entry& entry = static_cast<Entry*>(rootDataA.data)[i];
            InteractionCombatDataCollectFunctor collectFunctor;
            collectFunctor.ptr = entry.ptr;
            collectFunctor.out = arCombatData;
            collectFunctor.found = false;
            AnimationEventLookupSingleton_ForEachImportantEventData(&entry.str2, &collectFunctor);
            result = collectFunctor.found || result;
            IAnimationEventDataForEachFunctor_dtor(&collectFunctor);
        }
    }
    return result;
}
}   // namespace ns_InteractionUtils_CollectCombatData_IKeywordFormBase

// @f4 0x14019b1c0  shared/misc/BGSInteractionUtils.cpp:980
namespace ns_InteractionUtils_GetAllAvailableEntryPoints {
struct StopEntry32
{
    char bytes[0x20];
};

struct StopFormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    StopEntry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct TESObjectREFR
{
    char pad00[0xe0];
    StopFormPart* data_pObjectReference;
};

struct StopResultInfo
{
    char pad00[0x18];
    int found;
};

struct StopVisitContext
{
    void* first;
    TESObjectREFR* owner;
    void* second;
    int value;
    StopResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool TESObjectREFR_IsFurniture(TESObjectREFR* owner);
bool TESFurniture_IsFirstOnly(TESObjectREFR* owner);
bool TESFurniture_GetMarkerEnabled(StopFormPart* form, unsigned int index);
int CollectMarkerDataFunctor_operator_call(StopVisitContext* ctx, unsigned int index, StopEntry32* entry);

static inline StopFormPart* GetForm(TESObjectREFR* owner)
{
    return TESObjectREFR_IsFurniture(owner) ? owner->data_pObjectReference : 0;
}

static inline bool HasType(StopFormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool InteractionUtils_GetAllAvailableEntryPoints(void* arInteractingObject, void* arInteractingRace, int aInteractingSex, bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR* arInteractionObject, StopResultInfo* arMarkerDataA)
{
    StopVisitContext functor;
    functor.first = arInteractingObject;
    functor.owner = arInteractionObject;
    functor.second = arInteractingRace;
    functor.value = aInteractingSex;
    functor.result = arMarkerDataA;
    functor.option = abCollideWithPlayer;
    functor.stop = true;
    StopFormPart* current = GetForm(arInteractionObject);
    functor.active = abForPlayer && current && TESFurniture_IsFirstOnly(arInteractionObject);

    StopFormPart* form = arInteractionObject->data_pObjectReference;
    if (!HasType(arInteractionObject->data_pObjectReference, 0x2a) && !HasType(arInteractionObject->data_pObjectReference, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (TESFurniture_GetMarkerEnabled(form, i))
            status = CollectMarkerDataFunctor_operator_call(&functor, i, &form->entries[i]);
        ++i;
    }
    return arMarkerDataA->found ? true : false;
}
}   // namespace ns_InteractionUtils_GetAllAvailableEntryPoints

// @f4 0x14019b2d0  shared/misc/BGSInteractionUtils.cpp:1006
namespace ns_InteractionUtils_GetAllAvailableExitPoints {
struct Entry32
{
    char bytes[0x20];
};

struct FormPart
{
    char pad00[0x1a];
    unsigned char formType;
    char pad1b[0x188 - 0x1b];
    Entry32* entries;
    unsigned int capacity;
    unsigned int pad194;
    unsigned int count;
};

struct TESObjectREFR
{
    char pad00[0xe0];
    FormPart* data_pObjectReference;
};

struct ResultInfo
{
    char pad00[0x18];
    int found;
};

struct VisitContext
{
    void* first;
    TESObjectREFR* owner;
    void* second;
    int value;
    ResultInfo* result;
    bool active;
    bool option;
    bool stop;
};

bool TESObjectREFR_IsFurniture(TESObjectREFR* owner);
bool TESFurniture_IsFirstOnly(TESObjectREFR* owner);
bool TESFurniture_GetMarkerEnabled(FormPart* form, unsigned int index);
int CollectMarkerDataFunctor_operator_call(VisitContext* ctx, unsigned int index, Entry32* entry);

static inline FormPart* GetForm(TESObjectREFR* owner)
{
    return TESObjectREFR_IsFurniture(owner) ? owner->data_pObjectReference : 0;
}

static inline bool HasType(FormPart* form, unsigned char type)
{
    return form && form->formType == type;
}

bool InteractionUtils_GetAllAvailableExitPoints(void* arInteractingObject, void* arInteractingRace, int aInteractingSex, bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR* arInteractionObject, ResultInfo* arMarkerDataA)
{
    VisitContext functor;
    functor.first = arInteractingObject;
    functor.owner = arInteractionObject;
    functor.second = arInteractingRace;
    functor.value = aInteractingSex;
    functor.result = arMarkerDataA;
    functor.option = abCollideWithPlayer;
    functor.stop = false;
    FormPart* current = GetForm(arInteractionObject);
    functor.active = abForPlayer && current && TESFurniture_IsFirstOnly(arInteractionObject);

    FormPart* form = arInteractionObject->data_pObjectReference;
    if (!HasType(arInteractionObject->data_pObjectReference, 0x2a) && !HasType(arInteractionObject->data_pObjectReference, 0x37))
        return false;

    // Visit each enabled entry until the visitor stops returning 1.
    int status = 1;
    unsigned int i = 0;
    while (status == 1 && i < form->count)
    {
        if (TESFurniture_GetMarkerEnabled(form, i))
            status = CollectMarkerDataFunctor_operator_call(&functor, i, &form->entries[i]);
        ++i;
    }
    return arMarkerDataA->found ? true : false;
}
}   // namespace ns_InteractionUtils_GetAllAvailableExitPoints

// @f4 0x14019b3e0  shared/misc/BGSInteractionUtils.cpp:1393
namespace ns_InteractionUtils_CollectQualifyingSubgraphsForRace {

extern unsigned char CollectQualifyingSubgraphsForRaceHelper(unsigned int, unsigned int, unsigned char,
                                  const void*, const void*, const void*);

unsigned char InteractionUtils_CollectQualifyingSubgraphsForRace(const TESRace& arRace, unsigned int aeRole,
                          bool abFirst, const IKeywordFormBase* apActor,
                          const void* arTargetA, const void* arSubGraphA)
{
    return CollectQualifyingSubgraphsForRaceHelper(arRace.iFormID, aeRole, abFirst, apActor, arTargetA, arSubGraphA);
}
}   // namespace ns_InteractionUtils_CollectQualifyingSubgraphsForRace

// @f4 0x14019b3f0  shared/misc/BGSInteractionUtils.cpp:1158
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_GetFurnitureExitTranslation_BGSInteractionUtils {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern void BSTArrayBase_ctor(BSTArrayBase*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator*) throw();

template<class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(T));
    }
    __forceinline ~BSScrapArray() throw() {
        if (data) {
            T* item = static_cast<T*>(data);
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
    void* clip;
    void* animation;
    float playbackParameters[3];
    ~UtilsClipData() throw();
};
}

struct EVENT_COLLECT_FILTER {
    unsigned __int64 flags;
    EVENT_COLLECT_FILTER() throw();
};
class TESBoundObject;
struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR {
public:
    char referenceState[0xc0];
    OBJ_REFR data;
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    bool IsFurniture() const throw();
    float GetScale() const throw();
};
namespace InteractionUtils {
struct InteractionData {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clips;
    unsigned __int64 subgraph;
    BSFixedString event;
    const void* idle;
    ~InteractionData() throw() { BSFixedString_dtor(&event); }
};
}
extern const NiPoint3 NiPoint3_ZERO;
extern bool TESFurniture_IsFirstOnly(const TESObjectREFR&) throw();
extern bool InteractionUtils_CollectInteractionData(const TESRace&, SEX, bool, int, unsigned, const TESObjectREFR*, const TESObjectREFR&,
                          const EVENT_COLLECT_FILTER*, BSScrapArray<InteractionUtils::InteractionData>&) throw();
extern bool AnimationSystemUtils_GetAnimationEndpoint(float, const BSScrapArray<AnimationSystemUtils::UtilsClipData>&, NiPoint3&, NiPoint3&,
                          float&, NiPoint3&, NiPoint3&, NiPoint3&, NiPoint3&) throw();
namespace InteractionUtils {
// src: PC_PDB_2019 0x14019b3f0
bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace,
                                 SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef,
                                 NiPoint3& arTranslationOUT) {
    bool result = false;
    BSScrapArray<InteractionData> exitData(9);
    TESBoundObject* furniture = arInteractionRef.IsFurniture() ? arInteractionRef.GetObjectReference() : 0;
    if (furniture) {
        EVENT_COLLECT_FILTER filter;
        InteractionUtils_CollectInteractionData(arInteractingRace, aInteractingSex, abForPlayer && furniture && TESFurniture_IsFirstOnly(arInteractionRef),
                      BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 0x8b, &arInteractingRef, arInteractionRef, &filter, exitData);
        if (exitData.size) {
            NiPoint3 endRotation(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            NiPoint3 startVelocity(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            NiPoint3 endVelocity(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            NiPoint3 startRotationSpeed(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            NiPoint3 endRotationSpeed(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            float fendTime = 0.0f;
            if (AnimationSystemUtils_GetAnimationEndpoint(arInteractingRef.GetScale(), static_cast<InteractionData*>(exitData.data)->clips,
                              arTranslationOUT, endRotation, fendTime, startVelocity, endVelocity,
                              startRotationSpeed, endRotationSpeed))
                result = true;
        }
    }
    return result;
}
}
}   // namespace ns_InteractionUtils_GetFurnitureExitTranslation_BGSInteractionUtils
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14019b650  shared/misc/BGSInteractionUtils.cpp:1198
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_GetFurnitureExitPosition_BGSInteractionUtils {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14000a490 (the point product); src: PDB 1.10.155 (class, the entry array, the point product
// and its parameter; the size, 0x30)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[1].v.x * pt.y;
        kResult.x += m_pEntry[0].v.x * pt.x;
        kResult.x += m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x;
        kResult.y += m_pEntry[1].v.y * pt.y;
        kResult.y += m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x;
        kResult.z += m_pEntry[1].v.z * pt.y;
        kResult.z += m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};


// src: PDB 1.10.155 (enumeration and its enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

class TESRace;
class TESObjectCELL;
class BGSInventoryList;

// src: PDB 1.10.155 (class, members pParentCell to bPredestroyed at their offsets, GetScale and GetOrientation
// with its parameter, the size, 0x110; the bases region and the smart pointer are gaps named by their offset); a
// private stand-in of the flag-only kit class, which does not declare the two accessors
class TESObjectREFR
{
public:
    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    unsigned char unknown000[0xb8];
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
    LOADED_REF_DATA* pLoadedData;   // f0
    BGSInventoryList* pInventoryList;  // f8
    unsigned char unknown100[0x8];
    unsigned short usRefScale;      // 108
    unsigned char eModelState;      // 10a
    bool bPredestroyed;             // 10b
    unsigned char unknown10c[0x4];
};

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019b3f0
    bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef, NiPoint3& arPositionOUT);

    // src: PC_PDB_2019 0x14019b650
    bool GetFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESObjectREFR& arInteractionRef, NiPoint3& arPositionOUT)
    {
        NiPoint3 exitTranslation;
        if (GetFurnitureExitTranslation(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, arInteractionRef, exitTranslation))
        {
            exitTranslation *= arInteractingRef.GetScale();
            NiMatrix3 myrotation;
            arInteractingRef.GetOrientation(myrotation);
            exitTranslation = myrotation * exitTranslation + arInteractingRef.data.Location;
            arPositionOUT = exitTranslation;
            return true;
        }
        return false;
    }
}
}   // namespace ns_InteractionUtils_GetFurnitureExitPosition_BGSInteractionUtils
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14019bd80  shared/misc/BGSInteractionUtils.cpp:1323
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_InteractionUtils_GetFurnitureExitPosition_TESFurniture {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x14000a490 (the point product); src: PDB 1.10.155 (class, the entry array, the point product
// and its parameter; the size, 0x30)
class NiMatrix3
{
public:
    NiPoint3 operator*(const NiPoint3& pt) const
    {
        NiPoint3 kResult;
        kResult.x = m_pEntry[1].v.x * pt.y;
        kResult.x += m_pEntry[0].v.x * pt.x;
        kResult.x += m_pEntry[2].v.x * pt.z;
        kResult.y = m_pEntry[0].v.y * pt.x;
        kResult.y += m_pEntry[1].v.y * pt.y;
        kResult.y += m_pEntry[2].v.y * pt.z;
        kResult.z = m_pEntry[0].v.z * pt.x;
        kResult.z += m_pEntry[1].v.z * pt.y;
        kResult.z += m_pEntry[2].v.z * pt.z;
        return kResult;
    }

    NiPoint4 m_pEntry[3];
};


// src: PDB 1.10.155 (enumeration and its enumerators)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

class TESRace;
class TESObjectCELL;
class BGSInventoryList;

// src: PDB 1.10.155 (class, members pParentCell to bPredestroyed at their offsets, GetScale and GetOrientation
// with its parameter, the size, 0x110; the bases region and the smart pointer are gaps named by their offset); a
// private stand-in of the flag-only kit class, which does not declare the two accessors
class TESObjectREFR
{
public:
    float GetScale() const;
    NiMatrix3& GetOrientation(NiMatrix3& arRot) const;

    unsigned char unknown000[0xb8];
    TESObjectCELL* pParentCell;     // b8
    OBJ_REFR data;                  // c0
    LOADED_REF_DATA* pLoadedData;   // f0
    BGSInventoryList* pInventoryList;  // f8
    unsigned char unknown100[0x8];
    unsigned short usRefScale;      // 108
    unsigned char eModelState;      // 10a
    bool bPredestroyed;             // 10b
    unsigned char unknown10c[0x4];
};

class TESFurniture;

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019bb20
    bool GetFurnitureExitTranslation(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture, NiPoint3& arPositionOUT);

    // src: PC_PDB_2019 0x14019bd80
    bool GetFurnitureExitPosition(const TESObjectREFR& arInteractingRef, const TESRace& arInteractingRace, SEX aInteractingSex, bool abForPlayer, TESFurniture& arFurniture, NiPoint3& arPositionOUT)
    {
        NiPoint3 exitTranslation;
        if (GetFurnitureExitTranslation(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, arFurniture, exitTranslation))
        {
            exitTranslation *= arInteractingRef.GetScale();
            NiMatrix3 myrotation;
            arInteractingRef.GetOrientation(myrotation);
            exitTranslation = myrotation * exitTranslation + arInteractingRef.data.Location;
            arPositionOUT = exitTranslation;
            return true;
        }
        return false;
    }
}
}   // namespace ns_InteractionUtils_GetFurnitureExitPosition_TESFurniture
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14019bee0  shared/misc/BGSInteractionUtils.cpp:1399
extern void* PassengerMountKeywordDO_SC_pForm;

void* InteractionUtils_GetPassengerMountKeyword()
{
    return PassengerMountKeywordDO_SC_pForm;
}

// @f4 0x14019bef0  shared/misc/BGSInteractionUtils.cpp:1405
extern void* GunnerSeatKeywordDO_SC_pForm;

void* InteractionUtils_GetGunnerSeatKeyword()
{
    return GunnerSeatKeywordDO_SC_pForm;
}

// @f4 0x14019bf00  shared/misc/BGSInteractionUtils.cpp:1411
extern void* PassengerSeatKeywordDO_SC_pForm;

void* InteractionUtils_GetPassengerSeatKeyword()
{
    return PassengerSeatKeywordDO_SC_pForm;
}

// @f4 0x14019bf10  shared/misc/BGSInteractionUtils.cpp:1417
// A global singleton pointer.
extern void* VehicleLinkedRefKeywordDO_SC_pForm;

// Returns the singleton stored at VehicleLinkedRefKeywordDO_SC_pForm.
void* InteractionUtils_GetVehicleLinkedRefKeyword()
{
    return VehicleLinkedRefKeywordDO_SC_pForm;
}

// @f4 0x14019bf20  shared/misc/BGSInteractionUtils.cpp:1423
extern void* FurnitureAllowExitThroughGeometryDO_SC_pForm;

void* InteractionUtils_GetFurnitureAllowExitThroughGeometryKeyword()
{
    return FurnitureAllowExitThroughGeometryDO_SC_pForm;
}

// @f4 0x14019bf30  shared/misc/BGSInteractionUtils.cpp:1429
struct UnknownData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

extern UnknownData* FurnitureAllowEnterThroughGeometryDO_SC_pForm;

UnknownData* InteractionUtils_GetFurnitureAllowEnterThroughGeometryKeyword()
{
    UnknownData* object = FurnitureAllowEnterThroughGeometryDO_SC_pForm;
    if (object != NULL && object->unknown01a == 4)
        return object;
    return NULL;
}

// @f4 0x14019bf50  shared/misc/BGSInteractionUtils.cpp:1435
extern void* CutNavmeshWhenLandedKeywordDO_SC_pForm;

void* InteractionUtils_GetCutNavmeshWhenLandedKeyword()
{
    return CutNavmeshWhenLandedKeywordDO_SC_pForm;
}

// @f4 0x14019bf60  shared/misc/BGSInteractionUtils.cpp:1441
extern char* StayInFurnitureOnDeathKeywordDO_SC_pForm;

char* InteractionUtils_GetStayInFurnitureOnDeathKeyword()
{
	char* pObject = StayInFurnitureOnDeathKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x14019bf80  shared/misc/BGSInteractionUtils.cpp:1448
namespace ns_InteractionUtils_QUprightAngleCosine {
extern float UprightAngleCosine;

float InteractionUtils_QUprightAngleCosine()
{
    return UprightAngleCosine;
}
}   // namespace ns_InteractionUtils_QUprightAngleCosine

// @f4 0x14019bf90  shared/misc/BGSInteractionUtils.cpp:1458
extern float fFurnitureUprightAngle_uValue_str;
extern float UprightAngleCosine;
void BSFurnitureMarkerUtils_InitSDM();

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void InitializeFurnitureAngleAndNames()
{
    const float degreesToRadians = 0.01745329252f;
    UprightAngleCosine = cosf((fFurnitureUprightAngle_uValue_str + 0.001f) * degreesToRadians);
    BSFurnitureMarkerUtils_InitSDM();
}

// @f4 0x14019bfd0  shared/misc/BGSInteractionUtils.cpp:1465
// Does nothing (an empty override or callback).
void InteractionUtils_KillSDM()
{
}

// @f4 0x14019bfe0  shared/misc/BGSInteractionUtils.cpp:107
namespace ns_CalculateUprightAngleCosine {
extern float fFurnitureUprightAngle_uValue_str;
extern float UprightAngleCosine;

// src: the fFurnitureUprightAngle setting supplies the angle in degrees.
void UpdateFurnitureUprightCosine()
{
    const float degreesToRadians = 0.01745329252f;
    UprightAngleCosine = cosf((fFurnitureUprightAngle_uValue_str + 0.001f) * degreesToRadians);
}
}   // namespace ns_CalculateUprightAngleCosine

// @f4 0x14019c020  shared/misc/BGSInteractionUtils.cpp:115
void CompareArraysIgnoreOrder_BGSKeyword_BSScrapArrayAllocator_8();

void CollectEqualityCheckFunctor(void)
{
    CompareArraysIgnoreOrder_BGSKeyword_BSScrapArrayAllocator_8();
    return;
}

// @f4 0x14019c030  shared/misc/BGSInteractionUtils.cpp:205
namespace ns_CollectQualifyingSubgraphsForRaceHelper {
struct AnimationGraphManager;
struct SubgraphFilter;
struct SubgraphProperties;
struct ScrapHeap;

template <class Entry>
struct ScrapAllocator
{
    ScrapHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

template <class Entry>
struct ScrapArray
{
    ScrapAllocator<Entry> allocator;
    uint32_t count;
};

struct CollectedSubgraph
{
    ScrapArray<FixedString> conditions;
    FixedString name;
    SubgraphProperties* properties;
};

struct CollectSubgraphs
{
    const void* vtable;
    SubgraphFilter* filter;
    ScrapArray<FixedString> names;
    SubgraphProperties* properties;
    ScrapArray<FixedString>* output;
    ScrapArray<CollectedSubgraph> collected;
    uint32_t matchedGraphs;
    bool found;
};

extern AnimationGraphManager* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;

void CollectQualifyingSubgraphsFunctor_ctor(CollectSubgraphs* collector, SubgraphFilter* filter,
                   SubgraphProperties* properties, ScrapArray<FixedString>* output);
void BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_Role(AnimationGraphManager* manager, uint32_t graphId, uint32_t* flags,
                   bool includeInactive, CollectSubgraphs* collector);
void AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(ScrapArray<FixedString>* output, const FixedString& name);
void BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_dtor(ScrapArray<CollectedSubgraph>* collected);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator<FixedString>* allocator);
void BSTArrayBase_dtor(uint32_t* count);

bool CollectQualifyingSubgraphsForRaceHelper(uint32_t auiRaceID, uint32_t aeRole, bool abFirst, SubgraphFilter* apActor,
                   SubgraphProperties* arTargetA, ScrapArray<FixedString>* arSubGraphA)
{
    CollectSubgraphs mycollectFunctor;
    CollectQualifyingSubgraphsFunctor_ctor(&mycollectFunctor, apActor, arTargetA, arSubGraphA);
    BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_Role(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, auiRaceID, &aeRole, abFirst, &mycollectFunctor);

    for (uint32_t index = 0; index < mycollectFunctor.collected.count; ++index)
        AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(mycollectFunctor.output, mycollectFunctor.collected.allocator.entries[index].name);

    const bool found = mycollectFunctor.found;
    BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_dtor(&mycollectFunctor.collected);
    if (mycollectFunctor.names.allocator.entries)
    {
        BSScrapArrayAllocator_Deallocate(&mycollectFunctor.names.allocator);
        mycollectFunctor.names.count = 0;
    }
    BSTArrayBase_dtor(&mycollectFunctor.names.count);
    return found;
}
}   // namespace ns_CollectQualifyingSubgraphsForRaceHelper

// @f4 0x14019c9d0  shared/misc/BGSInteractionUtils.cpp:312
namespace ns_CreateInteractionDataForIdles {
// src: PC_PDB_2019 0x14019c9d0 (function name, parameters and locals)
// src: PDB 1.10.155 (stand-in types and their members)

// The empty string the string helpers fall back to.
extern const char str_empty[];

// src: PDB 1.10.155 - the animation event name of an idle form, at 0x50.
struct TESIdleForm
{
    unsigned char unknown[0x50];
    BSFixedString animationEventName;   // 0x50
};

// src: PDB 1.10.155 - one idle that qualified, with the pieces the interaction data needs.
struct CollectQualifyingIdlesHelperData
{
    SubgraphIdentifier subgraphIdentifier;   // 0x00
    BSFixedString eventName;                 // 0x08
    BSFixedString animationName;             // 0x10
    TESIdleForm* pIdleForm;                  // 0x18
};

// src: PDB 1.10.155 - the interaction data of one idle.
struct InteractionData
{
    unsigned char data[0x38];
};

// src: PDB 1.10.155 - BSScrapArray<T> = the scrap heap allocator plus the element count.
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    T* pBuffer() const { return static_cast<T*>(BSScrapArrayAllocator::data); }
    T& operator[](uint32_t auiIndex) { return pBuffer()[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return pBuffer()[auiIndex]; }
};

// src: PDB 1.10.155 - the fixed-length string the path helpers fill in: a 260 character buffer,
// the pointer to the part in use and its length. 16 byte aligned, the way the helpers expect it.
struct __declspec(align(16)) BSStaticStringT_260;

// src: PC_PDB_2019 0x14003b0a0 - BSStringT<char,260,FixedLengthMemoryManagementPol>::Set
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(BSStaticStringT_260* apString, const char* apText, unsigned __int64 auiMaxLen);

struct __declspec(align(16)) BSStaticStringT_260
{
    char sBuffer[0x104];       // 0x000
    char* pString;            // 0x108
    unsigned short sLen;      // 0x110
    unsigned short sMaxLen;   // 0x112

    BSStaticStringT_260() : pString(nullptr), sLen(0), sMaxLen(0) {}
    void Clear()
    {
        pString = nullptr;
        sLen = 0;
        sMaxLen = 0;
    }
    void Set(const char* apText, unsigned __int64 auiMaxLen) { BSStringT_char_260_FixedLengthMemoryManagementPol_Set(this, apText, auiMaxLen); }
    const char* QString() const { return pString ? pString : str_empty; }
};

// src: PC_PDB_2019 0x141b41ca0 - BSFixedString::BSFixedString
void BSFixedString_ctor(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41d40 - BSFixedString::BSFixedString(const char*)
BSFixedString* BSFixedString_ctor_char(BSFixedString* apString, const char* apText);
// src: PC_PDB_2019 0x141b41e60 - BSFixedString::~BSFixedString
void BSFixedString_dtor(BSFixedString* apString);
// src: PC_PDB_2019 0x141b41fe0 - BSFixedString::QString
const char* BSFixedString_QString(const BSFixedString* apString);
// src: PC_PDB_2019 0x14002aec0 - AnimationEventLookupSingleton::GetClipGeneratorForEvent
bool AnimationEventLookupSingleton_GetClipGeneratorForEvent(const BSFixedString* apEventName, const BSFixedString* apIdleName, BSFixedString* apClipGeneratorName);
// src: PC_PDB_2019 0x14019e3e0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Add
uint32_t BSTArray_Add_InteractionData(BSScrapArray<InteractionData>* apArray, const TESIdleForm* apIdleForm,
                      const BSFixedString* apAnimationName, const SubgraphIdentifier* apSubgraphIdentifier);
// src: PC_PDB_2019 0x1401a23f0 - BSTArray<InteractionData,BSScrapArrayAllocator>::Remove
void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove(BSScrapArray<InteractionData>* apArray, uint32_t auiIndex, uint32_t auiCount);
// src: PC_PDB_2019 0x140801950 - AnimationSystemUtils::CreateAnimationClipInfoFromStoredData
bool AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(const SubgraphIdentifier* apSubgraphIdentifier, const BSFixedString* apClipGeneratorName,
                   const BSFixedString* apAnimationName, InteractionData* apInteractionData);
// src: PC_PDB_2019 0x141b458a0 - FilePathUtilities::SplitExt
bool FilePathUtilities_SplitExt(const char* apPath, BSStaticStringT_260* apFile, BSStaticStringT_260* apExt);

// src: PC_PDB_2019 0x14019c9d0
namespace
{
    bool CreateInteractionDataForIdles(const BSScrapArray<CollectQualifyingIdlesHelperData>& arIdleA,
                                       BSScrapArray<InteractionData>& arEntryDataA)
    {
        bool bResult = false;
        for (uint32_t i = 0; i < arIdleA.size; ++i)
        {
            BSFixedString clipGeneratorName;
            BSFixedString_ctor(&clipGeneratorName);
            const TESIdleForm* pIdleForm = arIdleA[i].pIdleForm;
            if (AnimationEventLookupSingleton_GetClipGeneratorForEvent(&arIdleA[i].eventName, &pIdleForm->animationEventName, &clipGeneratorName))
            {
                uint32_t uiIndex = BSTArray_Add_InteractionData(&arEntryDataA, arIdleA[i].pIdleForm, &arIdleA[i].animationName,
                                                 &arIdleA[i].subgraphIdentifier);

                const char* pAnimName = BSFixedString_QString(&arIdleA[i].animationName);
                BSStaticStringT_260 animName;
                animName.Set(pAnimName, 0);

                BSStaticStringT_260 temp;
                FilePathUtilities_SplitExt(animName.QString(), &animName, &temp);

                BSFixedString animClipName;
                bool bFailed = !AnimationSystemUtils_CreateAnimationClipInfoFromStoredData(&arIdleA[i].subgraphIdentifier, &clipGeneratorName,
                                              BSFixedString_ctor_char(&animClipName, animName.QString()),
                                              &arEntryDataA[uiIndex]);
                BSFixedString_dtor(&animClipName);
                if (bFailed)
                    BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove(&arEntryDataA, uiIndex, 1);
                else
                    bResult = true;
            }
            BSFixedString_dtor(&clipGeneratorName);
        }
        return bResult;
    }
}
}   // namespace ns_CreateInteractionDataForIdles

// @f4 0x14019ccf0  shared/misc/BGSInteractionUtils.cpp:375
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
unsigned char CreateIdleRootArray(__int64, int, __int64, __int64);
unsigned char CollectQualifyingIdlesForBehaviors(__int64, __int64, int, __int64, __int64, __int64, unsigned char, __int64);
bool CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void BSFixedString_dtor(__int64);

int GetIdlesAndCreateInteractionData(__int64 arRace, int aeSex, int auiAction, __int64 apActionRefr, __int64 apInteractionRefr, __int64 apFilter, __int64 arSubGraphIDA, __int64 arEntryDataA)
{
    struct { __int64 q[11]; } lframe;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1014;
    unsigned int v1015;
    bool v1016;
    __int64 v1030;
    __int64 v1031;
    unsigned int v1032;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1049;
    __int64 v1063;
    unsigned int v1064;
    __int64 v1065;
    __int64 v1066;
    unsigned int v1067;
    __int64 v1081;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned char v1089;
    unsigned int v1098;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1102;
    __int64 v1103;
    __int64 v1104;
    unsigned int v1105;
    unsigned char v1110;
    __int64 v1119;
    __int64 v1120;
    bool collectQualifyingIdlesHelperData;
    __int64 v1134;
    unsigned int v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v1138;
    __int64 v1152;
    __int64 v1166;
    __int64 v1180;
    __int64 v1194;
    unsigned int v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1211;
    __int64 v1225;
    __int64 v1239;
    __int64 v1253;
    __int64 v1255;
    __int64 v1256;
    __int64 v1257;
    __int64 v_l40;
    __int64 v_w_rsp;
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)((__int64)(arRace));
    v1012 = (__int64)((__int64)&lframe + (__int64)80);
    v1013 = (__int64)((__int64)(apActionRefr));
    v1014 = (unsigned int)((unsigned int)(auiAction));
    v1015 = (unsigned int)((unsigned int)(aeSex));
    v1016 = false;
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 72) = (int)((unsigned int)(v1010));
    BSTArrayBase_ctor((__int64)(v1012));
    v1030 = (__int64)((__int64)&lframe + (__int64)56);
    v1031 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1032 = (unsigned int)((unsigned int)(v1010) + (unsigned int)32);
    v1033 = (unsigned int)((unsigned int)(v1010) + (unsigned int)16);
    v1034 = (__int64)((__int64)&lframe + (__int64)8);
    v1035 = (__int64)((__int64)&lframe + (__int64)80);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    BSTArrayBase_InitialReserve((__int64)(v1035), (__int64)(v1034), (int)((int)(v1033)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)&lframe + (__int64)48);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1010);
    *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1010);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1010));
    BSTArrayBase_ctor((__int64)(v1049));
    v1063 = (__int64)((__int64)&lframe + (__int64)24);
    v1064 = (unsigned int)((int)32);
    v1065 = (__int64)((__int64)&lframe + (__int64)8);
    v1066 = (__int64)((__int64)&lframe + (__int64)48);
    v1067 = (unsigned int)(v1064);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1063);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    BSTArrayBase_InitialReserve((__int64)(v1066), (__int64)(v1065), (int)((int)(v1067)), (int)((int)(v1064)));
    v1081 = (__int64)((__int64)(arSubGraphIDA));
    v1082 = (__int64)((__int64)&lframe + (__int64)56);
    v1083 = (unsigned int)(v1015);
    v1084 = (__int64)(v1011);
    v1089 = (unsigned char)CreateIdleRootArray((__int64)(v1084), (int)((int)(v1083)), (__int64)(v1081), (__int64)(v1082));
    if (v1089 != (unsigned char)0) {
        v1098 = (unsigned int)(*(int*)((char*)(v1011) + 20));
        v1099 = (__int64)((__int64)&lframe);
        v1100 = (__int64)((__int64)&lframe + (__int64)56);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1098);
        v1101 = (__int64)((__int64)&lframe + (__int64)24);
        v1102 = (__int64)(v1013);
        v1103 = (__int64)((__int64)(apFilter));
        v1104 = (__int64)((__int64)(apInteractionRefr));
        v1105 = (unsigned int)(v1014);
        v1110 = (unsigned char)CollectQualifyingIdlesForBehaviors((__int64)(v1100), (__int64)(v1099), (int)((int)(v1105)), (__int64)(v1102), (__int64)(v1104), (__int64)(v1103), (unsigned char)(false), (__int64)(v1101));
        if (v1110 != (unsigned char)0) {
            v1119 = (__int64)((__int64)(arEntryDataA));
            v1120 = (__int64)((__int64)&lframe + (__int64)24);
            collectQualifyingIdlesHelperData = CreateInteractionDataForIdles_BSScrapArray_CollectQualifyingIdlesHelperData((__int64)(v1120), (__int64)(v1119));
            v1016 = collectQualifyingIdlesHelperData;
        }
    }
    v1134 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 32));
    if (v1134 != (__int64)0) {
        v1135 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 48));
        if (v1135 != (unsigned int)0) {
            v1136 = (__int64)(v1134 + (__int64)8);
            v1137 = (unsigned int)(v1135);
            do {
                v1138 = (__int64)(v1136 + (__int64)8);
                BSFixedString_dtor((__int64)(v1138));
                v1152 = (__int64)(v1136);
                BSFixedString_dtor((__int64)(v1152));
                v1136 = (__int64)(v1136 + (__int64)32);
                v1137 = (__int64)(v1137 - (__int64)1);
            } while (v1137 != (__int64)0);
        }
        v1166 = (__int64)((__int64)&lframe + (__int64)24);
        BSScrapArrayAllocator_Deallocate((__int64)(v1166));
        *(int*)((char*)((__int64)&lframe) + 48) = (int)((unsigned int)(v1010));
    }
    v1180 = (__int64)((__int64)&lframe + (__int64)48);
    BSTArrayBase_dtor((__int64)(v1180));
    v1194 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 64));
    if (v1194 != (__int64)0) {
        v1195 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 80));
        if (v1195 != (unsigned int)0) {
            v1196 = (unsigned int)(v1195);
            do {
                v1197 = (__int64)(v1194 + (__int64)8);
                BSFixedString_dtor((__int64)(v1197));
                v1211 = (__int64)(v1194);
                BSFixedString_dtor((__int64)(v1211));
                v1194 = (__int64)(v1194 + (__int64)32);
                v1196 = (__int64)(v1196 - (__int64)1);
            } while (v1196 != (__int64)0);
        }
        v1225 = (__int64)((__int64)&lframe + (__int64)56);
        BSScrapArrayAllocator_Deallocate((__int64)(v1225));
        *(int*)((char*)((__int64)&lframe) + 80) = (int)((unsigned int)(v1010));
    }
    v1239 = (__int64)((__int64)&lframe + (__int64)80);
    BSTArrayBase_dtor((__int64)(v1239));
    v1253 = (__int64)((__int64)&v_l40);
    v1255 = (__int64)(*(__int64*)((char*)(v1253) + 48));
    v1256 = (__int64)(*(__int64*)((char*)(v1253) + 56));
    v1257 = (__int64)(*(__int64*)((char*)(v1253) + 64));
    v_w_rsp = (__int64)(v1253);
    return (int)(v1016);
}

// @f4 0x14019ced0  shared/misc/BGSInteractionUtils.cpp:553
namespace ns_BGSInteractionUtils_lambda_13c96be8_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Member8_Arg1
{
	char data[0x8];
};

struct Member10_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	Member10_Arg1 k10;
};

void BSTArray_Add_CollectQualifyingIdlesHelperData(unsigned __int64, unsigned __int64, void*, unsigned __int64, void*);

unsigned int BGSInteractionUtils_lambda_13c96be8_operator_call(Object* apThis, Arg1* arRootData)
{
	BSTArray_Add_CollectQualifyingIdlesHelperData(apThis->u0, apThis->u8, &arRootData->k8, apThis->u10, &arRootData->k10);
	return BSContainer::Continue;
}
}   // namespace ns_BGSInteractionUtils_lambda_13c96be8_operator_call

// @f4 0x14019dcd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInteractionUtils_lambda_9b812512_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInteractionUtils_lambda_9b812512_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInteractionUtils_lambda_9b812512_operator_call

// @f4 0x14019dd50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInteractionUtils_lambda_afbb9b86_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInteractionUtils_lambda_afbb9b86_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInteractionUtils_lambda_afbb9b86_operator_call

// @f4 0x14019dde0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInteractionUtils_lambda_5756ef47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSInteractionUtils_lambda_5756ef47_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSInteractionUtils_lambda_5756ef47_operator_call

// @f4 0x14019de00  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInteractionUtils_lambda_5756ef47_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14019de50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInteractionUtils_lambda_279274ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInteractionUtils_lambda_279274ac_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInteractionUtils_lambda_279274ac_operator_call

// @f4 0x14019dea0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInteractionUtils_lambda_279274ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInteractionUtils_lambda_279274ac_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInteractionUtils_lambda_279274ac_helper_func_cdecl

// @f4 0x14019df60  bscore/BSScrapArray.inl:84
namespace ns_BSScrapArray_BGSKeyword_ctor_BSTSmallArrayHeapAllocator {
void BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(void* apThis);

void* BSScrapArray_BGSKeyword_ctor_BSTSmallArrayHeapAllocator(void* apThis)
{
	BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BGSKeyword_ctor_BSTSmallArrayHeapAllocator

// @f4 0x14019df80  bscore/BSTArray.inl:121
namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in an array of keywords.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BGSKeyword* const* item) : item(item) {}
    const BGSKeyword* const& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BGSKeyword* const* item;
};

// A BSTArray<const BGSKeyword*, BSTSmallArrayHeapAllocator<8> >: one keyword in place; bit 31 of the capacity says
// the items are local.
class Unknown_SmallArray {
public:
    const BGSKeyword* const* GetData() const
    {
        const BGSKeyword* const* pData;
        if (capacityAndFlag & 0x80000000) {
            pData = &local;
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown_Iterator begin() const
    {
        const BGSKeyword* const* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const BGSKeyword* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator(last);
    }

    uint32_t capacityAndFlag;
    union {
        const BGSKeyword** heap;
        const BGSKeyword* local;
    };
    BSTArrayBase base;
};

// A BSTArray<const BGSKeyword*, BSScrapArrayAllocator>.
class Unknown {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(const BGSKeyword*));
    }

    void Add(const BGSKeyword* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(const BGSKeyword*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<const BGSKeyword**>(allocator.data) + index) const BGSKeyword*(item);
        }
    }

    // Copies the keywords of a small array.
    Unknown* BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(const Unknown_SmallArray& aCopy);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x14019df80
Unknown* Unknown::BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(const Unknown_SmallArray& aCopy)
{
    allocator.heap = nullptr;
    allocator.data = nullptr;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator

// @f4 0x14019e090  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_CollectQualifyingSubgraphsHelperData {

extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// CollectQualifyingSubgraphsHelperData: 0x30 bytes  // src: PDB 1.10.155
struct CollectQualifyingSubgraphsHelperData {
    char pad0[0x20];
    uint64_t identifier;
    uint32_t flags;
    uint32_t pad2c;
};

struct SubgraphIdentifier {  // src: PDB 1.10.155
    uint64_t identifier;
};

struct BSTSmallArray_BGSKeyword {
    char pad[1]; // opaque, passed by pointer
};

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_CollectQualifyingSubgraphsHelperData {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

// Allocation functor for BSScrapArrayAllocator-backed arrays  // src: PDB 1.10.155
struct ScrapAllocatorFunctor {
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* a)
        : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), pAllocator(a) {}
};

// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::BSTArray<BGSKeyword const *>  // src: PDB 1.10.155
void BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(CollectQualifyingSubgraphsHelperData* record, const BSTSmallArray_BGSKeyword* keywords);

// BSTArray<CollectQualifyingSubgraphsHelperData,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_CollectQualifyingSubgraphsHelperData(
    BSTArray_CollectQualifyingSubgraphsHelperData* thisPtr,
    const SubgraphIdentifier* aP0,
    const BSTSmallArray_BGSKeyword* aP1,
    uint32_t aP2)
{
    ScrapAllocatorFunctor functor(&thisPtr->allocator);
    uint32_t capacity = thisPtr->allocator.capacity;
    uint32_t index = thisPtr->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0x30u);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    if (index != 0xFFFFFFFF) {
        CollectQualifyingSubgraphsHelperData* record =
            static_cast<CollectQualifyingSubgraphsHelperData*>(thisPtr->allocator.data) + index;
        if (record != nullptr) {
            BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(record, aP1);
            record->identifier = aP0->identifier;
            record->flags = aP2;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CollectQualifyingSubgraphsHelperData

// @f4 0x14019e2a0  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_BGSInteractionUtils_2 {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void BGSBehaviorRootData_ctor_BSFixedString(void* pDst, void* pArg2, void* pArg3, void* pArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Array {
    uint8_t m_o0[0x8];
    void* m_o8;
    uint32_t m_o10;
    uint8_t m_o14[0x4];
    uint8_t m_o18[0x8];
};

uint32_t BSTArray_Add_BGSInteractionUtils(Array* pThis, void* aP0, void* aP1, void* aP2, uint8_t aP3) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o8) + (static_cast<size_t>(idx) << 5);
        if (pElem != nullptr) {
            BGSBehaviorRootData_ctor_BSFixedString(pElem, aP0, aP1, aP2, aP3);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_Add_BGSInteractionUtils_2

// @f4 0x14019e3e0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_InteractionData {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void BSTArrayBase_ctor(void* pObj);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Scrap {
    void* m_o00;
    void* m_o08;
};

struct Elem {
    uint64_t m_o00;
    uint64_t m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t m_o18;
    uint64_t m_o20;
    uint64_t m_o28;
    uint64_t m_o30;
};

struct Array {
    uint64_t m_o00;
    Elem* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_Add_InteractionData(Array* pThis, uint64_t aP0, const void* aP1, const uint64_t* aP2) {
    BSTArrayAllocatorFunctor_Scrap functor;
    functor.m_o00 = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_o08 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(pThis->m_o18, &functor, pThis->m_o10, 0x38);
    functor.m_o00 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        Elem* pElem = &pThis->m_o08[(uint64_t)idx];
        if (pElem) {
            pElem->m_o00 = 0;
            pElem->m_o08 = 0;
            pElem->m_o10 = 0;
            BSTArrayBase_ctor(&pElem->m_o18);
            pElem->m_o20 = *aP2;
            BSFixedString_ctor_2(&pElem->m_o28, aP1);
            pElem->m_o30 = aP0;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_InteractionData

// @f4 0x14019e4a0  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_CollectQualifyingIdlesHelperData {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

struct BSTArrayAllocatorFunctor {
    void* m_o0;
    void* m_o8;
};

struct Elem {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint64_t m_o18;
};

struct Array {
    uint64_t m_o0;
    Elem* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18;
};

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, BSTArrayAllocatorFunctor* pFunctor, uint32_t uSize, uint32_t uElemSize);
extern void BSFixedString_ctor_2(void* pDst, const void* pSrc);

uint32_t BSTArray_Add_CollectQualifyingIdlesHelperData(Array* pThis, uint64_t aP0, const void* aP1, const void* aP2, const uint64_t* aP3) {
    BSTArrayAllocatorFunctor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o18, &functor, pThis->m_o10, 0x20);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        Elem* pDst = &pThis->m_o8[idx];
        if (pDst) {
            pDst->m_o0 = *aP3;
            BSFixedString_ctor_2(&pDst->m_o8, aP1);
            BSFixedString_ctor_2(&pDst->m_o10, aP2);
            pDst->m_o18 = aP0;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_CollectQualifyingIdlesHelperData

// @f4 0x14019e560  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_IDLE_ANIM_ROOT {

// A BSTArray whose storage comes from the process-wide scrap allocator.
// src: RTTI vtable name
class BSScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase array;
};

struct Entry {
    void* ptr;
    uint32_t value;
};

// Append an entry to the scrap-backed array.
void BSTArray_Add_IDLE_ANIM_ROOT(BSScrapArray* self, void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    uint32_t index = self->array.AddUninitialized(functor, self->capacity, sizeof(Entry));
    if (index == static_cast<uint32_t>(-1))
        return;

    uint64_t wideIndex = *(uint64_t*)(void*)&index & 0xFFFFFFFFull;
    Entry* data = static_cast<Entry*>(self->data);
    Entry* entry = &data[wideIndex];
    if (!entry)
        return;

    entry->ptr = aP0;
    entry->value = aP1;
}
}   // namespace ns_BSTArray_Add_IDLE_ANIM_ROOT

// @f4 0x14019e5d0  bscore/BSTArray.inl:629
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectREFR {
// addr: 0x14019e5d0
// src: reasoned name


struct ScrapArray {
    void* heap;
    const void** data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

struct TESObjectREFR {
    char pad[0x50];
    char sub;
};

uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectREFR(ScrapArray* array, const TESObjectREFR* aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(array));
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(const void*));
    if (index != 0xffffffff) {
        new (array->data + index) const void*(aP0 ? &aP0->sub : 0);
    }
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectREFR

// @f4 0x14019e650  bscore/bstarrayalg.h:351
namespace ns_AddUnique_SubgraphIdentifier_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_SubgraphIdentifier_BSScrapArrayAllocator

// @f4 0x14019e700  bscore/bstarrayalg.h:364
namespace ns_AddUnique_BSFixedString_BSTObjectArenaScrapAlloc_32 {
void BSFixedString_ctor_2(void* dest, const void* source); // copies a name string

// src: reasoned (a name table)
struct NameTable
{
    int32_t AddUnique_BSFixedString_BSTObjectArenaScrapAlloc_32(const void* name);
    int32_t Find_BSFixedString_BSTObjectArenaScrapAlloc_32_BSTObjectArena(const void* name, uint32_t* hint);
    void*   BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve(); // adds an empty slot

    uint8_t unk00[0x38];
    int32_t count; // 0x38
};

// The index of the name, adding it when it is missing.
int32_t NameTable::AddUnique_BSFixedString_BSTObjectArenaScrapAlloc_32(const void* arValue)
{
    uint32_t hint;
    int32_t index = Find_BSFixedString_BSTObjectArenaScrapAlloc_32_BSTObjectArena(arValue, &hint);
    if (index == -1)
    {
        index = count;
        void* slot = BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32_Reserve();
        if (slot)
            BSFixedString_ctor_2(slot, arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BSFixedString_BSTObjectArenaScrapAlloc_32

// @f4 0x14019e760  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BGSBehaviorRootData_BSScrapArrayAllocator {
struct ScrapHeap;

struct ScrapArray : BSScrapArrayAllocator {
    uint32_t size;
};

struct ScrapAllocatorView {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_SetAllocSize(uint32_t* size, ScrapAllocatorView* allocator,
                   uint32_t capacity, uint32_t requested, uint32_t elementSize);

void AllocateSufficient_BGSBehaviorRootData_BSScrapArrayAllocator(ScrapArray* arArray, uint32_t auiNumToAdd)
{
    const uint32_t elementSize = 32;
    const uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity) {
        ScrapAllocatorView allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, arArray };
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, elementSize);
    }
}
}   // namespace ns_AllocateSufficient_BGSBehaviorRootData_BSScrapArrayAllocator

// @f4 0x14019e7a0  bscore/bstarrayalg.h:162
#pragma push_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")
namespace ns_AllocateSufficient_CollectQualifyingIdlesHelperData {
#ifndef F4_SCRAP_ARRAY_RESERVE_TYPES
#define F4_SCRAP_ARRAY_RESERVE_TYPES
namespace RE {
struct ScrapHeap;

struct ScrapAllocatorFunctor {
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

struct BSTArrayBase {
    uint32_t size;
    bool BSTArrayBase_SetAllocSize(ScrapAllocatorFunctor& allocator, uint32_t capacity,
                       uint32_t requested, uint32_t elementSize);
};

struct ScrapArrayStorage {
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};
}
#endif

extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

extern "C" void AllocateSufficient_CollectQualifyingIdlesHelperData(RE::ScrapArrayStorage& arArray, uint32_t auiNumToAdd)
{
    const uint32_t requested = arArray.elements.size + auiNumToAdd;
    if (requested > arArray.allocator.capacity) {
        RE::ScrapAllocatorFunctor allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &arArray.allocator };
        arArray.elements.BSTArrayBase_SetAllocSize(allocator, arArray.allocator.capacity, requested, 32);
    }
}
}   // namespace ns_AllocateSufficient_CollectQualifyingIdlesHelperData
#pragma pop_macro("F4_SCRAP_ARRAY_RESERVE_TYPES")

// @f4 0x14019e7e0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_InteractionCombatData {
// addr: 0x14019e7e0
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void AllocateSufficient_InteractionCombatData(uint32_t n);
};

void Array::AllocateSufficient_InteractionCombatData(uint32_t auiNumToAdd)
{
    if (base.size + auiNumToAdd > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, base.size + auiNumToAdd, 0x28);
    }
}
}   // namespace ns_AllocateSufficient_InteractionCombatData

// @f4 0x14019e820  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_InteractionData {
// addr: 0x14019e820
// src: reasoned name

class BSScrapArrayAllocator;

extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct Array {
    uint64_t f0;
    uint64_t f8;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    void AllocateSufficient_InteractionData(uint32_t n);
};

void Array::AllocateSufficient_InteractionData(uint32_t auiNumToAdd)
{
    if (base.size + auiNumToAdd > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)this);
        BSTArrayBase_SetAllocSize(&base, functor, capacity, base.size + auiNumToAdd, 0x38);
    }
}
}   // namespace ns_AllocateSufficient_InteractionData

// @f4 0x14019e8c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_EntryPoint {
// src: PC_PDB_2019 0x14019e8c0
// BSTArray<InteractionUtils::EntryPoint,BSScrapArrayAllocator>::ConstructItems<InteractionUtils::EntryPoint const&>
// (Shared/misc/BGSInteractionUtils.cpp)


class TESIdleForm;


namespace InteractionUtils {
struct EntryPoint {
    NiPoint3 Position;
    const TESIdleForm* pIdle;
    SubgraphIdentifier SubGraphID;
    float fRotation;
    float fLeftFootAnimTime;
    float fRightFootAnimTime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>::ConstructItems<const InteractionUtils::EntryPoint&>(unsigned int, unsigned int, const InteractionUtils::EntryPoint&);
}   // namespace ns_BSTArray_ConstructItems_EntryPoint

// @f4 0x14019eab0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_CollectQualifyingSubgraphsHelperData {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* boundPointer;
    uint32_t boundValue;
    uint32_t unk2c;
};

struct Owner
{
    uint64_t unk00;
    Item* items;
};

void BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(Item* item, void* context);

void BSTArray_ConstructItems_CollectQualifyingSubgraphsHelperData(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount, void** aP0, void* aP1, uint32_t aP2)
{
    uint64_t wideIndex = aiStartIndex;
    Item* item = &owner->items[wideIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item != 0)
        {
            BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(item, aP1);
            void* pointer = *aP0;
            item->boundValue = aP2;
            item->boundPointer = pointer;
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_CollectQualifyingSubgraphsHelperData

// @f4 0x14019ebd0  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_BGSInteractionUtils {
void BGSBehaviorRootData_ctor_BSFixedString(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Item* items;
};

void BSTArray_ConstructItems_BGSInteractionUtils(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1, void* aP2, uint8_t aP3)
{
    Item* item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor_BSFixedString(item, aP0, aP1, aP2, aP3);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSInteractionUtils

// @f4 0x14019ec60  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_2 {
void BGSBehaviorRootData_ctor_BSFixedString(void* item, void* a2, void* a3, void* a4, uint8_t flag);

struct Item
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Item* items;
};

void BSTArray_ConstructItems_BGSInteractionUtils_2(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1, void* aP2, uint8_t aP3)
{
    Item* item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item != 0)
            BGSBehaviorRootData_ctor_BSFixedString(item, aP0, aP1, aP2, aP3);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_2

// @f4 0x14019ecf0  bscore/BSTArray.inl:1394
namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_3 {
class ScrapHeap;
struct BGSBehaviorRootData;
extern void BGSBehaviorRootData_ctor_BSFixedString(BGSBehaviorRootData*, const BSFixedString&, const BSFixedString&,
                          const SubgraphIdentifier&, bool) throw();

struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    SubgraphIdentifier identifier;
    bool firstPerson;

    BGSBehaviorRootData(const BSFixedString& root, const BSFixedString& filename,
                        const SubgraphIdentifier& id, bool first) {
        BGSBehaviorRootData_ctor_BSFixedString(this, root, filename, id, first);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2, class P3>
    void ConstructItems(unsigned, unsigned, P0, P1, P2, P3);
};

template<> template<>
// src: PC_PDB_2019 0x14019ecf0
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, SubgraphIdentifier, const bool>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedString& aP0,
    const BSFixedString& aP1, SubgraphIdentifier aP2, const bool aP3)
{
    BGSBehaviorRootData* next = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BGSBehaviorRootData(aP0, aP1, aP2, aP3);
}
}   // namespace ns_BSTArray_ConstructItems_BGSInteractionUtils_3

// @f4 0x14019ed80  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_InteractionData {
struct ScrapHeap;
struct RecordValue;
struct RecordContext;

struct BSFixedString
{
    const char* pData;

    BSFixedString* BSFixedString_ctor_2(const BSFixedString* source);
};

struct ScrapAllocator
{
    ScrapHeap* heap;
    void* buffer;
    uint32_t capacity;
};

struct ScratchArray
{
    ScrapAllocator allocator;
    uint32_t count;

    void Initialize()
    {
        allocator.heap = 0;
        allocator.buffer = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&count);
    }

    static void BSTArrayBase_ctor(uint32_t* count);
};

struct ScratchRecord
{
    ScratchArray contents;
    RecordValue* value;
    BSFixedString name;
    RecordContext* context;

    void Initialize(RecordContext* owner, const BSFixedString& label, RecordValue* const& data)
    {
        contents.Initialize();
        value = data;
        name.BSFixedString_ctor_2(&label);
        context = owner;
    }
};

struct ScratchRecords
{
    ScrapHeap* heap;
    ScratchRecord* entries;
};

void BSTArray_ConstructItems_InteractionUtils(ScratchRecords* records, uint32_t aiStartIndex, uint32_t aiCount,
                   RecordContext* aP0, const BSFixedString& aP1, RecordValue* const& aP2)
{

    ScratchRecord* record = records->entries + aiStartIndex;
    for (uint32_t index = 0; index < aiCount; ++index, ++record)
    {
        if (record)
            record->Initialize(aP0, aP1, aP2);
    }
}
}   // namespace ns_BSTArray_ConstructItems_InteractionData

// @f4 0x14019ef20  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESIdleForm {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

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

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_TESIdleForm_BSScrapArrayAllocator_SetSize(Unknown_Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_TESIdleForm_BSScrapArrayAllocator_SetSize(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_TESIdleForm

// @f4 0x14019f0a0  bscore/bstarrayalg.h:197
namespace ns_Find_CollectQualifyingSubgraphsHelperData {
struct SearchEntry
{
    void* subject;
    void* owner;
    void* payload;
    void* context;
    uint64_t identifier;
    uint64_t flags;
};

struct SearchCollection
{
    const void* vtable;
    SearchEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

typedef bool (*EntryPredicate)(SearchEntry* entry, void* context);

uint32_t Find_CollectQualifyingSubgraphsHelperData(SearchCollection* arArray, void* arValue,
                       uint32_t aiStartIndex, EntryPredicate arFunctor)
{
    const uint32_t count = arArray->count;
    const uint32_t invalidIndex = static_cast<uint32_t>(-1);
    uint32_t found = invalidIndex;
    for (uint32_t index = aiStartIndex; index < count && found == invalidIndex; ++index)
    {
        if (arFunctor(&arArray->entries[index], arValue))
        {
            found = index;
        }
    }
    return found;
}
}   // namespace ns_Find_CollectQualifyingSubgraphsHelperData

// @f4 0x14019f110  bscore/bstarrayalg.h:197
int32_t Find_SubgraphIdentifier(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14019f160  bscore/bstarrayalg.h:220
struct PointerArray
{
    const void* allocatorDispatch;
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_SubgraphIdentifier_BSScrapArrayAllocator_SubgraphIdentifier(void* const& value) const;
};

int32_t PointerArray::Find_SubgraphIdentifier_BSScrapArrayAllocator_SubgraphIdentifier(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}

// @f4 0x14019f1b0  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x14019f290  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_13c96be8 {
struct Entry
{
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct Visitor
{
    void* a;
    void* b;
    void* c;
};

struct EntryList
{
    void* unknown00;            // 0x00
    Entry* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void BSTArray_Add_CollectQualifyingIdlesHelperData(void* a, void* b, uint64_t* field08, void* c, uint64_t* field10);

int BSTArray_ForEach_lambda_13c96be8(EntryList* list, Visitor* functor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    for (; it != last; ++it)
        BSTArray_Add_CollectQualifyingIdlesHelperData(functor->a, functor->b, &it->field08, functor->c, &it->field10);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_13c96be8

// @f4 0x14019f310  shared/tesforms/objects/TESFurniture.h:283
namespace ns_TESFurniture_ForEachEnabledMarker_CollectMarkerDataFunctor {
extern uint32_t CollectMarkerDataFunctor_operator_call(uint64_t, uint32_t, uint64_t);
extern uint32_t TESFurniture_GetMarkerEnabled(uint64_t, uint32_t);

void TESFurniture_ForEachEnabledMarker_CollectMarkerDataFunctor(int64_t self,uint64_t arFunc)
{
  char markerEnabled;
  uint32_t markersArray_pBuffer = 1;
  uint32_t index = 0;

  do {
    if (index >= ((fields::TESFurniture *)self)->MarkersArray_iSize) {
      return;
    }
    markerEnabled = TESFurniture_GetMarkerEnabled((uint64_t)(self), (uint32_t)(index));
    if (markerEnabled != '\0') {
      markersArray_pBuffer = CollectMarkerDataFunctor_operator_call((uint64_t)(arFunc), (uint32_t)(index), (uint64_t)((uint64_t)index * 0x20 + *(int64_t *)&((fields::TESFurniture *)self)->MarkersArray_pBuffer));
    }
    index = index + 1;
  } while (markersArray_pBuffer == 1);
  return;
}
}   // namespace ns_TESFurniture_ForEachEnabledMarker_CollectMarkerDataFunctor

// @f4 0x14019f860  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESIdleForm_ctor_BGSInteractionUtils {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESIdleForm_ctor_BGSInteractionUtils(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESIdleForm_ctor_BGSInteractionUtils
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f8d0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019f940  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_uint {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_BGSBehaviorRootData_ctor_uint(RecordScrapArray* array, uint32_t auiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, auiReserveSize, 0x20);
    return array;
}
}   // namespace ns_BSScrapArray_BGSBehaviorRootData_ctor_uint

// @f4 0x14019f9b0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_CollectQualifyingIdlesHelperData_ctor {
// BSScrapArray_CollectQualifyingIdlesHelperData_ctor: sets up an empty scrap array of 32-byte entries and reserves room for
// a_capacity of them. Returns the array.


class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator;
    void* data;
    unsigned int capacity;
};


void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor* a_functor, unsigned int a_capacity,
                   unsigned int a_valueSize);

struct Entry32
{
    unsigned char pad00[0x20];
};

struct ScrapEntry32Array
{
    ScrapEntry32Array* BSScrapArray_CollectQualifyingIdlesHelperData_ctor(unsigned int a_capacity);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntry32Array* ScrapEntry32Array::BSScrapArray_CollectQualifyingIdlesHelperData_ctor(unsigned int auiReserveSize)
{
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, &functor, auiReserveSize, sizeof(Entry32));
    return this;
}
}   // namespace ns_BSScrapArray_CollectQualifyingIdlesHelperData_ctor

// @f4 0x14019fa20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CollectQualifyingSubgraphsHelperData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_CollectQualifyingSubgraphsHelperData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_CollectQualifyingSubgraphsHelperData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_CollectQualifyingSubgraphsHelperData_ctor

// @f4 0x14019fa50  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_InteractionUtils_EntryPoint_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_InteractionUtils_EntryPoint_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_InteractionUtils_EntryPoint_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_EntryPoint_ctor

// @f4 0x14019fa80  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_uint {

class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};


struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
    ScrapArray* BSScrapArray_InteractionUtils_InteractionData_ctor_uint(uint32_t capacity);
};

void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

ScrapArray* ScrapArray::BSScrapArray_InteractionUtils_InteractionData_ctor_uint(uint32_t auiReserveSize)
{
    heap = 0;
    storage = 0;
    this->capacity = 0;
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(this);
    const uint32_t elementSize = 56;
    BSTArrayBase_InitialReserve(&count, &reserve, auiReserveSize, elementSize);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionData_ctor_uint

// @f4 0x14019faf0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_BGSInteractionUtils {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_InteractionUtils_MarkerData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_InteractionUtils_MarkerData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_BGSInteractionUtils

// @f4 0x14019fb20  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_AnimationSystemUtils_UtilsClipData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_AnimationSystemUtils_UtilsClipData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_AnimationSystemUtils_UtilsClipData_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_AnimationSystemUtils_UtilsClipData_ctor

// @f4 0x14019fb50  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSInteractionUtils {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSInteractionUtils(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_ctor_BGSInteractionUtils
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fbc0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fc30  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 32);
    return storage;
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fca0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 32);
    return storage;
}
}   // namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14019fd10  bscore/BSTArray.inl:43
namespace ns_BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_ctor

// @f4 0x14019fd40  bscore/BSTArray.inl:43
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_ctor

// @f4 0x14019fd70  bscore/BSTArray.inl:56
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_uint {
void BSTArrayBase_ctor(void* base);
bool BSTArrayBase_InitialReserve(void* base, void* functor, uint32_t count, uint32_t elemSize);

class ScrapHeap;
class BSScrapArrayAllocator {  // src: RTTI
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    void Init() {
        allocator = nullptr;
        data = nullptr;
        capacity = 0;
    }
};

struct BSTArrayBase {  // src: RTTI
    struct IAllocatorFunctor {  // src: RTTI
        virtual bool Allocate(uint32_t count, uint32_t elemSize) = 0;
    };

    uint32_t size;

    void Init() {
        BSTArrayBase_ctor(this);
    }
};


struct Entry56 {  // src: reasoned
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ScrapArray56 : BSScrapArrayAllocator, BSTArrayBase {  // src: reasoned
    ScrapArray56* BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_uint(uint32_t count);  // src: reasoned
};

ScrapArray56* ScrapArray56::BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_uint(uint32_t aiReserveSize) {
    BSScrapArrayAllocator::Init();
    BSTArrayBase::Init();
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(this), &functor, aiReserveSize, sizeof(Entry56));
    return this;
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_ctor_uint

// @f4 0x14019fde0  bscore/BSTArray.inl:43
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_BGSInteractionUtils {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_BGSInteractionUtils

// @f4 0x14019fe10  bscore/BSTArray.inl:43
namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_ctor

// @f4 0x14019ffd0  shared/misc/BGSInteractionUtils.cpp:678
namespace ns_CollectMarkerDataFunctor_ctor {
class TESBoundObject;
struct TESObjectREFR {
    uint8_t pad0[0xe0];
    TESBoundObject* data_pObjectReference;
};

struct CollectMarkerDataFunctor {
    void* rInteractingRef;
    TESObjectREFR* rInteractionRef;
    void* rInteractingRace;
    uint32_t InteractingSex;
    uint8_t pad1c[0x4];
    void* rMarkerDataA;
    uint8_t bQueryFirst;
    uint8_t bCollideWithPlayer;
    uint8_t bEntering;
};

extern "C" bool TESObjectREFR_IsFurniture(TESObjectREFR* t);
extern "C" bool TESFurniture_IsFirstOnly(TESObjectREFR* t);

CollectMarkerDataFunctor* CollectMarkerDataFunctor_ctor(CollectMarkerDataFunctor* self, void* arInteractingObject, void* arInteractingRace, uint32_t aInteractingSex, bool abEntering, bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR& arInteractionRef, void* arMarkerDataA)
{
    self->rMarkerDataA = arMarkerDataA;
    self->rInteractingRef = arInteractingObject;
    self->bCollideWithPlayer = abCollideWithPlayer;
    self->rInteractionRef = &arInteractionRef;
    self->rInteractingRace = arInteractingRace;
    self->InteractingSex = aInteractingSex;
    self->bQueryFirst = 0;
    self->bEntering = abEntering;
    void* handle = TESObjectREFR_IsFurniture(&arInteractionRef) ? arInteractionRef.data_pObjectReference : 0;
    if (abForPlayer && handle && TESFurniture_IsFirstOnly(&arInteractionRef))
    {
        self->bQueryFirst = 1;
        return self;
    }
    self->bQueryFirst = 0;
    return self;
}
}   // namespace ns_CollectMarkerDataFunctor_ctor

// @f4 0x1401a0070  shared/misc/BGSInteractionUtils.cpp:71
namespace ns_CollectQualifyingIdlesHelperData_ctor {
// src: reasoned name -- constructs an object holding one raw value slot and two
// intrusive pointer slots, copying the latter from the supplied sources.
extern "C" void* BSFixedString_ctor_2(void** destination, void* const* source);

struct CollectQualifyingIdlesHelperData {
    void* IdentifierC;        // +0x00
    void* GraphForIdentifierC;     // +0x08
    void* DynamicAnimationFilenameC;    // +0x10
    void* rIdleFormC;          // +0x18
};

extern "C" CollectQualifyingIdlesHelperData* CollectQualifyingIdlesHelperData_ctor(CollectQualifyingIdlesHelperData* self, void* arIdleFormC,
                                     void* const* arGraphForIdentifierC,
                                     void* const* arDynamicAnimationFilenameC,
                                     void* const* arIdentifierC)
{
    void* value = *arIdentifierC;
    self->IdentifierC = value;
    BSFixedString_ctor_2(&self->GraphForIdentifierC, arGraphForIdentifierC);
    BSFixedString_ctor_2(&self->DynamicAnimationFilenameC, arDynamicAnimationFilenameC);
    self->rIdleFormC = arIdleFormC;
    return self;
}
}   // namespace ns_CollectQualifyingIdlesHelperData_ctor

// @f4 0x1401a00d0  shared/misc/BGSInteractionUtils.cpp:128
namespace ns_CollectQualifyingSubgraphsFunctor_ctor {
void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

extern const void* const CollectQualifyingSubgraphsFunctor_vftable[];

// An array of pointers taken from a scrap heap.
struct PointerScrapArray
{
    void* heap;         // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
    BSTArrayBase base;  // 0x18
};

// Asks a visitor to fill the functor's list.
class IKeywordFormBase
{
public:
    virtual void unk00();
    virtual void HasKeyword();
    virtual void CollectAllKeywords(PointerScrapArray* list, uint32_t flags);
};

// Gathers entries into a scrap array while its owner walks them.
struct CollectQualifyingSubgraphsFunctor
{
    const void* dispatch;                   // 0x00
    IKeywordFormBase* pActor;               // 0x08
    PointerScrapArray ActorKeywordA;    // 0x10
    void* rTargetA;                            // 0x30
    void* rSubGraphA;                            // 0x38
    PointerScrapArray CollectedData;      // 0x40
    uint32_t uiMaxActorKeywordMatch;                         // 0x60
    uint8_t bSuccess;                          // 0x64
};

CollectQualifyingSubgraphsFunctor* CollectQualifyingSubgraphsFunctor_ctor(CollectQualifyingSubgraphsFunctor* collector, IKeywordFormBase* apActor, void* arTargetA, void* arSubGraphA)
{
    PointerScrapArray* entries = &collector->ActorKeywordA;
    collector->pActor = apActor;
    collector->dispatch = CollectQualifyingSubgraphsFunctor_vftable;
    entries->heap = nullptr;
    entries->data = nullptr;
    entries->capacity = 0;
    BSTArrayBase_ctor(&entries->base.size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(entries));
    BSTArrayBase_InitialReserve(&entries->base.size, &functor, 0x20, 8);
    collector->rTargetA = arTargetA;
    collector->rSubGraphA = arSubGraphA;
    PointerScrapArray* extra = &collector->CollectedData;
    extra->heap = nullptr;
    extra->data = nullptr;
    extra->capacity = 0;
    BSTArrayBase_ctor(&extra->base.size);
    collector->uiMaxActorKeywordMatch = 0;
    collector->bSuccess = 0;
    if (collector->pActor)
        collector->pActor->CollectAllKeywords(entries, 0);
    return collector;
}
}   // namespace ns_CollectQualifyingSubgraphsFunctor_ctor

// @f4 0x1401a01a0  shared/misc/BGSInteractionUtils.cpp:59
namespace ns_CollectQualifyingSubgraphsHelperData_ctor {
struct CollectQualifyingSubgraphsHelperData;


struct CollectQualifyingSubgraphsHelperData
{
	char pad00[0x20];
	unsigned __int64 Identifier;
	unsigned int uiMatchedKeywords;
};

void BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(CollectQualifyingSubgraphsHelperData*, unsigned __int64);

CollectQualifyingSubgraphsHelperData* CollectQualifyingSubgraphsHelperData_ctor(CollectQualifyingSubgraphsHelperData* apThis, const SubgraphIdentifier& arIdentifier, unsigned __int64 arActorKeywordA, unsigned int auiMatchedKeywords)
{
	BSTArray_BGSKeyword_BSScrapArrayAllocator_ctor_BSTSmallArrayHeapAllocator(apThis, arActorKeywordA);
	unsigned __int64 v0 = arIdentifier.ulIdentifier;
	apThis->uiMatchedKeywords = (unsigned int)auiMatchedKeywords;
	apThis->Identifier = v0;
	return apThis;
}
}   // namespace ns_CollectQualifyingSubgraphsHelperData_ctor

// @f4 0x1401a0220
// Shared string body: the constructor points this at the interned text.
struct InternedText
{
    void* data;   // +0x00
};

// Object whose name is the shared text at +0x18.
struct NamedTextOwner
{
    void*        unk00;   // +0x00
    void*        unk08;   // +0x08
    void*        unk10;   // +0x10
    InternedText name;    // +0x18
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(InternedText* text, const char* source);

// Names the object with the given text and hands it back.
NamedTextOwner* InteractionUtils_EntryPoint_ctor(NamedTextOwner* self, const char* name)
{
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&self->name, name);
    return self;
}

// @f4 0x1401a0280
namespace ns_InteractionUtils_MarkerData_ctor {
struct MarkerData;

struct MarkerData
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

MarkerData* InteractionUtils_MarkerData_ctor(MarkerData* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace ns_InteractionUtils_MarkerData_ctor

// @f4 0x1401a0400
namespace ns_BSScrapArray_TESIdleForm_dtor_BGSInteractionUtils {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESIdleForm_dtor_BGSInteractionUtils();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESIdleFormPtrArrayScrap::BSScrapArray_TESIdleForm_dtor_BGSInteractionUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESIdleForm_dtor_BGSInteractionUtils

// @f4 0x1401a0430
namespace ns_BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_dtor {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleIDLE_ANIM_ROOTUintArrayScrap::BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_dtor

// @f4 0x1401a0490
namespace ns_BSScrapArray_InteractionUtils_EntryPoint_dtor {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_InteractionUtils_EntryPoint_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InteractionUtils_EntryPointArrayScrap::BSScrapArray_InteractionUtils_EntryPoint_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_InteractionUtils_EntryPoint_dtor

// @f4 0x1401a04c0
namespace ns_BSScrapArray_InteractionUtils_InteractionData_dtor {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSScrapArray_InteractionUtils_InteractionData_dtor(Object* object)
{
    BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown018);
}
}   // namespace ns_BSScrapArray_InteractionUtils_InteractionData_dtor

// @f4 0x1401a04f0
namespace ns_BSScrapArray_AnimationSystemUtils_UtilsClipData_dtor {
extern void AnimationSystemUtils_UtilsClipData_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_AnimationSystemUtils_UtilsClipData_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(data);
                data += 0x20;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScrapArray_AnimationSystemUtils_UtilsClipData_dtor

// @f4 0x1401a0550  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSInteractionUtils {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSInteractionUtils();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSInteractionUtils()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_dtor_BGSInteractionUtils

// @f4 0x1401a0580  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_IDLE_ANIM_ROOT_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x1401a05b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Array {
    uint64_t unk00;
    Element* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_dtor(Array* self)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(reinterpret_cast<uint8_t*>(p) + 8);
                BSFixedString_dtor(p);
                ++p;
            }
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_dtor

// @f4 0x1401a0620  bscore/BSTArray.inl:155
namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_dtor {
void BSTArrayBase_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSFixedString_dtor(uint64_t);

void BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_dtor(int64_t self)
{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = *(int64_t *)(self + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}
}   // namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_dtor

// @f4 0x1401a06a0  bscore/BSTArray.inl:155
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_dtor(int64_t self)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(self + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}

// @f4 0x1401a0720  bscore/BSTArray.inl:155
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_dtor

// @f4 0x1401a0750  bscore/BSTArray.inl:155
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_dtor {
void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_dtor

// @f4 0x1401a0770  bscore/BSTArray.inl:155
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_dtor {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_dtor(int64_t self)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(self + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_dtor

// @f4 0x1401a07f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_dtor {
// One 32-byte element of the array; its destructor is not named yet.
struct Element {
    void* first;
    void* second;
    uint64_t unk10;
    uint64_t unk18;
};

// The allocator in front of the array: an owning heap, the element block and its capacity.
struct ScrapAllocator {
    void* heap;
    Element* data;
    uint32_t capacity;
};

struct Array {
    ScrapAllocator allocator;
    BSTArrayBase base;
};

void AnimationSystemUtils_UtilsClipData_dtor(Element* element);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// Destroys every element, frees the block and tears down the array base.
void BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_dtor(Array* array)
{
    Element* element = array->allocator.data;
    if (element) {
        uint32_t count = array->base.size;
        for (uint32_t i = 0; i < count; ++i) {
            AnimationSystemUtils_UtilsClipData_dtor(&element[i]);
        }
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_dtor

// @f4 0x1401a0910
namespace ns_BGSBehaviorRootData_dtor {

void BSFixedString_dtor(BGSBehaviorRootData* obj);

void BGSBehaviorRootData_dtor(BGSBehaviorRootData* obj)
{
    BSFixedString_dtor(reinterpret_cast<BGSBehaviorRootData*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BGSBehaviorRootData_dtor

// @f4 0x1401a0930
namespace ns_CollectQualifyingIdlesHelperData_dtor {

void BSFixedString_dtor(void*);

// Releases both held references, the second one in tail position.
void CollectQualifyingIdlesHelperData_dtor(CollectQualifyingIdlesHelperData* self)
{
    BSFixedString_dtor((void*)&self->DynamicAnimationFilenameC);
    return BSFixedString_dtor((void*)&self->GraphForIdentifierC);
}
}   // namespace ns_CollectQualifyingIdlesHelperData_dtor

// @f4 0x1401a0950
namespace ns_CollectQualifyingSubgraphsFunctor_dtor {
extern "C" void BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct CollectQualifyingSubgraphsFunctor {
    uint8_t unk00[0x10];
    uint64_t ActorKeywordA_pScrapHeap;
    uint64_t ActorKeywordA_pBuffer;
    uint32_t ActorKeywordA_uiAllocSize;
    uint32_t unk24;
    uint32_t ActorKeywordA_iSize;
};

extern "C" void CollectQualifyingSubgraphsFunctor_dtor(CollectQualifyingSubgraphsFunctor* self)
{
    BSTArray_CollectQualifyingSubgraphsHelperData_BSScrapArrayAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x40);
    if (self->ActorKeywordA_pBuffer != 0) {
        BSScrapArrayAllocator_Deallocate(&self->ActorKeywordA_pScrapHeap);
        self->ActorKeywordA_iSize = 0;
    }
    BSTArrayBase_dtor(&self->ActorKeywordA_iSize);
}
}   // namespace ns_CollectQualifyingSubgraphsFunctor_dtor

// @f4 0x1401a0990
namespace ns_CollectQualifyingSubgraphsHelperData_dtor {
class ScrapHeap;
struct CollectQualifyingSubgraphsHelperData {
    ScrapHeap* ActorKeywordA_pScrapHeap;
    void* ActorKeywordA_pBuffer;
    uint32_t ActorKeywordA_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void CollectQualifyingSubgraphsHelperData_dtor();
};

void BSScrapArrayAllocator_Deallocate(CollectQualifyingSubgraphsHelperData* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void CollectQualifyingSubgraphsHelperData::CollectQualifyingSubgraphsHelperData_dtor()
{
    if (ActorKeywordA_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_CollectQualifyingSubgraphsHelperData_dtor

// @f4 0x1401a09d0
namespace ns_InteractionUtils_InteractionData_dtor {
// The scrap-heap block of a BSTArray.
struct ScrapArrayBlock {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A 32-byte element of the list.
struct NamedListEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct NamedEntryList {
    ScrapArrayBlock allocator;
    BSTArrayBase base;
    uint64_t unk20;
    void* name;
};

void BSFixedString_dtor(void* name);
void AnimationSystemUtils_UtilsClipData_dtor(NamedListEntry* entry);
void BSScrapArrayAllocator_Deallocate(ScrapArrayBlock* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: reasoned name (releases the name, destroys every 32-byte entry, then frees the array)
void NamedEntryList_Destroy(NamedEntryList* list)
{
    BSFixedString_dtor(&list->name);
    NamedListEntry* entry = (NamedListEntry*)list->allocator.data;
    if (entry) {
        if (list->base.size) {
            uint64_t remaining = list->base.size;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(&list->allocator);
        list->base.size = 0;
    }
    BSTArrayBase_dtor(&list->base);
}
}   // namespace ns_InteractionUtils_InteractionData_dtor

// @f4 0x1401a0a40
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void InteractionUtils_MarkerData_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor((reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}

// @f4 0x1401a0aa0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.h:146
namespace ns_hknpConvexShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpConvexShape_operator_delete(uint64_t a2);
};

void Cls::hknpConvexShape_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpConvexShape_operator_delete

// @f4 0x1401a0af0  Havok/physics/physics/collide/shape/hknpShape.h:243
namespace ns_hknpShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpShape_operator_delete(uint64_t a2);
};

void Cls::hknpShape_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpShape_operator_delete

// @f4 0x1401a0b40  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.h:40
namespace ns_hknpSphereShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpSphereShape_operator_delete(uint64_t a2);
};

void Cls::hknpSphereShape_operator_delete(uint64_t nbytes)
{
    uint16_t w = f0a;
    uint64_t idx = nbytes;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* tgt = *(hkMemoryAllocator**)((char*)tls + 0x58);
    tgt->blockFree(this, (uint32_t)idx);
}
}   // namespace ns_hknpSphereShape_operator_delete

// @f4 0x1401a0ef0
namespace ns_BGSBehaviorRootData_scalar_deleting_dtor {
struct MemoryManager;
struct BGSBehaviorRootData;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSFixedString_dtor(void* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

struct BGSBehaviorRootData
{
    void* IdleManagerRootToUse;
    uint64_t BehaviorRootFilename;

    BGSBehaviorRootData* BGSBehaviorRootData_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: tears down the member and the object, frees the memory when bit 0 of flags is set.
BGSBehaviorRootData* BGSBehaviorRootData::BGSBehaviorRootData_scalar_deleting_dtor(uint32_t flags)
{
    BSFixedString_dtor(&BehaviorRootFilename);
    BSFixedString_dtor(this);
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}
}   // namespace ns_BGSBehaviorRootData_scalar_deleting_dtor

// @f4 0x1401a0f60
namespace ns_CollectQualifyingIdlesHelperData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* CollectQualifyingIdlesHelperData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    BSFixedString_dtor((char*)apArg1 + 8);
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
}   // namespace ns_CollectQualifyingIdlesHelperData_scalar_deleting_dtor

// @f4 0x1401a0fd0
namespace ns_CollectQualifyingSubgraphsHelperData_scalar_deleting_dtor {
struct CollectQualifyingSubgraphsHelperData;

struct CollectQualifyingSubgraphsHelperData
{
    uint8_t pad0[0x8];
    void* ActorKeywordA_pBuffer; // +0x8
    uint8_t pad10[0x8];
    int ActorKeywordA_iSize; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, CollectQualifyingSubgraphsHelperData*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSScrapArrayAllocator_Deallocate(CollectQualifyingSubgraphsHelperData*, int);

CollectQualifyingSubgraphsHelperData* CollectQualifyingSubgraphsHelperData_scalar_deleting_dtor(CollectQualifyingSubgraphsHelperData* apArg1, int apArg2)
{
    if (apArg1->ActorKeywordA_pBuffer != 0)
    {
        BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        apArg1->ActorKeywordA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->ActorKeywordA_iSize);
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
}   // namespace ns_CollectQualifyingSubgraphsHelperData_scalar_deleting_dtor

// @f4 0x1401a1040
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void IAnimationEventDataForEachFunctor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* InteractionCombatDataCollectFunctor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    IAnimationEventDataForEachFunctor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1401a10a0
namespace ns_InteractionUtils_InteractionData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void InteractionUtils_InteractionData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* InteractionUtils_InteractionData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    InteractionUtils_InteractionData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_InteractionUtils_InteractionData_scalar_deleting_dtor

// @f4 0x1401a1100
namespace ns_InteractionUtils_MarkerData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1401a1100
// Shared/misc/BGSInteractionUtils.cpp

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

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace InteractionUtils
{
    struct EntryPoint;

    struct MarkerData
    {
        unsigned int iMarkerId;
        BSScrapArray<EntryPoint> EntriesA;
    };
}

// InteractionUtils::MarkerData::`scalar deleting destructor'
void* InteractionUtils_MarkerData_scalar_deleting_dtor(InteractionUtils::MarkerData* p, unsigned int uiFlags)
{
    p->InteractionUtils::MarkerData::~MarkerData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_InteractionUtils_MarkerData_scalar_deleting_dtor

// @f4 0x1401a1180
namespace ns_AnimationSystemUtils_UtilsClipData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AnimationSystemUtils_UtilsClipData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AnimationSystemUtils_UtilsClipData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AnimationSystemUtils_UtilsClipData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AnimationSystemUtils_UtilsClipData_scalar_deleting_dtor

// @f4 0x1401a11e0
namespace ns_hknpConvexShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpConvexShape_scalar_deleting_dtor

// @f4 0x1401a1240
namespace ns_hknpShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpShape_scalar_deleting_dtor

// @f4 0x1401a12a0
namespace ns_hknpSphereShape_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1401a12a0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int hkMemoryRouter_s_memoryRouter;
extern void hknpShape_dtor(void* self);

class hkMemoryAllocator {
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    hkMemoryAllocator* m_allocator;
};

class hknpSphereShape {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[0x34];
};

void* hknpSphereShape_scalar_deleting_dtor(hknpSphereShape* self, unsigned int flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        unsigned long long size = sizeof(hknpSphereShape);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace ns_hknpSphereShape_scalar_deleting_dtor

// @f4 0x1401a1310  bscore/BSTArray.inl:584
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSInteractionUtils {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSInteractionUtils(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_BGSInteractionUtils

// @f4 0x1401a1370  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Add_BGSInteractionUtils

// @f4 0x1401a13d0  bscore/BSTArray.inl:584
struct HitRecord {
    __forceinline HitRecord(const HitRecord& rhs) : a(rhs.a), b(rhs.b), c(rhs.c), d(rhs.d), e(rhs.e), f(rhs.f), g(rhs.g), h(rhs.h) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint64_t d;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
};

struct HitRecordArray {
    uint32_t BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Add(const HitRecord* record);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of record and returns its index (or -1).
uint32_t HitRecordArray::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Add(const HitRecord* record) {
    uint32_t cap = allocator.capacity;
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), cap, sizeof(HitRecord));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<HitRecord*>(allocator.data)[index]) HitRecord(*record);
    }
    return index;
}

// @f4 0x1401a1460  bscore/BSTArray.inl:616
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Add {
// vftable of BSTArrayBase::IAllocatorFunctor (what the functor's destructor leaves behind).  src: RTTI
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

// A 0x28-byte element: a key, then its own BSScrapArray.
struct Element {
    Element()
    {
        list.heap = NULL;
        list.data = NULL;
        list.capacity = 0;
        BSTArrayBase_ctor(&listBase);
    }

    uint64_t key;                // 00
    BSScrapArrayAllocator list;  // 08
    BSTArrayBase listBase;       // 20
};

// A BSScrapArray of elements.
struct ElementArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    uint32_t BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Add();
};

// emplace_back(): append a default-constructed element; returns its index, or -1.
uint32_t ElementArray::BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Add()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Element));
    // The functor's destructor.
    *reinterpret_cast<const void* const**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
    {
        new (static_cast<Element*>(allocator.data) + index) Element;
    }
    return index;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Add

// @f4 0x1401a14e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_Add

// @f4 0x1401a1540  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSInteractionUtils {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSInteractionUtils();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSInteractionUtils()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_AddUninitialized_BGSInteractionUtils

// @f4 0x1401a1580  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_IDLE_ANIM_ROOT {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIDLE_ANIM_ROOTUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IDLE_ANIM_ROOT*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_IDLE_ANIM_ROOT

// @f4 0x1401a15c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_AddUninitialized {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBehaviorRootDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401a1600  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CollectQualifyingIdlesHelperData {
struct CollectQualifyingIdlesHelperData;  // CollectQualifyingIdlesHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>
struct CollectQualifyingIdlesHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingIdlesHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CollectQualifyingIdlesHelperData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CollectQualifyingIdlesHelperData

// @f4 0x1401a1640  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CollectQualifyingSubgraphsHelperData {
struct CollectQualifyingSubgraphsHelperData;  // CollectQualifyingSubgraphsHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>
struct CollectQualifyingSubgraphsHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingSubgraphsHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CollectQualifyingSubgraphsHelperData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CollectQualifyingSubgraphsHelperData

// @f4 0x1401a1680  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_EntryPoint {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_EntryPointArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(InteractionUtils::EntryPoint) */);
}
}   // namespace ns_BSTArray_AddUninitialized_EntryPoint

// @f4 0x1401a16c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InteractionCombatData {
struct InteractionUtils_InteractionCombatData;  // InteractionUtils::InteractionCombatData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionCombatDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionCombatDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::InteractionCombatData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_InteractionCombatData

// @f4 0x1401a1700  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InteractionData {
struct InteractionUtils_InteractionData;  // InteractionUtils::InteractionData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(InteractionUtils::InteractionData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_InteractionData

// @f4 0x1401a1740  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MarkerData {
struct InteractionUtils_MarkerData;  // InteractionUtils::MarkerData
class ScrapHeap;

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
struct InteractionUtils_MarkerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_MarkerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::MarkerData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MarkerData

// @f4 0x1401a1780  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_AddUninitialized {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphIdentifierArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphIdentifier) */);
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401a17c0  shared/misc/BGSInteractionUtils.cpp:580
namespace ns_InteractionCombatDataCollectFunctor_AnimationEventDataOperator {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}


class AnimationClipDataSingleton
{
public:
    class AnimationClipData
    {
    public:
        uint64_t a;
        uint64_t b;
    };

    bool GetClipInformation(const SubgraphIdentifier& arIdentifier, const BSFixedString& arClipName, AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;   // AnimationClipDataSingleton::pInstance

namespace BGSAttackDataUtils {
bool IsCombatEvent(const char* acEvent);
}

namespace InteractionUtils {
struct InteractionCombatData
{
    char data[0x30];
};
}


template <class T, class A>
class BSTArray
{
public:
    template <class P1, class P2, class P3, class P4>
    uint32_t Add(P1 a, P2 b, P3 c, P4 d);
};

struct ImportantEventData
{
    BSFixedString EventName;                    // 0x00
    uint32_t capacity;                          // 0x08 (top bit: local storage)
    uint32_t pad0c;
    union
    {
        BSFixedString* heap;                    // 0x10
        BSFixedString local[1];
    };
    uint32_t size;                              // 0x18
    uint32_t pad1c;
    bool bMotionDriven;                         // 0x20

    const BSFixedString& First() const
    {
        if (capacity & 0x80000000)
            return local[0];
        return heap[0];
    }
};

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData) = 0;
};

class InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
public:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData);

    SubgraphIdentifier Identifier;                                                                  // 0x08
    BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>& rCombatData;          // 0x10
    bool bSuccess;                                                                                  // 0x18
};

// src: PC_PDB_2019 0x1401a17c0
BSContainer::ForEachResult InteractionCombatDataCollectFunctor::AnimationEventDataOperator(const ImportantEventData& arEventData)
{
    AnimationClipDataSingleton::AnimationClipData clipData = {0, 0};
    if (arEventData.size && BGSAttackDataUtils::IsCombatEvent(arEventData.EventName.QString()))
    {
        if (BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton->GetClipInformation(Identifier, arEventData.First(), clipData))
        {
            rCombatData.Add<const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(clipData, Identifier, arEventData.EventName, arEventData.bMotionDriven);
            bSuccess = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_InteractionCombatDataCollectFunctor_AnimationEventDataOperator

// @f4 0x1401a1880  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSInteractionUtils {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSInteractionUtils(bool enable);
};

void NiCamera::BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSInteractionUtils(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_Clear_BGSInteractionUtils

// @f4 0x1401a18b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_IDLE_ANIM_ROOT {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_IDLE_ANIM_ROOT(bool enable);
};

void NiCamera::BSTArray_Clear_IDLE_ANIM_ROOT(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_IDLE_ANIM_ROOT

// @f4 0x1401a18e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Clear {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

struct Element {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container {
    uint64_t unk00;
    Element* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Clear(Container* self, uint8_t abFreeMemory)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(&p->unk08);
                BSFixedString_dtor(p);
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Clear

// @f4 0x1401a1960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = *(int64_t *)(self + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value1 + 8));
        BSFixedString_dtor((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_Clear

// @f4 0x1401a19e0  bscore/BSTArray.inl:1188
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_Clear_CollectQualifyingSubgraphsHelperData(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(self + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}

// @f4 0x1401a1a70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_Clear

// @f4 0x1401a1aa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear {
void BSFixedString_dtor(uint64_t);
void AnimationSystemUtils_UtilsClipData_dtor(uint64_t);
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear(int64_t self,char abFreeMemory)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;

  value4 = *(int64_t *)(self + 8);
  if (value4 != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        BSFixedString_dtor((uint64_t)(value4 + 0x28));
        value1 = *(int64_t *)(value4 + 8);
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 0x18) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 0x18);
            do {
              AnimationSystemUtils_UtilsClipData_dtor((uint64_t)(value1));
              value1 = value1 + 0x20;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          BSScrapArrayAllocator_Deallocate((uint64_t)(value4));
          *(uint32_t *)(value4 + 0x18) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value4 + 0x18));
        value4 = value4 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Clear

// @f4 0x1401a1b60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Clear {
struct MarkerDataElement {
    uint64_t first;
    uint8_t allocator[8];
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t tail;
};

struct MarkerDataArray {
    uint32_t reserved[2];
    MarkerDataElement* data;
    uint8_t pad[8];
    uint32_t size;
};

void BSTArrayBase_dtor(uint32_t* size);
void BSScrapArrayAllocator_Deallocate(void* allocator);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::Clear  // src: PDB 1.10.155
// Clears every element's inner array, optionally releases the outer storage, and resets the size.
void ClearMarkerDataArray(MarkerDataArray* array, bool abFreeMemory)
{
    MarkerDataElement* element = array->data;
    if (element) {
        uint32_t count = array->size;
        if (count) {
            uint64_t remaining = count;
            uint32_t* innerSize = &element->size;
        loop_top:
            if (*(uint64_t*)((char*)innerSize - 0x10) != 0) {
                BSScrapArrayAllocator_Deallocate((char*)innerSize - 0x18);
                *innerSize = 0;
            }
            BSTArrayBase_dtor(innerSize);
            innerSize += 10;
            if (--remaining)
                goto loop_top;
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_Clear

// @f4 0x1401a1bf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Clear {
extern "C" void AnimationSystemUtils_UtilsClipData_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                AnimationSystemUtils_UtilsClipData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_AnimationSystemUtils_UtilsClipData_BSScrapArrayAllocator_Clear

// @f4 0x1401a1c60  shared/misc/BGSInteractionUtils.cpp:140
namespace ns_CollectQualifyingSubgraphsFunctor_CollateData {
extern "C" void AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(void* self, void* item);

struct CollectQualifyingSubgraphsFunctor {
    uint8_t unk00[0x38];
    void* rSubGraphA;
    uint8_t unk40[0x8];
    void* CollectedData_pBuffer;
    uint8_t unk50[0x8];
    uint32_t CollectedData_iSize;
};

extern "C" void CollectQualifyingSubgraphsFunctor_CollateData(CollectQualifyingSubgraphsFunctor* self)
{
    uint32_t i = 0;
    if (self->CollectedData_iSize > 0) {
        do {
            void* base = self->CollectedData_pBuffer;
            void* items = self->rSubGraphA;
            uint64_t offset = static_cast<uint64_t>(i) * 3;
            offset <<= 4;
            void* item = static_cast<uint8_t*>(base) + 0x20 + offset;
            AddUnique_SubgraphIdentifier_BSScrapArrayAllocator(items, item);
            ++i;
        } while (i < self->CollectedData_iSize);
    }
}
}   // namespace ns_CollectQualifyingSubgraphsFunctor_CollateData

// @f4 0x1401a1cc0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_InteractionUtils {
void BSTArrayBase_ctor(BSTArrayBase* base);

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase tail;
    uint32_t unk1C;
};

struct Entry {
    uint64_t unk00;
    Slot slot;
};

static inline void InitSlot(Slot* s)
{
    s->unk00 = 0;
    s->unk08 = 0;
    s->unk10 = 0;
    BSTArrayBase_ctor(&s->tail);
}

struct EntryList {
    uint64_t unk00;
    Entry* data;

    void BSTArray_ConstructDefaultItems_InteractionUtils(uint32_t index, uint32_t count);
};

void EntryList::BSTArray_ConstructDefaultItems_InteractionUtils(uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* e = data + aiStartIndex;
    if (aiCount) {
        size_t n = aiCount;
        do {
            if (e)
                InitSlot(&e->slot);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_InteractionUtils

// @f4 0x1401a1d50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_DestructItems {
struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    unsigned __int64 identifier;
    bool firstPerson;
};

extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1401a1d50
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSBehaviorRootData* first = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSFixedString_dtor(&first[i].behaviorRootFilename);
        BSFixedString_dtor(&first[i].idleManagerRootToUse);
    }
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_DestructItems

// @f4 0x1401a1da0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CollectQualifyingIdlesHelperData {
void BSFixedString_dtor(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

// Releases both members of each entry in the range [index, index + count).
void BSTArray_DestructItems_CollectQualifyingIdlesHelperData(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(&entry->unk10);
        BSFixedString_dtor(&entry->unk08);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_CollectQualifyingIdlesHelperData

// @f4 0x1401a1df0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_CollectQualifyingSubgraphsHelperData {
struct InnerArray {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
    uint64_t unk20;
    uint64_t unk28;
};

void BSScrapArrayAllocator_Deallocate(InnerArray* array);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct InnerArrayList {
    uint64_t unk00;
    InnerArray* data;
};

// Destroys count inner arrays starting at index.
void BSTArray_DestructItems_CollectQualifyingSubgraphsHelperData(InnerArrayList* list, uint32_t aiStartIndex, uint32_t aiCount) {
    InnerArray* inner = &list->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++inner) {
        if (inner->data) {
            BSScrapArrayAllocator_Deallocate(inner);
            inner->base.size = 0;
        }
        BSTArrayBase_dtor(&inner->base);
    }
}
}   // namespace ns_BSTArray_DestructItems_CollectQualifyingSubgraphsHelperData

// @f4 0x1401a1f00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_DestructItems {
// Destroys a run of interaction marker records in a scrap-heap array: each record's entry-point array gives its block
// back to the scrap heap and its base is destroyed.
// Names from the PDB (src: PDB 1.10.155): BSTArray::DestructItems and QBuffer, InteractionUtils::MarkerData with
// iMarkerId and EntriesA, EntryPoint, BSScrapArrayAllocator with its members. BSScrapArrayAllocator::Deallocate is
// bound by name; BSTArrayBase's destructor is called by placeholder as include/ BSTArray.h says. The types are private
// stand-ins over include/ BSTArray.h until include/ has them.


// src: PDB 1.10.155 (members)
class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void*      pBuffer;
    uint32_t   uiAllocSize;
};

void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase's destructor

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    void DestructItems(uint32_t startIndex, uint32_t count);
};

namespace InteractionUtils {

struct EntryPoint;   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct MarkerData
{
    uint32_t                                     iMarkerId;
    BSTArray<EntryPoint, BSScrapArrayAllocator>  EntriesA;
};

}

template <>
void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    InteractionUtils::MarkerData* items = QBuffer() + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        items[i].~MarkerData();
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_DestructItems

// @f4 0x1401a1f70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AnimationSystemUtils {
void AnimationSystemUtils_UtilsClipData_dtor(void* entry);

struct EntryOwner
{
    uint8_t unk00[8];
    uint8_t* entries;
};

void BSTArray_DestructItems_AnimationSystemUtils(EntryOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* entry = owner->entries + ((uint64_t)aiStartIndex << 5);
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        AnimationSystemUtils_UtilsClipData_dtor(entry);
        entry += 0x20;
    }
}
}   // namespace ns_BSTArray_DestructItems_AnimationSystemUtils

// @f4 0x1401a2130  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSInteractionUtils {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSInteractionUtils(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSInteractionUtils(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_InitialReserve_BGSInteractionUtils

// @f4 0x1401a2170  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_IDLE_ANIM_ROOT {
class ScrapArray : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve_IDLE_ANIM_ROOT(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 16-byte items.
void ScrapArray::BSTArray_InitialReserve_IDLE_ANIM_ROOT(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_IDLE_ANIM_ROOT

// @f4 0x1401a21b0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_InitialReserve

// @f4 0x1401a21f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CollectQualifyingIdlesHelperData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CollectQualifyingIdlesHelperData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CollectQualifyingIdlesHelperData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_CollectQualifyingIdlesHelperData

// @f4 0x1401a2230  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_InteractionData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_InteractionData(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_InteractionData(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 56);
}
}   // namespace ns_BSTArray_InitialReserve_InteractionData

// @f4 0x1401a2270  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize30(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x30);
}

// @f4 0x1401a22a0  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize38(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(*reinterpret_cast<void**>(array + 8), dest, source, count, 0x38);
}

// @f4 0x1401a23f0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct InnerItem {
    uint8_t bytes[0x20];
};

void AnimationSystemUtils_UtilsClipData_dtor(InnerItem*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArray_DestructItems_InteractionUtils(void* self, uint32_t index, uint32_t count) throw();

struct Entry {
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase items;                // 0x18
    uint8_t pad1c[0xc];
    BSFixedString name;                // 0x28
    uint8_t pad30[8];

    void Destroy() {
        name.~BSFixedString();
        InnerItem* inner = (InnerItem*)allocator.data;
        if (inner) {
            uint32_t n = items.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    AnimationSystemUtils_UtilsClipData_dtor(inner);
                    ++inner;
                    --i;
                } while (i != 0);
            }
            allocator.Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
    }
};

struct EntryArray {
    void* unknown00;
    Entry* data;             // 0x08
    uint32_t capacity;                 // 0x10
    uint32_t pad14;
    BSTArrayBase base;                 // 0x18

    void BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove(uint32_t index, uint32_t count);
};

void EntryArray::BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size) {
        Entry* entry = data;
        if (entry) {
            uint32_t n = base.size;
            if (n != 0) {
                uint64_t i = n;
                do {
                    entry->Destroy();
                    ++entry;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    } else {
        BSTArray_DestructItems_InteractionUtils(this, aiIndex, aiHowMany);
        base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(Entry));
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_InteractionUtils_InteractionData_BSScrapArrayAllocator_Remove

// @f4 0x1401a24e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CollectQualifyingSubgraphsHelperData {

extern void BSTArrayBase_dtor(BSTArrayBase*);


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<const BGSKeyword*, BSScrapArrayAllocator> ScrapKeywords;
struct CollectQualifyingSubgraphsHelperData {
    ScrapKeywords keywords;
    SubgraphIdentifier subgraph;
    unsigned index;

};

template<>
// src: PC_PDB_2019 0x1401a24e0
void BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    CollectQualifyingSubgraphsHelperData* first = static_cast<CollectQualifyingSubgraphsHelperData*>(data) + aiIndex;
    for (unsigned i = 0; i < aiHowMany; ++i, ++first)
        first->~CollectQualifyingSubgraphsHelperData();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(CollectQualifyingSubgraphsHelperData));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CollectQualifyingSubgraphsHelperData

// @f4 0x1401a25a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_TESIdleForm_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESIdleForm_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1401a25e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_SetAllocSize {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSBehaviorRootDataArrayScrap::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1401a2620  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_CollectQualifyingIdlesHelperData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_CollectQualifyingIdlesHelperData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_CollectQualifyingIdlesHelperData(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_SetAllocSize_CollectQualifyingIdlesHelperData

// @f4 0x1401a2660  bscore/BSTArray.inl:451
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 48);
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1401a26a0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_InteractionCombatData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_InteractionCombatData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_InteractionCombatData(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_SetAllocSize_InteractionCombatData

// @f4 0x1401a26e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_InteractionData {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_InteractionData(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_InteractionData(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 56);
}
}   // namespace ns_BSTArray_SetAllocSize_InteractionData

// @f4 0x1401a2720  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_SetSize {
struct TESIdleForm;  // TESIdleForm
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TESIdleForm*, BSScrapArrayAllocator>
struct TESIdleFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TESIdleFormPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(TESIdleForm*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(TESIdleForm*));
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_TESIdleForm_BSScrapArrayAllocator_SetSize

// @f4 0x1401a27b0  gamebryo/corelibs/nimain/NiQuaternion.inl:154
namespace ns_NiQuaternion_ToRotation {
class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
    void SetCol(unsigned index, float x, float y, float z) {
        m_pEntry[index].Set(x, y, z, 0.0f);
    }
};
class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void ToRotation(NiMatrix3& rot) const;
};

// src: PC_PDB_2019 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3& rot) const
{
    float tx = 2.0f * m_fX;
    float ty = 2.0f * m_fY;
    float tz = 2.0f * m_fZ;
    float twx = tx * m_fW;
    float twy = ty * m_fW;
    float twz = tz * m_fW;
    float txx = tx * m_fX;
    float txy = ty * m_fX;
    float txz = tz * m_fX;
    float tyy = ty * m_fY;
    float tyz = tz * m_fY;
    float tzz = tz * m_fZ;

    rot.SetCol(0, 1.0f-(tyy+tzz), txy+twz, txz-twy);
    rot.SetCol(1, txy-twz, 1.0f-(txx+tzz), tyz+twx);
    rot.SetCol(2, txz+twy, tyz-twx, 1.0f-(txx+tyy));
}
}   // namespace ns_NiQuaternion_ToRotation

// @f4 0x1401a2b70  Havok/physics/physics/collide/shape/convex/hknpConvexShape.inl:184

extern uint8_t hknpConvexShape_convertVertexIdsToVertices_mask[];

void hknpConvexShape_convertVertexIdsToVertices(const hknpConvexShape* src, const unsigned char* indices, int index, __m128* __restrict out)
{
    uint16_t* arr = (uint16_t*)((char*)src + 0x30);
    __m128* table = (__m128*)((uintptr_t)arr + arr[1]);
    _mm_store_ps((float*)&out[0], table[indices[0]]);
    _mm_store_ps((float*)&out[1], table[hknpConvexShape_convertVertexIdsToVertices_mask[index + 1] & indices[1]]);
    _mm_store_ps((float*)&out[2], table[hknpConvexShape_convertVertexIdsToVertices_mask[index] & indices[2]]);
}

// @f4 0x1401a2bd0  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.inl:36
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSphereShape_createInPlace {
#define HK_DISABLE_MATH_CONSTRUCTORS


template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};


class hknpShape : public hkReferencedObject
{
public:
    __forceinline hknpShape(hkUint16 flags, hkUint8 dispatchType)
        : m_flagsAndBits(hkUint32(flags) | hkUint32(dispatchType) << 24)
    {
        m_properties = 0;
        m_userData = 0;
    }

    virtual hknpShapeType::Enum getType() const = 0;

    union
    {
        hkUint32 m_flagsAndBits;
        struct
        {
            hkUint16 m_flags;
            hkUint8 m_numShapeKeyBits;
            hkUint8 m_dispatchType;
        };
    };
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hknpConvexShape(hkUint16 flags, int numVertices, hkReal radius, int sizeOfBaseClass)
        : hknpShape(flags, 1)
    {
        m_convexRadius = radius;
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - offsetof(hknpConvexShape, m_vertices));
        m_vertices.m_size = hkUint16(numVertices);
    }

    virtual hknpShapeType::Enum getType() const;

    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
        : hknpConvexShape(1, 4, radius, sizeof(hknpSphereShape))
    {
        init(center);
    }

    virtual hknpShapeType::Enum getType() const;

    static hknpSphereShape* createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize);

protected:
    __forceinline void init(hkVector4fParameter center)
    {
        m_flags = 0x111;
        hkcdVertex* vertices = getVertices();
        vertices[0] = (const hkcdVertex&)center;
        vertices[1] = (const hkcdVertex&)center;
        vertices[2] = (const hkcdVertex&)center;
        vertices[3] = (const hkcdVertex&)center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }
};

// src: PC_PDB_2019 0x1401a2bd0
hknpSphereShape* hknpSphereShape::createInPlace(hkVector4f const& center, float radius, unsigned char* buffer, int bufferSize)
{
    hknpSphereShape* shape = new (buffer) hknpSphereShape(center, radius);
    shape->setMemorySizeAndFlags(0);
    return shape;
}
}   // namespace ns_hknpSphereShape_createInPlace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1401a2c90  bscore/BSTArray.inl:297
int64_t * BSTArray_TESIdleForm_BSScrapArrayAllocator_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 8;
  return argument2;
}

// @f4 0x1401a2cc0  bscore/BSTArray.inl:308
int64_t * BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}

// @f4 0x1401a2cf0  bscore/BSTArray.inl:308
int64_t * BSTArray_CollectQualifyingIdlesHelperData_BSScrapArrayAllocator_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x20 + *(int64_t *)(argument1 + 8);
  return argument2;
}

// @f4 0x1401a2d20  bscore/BSTArray.inl:308
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_end {
namespace InteractionUtils {
struct MarkerData {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
};
}

struct MarkerIterator {
    InteractionUtils::MarkerData* ptr;
};

// src: PC_PDB_2019 0x1401a2d20 (BSTArray end; name unverified)
class MarkerArray {
public:
    MarkerIterator BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_end();
private:
    void* allocator; void* data; void* unk10; uint32_t count;
};

MarkerIterator MarkerArray::BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_end()
{
    MarkerIterator result;
    if (count == 0) {
        result.ptr = nullptr;
    } else {
        result.ptr = (InteractionUtils::MarkerData*)((char*)data + count * sizeof(InteractionUtils::MarkerData));
    }
    return result;
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_end

// @f4 0x1401a2d50  bscore/BSTArray.inl:308
int64_t * BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_end(int64_t argument1,int64_t *argument2)
{
  if (*(uint32_t *)(argument1 + 0x18) == 0) {
    *argument2 = 0;
    return argument2;
  }
  *argument2 = *(int64_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x18) * 0x28;
  return argument2;
}

// @f4 0x1401a2d80  Havok/physics/physics/collide/shape/convex/hknpConvexShape.h:181
namespace ns_hknpConvexShape_getNumberOfFaces {
class hknpConvexShape
{
public:
    virtual int getNumberOfFaces() const;
};

// src: PC_PDB_2019 0x1401a2d80
int hknpConvexShape::getNumberOfFaces() const
{
    return 0;
}
}   // namespace ns_hknpConvexShape_getNumberOfFaces

// @f4 0x1401a2d90  Havok/physics/physics/collide/shape/convex/hknpConvexShape.inl:129
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShape_getSupportingVertex {
// src: PC_PDB_2019 0x1401a2d90 (hknpConvexShape::getSupportingVertex)
// src: Havok 2014.1.0 hkRelArray.h / hkRelArray.inl, hkcdVertex.h, hkcdSupportingVertex.inl
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const { return m_size; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};


class __declspec(align(16)) hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* svOut) const;
};

__forceinline void hkcdSupportingVertexPoints(const hkcdVertex* __restrict vertices, int numVertices, hkVector4fParameter direction, hkcdVertex* __restrict vertexOut)
{
    const hkVector4f* __restrict fvA = vertices;

    hk4xVector4 bestVertA;
    bestVertA.moveLoad(fvA);
    fvA += 4;
    int mainLoopVectors = numVertices - 4;

    // Q14: set directionAVec after loading bestVertA so stack spill order matches original
    hk4xSingle directionAVec;
    directionAVec.setVector(direction);

    hk4xReal bestDotA;
    bestDotA.setDot<3>(directionAVec, bestVertA);

    while (mainLoopVectors > 0)
    {
        hk4xVector4 vertA;
        vertA.moveLoad(fvA);
        hk4xReal curDotA;
        curDotA.setDot<3>(directionAVec, vertA);
        hk4xVector4 cmp;
        cmp.setBroadcast(curDotA);
        hk4xMask compA;
        bestDotA.less(cmp, compA);

        bestDotA.setSelect(compA, curDotA, bestDotA);
        bestVertA.setSelect(compA, vertA, bestVertA);

        fvA += 4;
        mainLoopVectors -= 4;
    }

    hkVector4f bestA;
    {
        hkVector4fComparison cmp1gt0 = bestDotA.getReal<1>().greater(bestDotA.getReal<0>());
        hkVector4fComparison cmp3gt2 = bestDotA.getReal<3>().greater(bestDotA.getReal<2>());

        hkSimdFloat32 bestDotA01;
        bestDotA01.setSelect(cmp1gt0, bestDotA.getReal<1>(), bestDotA.getReal<0>());
        hkVector4f bestVertA01;
        bestVertA01.setSelect(cmp1gt0, bestVertA.getVector<1>(), bestVertA.getVector<0>());
        hkSimdFloat32 bestDotA23;
        bestDotA23.setSelect(cmp3gt2, bestDotA.getReal<3>(), bestDotA.getReal<2>());
        hkVector4f bestVertA23;
        bestVertA23.setSelect(cmp3gt2, bestVertA.getVector<3>(), bestVertA.getVector<2>());

        hkVector4fComparison a01GTa23 = bestDotA01.greater(bestDotA23);
        bestA.setSelect(a01GTa23, bestVertA01, bestVertA23);
    }
    *(hkVector4f*)vertexOut = bestA;
}

void hknpConvexShape::getSupportingVertex(const hkVector4f& direction, hkcdVertex* svOut) const
{
    hkcdSupportingVertexPoints(m_vertices.begin(), m_vertices.getSize(), direction, svOut);
}
}   // namespace ns_hknpConvexShape_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1401a30d0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.h:172
namespace ns_hknpConvexShape_getType {
namespace hknpShapeType
{
enum Enum
{
    CONVEX_SHAPE = 0
};
}

class hknpShape
{
public:
    virtual ~hknpShape() {}
};

class hknpConvexShape : public hknpShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

// src: PC_PDB_2019 0x1401a30d0
hknpShapeType::Enum hknpConvexShape::getType() const
{
    return hknpShapeType::CONVEX_SHAPE;
}
}   // namespace ns_hknpConvexShape_getType

// @f4 0x1401a30e0  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.h:50
namespace ns_hknpSphereShape_getType {
struct hknpSphereShape
{
    int hknpSphereShape_getType();
};

int hknpSphereShape::hknpSphereShape_getType()
{
    return hknpShapeType::SPHERE;
}
}   // namespace ns_hknpSphereShape_getType

// @f4 0x1401a30f0  Havok/common/base/math/vector/sse/hkssesimdreal.inl:181
namespace ns_hkSimdFloat32_greater {
// src: Havok hkVector4Comparison
struct LocalHkVector4Comparison
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkSimdFloat32
{
    LocalHkVector4Comparison hkSimdFloat32_greater(const hkSimdFloat32& other) const; // greater
    __m128 quad;
};

LocalHkVector4Comparison hkSimdFloat32::hkSimdFloat32_greater(const hkSimdFloat32& a) const
{
    LocalHkVector4Comparison result;
    result.mask = _mm_cmplt_ps(a.quad, quad);
    return result;
}
}   // namespace ns_hkSimdFloat32_greater

// @f4 0x1401a3100  Havok/physics/physics/collide/shape/convex/hknpConvexShape.inl:74
uint32_t hknpConvexShape_init(uint64_t self, uint64_t numVertices, float radius, uint64_t sizeOfBaseClass)
{
    *reinterpret_cast<uint16_t*>(self + 0x10) = (*reinterpret_cast<const uint16_t*>(self + 0x10) | 1);
    *reinterpret_cast<float*>(self + 0x14) = radius;
    *reinterpret_cast<uint16_t*>(self + 0x30) = static_cast<uint16_t>(numVertices);
    *reinterpret_cast<uint16_t*>(self + 0x32) = (((static_cast<uint16_t>(sizeOfBaseClass) + 15) & static_cast<uint16_t>(0xfff0)) - 0x30);
    return 0xfff0;
}

// @f4 0x1401a3130  Havok/physics/physics/collide/shape/hknpShape.inl:60
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt13And20And12And18And14And10(uint8_t* fields, uint8_t value) {
    fields[19] = value;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[18] = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
}

// @f4 0x1401a3150  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.inl:20
void hknpSphereShape_init(void* rcx, void* rdx)
{
    uint16_t* wordPtr = (uint16_t*)((uint8_t*)rcx + 0x10);
    *wordPtr = 0x111;

    uint8_t* basePtr = (uint8_t*)rcx + 0x30;
    __m128 xmm0 = *(__m128*)rdx;
    uint16_t offset = *((uint16_t*)(basePtr + 2));
    uint8_t* __restrict destPtr = basePtr + offset;

    *(__m128*)(destPtr) = xmm0;
    *(__m128*)(destPtr + 0x10) = xmm0;
    *(__m128*)(destPtr + 0x20) = xmm0;
    *(__m128*)(destPtr + 0x30) = xmm0;

    uint32_t* floatPtr = (uint32_t*)(destPtr + 0xc);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x1c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x2c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x3c);
    *floatPtr = 0x3f000000;
}

// @f4 0x1401a31a0  Havok/common/base/math/vector/mx/hkmxrealf.inl:644
// Four lane masks: the first is a float mask, the others are stored as integer masks.  src: reasoned name
struct LaneMasks {
    __m128 x;   // 0x00
    __m128i y;  // 0x10
    __m128i z;  // 0x20
    __m128i w;  // 0x30
};

// Produces the per-lane "first less than second" masks of the two four-float blocks.  src: reasoned name
void hkMxRealf_4_less(const LaneMasks* a, const LaneMasks* b, LaneMasks* result)
{
    __m128 ax = a->x;
    __m128 ay = _mm_castsi128_ps(a->y);
    __m128 aw = _mm_castsi128_ps(a->w);
    __m128 az = _mm_castsi128_ps(a->z);

    result->x = _mm_cmplt_ps(ax, b->x);
    result->y = _mm_castps_si128(_mm_cmplt_ps(ay, _mm_castsi128_ps(b->y)));
    result->z = _mm_castps_si128(_mm_cmplt_ps(az, _mm_castsi128_ps(b->z)));
    result->w = _mm_castps_si128(_mm_cmplt_ps(aw, _mm_castsi128_ps(b->w)));
}

// @f4 0x1401a31e0  Havok/common/base/math/vector/mx/hkmxvectorf.inl:279
namespace ns_hkMxVectorf_4_moveLoad {
// addr: 0x1401a31e0
// src: reasoned name

struct __declspec(align(16)) Source {
    uint64_t data[8];
};

void hkMxVectorf_4_moveLoad(Source* __restrict a, Source* __restrict v)
{
    *a = *v;
}
}   // namespace ns_hkMxVectorf_4_moveLoad

// @f4 0x1401a3200  Havok/common/base/types/hkBaseTypes.h:799
namespace ns_hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint16_t value;
};

// Updates the object's field in place.
void hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith(Owner* p, uint16_t s) { p->value |= s; }
}   // namespace ns_hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith

// @f4 0x1401a3210  Havok/common/base/math/vector/mx/hkmxvectorf.inl:187
struct Matrix { __m128 a,b,c,d; void hkMxVectorf_4_setBroadcast(const Matrix& other); };
void Matrix::hkMxVectorf_4_setBroadcast(const Matrix& other) { a=other.a;b=other.b;c=other.c;d=other.d; }

// @f4 0x1401a3230  Havok/common/base/math/matrix/hkMatrix3f.inl:365
extern "C" __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" __m128 g_vectorfConstants_31_m128_f32_0;

extern "C" void hkMatrix3f_setIdentity(void* self)
{
    __m128 a = g_vectorfConstants_29_m128_f32_0;
    __m128 b = g_vectorfConstants_30_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<__m128*>(self) = a;
    a = g_vectorfConstants_31_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x10) = b;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x20) = a;
}

// @f4 0x1401a3260  Havok/common/base/object/HkReferencedObject.inl:44
struct PackedFlags {
    uint8_t unk00[8];
    long bits;
};

// Atomically replaces the upper 16 bits of the packed word, keeping the lower 16.
void hkReferencedObject_setMemorySizeAndFlags(PackedFlags* flags, uint32_t high)
{
    high <<= 16;
    for (;;) {
        long old = flags->bits;
        long updated = (old & 0xffff) | high;
        if (_InterlockedCompareExchange(&flags->bits, updated, old) == old)
            break;
    }
}

// @f4 0x1401a3290  Havok/common/base/math/vector/mx/hkmxrealf.inl:573
namespace ns_hkMxRealf_4_setSelect {
struct hkMxRealf_4_setSelect_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxRealf_4_setSelect(hkMxRealf_4_setSelect_Struct* self, const hkMxRealf_4_setSelect_Struct* mask, const hkMxRealf_4_setSelect_Struct* trueValue, const hkMxRealf_4_setSelect_Struct* falseValue)
{
    __m128 v0 = mask->unk00;
    __m128 v1 = _mm_and_ps(trueValue->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, falseValue->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = mask->unk10;
    __m128 v4 = _mm_and_ps(trueValue->unk10, v3);
    v3 = _mm_andnot_ps(v3, falseValue->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = mask->unk20;
    __m128 v6 = _mm_and_ps(trueValue->unk20, v5);
    v5 = _mm_andnot_ps(v5, falseValue->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = mask->unk30;
    __m128 v8 = _mm_and_ps(trueValue->unk30, v7);
    v7 = _mm_andnot_ps(v7, falseValue->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace ns_hkMxRealf_4_setSelect

// @f4 0x1401a32f0  Havok/common/base/math/vector/mx/hkmxvectorf.inl:1297
namespace ns_hkMxVectorf_4_setSelect {
struct hkMxRealf_4_setSelect_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxVectorf_4_setSelect(hkMxRealf_4_setSelect_Struct* self, const hkMxRealf_4_setSelect_Struct* mask, const hkMxRealf_4_setSelect_Struct* trueValue, const hkMxRealf_4_setSelect_Struct* falseValue)
{
    __m128 v0 = mask->unk00;
    __m128 v1 = _mm_and_ps(trueValue->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, falseValue->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = mask->unk10;
    __m128 v4 = _mm_and_ps(trueValue->unk10, v3);
    v3 = _mm_andnot_ps(v3, falseValue->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = mask->unk20;
    __m128 v6 = _mm_and_ps(trueValue->unk20, v5);
    v5 = _mm_andnot_ps(v5, falseValue->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = mask->unk30;
    __m128 v8 = _mm_and_ps(trueValue->unk30, v7);
    v7 = _mm_andnot_ps(v7, falseValue->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace ns_hkMxVectorf_4_setSelect

// @f4 0x1401a3350  Havok/common/base/math/vector/sse/hkssesimdreal.inl:322
namespace ns_hkSimdFloat32_setSelect {
// src: Havok hkVector4Comparison
struct hkVector4fComparison
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkSimdFloat32
{
    void hkSimdFloat32_setSelect(const hkVector4fComparison& comp, const hkSimdFloat32& a, const hkSimdFloat32& b); // setSelect
    __m128 quad;
};

void hkSimdFloat32::hkSimdFloat32_setSelect(const hkVector4fComparison& comp, const hkSimdFloat32& trueValue, const hkSimdFloat32& falseValue)
{
    quad = _mm_or_ps(_mm_and_ps(comp.mask, trueValue.quad), _mm_andnot_ps(comp.mask, falseValue.quad));
}
}   // namespace ns_hkSimdFloat32_setSelect

// @f4 0x1401a3370  Havok/common/base/math/vector/mx/hkmxsinglef.inl:40
void hkMxSinglef_4_setVector(__m128* dst, const __m128* src) {
    *dst = *src;
}

// @f4 0x1429aea40  shared/misc/BGSInteractionUtils.cpp:100
namespace ns_init_CutNavmeshWhenLandedKeywordDO_SC {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char CutNavmeshWhenLandedKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CutNavmeshWhenLandedKeywordDO_SC();

void init_CutNavmeshWhenLandedKeywordDO_SC()
{
    BGSDefaultObject_ctor(CutNavmeshWhenLandedKeywordDO_SC, "CutNavmeshWhenLandedKeyword_DO", 4, "Keyword used to indicate that a flying actor should cut the navmesh when landed on the ground (not in perches)");
    atexit_atonexit(atexit_CutNavmeshWhenLandedKeywordDO_SC);
}
}   // namespace ns_init_CutNavmeshWhenLandedKeywordDO_SC

// @f4 0x1429aea80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSInteractionUtils {
extern float DEG_1_BGSInteractionUtils;
extern float DEG_15_BGSInteractionUtils;

// Derives one global setting from another at startup.
void init_DEG_15_BGSInteractionUtils()
{
    DEG_15_BGSInteractionUtils = DEG_1_BGSInteractionUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSInteractionUtils

// @f4 0x1429aeaa0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSInteractionUtils {
extern float DEG_TO_RAD_BGSInteractionUtils;
extern float DEG_1_BGSInteractionUtils;

void init_DEG_1_BGSInteractionUtils()
{
    DEG_1_BGSInteractionUtils = DEG_TO_RAD_BGSInteractionUtils;
}
}   // namespace ns_init_DEG_1_BGSInteractionUtils

// @f4 0x1429aeac0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSInteractionUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInteractionUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSInteractionUtils, 0);
}

// @f4 0x1429aead0  shared/misc/BGSInteractionUtils.cpp:99
namespace ns_init_FurnitureAllowEnterThroughGeometryDO_SC {
extern unsigned char FurnitureAllowEnterThroughGeometryDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FurnitureAllowEnterThroughGeometryDO_SC();

void init_FurnitureAllowEnterThroughGeometryDO_SC()
{
    BGSDefaultObject_ctor(FurnitureAllowEnterThroughGeometryDO_SC, "FurnitureAllowEnterThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the enter anim being blocked.  Use only for one-off furniture where it is intended that the animations pass through world geometry");
    atexit_atonexit(atexit_FurnitureAllowEnterThroughGeometryDO_SC);
}
}   // namespace ns_init_FurnitureAllowEnterThroughGeometryDO_SC

// @f4 0x1429aeb10  shared/misc/BGSInteractionUtils.cpp:98
namespace ns_init_FurnitureAllowExitThroughGeometryDO_SC {
extern unsigned char FurnitureAllowExitThroughGeometryDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FurnitureAllowExitThroughGeometryDO_SC();

void init_FurnitureAllowExitThroughGeometryDO_SC()
{
    BGSDefaultObject_ctor(FurnitureAllowExitThroughGeometryDO_SC, "FurnitureAllowExitThroughGeometry_DO", 4, "Keyword used to indicate that we should not check for the exit anim being blocked.  Mainly for ambush furniture.");
    atexit_atonexit(atexit_FurnitureAllowExitThroughGeometryDO_SC);
}
}   // namespace ns_init_FurnitureAllowExitThroughGeometryDO_SC

// @f4 0x1429aeb50  shared/misc/BGSInteractionUtils.cpp:95
namespace ns_init_GunnerSeatKeywordDO_SC {
extern unsigned char GunnerSeatKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_GunnerSeatKeywordDO_SC();

void init_GunnerSeatKeywordDO_SC()
{
    BGSDefaultObject_ctor(GunnerSeatKeywordDO_SC, "GunnerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount acctor where the gunner goes");
    atexit_atonexit(atexit_GunnerSeatKeywordDO_SC);
}
}   // namespace ns_init_GunnerSeatKeywordDO_SC

// @f4 0x1429aeb90  shared/misc/BGSInteractionUtils.cpp:94
extern unsigned char PassengerMountKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PassengerMountKeywordDO_SC();

void init_PassengerMountKeywordDO_SC()
{
    BGSDefaultObject_ctor(PassengerMountKeywordDO_SC, "PassengerMountKeyword_DO", 4, "Keyword used to flag things that can have passengers");
    atexit_atonexit(atexit_PassengerMountKeywordDO_SC);
}

// @f4 0x1429aebd0  shared/misc/BGSInteractionUtils.cpp:96
namespace ns_init_PassengerSeatKeywordDO_SC {
extern unsigned char PassengerSeatKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PassengerSeatKeywordDO_SC();

void init_PassengerSeatKeywordDO_SC()
{
    BGSDefaultObject_ctor(PassengerSeatKeywordDO_SC, "PassengerSeatKeyword_DO", 4, "Keyword that should match the attach point on a PassengerMount actor where the passenger goes");
    atexit_atonexit(atexit_PassengerSeatKeywordDO_SC);
}
}   // namespace ns_init_PassengerSeatKeywordDO_SC

// @f4 0x1429aec10  shared/misc/BGSInteractionUtils.cpp:101
namespace ns_init_StayInFurnitureOnDeathKeywordDO_SC {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject StayInFurnitureOnDeathKeywordDO_SC;

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_StayInFurnitureOnDeathKeywordDO_SC();

// Dynamic initializer: registers the "StayInFurnitureOnDeathKeyword_DO" keyword slot and its release at exit.
void init_StayInFurnitureOnDeathKeywordDO_SC()
{
    BGSDefaultObject_ctor(&StayInFurnitureOnDeathKeywordDO_SC, "StayInFurnitureOnDeathKeyword_DO", 4, "Keyword used on an actor to indicate that they shouldn't be forced out of their furniture when they die");
    atexit_atonexit(atexit_StayInFurnitureOnDeathKeywordDO_SC);
}
}   // namespace ns_init_StayInFurnitureOnDeathKeywordDO_SC

// @f4 0x1429aec50  shared/misc/BGSInteractionUtils.cpp:97
namespace ns_init_VehicleLinkedRefKeywordDO_SC {
extern unsigned char VehicleLinkedRefKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VehicleLinkedRefKeywordDO_SC();

void init_VehicleLinkedRefKeywordDO_SC()
{
    BGSDefaultObject_ctor(VehicleLinkedRefKeywordDO_SC, "VehicleLinkedRefKeyword_DO", 4, "Keyword used when a linked ref is the vehicle an actor should get onto/into if they desire to ride one");
    atexit_atonexit(atexit_VehicleLinkedRefKeywordDO_SC);
}
}   // namespace ns_init_VehicleLinkedRefKeywordDO_SC

// @f4 0x1429aec90  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSInteractionUtils;
extern float fBS2HkScaleSC_BGSInteractionUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSInteractionUtils()
{
    fBS2HkScaleSC_BGSInteractionUtils = 1.0f / fHk2BSScaleSC_BGSInteractionUtils;
}

// @f4 0x1429aed90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInteractionUtils {
extern float DEG_15_BGSInteractionUtils;
extern float fMaxAngleToConsiderForwardC_BGSInteractionUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInteractionUtils()
{
    fMaxAngleToConsiderForwardC_BGSInteractionUtils = DEG_15_BGSInteractionUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInteractionUtils

// @f4 0x1429aedb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSInteractionUtils {
extern float DEG_1_BGSInteractionUtils;
extern float fSmallAngleS_BGSInteractionUtils;

void init_Movement_Constants_fSmallAngleS_BGSInteractionUtils()
{
    fSmallAngleS_BGSInteractionUtils = DEG_1_BGSInteractionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSInteractionUtils

// @f4 0x1429aedd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInteractionUtils {
extern float DEG_1_BGSInteractionUtils;
extern float fSmallAngleSpeedS_BGSInteractionUtils;

void init_Movement_Constants_fSmallAngleSpeedS_BGSInteractionUtils()
{
    fSmallAngleSpeedS_BGSInteractionUtils = DEG_1_BGSInteractionUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInteractionUtils

// @f4 0x1429aedf0  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_BGSInteractionUtils;
extern "C" float vBS2HkScaleSC_BGSInteractionUtils;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSInteractionUtils;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSInteractionUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSInteractionUtils()
{
    float v = fBS2HkScaleSC_BGSInteractionUtils;
    vBS2HkScaleSC_BGSInteractionUtils = v;
    vBS2HkScaleSC_m128_f32_1_BGSInteractionUtils = v;
    vBS2HkScaleSC_m128_f32_2_BGSInteractionUtils = v;
}

// @f4 0x1429aee20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInteractionUtils {
extern "C" float fHk2BSScaleSC_BGSInteractionUtils;
extern "C" float vHk2BSScaleSC_BGSInteractionUtils;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSInteractionUtils;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSInteractionUtils;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSInteractionUtils()
{
    float v = fHk2BSScaleSC_BGSInteractionUtils;
    vHk2BSScaleSC_BGSInteractionUtils = v;
    vHk2BSScaleSC_m128_f32_1_BGSInteractionUtils = v;
    vHk2BSScaleSC_m128_f32_2_BGSInteractionUtils = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInteractionUtils

// @f4 0x142b59360
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}

// @f4 0x142b59420
namespace ns_atexit_CutNavmeshWhenLandedKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CutNavmeshWhenLandedKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_CutNavmeshWhenLandedKeywordDO_SC() { BGSDefaultObject_dtor(&CutNavmeshWhenLandedKeywordDO_SC); }
}   // namespace ns_atexit_CutNavmeshWhenLandedKeywordDO_SC

// @f4 0x142b59430
namespace ns_atexit_FurnitureAllowEnterThroughGeometryDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureAllowEnterThroughGeometryDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_FurnitureAllowEnterThroughGeometryDO_SC() { BGSDefaultObject_dtor(&FurnitureAllowEnterThroughGeometryDO_SC); }
}   // namespace ns_atexit_FurnitureAllowEnterThroughGeometryDO_SC

// @f4 0x142b59440
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureAllowExitThroughGeometryDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_FurnitureAllowExitThroughGeometryDO_SC() { BGSDefaultObject_dtor(&FurnitureAllowExitThroughGeometryDO_SC); }

// @f4 0x142b59450
namespace ns_atexit_GunnerSeatKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GunnerSeatKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_GunnerSeatKeywordDO_SC() { BGSDefaultObject_dtor(&GunnerSeatKeywordDO_SC); }
}   // namespace ns_atexit_GunnerSeatKeywordDO_SC

// @f4 0x142b59460
namespace ns_atexit_PassengerMountKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PassengerMountKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PassengerMountKeywordDO_SC() { BGSDefaultObject_dtor(&PassengerMountKeywordDO_SC); }
}   // namespace ns_atexit_PassengerMountKeywordDO_SC

// @f4 0x142b59470
namespace ns_atexit_PassengerSeatKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PassengerSeatKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PassengerSeatKeywordDO_SC() { BGSDefaultObject_dtor(&PassengerSeatKeywordDO_SC); }
}   // namespace ns_atexit_PassengerSeatKeywordDO_SC

// @f4 0x142b59480
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StayInFurnitureOnDeathKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_StayInFurnitureOnDeathKeywordDO_SC() { BGSDefaultObject_dtor(&StayInFurnitureOnDeathKeywordDO_SC); }

// @f4 0x142b59490
namespace ns_atexit_VehicleLinkedRefKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VehicleLinkedRefKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_VehicleLinkedRefKeywordDO_SC() { BGSDefaultObject_dtor(&VehicleLinkedRefKeywordDO_SC); }
}   // namespace ns_atexit_VehicleLinkedRefKeywordDO_SC
