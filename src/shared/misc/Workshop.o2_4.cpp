// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <functional>
#include "MemoryManager.h"
#include "ActorValueOwner.h"
#include <type_traits>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include <vector>
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/Point3.h"
#include "shared/RefCounted.h"
#include "shared/ReferenceHandle.h"
#include "shared/TargetHandle.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "BSTSingletonImplicit.h"
#include "shared/FixedString.h"
#include "shared/HandleRefObject.h"
#include "shared/HandleManager.h"
#include "ActorValue.h"
#include "shared/Resource.h"
#include "shared/ResourceSlot.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiAVObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "shared/TESCondition.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/Form.h"
#include "types/TESObjectCELL.h"
#include "types/BGSKeyword.h"
#include "types/BGSPrimitive.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLocation.h"
#include "types/BGSLocationRefType.h"
#include "types/ExtraDataList.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BaseExtraList.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSConstructibleObject.h"
#include "types/TESFullName.h"
#include "types/INSTANCE_FILTER.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/ITEM_REMOVE_REASON.h"
#include "enums/LOGIC_OPERATION_VALUE.h"
#include "enums/UserEvents.h"

// @f4 0x1401ee010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_3917b636_operator_call

// @f4 0x1401ee060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Workshop_lambda_4b841932_operator_call

// @f4 0x1401ee0d0  bsmain/Setting.h:704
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

int Workshop_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x1401ee130  bsmain/Setting.h:728
namespace ns_Workshop_lambda_8070c6ed_operator_call {
// Workshop_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t Workshop_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::Workshop_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_8070c6ed_operator_call

// @f4 0x1401ee670  shared/misc/Workshop.cpp:15269
namespace ns_Workshop_FindNearbyWorkshop {
class TESObjectREFR;

class Workshop
{
public:
    enum StartWorkshopStatus : uint8_t
    {
        kNone = 0,
        kStarted = 1,
        kAlreadyOwned = 2,
        kBlocked = 3
    };

    static TESObjectREFR* FindNearbyWorkshop(StartWorkshopStatus& arStatus);
};

extern TESObjectREFR* pPlayer_2;
extern uint8_t Workshop_bEnabled;

extern "C" TESObjectREFR* Workshop_FindNearestValidWorkshop(const TESObjectREFR& object);
extern "C" bool TESObjectREFR_IsActivationBlocked(const TESObjectREFR* object);
extern "C" bool PlayerCharacter_IsGodMode();

// src: PC_PDB_2019 0x1401ee670
TESObjectREFR* Workshop::FindNearbyWorkshop(StartWorkshopStatus& arStatus)
{
    arStatus = kStarted;
    TESObjectREFR* workshop = Workshop_FindNearestValidWorkshop(*pPlayer_2);
    if (workshop) {
        if (Workshop_bEnabled != 0) {
            arStatus = kAlreadyOwned;
        } else if (TESObjectREFR_IsActivationBlocked(workshop) && !PlayerCharacter_IsGodMode()) {
            arStatus = kBlocked;
        } else {
            arStatus = kNone;
        }
    }
    return workshop;
}
}   // namespace ns_Workshop_FindNearbyWorkshop

// @f4 0x1401ee6f0  shared/misc/Workshop.cpp:15293
namespace ns_Workshop_StartNearbyWorkshop {
extern uint64_t pPlayer_2;
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void* Workshop_FindNearbyWorkshop();
void Workshop_ContextData_ctor(void* buffer, uint64_t value);
void Workshop_StartWorkshop(void* object);

struct Header
{
    uint8_t flag;
};

void* Workshop_StartNearbyWorkshop(Header* arStatus)
{
    void* object = Workshop_FindNearbyWorkshop();
    if (object != 0 && arStatus->flag == 0)
    {
        uint8_t workshopContext[0x30];
        Workshop_ContextData_ctor(workshopContext, pPlayer_2);
        if (Workshop_bEnabled == 0)
        {
            Workshop_StartWorkshop(object);
        }
        else
        {
            Workshop_ExitSignaled = 1;
            Workshop_AllowReentryOnExit = 1;
        }
        return object;
    }
    return object;
}
}   // namespace ns_Workshop_StartNearbyWorkshop

// @f4 0x1401ee7d0  shared/misc/Workshop.cpp:14162
namespace ns_Workshop_GetGeneratedPower {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct TESObjectREFR
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[832];
    uint64_t m_uField0x340;  // 0x340
};

// src: reasoned name
int Workshop_GetGeneratedPower(TESObjectREFR* arWorkshop)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(arWorkshop);
    return (int)arWorkshop->m_kField58.Method(object->m_uField0x340);
}
}   // namespace ns_Workshop_GetGeneratedPower

// @f4 0x1401ee810  shared/misc/Workshop.cpp:14167
namespace ns_Workshop_GetFood {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct TESObjectREFR
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[856];
    uint64_t m_uField0x358;  // 0x358
};

// src: reasoned name
int Workshop_GetFood(TESObjectREFR* arWorkshop)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(arWorkshop);
    return (int)arWorkshop->m_kField58.Method(object->m_uField0x358);
}
}   // namespace ns_Workshop_GetFood

// @f4 0x1401ee850  shared/misc/Workshop.cpp:14172
namespace ns_Workshop_GetWater {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct TESObjectREFR
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[864];
    uint64_t m_uField0x360;  // 0x360
};

// src: reasoned name
int Workshop_GetWater(TESObjectREFR* arWorkshop)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(arWorkshop);
    return (int)arWorkshop->m_kField58.Method(object->m_uField0x360);
}
}   // namespace ns_Workshop_GetWater

// @f4 0x1401ee890  shared/misc/Workshop.cpp:14177
namespace ns_Workshop_GetBeds {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x18];
    float (*m_pfn18)(void* aSelf, void* aArg);  // 0x18
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct TESObjectREFR
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x370];
    void* m_p370;  // 0x370
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetBeds(TESObjectREFR* arWorkshop)
{
    Object* obj = (Object*)BSTSingletonImplicit_ActorValue_QInstance(arWorkshop);
    float value = arWorkshop->m_inner.m_pVtbl->m_pfn18(&arWorkshop->m_inner, obj->m_p370);
    return (int)value;
}
}   // namespace ns_Workshop_GetBeds

// @f4 0x1401ee8d0  shared/misc/Workshop.cpp:14182
namespace ns_Workshop_GetSafety {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct TESObjectREFR
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x368];
    void* m_p368;  // 0x368
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetSafety(TESObjectREFR* arWorkshop)
{
    Object* obj = (Object*)BSTSingletonImplicit_ActorValue_QInstance(arWorkshop);
    float value = arWorkshop->m_inner.m_pVtbl->m_pfn8(&arWorkshop->m_inner, obj->m_p368);
    return (int)value;
}
}   // namespace ns_Workshop_GetSafety

// @f4 0x1401ee910  shared/misc/Workshop.cpp:14187
namespace ns_Workshop_GetPopulation {
class ValueSource {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float GetValue(void* context);
};

extern void* WorkshopPopulation_DO_pForm;

struct TESObjectREFR {
    int32_t Workshop_GetPopulation();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Reads the value for the current context as an integer.
int32_t TESObjectREFR::Workshop_GetPopulation() {
    void* context = WorkshopPopulation_DO_pForm;
    if (context) {
        return static_cast<int32_t>(source.GetValue(context));
    }
    return 0;
}
}   // namespace ns_Workshop_GetPopulation

// @f4 0x1401ee950  shared/misc/Workshop.cpp:14203
namespace ns_Workshop_GetHappiness {
struct Callback
{
    virtual void unknown000();
    virtual float GetFormComponentType(void* value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* WorkshopHappiness_DO_pForm;

int Workshop_GetHappiness(TESObjectREFR* arWorkshop)
{
    void* callbackData = WorkshopHappiness_DO_pForm;
    if (callbackData != NULL)
    {
        return (int)arWorkshop->unknown058.GetFormComponentType(callbackData);
    }
    return 0;
}
}   // namespace ns_Workshop_GetHappiness

// @f4 0x1401ee990  shared/misc/Workshop.cpp:14220
namespace ns_Workshop_GetHappinessRatingTarget {
struct Callback
{
    virtual void unknown000();
    virtual float GetFormComponentType(void* value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* WorkshopRatingHappinessTarget_DO_pForm;

int Workshop_GetHappinessRatingTarget(TESObjectREFR* arWorkshop)
{
    void* callbackData = WorkshopRatingHappinessTarget_DO_pForm;
    if (callbackData != NULL)
    {
        return (int)arWorkshop->unknown058.GetFormComponentType(callbackData);
    }
    return 0;
}
}   // namespace ns_Workshop_GetHappinessRatingTarget

// @f4 0x1401ee9d0  shared/misc/Workshop.cpp:14237
namespace ns_Workshop_GetHappinessTarget {
extern void* WorkshopRatingHappinessTarget_DO_pForm;
extern void* WorkshopHappiness_DO_pForm;

class Source
{
public:
    virtual void Dummy0();
    virtual float GetValue(void* key);
};

class TESObjectREFR
{
public:
    int Workshop_GetHappinessTarget();

    char pad[0x58];
    Source source;    // 0x58
};

int TESObjectREFR::Workshop_GetHappinessTarget()
{
    int b = 0;
    int a = b;
    if (WorkshopRatingHappinessTarget_DO_pForm)
        a = (int)source.GetValue(WorkshopRatingHappinessTarget_DO_pForm);
    if (WorkshopHappiness_DO_pForm)
        b = (int)source.GetValue(WorkshopHappiness_DO_pForm);
    return a - b;
}
}   // namespace ns_Workshop_GetHappinessTarget

// @f4 0x1401eea40  shared/misc/Workshop.cpp:14242
namespace ns_Workshop_GetHappinessRating {
struct ActorValueInfo;

extern ActorValueInfo* WorkshopRatingHappinessTarget_DO_pForm;
extern ActorValueInfo* WorkshopHappiness_DO_pForm;

// src: modding community (ActorValueOwner)
struct ActorValueOwner
{
    virtual void  unk00();
    virtual float GetValue(ActorValueInfo* info); // slot 1
};

struct Actor
{
    int32_t Workshop_GetHappinessRating();

    uint8_t         unk00[0x58];
    ActorValueOwner values; // 0x58
};

// Returns the difference between two of the actor's values, each truncated to a whole number.
int32_t Actor::Workshop_GetHappinessRating()
{
    int32_t second = 0;
    int32_t first = 0;
    if (WorkshopRatingHappinessTarget_DO_pForm)
    {
        first = static_cast<int32_t>(values.GetValue(WorkshopRatingHappinessTarget_DO_pForm));
    }
    if (WorkshopHappiness_DO_pForm)
    {
        second = static_cast<int32_t>(values.GetValue(WorkshopHappiness_DO_pForm));
    }
    return first - second;
}
}   // namespace ns_Workshop_GetHappinessRating

// @f4 0x1401eeb10  shared/misc/Workshop.cpp:14260
namespace ns_Workshop_GetFoodRating {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class TESObjectREFR {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* Workshop_WorkshopMissingFoodAVObject_pForm;

int Workshop_GetFoodRating(TESObjectREFR* arWorkshop)
{
    ValueContext* context = Workshop_WorkshopMissingFoodAVObject_pForm;
    float value = context ? arWorkshop->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetFoodRating

// @f4 0x1401eeb70  shared/misc/Workshop.cpp:14268
namespace ns_Workshop_GetWaterRating {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class TESObjectREFR {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* Workshop_WorkshopMissingWaterAVObject_pForm;

int Workshop_GetWaterRating(TESObjectREFR* arWorkshop)
{
    ValueContext* context = Workshop_WorkshopMissingWaterAVObject_pForm;
    float value = context ? arWorkshop->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetWaterRating

// @f4 0x1401eebd0  shared/misc/Workshop.cpp:14276
namespace ns_Workshop_GetSafetyRating {
extern void* Workshop_WorkshopMissingSafetyAVObject_pForm;

class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* context);
};

struct TESObjectREFR {
    int32_t Workshop_GetSafetyRating();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Returns -1 when the current value is positive, else 0.
int32_t TESObjectREFR::Workshop_GetSafetyRating() {
    void* context = Workshop_WorkshopMissingSafetyAVObject_pForm;
    float value = context ? source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetSafetyRating

// @f4 0x1401eec30  shared/misc/Workshop.cpp:14285
namespace ns_Workshop_GetBedsRating {
bool Workshop_HasEnoughBeds();

// 0 on success, -1 on failure.
int Workshop_GetBedsRating()
{
    return Workshop_HasEnoughBeds() ? 0 : -1;
}
}   // namespace ns_Workshop_GetBedsRating

// @f4 0x1401eec50  shared/misc/Workshop.cpp:208
namespace ns_Workshop_IsTurret {

struct TESObjectREFR
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    TESObjectREFR keywordQuery;
};

extern Form* WorkshopArmorRackKeyword_DO_pForm;
bool Actor_IsImmobile(Actor* actor);

inline Actor* AsActor(Form* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

inline bool HasExcludedKeyword(Form* reference)
{
    Actor* actor = AsActor(reference);
    if (actor && Actor_IsImmobile(actor))
    {
        Form* keyword = WorkshopArmorRackKeyword_DO_pForm;
        if (!keyword || keyword->formType != 4)
            keyword = 0;
        return actor->keywordQuery.HasKeyword(keyword, false);
    }
    return false;
}

Actor* Workshop_IsTurret(Form* apItem)
{
    if (apItem)
    {
        Actor* actor = AsActor(apItem);
        if (actor && Actor_IsImmobile(actor) && !HasExcludedKeyword(apItem))
            return actor;
    }
    return 0;
}
}   // namespace ns_Workshop_IsTurret

// @f4 0x1401eecf0  shared/misc/Workshop.cpp:196
namespace ns_Workshop_IsMannequin {

struct TESObjectREFR
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    TESObjectREFR keywordQuery;
};

extern Form* WorkshopArmorRackKeyword_DO_pForm;
bool Actor_IsImmobile(Actor* actor);

bool Workshop_IsMannequin(Form* apItem)
{
    if (apItem)
    {
        Actor* actor = apItem->formType == 0x41 ? static_cast<Actor*>(apItem) : 0;
        if (actor && Actor_IsImmobile(actor))
        {
            Form* keyword = WorkshopArmorRackKeyword_DO_pForm;
            if (!keyword || keyword->formType != 4)
                keyword = 0;
            if (actor->keywordQuery.HasKeyword(keyword, false))
                return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsMannequin

// @f4 0x1401eed60  shared/misc/Workshop.cpp:8473
namespace ns_Workshop_Repair {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
};

class Actor;
class ActorValueInfo;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};

struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void Release() throw() { DeleteThis(); }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESFileArray;
class TESForm {
public:
  void **methods;
  TESFileArray* pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  void SetDestroyed(bool abVal) throw();
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
class TESObjectREFR : public TESForm {
public:
  NiRefObject handleRef;
  char eventSinks[0x18];
  IAnimationGraphManagerHolder animGraphHolder;
  char keywordBase[8];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
};

enum ACTOR_LIFE_STATE { kAlive, kDying, kDead, kUnconscious, kReanimate, kRecycle, kRestrained, kEssentialDown };
struct ActorState {
  void *movementStateVtable;
  unsigned int moveMode : 14;
  unsigned int flyState : 3;
  ACTOR_LIFE_STATE lifeState : 4;
  unsigned int knockState : 4;
  unsigned int otherStates : 7;
  ACTOR_LIFE_STATE GetLifeState() const { return lifeState; }
  void SetLifeStateBits(ACTOR_LIFE_STATE aeState) { lifeState = aeState; }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x20];
  ActorState actorState;

  bool IsImmobile() const throw();
  void SetEssentialDown(bool abValue) throw();
  void SetUnconscious(bool abFlag) throw();
  void UpdateAfterRevive() throw() {
    typedef void (*Fn)(Actor *);
    reinterpret_cast<Fn>(methods[256])(this);
  }
};

class BGSDestructibleObjectForm {
public:
  static void ClearDestruction(TESObjectREFR *apRef) throw();
};
namespace PowerUtils {
bool ItemCanBePowered(const TESObjectREFR &arRefr) throw();
void SetInitialState(TESObjectREFR &arRefr) throw();
}

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *apObject) throw() : ptr(apObject) {
    if (ptr)
      _InterlockedIncrement(&ptr->handleRef.m_uiRefCount);
  }
  ~NiPointer() throw() {
    if (ptr) {
      NiRefObject *base = &ptr->handleRef;
      long count = _InterlockedExchangeAdd(&base->m_uiRefCount, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->Release();
    }
  }
};

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();
};

extern BGSKeyword *Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemRepairedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem) : workshop(apWorkshop), item(apItem) {}
};
template <class E> BSTEventSource<E> &QSource() throw();
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();
bool IsPowered(TESObjectREFR &arRefr) throw();
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) throw();
void QueueResourceRecalculation(TESObjectREFR &arWorkshop) throw();

static inline bool IsLifeState(ACTOR_LIFE_STATE aeState, ACTOR_LIFE_STATE aeTarget) { return aeState == aeTarget; }

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

// src: PC_PDB_2019 0x1401eed60
void Repair(TESObjectREFR &arRepairRef) {
  BGSDestructibleObjectForm::ClearDestruction(&arRepairRef);
  arRepairRef.SetDestroyed(false);
  Actor *pActor = AsActor(&arRepairRef);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arRepairRef)) {
    const Actor *pTurret = IsTurret(&arRepairRef);
    if (pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f)) {
      if (IsLifeState(pActor->actorState.GetLifeState(), kUnconscious))
        pActor->actorState.SetLifeStateBits(kEssentialDown);
      pActor->SetEssentialDown(false);
      pActor->UpdateAfterRevive();
      if (PowerUtils::ItemCanBePowered(*pActor)) {
        bool bPowered = IsPowered(*pActor);
        if (bPowered)
          pActor->actorState.SetLifeStateBits(kUnconscious);
        pActor->SetUnconscious(!bPowered);
      }
      HandleTurretLifeStateChange(*pActor);
    }
  }
  TESObjectREFR *pWorkshop = arRepairRef.pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
  if (pWorkshop)
    QSource<ItemRepairedEvent>().Notify(ItemRepairedEvent(pWorkshop, &arRepairRef));
  BSFixedString resetEvent("Reset");
  arRepairRef.animGraphHolder.NotifyAnimationGraph(resetEvent);
  PowerUtils::SetInitialState(arRepairRef);
  if (pWorkshop && !((arRepairRef.formFlags >> 24) & 1))
    QueueResourceRecalculation(*pWorkshop);
}
} // namespace Workshop
}   // namespace ns_Workshop_Repair

// @f4 0x1401eef60  shared/misc/Workshop.cpp:15517
namespace ns_Workshop_UpdateOffline {
// Clear while the work is still pending.
extern bool Workshop_bEnabled;
void Workshop_ProcessResourceRecalculations();

void Workshop_UpdateOffline()
{
    if (!Workshop_bEnabled)
    {
        Workshop_ProcessResourceRecalculations();
    }
}
}   // namespace ns_Workshop_UpdateOffline

// @f4 0x1401f2c20  shared/misc/Workshop.cpp:15492
namespace ns_Workshop_UpdateForegroundReferenceJob {
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_bEditMode;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t Workshop_hPlacementItem;
extern uint8_t Workshop_bActiveEdit;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Result {
    uint32_t val;
    Result() {}
};

Result Workshop_UpdateForegroundReference_Workshop_FindWorkshopEditItem(void*, bool);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void**);
bool TESObjectREFR_IsSpline(void*);
Result Workshop_UpdateForegroundReference_Workshop_FindCurrentPowerGenerator(void*, bool);

void Workshop_UpdateForegroundReferenceJob(void* arContext)
{
    void* spworkshopRef;
    if (Workshop_bEnabled != 0)
    {
        if (Workshop_bEditMode != 0)
        {
            if (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull || Workshop_bActiveEdit == 0)
            {
                Workshop_UpdateForegroundReference_Workshop_FindWorkshopEditItem(arContext, true);
            }
        }
        spworkshopRef = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spworkshopRef);
        void* obj = spworkshopRef;
        if (obj != nullptr)
        {
            if (TESObjectREFR_IsSpline(obj))
            {
                Workshop_UpdateForegroundReference_Workshop_FindCurrentPowerGenerator(arContext, false);
            }
            Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
            if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
            {
                ((void(*)(Inner*))inner->vtbl[1])(inner);
            }
        }
    }
}
}   // namespace ns_Workshop_UpdateForegroundReferenceJob

// @f4 0x1401f2ce0  shared/misc/Workshop.cpp:15452
namespace ns_Workshop_IsWorkshopActi {
struct Interface
{
    virtual void unknown000();
    virtual bool GetFormComponentType(void* pointer, uint32_t value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* Workshop_WorkshopKeyword_pForm;

bool Workshop_IsWorkshopActi(TESObjectREFR* arRefr)
{
    void* pointer = Workshop_WorkshopKeyword_pForm;
    if (pointer != NULL && arRefr->unknown050.GetFormComponentType(pointer, 0))
        return true;
    return false;
}
}   // namespace ns_Workshop_IsWorkshopActi

// @f4 0x1401f2e00  shared/misc/Workshop.cpp:16553
namespace ns_Workshop_IsWorkshopItem {
class BGSKeyword;
class ExtraDataList;
class TESObjectREFR;

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopKeyword_pForm;

extern TESObjectREFR* ExtraDataList_GetLinkedRef(const ExtraDataList* list, BGSKeyword* keyword, bool allowEmpty);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, void* instanceData) const;
};

class TESObjectREFR {
public:
    virtual void VFunc000() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void VFunc005() {}
    virtual void VFunc006() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void VFunc032() {}
    virtual void VFunc033() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void VFunc04C() {}
    virtual void VFunc04D() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void VFunc070() {}
    virtual void VFunc071() {}
    virtual void SetEquipStateLocked() {}
    virtual void SendContainerChangedEvent() {}
    virtual void UnequipArmorFromSlot() {}
    virtual void RemoveAllObjectsWorn() {}
    virtual void PostRemoveWornObject() {}
    virtual void Set3DUpdateFlag() {}
    virtual void ClearAll3DUpdateFlags() {}
    virtual void AdjustItemWeight() {}
    virtual void AddObjecttoContainer() {}
    virtual void GetLookingAtLocation() {}
    virtual void GetMagicCaster() {}
    virtual void GetMagicTarget() {}
    virtual void IsChild() {}
    virtual void GetTemplateActorBase() {}
    virtual void SetTemplateActorBase() {}
    virtual void GetFaceNodeSkinned() {}
    virtual void GetFaceNode() {}
    virtual void ClampToGround() {}
    virtual void DetachHavok() {}
    virtual void InitHavok() {}
    virtual void Load3D() {}
    virtual void Release3DRelatedData() {}
    virtual void Set3D() {}
    virtual void ShouldBackgroundClone() {}
    virtual void IsReadyForAttach() {}
    virtual void VFunc08B() {}
    virtual void VFunc08C() {}
    virtual void GetFullyLoaded3D() {}
    virtual void Is3rdPersonVisible() {}
    virtual void PopulateGraphProjectsToLoad() {}
    virtual void GetTESModel() {}
    virtual void GetVisualsRace() {}
    virtual void GetPhysicsTransform() {}
    virtual void GetBoundMin() {}
    virtual void GetBoundMax() {}
    virtual void GetBehaviorRootNameOverrides() {}
    virtual void GetBehaviorRootNameReplacement() {}
    virtual void GetBehaviorRootData() {}
    virtual void OnHeadInitialized() {}
    virtual void InitNonNPCAnimation() {}
    virtual void CheckAndFixSkinAndBoneOrder() {}
    virtual void ModifyAnimationUpdateData() {}
    virtual void ShouldSaveAnimationOnUnloading() {}
    virtual void ShouldSaveAnimationOnSaving() {}
    virtual void ShouldPerformRevert() {}
    virtual void UpdateAnimation() {}
    virtual void CollectPickNodes() {}
    virtual void VFunc0A1() {}
    virtual void VFunc0A2() {}
    virtual void GetCurrentBiped() {}
    virtual void SetBiped() {}
    virtual void AttachWeapon() {}
    virtual void RemoveWeapon() {}
    virtual void CreateInventoryList() {}
    virtual void DestroyInventoryList() {}
    virtual void SetRunsInLow() {}
    virtual void SetObjectReference() {}
    virtual void MoveHavok() {}
    virtual void GetLinearVelocity() {}
    virtual void ApplyMovementDelta() {}
    virtual void SetActionComplete() {}
    virtual void SetMovementComplete() {}
    virtual void Disable() {}
    virtual void ResetInventory() {}
    virtual void GetCurrent3D() {}
    virtual void VFunc0B3() {}
    virtual void VFunc0B4() {}
    virtual void VFunc0B5() {}
    virtual void VFunc0B6() {}
    virtual void OnAddCellPerformQueueReference() {}
    virtual void DoMoveToHigh() {}
    virtual void TryMoveToMiddleLow() {}
    virtual void TryChangeSkyCellActorsProcessLevel() {}
    virtual void SetDisplayGeometry() {}
    virtual void TryUpdateActorLastSeenTime() {}
    virtual void SaveGameTest() {}
    virtual void GetSaveParentCell() {}
    virtual void SetParentCell() {}
    virtual bool IsDead(bool notEssential) const;

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x35];
    IKeywordFormBase keywordBase;
    uint8_t pad58[0xa8];
    ExtraDataList* extraList;

    bool HasKeyword(const BGSKeyword* keyword) const {
        return keyword && keywordBase.HasKeyword(keyword, 0);
    }
};

namespace Workshop {
// src: PC_PDB_2019 0x1401f2e00
bool IsWorkshopItem(const TESObjectREFR& arRefr) {
    bool isWorkshop = true;
    const TESObjectREFR* actor = (arRefr.formType == 0x41) ? &arRefr : 0;
    if (actor) {
        isWorkshop = !arRefr.IsDead(true);
    }
    if (isWorkshop) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRef(arRefr.extraList, Workshop_WorkshopItemKeyword_pForm, true);
        if (linked) {
            isWorkshop = linked->HasKeyword(Workshop_WorkshopKeyword_pForm);
        } else {
            isWorkshop = false;
        }
    }
    return isWorkshop;
}
}
}   // namespace ns_Workshop_IsWorkshopItem

// @f4 0x1401f2e80  shared/misc/Workshop.cpp:16571
namespace ns_Workshop_IsInventoryItem {
extern "C" bool TESContainer_ContainerCanHoldForm(void* self);

class TESBoundObject;
struct TESObjectREFR {
    void** vtable;
    uint8_t unk08[0xd8];
    TESBoundObject* data_pObjectReference;
};

extern "C" bool Workshop_IsInventoryItem(TESObjectREFR* arRefr)
{
    void* result = reinterpret_cast<void*(*)(TESObjectREFR*)>(arRefr->vtable[0x5a8 / 8])(arRefr);
    bool flag = (result == nullptr);
    bool other = TESContainer_ContainerCanHoldForm(arRefr->data_pObjectReference);
    if (other && flag) {
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_IsInventoryItem

// @f4 0x1401f2ee0  shared/misc/Workshop.cpp:14070
namespace ns_Workshop_IsActiveEditItem {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bActiveEdit;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsActiveEditItem(unsigned __int64 arRefr)
{
	Local10 kLocal10;
	if (Workshop_bActiveEdit)
	{
	if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull)
	{
	Result0* handle = TESObjectREFR_GetHandle(arRefr, &kLocal10);
	if (Workshop_hPlacementItem == handle->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Workshop_IsActiveEditItem

// @f4 0x1401f2f30  shared/misc/Workshop.cpp:16545
namespace ns_Workshop_IsSelectedWorkshopItem {
extern uint32_t Workshop_hPlacementItem;

uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* handle);

// True when the handle TESObjectREFR_GetHandle produces for the object equals Workshop_hPlacementItem.
bool Workshop_IsSelectedWorkshopItem(void* arRefr)
{
    uint32_t handle;
    return *TESObjectREFR_GetHandle(arRefr, &handle) == Workshop_hPlacementItem;
}
}   // namespace ns_Workshop_IsSelectedWorkshopItem

// @f4 0x1401f30f0  shared/misc/Workshop.cpp:15460
// Always false (a trivial override).
bool Workshop_DumpPowerGrids()
{
    return false;
}

// @f4 0x1401f3b50  shared/misc/Workshop.cpp:5277
extern "C" {
    extern void* WorkshopStackedItemParentObject_pForm;
    extern void TESObjectREFR_SetLinkedRef(void* rcx, uint32_t rdx, void* r8);
}

extern "C" void Workshop_UnstackItem(void* rcx, uint32_t rdx, void* r8)
{
    void* ptr = WorkshopStackedItemParentObject_pForm;

    if (ptr != nullptr)
    {
        TESObjectREFR_SetLinkedRef(rcx, 0, ptr);
    }
}

// @f4 0x1401f3be0  shared/misc/Workshop.cpp:5641
namespace ns_Workshop_GetWorkshopPickRef {
extern uint32_t Workshop_hPlacementItem; // the default value

struct Object
{
    Object* Workshop_GetWorkshopPickRef();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_GetWorkshopPickRef()
{
    value = Workshop_hPlacementItem;
    return this;
}
}   // namespace ns_Workshop_GetWorkshopPickRef

// @f4 0x1401f3dd0  shared/misc/Workshop.cpp:16682
namespace ns_Workshop_RegisterForItemPlaced {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemPlacedEvent(Object* object);
void BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemPlaced(Object* apSink)
{
    BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink(Workshop_QSource_Workshop_ItemPlacedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForItemPlaced

// @f4 0x1401f3e00  shared/misc/Workshop.cpp:16689
namespace ns_Workshop_UnregisterForItemPlaced {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemPlacedEvent(Object* object);
void BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemPlaced(Object* apSink)
{
    BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemPlacedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemPlaced

// @f4 0x1401f3e30  shared/misc/Workshop.cpp:16696
namespace ns_Workshop_RegisterForItemRepaired {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemRepairedEvent(Object* object);
void BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemRepaired(Object* apSink)
{
    BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink(Workshop_QSource_Workshop_ItemRepairedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForItemRepaired

// @f4 0x1401f3e60  shared/misc/Workshop.cpp:16703
namespace ns_Workshop_UnregisterForItemRepaired {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemRepairedEvent(Object* object);
void BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemRepaired(Object* apSink)
{
    BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemRepairedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemRepaired

// @f4 0x1401f3e90  shared/misc/Workshop.cpp:16724
namespace ns_Workshop_RegisterForItemDestroyed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemDestroyedEvent(Object* object);
void BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemDestroyed(Object* apSink)
{
    BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink(Workshop_QSource_Workshop_ItemDestroyedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForItemDestroyed

// @f4 0x1401f3ec0  shared/misc/Workshop.cpp:16731
namespace ns_Workshop_UnregisterForItemDestroyed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemDestroyedEvent(Object* object);
void BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemDestroyed(Object* apSink)
{
    BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemDestroyedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemDestroyed

// @f4 0x1401f3ef0  shared/misc/Workshop.cpp:16710
namespace ns_Workshop_RegisterForItemMoved {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemMovedEvent(Object* object);
void BSTEventSource_Workshop_ItemMovedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemMoved(Object* apSink)
{
    BSTEventSource_Workshop_ItemMovedEvent_RegisterSink(Workshop_QSource_Workshop_ItemMovedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForItemMoved

// @f4 0x1401f3f20  shared/misc/Workshop.cpp:16717
namespace ns_Workshop_UnregisterForItemMoved {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemMovedEvent(Object* object);
void BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemMoved(Object* apSink)
{
    BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemMovedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemMoved

// @f4 0x1401f3f50  shared/misc/Workshop.cpp:16738
namespace ns_Workshop_RegisterForItemGrabbed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemGrabbedEvent(Object* object);
void BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemGrabbed(Object* apSink)
{
    BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink(Workshop_QSource_Workshop_ItemGrabbedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForItemGrabbed

// @f4 0x1401f3f80  shared/misc/Workshop.cpp:16745
namespace ns_Workshop_UnregisterForItemGrabbed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemGrabbedEvent(Object* object);
void BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemGrabbed(Object* apSink)
{
    BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemGrabbedEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForItemGrabbed

// @f4 0x1401f3fb0  shared/misc/Workshop.cpp:16752
namespace ns_Workshop_RegisterForPowerOn {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOnEvent(Object* object);
void BSTEventSource_Workshop_PowerOnEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOn(Object* apSink)
{
    BSTEventSource_Workshop_PowerOnEvent_RegisterSink(Workshop_QSource_Workshop_PowerOnEvent(apSink), apSink);
}
}   // namespace ns_Workshop_RegisterForPowerOn

// @f4 0x1401f3fe0  shared/misc/Workshop.cpp:16759
namespace ns_Workshop_UnregisterForPowerOn {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOnEvent(Object* object);
void BSTEventSource_Workshop_PowerOnEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOn(Object* apSink)
{
    BSTEventSource_Workshop_PowerOnEvent_UnregisterSink(Workshop_QSource_Workshop_PowerOnEvent(apSink), apSink);
}
}   // namespace ns_Workshop_UnregisterForPowerOn

// @f4 0x1401f5330  shared/misc/Workshop.cpp:8342
namespace ns_Workshop_RequestScrapPlacementItem {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool Workshop_WorkshopCanScrapRef(void* self, uint32_t flags);
extern "C" void Workshop_RequestScrapRef(void* self, void* arg);
extern "C" char Workshop_hPlacementItem;
extern "C" uint8_t Workshop_MultiSelect;

extern "C" bool Workshop_RequestScrapPlacementItem(void* arContext)
{
    void* spitem = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spitem);
    void* ptr = spitem;
    if (ptr != nullptr) {
        if (Workshop_MultiSelect == 0) {
            if (Workshop_WorkshopCanScrapRef(ptr, 0)) {
                Workshop_RequestScrapRef(ptr, arContext);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return false;
}
}   // namespace ns_Workshop_RequestScrapPlacementItem

// @f4 0x1401f54f0  shared/misc/Workshop.cpp:7918
namespace ns_Workshop_AdjustScrapComponentCount_TESObjectREFR {
// The fallback getter.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* p);

// The forwarding target.  src: traced callee
extern "C" void Workshop_AdjustScrapComponentCount_TESBoundObject(void* x, void* a2, uint32_t a3);

// The effect.  src: reasoned name
class TESBoundObject;
struct TESObjectREFR {
    uint8_t m_pad000[0x1a];
    uint8_t cFormType;     // +0x1a
    uint8_t m_pad01b[0xc5];
    TESBoundObject* data_pObjectReference;      // +0xe0
};

// Resolves the effect and forwards the arguments.  src: reasoned name
void Workshop_AdjustScrapComponentCount_TESObjectREFR(TESObjectREFR* arRef, void* arRewardItem, uint32_t aCount)
{
    TESObjectREFR* p = (arRef->cFormType == 0x41) ? arRef : 0;
    void* x;

    if (p)
        x = TESObjectREFR_GetOriginalObjectReference(arRef);
    else
        x = arRef->data_pObjectReference;

    Workshop_AdjustScrapComponentCount_TESBoundObject(x, arRewardItem, aCount);
}
}   // namespace ns_Workshop_AdjustScrapComponentCount_TESObjectREFR

// @f4 0x1401f5540  shared/misc/Workshop.cpp:7870
namespace ns_Workshop_AdjustScrapComponentCount_TESBoundObject {
extern unsigned char Workshop_ScrappableItemsMap_uiSize[];
extern unsigned char Workshop_ScrappableItemsMap_pTerminator[];
extern unsigned char Workshop_ScrappableItemsMap_pTable[];
unsigned char TESContainer_ContainerCanHoldForm();
unsigned int GamePlayFormulas_GetAdjustedScrapCount(TESForm const&, unsigned int, bool, bool);
void BSCRC32_GenerateCRC_2(void*, int, int);

static __forceinline void Help_1(__int64& v1044, __int64& v1043, __int64& v1042, __int64& v1045)
{
    v1044 = (__int64)(v1043 & v1042);
    v1045 = (__int64)(v1044 << (unsigned char)4);
}

unsigned int Workshop_AdjustScrapComponentCount_TESBoundObject(__int64 apBase, __int64 arRewardItem, unsigned int aCount)
{
    unsigned int v1006;
    unsigned char v1013;
    unsigned int v1022;
    bool v1053;
    bool v1050;
    __int64 v1007;
    __int64 v1008;

    v1006 = (unsigned int)(aCount);
    v1007 = arRewardItem;
    {
        __int64& v1008_in1 = v1008;
        __int64 a0_in1 = apBase;
        unsigned char& v1013_in1 = v1013;
        unsigned int& v1022_in1 = v1022;
        v1008_in1 = a0_in1;
        v1013_in1 = (unsigned char)TESContainer_ContainerCanHoldForm();
        v1022_in1 = (unsigned int)v1013_in1;
    }
    if (v1008 != 0) {
        int v_lh2;
        __int64 v1040;
        unsigned int v1023;

        unsigned int v1041;
        __int64 v1042;
        __int64 v1043;
        __int64 v1044;
        __int64 v1045;
        __int64 v1046;

        unsigned int v1048;

        v1023 = *(unsigned int*)((char*)(v1008) + 20);
        BSCRC32_GenerateCRC_2((void*)&v_lh2, (int)v1023, 0);
        v1040 = *(__int64*)Workshop_ScrappableItemsMap_pTable;
        __int64 v1047;
        if (v1040 != 0) {
            v1041 = *(unsigned int*)Workshop_ScrappableItemsMap_uiSize;
            v1042 = (__int64)(unsigned int)v_lh2;
            v1043 = (__int64)(unsigned int)(v1041 - 1);
            Help_1(v1044, v1043, v1042, v1045);
            v1046 = (__int64)(v1045 + v1040);
            if (v1046 != 0) {
                if (*(__int64*)((char*)(v1046) + 8) != 0) {
                    v1047 = *(__int64*)Workshop_ScrappableItemsMap_pTerminator;
                    Lloop:;
                    if (*(int*)((char*)(v1046)) == (int)(v1023)) goto Lfound;
                    v1046 = (__int64)(*(__int64*)((char*)(v1046) + 8));
                    if (v1046 != 0) {
                        if (v1046 != v1047) goto Lloop;
                    }
                }
            }
        }
        if ((unsigned char)(v1022) == (unsigned char)0) goto LsetTrue;
        Lfound:;
        v1053 = false;
        if ((unsigned char)(v1022) == (unsigned char)0) goto Ldone;
        v1048 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 26));
        if ((unsigned char)(v1048) != (unsigned char)43) {
            if ((unsigned char)(v1048) != (unsigned char)29) goto Ldone;
        }
        LsetTrue:;
        v1053 = true;
        Ldone:;
        v1050 = (*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)35);
    } else {
        v1053 = false;
        v1050 = false;
    }
    return GamePlayFormulas_GetAdjustedScrapCount(*(TESForm const*)(v1007), v1006, v1053, v1050);
}
}   // namespace ns_Workshop_AdjustScrapComponentCount_TESBoundObject

// @f4 0x1401f5610  shared/misc/Workshop.cpp:7596
namespace ns_Workshop_FindNearestValidWorkshop {
struct NiPoint3A
{
    float x, y, z;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& o) : x(o.x), y(o.y), z(o.z) {}
};

struct TESObjectREFR;

struct Inner
{
    NiPoint3A* pos;
    float* radius;
    TESObjectREFR* self;
    void** result;
};

struct Outer
{
    void** target;
    Inner* inner;
};

extern void* tes_2;
extern float real_7f7fffff;

void TES_ForEachLoadedCell_lambda_1b331e43(void* manager, Outer* functor, int flags);

struct TESObjectREFR
{
    char pad[0xb8];
    TESObjectCELL* pParentCell;       // 0xb8
    char padc0[0x10];
    NiPoint3A data_Location; // 0xd0
    void* Workshop_FindNearestValidWorkshop();
};

void* TESObjectREFR::Workshop_FindNearestValidWorkshop()
{
    void* pnearestWorkshop = 0;
    void* prefCell = this->pParentCell;
    if (prefCell) {
        NiPoint3A refPosition(data_Location);
        float radius = real_7f7fffff;
        Inner findNearestWorkshopFunctor = { &refPosition, &radius, this, &pnearestWorkshop };
        Outer outer = { &prefCell, &findNearestWorkshopFunctor };
        TES_ForEachLoadedCell_lambda_1b331e43(tes_2, &outer, 0);
    }
    return pnearestWorkshop;
}
}   // namespace ns_Workshop_FindNearestValidWorkshop

// @f4 0x1401f56c0  shared/misc/Workshop.cpp:7574
namespace ns_Workshop_EnumerateLoadedWorkshops {
struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t type;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Manager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* collection;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Record* target;
};

extern Manager* tes_2;

Record** GridCellArray_Get(Object* collection, uint32_t index, uint32_t subIndex);
Record* TES_GetSkyCell(Manager* manager);
void TESObjectCELL_ForEachReference_lambda_1ffa9604(Record* record, void** output);

void Workshop_EnumerateLoadedWorkshops(void* arg)
{
    Manager* manager = tes_2;
    void* collected = arg;

    if (manager->target != 0)
    {
        TESObjectCELL_ForEachReference_lambda_1ffa9604(manager->target, &collected);
        return;
    }

    Object* collection = manager->collection;
    for (uint32_t index = 0; index < collection->count; ++index)
    {
        for (uint32_t subIndex = 0; subIndex < collection->count; ++subIndex)
        {
            Record* candidate = *GridCellArray_Get(collection, index, subIndex);
            if (candidate != 0 && candidate->type == 8)
                TESObjectCELL_ForEachReference_lambda_1ffa9604(candidate, &collected);
        }
    }

    Record* result = TES_GetSkyCell(manager);
    if (result != 0 && result->type == 8)
        TESObjectCELL_ForEachReference_lambda_1ffa9604(result, &collected);
}
}   // namespace ns_Workshop_EnumerateLoadedWorkshops

// @f4 0x1401f5770  shared/misc/Workshop.cpp:16632
namespace ns_Workshop_SetIsWorkshopItem {
// Workshop_SetIsWorkshopItem: 127 bytes.
// Real name (PC_PDB_2019): Workshop::SetIsWorkshopItem
// Declaration: void Workshop::SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
// Decorated: ?SetIsWorkshopItem@Workshop@@YAXAEAVTESObjectREFR@@_NPEAV2@@Z
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x1401f5770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1401f5770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5770
    void SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
    {
        if (abValue && apWorkshop) {
            arRefr.SetLinkedRef(apWorkshop, Workshop_WorkshopItemKeyword_pForm);
        } else {
            arRefr.SetLinkedRef(nullptr, Workshop_WorkshopItemKeyword_pForm);
        }
        if (apWorkshop) {
            BGSLocationRefType* pRefType = arRefr.GetBaseLocationRefType();
            if (pRefType) {
                apWorkshop->GetCurrentLocation()->AddNewSpecialRef(&arRefr, abValue ? pRefType : nullptr);
            }
        }
    }
}
}   // namespace ns_Workshop_SetIsWorkshopItem

// @f4 0x1401f5800  shared/misc/Workshop.cpp:16584
namespace ns_Workshop_GetWorkshop {
extern "C" void* Workshop_WorkshopItemKeyword_pForm;
extern "C" void ExtraDataList_GetLinkedRef(void* rcx, void* rdx, uint8_t r8b);

void Workshop_GetWorkshop(void* arRefr) {
    void* rdx = Workshop_WorkshopItemKeyword_pForm;
    void* ptr_100 = *(void**)((uint8_t*)arRefr + 0x100);
    uint8_t r8b = 1;

    ExtraDataList_GetLinkedRef(ptr_100, rdx, r8b);
}
}   // namespace ns_Workshop_GetWorkshop

// @f4 0x1401f5860  shared/misc/Workshop.cpp:16651
namespace ns_Workshop_GetMapMarkerFromWorkshop {
// Finds the object registered for the host.  src: reasoned name
extern "C" void* TESObjectREFR_GetCurrentLocation(void* host);

// Hands the found object to the callback with the result slot.  src: reasoned name
extern "C" void BGSLocation_ForEachSpecialRef_lambda_420da21a(void* object, int** result);

// A global registration table that must exist before the check runs.  src: reasoned name
extern "C" void* Workshop_WorkshopKeyword_pForm;

// The virtual table of the sub-object at 0x50.  src: reasoned name
struct SubVTable {
    void* unused00;                                          // 0x00
    bool (*check)(void* sub, void* table, int32_t mode);     // 0x08
};

// A sub-object embedded at 0x50 of the host.  src: reasoned name
struct SubObject {
    SubVTable* vtable;  // 0x00
};

// The host owning the sub-object.  src: reasoned name
struct Host {
    uint8_t pad000[0x50];
    SubObject sub;  // 0x50
};

// Looks the host's object up and stores the result through the caller's slot when the
// sub-object accepts the registration table.  src: reasoned name
int* Workshop_GetMapMarkerFromWorkshop(int* result, Host* arRefr)
{
    void* object = TESObjectREFR_GetCurrentLocation(arRefr);
    *result = 0;

    if (object != NULL && Workshop_WorkshopKeyword_pForm != NULL) {
        if (arRefr->sub.vtable->check(&arRefr->sub, Workshop_WorkshopKeyword_pForm, 0)) {
            int* slot = result;
            BGSLocation_ForEachSpecialRef_lambda_420da21a(object, &slot);
        }
    }
    return result;
}
}   // namespace ns_Workshop_GetMapMarkerFromWorkshop

// @f4 0x1401f58e0  shared/misc/Workshop.cpp:5734
namespace ns_Workshop_QSharedWorkshopContainer {
extern uint32_t Workshop_hSharedWorkshopContainer; // the default value

struct Object
{
    Object* Workshop_QSharedWorkshopContainer();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_QSharedWorkshopContainer()
{
    value = Workshop_hSharedWorkshopContainer;
    return this;
}
}   // namespace ns_Workshop_QSharedWorkshopContainer

// @f4 0x1401f5b80  shared/misc/Workshop.cpp:15092
namespace ns_Workshop_GetRecipeDisplayName {
extern void *pSplineEndpointMarker;
extern void *sWireDisplayName_uValue_str;
extern void *TESFullName_GetFullName_TESForm(void *state);
// src: reasoned — resolves an object's state, using the shared default when
// selected.
void *ResolveObjectStateOrDefault(const void *arRecipe) {
  void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(arRecipe) + 0x60);
  if (pSplineEndpointMarker != state) {
    return TESFullName_GetFullName_TESForm(state);
  }
  return sWireDisplayName_uValue_str;
}
}   // namespace ns_Workshop_GetRecipeDisplayName

// @f4 0x1401f5ba0  shared/misc/Workshop.cpp:14910
namespace ns_Workshop_GetRecipe_TESObjectREFR {
struct TESBoundObject
{
    uint8_t  m_auGap00[0x14];
    uint32_t iFormID;
};

struct TESObjectREFR
{
    uint8_t  m_auGap00[0x1a];
    uint8_t  cFormType;
    uint8_t  m_auGap1b[0xc5];
    TESBoundObject*     data_pObjectReference;
};

extern "C" TESBoundObject* TESObjectREFR_GetOriginalObjectReference(TESObjectREFR* self);
extern "C" void* Workshop_GetRecipe_uint(uint32_t x);

void* Workshop_GetRecipe_TESObjectREFR(TESObjectREFR* arItem)
{
    TESObjectREFR* q = (arItem->cFormType == 0x41) ? arItem : NULL;
    TESBoundObject* p = q ? TESObjectREFR_GetOriginalObjectReference(arItem) : arItem->data_pObjectReference;
    return Workshop_GetRecipe_uint(p->iFormID);
}
}   // namespace ns_Workshop_GetRecipe_TESObjectREFR

// @f4 0x1401f5be0  shared/misc/Workshop.cpp:14920
namespace ns_Workshop_GetRecipe_uint {
// src: PC_PDB_2019 0x1401f5be0
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    TESFileArray* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class BGSConstructibleObject : public TESForm
{
};

namespace Workshop
{
    BGSConstructibleObject* GetRecipe(unsigned int aFormID);
}

// the recipe form ID of each workshop object, by form ID
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap;

BGSConstructibleObject* Workshop::GetRecipe(unsigned int aFormID)
{
    BGSConstructibleObject* pRecipe = 0;
    unsigned int uiRecipeID;
    if (Workshop_BuildableItemsMap.GetValue(aFormID, uiRecipeID))
        pRecipe = static_cast<BGSConstructibleObject*>(TESForm::GetFormByNumericID(uiRecipeID));
    return pRecipe;
}
}   // namespace ns_Workshop_GetRecipe_uint

// @f4 0x1401f5c70  shared/misc/Workshop.cpp:5777
namespace ns_Workshop_IsRecalculateResourcesQueued {
// addr: 0x1401f5c70
// src: reasoned


extern void BSReadWriteLock_LockForRead(BSReadWriteLock* a_lock) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* a_lock) throw();

struct BSAutoReadLock
{
	explicit BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock)
	{
		if (lock) {
			BSReadWriteLock_LockForRead(lock);
		}
	}

	~BSAutoReadLock()
	{
		if (lock) {
			BSReadWriteLock_UnlockRead(lock);
		}
	}

	BSReadWriteLock* lock;
};

struct IDList
{
	BSReadWriteLock lock;
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;
};

extern IDList Workshop_RecalculateResourcesALock;

class TESObjectREFR
{
public:
	const uint32_t* TESObjectREFR_GetHandle(uint32_t& a_buffer) throw();
	bool Workshop_IsRecalculateResourcesQueued();
};

bool TESObjectREFR::Workshop_IsRecalculateResourcesQueued()
{
	BSAutoReadLock guard(&Workshop_RecalculateResourcesALock.lock);
	uint32_t buffer;
	const uint32_t* key = TESObjectREFR_GetHandle(buffer);
	uint32_t index = static_cast<uint32_t>(-1);
	const uint32_t count = Workshop_RecalculateResourcesALock.base.size;
	for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
		if (static_cast<const uint32_t*>(Workshop_RecalculateResourcesALock.alloc.data)[i] == *key) {
			index = i;
		}
	}
	return index < static_cast<uint32_t>(-1);
}
}   // namespace ns_Workshop_IsRecalculateResourcesQueued

// @f4 0x1401f5cf0  shared/misc/Workshop.cpp:5788
namespace ns_Workshop_IsRecalculateResourcesProcessing {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

class TESObjectREFR;
extern BSSpinLock Workshop_RecalculateResourcesALock;
extern uint32_t Workshop_RecalculateResourcesCurrentlyProcessing;
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);

// src: locked comparison of a reference handle with the stored handle.
bool MatchesStoredReferenceHandle(TESObjectREFR* arWorkshop)
{
    BSReadWriteLock_LockForRead(&Workshop_RecalculateResourcesALock);
    uint32_t handle;
    bool matches = Workshop_RecalculateResourcesCurrentlyProcessing == *TESObjectREFR_GetHandle(arWorkshop, &handle);
    BSReadWriteLock_UnlockRead(&Workshop_RecalculateResourcesALock);
    return matches;
}
}   // namespace ns_Workshop_IsRecalculateResourcesProcessing

// @f4 0x1401f6170  shared/misc/Workshop.cpp:6766
namespace ns_Workshop_CalculatePowerRating {


// Reference-counted list of extras attached to a reference.  src: PDB 1.10.155
struct ExtraDataList
{
    unsigned int refCount;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};

struct TESObjectREFR
{
    char pad[0x100];
    ExtraDataList* spExtraList;
};

// A power grid records the capacity available to it and the load on it.  src: PDB 1.10.155
struct PowerGrid
{
    char pad[0x68];
    float fCapacity;
    float fLoad;
};

struct GridCursor
{
    PowerGrid** pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace Workshop
{

struct ExtraData : BSExtraData
{
    void* pCurrentPowerGrid;
    PowerGridArray PowerGridA;
    PowerGridArray DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// Captures the two values the linked-ref visitor writes back.  src: PDB 1.10.155
struct PowerRatingVisitor
{
    bool* allReceiversPowered;
    ExtraData** pworkbenchExtra;
};

} // namespace Workshop

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern "C" Workshop::ExtraData* BaseExtraList_GetExtraData(BaseExtraList* list, unsigned char type);
extern "C" void ExtraDataList_ForEachLinkedRefChild_lambda_62556a53(ExtraDataList* list, Workshop::PowerRatingVisitor* visitor, unsigned __int64 keyword);

extern unsigned __int64 Workshop_WorkshopItemKeyword_pForm;

// Holds the extra-data lock for the duration of the lookup.
struct ReadGuard
{
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock != nullptr) BSReadWriteLock_UnlockRead(pLock); }
};

namespace Workshop
{

// Recomputes a workshop's power rating from the grids linked to its workbench.  // src: PC_PDB_2019 0x1401f6170
void CalculatePowerRating(const TESObjectREFR& arWorkshop)
{
    ExtraDataList* pExtra = arWorkshop.spExtraList;
    BSReadWriteLock* pLock = &pExtra->extraRWLock;
    bool allReceiversPowered = true;
    float gridExcessOrOverload = 0.0f;
    ExtraData* pExtraData;
    ExtraData* pworkbenchExtra;
    {
        ReadGuard guard(pLock);
        pExtraData = BaseExtraList_GetExtraData(&pExtra->extraData, 0xBF);
    }
    pworkbenchExtra = pExtraData;
    if (pExtraData != nullptr)
    {
        PowerGrid** end = nullptr;
        GridCursor begin = { nullptr };
        if (pExtraData->PowerGridA.size == 0)
            begin.pCurrent = nullptr;
        else
            begin.pCurrent = static_cast<PowerGrid**>(pExtraData->PowerGridA.data);
        if (pExtraData->PowerGridA.size == 0)
            end = nullptr;
        else
            end = static_cast<PowerGrid**>(pExtraData->PowerGridA.data) + pExtraData->PowerGridA.size;
        PowerGrid* grid;
        if (begin.pCurrent != end)
        {
            do
            {
                grid = *begin.pCurrent;
                if (grid != nullptr)
                    gridExcessOrOverload += grid->fCapacity - grid->fLoad;
                if (!(gridExcessOrOverload > 0.0f))
                    break;
                ++begin.pCurrent;
            } while (begin.pCurrent != end);
        }
        if (gridExcessOrOverload >= 0.0f)
        {
            PowerRatingVisitor visitor;
            visitor.allReceiversPowered = &allReceiversPowered;
            visitor.pworkbenchExtra = &pworkbenchExtra;
            ExtraDataList_ForEachLinkedRefChild_lambda_62556a53(arWorkshop.spExtraList, &visitor, Workshop_WorkshopItemKeyword_pForm);
            pExtraData = pworkbenchExtra;
        }
        pExtraData->PowerRating = static_cast<int>(gridExcessOrOverload);
        pworkbenchExtra->OffGridItems = !allReceiversPowered;
    }
}

} // namespace Workshop
}   // namespace ns_Workshop_CalculatePowerRating

// @f4 0x1401f6510  shared/misc/Workshop.cpp:14120
namespace ns_Workshop_CheckWire {
class TESForm;
class BGSConstructibleObject {
public:
    TESForm* GetCreatedItem() const {
        return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
extern TESForm* pSplineEndpointMarker;
namespace Workshop {
// src: PC_PDB_2019 0x1401f6510
bool CheckWire(BGSConstructibleObject* apObj) {
    TESForm* createdItem = apObj ? apObj->GetCreatedItem() : 0;
    return createdItem && createdItem == pSplineEndpointMarker;
}
}
}   // namespace ns_Workshop_CheckWire

// @f4 0x1401f6540  shared/misc/Workshop.cpp:14132
extern void *WorkshopIconWire_pForm;
// src: reasoned — dispatches an optional object's embedded observer interface.
bool DispatchOptionalObjectObserver(void *object) {
  if (object) {
    void *component = static_cast<uint8_t *>(object) + 0x70;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, WorkshopIconWire_pForm, 0);
  }
  return false;
}

// @f4 0x1401f6570  shared/misc/Workshop.cpp:5586
namespace ns_Workshop_GetWorkshopLinkedRefKeyword {
class BGSKeyword;
extern void* Workshop_WorkshopItemKeyword_pForm;

void* Workshop_GetWorkshopLinkedRefKeyword()
{
    return Workshop_WorkshopItemKeyword_pForm;
}
}   // namespace ns_Workshop_GetWorkshopLinkedRefKeyword

// @f4 0x1401f6580  shared/misc/Workshop.cpp:15105
namespace ns_Workshop_InitWorkshopItem {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_BSPointerHandle_TESObjectREFR(void* a, void* b);
extern "C" void* Workshop_WorkshopKeyword_pForm;
extern "C" char AllWorkshopsA;

struct TESObjectREFR {
    uint8_t unk00[0x50];
    void* vtable50;
};

extern "C" void Workshop_InitWorkshopItem(TESObjectREFR& arRefr)
{
    if (TESForm_IsCreated(&arRefr)) {
        return;
    }
    void* p = Workshop_WorkshopKeyword_pForm;
    if (p == nullptr) {
        return;
    }
    void* vt = arRefr.vtable50;
    if (!reinterpret_cast<bool(__fastcall*)(void*, void*, uint32_t)>(reinterpret_cast<void**>(vt)[1])(&arRefr.vtable50, p, 0)) {
        return;
    }
    uint8_t buf[8];
    void* r = TESObjectREFR_GetHandle(&arRefr, buf);
    AddUnique_BSPointerHandle_TESObjectREFR(&AllWorkshopsA, r);
}
}   // namespace ns_Workshop_InitWorkshopItem

// @f4 0x1401f65e0  shared/misc/Workshop.cpp:15114
namespace ns_Workshop_QAllWorkshopsArray {
// src: reasoned name

extern unsigned char AllWorkshopsA[];

void* Workshop_QAllWorkshopsArray()
{
    return AllWorkshopsA;
}
}   // namespace ns_Workshop_QAllWorkshopsArray

// @f4 0x1401f65f0  shared/misc/Workshop.cpp:9684
namespace ns_Workshop_GetStoredItemCount {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    BSExtraData* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TESObjectREFR: the handle reference object at 0x20, the extra data at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The extra data of a type, read under the list's lock.
    BSExtraData* GetExtraDataLocked(unsigned char aucType) const
    {
        ExtraDataList* pList = pExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return pList->kList.GetExtraData(aucType);
    }

    char cRefData30[0x100 - 0x30];
    ExtraDataList* pExtraList;   // 0x100
};

// src: modding community (BSTArray of pointers: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (const_iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (arFunctor(*rit) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

namespace Workshop
{
    // A stored (scrapped) item: its form and how many are stored.
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the stored items at 0x38)
    class ExtraData
    {
    public:
        enum { EXTRA_TYPE = 0xbf };

        char cData00[0x38];
        BSTArray<DeletedItemInfo*> kDeletedItems;   // 0x38
    };

    unsigned int GetStoredItemCount(const TESForm& arForm);
}

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;   // the current workshop
extern TESForm* pSplineEndpointMarker;
extern TESForm* Workshop_WorkshopSplineObject_pForm;

// How many of the form the current workshop has stored.
// src: PC_PDB_2019 0x1401f65f0
unsigned int Workshop::GetStoredItemCount(const TESForm& arItem)
{
    unsigned int uicount = 0;
    {
        NiPointer<TESObjectREFR> spworkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
        if (spworkshop)
        {
            const ExtraData* pExtra = reinterpret_cast<const ExtraData*>(spworkshop->GetExtraDataLocked(ExtraData::EXTRA_TYPE));
            if (pExtra)
            {
                const TESForm* pForm = &arItem == pSplineEndpointMarker ? Workshop_WorkshopSplineObject_pForm : &arItem;
                unsigned int uiBuildFormID = pForm ? pForm->iFormID : arItem.iFormID;
                pExtra->kDeletedItems.ForEach([&](DeletedItemInfo* const& arpItem) -> BSContainer::ForEachResult
                {
                    if (arpItem && arpItem->uiFormID == uiBuildFormID)
                    {
                        uicount = arpItem->uiCount;
                        if (uicount != 0)
                            return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
    return uicount;
}
}   // namespace ns_Workshop_GetStoredItemCount

// @f4 0x1401f6720  shared/misc/Workshop.cpp:9710
namespace ns_Workshop_AddStoredItem {
void* AllocateDefaultAlignedBytes(size_t size);

struct ExtraEntry;

// Component at 0x50 of a reference; slot 1 answers a keyword-style query.
class ReferenceQuery
{
public:
    virtual void Slot00();
    virtual bool Matches(void* key, void* context);
};

struct TESObjectREFR
{
    uint8_t unk00[0x50];
    ReferenceQuery query;      // 0x50
    uint8_t unk58[0xa8];
    ExtraDataList* spExtraList;  // 0x100
};


extern void* Workshop_WorkshopKeyword_pForm;

ExtraEntry* TESObjectREFR_GetExtraData(TESObjectREFR* reference, uint8_t type);
ExtraEntry* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraEntry* entry);
void Workshop_ExtraData_AddDeletedItem_uint(ExtraEntry* entry, uint32_t formID, uint32_t count);

// Records count (at least 1) of form in the reference's 0xbf extra data, creating the entry when missing.
void Workshop_AddStoredItem(TESObjectREFR* apWorkshop, const TESForm* apItem, uint32_t aCount)
{
    if (apWorkshop && Workshop_WorkshopKeyword_pForm && apWorkshop->query.Matches(Workshop_WorkshopKeyword_pForm, 0) && apItem) {
        ExtraEntry* entry = TESObjectREFR_GetExtraData(apWorkshop, 0xbf);
        if (!entry) {
            void* memory = AllocateDefaultAlignedBytes(0x58);
            entry = memory ? Workshop_ExtraData_ctor(memory) : 0;
            ExtraDataList_AddExtra(apWorkshop->spExtraList, entry);
        }
        Workshop_ExtraData_AddDeletedItem_uint(entry, apItem->iFormID, aCount < 1 ? 1 : aCount);
    }
}
}   // namespace ns_Workshop_AddStoredItem

// @f4 0x1401f67e0  shared/misc/Workshop.cpp:16858
namespace ns_Workshop_ExtraData_dtor {
// addr: 0x1401f67e0
// src: reasoned teardown of an extra-data object through member destructors.

extern void ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(void *p, bool b);
extern void ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(void *p, bool b);
extern void BSTArrayBase_dtor(void *p);
extern void BSTArrayHeapAllocator_dtor(void *p);

struct ExtraDataRoot {};

class BSExtraData : public ExtraDataRoot {
public:
  virtual ~BSExtraData() {}
protected:
  BSExtraData* next;
  uint16_t flags;
  uint8_t type;
};

struct ArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
};

namespace Workshop {
class ExtraData final : public BSExtraData {
public:
  __forceinline ~ExtraData() throw() {
    ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(&grids, true);
    ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(&deleted, true);
  }
private:
  uint8_t pad18[8];
  ArrayStorage grids;
  ArrayStorage deleted;
};

}

void Workshop_ExtraData_dtor(Workshop::ExtraData *object) {
  object->Workshop::ExtraData::~ExtraData();
}
}   // namespace ns_Workshop_ExtraData_dtor

// @f4 0x1401f77d0  shared/misc/Workshop.cpp:17100
namespace ns_Workshop_ExtraData_AreDirectlyConnected {
struct EntryGroup;
struct GroupDirectory;
struct GroupKey;

EntryGroup* Workshop_ExtraData_GetPowerGrid(GroupDirectory* directory, const GroupKey* key);
bool PowerUtils_PowerGrid_AreDirectlyConnected(EntryGroup* group, const GroupKey* first, const GroupKey* second);

bool Workshop_ExtraData_AreDirectlyConnected(GroupDirectory* directory, const GroupKey* arRefr0, const GroupKey* arRefr1)
{
    EntryGroup* firstGroup = Workshop_ExtraData_GetPowerGrid(directory, arRefr0);
    EntryGroup* secondGroup = Workshop_ExtraData_GetPowerGrid(directory, arRefr1);
    bool result;
    if (firstGroup && firstGroup == secondGroup)
        result = PowerUtils_PowerGrid_AreDirectlyConnected(firstGroup, arRefr0, arRefr1);
    else
        result = false;
    return result;
}
}   // namespace ns_Workshop_ExtraData_AreDirectlyConnected

// @f4 0x1401f7950  shared/misc/Workshop.cpp:17151
namespace ns_Workshop_ExtraData_GetPowerGrid {
class TESObjectREFR;

namespace PowerUtils {
class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apRefr);
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};


namespace Workshop {
class ExtraData : public BSExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*> PowerGridA;
};
}

// src: PC_PDB_2019 0x1401f7950
PowerUtils::PowerGrid* Workshop::ExtraData::GetPowerGrid(TESObjectREFR& arRefr)
{
    PowerUtils::PowerGrid* pResult = 0;
    for (PowerUtils::PowerGrid* pGrid : PowerGridA) {
        if (pGrid && pGrid->ContainsNode(&arRefr)) {
            pResult = pGrid;
            break;
        }
    }
    return pResult;
}
}   // namespace ns_Workshop_ExtraData_GetPowerGrid

// @f4 0x1401f79f0  shared/misc/Workshop.cpp:17168
namespace ns_Workshop_ExtraData_GetPowerGrid_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESObjectREFR;

namespace PowerUtils {
class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apRefr);
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};


namespace Workshop {
class ExtraData : public BSExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*> PowerGridA;
};
}

// src: PC_PDB_2019 0x1401f79f0
PowerUtils::PowerGrid* Workshop::ExtraData::GetPowerGrid(TESObjectREFR& arRefr)
{
    PowerUtils::PowerGrid* pResult = 0;
    for (PowerUtils::PowerGrid* pGrid : PowerGridA) {
        if (pGrid && pGrid->ContainsNode(&arRefr)) {
            pResult = pGrid;
            break;
        }
    }
    return pResult;
}
}   // namespace ns_Workshop_ExtraData_GetPowerGrid_2

// @f4 0x1401f7a90  shared/misc/Workshop.cpp:17191
namespace ns_Workshop_ExtraData_UpdateWirelessConnection {
// Workshop::ExtraData::UpdateWirelessConnection  // src: PDB 1.10.155

struct PowerGrid;  // PowerUtils::PowerGrid  // src: PDB 1.10.155
struct ExtraDataList;
struct BGSKeyword;

extern unsigned char Workshop_hCurrentWorkshop[];  // Workshop::hCurrentWorkshop  // src: PDB 1.10.155
extern void* Workshop_WorkshopItemKeyword_pForm;             // Workshop::WorkshopItemKeyword.pForm  // src: PDB 1.10.155

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataListSmartPointer  // BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
{
    ExtraDataList* pPtr;
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad1[0xD0];
    ExtraDataListSmartPointer spExtraList;  // src: PDB 1.10.155
};

// BSTArrayIterator<PowerUtils::PowerGrid *>  // src: PDB 1.10.155
struct PowerGridIterator
{
    PowerGrid* const* pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase  // BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
{
    PowerGridIterator begin() const
    {
        PowerGridIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data);
        return it;
    }

    PowerGrid* const* end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data) + size;
    }
};

struct ExtraData  // Workshop::ExtraData  // src: PDB 1.10.155
{
    unsigned char pad0[0x18];
    PowerGrid* pCurrentPowerGrid;  // src: PDB 1.10.155
    PowerGridArray PowerGridA;     // src: PDB 1.10.155
    bool UpdateWirelessConnection(TESObjectREFR* arRefr);
};

struct UpdateWirelessConnectionFunc  // UpdateWirelessConnection::<lambda>  // src: PDB 1.10.155
{
    ExtraData* __this;
    TESObjectREFR* arRefr;
    TESObjectREFR** ppowerRadiator;
};

struct WorkshopSmartPointerBase
{
    WorkshopSmartPointerBase() {}
    WorkshopSmartPointerBase(const WorkshopSmartPointerBase&) {}
};

struct WorkshopSmartPointer : WorkshopSmartPointerBase  // BSPointerHandleSmartPointer<TESObjectREFR,...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* arRefr);  // PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool Workshop_IsPowered(TESObjectREFR* arRefr);  // Workshop::IsPowered  // src: PDB 1.10.155
TESObjectREFR* PowerUtils_PowerGrid_FindRadiatorToPowerItem(PowerGrid* apGrid, TESObjectREFR* arRefr);  // PowerUtils::PowerGrid::FindRadiatorToPowerItem  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, WorkshopSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3(ExtraDataList* pExtraData, UpdateWirelessConnectionFunc* apFunc, void* apKeyword);  // ExtraDataList::ForEachLinkedRefChild  // src: PDB 1.10.155
void PowerUtils_ConnectToRadiator(TESObjectREFR* apRadiator, TESObjectREFR* arRefr, ExtraData* apExtra);  // PowerUtils::ConnectToRadiator  // src: PDB 1.10.155

// Finds the power radiator feeding arRefr through this workshop's power grids,
// then through the workshop's linked children when the grids have none.
bool ExtraData::UpdateWirelessConnection(TESObjectREFR* arRefr)
{
    if (!PowerUtils_ItemIsPowerReceiver(arRefr) || Workshop_IsPowered(arRefr))
        return false;

    TESObjectREFR* ppowerRadiator = nullptr;
    WorkshopSmartPointer spworkshop;
    PowerGridIterator it[1];
    it[0] = PowerGridA.begin();
    PowerGrid* const* itEnd = PowerGridA.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent)
    {
        if (*it[0].pCurrent != nullptr)
        {
            ppowerRadiator = PowerUtils_PowerGrid_FindRadiatorToPowerItem(*it[0].pCurrent, arRefr);
            if (ppowerRadiator != nullptr)
                goto connectToRadiator;
        }
    }

    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, &spworkshop);

    TESObjectREFR* m_pObject;
    m_pObject = spworkshop.m_pObject;
    if (m_pObject != nullptr)
    {
        UpdateWirelessConnectionFunc func;
        func.ppowerRadiator = &ppowerRadiator;
        func.__this = this;
        func.arRefr = arRefr;
        ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3(m_pObject->spExtraList.pPtr, &func, Workshop_WorkshopItemKeyword_pForm);
        m_pObject->BSHandleRefObject.DecRefHandle();
    }

    if (ppowerRadiator != nullptr)
    {
connectToRadiator:
        PowerUtils_ConnectToRadiator(ppowerRadiator, arRefr, this);
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_ExtraData_UpdateWirelessConnection

// @f4 0x1401f7d20  shared/misc/Workshop.cpp:17264
namespace ns_Workshop_ExtraData_AddDeletedItem_TESObjectREFR {
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* self);
extern "C" void Workshop_ExtraData_AddDeletedItem_uint(void* self, uint32_t value, int flag);


extern "C" void Workshop_ExtraData_AddDeletedItem_TESObjectREFR(void* self, TESObjectREFR* arRefr)
{
    void* p = (arRefr->cFormType == 0x41) ? arRefr : nullptr;
    if (p != nullptr) {
        p = TESObjectREFR_GetOriginalObjectReference(arRefr);
    } else {
        p = arRefr->data.pObjectReference;
    }
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
    Workshop_ExtraData_AddDeletedItem_uint(self, value, 1);
}
}   // namespace ns_Workshop_ExtraData_AddDeletedItem_TESObjectREFR

// @f4 0x1401f7d70  shared/misc/Workshop.cpp:17272
namespace ns_Workshop_ExtraData_FindDeletedItem_uint {
struct Entry {
    uint32_t id;
};

struct EntryArray {
    Entry** data;
    uint64_t capacity;
    uint32_t size;
};

struct ExtraData {
    void* base;
    uint8_t pad[0x38 - 0x8];
    EntryArray entries;
    uint32_t FindDeletedItem(uint32_t id);
};

uint32_t ExtraData::FindDeletedItem(uint32_t auiFormID)
{
    uint32_t index = 0;
    EntryArray* arr = &entries;
    Entry** it = arr->size == 0 ? 0 : arr->data;
    Entry** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it, ++index) {
        if ((*it)->id == auiFormID) {
            return index;
        }
    }
    return (uint32_t)-1;
}
}   // namespace ns_Workshop_ExtraData_FindDeletedItem_uint

// @f4 0x1401f7dc0  shared/misc/Workshop.cpp:17293
namespace ns_Workshop_ExtraData_FindDeletedItem_TESObjectREFR {

// BSTArray::begin() and end().
template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayBegin(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}

template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayEnd(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

void* ResolveExtraOrBaseReferenceData(const void* apReference);

namespace PowerUtils
{
    class PowerGrid;
}

namespace Workshop
{
    // src: modding community (Workshop::DeletedItemInfo: a form ID and a count)
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the power grids at 0x20, the deleted items at 0x38)
    class ExtraData
    {
    public:
        unsigned int FindDeletedItem(const TESObjectREFR& arRefr) const;

        char cData00[0x20];
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGrids;          // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItems;              // 0x38
    };
}

// The base object of a reference (an actor's comes through its extra data).
inline const TESForm* GetBaseObject(const TESObjectREFR& arRef)
{
    const TESObjectREFR* pActor = arRef.cFormType == 0x41 ? &arRef : 0;   // an actor
    if (pActor)
        return static_cast<const TESForm*>(ResolveExtraOrBaseReferenceData(&arRef));
    return reinterpret_cast<const TESForm*>(arRef.data.pObjectReference);
}

// The index of the deleted item recorded for the reference's base object, or -1.
// src: PC_PDB_2019 0x1401f7dc0
unsigned int Workshop::ExtraData::FindDeletedItem(const TESObjectREFR& arRefr) const
{
    const unsigned int uiFormID = GetBaseObject(arRefr)->iFormID;
    unsigned int uiIndex = 0;
    for (BSTArrayConstIterator<DeletedItemInfo*> it = ArrayBegin(DeletedItems), itEnd = ArrayEnd(DeletedItems); it != itEnd; ++it, ++uiIndex)
    {
        if ((*it)->uiFormID == uiFormID)
            return uiIndex;
    }
    return (unsigned int)-1;
}
}   // namespace ns_Workshop_ExtraData_FindDeletedItem_TESObjectREFR

// @f4 0x1401f7e50  shared/misc/Workshop.cpp:17301
// A slot in the reference table: the key it stands for and how many references are still held.
struct RefEntry {
    uint32_t key;
    uint32_t refCount;
};

// Owner of the reference table. The pointers live at +0x38; the companion BSTArrayBase,
// whose size is decremented when a slot is removed, starts at +0x48.
struct RefTable {
    uint8_t reserved[0x38];
    RefEntry** entries;
    uint64_t reserved2;
    BSTArrayBase base;
};

// Returns the slot holding key, or -1 when the key is not in the table.
uint32_t Workshop_ExtraData_FindDeletedItem_TESObjectREFR(RefTable* table, void* key);

// Releases one reference to key. The slot is dropped from the table when its count reaches zero,
// by overwriting it with the last slot and shrinking the array.
// src: reasoned name (table layout and refcount/size updates at the two call sites).
bool ReleaseReference(RefTable* table, void* key)
{
    bool released = false;
    uint32_t index = Workshop_ExtraData_FindDeletedItem_TESObjectREFR(table, key);
    if (index != 0xFFFFFFFFu) {
        RefEntry* entry = table->entries[index];
        if (entry->refCount != 0) {
            --entry->refCount;
            released = true;
        }
        if (entry->refCount == 0) {
            uint32_t count = table->base.size;
            uint32_t moveCount = 1;
            uint32_t tail = count - index - 1;
            if (tail < moveCount)
                moveCount = tail;
            table->base.MoveItems(table->entries, index, count - moveCount, moveCount, sizeof(void*));
            --table->base.size;
        }
    }
    return released;
}

// @f4 0x1401f7ef0  shared/misc/Workshop.cpp:17329
namespace ns_Workshop_ExtraData_SaveGame {
// Workshop::ExtraData::SaveGame: saves the power grid count and every grid, then the deleted item
// count and every deleted item's form id and count, into the save buffer.

// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)


class BGSSaveFormBuffer;


class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ExpandBuffer(unsigned int auiMinSize);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
        {
            unsigned int uiValue = *apData;
            unsigned int uiNewPosition = iBufferPosition + auiSize;
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<unsigned int*>(Buffer.pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
        }
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};


class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[0x7];
    TESForm* pForm;
};


template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data) + size); }
};

namespace PowerUtils
{
class PowerGrid
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t unknown000[0x70];
};
}

namespace Workshop
{
struct DeletedItemInfo
{
    unsigned int uiFormID;
    unsigned int uiCount;
};

class ExtraData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// src: PC_PDB_2019 0x1401f7ef0
void ExtraData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uinumGrids = PowerGridA.size;
    apSaveGameBuffer->SaveData(&uinumGrids, 4, 0);
    for (PowerUtils::PowerGrid* pGrid : PowerGridA)
        pGrid->SaveGame(apSaveGameBuffer);
    unsigned int uinumDeletedItems = DeletedItemA.size;
    apSaveGameBuffer->SaveData(&uinumDeletedItems, 4, 0);
    for (DeletedItemInfo* pItem : DeletedItemA)
    {
        apSaveGameBuffer->SaveFormID(pItem->uiFormID, 0);
        apSaveGameBuffer->SaveData(&pItem->uiCount, 4, 0);
    }
}
}
}   // namespace ns_Workshop_ExtraData_SaveGame

// @f4 0x1401f8020  shared/misc/Workshop.cpp:17349
namespace ns_Workshop_ExtraData_LoadGame {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors, and BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);


// The end marker of an empty scatter table.
extern uint8_t BSTScatterTableKernel_deadbeef_BSTSet;

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    T* Data() { return static_cast<T*>(allocator.data); }

    bool SetAllocSize(uint32_t auiCount)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        return BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, auiCount, sizeof(T));
    }

    // src: f4decomp_symbols.json (Workshop_DeletedItemInfoPtrArray::AddUninitialized)
    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (Data() + index) T(aValue);
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};


// A hash map: BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection>*>.  src: PC_PDB_2019 (layout)
struct Unknown_HashMap {
    Unknown_HashMap()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = &BSTScatterTableKernel_deadbeef_BSTSet;
        pEntries = nullptr;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t unk20;
    void* pEntries;
};

namespace PowerUtils {

// One element of a power grid's load data.  src: PC_PDB_2019 PowerUtils::GridSaveLoadData
struct GridSaveLoadData;

// A power grid of a workshop.  src: PC_PDB_2019 PowerUtils::PowerGrid (layout)
class PowerGrid {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    PowerGrid() : fCapacity(0.0f), fLoad(0.0f) {}

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown_HashMap AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    uint32_t LoadElement;
    BSTArray<uint32_t, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}  // namespace PowerUtils


namespace Workshop {

// An item deleted from a workshop.  src: PC_PDB_2019 Workshop::DeletedItemInfo
struct DeletedItemInfo {
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    DeletedItemInfo(uint32_t auiFormID, uint32_t auiCount) : uiFormID(auiFormID), uiCount(auiCount) {}

    uint32_t uiFormID;
    uint32_t uiCount;
};

// The workshop data of a workshop reference.  src: PC_PDB_2019 Workshop::ExtraData (layout)
class ExtraData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int32_t PowerRating;
    bool OffGridItems;
};

// Reads the power grids and the deleted items from a save game.  src: PC_PDB_2019 0x1401f8020
void ExtraData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uinumGrids = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumGrids, 4, 4);
    PowerGridA.Clear();
    if (uinumGrids) {
        PowerGridA.SetAllocSize(uinumGrids);
    }
    for (uint32_t i = 0; i < uinumGrids; ++i) {
        PowerUtils::PowerGrid* pgrid = new PowerUtils::PowerGrid;
        pgrid->LoadGame(apLoadGameBuffer);
        PowerGridA.Add(pgrid);
    }
    uint32_t uinumDeletedItems = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumDeletedItems, 4, 4);
    if (uinumDeletedItems) {
        DeletedItemA.SetAllocSize(uinumDeletedItems);
    }
    for (uint32_t i = 0; i < uinumDeletedItems; ++i) {
        uint32_t uiformID = 0;
        uint32_t uicount = 0;
        if (apLoadGameBuffer->GetVersion() >= 66) {
            apLoadGameBuffer->LoadFormID(uiformID);
        } else {
            apLoadGameBuffer->LoadDataEndian(&uiformID, 4, 4);
        }
        apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
        DeletedItemInfo* pitem = new DeletedItemInfo(uiformID, uicount);
        uint32_t index = DeletedItemA.AddUninitialized();
        new (DeletedItemA.Data() + index) DeletedItemInfo*(pitem);
    }
}

}  // namespace Workshop
}   // namespace ns_Workshop_ExtraData_LoadGame

// @f4 0x1401f8300  shared/misc/Workshop.cpp:17381
namespace ns_Workshop_ExtraData_FinishLoadGame {
// addr: 0x1401f8300
// src: reasoned

void PowerUtils_PowerGrid_InitLoadGameData(void* item);

struct Array
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : data; }
    void** end() const { return empty() ? 0 : data + size; }
};

struct ExtraData
{
    uint8_t unk00[0x20];
    Array items; // 0x20

    void Workshop_ExtraData_FinishLoadGame();
};

void ExtraData::Workshop_ExtraData_FinishLoadGame()
{
    for (void* item : items)
    {
        PowerUtils_PowerGrid_InitLoadGameData(item);
    }
}
}   // namespace ns_Workshop_ExtraData_FinishLoadGame

// @f4 0x1401f8350  shared/misc/Workshop.cpp:17392
namespace ns_Workshop_ExtraData_Revert {
uint64_t ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(uint64_t, uint8_t);
uint64_t ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(uint64_t, uint8_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t Workshop_hLastWorkshop;

uint64_t Workshop_ExtraData_Revert(uint64_t self)
{
    const uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    Workshop_hLastWorkshop = value1;
    ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator((self + 0x20), 1);
    return ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(self + 0x38, 1);
}
}   // namespace ns_Workshop_ExtraData_Revert

// @f4 0x1401f8390  shared/misc/Workshop.cpp:17470
namespace ns_Workshop_ExtraData_Load {
// src: PC_PDB_2019 0x1401f8390
// Shared/misc/Workshop.cpp

enum CHUNK_ID
{
    CHUNK_ID_XWPG = 0x47505758,
    CHUNK_ID_XWPN = 0x4e505758
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlignment, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

template <class T, class Allocator>
class BSTArray
{
public:
    T* GetData() { return static_cast<T*>(allocator.data); }

    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(unsigned int auiCount);

    __forceinline T* Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int uiIndex = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (uiIndex == 0xFFFFFFFF)
            return nullptr;
        T* pElement = GetData() + uiIndex;
        if (pElement)
            *pElement = arItem;
        return pElement;
    }

    void Release()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;   // 0x00
    BSTArrayBase base;     // 0x10
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        unsigned int uiData0;  // 0x00
        unsigned int uiData1;  // 0x04
        unsigned int uiData2;  // 0x08
    };

    class PowerGrid
    {
    public:
        PowerGrid();

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        void* pUnk18;  // 0x18
        void* pUnk20;  // 0x20
        void* pUnk28;  // 0x28
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> GridNodes;  // 0x30
        int iNodeIndex;  // 0x48
        int iUnk4C;      // 0x4c
        void* pUnk50;    // 0x50
        void* pUnk58;    // 0x58
        void* pUnk60;    // 0x60
        void* pUnk68;    // 0x68
    };
}

extern "C" PowerUtils::PowerGrid* PowerUtils_PowerGrid_ctor(PowerUtils::PowerGrid* apGrid);

namespace Workshop
{
    class DeletedItemInfo;

    class ExtraData
    {
    public:
        void Load(TESFile* apFile);

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        PowerUtils::PowerGrid* pCurrentPowerGrid;                              // 0x18
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;    // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;        // 0x38
        int PowerRating;    // 0x50
        bool OffGridItems;  // 0x54
    };
}

void Workshop::ExtraData::Load(TESFile* apFile)
{
    switch (apFile->GetTESChunk())
    {
    case CHUNK_ID_XWPN:
        {
            PowerUtils::PowerGrid* pGrid = pCurrentPowerGrid;
            if (pGrid)
            {
                apFile->GetChunkData(&pGrid->GridNodes[pGrid->iNodeIndex],
                                     sizeof(PowerUtils::GridSaveLoadData));
                ++pGrid->iNodeIndex;
            }
        }
        break;
    case CHUNK_ID_XWPG:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            PowerUtils::PowerGrid* pGrid = static_cast<PowerUtils::PowerGrid*>(
                MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(PowerUtils::PowerGrid), 0, false));
            if (pGrid)
                pGrid = PowerUtils_PowerGrid_ctor(pGrid);
            pCurrentPowerGrid = pGrid;
            PowerGridA.Add(pCurrentPowerGrid);

            PowerUtils::PowerGrid* pLoadedGrid = pCurrentPowerGrid;
            unsigned int uiCount = 0;
            apFile->GetChunkData(&uiCount, 4);
            pLoadedGrid->GridNodes.Release();
            if (uiCount)
                pLoadedGrid->GridNodes.SetSize(uiCount);
            pLoadedGrid->iNodeIndex = 0;
        }
        break;
    }
}
}   // namespace ns_Workshop_ExtraData_Load

// @f4 0x1401f84f0  shared/misc/Workshop.cpp:17495
namespace ns_Workshop_ExtraData_InitItem {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

namespace PowerUtils {
// The power network of one workshop.  src: modding community (Buffout 4 PDB)
class PowerGrid {
public:
    // PowerUtils::PowerGrid::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem(TESForm* item);
};
}

namespace Workshop {
// The workshop data of a reference.  src: modding community (Buffout 4 PDB)
class ExtraData {
public:
    // Workshop::ExtraData::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem(TESForm* item);

    uint8_t pad000[0x20];  // src: reasoned (the power grids start at +0x20)
    PointerArray<PowerUtils::PowerGrid> powerGrids;
};

// Gives an item to every power grid.
void ExtraData::InitItem(TESForm* apOwner)
{
    for (PowerUtils::PowerGrid* grid : powerGrids) {
        grid->InitItem(apOwner);
    }
}
}
}   // namespace ns_Workshop_ExtraData_InitItem

// @f4 0x1401f8830  shared/misc/Workshop.cpp:15256
namespace ns_Workshop_ContextData_ctor {
struct ContextData;
struct Actor;
struct Cell;
struct WorldSpace;

struct SpatialDispatch
{
    const void* inheritedMethods[0x738 / sizeof(void*)];
    void (*getBounds)(Actor*, Point3*, Point3*, bool);
};

struct Actor
{
    const SpatialDispatch* dispatch;
    unsigned char referenceState[0xb0];
    Cell* cell;
    void* extraData;
    uint32_t referenceFlags;
};

extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern const float NiPoint3_UNIT_Y, NiPoint3_UNIT_Y_y, NiPoint3_UNIT_Y_z;
WorldSpace* TESObjectREFR_GetWorldSpace(Actor* source);

struct ContextData
{
    Point3 minimum;
    Point3 maximum;
    uint32_t referenceFlags;
    Cell* cell;
    WorldSpace* world;

    ContextData* Workshop_ContextData_ctor(Actor* source);
};

ContextData* ContextData::Workshop_ContextData_ctor(Actor* arActor)
{
    minimum.x = NiPoint3_ZERO;
    minimum.y = NiPoint3_ZERO_y;
    minimum.z = NiPoint3_ZERO_z;
    maximum.x = NiPoint3_UNIT_Y;
    maximum.y = NiPoint3_UNIT_Y_y;
    maximum.z = NiPoint3_UNIT_Y_z;
    referenceFlags = arActor->referenceFlags;
    cell = arActor->cell;
    world = TESObjectREFR_GetWorldSpace(arActor);
    arActor->dispatch->getBounds(arActor, &minimum, &maximum, false);
    return this;
}
}   // namespace ns_Workshop_ContextData_ctor

// @f4 0x1401f8940  shared/misc/Workshop.cpp:7034
uint64_t ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(uint64_t, uint8_t);

uint64_t Workshop_WorkshopMenuNode_Clear(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(self + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x44) = 0;
    *reinterpret_cast<uint8_t*>(self + 0x48) = static_cast<uint8_t>(0);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x20);
    if (value6 <= 0) {
        return static_cast<uint64_t>(0);
    }
    return ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator((self + 16), 1);
}

// @f4 0x1401f8970  shared/misc/Workshop.cpp:7055
namespace ns_Workshop_WorkshopMenuNode_AddFormList {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// A list of forms.  src: RTTI
class BGSListForm {
public:
    uint8_t pad000[0x20];  // src: reasoned (the forms start at +0x20)
    PointerArray<TESForm> forms;
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The step run on each form of the list (a lambda of the game, called as its own function).  src: reasoned
    struct AddForm {
        // _lambda_73129c84541bfde391f8dbef643cbd40_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t Workshop_lambda_73129c84_operator_call(TESForm* form);

        WorkshopMenuNode* node;
        uint16_t& depth;
    };

    // Workshop::WorkshopMenuNode::AddFormList  // src: modding community (Buffout 4 PDB)
    void AddFormList(BGSListForm& list, uint16_t depth);
};

// Adds every form of the list under this node.
void WorkshopMenuNode::AddFormList(BGSListForm& arList, uint16_t auiRow)
{
    AddForm add = { this, auiRow };
    for (TESForm* form : arList.forms) {
        if (!add.Workshop_lambda_73129c84_operator_call(form)) {
            break;
        }
    }
}
}
}   // namespace ns_Workshop_WorkshopMenuNode_AddFormList

// @f4 0x1401f89e0  shared/misc/Workshop.cpp:7282
namespace ns_Workshop_WorkshopMenuNode_RenumberWorkshopNodes {
struct Node
{
    char pad00[0x10];
    Node** children;      // 0x10
    char pad18[0x8];
    uint32_t childCount;            // 0x20
    char pad24[0x44 - 0x24];
    uint16_t depth;                 // 0x44
    uint16_t index;                 // 0x46

    void Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t value);
};

void Node::Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t auiRow)
{
    for (uint16_t i = 0; i < childCount; ++i)
    {
        children[i]->Workshop_WorkshopMenuNode_RenumberWorkshopNodes(auiRow + 1);
        children[i]->depth = auiRow;
        children[i]->index = i;
    }
}
}   // namespace ns_Workshop_WorkshopMenuNode_RenumberWorkshopNodes

// @f4 0x1401f8a70  shared/misc/Workshop.cpp:7298
namespace ns_Workshop_WorkshopMenuNode_CheckForValidChildren {
// The form's type as the engine's enum.
inline ENUM_FORM_ID GetFormTypeOf(const TESForm* apForm) { return static_cast<ENUM_FORM_ID>(apForm->cFormType); }


// A form list: only its forms (PC_PDB_2019 layout: ArrayOfForms at 0x20, its size at 0x30).
class BGSListForm : public TESForm
{
public:
    TESForm* const* begin() const { return uiCount == 0 ? 0 : ppForms; }
    TESForm* const* end() const { return uiCount == 0 ? 0 : ppForms + uiCount; }

    TESForm** ppForms;              // 0x20
    unsigned int uiCapacity;        // 0x28
    unsigned int uiPad2C;
    unsigned int uiCount;           // 0x30
};

// The constructible object (recipe) form type; ENUM_FORM_ID's enumerators are not shared yet.
const ENUM_FORM_ID ENUM_FORM_ID_COBJ = COBJ_ID;


// The default objects: only the one compared here (at 0xC10).
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    char cPad000[0xC10];
    TESForm* pWorkshopDefaultKeyword;   // 0xC10
};

namespace Workshop
{
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

// The functor CheckForValidChildren hands to ForEachFormOfType (a lambda in the game; the shared map names its type
// WorkshopRecipeFilterFunctor): whether any recipe the keyword filters for can be shown.
struct WorkshopRecipeFilterFunctor
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && *ppKeyword && !((*ppKeyword)->iFormFlags >> 5 & 1))
        {
            TESForm* pKeyword = *ppKeyword;
            if (BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pWorkshopDefaultKeyword == pKeyword)
                pKeyword = 0;
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), static_cast<BGSKeyword*>(pKeyword)))
                *pbFound = true;
        }
    }

    TESForm** ppKeyword;
    bool* pbFound;
};

// The form tables (PC_PDB_2019 layout: one BSTArray<TESForm*> of 0x18 bytes per form type from 0x68).
class TESDataHandler
{
public:
    struct FormArray
    {
        TESForm** ppForms;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiCount;
        unsigned int uiPad14;
    };

    // Hands every form of a type to the functor. The game compiles this template member out of line in the file and
    // the caller's code depends on its body being visible; this body follows the game's function but is not checked
    // byte for byte here.
    template <class T>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const T& arFunctor)
    {
        FormArray& rArray = kFormArrays[aeType];
        TESForm** ppEnd = rArray.uiCount ? rArray.ppForms + rArray.uiCount : 0;
        for (TESForm** ppForm = rArray.uiCount ? rArray.ppForms : 0; ppForm != ppEnd; ++ppForm)
            arFunctor(*ppForm);
    }

    char cPad00[0x68];
    FormArray kFormArrays[0x9F];    // 0x68
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

namespace Workshop
{
// One node of the workshop menu: only the filter keyword is read here.  src: PC_PDB_2019 (layout)
class WorkshopMenuNode
{
public:
    bool CheckForValidChildren(BGSListForm* apList);

    BGSKeyword* pFilterKeyword;     // 0x00
};
}

// src: PC_PDB_2019 0x1401f8a70
// Whether a form list holds anything the menu can show: a keyword (other than the node's own filter) with a
// showable recipe, or a nested list that does.
bool Workshop::WorkshopMenuNode::CheckForValidChildren(BGSListForm* apList)
{
    Workshop::WorkshopMenuNode* pThis = this;
    bool bretVal = false;
    for (TESForm* const* ppIter = apList->begin(), *const* ppEnd = apList->end(); ppIter != ppEnd; ++ppIter)
    {
        TESForm* pForm = *ppIter;
        if (!pForm)
            continue;
        switch (GetFormTypeOf(pForm))
        {
        case 4:
            if (pForm == pThis->pFilterKeyword)
                continue;
            {
                WorkshopRecipeFilterFunctor kFilter = { &pForm, &bretVal };
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->ForEachFormOfType(ENUM_FORM_ID_COBJ, kFilter);
            }
            break;
        case 0x5E:
            bretVal |= pThis->CheckForValidChildren(static_cast<BGSListForm*>(pForm));
            break;
        default:
            continue;
        }
        if (bretVal)
            break;
    }
    return bretVal;
}
}   // namespace ns_Workshop_WorkshopMenuNode_CheckForValidChildren

// @f4 0x1401f8b50  shared/misc/Workshop.cpp:7351
namespace ns_Workshop_WorkshopMenuNode_FindAndSetSelectedNode {
struct SizedForm
{
    uint8_t unk00[0x14];
    int32_t size;
};

struct WorkshopMenuNode
{
    SizedForm* parent;
    uint8_t unk08[8];
    WorkshopMenuNode** children;
    uint8_t unk18[8];
    uint32_t childCount;
    uint8_t unk24[0x14];
    SizedForm* owner;
    uint8_t unk40[4];
    uint16_t slot;
    uint16_t unk46;
    bool visited;

    bool Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t depth, unsigned int expected, uint16_t* result);
    WorkshopMenuNode* GetChild(uint16_t index) const { return children[index]; }
    bool Record(uint16_t* result)
    {
        if (*result == 0)
        {
            *result = slot;
        }
        visited = true;
        return true;
    }
};

void BSCRC32_GenerateCRC_2(int32_t* value, int32_t arg, int32_t flags);

// Looks for the expected value in this node's subtree and records the slot of the match.
bool WorkshopMenuNode::Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t auiRow, unsigned int auiCRC, uint16_t* auiOUTRow)
{
    bool found = false;
    uint16_t index = 0;
    while (!found && index < childCount)
    {
        WorkshopMenuNode** list = children;
        found = list[index]->Workshop_WorkshopMenuNode_FindAndSetSelectedNode(auiRow + 1, auiCRC, auiOUTRow);
        index = index + 1;
    }
    if (!found)
    {
        int32_t crc = 0;
        int32_t ownerSize = owner ? owner->size : 0;
        int32_t parentSize = parent ? parent->size : 0;
        BSCRC32_GenerateCRC_2(&crc, slot + parentSize + ownerSize, 0);
        if (crc != auiCRC)
        {
            return false;
        }
    }
    return Record(auiOUTRow);
}
}   // namespace ns_Workshop_WorkshopMenuNode_FindAndSetSelectedNode

// @f4 0x1401f8c20  shared/misc/Workshop.cpp:7388
// A node of a tree whose children are kept in a BSTArray of node pointers.
struct TreeNode {
    void* unk00;
    void* unk08;
    BSTArrayHeapAllocator children;
    BSTArrayBase childCount;
    uint32_t unk24;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t id;
    uint16_t valueA;
    uint16_t valueB;

    TreeNode** GetChildren() const { return static_cast<TreeNode**>(children.data); }
    bool Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB);
};

// Searches this node and its subtree, depth first, for the node with the given id; when found, copies that node's
// two values out and returns true.
bool TreeNode::Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB)
{
    bool found = false;
    if (id == searchId) {
        *outA = valueA;
        *outB = valueB;
        found = true;
    } else {
        for (uint16_t i = 0; !found && i < childCount.size; ++i) {
            found = GetChildren()[i]->Workshop_WorkshopMenuNode_FindLocation(searchId, outA, outB);
        }
    }
    return found;
}

// @f4 0x1401f8dc0  shared/misc/Workshop.cpp:15006
// candidate for Workshop::GetPathTextToWorkshopMenuNode (0x1401f8dc0)

enum { MAX_PATH_LENGTH = 260 };

extern "C" __declspec(dllimport) errno_t __cdecl strncpy_s(char* apDest, size_t auiDestSize, const char* apSrc, size_t auiCount);
extern "C" __declspec(dllimport) errno_t __cdecl strcat_s(char* apDest, size_t auiDestSize, const char* apSrc);


namespace Workshop {
class WorkshopMenuNode;
}


// an empty array keeps a null cursor
template <>
class BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<Workshop::WorkshopMenuNode*> iterator;

    iterator begin()
    {
        Workshop::WorkshopMenuNode** first;
        if (!size)
            first = 0;
        else
            first = static_cast<Workshop::WorkshopMenuNode**>(this->data);
        return iterator(first);
    }

    iterator end()
    {
        Workshop::WorkshopMenuNode** last;
        if (!size)
            last = 0;
        else
            last = static_cast<Workshop::WorkshopMenuNode**>(this->data) + size;
        return iterator(last);
    }

    Workshop::WorkshopMenuNode*& operator[](uint32_t auiIndex) { return static_cast<Workshop::WorkshopMenuNode**>(this->data)[auiIndex]; }
};

namespace Workshop {

class WorkshopMenuNode {
public:
    bool GetSelectedChild(WorkshopMenuNode*& arpChild)
    {
        for (WorkshopMenuNode* pChild : ChildA) {
            arpChild = pChild;
            if (arpChild->bSelected)
                return true;
        }
        ChildA[0]->bSelected = true;
        arpChild = ChildA[0];
        return false;
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};

bool GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter);
}

// The workshop menu's root node and its current depth
extern Workshop::WorkshopMenuNode Workshop_RootNode;
extern unsigned short Workshop_uiCurrentRow;
extern const char str_empty_16[];

__forceinline void AppendNodeName(char* apPath, const char* apDelimiter, const Workshop::WorkshopMenuNode* apNode)
{
    if (strlen(apPath) > 0)
        strcat_s(apPath, MAX_PATH_LENGTH, apDelimiter);
    strcat_s(apPath, MAX_PATH_LENGTH, TESFullName::GetFullName(apNode->pFilterKeyword));
}

// src: PC_PDB_2019 0x1401f8dc0
bool Workshop::GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter)
{
    strncpy_s(pPath, MAX_PATH_LENGTH + 1, str_empty_16, MAX_PATH_LENGTH);

    WorkshopMenuNode* pNode;
    Workshop_RootNode.GetSelectedChild(pNode);

    unsigned int uiDepth = 0;
    while (uiDepth < Workshop_uiCurrentRow && pNode && pNode->ChildA.size > 0) {
        if (pNode->pFilterKeyword && pPath && pDelimiter)
            AppendNodeName(pPath, pDelimiter, pNode);
        if (pNode->GetSelectedChild(pNode))
            ++uiDepth;
    }

    if (pNode && pNode->ChildA.size > 0 && pNode->pFilterKeyword && pPath && pDelimiter)
        AppendNodeName(pPath, pDelimiter, pNode);

    if (uiDepth == Workshop_uiCurrentRow)
        return true;
    return false;
}

// @f4 0x1401f8fb0  shared/misc/Workshop.cpp:15082
namespace ns_Workshop_GetSelectedNodeInRowHasChildren {
struct Local10;
struct Result0;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x20];
	unsigned int u20;
};

Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned __int64, void*);

unsigned char Workshop_GetSelectedNodeInRowHasChildren(unsigned __int64 auiRow)
{
	Local10 uicolumn;
	uicolumn.u0 = 0;
	Result0* selectedWorkshopMenuNode = Workshop_GetSelectedWorkshopMenuNode(auiRow, &uicolumn);
	if (selectedWorkshopMenuNode)
	{
	if (selectedWorkshopMenuNode->u20 > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Workshop_GetSelectedNodeInRowHasChildren

// @f4 0x1401fc230  shared/misc/Workshop.cpp:4047
// Compares two values according to a comparison mode (1..6).
int PowerUtils_CheckLogicGate(int aMode, unsigned int aValue, unsigned int aTest)
{
	int result = 0;
	switch (aMode) {
	case 1: result = aValue == aTest; break;
	case 2: result = aTest >= 1; break;
	case 4: result = aValue != aTest; break;
	case 5: result = aTest == 0; break;
	case 3: result = aTest == 1; break;
	case 6: if (aTest == 0 || aTest == aValue) result = 1; break;
	}
	return result;
}

// @f4 0x1401fc2c0  shared/misc/Workshop.cpp:4084
// True unless the id is set and equals the other.
bool PowerUtils_CheckConnectionType(int id, int other)
{
    if (id && id == other)
        return false;
    return true;
}

// @f4 0x1401fc2e0  shared/misc/Workshop.cpp:2039
namespace ns_PowerUtils_GetLogicOperation {
struct ActorValueOwner;
struct ActorValueOwnerTable {
  const void *unknown00;
  float (*GetValue)(ActorValueOwner *owner, const void *value);
};
struct ActorValueOwner {
  const ActorValueOwnerTable *vtable;
};
extern const void *BSTSingletonImplicit_ActorValue_QInstance();
// src: reasoned integer value query through the embedded actor-value owner.
int32_t QueryEmbeddedActorValue(void *apRefr) {
  if (apRefr) {
    const uint8_t *definitions = static_cast<const uint8_t *>(BSTSingletonImplicit_ActorValue_QInstance());
    const void *value = *reinterpret_cast<void *const *>(definitions + 0x408);
    ActorValueOwner *owner = reinterpret_cast<ActorValueOwner *>(
        static_cast<uint8_t *>(apRefr) + 0x58);
    return static_cast<int32_t>(owner->vtable->GetValue(owner, value));
  }
  return LOGIC_NOOP;
}
}   // namespace ns_PowerUtils_GetLogicOperation

// @f4 0x1401fc360  shared/misc/Workshop.cpp:2022
namespace ns_PowerUtils_ItemInterruptsPower {
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0x408];
    ActorValueInfo* pAV1;       // 0x408
    ActorValueInfo* pAV2;       // 0x410
};


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo* apInfo);
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner actorValueOwner;    // 0x58
    char pad60[0xe0 - 0x60];
    TESForm* pBaseForm;                 // 0xe0
};

class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OPEN_STATE_NONE = 0, OPEN_STATE_OPEN = 1 };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR* apRef); }

namespace PowerUtils {
bool ItemIsPowerReceiver(const TESObjectREFR& arRefr);
bool ItemInterruptsPower(TESObjectREFR& arRefr);
}

static float getPowerValue(TESObjectREFR& ref, bool first) {
    ActorValue& values = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueInfo* info = first ? values.pAV1 : values.pAV2;
    return ref.actorValueOwner.GetValue(info);
}
// src: PC_PDB_2019 0x1401fc360
bool PowerUtils::ItemInterruptsPower(TESObjectREFR& arRefr) {
    return !ItemIsPowerReceiver(arRefr) && ((TESObjectACTI::IsSwitch(arRefr.pBaseForm) && BGSOpenCloseForm::GetOpenState(&arRefr) == BGSOpenCloseForm::OPEN_STATE_OPEN) || Workshop::ItemNeedsRepair(&arRefr) || (static_cast<int>(getPowerValue(arRefr, true)) && !(getPowerValue(arRefr, false) > 0.0f)));
}
}   // namespace ns_PowerUtils_ItemInterruptsPower

// @f4 0x1401fc4b0  shared/misc/Workshop.cpp:472
struct RemoveHavok_Part;
void bhkWorld_RemoveObjects(RemoveHavok_Part* part, bool a, bool b);

// Reasoned: applies the flag to this object's part (virtual at 0x460).
class RemoveHavok_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();    virtual RemoveHavok_Part* GetPart(); // 0x460

    void RemoveHavok(bool flag);
};

void RemoveHavok_Object::RemoveHavok(bool flag)
{
    bhkWorld_RemoveObjects(GetPart(), true, flag);
}

// @f4 0x1401fc4e0  shared/misc/Workshop.cpp:485
namespace ns_IsValidSnapPoint {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int S26_Workshop;
extern void* FixedStrings_strAttachLight;
extern void* FixedStrings_strOriginPointString;
extern void* FixedStrings_strRotationPointString;
extern void* FixedStrings_strSinkMaxPointString;
extern void* FixedStrings_strForwardCastPointString;
extern void* FixedStrings_strWorkshopSnapPointString;
extern void* parentNameStr;
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr();

bool IsValidSnapPoint(Object* arspItemConnectPoint)
{
    if ((S26_Workshop & 1) == 0)
    {
        S26_Workshop = S26_Workshop | 1;
        BSFixedString_ctor_char(&parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr);
    }
    if (((((((arspItemConnectPoint->m0 != 0 && arspItemConnectPoint->m0->m10 != FixedStrings_strOriginPointString) && arspItemConnectPoint->m0->m10 != FixedStrings_strRotationPointString) && arspItemConnectPoint->m0->m10 != FixedStrings_strSinkMaxPointString) && arspItemConnectPoint->m0->m10 != FixedStrings_strForwardCastPointString) && arspItemConnectPoint->m0->m10 != FixedStrings_strWorkshopSnapPointString) && arspItemConnectPoint->m0->m10 != FixedStrings_strAttachLight) && arspItemConnectPoint->m0->m8 == parentNameStr)
    {
        return true;
    }
    return false;
}
}   // namespace ns_IsValidSnapPoint

// @f4 0x1401fc580  shared/misc/Workshop.cpp:560
extern const unsigned char SwitchByteTable[0x1fc6b4] = {1};

extern void* pPlayer_2;
extern int BSUntypedPointerHandle_21_5_hNull;
extern float fWorkshopShaderSolidBurstAmount_uValue_str;
extern uint8_t bWorkshopShaderOutlineByDefault_uValue_str;
extern float fWorkshopShaderOutlineBurstAmount_uValue_str;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern uint8_t bWorkshopForceGreenDefaultShader_uValue_str;
extern float real_3ed70a3d;
extern float real_3f7d70a4;
extern float real_3efae148;
extern float fWireConnectEffectColorG_uValue_str;
extern float fWireConnectEffectColorR_uValue_str;
extern float fWireConnectEffectColorB_uValue_str;
extern float real_3dcccccd;
extern float real_3e5ce076;
extern float real_3eac8b44;
extern float real_3f6e147b;
extern float real_3f57ced9;
extern float real_3f800000;
extern unsigned char lambda_1472f570_operator_call_helper[];
void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
void ImageSpaceEffectVatsTarget_ClearOverrideColor();

void SetVATShaderColor(int aeColor)
{
    int color = aeColor;
    float f0 = fWorkshopShaderSolidBurstAmount_uValue_str;
    if (*(int*)((uint8_t*)pPlayer_2 + 0xb1c) != BSUntypedPointerHandle_21_5_hNull)
        color = 1;
    uint8_t flag = bWorkshopShaderOutlineByDefault_uValue_str;
    float f1 = fWorkshopShaderOutlineBurstAmount_uValue_str;
    ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f1 : f0;

    switch (color) {
    case 1:
        ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f0 : f1;

    case 0:
        if (bWorkshopForceGreenDefaultShader_uValue_str != 0) {
            ImageSpaceEffectVatsTarget_SetOverrideColor(real_3efae148, real_3f7d70a4, real_3ed70a3d);
            return;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    case 2:
        ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
        return;
    case 4:
        {
            float sub = real_3dcccccd;
            float blue = fWireConnectEffectColorB_uValue_str;
            float green = fWireConnectEffectColorG_uValue_str;
            float red = fWireConnectEffectColorR_uValue_str;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red - sub, green - sub, blue - sub);
            return;
        }
    case 3:
        ImageSpaceEffectVatsTarget_SetOverrideColor(real_3f6e147b, real_3eac8b44, real_3e5ce076);
        return;
    case 5:
        {
            float green = real_3f57ced9;
            float red = real_3f800000;
            float blue = 0.0f;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red, green, blue);
            return;
        }
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    }
}

// @f4 0x1401fc6e0  shared/misc/Workshop.cpp:601
namespace ns_ClearHighlightedItem {
extern void VatsEffectControl_Disable(bool flag);
void ClearHighlightedItem()
{
    VatsEffectControl_Disable(true);
}
}   // namespace ns_ClearHighlightedItem

// @f4 0x1401fc6f0  shared/misc/Workshop.cpp:607
namespace ns_SetHightlightedItem {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];


struct VatsEffectTarget
{
    volatile long refCount;
};

struct BSTSmartPointerVatsEffectTarget
{
    VatsEffectTarget* ptr;
};

void VatsEffectControl_Enable(bool a, bool b);
void MemoryManager_UpdateInitState(void* pool, int* state);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t flags, bool aligned);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget* target, NiAVObject* object);
void VatsEffectControl_AddTarget(const BSTSmartPointerVatsEffectTarget& target);
void VatsEffectTarget_dtor(VatsEffectTarget* target);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

namespace {

// src: PC_PDB_2019 0x1401fc6f0
void SetHightlightedItem(NiAVObject* apObject)
{
    VatsEffectControl_Enable(false, true);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    VatsEffectTarget* sptarget = static_cast<VatsEffectTarget*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xA8u, 0, false));

    if (sptarget)
        sptarget = VatsEffectTarget_ctor(sptarget, apObject);

    BSTSmartPointerVatsEffectTarget smartTarget;
    smartTarget.ptr = sptarget;

    if (smartTarget.ptr)
        _InterlockedIncrement(&smartTarget.ptr->refCount);

    VatsEffectControl_AddTarget(smartTarget);

    sptarget = smartTarget.ptr;
    if (sptarget) {
        if (_InterlockedDecrement(&sptarget->refCount) == 0) {
            VatsEffectTarget_dtor(sptarget);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, sptarget, false);
        }
    }
}

}
}   // namespace ns_SetHightlightedItem

// @f4 0x1401fc7d0  shared/misc/Workshop.cpp:1317
namespace ns_EvaluateRequiredItems {
int Workshop_lambda_0c7c8bb8_operator_call(__int64, __int64, int);

struct RequiredItem
{
    void* form;
    uint32_t count;
};

class RequiredItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    RequiredItem* begin() const { return empty() ? 0 : static_cast<RequiredItem*>(data); }
    RequiredItem* end() const { return empty() ? 0 : static_cast<RequiredItem*>(data) + size; }
};

struct ConstructibleObject
{
    uint8_t pad0[0x50];
    RequiredItemArray* pRequiredItemA;
};

struct ItemCheckContext
{
    bool* abRepair;
    void* arspWorkshopCont;
    bool* bhasAll;
    unsigned int* uiminimumBuildCount;
};

bool EvaluateRequiredItems(__int64 arRecipe, __int64 arspWorkshopCont, bool abRepair, unsigned int* aruiBuildCount)
{
    bool bhasAll = true;
    *aruiBuildCount = 0;
    unsigned int uiminimumBuildCount = (unsigned int)-1;
    if (*(void**)arspWorkshopCont != 0) {
        ItemCheckContext ctx = { &abRepair, (void*)arspWorkshopCont, &bhasAll, &uiminimumBuildCount };
        RequiredItemArray* items = (&((ConstructibleObject*)arRecipe)->pRequiredItemA)[0];
        if (items != 0) {
            for (RequiredItem& item : *items) {
                if (Workshop_lambda_0c7c8bb8_operator_call((__int64)&ctx, (__int64)item.form, (int)item.count) == 0) {
                    break;
                }
            }
        }
    }
    if (bhasAll && uiminimumBuildCount < 0xffffffffu) {
        *aruiBuildCount = uiminimumBuildCount;
    }
    return bhasAll;
}
}   // namespace ns_EvaluateRequiredItems

// @f4 0x1401fc8a0  shared/misc/Workshop.cpp:539
namespace ns_UpdateReferenceTransform {
// For a reference: applies the given object (TESObjectREFR_SetLocationOnReference) and angle (TESObjectREFR_SetAngleOnReferenceZ), then adds the reference's
// handle to one of two global handle lists depending on the flag. Real name unknown.

struct ObjectRefHandle
{
    uint32_t handle;
};

struct HandleList;
extern HandleList Workshop_UpdatePositionItemsA;
extern HandleList Workshop_UpdatePositionAndMakeStaticItemsA;
void AddUnique_BSPointerHandle_TESObjectREFR(HandleList* list, const ObjectRefHandle& handle);

struct TESObjectREFR;
void TESObjectREFR_SetLocationOnReference(TESObjectREFR* ref, void* object);
void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR* ref, float angle);
const ObjectRefHandle& TESObjectREFR_GetHandle(TESObjectREFR* ref, ObjectRefHandle* handle);   // CreateRefHandle

void UpdateReferenceTransform(TESObjectREFR* ref, void* arTransl, float afZRotation, bool aMakeStatic)
{
    if (ref) {
        TESObjectREFR_SetLocationOnReference(ref, arTransl);
        TESObjectREFR_SetAngleOnReferenceZ(ref, afZRotation);
        ObjectRefHandle handle;
        const ObjectRefHandle& h = TESObjectREFR_GetHandle(ref, &handle);
        if (aMakeStatic)
            AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_UpdatePositionAndMakeStaticItemsA, h);
        else
            AddUnique_BSPointerHandle_TESObjectREFR(&Workshop_UpdatePositionItemsA, h);
    }
}
}   // namespace ns_UpdateReferenceTransform

// @f4 0x1401fcdd0  shared/misc/Workshop.cpp:631
namespace ns_Workshop_lambda_a927b49a_operator_call {
class hknpShape
{
public:
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void Apply(const void* what, void* value);   // 0x30
};

struct Object;

hknpShape* bhkNPCollisionObject_GetShape(Object* object);
bool bhkNPCollisionObject_GetAabb(Object* object, void* key);
extern char g_vectorfConstants_29_m128_f32_0;

struct Functor
{
    void* key;              // 0x00
    void* value;            // 0x08

    int Workshop_lambda_a927b49a_operator_call(Object* object);
};

int Functor::Workshop_lambda_a927b49a_operator_call(Object* apColObj)
{
    uint8_t applied = 0;
    if (apColObj)
    {
        hknpShape* part = bhkNPCollisionObject_GetShape(apColObj);
        if (part && bhkNPCollisionObject_GetAabb(apColObj, key))
        {
            part->Apply(&g_vectorfConstants_29_m128_f32_0, value);
            applied = 1;
        }
    }
    return applied != 0;
}
}   // namespace ns_Workshop_lambda_a927b49a_operator_call

// @f4 0x1401ff360  shared/misc/Workshop.cpp:1195
namespace ns_GetSnappedReference_Workshop {
struct WorkshopReference;
struct ConnectionPoint;
struct ConnectionFilter;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


void BSFixedString_dtor(FixedString* string);

struct Parent
{
    long uiRefCount;
    FixedString source;
    FixedString destination;
};

struct SnappedReferencePointStatus
{
    uint32_t status;
    Parent* names;

    SnappedReferencePointStatus() : status(4), names(0) {}

    void ReleaseNames()
    {
        Parent* previous = names;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
        {
            BSFixedString_dtor(&previous->destination);
            BSFixedString_dtor(&previous->source);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
};

WorkshopReference* GetSnappedReference_SnappedReferencePointStatus(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, SnappedReferencePointStatus& result, float radius);

WorkshopReference* GetSnappedReference_Workshop(WorkshopReference* arRefr, const ConnectionPoint& arConnectPointWS,
                                const ConnectionFilter& arPhysicsWorld, float aRadius)
{
    SnappedReferencePointStatus status;
    WorkshopReference* target = GetSnappedReference_SnappedReferencePointStatus(arRefr, arConnectPointWS, arPhysicsWorld, status, aRadius);
    status.ReleaseNames();
    return target;
}
}   // namespace ns_GetSnappedReference_Workshop

// @f4 0x1401ff4e0  shared/misc/Workshop.cpp:1209
namespace ns_Workshop_lambda_4b299c8a_operator_call {
uint64_t IsValidSnapPoint(uint64_t);

bool Workshop_lambda_4b299c8a_operator_call(uint64_t self, uint64_t arspPoint)
{
    const uint64_t callResult1 = IsValidSnapPoint(arspPoint);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace ns_Workshop_lambda_4b299c8a_operator_call

// @f4 0x1401ff750  shared/misc/Workshop.cpp:1247
namespace ns_Workshop_lambda_9dace970_operator_call {
struct TESObjectREFR {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};

extern unsigned char atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_251b328c[];
extern unsigned char str_WorkshopConnectPoints[];
extern unsigned char anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr[];
extern unsigned char anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c[];
extern unsigned char BSConnectPoint_Parents_TagS[];
unsigned char IsValidSnapPoint(__int64);
void BSTArray_ForEach_lambda_aad38bcc(__int64, __int64);
void BSFixedString_ctor_char(__int64, __int64);
__int64 NiObjectNET_GetExtraData(__int64, __int64);
void atexit_atonexit(__int64);

int Workshop_lambda_9dace970_operator_call(__int64 self, __int64 arspItemSnapPoint)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 extraData;
    __int64 v1061;
    unsigned int v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    unsigned int v1115;
    __int64 v_l8;
    unsigned char t9;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)(arspItemSnapPoint));
    v1006 = (__int64)((__int64)(arspItemSnapPoint));
    v1011 = (unsigned char)IsValidSnapPoint((__int64)(v1005));
    v1020 = (unsigned int)((unsigned int)0);
    if (v1011 != (unsigned char)0) {
        v1021 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1022 = (__int64)(*(__int64*)((char*)(v1004)));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1021);
        v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1022);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1023);
        v1024 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        v_lh0 = (__int64)(v1020);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1024);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 32));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1025);
        v1026 = (__int64)(*(__int64*)((char*)(v1004) + 40));
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1026);
        v1027 = (__int64)(*(__int64*)((char*)(v1004) + 48));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1027);
        v1028 = (__int64)(*(__int64*)((char*)(v1004) + 56));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1028);
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 64));
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1029);
        v1030 = (__int64)(*(__int64*)((char*)(v1004) + 72));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1030);
        v1031 = (__int64)(*(__int64*)((char*)(v1004) + 80));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        if (v1022 != (__int64)0) {
            v1032 = (__int64)(*(__int64*)((char*)(v1022)));
            v1037 = (__int64)((TESObjectREFR*)(v1022))->s140();
            if (v1037 != (__int64)0) {
                v1046 = (__int64)((__int64)BSConnectPoint_Parents_TagS);
                v1047 = (__int64)(v1037);
                extraData = (__int64)NiObjectNET_GetExtraData((__int64)(v1047), (__int64)(v1046));
                v1061 = (__int64)(extraData);
                if (extraData != (__int64)0) {
                    v1062 = (unsigned int)((int)(*(int*)anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c));
                    t9 = (unsigned char)((unsigned char)(v1062) & (unsigned char)1);
                    if (t9 == (unsigned char)0) {
                        v1063 = (unsigned int)(v1062 | (unsigned int)1);
                        v1064 = (__int64)((__int64)str_WorkshopConnectPoints);
                        *(int*)anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_251b328c = (int)(v1063);
                        v1065 = (__int64)((__int64)anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr);
                        BSFixedString_ctor_char((__int64)(v1065), (__int64)(v1064));
                        v1079 = (__int64)((__int64)atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_251b328c);
                        atexit_atonexit((__int64)(v1079));
                    }
                    v1093 = (__int64)((__int64)&v_lh0);
                    v1094 = (__int64)(v1061 + (__int64)24);
                    v1095 = (__int64)((__int64)&lframe);
                    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1093);
                    v1096 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1096);
                    BSTArray_ForEach_lambda_aad38bcc((__int64)(v1094), (__int64)(v1095));
                }
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    v1111 = (__int64)((__int64)&v_l8);
    v1112 = (__int64)(*(__int64*)((char*)(v1111) + 24));
    v1113 = (__int64)(*(__int64*)((char*)(v1111) + 32));
    v1114 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1110)) == (unsigned char)(v1020));
    v1115 = (unsigned int)(v1114);
    v_w_rsp = (__int64)(v1111);
    return (int)((int)(v1115));
}
}   // namespace ns_Workshop_lambda_9dace970_operator_call

// @f4 0x1401fff20  shared/misc/Workshop.cpp:1419
namespace ns_SplineUtils_AddPowerLink {
class TESObjectREFR;

class TESObjectREFR
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xf8];
	unsigned __int64 spExtraList;
};

void ExtraDataList_AddPowerLink(unsigned __int64);

void SplineUtils_AddPowerLink(TESObjectREFR* arParent)
{
	ExtraDataList_AddPowerLink(arParent->spExtraList);
	arParent->AddChange(0x200);
}
}   // namespace ns_SplineUtils_AddPowerLink

// @f4 0x1401fffc0  shared/misc/Workshop.cpp:1461
namespace ns_SplineUtils_RebuildBendableSpline {
extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRebuildBendableSpline(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void SplineUtils_RebuildBendableSpline(unsigned __int64 arSpline, bool aCreatePhysics, unsigned __int64 apChildNode)
{
	TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, arSpline, (unsigned char)aCreatePhysics, apChildNode);
}
}   // namespace ns_SplineUtils_RebuildBendableSpline

// @f4 0x1401fffe0  shared/misc/Workshop.cpp:1495
namespace ns_SplineUtils_GetLinkTypeForSnapPoint {
// The first accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerInputString;

// The second accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerOutputString;

// The default kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopSnapPointString;

// The classified object.  src: reasoned name
struct ClassifiedObject {
    uint8_t m_pad000[0x10];
    void* m_pField10;   // +0x10
};

// Classifies the object and reports whether it is usable.  src: reasoned name
bool SplineUtils_GetLinkTypeForSnapPoint(ClassifiedObject** arSnapPoint, uint32_t* arLinkType)
{
    void* kind = (*arSnapPoint)->m_pField10;
    uint32_t v;

    if (kind == FixedStrings_strWorkshopPowerInputString)
        v = 1;
    else if (kind == FixedStrings_strWorkshopPowerOutputString)
        v = 2;
    else
        v = 0;

    *arLinkType = v;
    return v != 0 || (*arSnapPoint)->m_pField10 == FixedStrings_strWorkshopSnapPointString;
}
}   // namespace ns_SplineUtils_GetLinkTypeForSnapPoint

// @f4 0x140200030  shared/misc/Workshop.cpp:1509
namespace ns_SplineUtils_SnapPointMatchesLinkType {
// addr: 0x140200030
// src: reasoned

extern void* FixedStrings_strWorkshopSnapPointString;
extern void* FixedStrings_strWorkshopPowerInputString;
extern void* FixedStrings_strWorkshopPowerOutputString;

struct Object
{
    uint8_t unk00[0x10];
    void*   type;
};

bool SplineUtils_SnapPointMatchesLinkType(Object* const* arSnapPoint, unsigned int aLinkType)
{
    void* type = (*arSnapPoint)->type;
    int k = 0;
    if (type == FixedStrings_strWorkshopPowerInputString)
    {
        k = 1;
    }
    else
    {
        k = (type == FixedStrings_strWorkshopPowerOutputString) ? 2 : 0;
    }
    if (k || type == FixedStrings_strWorkshopSnapPointString)
    {
        if (k == aLinkType)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_SplineUtils_SnapPointMatchesLinkType

// @f4 0x140200080  shared/misc/Workshop.cpp:1523
namespace ns_SplineUtils_GetSplineSnapPointLocation {
// src: PC_PDB_2019 0x140200080

struct BSFixedString_200080 { const char* data; };
struct NiTransform_200080 { float rot[12]; float trans[3]; float scale; };

class TESObjectREFR
{
public:
    void** vtbl;
    unsigned char pad[0xc8];
    unsigned int fD0, fD4, fD8;
};

extern BSFixedString_200080 BSConnectPoint_Parents_TagS;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c;
extern BSFixedString_200080 anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
extern unsigned char atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_711f7a2c[];

void TESObjectREFR_GetTransform(TESObjectREFR* obj, NiTransform_200080* out);
void* NiObjectNET_GetExtraData(void* obj, const BSFixedString_200080* name);
void BSFixedString_ctor_char(BSFixedString_200080* str, const char* text);
void atexit_atonexit(void* fn);
void BSTArray_ForEach_lambda_303ce1ae(void* target, void** args);

void SplineUtils_GetSplineSnapPointLocation(TESObjectREFR* obj, unsigned int aLinkType, unsigned int* out)
{
    out[0] = obj->fD0;
    out[1] = obj->fD4;
    out[2] = obj->fD8;

    TESObjectREFR* parent = ((TESObjectREFR* (*)())obj->vtbl[0x8c])();
    if (parent == 0)
        return;

    NiTransform_200080 transf;
    transf.scale = 1.0f;
    TESObjectREFR_GetTransform(obj, &transf);

    void* holder;
    void** args[5];
    args[0] = (void**)&aLinkType;
    args[1] = (void**)&parent;
    args[2] = (void**)obj;
    args[3] = (void**)out;
    args[4] = (void**)&transf;

    (&holder)[0] = 0;
    TESObjectREFR* parent2 = ((TESObjectREFR* (*)(TESObjectREFR*))obj->vtbl[0x8c])(obj);
    if (parent2 == 0)
        return;

    void* extra = NiObjectNET_GetExtraData(parent2, &BSConnectPoint_Parents_TagS);
    if (extra == 0)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c & 1) == 0) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_711f7a2c |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_711f7a2c);
    }

    void** indirect[2];
    indirect[0] = &holder;
    indirect[1] = (void**)args;
    BSTArray_ForEach_lambda_303ce1ae((void*)((unsigned char*)extra + 0x18), (void**)indirect);
}
}   // namespace ns_SplineUtils_GetSplineSnapPointLocation

// @f4 0x1402009a0  shared/misc/Workshop.cpp:1700
namespace ns_SplineUtils_HasSplineBetweenReferences {
struct NiRefObject
{
    virtual void Destroy();
    virtual void ReleaseObject();

    long m_uiRefCount;
};

struct LinkedReferenceList;
struct WorldReference
{
    void* dispatch;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t formState;
    NiRefObject counter;
    unsigned char referenceData[0xd0];
    LinkedReferenceList* linkedReferences;
};

struct ReferencePointer
{
    WorldReference* reference;

    ReferencePointer() : reference(0) {}

    static void Release(WorldReference* object)
    {

        if (object)
        {
            NiRefObject* counter = &object->counter;
            if (!(_InterlockedDecrement(&counter->m_uiRefCount) & 0x3ff))
            {
                counter->ReleaseObject();
            }
        }
    }
};

struct LinkedReferenceQuery
{
    const ReferenceHandle* source;
    const ReferenceHandle* target;
    uint32_t* matches;
    uint32_t* visited;
    bool* found;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, ReferencePointer* resolved);
void ExtraDataList_ForEachPowerLink_lambda_086cbaef(LinkedReferenceList* list, const LinkedReferenceQuery* query);

bool SplineUtils_HasSplineBetweenReferences(const ReferenceHandle& source, const ReferenceHandle& target, uint32_t aCheckLinkType)
{
    uint32_t linkTypeA = 0;
    uint32_t linkTypeB = 0;
    bool found = false;
    ReferenceHandle targetHandle = target;
    ReferenceHandle sourceHandle = source;
    ReferencePointer reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&sourceHandle, &reference);
    WorldReference* object = reference.reference;
    if (object)
    {
        LinkedReferenceList* list = object->linkedReferences;
        LinkedReferenceQuery query = { &sourceHandle, &targetHandle, &linkTypeA, &linkTypeB, &found };
        ExtraDataList_ForEachPowerLink_lambda_086cbaef(list, &query);
    }
    const bool hasMatch = found;
    ReferencePointer::Release(object);
    if (hasMatch && (!aCheckLinkType || linkTypeA == aCheckLinkType))
    {
        return true;
    }
    return false;
}
}   // namespace ns_SplineUtils_HasSplineBetweenReferences

// @f4 0x140200a90  shared/misc/Workshop.cpp:1720
namespace ns_SplineUtils_GetEndPointsForSpline {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void ExtraDataList_ForEachPowerLink_lambda_f072903c(void* self, void* args);

extern "C" void SplineUtils_GetEndPointsForSpline(const TESObjectREFR* arSpline, uint32_t* arhSplineAttachPoint0, unsigned int& arLinkType0, uint32_t* arhSplineAttachPoint1, uint64_t arLinkType1)
{
    uint32_t value = BSUntypedPointerHandle_21_5_hNull;
    uint64_t fn[4];
    fn[0] = reinterpret_cast<uint64_t>(arhSplineAttachPoint0);
    fn[1] = reinterpret_cast<uint64_t>(&arLinkType0);
    *arhSplineAttachPoint1 = value;
    fn[2] = reinterpret_cast<uint64_t>(arhSplineAttachPoint1);
    *arhSplineAttachPoint0 = BSUntypedPointerHandle_21_5_hNull;
    fn[3] = arLinkType1;
    void* target = arSpline->spExtraList.pPtr;
    ExtraDataList_ForEachPowerLink_lambda_f072903c(target, fn);
}
}   // namespace ns_SplineUtils_GetEndPointsForSpline

// @f4 0x140200e50  shared/misc/Workshop.cpp:1800
namespace ns_SplineUtils_ConnectSpline {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
extern uint64_t Workshop_WorkshopItemKeyword_pForm;
void ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
uint64_t ExtraDataList_GetLinkedRef(uint64_t, uint64_t, uint8_t);

void SplineUtils_ConnectSpline(int64_t *arEndpoint0,uint32_t aLinkType0,int64_t *arEndpoint1,uint32_t aLinkType1,
                  int64_t *arSpline)

{
  int64_t *linkedRef;

  ExtraDataList_AddPowerLink((uint64_t)(arEndpoint0[0x20]),(uint64_t)(arSpline),(uint32_t)(aLinkType0));
  (*reinterpret_cast<const StoredCallback1*>((*arEndpoint0 + 0x68)))((uint64_t)(arEndpoint0), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(arEndpoint1[0x20]),(uint64_t)(arSpline),(uint32_t)(aLinkType1));
  (*reinterpret_cast<const StoredCallback2*>((*arEndpoint1 + 0x68)))((uint64_t)(arEndpoint1), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(arSpline[0x20]),(uint64_t)(arEndpoint0),(uint32_t)(aLinkType0));
  (*reinterpret_cast<const StoredCallback3*>((*arSpline + 0x68)))((uint64_t)(arSpline), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(arSpline[0x20]),(uint64_t)(arEndpoint1),(uint32_t)(aLinkType1));
  (*reinterpret_cast<const StoredCallback4*>((*arSpline + 0x68)))((uint64_t)(arSpline), (uint64_t)(0x200));
  linkedRef = (int64_t *)ExtraDataList_GetLinkedRef((uint64_t)(arEndpoint0[0x20]),(uint64_t)(Workshop_WorkshopItemKeyword_pForm),(uint8_t)(1));
  if (linkedRef != (int64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback5*>((*linkedRef + 0x68)))((uint64_t)(linkedRef), (uint64_t)(0x200));
  }
  return;
}
}   // namespace ns_SplineUtils_ConnectSpline

// @f4 0x140200f50  shared/misc/Workshop.cpp:1818
namespace ns_SplineUtils_DisconnectSpline {
struct InventoryOwner;
struct ExtraDataList;
struct InventoryEntry;
struct TESObjectREFR;

void ExtraDataList_ForEachPowerLink_lambda_29e03b88(InventoryOwner* owner, TESObjectREFR* const* reference);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
void BaseExtraList_RemoveExtra_uchar(ExtraDataList* list, uint8_t type);
TESObjectREFR* ExtraDataList_GetLinkedRef(InventoryOwner* owner, InventoryEntry* entry, bool create);
extern InventoryEntry* Workshop_WorkshopItemKeyword_pForm;

struct ExtraDataList
{
    void* head;
    BSExtraData* presence;
    void* allocator;
};


struct InventoryOwner
{
    void* vtable;
    ExtraDataList extraData;
    BSReadWriteLock lock;
};

struct ExtraDataGuard
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct ReferenceChanges
{
    void (*precedingMethods[13])(TESObjectREFR*);
    void (*MarkChanged)(TESObjectREFR*, uint32_t);
};

struct TESObjectREFR
{
    ReferenceChanges* methods;
    uint8_t referenceData[0xf8];
    InventoryOwner* spExtraList;
};

void SplineUtils_DisconnectSpline(TESObjectREFR& reference)
{
    TESObjectREFR* trackedReference = &reference;
    ExtraDataList_ForEachPowerLink_lambda_29e03b88(reference.spExtraList, &trackedReference);

    InventoryOwner* inventory = reference.spExtraList;
    ExtraDataGuard guard;
    guard.Enter(&inventory->lock);
    BaseExtraList_RemoveExtra_uchar(&inventory->extraData, 0xd0);
    guard.Leave();

    reference.methods->MarkChanged(&reference, 0x200);
    TESObjectREFR* related = ExtraDataList_GetLinkedRef(reference.spExtraList, Workshop_WorkshopItemKeyword_pForm, true);
    if (related)
        related->methods->MarkChanged(related, 0x200);
}
}   // namespace ns_SplineUtils_DisconnectSpline

// @f4 0x140201010  shared/misc/Workshop.cpp:1823
namespace ns_Workshop_lambda_29e03b88_operator_call {

class Reference
{
public:
    virtual void Unknown00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetFlags(uint32_t flags);   // 0x68

    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                            // 0x100
};

struct LocalVisitor
{
    void* argument;

    int Workshop_lambda_29e03b88_operator_call(const uint32_t* handle, void* unused);
};

struct ReferencePtr
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, ReferencePtr* reference);
void ExtraDataList_RemovePowerLink(void* parent, void* argument);

// Visitor: for a handle that resolves, runs ExtraDataList_RemovePowerLink on its parent and sets flag 0x200. Always continues.
int LocalVisitor::Workshop_lambda_29e03b88_operator_call(const uint32_t* ahChild, void* unused)
{
    ReferencePtr spchild;
    spchild.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahChild, &spchild);
    Reference* reference = spchild.pointer;
    if (reference)
    {
        ExtraDataList_RemovePowerLink(reference->parent, argument);
        reference->SetFlags(0x200);
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_29e03b88_operator_call

// @f4 0x140201090  shared/misc/Workshop.cpp:1917
namespace ns_PowerUtils_SetInitialState_bool {
extern uint8_t SendPoweredOnC;
extern uint8_t SendPoweredOffC;
// src: reasoned — selects one of two shared notifications for the embedded
// interface.
void DispatchSelectedNotification(void *arRefr, bool aPowered) {
  void *component = static_cast<uint8_t *>(arRefr) + 0x48;
  typedef void (*Dispatch)(void *, const void *);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  if (aPowered) {
    methods[1](component, &SendPoweredOnC);
  } else {
    methods[1](component, &SendPoweredOffC);
  }
}
}   // namespace ns_PowerUtils_SetInitialState_bool

// @f4 0x1402010c0  shared/misc/Workshop.cpp:1930
namespace ns_PowerUtils_SetInitialState_Workshop {
typedef uint64_t (*MemberCallback_35)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_53)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_69)(uint64_t, uint64_t);

extern uint64_t PowerUtils_WorkshopStartPoweredOffObject_pForm;
extern uint64_t PowerUtils_WorkshopStartPoweredOnObject_pForm;
extern unsigned char SendPoweredOffC[];
extern unsigned char SendPoweredOnC[];

void PowerUtils_SetInitialState_Workshop(uint64_t arRefr)
{
    const uint64_t value101 = PowerUtils_WorkshopStartPoweredOffObject_pForm;
    const uint64_t value171 = PowerUtils_WorkshopStartPoweredOnObject_pForm;
    if (!(value101 == 0)) {
        if (!(value171 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arRefr + 0x50);
            const uint64_t callResult531 = (*reinterpret_cast<const MemberCallback_35*>(value371 + 0x8))((arRefr + 0x50), value171, 0);
            if (!(static_cast<uint8_t>(callResult531) == 0)) {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arRefr + 0x48);
                const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback_69*>(value971 + 0x8))(arRefr + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOnC));
            } else {
                const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arRefr + 0x50);
                const uint64_t callResult831 = (*reinterpret_cast<const MemberCallback_53*>(value691 + 0x8))(arRefr + 0x50, value101, 0);
                if (!(static_cast<uint8_t>(callResult831) == 0)) {
                    const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arRefr + 0x48);
                    const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback_69*>(value971 + 0x8))(arRefr + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOffC));
                }
            }
        }
    }
}
}   // namespace ns_PowerUtils_SetInitialState_Workshop

// @f4 0x140201210  shared/misc/Workshop.cpp:1984
namespace ns_PowerUtils_ItemGeneratesPower {
char *BSTSingletonImplicit_ActorValue_QInstance(void *object);

struct TESObjectREFR {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual float ClearDataComponent(void *value);
};

bool PowerUtils_ItemGeneratesPower(void *arRefr) {
  char *global = BSTSingletonImplicit_ActorValue_QInstance(arRefr);
  TESObjectREFR *nested =
      reinterpret_cast<TESObjectREFR *>(static_cast<char *>(arRefr) + 0x58);
  void *value = *reinterpret_cast<void **>(global + 0x340);
  return nested->ClearDataComponent(value) > 0.0f;
}
}   // namespace ns_PowerUtils_ItemGeneratesPower

// @f4 0x140201250  shared/misc/Workshop.cpp:1994
namespace ns_PowerUtils_ItemRadiatesPower {
extern void *BSTSingletonImplicit_ActorValue_QInstance();

// src: reasoned positive-value test for a registry property.
bool HasPositiveRegistryScalar(void *arRefr) {
  void *registry = BSTSingletonImplicit_ActorValue_QInstance();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x348);
  void *component = static_cast<uint8_t *>(arRefr) + 0x58;
  typedef float (*Query)(void *, void *);
  return (*static_cast<Query **>(component))[3](component, property) > 0.0f;
}
}   // namespace ns_PowerUtils_ItemRadiatesPower

// @f4 0x140201290  shared/misc/Workshop.cpp:2050
namespace ns_PowerUtils_IsConnectedToOutput {
struct Object;
struct Object2;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x100];
    void* m100;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct StackObj38
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* ExtraDataList_ForEachPowerLink_lambda_086cbaef(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

bool PowerUtils_IsConnectedToOutput(void* arLogicGate, void* arChild)
{
    unsigned char tmp[4];
    int linkTypeA;
    int linkTypeB;
    unsigned char tmp4[4];
    Object* tmp5;
    unsigned char tmp6;
    StackObj38 tmp7;
    linkTypeA = 0;
    linkTypeB = 0;
    void* result = TESObjectREFR_GetHandle(arChild, tmp);
    void* result2 = TESObjectREFR_GetHandle(arLogicGate, tmp4);
    tmp6 = 0;
    tmp5 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(result2, &tmp5);
    void* value10 = tmp5;
    if (tmp5 != 0)
    {
        void* value4 = tmp5->m100;
        tmp7.m10 = &linkTypeA;
        tmp7.m0 = result2;
        tmp7.m18 = &linkTypeB;
        tmp7.m8 = result;
        tmp7.m20 = &tmp6;
        Object2* value5 = (Object2*)tmp5;
        ExtraDataList_ForEachPowerLink_lambda_086cbaef(value4, &tmp7);
        NiRefObject* sub = (NiRefObject*)&value5->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value10 = value5;
    }
    return (linkTypeA == 2);
}
}   // namespace ns_PowerUtils_IsConnectedToOutput

// @f4 0x140201390  shared/misc/Workshop.cpp:2125
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Workshop_lambda_0befc65d_operator_call(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value2 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface_1e*>(value2)->Invoke();
}

// @f4 0x1402013c0  shared/misc/Workshop.cpp:3688
namespace ns_PowerUtils_EnableSparks {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*) throw();
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void Enable(bool aResetInventory) throw();
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    NiPointer& operator=(T* apObject) {
        T* pold = ptr;
        if (pold != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->refCount);
            ptr = apObject;
            if (pold)
                pold->Release();
        }
        return *this;
    }
};
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw() {
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
            aHandle.value = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
struct TESObjectCELL;
struct TESWorldSpace;
class TESBoundObject;
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
        : location(arLocation), direction(arDirection), object(apObject), interior(apInterior), world(apWorld), reference(0), addPrimitive(0), additionalData(0), instanceFilter(0),
          modExtra(0), maxLevel(0), forcePersist(false), clearStillLoadingFlag(true), initializeScripts(true),
          initiallyDisabled(false) {}
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    BGSPrimitive* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ExtraOwner() : ptr(0) {} ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    INSTANCE_FILTER* instanceFilter;
    BGSObjectInstanceExtra* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};
class TESDataHandler { public: ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&) throw(); };
class TaskQueueInterface { public: void QueueDisableReference(TESObjectREFR* apReference) throw(); };
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern ObjectRefHandle PowerUtils_hSparksRefr;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern TESBoundObject* PowerUtils_PowerSparks_pForm;
extern NiPoint3 NiPoint3_ZERO;

namespace Workshop {
struct ContextData {
    NiPoint3 kPosition;
    NiPoint3 kDirection;
    char pad18[8];
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
};
}
namespace PowerUtils {
void EnableSparks(bool abEnable, const Workshop::ContextData& arContext);
}

// src: PC_PDB_2019 0x1402013c0
void PowerUtils::EnableSparks(bool abEnable, const Workshop::ContextData& arContext)
{
    if (PowerUtils_hSparksRefr.value == BSUntypedPointerHandle_21_5_hNull.value && PowerUtils_PowerSparks_pForm) {
        NEW_REFR_DATA refData(arContext.kPosition, NiPoint3_ZERO, PowerUtils_PowerSparks_pForm, arContext.pInterior, arContext.pWorld);
        PowerUtils_hSparksRefr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
    }
    NiPointer<TESObjectREFR> spsparksRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(PowerUtils_hSparksRefr, spsparksRef);
    if (spsparksRef) {
        if (abEnable)
            spsparksRef->Enable(true);
        else
            TaskQueueInterface_pInstance->QueueDisableReference(spsparksRef);
    }
}
}   // namespace ns_PowerUtils_EnableSparks

// @f4 0x140201570  shared/misc/Workshop.cpp:3717
namespace ns_PowerUtils_SyncSparks {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char PowerUtils_hSparksRefr[];
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* AddUnique_BSPointerHandle_TESObjectREFR(void*, void*);
void* TESObjectREFR_SetAngleOnReferenceZ(void*, float);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

void PowerUtils_SyncSparks(void* arTransl, float afZRot)
{
    void* spsparksRef;
    int tmp2;
    spsparksRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(PowerUtils_hSparksRefr, &spsparksRef);
    void* value10 = spsparksRef;
    if (spsparksRef != 0)
    {
        Object* value2 = (Object*)spsparksRef;
        TESObjectREFR_SetLocationOnReference(spsparksRef, arTransl);
        TESObjectREFR_SetAngleOnReferenceZ(value2, afZRot);
        void* result4 = TESObjectREFR_GetHandle(value2, &tmp2);
        AddUnique_BSPointerHandle_TESObjectREFR(Workshop_UpdatePositionItemsA, result4);
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value10 = value2;
    }
}
}   // namespace ns_PowerUtils_SyncSparks

// @f4 0x140201930  shared/misc/Workshop.cpp:3773
namespace ns_PowerUtils_IsWithinRadiatorRange {
class SubObject {
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float ClearDataComponent(void* arg);
};

struct TESObjectREFR {
    uint8_t unk00[0x58];
    SubObject unk58;
    uint8_t unk60[0x70];
    __m128 unkd0;
};

struct QueryResult {
    uint8_t unk00[0x348];
    void* unk348;
};

QueryResult* BSTSingletonImplicit_ActorValue_QInstance(TESObjectREFR* entity);
float TESObjectREFR_GetModelBoundSize(TESObjectREFR* entity);

bool PowerUtils_IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arCheck)
{
    QueryResult* result = BSTSingletonImplicit_ActorValue_QInstance(&arRadiator);
    float radius = arRadiator.unk58.ClearDataComponent(result->unk348);
    if (radius > 0.0f) {
        __m128 delta = _mm_sub_ps(arRadiator.unkd0, arCheck.unkd0);
        float reach = TESObjectREFR_GetModelBoundSize(&arCheck) + radius;
        float dy = delta.m128_f32[1];
        float dx = delta.m128_f32[0];
        float dz = delta.m128_f32[2];
        float distanceSquared = dx * dx + dy * dy + dz * dz;
        return reach * reach >= distanceSquared ? true : false;
    }
    return false;
}
}   // namespace ns_PowerUtils_IsWithinRadiatorRange

// @f4 0x1402019e0  shared/misc/Workshop.cpp:3877
namespace ns_PowerUtils_UpdatePowerOnItems {
struct Object;

struct Capture1
{
    Object* other;
    void** extra;
};

struct Functor1
{
    Capture1* capture;
};

struct Capture2
{
    Object* self;
    void** extra;
};

struct Functor2
{
    Capture2* capture;
};

void BSTBTreePolicy_IterateNode_lambda_da5f5823(void* list, Functor1* functor);
void BSTBTreePolicy_IterateNode_lambda_7d192be0(void* list, Functor2* functor);

struct Object
{
    char pad[0x10];
    void* list;     // 0x10
    void PowerUtils_UpdatePowerOnItems(Object* other, void* extra);
};

void Object::PowerUtils_UpdatePowerOnItems(Object* arPowerItemAfterSet, void* apActionRef)
{
    {
        Capture1 capture = { arPowerItemAfterSet, &apActionRef };
        Functor1 functor = { &capture };
        if (list)
            BSTBTreePolicy_IterateNode_lambda_da5f5823(list, &functor);
    }
    {
        Capture2 capture = { this, &apActionRef };
        Functor2 functor = { &capture };
        if (arPowerItemAfterSet->list)
            BSTBTreePolicy_IterateNode_lambda_7d192be0(arPowerItemAfterSet->list, &functor);
    }
}
}   // namespace ns_PowerUtils_UpdatePowerOnItems

// @f4 0x140201a60  shared/misc/Workshop.cpp:3925
namespace ns_PowerUtils_MakeConnectionsForRadiator {
struct TESObjectREFR;
struct WorkshopExtraData;

struct PowerRoot {
    TESObjectREFR* entries[6];
    TESObjectREFR* nodes[7];
    uint32_t uiUsedEntries;
};

struct PowerSet {
    char pad0[0x10];
    PowerRoot* pRoot;
};

struct RadiatorCapture {
    TESObjectREFR* radiator;
    WorkshopExtraData* extra;
};

struct IterateFunctor {
    RadiatorCapture* capture;
};

extern "C" {
int BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(TESObjectREFR* node, IterateFunctor* functor);
void PowerUtils_ConnectToRadiator(TESObjectREFR* radiator, TESObjectREFR* item, WorkshopExtraData* extra);
}

// Connects every item in the potentially-powered set to the radiator.
namespace PowerUtils {
void MakeConnectionsForRadiator(TESObjectREFR& arPowerRadiator,
                                const PowerSet* arPotentiallyPoweredSet,
                                WorkshopExtraData* arExtra) // src: PDB 1.10.155
{
    RadiatorCapture capture;
    capture.radiator = &arPowerRadiator;
    capture.extra = arExtra;

    IterateFunctor functor;
    functor.capture = &capture;

    PowerRoot* pRoot = arPotentiallyPoweredSet->pRoot;
    if (pRoot == nullptr)
        return;

    uint32_t uiUsedEntries = pRoot->uiUsedEntries;
    if (uiUsedEntries == 0)
        return;

    TESObjectREFR** pEntries = pRoot->entries;
    TESObjectREFR** pNodes = pRoot->nodes;
    while (true) {
        TESObjectREFR* node = *pNodes;
        if (node != nullptr) {
            if (BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(node, &functor) != 1)
                return;
        }
        PowerUtils_ConnectToRadiator(functor.capture->radiator, *pEntries, functor.capture->extra);
        ++pNodes;
        ++pEntries;
        if (--uiUsedEntries == 0)
            break;
    }

    TESObjectREFR* last = *pNodes;
    if (last != nullptr)
        BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(last, &functor);
}
} // namespace PowerUtils
}   // namespace ns_PowerUtils_MakeConnectionsForRadiator

// @f4 0x140202050  shared/misc/Workshop.cpp:2286
namespace ns_Workshop_lambda_f84b8c60_operator_call {
// One chained slot of the scatter table: a 32-bit key, a value pointer and the
// link to the next slot in the chain.
struct GridTableEntry {
    unsigned int key;            // +0x00
    unsigned int pad;            // +0x04
    void* value;                 // +0x08
    GridTableEntry* next;        // +0x10
};

// The kernel of the scatter table: the bucket count is a power of two, so the
// bucket index is the CRC masked with capacity-1.  src: modding community
struct GridTableKernel {
    unsigned int unk00;          // +0x00
    unsigned int capacity;       // +0x04
    unsigned int freeCount;      // +0x08
    unsigned int goodIndex;      // +0x0c
    void* sentinel;              // +0x10  end-of-chain marker
    unsigned long long unk18;    // +0x18
    GridTableEntry* buckets;     // +0x20

    bool Contains(unsigned int hash, unsigned int key) const
    {
        GridTableEntry* b = buckets;
        if (!b) return false;
        GridTableEntry* e = b + (hash & (capacity - 1));
        if (!e || !e->next) return false;
        do {
            if (e->key == key) return true;
            e = e->next;
        } while (e && e != sentinel);
        return false;
    }
};

// A holder with an eight byte prefix before the scatter table kernel.
struct GridTableHolder {
    void* unk00;                 // +0x00
    GridTableKernel table;       // +0x08
};

// A grid connection node as handed to the visitor.
struct GridConnectionNode {
    unsigned int id;             // +0x00
    unsigned int pad;            // +0x04
    void* gridSet;               // +0x08
};

struct GridVisitor {
    GridTableHolder* holder;     // +0x00
};

// The three shared functions, addressed by their bound placeholders.
void BSCRC32_GenerateCRC_2(unsigned int& crc, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(GridTableKernel* kernel, GridTableEntry* slot, unsigned int hash,
                   const unsigned int& key, void* const& value, unsigned int& previous);
void BSTScatterTableBase_Rehash_BSTSet(GridTableKernel* kernel);

// src: PC_PDB_2019 0x140202050
int Workshop_lambda_f84b8c60_operator_call(GridVisitor* self, GridConnectionNode* arNode)
{
    unsigned int id = arNode->id;
    GridTableHolder* holder = self->holder;

    unsigned int crc;
    BSCRC32_GenerateCRC_2(crc, id, 0);

    if (holder->table.Contains(crc, id))
        return BSContainer::Continue;

    void* value = arNode->gridSet;
    const unsigned int key = arNode->id;
    GridTableKernel* kernel = &self->holder->table;

    unsigned int hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    id = hash;

    GridTableEntry* freeSlot = kernel->buckets;

    if (!BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(kernel, freeSlot, id, key, value, crc)) {
        do {
            BSTScatterTableBase_Rehash_BSTSet(kernel);
            freeSlot = kernel->buckets;
        } while (!BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(kernel, freeSlot, id, key, value, crc));
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_f84b8c60_operator_call

// @f4 0x1402021c0  shared/misc/Workshop.cpp:2436
namespace ns_Workshop_lambda_e509066e_operator_call {
// src: reasoned
struct Item
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

void AddUnique_unsigned_int_BSTArrayHeapAllocator(void* list, const uint32_t* id);

// src: reasoned
struct Target
{
    bool PowerUtils_PowerGrid_ContainsNode(Item* item);

    uint8_t unk00[0x50];
    uint8_t list[0x10]; // 0x50
};

// src: reasoned
struct Visitor
{
    int32_t Workshop_lambda_e509066e_operator_call(Item* item);

    Target* target; // 0x00
};

// Adds the item's id to the target's list when the target accepts it. Always continues.
int32_t Visitor::Workshop_lambda_e509066e_operator_call(Item* item)
{
    if (item && target->PowerUtils_PowerGrid_ContainsNode(item))
    {
        uint32_t id = item->id;
        AddUnique_unsigned_int_BSTArrayHeapAllocator(target->list, &id);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e509066e_operator_call

// @f4 0x1402022e0  shared/misc/Workshop.cpp:2514
namespace ns_Workshop_lambda_b5d9fab4_operator_call {
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Holder
{
    ScrapArray* array;
};

int Workshop_lambda_b5d9fab4_operator_call(Holder* holder, void** arGridConnection)
{
    ScrapArray* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (array->data + index) void*(*arGridConnection);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_b5d9fab4_operator_call

// @f4 0x1402024d0  shared/misc/Workshop.cpp:2597
namespace ns_Workshop_lambda_26acf42a_operator_call {
struct FormProcessingContext {
  TESForm **cachedForm;
  bool *cachedResult;
  void *target;
};
extern bool PowerUtils_ItemInterruptsPower(TESForm *form);
extern bool Workshop_lambda_58352a7c_operator_call(void *target, TESForm *form);
// src: reasoned — reuses the cached processing decision for the same form
// identifier.
bool ProcessUncachedForm(FormProcessingContext *context, TESForm *arItem) {
  TESForm *cached = *context->cachedForm;
  bool processed;
  if (cached && cached->iFormID == arItem->iFormID)
    processed = *context->cachedResult;
  else
    processed = PowerUtils_ItemInterruptsPower(arItem);
  if (!processed)
    return Workshop_lambda_58352a7c_operator_call(context->target, arItem);
  return processed;
}
}   // namespace ns_Workshop_lambda_26acf42a_operator_call

// @f4 0x1402029c0  shared/misc/Workshop.cpp:2956
namespace ns_Workshop_lambda_5067e6c8_operator_call {
struct BSScrapArrayRefr;
struct BSTScrapSetRefr;

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
// src: PDB 1.10.155 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
// src: PDB 1.10.155 PowerUtils::ItemIsPowerReceiver
bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* apRefr);
// src: PDB 1.10.155 PowerUtils::IsConnectedToOutput
bool PowerUtils_IsConnectedToOutput(TESObjectREFR* apSource, TESObjectREFR* apTarget);
// src: PDB 1.10.155 AddUnique<TESObjectREFR *, BSScrapArrayAllocator>
void AddUnique_TESObjectREFR_BSScrapArrayAllocator(BSScrapArrayRefr* pArray, TESObjectREFR** ppItem);


// src: PDB 1.10.155 the B-tree of BSTScrapSet<TESObjectREFR *>
struct BSTScrapSetRefr
{
    struct Node
    {
        TESObjectREFR* pEntries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    void* pArena;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

namespace PowerUtils
{
// src: PDB 1.10.155
struct GridConnection
{
    unsigned int uiConnection;
    unsigned int uiConnector;
};
}

// src: PDB 1.10.155 the lambda inside PowerUtils::PowerGrid::GatherPowered
struct lambda_5067e6c8fd51c7001eb0ce0bf29ff504
{
    __int64 operator()(const PowerUtils::GridConnection* apConnection);

    TESObjectREFR** prefr;
    BSTScrapSetRefr* processedNodeSet;
    BSScrapArrayRefr* nodeQueue;
};

// src: PC_PDB_2019 0x1402029c0
__int64 lambda_5067e6c8fd51c7001eb0ce0bf29ff504::operator()(const PowerUtils::GridConnection* apConnection)
{
    TESObjectREFR* pForm = (TESObjectREFR*)TESForm_GetFormByNumericID(apConnection->uiConnection);
    TESObjectREFR* pconnection = pForm;

    if (pconnection)
    {
        TESObjectREFR* prefr = *this->prefr;
        int iRefPower;
        if (prefr != nullptr)
        {
            ActorValue* pRefActorValues = BSTSingletonImplicit_ActorValue_QInstance();
            iRefPower = (int)prefr->GetActorValue(*pRefActorValues->pLOGIC_OPERATION);
        }
        else
        {
            iRefPower = 0;
        }

        bool bRefHasPower = iRefPower != 0;

        ActorValue* pActorValues = BSTSingletonImplicit_ActorValue_QInstance();
        int iPower = (int)pForm->GetActorValue(*pActorValues->pLOGIC_OPERATION);
        bool bHasPower = iPower != 0;

        bool bConnected;
        if (bRefHasPower)
            bConnected = PowerUtils_IsConnectedToOutput(*this->prefr, pForm);
        else if (bHasPower)
            bConnected = !PowerUtils_IsConnectedToOutput(pForm, *this->prefr);
        else
            bConnected = false;

        BSTScrapSetRefr::Node* pNode = this->processedNodeSet->pRoot;
        while (pNode != nullptr)
        {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLower = 0;
            unsigned int uiUpper = uiUsed;
            while (uiLower < uiUpper)
            {
                unsigned int uiMiddle = (uiLower + uiUpper) >> 1;
                if (pForm <= pNode->pEntries[uiMiddle])
                    uiUpper = uiMiddle;
                else
                    uiLower = uiMiddle + 1;
            }
            if (uiUpper < uiUsed && pNode->pEntries[uiUpper] == pForm)
                return 1;
            pNode = pNode->pNodes[uiUpper];
        }

        if ((bRefHasPower || bHasPower) && !bConnected)
            return 1;

        if (PowerUtils_ItemIsPowerReceiver(*this->prefr))
            return 1;

        AddUnique_TESObjectREFR_BSScrapArrayAllocator(this->nodeQueue, &pconnection);

        return 1;
    }
    return 1;
}
}   // namespace ns_Workshop_lambda_5067e6c8_operator_call

// @f4 0x140202d30  shared/misc/Workshop.cpp:3119
namespace ns_Workshop_lambda_1e2e2f32_operator_call {
// src: PC_PDB_2019 0x140202d30 (Shared/misc/Workshop.cpp)
// <lambda>::operator(): looks up the reference with the given form ID; if it is within radiator range of the
// captured reference and its form ID is in the captured ID list, it becomes the result. Keeps going until a
// result is found.

// src: PC_PDB_2019 (TESForm, the fields used here)
class TESFileArray;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;          // 00
    TESFileArray* pSourceFiles;     // 08
    uint32_t iFormFlags;    // 10
    uint32_t iFormID;       // 14
};

class TESObjectREFR : public TESForm
{
};

namespace PowerUtils
{
    bool IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arTarget);
}

// src: PC_PDB_2019 (BSTArray<uint32_t>, the parts used here)
struct RefIDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* GetData() const { return (uint32_t*)data; }
    uint32_t GetSize() const { return size; }

    uint32_t Find(uint32_t auiID) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (GetData()[i] == auiID)
                uiIndex = i;
        }
        return uiIndex;
    }

};

// src: PC_PDB_2019 (the captured object: a list of reference form IDs at +0x50)
struct WorkshopRefIDList
{
    TESForm* pOwner;          // 00
    char cHeader[0x48];       // 08
    RefIDArray IDs;           // 50
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (the lambda's captures)
struct RadiatorTargetCaptures
{
    TESObjectREFR* pRadiator;        // 00 (captured by reference)
    WorkshopRefIDList* pIDList;      // 08 (captured by reference)
    TESObjectREFR** ppResult;        // 10 (captured by reference)
};

// src: PC_PDB_2019 0x140202d30
ForEachResult Workshop_lambda_1e2e2f32_operator_call(const RadiatorTargetCaptures* apCaptures, const uint32_t& arNode)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arNode));
    if (pRef && PowerUtils::IsWithinRadiatorRange(*pRef, *apCaptures->pRadiator))
    {
        uint32_t uiID = pRef->iFormID;
        const WorkshopRefIDList& rList = *apCaptures->pIDList;
        bool bInList = rList.IDs.GetSize() ? rList.IDs.Find(uiID) < (uint32_t)-1 : false;
        if (bInList)
            *apCaptures->ppResult = pRef;
    }
    return *apCaptures->ppResult == 0 ? kContinue : kStop;
}
}   // namespace ns_Workshop_lambda_1e2e2f32_operator_call

// @f4 0x140202de0  shared/misc/Workshop.cpp:3144
namespace ns_Workshop_lambda_6c7925db_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

bool Workshop_lambda_6c7925db_operator_call(uint64_t self, uint64_t arGridConnection)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arGridConnection);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value3) = callResult1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    return value6 == static_cast<uint64_t>(0);
}
}   // namespace ns_Workshop_lambda_6c7925db_operator_call

// @f4 0x140202e30  shared/misc/Workshop.cpp:3176
namespace ns_Workshop_lambda_054c0f92_operator_call {
class ActorValueInfo;

struct ActorValueBlock64
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

class ActorValue
{
public:
    ActorValueBlock64 b000, b040, b080, b0C0;
    ActorValueBlock64 b100, b140, b180, b1C0;
    ActorValueBlock64 b200, b240, b280, b2C0;
    ActorValueBlock64 b300;
    ActorValueInfo* pPowerGenerated;
};


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arAV);
    virtual float GetPermanentActorValue(const ActorValueInfo& arAV);
    virtual float GetBaseActorValue(const ActorValueInfo& arAV);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class TESObjectREFR : public TESForm, public ActorValueOwner
{
public:
};

namespace PowerUtils
{
    bool ItemInterruptsPower(TESObjectREFR& arRef);
}

struct PowerNode
{
    uint32_t uiFormID;
};

struct PowerAccumLambda
{
    TESForm* pSourceForm;
    float* pfTotalPower;
};

// Accumulates base generated power from connected workshop references that do not interrupt power.
// src: PC_PDB_2019 0x140202e30
int Workshop_lambda_054c0f92_operator_call(PowerAccumLambda* apThis, const PowerNode& arNode)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arNode.uiFormID));
    if (pRef)
    {
        if (pRef->iFormID != apThis->pSourceForm->iFormID)
        {
            ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
            if (!(pRef->GetBaseActorValue(*pPowerAV) > 0.0f))
                return BSContainer::Continue;
            if (PowerUtils::ItemInterruptsPower(*pRef))
                return BSContainer::Continue;
        }
        ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
        *apThis->pfTotalPower += pRef->GetBaseActorValue(*pPowerAV);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_054c0f92_operator_call

// @f4 0x140202ec0  shared/misc/Workshop.cpp:3193
namespace ns_Workshop_lambda_e0e04721_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float real_bf800000;

extern "C" int32_t Workshop_lambda_e0e04721_operator_call(void* self, uint32_t* arNode)
{
    void* obj = TESForm_GetFormByNumericID(*arNode);
    if (obj != nullptr) {
        void* mgr = BSTSingletonImplicit_ActorValue_QInstance();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = BSTSingletonImplicit_ActorValue_QInstance();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                real_bf800000);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e0e04721_operator_call

// @f4 0x140202f30  shared/misc/Workshop.cpp:3193
namespace ns_Workshop_lambda_e0e04721_helper_func_cdecl {
// src: RTTI (class name)
class ActorValueOwner
{
public:
    virtual void Unknown00();
    virtual float GetValue(void* actorValue);                 // 0x08
    virtual void GetPermanentActorValue();
    virtual void GetBaseActorValue();
    virtual void SetBaseActorValue();
    virtual void ModBaseActorValue();
    virtual void ModActorValue();
    virtual void GetModifier();
    virtual void RestoreActorValue();
    virtual void ModValue(void* actorValue, float value);     // 0x48
};

struct Actor
{
    char pad00[0x58];
    ActorValueOwner owner;      // 0x58
};

struct ActorValues
{
    char pad00[0x408];
    void* first;                // 0x408
    void* second;               // 0x410
};

extern float real_bf800000;

Actor* TESForm_GetFormByNumericID(uint32_t handle);
ActorValues* BSTSingletonImplicit_ActorValue_QInstance();

int Workshop_lambda_e0e04721_helper_func_cdecl(uint32_t* arNode)
{
    Actor* actor = TESForm_GetFormByNumericID(*arNode);
    if (actor)
    {
        void* first = BSTSingletonImplicit_ActorValue_QInstance()->first;
        if ((int)actor->owner.GetValue(first) != 0)
        {
            void* second = BSTSingletonImplicit_ActorValue_QInstance()->second;
            actor->owner.ModValue(second, real_bf800000);
        }
    }
    return true;
}
}   // namespace ns_Workshop_lambda_e0e04721_helper_func_cdecl

// @f4 0x140202fc0  shared/misc/Workshop.cpp:3211
namespace ns_Workshop_lambda_8ecb0e8b_operator_call {
struct SettingKey;

struct SettingCatalog
{
    enum Index
    {
        PrimaryValue = 0x68,
        SecondaryValue = 0x6a
    };

    SettingKey* keys[0x6b];
};

struct SettingReader
{
    virtual ~SettingReader();
    virtual bool HasSetting(const SettingKey* key) const;
    virtual void ClearSetting(const SettingKey* key);
    virtual float ReadSetting(const SettingKey* key) const;
};

struct TESObjectREFR
{
    std::aligned_storage<0x58, 8>::type providerState;
    SettingReader reader;
};

struct Totals
{
    std::aligned_storage<0x68, 8>::type aggregateState;
    float primaryTotal;
    float secondaryTotal;
};

struct TotalsVisitor
{
    Totals* totals;
    uint32_t Workshop_lambda_8ecb0e8b_operator_call(const uint32_t& providerId);
};

TESObjectREFR* TESForm_GetFormByNumericID(uint32_t providerId);
bool PowerUtils_ItemInterruptsPower(TESObjectREFR* provider);
SettingCatalog* BSTSingletonImplicit_ActorValue_QInstance();
bool PowerUtils_ItemCanBePowered(TESObjectREFR* provider);

uint32_t TotalsVisitor::Workshop_lambda_8ecb0e8b_operator_call(const uint32_t& arNode)
{
    TESObjectREFR* provider = TESForm_GetFormByNumericID(arNode);
    if (provider && !PowerUtils_ItemInterruptsPower(provider))
    {
        const SettingKey* primary = BSTSingletonImplicit_ActorValue_QInstance()->keys[SettingCatalog::PrimaryValue];
        totals->primaryTotal += provider->reader.ReadSetting(primary);

        if (PowerUtils_ItemCanBePowered(provider))
        {
            const SettingKey* secondary = BSTSingletonImplicit_ActorValue_QInstance()->keys[SettingCatalog::SecondaryValue];
            totals->secondaryTotal += provider->reader.ReadSetting(secondary);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_8ecb0e8b_operator_call

// @f4 0x140203090  shared/misc/Workshop.cpp:3231
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t Workshop_lambda_582241a6_operator_call(uint64_t self, uint64_t auiFormID, uint64_t apConnectionSet)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value1 = static_cast<uint32_t>(auiFormID);
    localState1.value2 = apConnectionSet;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value4 != 0)) {
        std::_Xbad_function_call();
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_28*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x1402030e0  shared/misc/Workshop.cpp:3246
namespace ns_Workshop_lambda_a3113fde_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode;
}

struct GridConnectionCallback;

struct GridConnectionCallbackVTable {
    GridConnectionCallback* (*copy)(const GridConnectionCallback*, void*);
    GridConnectionCallback* (*move)(GridConnectionCallback*, void*);
    BSContainer::ForEachResult (*invoke)(GridConnectionCallback*, const PowerUtils::GridConnection&);
    const std::type_info& (*targetType)(const GridConnectionCallback*);
    void (*destroy)(GridConnectionCallback*, bool);
};

struct GridConnectionCapture {
    PowerUtils::GridAdjacencyMapNode& node;
    void* context;

    GridConnectionCapture(PowerUtils::GridAdjacencyMapNode& node, void* context) : node(node), context(context) {}
};

struct GridConnectionCallback {
    const GridConnectionCallbackVTable* operations;
    GridConnectionCapture capture;

    GridConnectionCallback(const GridConnectionCallbackVTable& table, const GridConnectionCapture& capture)
        : operations(&table), capture(capture.node, capture.context)
    {
    }
};

struct GridCallbackStorage {
    std::aligned_storage<sizeof(GridConnectionCallback), __alignof(GridConnectionCallback)>::type buffer;
    GridConnectionCallback* callback;
};

struct GridSetConstVisitor {
    const GridCallbackStorage& callback;
};

struct GridSetShimFunctor {
    const GridSetConstVisitor& visitor;
};

class GridScatterTable {
public:
    void ForEachImpl(const GridSetShimFunctor& visitor) const;
};

namespace PowerUtils {
struct GridConnections {
    uintptr_t header;
    GridScatterTable table;
};

struct GridAdjacencyMapNode {
    uintptr_t key;
    GridConnections* connections;
};
}

extern char MemoryManager_Instance_cbuffer; // src: PC_PDB_2019 cbuffer
extern unsigned MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019 uiinitFence
extern const GridConnectionCallbackVTable std_Func_impl_vftable_lambda_0fbe6c20;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

struct GridAdjacencyVisitor {
    void* context;

    BSContainer::ForEachResult Workshop_lambda_a3113fde_operator_call(PowerUtils::GridAdjacencyMapNode& arNode) const;
};

// src: PC_PDB_2019 0x1402030e0
BSContainer::ForEachResult GridAdjacencyVisitor::Workshop_lambda_a3113fde_operator_call(PowerUtils::GridAdjacencyMapNode& arNode) const
{
    GridConnectionCapture capture(arNode, context);
    void* memory = MemoryManager::GetSingleton().Allocate(32, 0, false);
    if (!memory)
        std::_Xbad_alloc();

    GridConnectionCallback* callback =
        new (memory) GridConnectionCallback(std_Func_impl_vftable_lambda_0fbe6c20, capture);
    GridCallbackStorage storage;
    PowerUtils::GridConnections* connections = arNode.connections;
    storage.callback = callback;
    if (connections) {
        GridSetConstVisitor visitor = {storage};
        GridSetShimFunctor shim = {visitor};
        connections->table.ForEachImpl(shim);
    }

    if (storage.callback)
        storage.callback->operations->destroy(storage.callback, storage.callback != static_cast<void*>(&storage.buffer));

    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_a3113fde_operator_call

// @f4 0x1402031f0  shared/misc/Workshop.cpp:3636
namespace ns_Workshop_lambda_a291ff69_operator_call {
struct Form;
struct Target;
struct Source;

Form* TESForm_GetFormByNumericID(uint32_t formID);
bool PowerUtils_PowerGrid_CollectNodesExcludingEdge(Target* target, Form* form, Source* source, Form* previous, Form* current, bool flag);

// Visitor state: compares each looked-up form against the current one and records the result.
struct FormVisitor
{
    Form** first;     // 0x00
    Form** second;    // 0x08
    Form** current;   // 0x10
    bool* result;     // 0x18
    Target* target;   // 0x20
    Source* source;   // 0x28
    bool* flag;       // 0x30

    bool Workshop_lambda_a291ff69_operator_call(const uint32_t* formID);
};

// Looks up the form and evaluates it unless nothing changed; keeps visiting while the result is false.
bool FormVisitor::Workshop_lambda_a291ff69_operator_call(const uint32_t* arGridConnection)
{
    Form* form = TESForm_GetFormByNumericID(*arGridConnection);
    if (*first != *second || form != *current)
        *result = PowerUtils_PowerGrid_CollectNodesExcludingEdge(target, form, source, *second, *current, *flag);
    return !*result;
}
}   // namespace ns_Workshop_lambda_a291ff69_operator_call

// @f4 0x140203280  shared/misc/Workshop.cpp:3662
namespace ns_Workshop_lambda_191f9eff_operator_call {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_929d9fe2[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void BSTScatterTableBase_ForEachImpl_lambda_0befc65d(void*, void*);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

enum ForEachResult { Stop = 0, Continue = 1, SkipChildren = 2 };

struct GridAdjacencyMapNode
{
    uint32_t uiFormID;
    uint8_t pad4[0x4];
    void* pConnectionSet;
};

struct FuncVt
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    uint8_t* pFlag;
    void* state;
    void* arNode;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct GridSetShimFunctor
{
    FuncClass** ppfn;
};

struct CheckConsistencyLambda
{
    uint8_t* m0;
    uint64_t m8;

    ForEachResult Workshop_lambda_191f9eff_operator_call(GridAdjacencyMapNode& arNode) const;
};

ForEachResult CheckConsistencyLambda::Workshop_lambda_191f9eff_operator_call(GridAdjacencyMapNode& arNode) const
{
    Capture capture;
    capture.pFlag = m0;
    capture.state = (uint8_t*)this + 8;
    capture.arNode = &arNode;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
        std::_Xbad_alloc();

    ((void**)impl)[0] = (void*)&std_Func_impl_vftable_lambda_929d9fe2;
    (&impl->capture.pFlag)[0] = capture.pFlag;
    (&impl->capture.state)[0] = capture.state;
    (&impl->capture.arNode)[0] = capture.arNode;

    FuncClass fn;
    void* connectionSet = arNode.pConnectionSet;
    fn.impl = (FuncVt*)impl;
    if (connectionSet != nullptr)
    {
        FuncClass* pfn = &fn;
        GridSetShimFunctor shim;
        shim.ppfn = &pfn;
        BSTScatterTableBase_ForEachImpl_lambda_0befc65d((uint8_t*)connectionSet + 8, &shim);
    }

    if (fn.impl != nullptr)
        fn.impl->destroy(fn.impl != (void*)&fn);

    return *m0 ? Continue : Stop;
}
}   // namespace ns_Workshop_lambda_191f9eff_operator_call

// @f4 0x140203380  shared/misc/Workshop.cpp:2226
namespace ns_Workshop_lambda_99b9e662_operator_call {
// src: PC_PDB_2019 0x140203380 (parameter type arGridConnection)
struct arGridConnection {
    uint32_t first;   // src: reasoned
    uint32_t second;  // src: reasoned
};

// src: reasoned
struct ConnectionGraph;

void PowerUtils_PowerGrid_AddEdgeToNode(ConnectionGraph* graph, uint32_t from, uint32_t to, uint32_t data);

// Captures of the Workshop.cpp lambda (by reference). src: reasoned
struct Lambda {
    uint32_t* node;                          // src: reasoned
    ConnectionGraph** graph;       // src: reasoned

    uint32_t Workshop_lambda_99b9e662_operator_call(const arGridConnection& connection) const;
};

// src: PC_PDB_2019 0x140203380 (<lambda>::operator())
uint32_t Lambda::Workshop_lambda_99b9e662_operator_call(const arGridConnection& connection) const {
    uint32_t self = *node;
    uint32_t other = connection.first;
    uint32_t data = connection.second;
    ConnectionGraph* target = *graph;
    if (self != other) {
        PowerUtils_PowerGrid_AddEdgeToNode(target, self, other, data);
        PowerUtils_PowerGrid_AddEdgeToNode(target, other, self, data);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_99b9e662_operator_call

// @f4 0x1402034a0  shared/misc/Workshop.cpp:2643
namespace ns_Workshop_lambda_8ba356db_operator_call {
struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xd4];
    void* extraData;
};

struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Handle
{
    int value;
};

class GridSaveArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct LinkVisitor
{
    Handle* firstEndpoint;
    volatile int* firstType;
    Handle* secondEndpoint;
    volatile int* secondType;
};

struct Scratch
{
    volatile int linkType1;
    volatile int linkType2;
    Handle currentHandle;
    Object* spconnector;
    Object* spinputItem;
    Object* __restrict itemArgument;
    LinkVisitor visitor;
};

struct VisitPowerLink
{
    Object** input;
    GridSaveArray** output;

    int Workshop_lambda_8ba356db_operator_call(void* connector, int linkType) const;
};

extern float real_bf800000;
extern int BSUntypedPointerHandle_21_5_hNull;

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* BSTArray_Add_BSTTuple3(void*, void*, float, int);
void* ExtraDataList_ForEachPowerLink_lambda_f072903c(void*, void*);
unsigned char TESObjectREFR_IsSpline(void*) throw();
Handle* TESObjectREFR_GetHandle(void*, void*);

int VisitPowerLink::Workshop_lambda_8ba356db_operator_call(void* ahChild, int aLinkType) const
{
    Scratch scratch;
    Handle hendpoint2;
    Handle hendpoint1;

    if (aLinkType == 1)
    {
        scratch.spconnector = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahChild, &scratch.spconnector);
        Object* object = scratch.spconnector;
        if (object != 0)
        {
            unsigned char spline = TESObjectREFR_IsSpline(object);
            Object* releaseConnector = object;
            if (spline != 0)
            {
                int emptyHandle = BSUntypedPointerHandle_21_5_hNull;
                scratch.linkType1 = 0;
                scratch.linkType2 = 0;
                hendpoint2.value = emptyHandle;
                hendpoint1.value = emptyHandle;
                void* extraData = object->extraData;
                scratch.visitor.firstEndpoint = &hendpoint1;
                scratch.visitor.firstType = &scratch.linkType1;
                scratch.visitor.secondEndpoint = &hendpoint2;
                scratch.visitor.secondType = &scratch.linkType2;
                ExtraDataList_ForEachPowerLink_lambda_f072903c(extraData, &scratch.visitor);

                Handle* current = TESObjectREFR_GetHandle(*input, &scratch.currentHandle);
                Handle* first = &hendpoint1;
                Handle* second = &hendpoint2;
                int value = current->value;
                Handle* endpoint = hendpoint1.value == value ? second : first;
                (&scratch.spinputItem)[0] = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(endpoint, &scratch.spinputItem);

                Object* original = object;
                if (scratch.spinputItem != 0)
                {
                    _InterlockedIncrement(&scratch.spinputItem->refs);
                    GridSaveArray** __restrict array = (&output)[0];
                    Object* item = scratch.spinputItem;
                    float weight = real_bf800000;
                    GridSaveArray* saveArray = *array;
                    (&scratch.itemArgument)[0] = item;
                    BSTArray_Add_BSTTuple3(saveArray, (void*)&scratch.itemArgument, weight, 0);

                    NiRefObject* ref = (NiRefObject*)&item->handleRef;
                    long remaining = _InterlockedDecrement(&ref->m_uiRefCount);
                    if ((remaining & 0x3ff) == 0)
                        ref->DeleteThis();

                    original = scratch.spconnector;
                }
                releaseConnector = original;
            }

            NiRefObject* ref = (NiRefObject*)&releaseConnector->handleRef;
            long remaining = _InterlockedDecrement(&ref->m_uiRefCount);
            if ((remaining & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_8ba356db_operator_call

// @f4 0x140203630  shared/misc/Workshop.cpp:3248
namespace ns_Workshop_lambda_0fbe6c20_operator_call {
// addr: 0x140203630
// src: PC_PDB_2019 0x140203630
// src: public symbol name, PC_PDB_2019 0x140203630

namespace PowerUtils {

struct GridSaveLoadData {
    unsigned int first;
    unsigned int second;
    unsigned int third;
};

struct GridConnection {
    unsigned int first;
    unsigned int second;
};

} // namespace PowerUtils

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}


template <class T, class Alloc, int N>
class BSTObjectArena {
public:
    struct Page {
        T entries[N];
        Page* next;
    };

    struct iterator {
        T* item;
        Page* page;

        iterator(T* i, Page* p) : item(i), page(p) {}
        iterator(const iterator& rhs) : item(rhs.item), page(rhs.page) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& rhs) const { return item != rhs.item; }
        iterator& operator++()
        {
            ++item;
            if (item >= page->entries + N) {
                page = page->next;
                if (page) {
                    item = page->entries;
                }
            }
            return *this;
        }
    };

    iterator begin()
    {
        return head == tail ? end() : iterator(firstPage ? head : 0, firstPage);
    }

    iterator end()
    {
        return iterator(Normalize(tail), 0);
    }

    T* Normalize(T* p)
    {
        if (lastPage && p >= lastPage->entries + N) {
            Page* n = lastPage->next;
            if (n) {
                p = n->entries;
            }
        }
        return p;
    }

    void* allocator;
    Page* firstPage;
    void* unk10;
    Page* lastPage;
    void* unk20;
    T* tail;
    T* head;
};

typedef BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32> GridSaveLoadArena;

// reserve a slot in the arena
void* BSTObjectArena_Reserve_PowerUtils(GridSaveLoadArena* arena);

struct GridConnectionLambda {
    unsigned int* id;
    GridSaveLoadArena* arena;

    BSContainer::ForEachResult Workshop_lambda_0fbe6c20_operator_call(const PowerUtils::GridConnection& conn) const;
};

BSContainer::ForEachResult GridConnectionLambda::Workshop_lambda_0fbe6c20_operator_call(const PowerUtils::GridConnection& arGridConnection) const
{
    unsigned int key = *id;
    unsigned int other = arGridConnection.first;
    unsigned int extra = arGridConnection.second;
    GridSaveLoadArena& arena = *this->arena;
    int index = 0;
    const GridSaveLoadArena::iterator& first = arena.begin();
    for (GridSaveLoadArena::iterator it = first, e = arena.end(); it != e; ++it) {
        PowerUtils::GridSaveLoadData& d = *it;
        if ((d.first == key && d.second == other) || (d.first == other && d.second == key)) {
            goto found;
        }
        ++index;
    }
    index = -1;
found:
    if (index == -1) {
        PowerUtils::GridSaveLoadData* added = static_cast<PowerUtils::GridSaveLoadData*>(BSTObjectArena_Reserve_PowerUtils(&arena));
        if (added) {
            added->first = key;
            added->second = other;
            added->third = extra;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_0fbe6c20_operator_call

// @f4 0x140203760  shared/misc/Workshop.cpp:3665
namespace ns_Workshop_lambda_929d9fe2_operator_call {
// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    uint32_t uiConnection;   // +0x00 - the powered object
    uint32_t uiConnector;    // +0x04 - how the object is connected
};

// BSTScatterTableEntry<GridConnection, GridConnection, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct GridConnectionEntry {
    uint32_t uiConnection;              // +0x00
    uint32_t uiConnector;               // +0x04
    GridConnectionEntry* pNext;         // +0x08
};

// BSTScatterTableEntry<unsigned int, BSTSet<GridConnection> *, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct GridConnectionMapEntry;

// BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct GridConnectionSet {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionEntry* pTerminator;   // +0x18
    uint8_t pad20[8];
    GridConnectionEntry* pTable;        // +0x28
};

struct GridConnectionMapEntry {
    uint32_t Key;                       // +0x00
    uint32_t pad04;
    GridConnectionSet* Value;           // +0x08
    GridConnectionMapEntry* pNext;      // +0x10
};

// BSTHashMap<unsigned int, BSTSet<GridConnection> *, BSTDefaultScatterTable>  // src: PDB 1.10.155
struct GridAdjacencyMap {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionMapEntry* pTerminator;// +0x18
    uint8_t pad20[8];
    GridConnectionMapEntry* pTable;     // +0x28
};

// PowerUtils::PowerGrid, of which only the adjacency map is read here.  // src: PDB 1.10.155
struct PowerGrid {
    GridAdjacencyMap AdjacencyMap;      // +0x00
};

// Return type of the container functor this lambda is: BSContainer::ForEachResult,
// a four-byte enum.  // src: PDB 1.10.155
typedef unsigned int ForEachResult;

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_2(uint32_t* apCRC, uint32_t auiValue, uint32_t auiInitialCRC);
unsigned int* BSCRC32_GenerateCRC_uint64(uint32_t* apCRC, unsigned __int64 auiValue, uint32_t auiInitialCRC);

// Chain walk of the adjacency map: the set connected to one powered object.
struct GridAdjacencyMapLookup {
    static bool Find(GridAdjacencyMap* apMap, uint32_t auiHash, const uint32_t& aruiKey,
                     GridConnectionMapEntry*& apOut)
    {
        GridConnectionMapEntry* result = 0;
        GridConnectionMapEntry* entries = apMap->pTable;
        if (entries) {
            GridConnectionMapEntry* entry = &entries[auiHash & (apMap->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == aruiKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != apMap->pTerminator);
            }
        }
        apOut = result;
        return result != 0;
    }
};

// Chain walk of one adjacency set: is this connection listed for the object?
struct GridConnectionSetLookup {
    static unsigned int Contains(GridConnectionSet* apSet, uint32_t auiHash, const GridConnection& arConnection)
    {
        GridConnectionEntry* entries = apSet->pTable;
        if (entries) {
            GridConnectionEntry* entry = &entries[auiHash & (apSet->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->uiConnection == arConnection.uiConnection
                        && entry->uiConnector == arConnection.uiConnector)
                        return 1;
                    entry = entry->pNext;
                } while (entry && entry != apSet->pTerminator);
            }
        }
        return 0;
    }
};

// Closure of the inner lambda of PowerUtils::PowerGrid::CheckConsistency.
struct GridConnectionChecker {
    unsigned char* pFound;              // +0x00
    PowerGrid** ppGrid;                 // +0x08
    uint32_t* pGridID;                  // +0x10

    // src: PC_PDB_2019 0x140203760
    ForEachResult Workshop_lambda_929d9fe2_operator_call(const GridConnection* apConnection);
};

// Reports whether the powered object of this grid is joined to the one the connection
// names, and leaves the answer in the captured flag.
ForEachResult GridConnectionChecker::Workshop_lambda_929d9fe2_operator_call(const GridConnection* apConnection)
{
    PowerGrid* pGrid = *this->ppGrid;
    uint32_t uiConnHash;
    BSCRC32_GenerateCRC_2(&uiConnHash, apConnection->uiConnection, 0);

    GridConnectionMapEntry* pMapEntry = NULL;
    bool hasEntry = GridAdjacencyMapLookup::Find(&pGrid->AdjacencyMap, uiConnHash,
                                                 apConnection->uiConnection, pMapEntry);
    unsigned int connected;
    GridConnectionSet* pSet;
    if ((hasEntry & hasEntry) != 0 && (pSet = pMapEntry->Value) != 0) {
        GridConnection connection;
        connection.uiConnection = *this->pGridID;
        connection.uiConnector = apConnection->uiConnector;
        uint32_t uiPairHash;
        BSCRC32_GenerateCRC_uint64(&uiPairHash, *reinterpret_cast<unsigned __int64*>(&connection), 0);
        connected = GridConnectionSetLookup::Contains(pSet, uiPairHash, connection);
    }
    else {
        connected = 0;
    }

    *this->pFound = (unsigned char)connected;
    return *this->pFound != 0;
}
}   // namespace ns_Workshop_lambda_929d9fe2_operator_call

// @f4 0x140203b40  shared/misc/Workshop.cpp:3880
namespace ns_Workshop_lambda_da5f5823_operator_call {
struct Node {
    uint64_t keys[6];
    Node* children[1];
};

struct Root {
    uint8_t pad0[0x10];
    Node* head;
};

extern "C" void PowerUtils_UpdateReferencePower(uint64_t key, uint8_t flag);

struct Tree {
    Root* root;
    uint64_t* last;
    uint32_t Visit(uint64_t key);
};

uint32_t Tree::Visit(uint64_t apRefr)
{
    if (apRefr) {
        Node* node = *(Node**)((uint8_t*)root + 0x10);
        while (node) {
            uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi) {
                uint32_t mid = (hi + lo) >> 1;
                if (!(apRefr > ((uint64_t*)node)[mid])) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            if (hi < count) {
                if (((uint64_t*)node)[hi] == apRefr) {
                    return BSContainer::Continue;
                }
            }
            node = *(Node**)((uint8_t*)node + (uint64_t)hi * 8 + 0x30);
        }
        if (apRefr != *last) {
            PowerUtils_UpdateReferencePower(apRefr, 1);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_da5f5823_operator_call

// @f4 0x140203bf0  shared/misc/Workshop.cpp:3890
namespace ns_Workshop_lambda_7d192be0_operator_call {

struct ResourceTreeNode
{
    Resource* keys[6];
    ResourceTreeNode* children[7];
    uint32_t count;
};

struct ResourceTree
{
    ResourceTreeNode* firstLeaf;
    ResourceTreeNode* lastLeaf;
    ResourceTreeNode* root;

    bool Contains(Resource* key) const
    {
        for (const ResourceTreeNode* node = root; node;)
        {
            const uint32_t count = node->count;
            uint32_t first = 0;
            uint32_t last = count;

            while (first < last)
            {
                const uint32_t middle = (first + last) / 2;
                if (key <= node->keys[middle])
                    last = middle;
                else
                    first = middle + 1;
            }

            if (last < count && node->keys[last] == key)
                return true;
            node = node->children[last];
        }
        return false;
    }
};


struct ReleaseVisitor
{
    ResourceTree* retained;
    const ResourceSlot* exempt;
};

void PowerUtils_UpdateReferencePower(Resource* resource, bool deferred);

uint32_t Workshop_lambda_7d192be0_operator_call(const ReleaseVisitor* visitor, Resource* apRefr)
{
    if (apRefr && !visitor->retained->Contains(apRefr) && apRefr != visitor->exempt->resource)
        PowerUtils_UpdateReferencePower(apRefr, false);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_7d192be0_operator_call

// @f4 0x140203c80  shared/misc/Workshop.cpp:3906
namespace ns_PowerUtils_ConnectToRadiator {
struct TESObjectREFR;
struct ActorValue;

namespace Workshop
{
    struct ExtraData;
}

namespace PowerUtils
{
    void ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra);
}

struct ActorValue
{
    uint8_t pad0[0x348];
    uint64_t pPOWER_RADIATION;
};

struct TESObjectREFR
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0xa0];
    ExtraDataList* spExtraList_pPtr;
};


extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance(void);
extern "C" bool Workshop_IsWorkshopItem(const TESObjectREFR& arRef);
extern "C" bool Workshop_IsPowered(TESObjectREFR& arRef);
extern "C" void Workshop_ExtraData_AddConnection(Workshop::ExtraData& arExtra, TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, BGSLocationRefType* apRefType);
extern "C" bool PowerUtils_ItemIsPowerReceiver(const TESObjectREFR& arRef);
extern "C" void BGSLocation_AddNewSpecialRef(BGSLocation* apLocation, TESObjectREFR* apRef, BGSLocationRefType* apRefType);
extern "C" BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR& arRef);
extern "C" BGSLocationRefType* TESObjectREFR_GetBaseLocationRefType(const TESObjectREFR& arRef);
extern "C" void TESObjectREFR_SetLinkedRef(TESObjectREFR& arRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);
extern "C" TESObjectREFR* ExtraDataList_GetLinkedRef(const ExtraDataList* apList, BGSKeyword* apKeyword, bool abIncludeDisabled);

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

// src: PC_PDB_2019 0x140203c80
void PowerUtils::ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra)
{
    ActorValue* value = BSTSingletonImplicit_ActorValue_QInstance();
    float power = ((float(__cdecl**)(void*, uint64_t))arPowerRadiator.m58)[3](&arPowerRadiator.m58, value->pPOWER_RADIATION);
    if (power > 0.0f && PowerUtils_ItemIsPowerReceiver(arReceiver) && !Workshop_IsPowered(arReceiver))
    {
        if (!Workshop_IsWorkshopItem(arReceiver))
        {
            TESObjectREFR* linked = ExtraDataList_GetLinkedRef(arPowerRadiator.spExtraList_pPtr, Workshop_WorkshopItemKeyword_pForm, true);
            if (linked != 0)
            {
                TESObjectREFR_SetLinkedRef(arReceiver, linked, Workshop_WorkshopItemKeyword_pForm);
                BGSLocationRefType* refType = TESObjectREFR_GetBaseLocationRefType(arReceiver);
                if (refType != 0)
                {
                    BGSLocation* location = TESObjectREFR_GetCurrentLocation(*linked);
                    BGSLocation_AddNewSpecialRef(location, &arReceiver, refType);
                }
            }
            else
            {
                TESObjectREFR_SetLinkedRef(arReceiver, 0, Workshop_WorkshopItemKeyword_pForm);
            }
        }
        Workshop_ExtraData_AddConnection(arExtra, arPowerRadiator, arReceiver, 0);
    }
}
}   // namespace ns_PowerUtils_ConnectToRadiator

// @f4 0x140203db0  shared/misc/Workshop.cpp:3928
namespace ns_Workshop_lambda_9c9d2e4e_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void PowerUtils_ConnectToRadiator(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int Workshop_lambda_9c9d2e4e_operator_call(Object* apThis, unsigned __int64 prefr)
{
	PowerUtils_ConnectToRadiator(apThis->u0, prefr, apThis->u8);
	return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_9c9d2e4e_operator_call

// @f4 0x140203df0  shared/misc/Workshop.cpp:3962
namespace ns_Workshop_lambda_9fa51917_operator_call {
class TESFileArray;
struct TESForm
{
    const void* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

struct FormCount
{
    uint32_t formId;
    uint32_t count;
};

struct FormCounts
{
    const void* vtable;
    FormCount* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

};

struct FormCollection;

struct MissingFormVisitor
{
    FormCounts* tracked;
    FormCollection* destination;

    uint32_t Workshop_lambda_9fa51917_operator_call(TESForm* form);
};

void BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(FormCollection* collection, TESForm** key, TESForm** value);

uint32_t MissingFormVisitor::Workshop_lambda_9fa51917_operator_call(TESForm* apRefr)
{
    if (apRefr)
    {
        FormCounts* counts = tracked;
        const uint32_t formId = apRefr->formId;
        const uint32_t count = counts->size;
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t found = notFound;
        for (uint32_t index = 0; index < count && found == notFound; ++index)
        {
            const FormCount& entry = counts->entries[index];
            if (entry.formId == formId && entry.count == 0)
            {
                found = index;
            }
        }
        if (found == notFound)
        {
            BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(destination, &apRefr, &apRefr);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_9fa51917_operator_call

// @f4 0x140203e90  shared/misc/Workshop.cpp:3976
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t Workshop_lambda_06d9d0e3_operator_call(uint64_t self, uint64_t apRemoveRefr)
{
    if (apRemoveRefr == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    Workshop_ExtraData_RemoveConnection(value2, value1, apRemoveRefr, 0, 1);
    return 1;
}

// @f4 0x140203ec0  shared/misc/Workshop.cpp:4097
namespace ns_SoundUtils_PlaySound {
struct BGSSoundDescriptorForm;

struct BGSSoundDescriptorForm
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

void* BSSoundHandle_Play(void*);
void* BSSoundHandle_SetPosition(void*, void*);
void* BSAudioManager_QInstance(BGSSoundDescriptorForm*, void*);
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void SoundUtils_PlaySound(BGSSoundDescriptorForm* apArg1, void* arLocation)
{
    StackObj40 tmp;
    if (apArg1 != 0)
    {
        tmp.m0 = 0xffffffff;
        tmp.m4 = 0x0; (&tmp.m4_hi)[0] = 0x0;
        BSAudioManager_GetSoundHandle((BSAudioManager_QInstance(apArg1, arLocation)), &tmp, &apArg1->m20, 0.0f, 0x10, 0);
        BSSoundHandle_SetPosition(&tmp, arLocation);
        BSSoundHandle_Play(&tmp);
    }
}
}   // namespace ns_SoundUtils_PlaySound

// @f4 0x140203f90  shared/misc/Workshop.cpp:4130
namespace ns_SoundUtils_DisableAcousticSpaceForRef {
class TESForm {
public:
    uint8_t GetFormType() const { return formType; }

    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class TESObjectREFR {
public:
    virtual void V000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V005();
    virtual void V006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void V050();
    virtual void V051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V076();
    virtual void V077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V112();
    virtual void V113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V139();
    virtual void V140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void V161();
    virtual void V162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
};


extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

TESObjectREFR* ExtraDataList_GetLinkedRefChild(ExtraDataList* extraList, BGSKeyword* keyword, uint32_t index);

inline BGSKeyword* AsKeyword(TESForm* form) {
    return (form && form->GetFormType() == 4) ? static_cast<BGSKeyword*>(form) : 0;
}

class LinkedRefHolder {
public:
    void SoundUtils_DisableAcousticSpaceForRef();

    uint8_t unk00[0x100];
    ExtraDataList* extraList;
};

void LinkedRefHolder::SoundUtils_DisableAcousticSpaceForRef() {
    BGSKeyword* keyword = AsKeyword(WorkshopAcousticSpaceKeyword_DO_pForm);
    if (keyword) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRefChild(extraList, keyword, 0);
        if (linked)
            linked->Disable();
    }
}
}   // namespace ns_SoundUtils_DisableAcousticSpaceForRef

// @f4 0x140203fe0  shared/misc/Workshop.cpp:4148
namespace ns_SoundUtils_EnableAcousticSpaceForRef {

class TESForm
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[6];
    uint8_t formType;               // 0x1a
    char pad1b[0xc0 - 0x1b];
};


extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

class TESObjectREFR;

class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& aOut) const;
    void SetAngleOnReference(const NiPoint3& akAngle);
    void SetLocationOnReference(const NiPoint3& akLocation);
    void Enable(bool abResetInventory);
    bool IsDisabled() const { return (flags >> 11) & 1; }

    NiPoint3 angle;                 // 0xc0
    char padCC[0x100 - 0xcc];
    ExtraDataList* spExtraList;     // 0x100
};

namespace SoundUtils
{
    void EnableAcousticSpaceForRef(TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140203fe0
void SoundUtils::EnableAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* keyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->formType == 4 ? (BGSKeyword*)WorkshopAcousticSpaceKeyword_DO_pForm : 0;
    if (keyword)
    {
        TESObjectREFR* linked = arRef.spExtraList->GetLinkedRefChild(keyword, 0);
        if (linked && linked->IsDisabled())
        {
            NiPoint3 center;
            arRef.GetObjectCenter(center);
            linked->SetLocationOnReference(center);
            linked->SetAngleOnReference(arRef.angle);
            linked->Enable(true);
        }
    }
}
}   // namespace ns_SoundUtils_EnableAcousticSpaceForRef

// @f4 0x140204070  shared/misc/Workshop.cpp:4170
namespace ns_SoundUtils_DestroyAcousticSpaceForRef {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};


class TESObjectREFR;

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
    void SetLinkedRef(TESObjectREFR* apTarget, BGSKeyword* apKeyword);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;          // meaning unknown
    uint64_t uiUnknown28;          // meaning unknown
    uint64_t uiUnknown30;          // meaning unknown
    uint64_t uiUnknown38;          // meaning unknown
    uint64_t uiUnknown40;          // meaning unknown
    uint64_t uiUnknown48;          // meaning unknown
    uint64_t uiUnknown50;          // meaning unknown
    uint64_t uiUnknown58;          // meaning unknown
    uint64_t uiUnknown60;          // meaning unknown
    uint64_t uiUnknown68;          // meaning unknown
    uint64_t uiUnknown70;          // meaning unknown
    uint64_t uiUnknown78;          // meaning unknown
    uint64_t uiUnknown80;          // meaning unknown
    uint64_t uiUnknown88;          // meaning unknown
    uint64_t uiUnknown90;          // meaning unknown
    uint64_t uiUnknown98;          // meaning unknown
    uint64_t uiUnknownA0;          // meaning unknown
    uint64_t uiUnknownA8;          // meaning unknown
    uint64_t uiUnknownB0;          // meaning unknown
    TESObjectCELL* pParentCell;              // +B8
    uint64_t uiDataC0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;             // OBJ_REFR data, meaning unknown
    LOADED_REF_DATA* pLoadedData;              // +F0
    BGSInventoryList* pInventoryList;           // +F8
    ExtraDataList* spExtraList;     // +100
};

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& ahHandle);
}

extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

namespace SoundUtils {

// src: PC_PDB_2019 0x140204070
void DestroyAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* pKeyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4 ? static_cast<BGSKeyword*>(WorkshopAcousticSpaceKeyword_DO_pForm) : 0;
    if (pKeyword) {
        TESObjectREFR* pChild = arRef.spExtraList->GetLinkedRefChild(pKeyword, 0);
        if (pChild) {
            pChild->SetLinkedRef(0, pKeyword);
            DeferredDeleter::Add(pChild->GetHandle());
        }
    }
}

}
}   // namespace ns_SoundUtils_DestroyAcousticSpaceForRef

// @f4 0x140204390  shared/misc/Workshop.cpp:4245
namespace ns_TerminalUtils_IsTerminalLinkKeyword {
struct BGSKeyword {
    virtual void Unknown00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();
};

extern const char* sTerminalLinkKeywordPrefix_uValue_str;

// Tests whether the object's name begins with a fixed prefix string (case-insensitive).
bool TerminalUtils_IsTerminalLinkKeyword(BGSKeyword* apKeyword)
{
    if (apKeyword) {
        const char* prefix = sTerminalLinkKeywordPrefix_uValue_str;
        if (_strnicmp(apKeyword->GetName(), prefix, strlen(prefix)) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TerminalUtils_IsTerminalLinkKeyword

// @f4 0x140204400  shared/misc/Workshop.cpp:4253
namespace ns_TerminalUtils_GetTerminalLinkKeyword {
// addr: 0x140204400
// src: reasoned from PC_PDB_2019 0x140204400
// TerminalUtils::GetTerminalLinkKeyword(TESObjectREFR const& arRefr)

extern const char* sTerminalLinkKeywordPrefix_uValue_str;
extern "C" __declspec(dllimport) int _strnicmp(const char*, const char*, unsigned long long);
extern "C" void BSTArrayBase_ctor(void* base);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);

struct Keyword {
    unsigned char pad[0x20];
};

struct LocalArray {
    void* data;              // +0
    void* capacity;          // +8
    unsigned int pad10;          // +0x10
    unsigned int pad14;
    unsigned int size;           // +0x18
    unsigned char unused[4];
};

struct KeywordOwner {
    void** vtable;
};

struct TESObjectREFR {
    unsigned char pad00[0x50];
    KeywordOwner keywordSource;  // +0x50
};

void* TerminalUtils_GetTerminalLinkKeyword(TESObjectREFR& arRefr)
{
    int zero = 0;
    Keyword* found = nullptr;
    LocalArray keywordA;
    keywordA.data = nullptr;
    keywordA.capacity = nullptr;
    keywordA.pad10 = (unsigned int)zero;
    BSTArrayBase_ctor(&keywordA.size);

    void** vtable = *(void***)&arRefr.keywordSource;
    ((void(__fastcall*)(void*, void*, int))vtable[2])(&arRefr.keywordSource, &keywordA, 0);

    Keyword** begin = (Keyword**)keywordA.capacity;
    if (keywordA.size == 0)
        begin = nullptr;
    Keyword** end = nullptr;
    if (keywordA.size != 0)
        end = (Keyword**)keywordA.capacity + keywordA.size;
    (void)zero;
    for (; begin != end; ++begin) {
        Keyword* keyword = *begin;
        if (keyword == nullptr)
            continue;
        const char* prefix = sTerminalLinkKeywordPrefix_uValue_str;
        unsigned long long length = strlen(prefix);
        const unsigned long long& lengthRef = length;
        void** kvtable = *(void***)keyword;
        const char* name = ((const char*(__fastcall*)(Keyword*))kvtable[0x1d0 / 8])(keyword);
        if (_strnicmp(name, prefix, lengthRef) == 0) {
            found = keyword;
            break;
        }
    }

    if (keywordA.capacity != nullptr) {
        BSScrapArrayAllocator_Deallocate(&keywordA);
        keywordA.size = 0;
    }
    BSTArrayBase_dtor(&keywordA.size);
    return found;
}
}   // namespace ns_TerminalUtils_GetTerminalLinkKeyword

// @f4 0x140204520  shared/misc/Workshop.cpp:4272
namespace ns_TerminalUtils_IsTerminalLink {
struct TESObjectREFR;
struct Result0;

struct TESObjectREFR
{
	char pad00[0xe0];
	unsigned __int64 data_pObjectReference;
};

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* TESForm_GetFormComponent_2(unsigned __int64, unsigned int);

unsigned char TerminalUtils_IsTerminalLink(const TESObjectREFR& arRefr)
{
	Result0* formComponent = TESForm_GetFormComponent_2(arRefr.data_pObjectReference, 0x52544e43);
	Result0* v0 = formComponent;
	if (v0)
	{
	if (v0->u8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TerminalUtils_IsTerminalLink

// @f4 0x140204580  shared/misc/Workshop.cpp:4289
namespace ns_TerminalUtils_LinkToTerminal {
struct BGSKeyword;
struct TESObjectCELL;
struct ActorValueSink;

class TESFileArray;
struct TESBoundObject
{
    const void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct SinkStorage
{
    ActorValueSink** entries;
    uint32_t capacity;
};

struct SinkArray
{
    SinkStorage storage;
    uint32_t count;
};

struct ActorValueEventSource
{
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    uint32_t lockOwner;
    uint32_t lockCount;
    bool notifying;
};

struct __declspec(align(16)) Point3A
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    TESBoundObject form;
    const void* handleVtable;
    uint32_t packedRefCount;
    const void* activeGraphSinkVtable;
    const void* animationGraphSinkVtable;
    const void* inventorySinkVtable;
    const void* animationManagerVtable;
    const void* keywordVtable;
    const void* actorValueVtable;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    Point3A rotation;
    Point3A position;
    TESBoundObject* baseObject;
};

BGSKeyword* TerminalUtils_GetTerminalLinkKeyword(TESObjectREFR* reference);
void TESObjectREFR_SetLinkedRef(TESObjectREFR* source, TESObjectREFR* target, BGSKeyword* keyword);

void TerminalUtils_LinkToTerminal(TESObjectREFR& arTerminal, TESObjectREFR& arTerminalLink)
{
    BGSKeyword* keyword = TerminalUtils_GetTerminalLinkKeyword(&arTerminalLink);
    if (arTerminal.baseObject->cFormType == 0x37 && keyword)
    {
        TESObjectREFR_SetLinkedRef(&arTerminalLink, &arTerminal, keyword);
    }
}
}   // namespace ns_TerminalUtils_LinkToTerminal

// @f4 0x1402045d0  shared/misc/Workshop.cpp:4300
namespace ns_TerminalUtils_UnlinkFromTerminal {
void* TerminalUtils_GetTerminalLinkKeyword(void*);
void TESObjectREFR_SetLinkedRef(void*, int, void*);

void TerminalUtils_UnlinkFromTerminal(void* arTerminalLink)
{
    void* result = TerminalUtils_GetTerminalLinkKeyword(arTerminalLink);
    if (result != 0) {
        TESObjectREFR_SetLinkedRef(arTerminalLink, 0, result);
    }
}
}   // namespace ns_TerminalUtils_UnlinkFromTerminal

// @f4 0x140204b30  shared/misc/Workshop.cpp:4353
namespace ns_Workshop_lambda_f54552cd_operator_call {

struct BaseForm
{
    char pad00[0x1A];
    uint8_t formType;
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad30[0xE0 - 0x30];
    BaseForm* baseForm;          // 0xE0
};

struct Component
{
    uint64_t unk00;
    void* data;
};


struct RefList {};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference);
void* Workshop_ExtraData_GetPowerGrid(void* inner, Reference* reference);
Component* TESForm_GetFormComponent_2(void* form, uint32_t type);
void AddUnique_TESObjectREFR_BSScrapArrayAllocator(RefList* list, Reference** reference);

class Visitor
{
public:
    int Workshop_lambda_f54552cd_operator_call(const uint32_t* handle);

    void** context;
    RefList* listA;
    RefList* listB;
};

int Visitor::Workshop_lambda_f54552cd_operator_call(const uint32_t* arhItem)
{
    Reference* spitem = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spitem);
    Reference* reference = spitem;
    if (reference)
    {
        if (Workshop_ExtraData_GetPowerGrid(*context, reference))
        {
            if (reference->baseForm->formType == 0x37)
            {
                Reference* r = reference;
                AddUnique_TESObjectREFR_BSScrapArrayAllocator(listA, &r);
            }
            else
            {
                Component* component = TESForm_GetFormComponent_2(reference->baseForm, 'RTNC');
                if (component && component->data)
                    {
                        Reference* r = reference;
                        AddUnique_TESObjectREFR_BSScrapArrayAllocator(listB, &r);
                    }
            }
        }
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_f54552cd_operator_call

// @f4 0x140204d90  shared/misc/Workshop.cpp:4590
namespace ns_Workshop_StartBuildTimer {
extern float Workshop_fWorkshopBuildBaseTimer_uValue_str;
extern float Workshop_fWorkshopBuildResourceTimer_uValue_str;
extern float Workshop_BuildTimer;

uint8_t Workshop_IsResourceObject();

void Workshop_StartBuildTimer()
{
    if (Workshop_IsResourceObject() != 0) {
        Workshop_BuildTimer = Workshop_fWorkshopBuildResourceTimer_uValue_str;
        return;
    }
    Workshop_BuildTimer = Workshop_fWorkshopBuildBaseTimer_uValue_str;
}
}   // namespace ns_Workshop_StartBuildTimer

// @f4 0x140204e80  shared/misc/Workshop.cpp:4925
namespace ns_Workshop_lambda_09033b36_operator_call {
extern "C" bool IsValidSnapPoint(void* self, void* arg);
extern "C" void BSTArray_Add_BSTSmartPointer_BipedAnim(void* self, void* arg);

extern "C" int Workshop_lambda_09033b36_operator_call(void* self, void* snapPoint)
{
    if (IsValidSnapPoint(snapPoint, snapPoint)) {
        void* p = *reinterpret_cast<void**>(self);
        BSTArray_Add_BSTSmartPointer_BipedAnim(reinterpret_cast<uint8_t*>(p) + 0x38, snapPoint);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_09033b36_operator_call

// @f4 0x140204ed0  shared/misc/Workshop.cpp:5100
namespace ns_Workshop_Budget_Count {
struct SettingReader;
struct SettingKey;

struct NumericSettingRequest
{
    float* result;
    const SettingKey* key;
};

void BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(SettingReader* reader, NumericSettingRequest* request);

void Workshop_Budget_Count(SettingReader* ap3D, uint32_t* result, const SettingKey* arTriangleCount)
{
    float value = 0.0f;
    NumericSettingRequest request = { &value, arTriangleCount };
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(ap3D, &request);
    const float zero = 0.0f;
    float rounded = static_cast<float>(static_cast<int32_t>(value));
    if (!(rounded - value >= zero))
    {
        rounded += 1.0f;
    }
    *result = static_cast<uint32_t>(!(rounded >= zero) ? zero : rounded);
}
}   // namespace ns_Workshop_Budget_Count

// @f4 0x140204f70  shared/misc/Workshop.cpp:5103
namespace ns_Workshop_lambda_0ea8e36a_operator_call {
// src: reasoned name unknown; kept as the placeholder.

extern float Workshop_Budget_fEffectShaderDrawCountPerGeometry_uValue_str;

// The object whose mode decides the weight.
class BSShaderMaterial {
public:
    virtual void V00();
    virtual void Create();
    virtual void CopyMembers();
    virtual void ComputeCRC32();
    virtual void GetDefault();
    virtual void GetFeature();
    virtual int GetMode();
};

struct Holder {
    uint8_t unk00[0x58];
    BSShaderMaterial* pMode;
};

class Item {
public:
    virtual void V00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void V03();
    virtual void V04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* GetBase();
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
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual void IsMultiIndexTriShape();
    virtual int GetValue(int aiKind);

    uint32_t QType() const { return ucType; }

    uint8_t unk008[0x108 - 0x008];
    uint8_t ucFlags;
    uint8_t unk109[0x138 - 0x109];
    Holder* pHolder;
    uint8_t unk140[0x158 - 0x140];
    uint32_t ucType : 8;
    uint32_t unk159 : 24;
    uint8_t unk15c[0x160 - 0x15c];
    int iValue;
};

// Totals of a pass over items: a weighted count and a value sum.
struct LocalTotals {
    float* pfWeight;
    int* piValue;

    uint32_t Workshop_lambda_0ea8e36a_operator_call(Item* apItem);
};

// Adds one item to the totals; disabled items are skipped. Always continues.
uint32_t LocalTotals::Workshop_lambda_0ea8e36a_operator_call(Item* apGeometry)
{
    if (apGeometry && !(apGeometry->ucFlags & 1)) {
        if (apGeometry->pHolder && apGeometry->pHolder->pMode->GetMode() == 1)
            *pfWeight = Workshop_Budget_fEffectShaderDrawCountPerGeometry_uValue_str + *pfWeight;
        else
            *pfWeight += 1.0f;
        bool bOwnValue = false;
        if (apGeometry->GetBase()) {
            switch (apGeometry->ucType) {
            case 5:
            case 6:
            case 10:
                break;
            default:
                bOwnValue = true;
                break;
            }
        }
        if (bOwnValue)
            *piValue += apGeometry->iValue;
        else
            *piValue += apGeometry->GetValue(3);
    }
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_0ea8e36a_operator_call

// @f4 0x140205040  shared/misc/Workshop.cpp:5142
namespace ns_Workshop_Budget_Initialize {
struct SettingKey;

struct SettingKeys
{
    enum Index
    {
        SecondValue = 0x79,
        FirstValue = 0x7a,
        FourthValue = 0x7b,
        ThirdValue = 0x7c
    };

    SettingKey* entries[0x7d];
};

struct SettingReader
{
    virtual bool HasSetting(SettingKey* key);
    virtual float ReadSetting(SettingKey* key);
};

struct TESObjectREFR
{
    std::aligned_storage<0x58, 8>::type ownerState;
    SettingReader reader;
};

SettingKeys* BSTSingletonImplicit_ActorValue_QInstance();
extern uint32_t Workshop_uWorkshopBudgetDrawCount_uValue_str;
extern uint32_t Workshop_uWorkshopBudgetTriangleCount_uValue_str;
extern uint32_t Workshop_Budget_MaxDraws;
extern uint32_t Workshop_Budget_MaxTriangles;
extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_TriangleCount;

void Workshop_Budget_Initialize(TESObjectREFR& arWorkshop)
{
    SettingKey* firstKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::FirstValue];
    uint32_t first = static_cast<uint32_t>(arWorkshop.reader.ReadSetting(firstKey));
    if (first == 0)
        first = Workshop_uWorkshopBudgetDrawCount_uValue_str;
    Workshop_Budget_MaxDraws = first;

    SettingKey* secondKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::SecondValue];
    uint32_t second = static_cast<uint32_t>(arWorkshop.reader.ReadSetting(secondKey));
    if (second == 0)
        second = Workshop_uWorkshopBudgetTriangleCount_uValue_str;
    Workshop_Budget_MaxTriangles = second;

    SettingKey* thirdKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::ThirdValue];
    Workshop_Budget_DrawCount = static_cast<uint32_t>(arWorkshop.reader.ReadSetting(thirdKey));

    SettingKey* fourthKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::FourthValue];
    Workshop_Budget_TriangleCount = static_cast<uint32_t>(arWorkshop.reader.ReadSetting(fourthKey));
}
}   // namespace ns_Workshop_Budget_Initialize

// @f4 0x140205250  shared/misc/Workshop.cpp:5184
namespace ns_Workshop_Budget_RemoveObject {
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm, reduced: the form type and the virtual slots up to TESObjectREFR::Get3D)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;            // slot 140

    TESFileArray* pSourceFiles;                           // 08
    unsigned int iFormFlags;                      // 10
    unsigned int iFormID;                         // 14
    unsigned short sInGameFormFlags;              // 18
    unsigned char cFormType;                      // 1a
};


// src: PC_PDB_2019 (ActorValueInfo, opaque here)
class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner, reduced)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};


class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    class Event;
}


// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

enum ENUM_FORM_ID
{
    kACHR = 0x41
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    struct Adopt
    {
        explicit Adopt(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(const Adopt& arAdopt) : pObject(arAdopt.pObject) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle / HandleManager)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hHandle;
};

// src: PC_PDB_2019 (ActorValue singleton, reduced)
class ActorValue
{
public:
    char pad000[0x3d8];
    ActorValueInfo* pWorkshopCurrentDraws;        // 3d8, reasoned
    ActorValueInfo* pWorkshopCurrentTriangles;    // 3e0, reasoned
};


namespace Workshop
{
    bool IsMannequin(const TESObjectREFR* apObject);
}

// The capture block of the geometry counting lambda in RemoveObject.
struct GeometryCounter
{
    float* pTriangles;
    unsigned int* pDraws;
};

int BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* apAVObject, GeometryCounter& arFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda>

extern unsigned int Workshop_Budget_DrawCount;                // current workshop triangles
extern unsigned int Workshop_Budget_TriangleCount;                // current workshop draws
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;   // the workshop being edited
extern float real_3f800000;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, taking the raw out-pointer it fills.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>& arHandle, TESObjectREFR*& arpObject) throw();

// Resolves the workshop handle, handing over the reference GetSmartPointer took.  Reasoned helper.
inline NiPointer<TESObjectREFR>::Adopt GetCurrentWorkshop()
{
    TESObjectREFR* pWorkshop = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, pWorkshop);
    return NiPointer<TESObjectREFR>::Adopt(pWorkshop);
}                       // 1.0f

namespace Workshop
{
namespace Budget
{

// src: PC_PDB_2019 0x140205250
void RemoveObject(TESObjectREFR& arObject) throw()
{
    Actor* pActor = arObject.cFormType == kACHR ? static_cast<Actor*>(&arObject) : 0;
    if (pActor && (!pActor->IsImmobile() || Workshop::IsMannequin(&arObject)))
        return;

    unsigned int draws = 0;
    NiAVObject* p3D = arObject.Get3D();
    float triangles = 0.0f;
    GeometryCounter counter = { &triangles, &draws };
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(p3D, counter);

    float fCeil = (float)(int)triangles;
    if (!(fCeil - triangles >= 0.0f))
        fCeil += real_3f800000;
    float fTriangles = 0.0f;
    if (fCeil >= 0.0f)
        fTriangles = fCeil;

    int iTriangles = Workshop_Budget_DrawCount - (unsigned int)fTriangles;
    if (iTriangles < 0)
        iTriangles = 0;
    Workshop_Budget_DrawCount = iTriangles;
    int iDraws = Workshop_Budget_TriangleCount - draws;
    if (iDraws < 0)
        iDraws = 0;
    Workshop_Budget_TriangleCount = iDraws;

    NiPointer<TESObjectREFR> spworkshop(GetCurrentWorkshop());
    if (spworkshop)
    {
        const ActorValueInfo& rDraws = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentDraws;
        spworkshop->SetActorValue(rDraws, (float)Workshop_Budget_TriangleCount);
        const ActorValueInfo& rTriangles = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentTriangles;
        spworkshop->SetActorValue(rTriangles, (float)Workshop_Budget_DrawCount);
    }
}

}
}
}   // namespace ns_Workshop_Budget_RemoveObject

// @f4 0x140205440  shared/misc/Workshop.cpp:5289
namespace ns_Workshop_IsStacked {
struct TESObjectREFR;
struct BGSKeyword;

extern "C" BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern "C" TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* arChild, BGSKeyword* aKeyword);

bool Workshop_IsStacked(TESObjectREFR& arChild)
{
    BGSKeyword* keyword = WorkshopStackedItemParentObject_pForm;
    return (keyword ? 0 != (TESObjectREFR_GetLinkedRef(&arChild, keyword)) : false);
}
}   // namespace ns_Workshop_IsStacked

// @f4 0x140205470  shared/misc/Workshop.cpp:5301
namespace ns_Workshop_IsDirectlyStackedOn {
class BGSKeyword;

// src: RTTI
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    bool Workshop_IsDirectlyStackedOn(TESObjectREFR* other);
};

// The keyword the link is looked up under; null until the game data is loaded.
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;

// Whether the reference's linked reference under the keyword is the given one.
bool TESObjectREFR::Workshop_IsDirectlyStackedOn(TESObjectREFR* arParent)
{
    BGSKeyword* keyword = WorkshopStackedItemParentObject_pForm;
    return keyword ? GetLinkedRef(keyword) == arParent : false;
}
}   // namespace ns_Workshop_IsDirectlyStackedOn

// @f4 0x1402054b0  shared/misc/Workshop.cpp:5312
namespace ns_Workshop_IsValidMultiSelectItem {
// src: reasoned name - Workshop::IsValidMultiSelectItem
struct Keyword {};
bool Workshop_IsWorkshopItem(const TESObjectREFR& ref);
bool TESObjectREFR_IsSpline(TESObjectREFR* self);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* self, Keyword* key);
bool Actor_IsImmobile(Actor* self);
bool Workshop_IsMannequin(const TESObjectREFR* ref);
bool Workshop_WorkshopCanCreateRef(const TESObjectREFR* a, const TESObjectREFR* b);
extern Keyword* WorkshopStackedItemParentObject_pForm;

bool IsValidMultiSelectItem(TESObjectREFR* apItem)
{
    if (!apItem) goto fail;
    if (!Workshop_IsWorkshopItem(*apItem)) goto fail;
    if (TESObjectREFR_IsSpline(apItem)) goto fail;
    if (WorkshopStackedItemParentObject_pForm && TESObjectREFR_GetLinkedRef(apItem, WorkshopStackedItemParentObject_pForm)) goto fail;
    Actor* actor = apItem->cFormType == 0x41 ? (Actor*)apItem : nullptr;
    if (actor)
    {
        if (!Actor_IsImmobile(actor)) goto fail;
        if (Workshop_IsMannequin(apItem)) goto fail;
    }
    bool ok = Workshop_WorkshopCanCreateRef(nullptr, apItem);
    if (ok) return true;
    goto fail;
fail:
    return false;
}
}   // namespace ns_Workshop_IsValidMultiSelectItem

// @f4 0x140205540  shared/misc/Workshop.cpp:5333
namespace ns_Workshop_GetRestrictedBuildRadius {
struct TESForm;
struct TESObjectREFR;

extern unsigned __int64 Workshop_WorkshopUseMinimumBuildRadiusKW_pForm;
extern float Workshop_fWorkshopRestrictedBuildMaxFloraRadius_uValue_str;
extern float Workshop_fWorkshopRestrictedBuildMaxKeywordRadius_uValue_str;
extern float Workshop_fWorkshopRestrictedBuildMaxTurretRadius_uValue_str;

bool Workshop_IsMannequin(TESObjectREFR* apRef);


struct NiBound
{
    char pad[0xbc];
    float radius;
};

struct REFRVTable
{
    char pad[0x460];
    NiBound* (*Get3D)(TESObjectREFR* apRef);
};

struct KeywordVTable
{
    void (*Unk00)();
    bool (*HasKeyword)(void* apSelf, unsigned __int64 apKeyword, bool abCheckParents);
};

struct KeywordForm
{
    KeywordVTable* vtbl;
};

struct TESForm
{
    char pad[0x1a];
    unsigned char formType;
};

struct TESObjectREFR
{
    REFRVTable* vtbl;
    char pad0[0x12];
    unsigned char formType;
    char pad1[0x35];
    KeywordForm keywords;
    char pad2[0x88];
    TESForm* baseForm;
};

// Workshop::GetRestrictedBuildRadius
// src: PC_PDB_2019 0x140205540
float Workshop_GetRestrictedBuildRadius(TESObjectREFR* arItem)
{
    Actor* pActor;
    if (arItem == nullptr)
        goto clearActor;
    pActor = arItem->formType == 0x41 ? reinterpret_cast<Actor*>(arItem) : nullptr;
    if (pActor == nullptr)
        goto clearActor;
    if (!pActor->IsImmobile() || Workshop_IsMannequin(arItem))
        goto clearActor;
    goto haveActor;

clearActor:
    pActor = nullptr;

haveActor:
    bool bStatic = pActor != nullptr;
    float fLimit;
    if (!bStatic)
    {
        if (!arItem->keywords.vtbl->HasKeyword(&arItem->keywords, Workshop_WorkshopUseMinimumBuildRadiusKW_pForm, bStatic))
        {
            if (arItem->baseForm->formType == 0x29)
                fLimit = Workshop_fWorkshopRestrictedBuildMaxFloraRadius_uValue_str;
            else
                return 0.0f;
        }
        else
            fLimit = Workshop_fWorkshopRestrictedBuildMaxKeywordRadius_uValue_str;
    }
    else
        fLimit = Workshop_fWorkshopRestrictedBuildMaxTurretRadius_uValue_str;

    float radius = arItem->vtbl->Get3D(arItem)->radius;
    if (radius >= fLimit)
        radius = fLimit;
    return radius;
}
}   // namespace ns_Workshop_GetRestrictedBuildRadius

// @f4 0x140206c80  shared/misc/Workshop.cpp:13990
namespace ns_Workshop_GetBuildCount {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->Release(); }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &, NiPointer<T> &) throw();
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

struct Component { TESForm *form; unsigned count; };
struct ComponentArray {
    Component *entries;
    unsigned capacity, storage, size;
    bool empty() const { return size==0; }
    Component *begin() const { return empty() ? 0 : entries; }
    Component *end() const { return empty() ? 0 : entries+size; }
};
class BGSConstructibleObject {
public:
    char form[0x50];
    ComponentArray *components;
};
struct CountAvailable {
    bool *repair;
    NiPointer<TESObjectREFR> *container;
    bool *enough;
    unsigned *buildCount;
};
extern int Workshop_lambda_0c7c8bb8_operator_call(CountAvailable*, TESForm*, unsigned) throw();

class PlayerCharacter { public: static bool IsGodMode() throw(); };
namespace Workshop {
bool FreeBuild() throw();
unsigned int GetStoredItemCount(const TESForm &) throw();
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    char children[0x18];
    BGSConstructibleObject *recipe, *sourceFormListRecipe;
    TESForm *form;
};
}
extern Workshop::WorkshopMenuNode Workshop_WireNode;
extern RefHandle Workshop_hSharedWorkshopContainer;

namespace Workshop {
// src: PC_PDB_2019 0x140206c80
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount) {
    if (PlayerCharacter::IsGodMode() || FreeBuild() || &arNode == &Workshop_WireNode)
        return 999;
    unsigned int count = 0;
    arStoredCount = 0;
    NiPointer<TESObjectREFR> spworkshopsharedcont;
    RefManager::GetSmartPointer(RefHandle(Workshop_hSharedWorkshopContainer), spworkshopsharedcont);
    bool repair = false;
    bool enough = true;
    unsigned buildCount = ~0u;
    if (spworkshopsharedcont.ptr) {
        CountAvailable visit = {&repair, &spworkshopsharedcont, &enough, &buildCount};
        if (arNode.recipe->components) {
            ComponentArray &list = *arNode.recipe->components;
            for (Component *it = list.begin(), *end = list.end(); it != end; ++it)
                if (!Workshop_lambda_0c7c8bb8_operator_call(&visit, it->form, it->count)) break;
            if (enough && buildCount < ~0u) count = buildCount;
        }
    }
    if (arNode.form) {
        arStoredCount = GetStoredItemCount(*arNode.form);
        count += arStoredCount;
    }
    return count;
}
}
}   // namespace ns_Workshop_GetBuildCount

// @f4 0x140206e10  shared/misc/Workshop.cpp:9732
namespace ns_Workshop_CollectLinkedWorkshopContainers {
struct Form
{
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xb4];
    Form* baseForm;
};

struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Handle
{
    uint32_t value;
};

struct ReferencePointer
{
    Object* object;
};

class ContainerArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

struct AllocatorFunctor
{
    void* table;
    BSScrapArrayAllocator* allocator;
};

struct AddScratch
{
    ReferencePointer player;
    AllocatorFunctor functor;
};

extern Object* pPlayer_2;
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char Workshop_hCurrentWorkshop[];
extern void* Workshop_WorkshopContainerLinkKeyword_pForm;

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t*, ReferencePointer&);
void* Workshop_AddOtherContainers(void*, void*, int);
void* Workshop_FindLocation();
void* BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(void*, void*);
Handle* TESObjectREFR_GetHandle(void*, void*);
Object* TESObjectREFR_GetLinkedRef(void*, void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void Workshop_CollectLinkedWorkshopContainers(ContainerArray& arOutContainersA, bool aSkipPlayer)
{
    ReferencePointer spworkshop;
    ReferencePointer spcont;
    Handle handle;
    AddScratch scratch;

    spcont.object = 0;
    spworkshop.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, &spworkshop);

    Object* container = 0;
    Object* workshop = spworkshop.object;
    if (workshop != 0)
    {
        if (workshop->baseForm->type == 0x1f)
        {
            Handle* resolved = TESObjectREFR_GetHandle(workshop, &handle);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&resolved->value, spcont);
            container = spcont.object;
        }
        else
        {
            Object* linked = TESObjectREFR_GetLinkedRef(workshop, Workshop_WorkshopContainerLinkKeyword_pForm);
            if (linked == 0)
                goto FindLocation;

            _InterlockedIncrement(&linked->refs);
            workshop = (&spworkshop.object)[0];
            container = linked;
            (&spcont.object)[0] = linked;
        }

        if (container != 0)
        {
            uint32_t capacity = arOutContainersA.capacity;
            scratch.functor.table = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            scratch.functor.allocator = &arOutContainersA;
            uint32_t index = BSTArrayBase_AddUninitialized(
                static_cast<BSTArrayBase*>(&arOutContainersA), &scratch.functor, capacity, 8);
            if (index != static_cast<uint32_t>(-1))
            {
                Object** slot = static_cast<Object**>(arOutContainersA.data) + index;
                if (slot != 0)
                {
                    slot[0] = container;
                    _InterlockedIncrement(&container->refs);
                    container = spcont.object;
                    workshop = (&spworkshop.object)[0];
                    slot[0] = container;
                }
            }
        }
    }

FindLocation:
    void* location = Workshop_FindLocation();
    if (location != 0)
    {
        Workshop_AddOtherContainers(&arOutContainersA, location, aSkipPlayer);
    }
    else if (!aSkipPlayer)
    {
        Object* player = pPlayer_2;
        if (player != 0)
        {
            _InterlockedIncrement(&player->refs);
            container = spcont.object;
            workshop = spworkshop.object;
        }
        scratch.player.object = player;
        BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(&arOutContainersA, &scratch.player);
    }

    if (workshop != 0)
    {
        NiRefObject* ref = (NiRefObject*)&workshop->handleRef;
        long remaining = _InterlockedDecrement(&ref->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
        container = spcont.object;
    }

    if (container != 0)
    {
        NiRefObject* ref = (NiRefObject*)&container->handleRef;
        long remaining = _InterlockedDecrement(&ref->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_Workshop_CollectLinkedWorkshopContainers

// @f4 0x140206fa0  shared/misc/Workshop.cpp:9762
namespace ns_Workshop_RemoveItemFromWorkshopContainers {
struct TESBoundObject;

struct WorkshopContainersFilter;

struct NiRefObject {
    void** methods;
    volatile long references;

    void AddRef() {
        _InterlockedIncrement(&references);
    }
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(NiRefObject*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct WorkshopContainer {
    void** methods;
    char pad08[0x18];
    NiRefObject base;

    void AddRef() {
        base.AddRef();
    }
    void Release() {
        base.Release();
    }
    void Visit(void* output, WorkshopContainersFilter& filter) {
        typedef void (*Callback)(WorkshopContainer*, void*, WorkshopContainersFilter*);
        reinterpret_cast<Callback>(methods[0x368 / sizeof(void*)])(
            this, output, &filter);
    }
};

struct WorkshopContainerList {
    void* heap;
    WorkshopContainer** data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

struct WorkshopContainersFilter {
    uint32_t flags;
    uint32_t unk04;
    void* heap;
    void* unk10;
    BSTArrayBase base;
    TESBoundObject* object;
    uint32_t count;
    uint32_t unk2c;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(WorkshopContainersFilter*);
extern void Workshop_CollectLinkedWorkshopContainers(WorkshopContainerList*, bool);
extern void BSScrapArrayAllocator_Deallocate(WorkshopContainerList*);
extern unsigned int TESObjectREFR_GetInventoryObjectCount(const WorkshopContainer*, const TESBoundObject*);

struct TESBoundObject {
    static void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

// src: PC_PDB_2019 0x140206fa0
void TESBoundObject::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount)
{
    if (!apObj || auiCount == 0)
        return;

    WorkshopContainerList sharedcontA;
    sharedcontA.heap = 0;
    sharedcontA.data = 0;
    sharedcontA.capacity = 0;
    BSTArrayBase_ctor(&sharedcontA.base);
    Workshop_CollectLinkedWorkshopContainers(&sharedcontA, false);

    WorkshopContainer** first = sharedcontA.data;
    if (sharedcontA.base.size == 0)
        first = 0;
    WorkshopContainer** pCur = first;
    WorkshopContainer**& pIter = pCur;
    WorkshopContainer** last = 0;
    if (sharedcontA.base.size)
        last = sharedcontA.data + sharedcontA.base.size;

    for (; pIter != last; ++pIter) {
        WorkshopContainer* pRefr = *pIter;
        if (pRefr) {
            pRefr->AddRef();
            unsigned int found = TESObjectREFR_GetInventoryObjectCount(pRefr, apObj);
            unsigned int used = auiCount;
            if (found < auiCount)
                used = found;
            if (used) {
                WorkshopContainersFilter remdata;
                uint32_t& flags = remdata.flags;
                flags &= 0x80000000u;
                flags |= 0x80000000u;
                BSTArrayBase_ctor(&remdata.base);
                remdata.object = apObj;
                remdata.count = used;
                remdata.unk2c = 0;
                remdata.unk30 = 0;
                remdata.unk38 = 0;
                remdata.unk40 = 0;
                uint32_t output;
                pRefr->Visit(&output, remdata);
                auiCount -= used;
                if (!(remdata.flags & 0x80000000u) && !remdata.heap) {
                    BSTArrayBase_dtor(&remdata.base);
                } else {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(&remdata);
                    remdata.base.size = 0;
                    BSTArrayBase_dtor(&remdata.base);
                }
            }
        }
        if (!auiCount) {
            if (pRefr)
                pRefr->Release();
            break;
        }
        if (pRefr)
            pRefr->Release();
    }

    if (sharedcontA.data) {
        WorkshopContainer** pItem = sharedcontA.data;
        if (sharedcontA.base.size != 0) {
            size_t uiLeft = sharedcontA.base.size;
            do {
                WorkshopContainer* pRefr = *pItem;
                if (pRefr)
                    pRefr->Release();
                ++pItem;
            } while (--uiLeft != 0);
        }
        BSScrapArrayAllocator_Deallocate(&sharedcontA);
        sharedcontA.base.size = 0;
    }
    BSTArrayBase_dtor(&sharedcontA.base);
}
}   // namespace ns_Workshop_RemoveItemFromWorkshopContainers

// @f4 0x140207a20  shared/misc/Workshop.cpp:9675
extern uint32_t Workshop_hCurrentPowerConnection;

// Stores the value globally.
void Workshop_SetPowerConnectionItem(const uint32_t* value)
{
    Workshop_hCurrentPowerConnection = *value;
}

// @f4 0x140207a30  shared/misc/Workshop.cpp:14291
namespace ns_Workshop_DeleteWorkshopItem {
extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern void* TaskQueueInterface_pInstance;

struct Tmp
{
    void* value;
};

class TESObjectREFR
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void FUN_Wants(bool flag);   // 0x140
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void FUN_Final();            // 0x580

    char pad08[0x12];
    uint8_t formType;       // 0x1a
};

void DynamicNavmesh_RemoveNavmeshesForObject(void* manager, TESObjectREFR* ref);
void TaskQueueInterface_QueueSet3DNull(void* manager, TESObjectREFR* ref);
bool TESForm_IsCreated(TESObjectREFR* ref);
void SoundUtils_DestroyAcousticSpaceForRef(TESObjectREFR* ref);
void SetReferenceWantsDelete(TESObjectREFR* ref, bool value);
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, Tmp* out);
void DeferredDeleter_Add_BSPointerHandle(void* value);

void Workshop_DeleteWorkshopItem(TESObjectREFR* ref)
{
    if (ref)
    {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (!actor)
            DynamicNavmesh_RemoveNavmeshesForObject(BSTSingletonSDMBase_pinstanceS_DynamicNavmesh, ref);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, ref);
        if (TESForm_IsCreated(ref))
        {
            SoundUtils_DestroyAcousticSpaceForRef(ref);
            SetReferenceWantsDelete(ref, true);
            actor = ref->formType == 0x41 ? ref : 0;
            if (actor)
                ref->FUN_Wants(true);
            if (TESObjectREFR_GetRefPersists(ref))
            {
                ref->FUN_Final();
            }
            else
            {
                Tmp tmp;
                DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(ref, &tmp));
            }
        }
        else
            ref->FUN_Wants(true);
    }
}
}   // namespace ns_Workshop_DeleteWorkshopItem

// @f4 0x140208c20  shared/misc/Workshop.cpp:9982
namespace ns_Workshop_HighlightAssignedReferences {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Table
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock lock;     // 0x20
};

struct Target
{
    char pad00[0x100];
    Table* table;     // 0x100
};

struct Player
{
    char pad00[0xb1c];
    uint32_t state;             // 0xb1c
};

struct Found
{
    char pad00[0x18];
    char member[8];             // 0x18
};

extern Player* pPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* Workshop_WorkshopItemKeyword_pForm;

class ExtraDataList;
struct Actor
{
    char pad00[0x100];
    ExtraDataList* spExtraList;            // 0x100

    void Workshop_HighlightAssignedReferences();
};

Target* ExtraDataList_GetLinkedRef(void* reference, void* type, bool flag) throw();
Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void BSTArray_ForEach_lambda_f87b9cb6(void* member, Actor** owner) throw();

void Actor::Workshop_HighlightAssignedReferences()
{
    if (pPlayer_2->state == BSUntypedPointerHandle_21_5_hNull)
    {
        Target* target = ExtraDataList_GetLinkedRef(spExtraList, Workshop_WorkshopItemKeyword_pForm, true);
        if (target)
        {
            Table* t = target->table;
            Found* found;
            {
                BSAutoWriteLock guard(&t->lock);
                found = BaseExtraList_GetExtraData(t->entries, 0x51);
            }
            if (found)
            {
                Actor* self = this;
                BSTArray_ForEach_lambda_f87b9cb6(found->member, &self);
            }
        }
    }
}
}   // namespace ns_Workshop_HighlightAssignedReferences

// @f4 0x140209520  shared/misc/Workshop.cpp:11804
namespace ns_Workshop_ChangeVATSShaderBasedOnNewSelection {
struct SelectionOwner {
    char state[0x60];
    void *target;
};
struct SelectionEntry {
    char state[0x28];
    SelectionOwner *owner;
};
struct WorkshopState {
    char state[0xb1c];
    unsigned contextID;
};
struct WorkshopHighlightController;
extern unsigned short Workshop_uiCurrentRow;
extern void *pSplineEndpointMarker;
extern WorkshopState *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern bool bWorkshopShaderOutlineByDefault_uValue_str, bWorkshopForceGreenDefaultShader_uValue_str;
extern float fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str;
extern float fWorkshopShaderSolidBurstAmount_uValue_str, fWorkshopShaderOutlineBurstAmount_uValue_str, ImageSpaceEffectVatsTarget_fBurstAmount;
extern SelectionEntry *Workshop_GetSelectedWorkshopMenuNode(unsigned short, unsigned *);
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();
extern void VatsEffectControl_Disable(bool);
extern void Workshop_HighlightPowerConnections(WorkshopHighlightController *);

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? fWorkshopShaderOutlineBurstAmount_uValue_str : fWorkshopShaderSolidBurstAmount_uValue_str;
}
static inline void setDefaultColor() {
    if (bWorkshopForceGreenDefaultShader_uValue_str)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

void Workshop_ChangeVATSShaderBasedOnNewSelection(WorkshopHighlightController *apCell) {
    void *target;
    {
        unsigned uicolumn = 0;
        SelectionEntry *entry = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &uicolumn);
        target = entry && entry->owner ? entry->owner->target : 0;
    }
    if (target == pSplineEndpointMarker) {
        HighlightMode mode = Wire;
        if (pPlayer_2->contextID != BSUntypedPointerHandle_21_5_hNull)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        Workshop_HighlightPowerConnections(apCell);
    } else {
        VatsEffectControl_Disable(true);
        HighlightMode mode = Default;
        if (pPlayer_2->contextID != BSUntypedPointerHandle_21_5_hNull)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
    }
}
}   // namespace ns_Workshop_ChangeVATSShaderBasedOnNewSelection

// @f4 0x14020a3a0  shared/misc/Workshop.cpp:12117
namespace ns_Workshop_StartWorkshop {
// Enters workshop mode at a workbench: resets the workshop state, sets up the workshop input layer, stores the
// workbench handle, makes sure the workbench carries its workshop extra data, then notifies the workshop systems.


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock); // lock for read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock); // unlock read
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock); // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock); // unlock write

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockRead(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForWrite(m_lock); }
    ~BSAutoWriteLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockWrite(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};


bool BaseExtraList_HasExtra(BaseExtraList* list, uint8_t type);
BSExtraData* BaseExtraList_AddExtra(BaseExtraList* list, BSExtraData* extra);

struct ExtraDataList
{
    void* vtable;           // 00
    BaseExtraList extra;    // 08
    BSReadWriteLock lock;   // 20
};

enum
{
    kExtraType_Workshop = 0xBF,
};

class TESFileArray;

class ObjectRefHandle
{
public:
    ObjectRefHandle() : handle(0) {}

    uint32_t handle;
};

class TESBoundObject;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();

    void* unk30;                // 30
    void* unk38;                // 38
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    void* unk58;                // 58
    void* unk60;                // 60
    void* pSinksA_pBuffer;                // 68
    void* unk70;                // 70
    void* unk78;                // 78
    void* pPendingRegistersA_pBuffer;                // 80
    void* unk88;                // 88
    void* unk90;                // 90
    void* pPendingUnregistersA_pBuffer;                // 98
    void* unkA0;                // A0
    void* unkA8;                // A8
    void* unkB0;                // B0
    TESObjectCELL* pParentCell;                // B8
    void* unkC0;                // C0
    void* unkC8;                // C8
    void* unkD0;                // D0
    void* unkD8;                // D8
    TESBoundObject* data_pObjectReference;                // E0
    void* unkE8;                // E8
    LOADED_REF_DATA* pLoadedData;                // F0
    BGSInventoryList* pInventoryList;                // F8
    ExtraDataList* extraList;   // 100
};


// A BSTArray of the workshop's: heap block, then the element count.
struct WorkshopArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// The event sent when workshop mode starts or ends.
struct WorkshopModeEvent
{
    WorkshopModeEvent(TESObjectREFR* a_workshop, bool a_start) : workshop(a_workshop), start(a_start) {}

    NiPointer<TESObjectREFR> workshop; // 00
    bool start;                        // 08
};

// Sets a flag through a pointer for each item visited.
struct SetFlagFunctor
{
    explicit SetFlagFunctor(bool* a_flag) : flag(a_flag) {}

    bool* flag;
};

class WorkshopEventSource;

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* Workshop_spInputLayer;
extern void* Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;
extern bool Workshop_bFirstPerson;
extern bool Workshop_ExpandActiveEditRequested;
extern bool Workshop_bEnabled;
extern bool BSShaderManager_St_bEffectShaderVATSHighlight;
extern bool Workshop_bEditMode;
extern float Workshop_BuildTimer;
extern float fPlayerOutsideBuildAreaTimer;
extern WorkshopArray Workshop_MovingStackedItemsA;
extern WorkshopArray Workshop_MovingStackedWiresA;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hLastWorkshop;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_y;
extern float Workshop_PlacementItemTranslLS_z;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_z;
extern const float real_43960000;
extern char MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

bool PlayerCamera_QCameraEquals(void* manager, bool enable);
void PlayerCamera_Force1stPerson(void* manager);
void PlayerCamera_SetAllowAutoVanityMode(void* manager, bool enable);
void VatsEffectControl_Enable(void* reference, bool enable);
void BSInputEnableManager_AllocateNewLayer(void* manager, void** layer, const char* name);
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t layerIndex, uint32_t flags, bool enable, int32_t context);
void Workshop_BuildWorkShopMenuNodeTree();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& reference);
void MemoryManager_UpdateInitState(void* memoryManager, int32_t* initState);
void* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
BSExtraData* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(ExtraDataList* list, SetFlagFunctor& functor, void* data);

// Runs the flag-setting visit over an extra data list.
inline void VisitSetFlag(ExtraDataList* list, bool* flag, void* data)
{
    SetFlagFunctor functor(flag);
    ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(list, functor, data);
}
void Workshop_CopyLinkedContainerContents(TESObjectREFR* workshop);
void Workshop_CreateSharedWorkshopContainer(TESObjectREFR* workshop);
void Workshop_Budget_Initialize(TESObjectREFR* workshop);
void WorkshopMenu_ShowWorkshopMenu();
void Workshop_CalculatePowerRating(TESObjectREFR* workshop);
void Workshop_RecalculateResources(TESObjectREFR* workshop);
WorkshopEventSource* Workshop_QSource_Workshop_WorkshopModeEvent();
void BSTEventSource_Workshop_WorkshopModeEvent_Notify(WorkshopEventSource* source, const WorkshopModeEvent& event);
void Workshop_CreatePhysicsForScrappableWorkshopReferences(NiPointer<TESObjectREFR>& workshop);

void Workshop_StartWorkshop(TESObjectREFR* workbench) throw()
{
    Workshop_ExitSignaled = false;
    Workshop_AllowReentryOnExit = false;
    Workshop_BuildTimer = 0.0f;
    Workshop_ExpandActiveEditRequested = false;
    Workshop_bFirstPerson = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, false);
    PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera, false);

    if (Workshop_MovingStackedItemsA.allocator.data) {
        Workshop_MovingStackedItemsA.allocator.Deallocate();
        Workshop_MovingStackedItemsA.base.size = 0;
    }
    if (Workshop_MovingStackedWiresA.allocator.data) {
        Workshop_MovingStackedWiresA.allocator.Deallocate();
        Workshop_MovingStackedWiresA.base.size = 0;
    }

    VatsEffectControl_Enable(0, true);
    BSShaderManager_St_bEffectShaderVATSHighlight = false;

    BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &Workshop_spInputLayer, "Workshop Input Layer");
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0xFFFFFFFF, false, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x1, true, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x2, true, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x8, true, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x10, true, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x100, false, UserEvents::SENDER_MENU);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x400, true, UserEvents::SENDER_MENU);

    Workshop_hCurrentWorkshop = workbench ? workbench->GetHandle() : Workshop_hLastWorkshop;
    Workshop_BuildWorkShopMenuNodeTree();
    Workshop_hLastWorkshop = Workshop_hCurrentWorkshop;

    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    spworkshop->AddChange(0x80000000);
    spworkshop->AddChange(0x200);

    bool hasWorkshopExtra;
    {
        ExtraDataList* list = spworkshop->extraList;
        BSAutoReadLock locker(&list->lock);
        hasWorkshopExtra = BaseExtraList_HasExtra(&list->extra, kExtraType_Workshop);
    }
    if (!hasWorkshopExtra) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        BSExtraData* extra = memory ? Workshop_ExtraData_ctor(memory) : 0;
        ExtraDataList* list = spworkshop->extraList;
        BSAutoWriteLock locker(&list->lock);
        BaseExtraList_AddExtra(&list->extra, extra);
    }

    bool flag = true;
    if (Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm) {
        VisitSetFlag(spworkshop->extraList, &flag, Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm);
    }

    Workshop_CopyLinkedContainerContents(spworkshop);
    Workshop_CreateSharedWorkshopContainer(spworkshop);
    Workshop_Budget_Initialize(spworkshop);
    WorkshopMenu_ShowWorkshopMenu();
    Workshop_CalculatePowerRating(spworkshop);
    Workshop_RecalculateResources(spworkshop);

    Workshop_bEditMode = true;
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    Workshop_PlacementItemTranslLS_z = NiPoint3_ZERO_z;
    Workshop_PlacementItemTranslLS_y = real_43960000;
    Workshop_bEnabled = true;
    fPlayerOutsideBuildAreaTimer = 0.0f;

    BSTEventSource_Workshop_WorkshopModeEvent_Notify(Workshop_QSource_Workshop_WorkshopModeEvent(), WorkshopModeEvent(spworkshop, true));
    Workshop_CreatePhysicsForScrappableWorkshopReferences(spworkshop);
}
}   // namespace ns_Workshop_StartWorkshop

// @f4 0x14020a7b0  shared/misc/Workshop.cpp:12201
namespace ns_Workshop_RequestExitWorkshop {

extern bool Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void Workshop_RequestExitWorkshop(bool aAllowReentry)
{
    Workshop_ExitSignaled = true;
    Workshop_AllowReentryOnExit = aAllowReentry;
}
}   // namespace ns_Workshop_RequestExitWorkshop

// @f4 0x14020b0a0  shared/misc/Workshop.cpp:12348
namespace ns_Workshop_ToggleEditMode {
namespace Workshop {
    struct ContextData;
    void CancelActiveEdit(const ContextData& arContext) throw();
    void DestroyCurrentItem(const ContextData& arContext, bool aPreExisting) throw();
    void CreateNewReference(const ContextData& arContext, bool aPreExisting) throw();
    void ToggleEditMode(const ContextData& arContext);
}

struct PlayerCharacter {
    char pad[0xb1c];
    unsigned actorDoingPlayerCommand;
};

extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;
extern unsigned Workshop_hPlacementItem;
extern PlayerCharacter *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern bool bWorkshopShaderOutlineByDefault_uValue_str, bWorkshopForceGreenDefaultShader_uValue_str;
extern float fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str;
extern float fWorkshopShaderSolidBurstAmount_uValue_str, fWorkshopShaderOutlineBurstAmount_uValue_str, ImageSpaceEffectVatsTarget_fBurstAmount;
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float aRed, float aGreen, float aBlue) throw();
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor() throw();
extern void VatsEffectControl_Disable(bool abClearTargets) throw();

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? fWorkshopShaderOutlineBurstAmount_uValue_str : fWorkshopShaderSolidBurstAmount_uValue_str;
}
static inline void setDefaultColor() {
    if (bWorkshopForceGreenDefaultShader_uValue_str)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

// src: PC_PDB_2019 0x14020b0a0
void Workshop::ToggleEditMode(const ContextData& arContext)
{
    bool bWasPlacing = Workshop_bActiveEdit;
    Workshop_bEditMode = !Workshop_bEditMode;
    CancelActiveEdit(arContext);
    if (Workshop_bEditMode) {
        HighlightMode mode = Default;
        const unsigned& invalid = BSUntypedPointerHandle_21_5_hNull;
        if (pPlayer_2->actorDoingPlayerCommand != invalid)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        VatsEffectControl_Disable(true);
        DestroyCurrentItem(arContext, false);
        Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Workshop_hPlacementItem = !bWasPlacing ? BSUntypedPointerHandle_21_5_hNull : Workshop_hPlacementItem;
        CreateNewReference(arContext, false);
    }
}
}   // namespace ns_Workshop_ToggleEditMode

// @f4 0x14020b310  shared/misc/Workshop.cpp:13887
namespace ns_Workshop_UpdateItemPanDistance {
// Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
struct ContextData;

extern float Workshop_fItemHoldDistantSpeed_uValue_str;              // Workshop::fItemHoldDistantSpeed  // src: PDB 1.10.155
extern float Workshop_PlacementItemTranslLS;              // Workshop::PlacementItemTranslLS.x  // src: PDB 1.10.155

bool Workshop_CheckFreeMovePosition(const ContextData* arContext);  // Workshop::CheckFreeMovePosition  // src: PDB 1.10.155

void __fastcall Workshop_UpdateItemPanDistance(const ContextData* arContext, bool abLeft, float afGain) // Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
{
    float oldX = Workshop_PlacementItemTranslLS;
    float delta = Workshop_fItemHoldDistantSpeed_uValue_str;
    delta = delta * afGain;
    if (!abLeft)
        delta = -delta;
    Workshop_PlacementItemTranslLS = delta + oldX;
    if (!Workshop_CheckFreeMovePosition(arContext))
        Workshop_PlacementItemTranslLS = oldX;
}
}   // namespace ns_Workshop_UpdateItemPanDistance

// @f4 0x14020b370  shared/misc/Workshop.cpp:13901
namespace ns_Workshop_UpdateItemVerticalDistance {
extern float Workshop_fItemHoldDistantSpeed_uValue_str;
extern float Workshop_PlacementItemTranslLS_z;
bool Workshop_CheckFreeMovePosition();

void Workshop_UpdateItemVerticalDistance(void* arContext, bool abUp, float afGain) {
    float previous = Workshop_PlacementItemTranslLS_z;
    float step = Workshop_fItemHoldDistantSpeed_uValue_str * afGain;
    if (!abUp)
        step = -step;
    Workshop_PlacementItemTranslLS_z = previous + step;
    if (!Workshop_CheckFreeMovePosition())
        Workshop_PlacementItemTranslLS_z = previous;
}
}   // namespace ns_Workshop_UpdateItemVerticalDistance

// @f4 0x14020b3d0  shared/misc/Workshop.cpp:13912
namespace ns_Workshop_ResetItemLocalSpaceTransl {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_z;
extern float real_43960000;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_z;
extern float Workshop_PlacementItemTranslLS_y;

void Workshop_ResetItemLocalSpaceTransl()
{
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    Workshop_PlacementItemTranslLS_z = NiPoint3_ZERO_z;
    Workshop_PlacementItemTranslLS_y = real_43960000;
}
}   // namespace ns_Workshop_ResetItemLocalSpaceTransl

// @f4 0x14020b410  shared/misc/Workshop.cpp:13921
namespace ns_Workshop_SetAdjustmentMode {
// src: PC_PDB_2019 0x14020b410

struct TESWorldSpace;

namespace Workshop
{
struct ContextData
{
    NiPoint3 LookPos;
    NiPoint3 LookDir;
    float fZAngle;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
};

void SetAdjustmentMode(ContextData const& arContext, bool abUseAdjust);
void UpdatePlacementItemTransl(NiPoint3 const& arTransl, ContextData const& arContext);
}


struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;  // 0x20
};

extern bool Workshop_bAdjustMode;    // adjustment mode flag
extern void* Workshop_hPlacementItem;   // handle of the reference being grabbed
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, void** appOut);
extern "C" void CalcPreferredGrabPtWS(TESObjectREFR* apRef, NiPoint3* apOut);

// Stores the adjustment mode, then moves the placement item to the preferred grab point of the grabbed reference.
void Workshop::SetAdjustmentMode(Workshop::ContextData const& arContext, bool abUseAdjust)
{
    Workshop_bAdjustMode = abUseAdjust;

    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, (void**)&spref);
    TESObjectREFR* ref = spref;
    if (ref)
    {
        NiPoint3 grabPtWS;
        CalcPreferredGrabPtWS(ref, &grabPtWS);
        Workshop::UpdatePlacementItemTransl(grabPtWS, arContext);
        ref->handleRef.DecRefCount();
    }
}
}   // namespace ns_Workshop_SetAdjustmentMode

// @f4 0x14020b490  shared/misc/Workshop.cpp:14011
namespace ns_Workshop_CanGoDown {
extern uint16_t Workshop_uiCurrentRow;

// Reasoned: whether the global 16-bit counter is nonzero.
bool Workshop_CanGoDown()
{
    return Workshop_uiCurrentRow > 0;
}
}   // namespace ns_Workshop_CanGoDown

// @f4 0x14020b4b0  shared/misc/Workshop.cpp:14012
namespace ns_Workshop_CanGoUp {
uint64_t Workshop_GetSelectedWorkshopMenuNode(uint32_t, uint64_t);

extern uint16_t Workshop_uiCurrentRow;

bool Workshop_CanGoUp()
{
    uint32_t uicolumn;
    const uint16_t value1 = Workshop_uiCurrentRow;
    uicolumn = 0;
    const uint64_t callResult1 = Workshop_GetSelectedWorkshopMenuNode((static_cast<uint32_t>(value1) + 1), reinterpret_cast<uintptr_t>(&uicolumn));
    return callResult1 != 0;
}
}   // namespace ns_Workshop_CanGoUp

// @f4 0x14020b4f0  shared/misc/Workshop.cpp:14013
namespace ns_Workshop_CanGoLeft {
extern "C" uint16_t Workshop_uiCurrentRow;
extern "C" void* Workshop_GetSelectedWorkshopMenuNode(uint32_t id, uint32_t* out);

extern "C" bool Workshop_CanGoLeft()
{
    uint32_t uicolumn = 0;
    void* result = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &uicolumn);
    if (result != nullptr && uicolumn > 0) {
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_CanGoLeft

// @f4 0x14020b530  shared/misc/Workshop.cpp:14014
namespace ns_Workshop_CanGoRight {
struct Local8;
struct Result0;
struct Type2_8;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x20];
	unsigned int u20;
};

extern unsigned short Workshop_uiCurrentRow;
Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned int, void*);

unsigned char Workshop_CanGoRight()
{
	Local8 uicolumn;
	unsigned int v0 = Workshop_uiCurrentRow;
	uicolumn.u0 = 0;
	Result0* selectedWorkshopMenuNode = Workshop_GetSelectedWorkshopMenuNode(v0, &uicolumn);
	if (selectedWorkshopMenuNode)
	{
	Type2_8* v1 = selectedWorkshopMenuNode->p8;
	if (uicolumn.u0 < (selectedWorkshopMenuNode->p8->u20 - 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Workshop_CanGoRight

// @f4 0x14020b580  shared/misc/Workshop.cpp:14024
namespace ns_Workshop_ChangeFocusedRowSelection {
class TESObjectCELL;

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout for the cell field used here.
struct ContextData {
    uint8_t pad00[0x20];
    TESObjectCELL* pCell;  // 0x20
};

// src: PC_PDB_2019 (class name). Reasoned layout for parent, children array, count, and selection flag.
class WorkshopMenuNode {
public:
    uint8_t pad00[0x08];
    WorkshopMenuNode* pParent;     // 0x08
    WorkshopMenuNode** pChildren;  // 0x10
    uint8_t pad18[0x08];
    uint32_t uiChildCount;         // 0x20
    uint8_t pad24[0x24];
    bool bSelected;                // 0x48
};

// src: PC_PDB_2019 (class and member names).
class PlacementItemData {
public:
    void Clear();
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
bool GetAvailableCount(unsigned int& aruiCount, unsigned int auiRow, unsigned int auiIndex);
void CreateNewReference(const ContextData& arContext, bool abForce);
bool CanScrapPlacementRef(bool abCheck);
void ChangeVATSShaderBasedOnNewSelection(TESObjectCELL* apCell);

} // namespace Workshop

extern uint16_t Workshop_uiCurrentRow;                       // currently focused workshop menu row
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;    // active placement item data
extern bool Workshop_bEditMode;                           // suppresses automatic reference creation when set
extern uint32_t BSUntypedPointerHandle_21_5_hNull;                       // invalid ObjectRefHandle sentinel
extern uint32_t Workshop_hPlacementItem;                       // current placement reference handle

namespace Workshop {

// Moves selection left or right within the focused workshop row and updates the preview reference and VATS shader.
bool ChangeFocusedRowSelection(bool aRight, const ContextData& arContext)
{
    bool bChanged = false;
    unsigned int uiIndex = 0;
    WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiIndex);
    if (pNode) {
        if ((!aRight && uiIndex < pNode->pParent->uiChildCount - 1) || (aRight && 0 != uiIndex)) {
            bChanged = true;
            unsigned int uiNewIndex = uiIndex + (aRight ? -1 : 1);
            pNode->bSelected = false;
            pNode->pParent->pChildren[uiNewIndex]->bSelected = true;

            Workshop_CurrentPlacementItemData.Clear();

            uiIndex = 0;
            bool bHasAvailable = GetAvailableCount(uiIndex, Workshop_uiCurrentRow, uiNewIndex) && uiIndex > 0;
            if (!Workshop_bEditMode && bHasAvailable) {
                CreateNewReference(arContext, false);
            }

            if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull && (bHasAvailable || !CanScrapPlacementRef(true))) {
                ChangeVATSShaderBasedOnNewSelection(arContext.pCell);
            }
        }
    }

    return bChanged;
}

} // namespace Workshop
}   // namespace ns_Workshop_ChangeFocusedRowSelection

// @f4 0x14020b690  shared/misc/Workshop.cpp:14060
namespace ns_Workshop_HasActiveEditItem {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint8_t Workshop_bActiveEdit;
extern uint32_t Workshop_hPlacementItem;

bool Workshop_HasActiveEditItem()
{
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull) {
        if (Workshop_bActiveEdit != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_HasActiveEditItem

// @f4 0x14020b6c0  shared/misc/Workshop.cpp:14076
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int BSUntypedPointerHandle_21_5_hNull;
    extern int Workshop_hPlacementItem;
}

bool CountersDiffer()
{
    return Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull;
}

// @f4 0x14020cc70  shared/misc/Workshop.cpp:14149
namespace ns_Workshop_CanPlaceItem {
class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();

    uint32_t m_uiRefCount;      // 0x08
};

struct Entry
{
    char pad[0x20];
    NiRefObject object;     // 0x20
};

extern char Workshop_hPlacementItem;
extern uint8_t Workshop_ExternalPlacementStatus;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* table, Entry** result) throw();

struct Ptr
{
    Ptr() throw() : entry(0) {}
    ~Ptr() throw()
    {
        if (entry)
        {
            NiRefObject* object = &entry->object;
            if (((_InterlockedExchangeAdd((long*)&object->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
                object->Destroy();
        }
    }
    Entry* entry;
};

bool Workshop_CanPlaceItem()
{
    Ptr spcurrentItem;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spcurrentItem.entry);
    bool result = false;
    if (spcurrentItem.entry)
        result = Workshop_ExternalPlacementStatus == 1;
    return result;
}
}   // namespace ns_Workshop_CanPlaceItem

// @f4 0x14020cce0  shared/misc/Workshop.cpp:12989
namespace ns_Workshop_DestroyCurrentItem {
extern "C" void Workshop_PlacementItemData_Clear(void* self);
extern "C" void VatsEffectControl_Disable(char flag);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void Workshop_FindAndRemoveHolotapeFromTerminal(void* self);
extern "C" void Workshop_DestroyItem(void* self, void* a, uint8_t b, uint32_t c, uint8_t d);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" uint8_t Workshop_CurrentPlacementItemData;

extern "C" void Workshop_DestroyCurrentItem(void* arContext, bool aPreExisting)
{
    Workshop_PlacementItemData_Clear(&Workshop_CurrentPlacementItemData);
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull) {
        VatsEffectControl_Disable(1);
        void* spref = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &spref);
        void* ptr = spref;
        if (ptr != nullptr) {
            Workshop_FindAndRemoveHolotapeFromTerminal(ptr);
            Workshop_DestroyItem(arContext, &spref, aPreExisting, 0, 0);
            Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_Workshop_DestroyCurrentItem

// @f4 0x14020d7f0  shared/misc/Workshop.cpp:13943
namespace ns_Workshop_GetAvailableCount {
struct BSHandleRefObject {
    void* vtable;
    volatile long m_uiRefCount;
};

struct WorkshopMenuNode;

struct WorkshopMenuNode {
    char pad0[8];                        // +0x00
    WorkshopMenuNode* pParent;          // +0x08
    WorkshopMenuNode** ChildA_pBuffer;  // +0x10
    char pad18[8];                      // +0x18
    uint32_t ChildA_iSize;              // +0x20
    char pad24[4];                      // +0x24
    TESCondition* pRecipe;              // +0x28
};

struct BSPointerHandleSmartPointer {
    TESObjectREFR* m_pObject;
};


extern "C" WorkshopMenuNode Workshop_WireNode;  // Workshop::WireNode
extern "C" __int64 Workshop_hCurrentWorkshop;            // Workshop::hCurrentWorkshop
extern "C" TESObjectREFR* pPlayer_2;     // pPlayer.m_pObject

WorkshopMenuNode* Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int* auiColumn);
unsigned int Workshop_GetBuildCount(WorkshopMenuNode* pNode, unsigned int* storedCount);
char TESCondition_IsTrue_TESObjectREFR(void* pConditions, void* pSubject, void* pTarget);
char PlayerCharacter_IsGodMode();
char Workshop_FreeBuild();
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* pHandle, BSPointerHandleSmartPointer* pSmartPtr);

bool Workshop_GetAvailableCount(unsigned int* auiTotalAvailable, unsigned int auiRow, unsigned int auiColumn)  // src: PC_PDB_2019 0x14020d7f0
{
    unsigned int uicolumn = auiColumn;
    WorkshopMenuNode* pSelected = Workshop_GetSelectedWorkshopMenuNode(auiRow, &uicolumn);
    if (pSelected == &Workshop_WireNode) {
        *auiTotalAvailable = 999;
        return true;
    }
    if (pSelected == nullptr)
        return false;
    WorkshopMenuNode* pParent = pSelected->pParent;
    if (auiColumn >= pParent->ChildA_iSize)
        return false;
    WorkshopMenuNode* pChild = pParent->ChildA_pBuffer[auiColumn];
    if (pChild == nullptr || pChild->pRecipe == nullptr)
        return false;
    unsigned int storedCount = 0;
    unsigned int BuildCount = Workshop_GetBuildCount(pChild, &storedCount);
    *auiTotalAvailable = BuildCount;
    if (storedCount == 0) {
        void* pConditions = (reinterpret_cast<uint8_t*>(pChild->pRecipe) + 0x58);
        if (!TESCondition_IsTrue_TESObjectREFR(pConditions, pPlayer_2, pPlayer_2)) {
            *auiTotalAvailable = 0;
        }
    }
    BSPointerHandleSmartPointer spworkshop;
    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hCurrentWorkshop, &spworkshop);
    if (PlayerCharacter_IsGodMode() || Workshop_FreeBuild()) {
        *auiTotalAvailable = 999;
    }
    if (spworkshop.m_pObject == nullptr)
        return true;
    BSHandleRefObject* pRefObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(spworkshop.m_pObject) + 0x20);
    long refCount = _InterlockedDecrement(&pRefObj->m_uiRefCount);
    if ((refCount & 0x3FF) != 0)
        return true;
    void** pVtable = reinterpret_cast<void**>(pRefObj->vtable);
    typedef void (__fastcall* DeleteThisFn)(void*);
    DeleteThisFn pDeleteThis = reinterpret_cast<DeleteThisFn>(pVtable[1]);
    pDeleteThis(pRefObj);
    return true;
}
}   // namespace ns_Workshop_GetAvailableCount

// @f4 0x14020d930  shared/misc/Workshop.cpp:8898
namespace ns_Workshop_UpdateAttachedSplines {
// addr: 0x14020d930
// src: reasoned structure

struct Owner;
struct List;

// A 32-bit handle value.
struct Handle {
    uint32_t value;
};

struct TESObjectREFR {
    char unknown000[0x100];
    List* spExtraList;
};

// Arguments and result for the visit.
struct Pack {
    Owner* owner;
    Handle id;
    bool result;
};

Handle* TESObjectREFR_GetHandle(TESObjectREFR* source, Handle* out);
void ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc(List* list, Pack* pack);

// Visits the source's list with its handle; returns the visit result.
bool Workshop_UpdateAttachedSplines(Owner* owner, TESObjectREFR* apRef)
{
    Handle handle;
    Handle h = *TESObjectREFR_GetHandle(apRef, &handle);
    Pack func = { owner, h, true };
    ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc(apRef->spExtraList, &func);
    return func.result;
}
}   // namespace ns_Workshop_UpdateAttachedSplines

// @f4 0x14020d990  shared/misc/Workshop.cpp:13011
namespace ns_Workshop_SetFurnitureUsed {
extern "C" bool TESObjectREFR_IsFurniture(void* self);
extern "C" void TESObjectREFR_FreeUpAllMarkers(void* self);
extern "C" void* TESObjectREFR_GetOriginalObjectReference(const void* self);
extern "C" void TESObjectREFR_SetMarkerUsed(void* self, uint32_t index, void* a, uint8_t b, uint8_t c);
extern "C" void* pPlayer_2;

class TESBoundObject;
struct TESObjectREFR {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
    uint8_t unk1b[0xc5];
    void* data_pObjectReference;
};

struct Sub {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" void Workshop_SetFurnitureUsed(TESObjectREFR& arFurniture, bool aUsed)
{
    if (!TESObjectREFR_IsFurniture(&arFurniture)) {
        return;
    }
    TESObjectREFR_FreeUpAllMarkers(&arFurniture);
    uint32_t i = 0;
    void* resolved = (arFurniture.cFormType == 0x41) ? &arFurniture : nullptr;
    Sub* sub;
    if (resolved != nullptr) {
        sub = static_cast<Sub*>(TESObjectREFR_GetOriginalObjectReference(&arFurniture));
    } else {
        sub = static_cast<Sub*>(arFurniture.data_pObjectReference);
    }
    if (sub->unk198 > 0) {
        do {
            void* r8 = pPlayer_2;
            TESObjectREFR_SetMarkerUsed(&arFurniture, i, r8, aUsed, 1);
            ++i;
        } while (i < sub->unk198);
    }
}
}   // namespace ns_Workshop_SetFurnitureUsed

// @f4 0x14020e120  shared/misc/Workshop.cpp:5687
uint64_t TESObjectREFR_CopyInventoryList(uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t Workshop_lambda_02b4f902_operator_call(uint64_t self, uint64_t arspRef)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspRef);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    TESObjectREFR_CopyInventoryList(value1, value3, 0, 1);
    return 1;
}

// @f4 0x14020e150  shared/misc/Workshop.cpp:5702
namespace ns_Workshop_CreateSharedWorkshopContainer {
struct Object;
struct TESObjectREFR;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void* SetObjectReference(void*);
};

class TESBoundObject;
struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    TESBoundObject* data_pObjectReference; // +0xe0
    void Workshop_CreateSharedWorkshopContainer();
};

struct Object3
{
    int m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern uint32_t Workshop_hSharedWorkshopContainer;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESForm_SetTemporary(Object*);
void Workshop_RefillSharedWorkshopContainer(int);
Object* TESObjectREFR_ctor(void*);
Object3* TESObjectREFR_GetHandle(Object*, void*);
void* MemoryManager_Allocate(void*, int32_t, int, bool);
void* MemoryManager_UpdateInitState(void*, void*);

void TESObjectREFR::Workshop_CreateSharedWorkshopContainer()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x110, 0x10, 1);
    Object* value5;
    if (result2)
    {
        value5 = (TESObjectREFR_ctor(result2));
    }
    else
    {
        value5 = 0;
    }
    TESForm_SetTemporary(value5);
    value5->SetObjectReference(this->data_pObjectReference);
    Object3* __restrict result6;
    {
        __int64 tmp;
        result6 = (Object3*)(TESObjectREFR_GetHandle(value5, &tmp));
    }
    Workshop_hSharedWorkshopContainer = result6->m0;
    auto t1 = result6->m0;
    Workshop_RefillSharedWorkshopContainer(t1);
}
}   // namespace ns_Workshop_CreateSharedWorkshopContainer

// @f4 0x14020e260  shared/misc/Workshop.cpp:5744
namespace ns_Workshop_ItemHasScrapComponents {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSComponent: its scrap item at 0x98)
class BGSComponent : public TESForm
{
public:
    char cData2[0x98 - 0x1b];
    TESForm* pScrapItem;
};

// A component and its count.  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, 16 bytes)
struct ComponentEntry
{
    TESForm* pComponent;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (TESObjectMISC: its components at 0x158)
class TESObjectMISC : public TESForm
{
public:
    char cData2[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

// src: PC_PDB_2019 (TESObjectREFR: data.objectReference at 0xe0)
class TESObjectREFR
{
public:
    char cData[0xe0];
    TESForm* pObjectReference;
};

// The lambda of ItemHasScrapComponents: notes a component that can be scrapped into an item.
struct HasScrapComponentFunctor
{
    explicit HasScrapComponentFunctor(bool& arbResult) : rbResult(arbResult) {}
    HasScrapComponentFunctor(const HasScrapComponentFunctor& arOther) : rbResult(arOther.rbResult) {}

    BSContainer::ForEachResult operator()(const ComponentEntry& arEntry) const
    {
        const TESForm* pComponent = arEntry.pComponent;
        if (pComponent->cFormType == 8 && static_cast<const BGSComponent*>(pComponent)->pScrapItem)
            rbResult = true;
        return BSContainer::Continue;
    }

    bool& rbResult;
};

namespace Workshop
{
    bool ItemHasScrapComponents(const TESObjectREFR& arRef);
}

// Whether the reference's base object is a misc object with a component that scraps into an item.
// src: PC_PDB_2019 0x14020e260
bool Workshop::ItemHasScrapComponents(const TESObjectREFR& arRef)
{
    bool result = false;
    TESForm* pBase = arRef.pObjectReference;
    TESObjectMISC* pMisc = pBase && pBase->cFormType == 0x23 ? static_cast<TESObjectMISC*>(pBase) : 0;
    if (pMisc)
    {
        BSTArray<ComponentEntry>* pComponents = pMisc->pComponents;
        if (pComponents)
            pComponents->ForEach(HasScrapComponentFunctor(result));
    }
    return result;
}
}   // namespace ns_Workshop_ItemHasScrapComponents

// @f4 0x14020e2e0  shared/misc/Workshop.cpp:5757
void* Workshop_lambda_aef25697_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14020e2f0  shared/misc/Workshop.cpp:5753
bool Workshop_lambda_aef25697_operator_call(uint64_t self, uint64_t apComponent)
{
    if (!(apComponent == 0)) {
        const uint64_t value51 = *reinterpret_cast<const uint64_t*>(apComponent + 0x98);
        if (!(value51 == 0)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self);
            *reinterpret_cast<uint8_t*>(value151) = 1;
        }
    }
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value211);
    return value261 == static_cast<uint8_t>(0);
}

// @f4 0x14020e320  shared/misc/Workshop.cpp:5797
namespace ns_Workshop_QueueResourceRecalculation {

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct HandleArray
{
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

uint32_t AddUnique_BSPointerHandle_TESObjectREFR(HandleArray& arArray, const BSPointerHandle<TESObjectREFR>& arHandle);

extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern HandleArray Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

namespace Workshop {
void QueueResourceRecalculation(TESObjectREFR& arWorkshop);

// src: PC_PDB_2019 0x14020e320
void QueueResourceRecalculation(TESObjectREFR& arWorkshop)
{
    Workshop_RecalculateResourcesALock.LockForWrite();
    if (Workshop_RecalculateResourcesA.uiSize == 0)
        Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
    AddUnique_BSPointerHandle_TESObjectREFR(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
    Workshop_RecalculateResourcesALock.UnlockWrite();
}
}
}   // namespace ns_Workshop_QueueResourceRecalculation

// @f4 0x14020e4d0  shared/misc/Workshop.cpp:5846
namespace ns_Workshop_ItemCanBeMoved {
// Minimal game layouts used by this function.  src: PDB 1.10.155
struct TESBoundObject {
    char pad[0x14];
    unsigned int formID; // 0x14
};

struct OBJ_REFR {
    char pad[0x20];
    TESBoundObject* pObjectReference; // 0x20
};

class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char cFormType; // 0x1a
    char pad1[0xa5];
    OBJ_REFR data; // 0xc0
};

// A hash-table entry: the key and the next entry in the bucket chain.
struct ScatterEntry {
    unsigned int key; // 0x00
    char pad[4];
    ScatterEntry* next; // 0x08
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, unsigned int value, unsigned int seed);
}

void* ResolveExtraOrBaseReferenceData(const void* reference);

extern "C" unsigned Workshop_ScrappableItemsMap_uiSize;
extern "C" unsigned __int64 Workshop_ScrappableItemsMap_pTerminator;
extern "C" unsigned __int64 Workshop_ScrappableItemsMap_pTable;
extern "C" unsigned Workshop_BuildableItemsMap_uiSize;
extern "C" unsigned __int64 Workshop_BuildableItemsMap_pTerminator;
extern "C" unsigned __int64 Workshop_BuildableItemsMap_pTable;

namespace Workshop {

bool ItemHasScrapComponents(const TESObjectREFR& arItem);

static __forceinline bool InScrappableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(Workshop_ScrappableItemsMap_pTable);
    ScatterEntry* entry = table ? &table[hash & (Workshop_ScrappableItemsMap_uiSize - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(Workshop_ScrappableItemsMap_pTerminator);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

static __forceinline bool InBuildableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(Workshop_BuildableItemsMap_pTable);
    ScatterEntry* entry = table ? &table[hash & (Workshop_BuildableItemsMap_uiSize - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(Workshop_BuildableItemsMap_pTerminator);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

bool ItemCanBeMoved(TESObjectREFR& arItem) // src: PC_PDB_2019 0x14020e4d0
{
    TESObjectREFR* ref = (arItem.cFormType == 0x41) ? &arItem : nullptr;

    TESBoundObject* original = ref ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(&arItem))
                                   : arItem.data.pObjectReference;

    unsigned int formID = original->formID;

    return InScrappableMap(formID) || InBuildableMap(formID) || ItemHasScrapComponents(arItem);
}

} // namespace Workshop
}   // namespace ns_Workshop_ItemCanBeMoved

// @f4 0x14020eaa0  shared/misc/Workshop.cpp:5960
namespace ns_Workshop_IsMovingStackedItem {
template <uint32_t Bits, uint32_t Mask>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct StackedItemData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint32_t itemHandle;
    uint32_t field64;
    uint64_t field68;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern StackedItemData* Workshop_MovingStackedItemsA;
extern uint32_t Workshop_MovingStackedItemsA_iSize;

static inline bool EqualHandle(RefHandle handle, uint32_t itemHandle)
{
    return itemHandle == (&handle.handle.handle)[0];
}

static inline uint32_t FindStackedItem(const RefHandle& arHandle)
{
    uint32_t count = Workshop_MovingStackedItemsA_iSize;
    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFFu; ++i) {
        if (EqualHandle(arHandle, Workshop_MovingStackedItemsA[i].itemHandle)) {
            index = i;
        }
    }
    return index;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020eaa0
bool IsMovingStackedItem(TESObjectREFR& arItem)
{
    return FindStackedItem(arItem.GetHandle()) < 0xFFFFFFFFu;
}
}
}   // namespace ns_Workshop_IsMovingStackedItem

// @f4 0x14020eb00  shared/misc/Workshop.cpp:5970
namespace ns_Workshop_ClearMovingStackedItems {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Element;

extern BSTArray<Element*> Workshop_MovingStackedItemsA;

// Frees the global array's block at shutdown.
void Workshop_ClearMovingStackedItems()
{
    if (Workshop_MovingStackedItemsA.data) {
        Workshop_MovingStackedItemsA.Deallocate();
        Workshop_MovingStackedItemsA.size = 0;
    }
}
}   // namespace ns_Workshop_ClearMovingStackedItems

// @f4 0x14020ecf0  shared/misc/Workshop.cpp:6010
namespace ns_Workshop_CommitMovingStackedItems {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class NiTransform {
public:
  __declspec(align(16)) float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  char data[0x18];
};

class ExtraDataList {
public:
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList* spExtraList;
  bool HasGameFlag(unsigned bit) const {
    unsigned char flags = static_cast<unsigned char>(sInGameFormFlags >> bit);
    return (flags & 1) != 0;
  }
  void GetTransform(NiTransform&) const;
  void RegisterWithPrecomputedVisibility() const;
  void StoreRefAttachNodeInitialPosition();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T& object) : ptr(&object) { _InterlockedIncrement(&object.refCount); }
  void ReleaseHeld() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  T* begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return first;
  }
  T* end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  NiTransform childTransform;
  RefHandle hItem;
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern HeapArray<RefHandle> Workshop_MovingStackedWiresA;
class Actor : public TESObjectREFR {};
class DynamicNavmesh {
public:
  void UpdateNavmeshTransformsForObject(const TESObjectREFR* const, const NiTransform&, unsigned char);
};
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
namespace Workshop {
struct ContextData;
class ExtraData : public BSExtraData {};
void MakeReferenceStatic(TESObjectREFR&);
void SetFurnitureUsed(TESObjectREFR&, bool);
unsigned char GetNavmeshLayer(TESObjectREFR* const);
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spItem;
  ItemMovedEvent(TESObjectREFR& workshop, TESObjectREFR& item) : spWorkshop(workshop), spItem(item) {}
};
}
template<class T> class BSTEventSource {
public:
  void Notify(const T&);
};
namespace Workshop {
template<class T> BSTEventSource<T>& QSource();
}
namespace PowerUtils { void UpdateMovingWirelessItem(TESObjectREFR&, Workshop::ExtraData&); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData*, TESObjectREFR&); }
extern void Workshop_DestroyItem(const Workshop::ContextData&, NiPointer<TESObjectREFR>&, bool, bool, bool);
namespace Workshop {
// src: PC_PDB_2019 0x14020ecf0
void CommitMovingStackedItems(const ContextData& arContext, TESObjectREFR& arWorkshop) {
  ExtraData* extra = static_cast<ExtraData*>(arWorkshop.spExtraList->GetByType(0xbf));
  for (BSTArrayIterator<MovingStackedItem> cursor(Workshop_MovingStackedItemsA.begin()), end(Workshop_MovingStackedItemsA.end()); cursor != end; ++cursor) {
    MovingStackedItem& item = *cursor;
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      TESObjectREFR* ref = spitemRef.ptr;
      MakeReferenceStatic(*ref);
      SetFurnitureUsed(*ref, false);
      Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
      if (!actor) {
        NiTransform parentXF;
        ref->GetTransform(parentXF);
        DynamicNavmesh* navmesh = BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
        navmesh->UpdateNavmeshTransformsForObject(ref, parentXF, GetNavmeshLayer(ref));
      }
      ref->RegisterWithPrecomputedVisibility();
      if (ref->HasGameFlag(2))
        ref->StoreRefAttachNodeInitialPosition();
      {
        ItemMovedEvent event(arWorkshop, *spitemRef);
        QSource<ItemMovedEvent>().Notify(event);
        event.spItem.ReleaseHeld();
        event.spWorkshop.ReleaseHeld();
      }
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(*spitemRef, *extra);
      spitemRef.ReleaseHeld();
    }
  }
  Workshop_MovingStackedItemsA.Clear();
  for (BSTArrayIterator<RefHandle> cursor(Workshop_MovingStackedWiresA.begin()), end(Workshop_MovingStackedWiresA.end()); cursor != end; ++cursor) {
    RefHandle& handle = *cursor;
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    TESObjectREFR* spline = spitem.ptr;
    if (spline) {
      spline->Enable(true);
      if (!SplineUtils::UpdateSpline(&arContext, *spline))
        Workshop_DestroyItem(arContext, spitem, true, false, true);
      spline->Release();
    }
  }
  Workshop_MovingStackedWiresA.Clear();
}
}
}   // namespace ns_Workshop_CommitMovingStackedItems

// @f4 0x1402100f0  shared/misc/Workshop.cpp:6300
namespace ns_Workshop_IsMovingItem {
extern "C" uint8_t Workshop_bEnabled;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" bool Workshop_IsWorkshopItem();
extern "C" uint32_t* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" bool Workshop_IsMovingStackedItem(void* self);

extern "C" bool Workshop_IsMovingItem(void* arItem)
{
    uint32_t tmp;
    if (Workshop_bEnabled == 0) {
        goto fail;
    }
    if (!Workshop_IsWorkshopItem()) {
        goto fail;
    }
    if (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull) {
        goto fail;
    }
    {
        uint32_t* p = TESObjectREFR_GetHandle(arItem, &tmp);
        if (*p != Workshop_hPlacementItem) {
            if (!Workshop_IsMovingStackedItem(arItem)) {
                goto fail;
            }
        }
    }
    return true;
fail:
    return false;
}
}   // namespace ns_Workshop_IsMovingItem

// @f4 0x140210160  shared/misc/Workshop.cpp:6320
namespace ns_Workshop_IsInteractionBlocked {
struct Interface
{
    virtual void unknown000();
    virtual bool GetFormComponentType(void* pointer, uint32_t value);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* Workshop_WorkshopBlockInteractionKeyword_pForm;

bool Workshop_IsInteractionBlocked(TESObjectREFR* arRefr)
{
    void* pointer = Workshop_WorkshopBlockInteractionKeyword_pForm;
    if (pointer != NULL && arRefr->unknown050.GetFormComponentType(pointer, 0))
        return true;
    return false;
}
}   // namespace ns_Workshop_IsInteractionBlocked

// @f4 0x1402101a0  shared/misc/Workshop.cpp:6330
namespace ns_Workshop_HasEnoughBeds {
// What a rate is asked about. Only pointers to it are passed around and nothing here reads
// through them, so it stays opaque.
struct RateSubject;

// The part of the object that answers for a subject, reached through its own vtable; the slot
// at +0x18 is the one asked for a rate. The three slots above it are not called here (Q5).
struct RateConsumer
{
    virtual void slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float rate(RateSubject* subject); // +0x18
};

// The object this runs for, with that part at +0x58.
struct TESObjectREFR
{
    uint8_t gap00[0x58];  // +0x00
    RateConsumer consumer; // +0x58
};

// The shared object the accessor underneath hands back; the subject it currently works for is
// at +0x370, and only that field is read here (Q5).
struct RateService
{
    uint8_t gap00[0x370]; // +0x00
    RateSubject* subject; // +0x370
};

// The shared service, waiting while another thread is still building it.
extern RateService* BSTSingletonImplicit_ActorValue_QInstance();

// The two subjects weighed against the service's own; either can be unset.
extern RateSubject* WorkshopPopulation_DO_pForm;
extern RateSubject* WorkshopPopulationNoBed_DO_pForm;

// Whether the service's own subject is at least as good as the difference between the first
// of the two subjects and the second. Without the first subject there is nothing to compare,
// and without a difference - which needs the second subject to be set at all - there is
// nothing to clear, so both cases are satisfied.
bool Workshop_HasEnoughBeds(TESObjectREFR* arWorkshop)
{
    RateService* service = BSTSingletonImplicit_ActorValue_QInstance();
    float own = arWorkshop->consumer.rate(service->subject);

    if (WorkshopPopulation_DO_pForm != 0) {
        float difference = arWorkshop->consumer.rate(WorkshopPopulation_DO_pForm);
        if (WorkshopPopulationNoBed_DO_pForm != 0) {
            difference -= arWorkshop->consumer.rate(WorkshopPopulationNoBed_DO_pForm);
        }

        if (difference > 0.0f) {
            return own >= difference;
        }
    }
    return true;
}
}   // namespace ns_Workshop_HasEnoughBeds

// @f4 0x140210240  shared/misc/Workshop.cpp:6355
namespace ns_Workshop_HandleTurretLifeStateChange {
class Actor;
class ActorValueInfo;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESFileArray;
class TESForm {
public:
  void **methods;
  TESFileArray* pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ActorValueInfo : public TESForm {
public:
  char infoData[0x14c];
  unsigned int uFlags;
  bool GetFlag(unsigned int auMask) const { return (uFlags & auMask) != 0; }
  int eAVType;
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
};
class TESObjectREFR : public TESForm {
public:
  char refBases[0x38];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool IsImmobile() const throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};

class TESDataHandler {
public:
  char earlierArrays[0x998];
  BSTArray<ActorValueInfo *> actorValueInfos;
};


template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue) throw();

extern BGSKeyword *Workshop_WorkshopItemKeyword_pForm;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern BSTArray<BSPointerHandle<TESObjectREFR> > Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

struct TurretLifeStateFunctor {
  TESObjectREFR &rTurret;
  bool &rDestroyed;
};
extern int Workshop_lambda_fda6ddcd_operator_call(TurretLifeStateFunctor *self, ActorValueInfo *apInfo) throw();

namespace Workshop {
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

template <class F> static inline void ForEachResourceValue(F &arFunctor) {
  BSTArray<ActorValueInfo *> &rInfos = BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValueInfos;
  for (ActorValueInfo **pIter = rInfos.begin(), **pEnd = rInfos.end(); pIter != pEnd; ++pIter) {
    ActorValueInfo *pInfo = *pIter;
    if (pInfo && pInfo->eAVType == 9 && !pInfo->GetFlag(2)) {
      if (!Workshop_lambda_fda6ddcd_operator_call(&arFunctor, pInfo))
        break;
    }
  }
}

// src: PC_PDB_2019 0x140210240
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) {
  Actor *pActor = AsActor(&arTurret);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arTurret)) {
    TESObjectREFR *pWorkshop = arTurret.pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
    if (pWorkshop) {
      const Actor *pTurret = IsTurret(&arTurret);
      bool destroyed = pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f);
      TurretLifeStateFunctor functor = {arTurret, destroyed};
      ForEachResourceValue(functor);
      Workshop_RecalculateResourcesALock.LockForWrite();
      if (!Workshop_RecalculateResourcesA.size)
        Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
      AddUnique(Workshop_RecalculateResourcesA, pWorkshop->GetHandle());
      Workshop_RecalculateResourcesALock.UnlockWrite();
    }
  }
}
} // namespace Workshop
}   // namespace ns_Workshop_HandleTurretLifeStateChange

// @f4 0x140210750  shared/misc/Workshop.cpp:6486
namespace ns_Workshop_SetSnapInfo {
extern uint32_t Workshop_hSnappedReference;
uint32_t* TESObjectREFR_GetHandle(void*, void*);

void Workshop_SetSnapInfo(void* arSnappedRef, void* arspSnappedToPoint, void* arspSnappedFromPoint)
{
    uint32_t d;
    Workshop_hSnappedReference = *TESObjectREFR_GetHandle(arSnappedRef, &d);
}
}   // namespace ns_Workshop_SetSnapInfo

// @f4 0x1402107a0  shared/misc/Workshop.cpp:6509
namespace ns_Workshop_GetPlayerInPlayableArea {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool Workshop_IsReferenceWithinBuildableArea(void* self, void* arg);
extern "C" void* Workshop_hLastWorkshop;
extern "C" void* pPlayer_2;

extern "C" bool Workshop_GetPlayerInPlayableArea()
{
    void* spworkshopRef = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hLastWorkshop, &spworkshopRef);
    void* ptr = spworkshopRef;
    if (ptr != nullptr) {
        bool r = Workshop_IsReferenceWithinBuildableArea(ptr, pPlayer_2);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace ns_Workshop_GetPlayerInPlayableArea

// @f4 0x140210950  shared/misc/Workshop.cpp:6665
namespace ns_Workshop_lambda_4ff8b408_operator_call {
// src: reasoned name unknown; kept as the placeholder.

class ActorValueInfo;

// The actor value interface of an actor.
class TESObjectREFR {
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void SetValue(ActorValueInfo* apInfo, float afValue);
    virtual void V05(); virtual void V06();
    virtual float GetModifier(int aiModifier, ActorValueInfo* apInfo);
    virtual void ModValue(ActorValueInfo* apInfo, float afDelta);
};

struct Actor {
    uint8_t unk00[0x58];
    TESObjectREFR ValueOwner;
};

// Clears one actor value on the actor: removes its damage modifier, then zeroes it. Always continues.
struct ResetValue {
    Actor* pActor;

    uint32_t Workshop_lambda_4ff8b408_operator_call(ActorValueInfo* apInfo);
};

uint32_t ResetValue::Workshop_lambda_4ff8b408_operator_call(ActorValueInfo* arInfo)
{
    pActor->ValueOwner.ModValue(arInfo, -pActor->ValueOwner.GetModifier(2, arInfo));
    pActor->ValueOwner.SetValue(arInfo, 0.0f);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_4ff8b408_operator_call

// @f4 0x1402109f0  shared/misc/Workshop.cpp:6695
namespace ns_Workshop_lambda_b936e10c_operator_call {
struct TESBoundObject;
struct BGSKeyword;
struct BGSKeywordForm;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stacks;
};

struct KeywordCounts
{
    const BGSKeyword* const* primaryKeyword;
    uint32_t* primaryCount;
    const BGSKeyword* const* secondaryKeyword;
    uint32_t* secondaryCount;
};

struct StackKeywordVisitor
{
    BGSKeywordForm** keywordForm;
    KeywordCounts counts;
};

BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordForm(TESBoundObject* object);
uint32_t BGSInventoryItem_ForEachStack_lambda_2a35e3c5(InventoryItem* item, StackKeywordVisitor* visitor);

uint32_t Workshop_lambda_b936e10c_operator_call(const KeywordCounts* counts, InventoryItem* item)
{
    BGSKeywordForm* keywordForm = BGSKeywordForm_GetFormAsKeywordForm(item->object);
    if (keywordForm)
    {
        StackKeywordVisitor visitor = { &keywordForm, *counts };
        BGSInventoryItem_ForEachStack_lambda_2a35e3c5(item, &visitor);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_b936e10c_operator_call

// @f4 0x140210aa0  shared/misc/Workshop.cpp:6701
namespace ns_Workshop_lambda_2a35e3c5_operator_call {
struct BGSKeywordForm
{
    virtual uint64_t unk00();
    virtual bool GetFormComponentType(void* first, void* second);
};

struct Node
{
    uint64_t unk00;
    BGSKeywordForm matcher;
};

struct Source
{
    Node* node;
};

struct Value
{
    void* value;
};

struct Target
{
    Source* unk00;
    Value* unk08;
    uint32_t* unk10;
    Value* unk18;
    uint32_t* unk20;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t amount;
};

void* ExtraDataList_GetInstanceData(void* key, void* scope);

int Workshop_lambda_2a35e3c5_operator_call(Target* target, Context* arStack)
{
    uint32_t* destination;
    if (target->unk00->node->matcher.GetFormComponentType(
            target->unk08->value,
            ExtraDataList_GetInstanceData(arStack->unk18, arStack)))
        destination = target->unk10;
    else if (target->unk00->node->matcher.GetFormComponentType(
            target->unk18->value,
            ExtraDataList_GetInstanceData(arStack->unk18, target->unk00->node)))
        destination = target->unk20;
    else
        return BSContainer::Continue;

    *destination += arStack->amount;
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_2a35e3c5_operator_call

// @f4 0x140210b60  shared/misc/Workshop.cpp:6747
namespace ns_Workshop_lambda_cd295c8a_operator_call {

class TESObjectREFR
{
public:
    virtual void Unknown00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual float GetValue(uint32_t kind, void* argument);   // 0x38
};

class Reference
{
public:
    virtual void Unknown00();

    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
    char pad030[0x58 - 0x30];
    TESObjectREFR component;           // 0x58
};

struct Visitor
{
    float* total;
    void* argument;

    int Workshop_lambda_cd295c8a_operator_call(const uint32_t* handle);
};

struct ReferencePtr
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, ReferencePtr* reference);

int Visitor::Workshop_lambda_cd295c8a_operator_call(const uint32_t* arhItem)
{
    ReferencePtr spitem;
    spitem.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spitem);
    Reference* reference = spitem.pointer;
    if (reference)
    {
        float value = reference->component.GetValue(2, argument);
        *total += value < 0.0f ? -value : value;
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_cd295c8a_operator_call

// @f4 0x140211870  shared/misc/Workshop.cpp:7017
namespace ns_Workshop_RunBedChecks {
struct TESObjectREFR;
struct Local8;

struct TESObjectREFR
{
	char pad00[0x100];
	unsigned __int64 spExtraList;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned char Workshop_PerformBedChecksG;
extern unsigned __int64 Workshop_WorkshopItemKeyword_pForm;
void ExtraDataList_ForEachLinkedRefChild_RunBedChecksLinkedRefChildVisitor(unsigned __int64, void*, unsigned __int64);
void Workshop_RecalculateResources(TESObjectREFR*);

void Workshop_RunBedChecks(TESObjectREFR* apThis)
{
	Local8 kLocal8;
	if (apThis)
	{
	if (Workshop_PerformBedChecksG)
	{
	ExtraDataList_ForEachLinkedRefChild_RunBedChecksLinkedRefChildVisitor(apThis->spExtraList, &kLocal8, Workshop_WorkshopItemKeyword_pForm);
	Workshop_RecalculateResources(apThis);
	Workshop_PerformBedChecksG = 0;
	}
	}
}
}   // namespace ns_Workshop_RunBedChecks

// @f4 0x140211bf0  shared/misc/Workshop.cpp:7098
namespace ns_Workshop_lambda_5fc654ea_operator_call {
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(uint64_t);
uint64_t Workshop_WorkshopCanShowRecipe(uint64_t, uint64_t);
uint64_t Workshop_lambda_4835b2d0_operator_call(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
uint64_t BGSListForm_ForEachInList_lambda_42820167(uint64_t, uint64_t);

uint32_t Workshop_lambda_5fc654ea_operator_call(uint64_t self, uint64_t apCObjForm)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 addNode;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    uint64_t localState3;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    if (!((value121 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(value121 + 0x10)) >> 5)) & 1) != 0))) {
        localState3 = apCObjForm;
        const uint64_t callResult431 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(value121);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(callResult431 + 0xc10);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value551);
        const uint64_t value661 = localState3;
        const uint64_t callResult751 = Workshop_WorkshopCanShowRecipe(value661, (value481 == value581) ? static_cast<uint64_t>(0) : value581);
        if (!(static_cast<uint8_t>(callResult751) == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            *reinterpret_cast<uint8_t*>(value841) = 1;
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(self + 0x10);
            const uint64_t value951 = localState3;
            addNode.value1 = value911;
            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(self + 0x18);
            addNode.value2 = value1051;
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value951 + 0x60);
            if ((value1141 == 0) || ((*reinterpret_cast<const uint8_t*>(value1141 + 0x1a)) != 0x5e)) {
                Workshop_lambda_4835b2d0_operator_call(reinterpret_cast<uintptr_t>(&addNode), value951, 0, 0, value1141);
            } else {
                localState2.value1 = reinterpret_cast<uintptr_t>(&addNode);
                localState2.value2 = reinterpret_cast<uintptr_t>(&localState3);
                BGSListForm_ForEachInList_lambda_42820167(value1141, reinterpret_cast<uintptr_t>(&localState2));
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_5fc654ea_operator_call

// @f4 0x140211ea0  shared/misc/Workshop.cpp:7230
namespace ns_Workshop_lambda_42820167_operator_call {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FormRegistry;
struct FormOwner;
void Workshop_lambda_4835b2d0_operator_call(FormRegistry* registry, FormOwner* owner, TESForm* typed, FormOwner* source, TESForm* other);

struct RegisterFormFunctor {
    uint32_t Workshop_lambda_42820167_operator_call(TESForm* form);

    FormRegistry* registry;
    FormOwner** owner;
};

// Registers the form under the matching slot.
uint32_t RegisterFormFunctor::Workshop_lambda_42820167_operator_call(TESForm* apForm) {
    if (apForm->formType == 4) {
        Workshop_lambda_4835b2d0_operator_call(registry, *owner, apForm, *owner, 0);
    } else {
        Workshop_lambda_4835b2d0_operator_call(registry, *owner, 0, *owner, apForm);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_42820167_operator_call

// @f4 0x140211ef0  shared/misc/Workshop.cpp:7124
namespace ns_Workshop_lambda_2225447f_operator_call {
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {};
extern const char *TESFullName_GetFullName_TESForm(TESForm *);
extern int BGSListForm_GetItemIndex(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = TESFullName_GetFullName_TESForm(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(filterKeyword));
  }
};
int Workshop_lambda_2225447f_operator_call(void *, const WorkshopMenuNode &apItem1,
                  const WorkshopMenuNode &apItem2) {
  TESForm *a =
      apItem1.sourceFormListRecipe ? apItem1.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      apItem2.sourceFormListRecipe ? apItem2.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = apItem2.sourceFormListRecipe->workshopPriority,
                     x = apItem1.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *name1 = TESFullName_GetFullName_TESForm(a);
        const char *name2 = TESFullName_GetFullName_TESForm(b);
        if (!name1 || !*name1)
          return -1;
        if (!name2 || !*name2)
          return 1;
        comparison = strcmp(name1, name2);
      }
    } else {
      unsigned short x = apItem1.recipe->workshopPriority,
                     y = apItem2.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = BGSListForm_GetItemIndex(a, apItem1.form);
    int y = BGSListForm_GetItemIndex(b, apItem2.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (apItem1.recipe && apItem2.recipe) {
    unsigned x = apItem1.recipe->workshopPriority,
             y = apItem2.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char name1[1024] = "\0";
  apItem1.copyName(name1);
  char name2[1024] = "\0";
  apItem2.copyName(name2);
  return strncmp(name1, name2, sizeof(name1));
}
}   // namespace ns_Workshop_lambda_2225447f_operator_call

// @f4 0x1402130f0  shared/misc/Workshop.cpp:7947
namespace ns_Workshop_CanScrapPlacementRef_TESObjectREFR {
struct Entity;
extern bool Workshop_MultiSelect;

bool Workshop_IsReferenceWithinBuildableArea(Entity* entity);
bool Workshop_IsActiveEditItem(Entity* entity);
bool Workshop_WorkshopCanScrapRef(Entity* entity, bool includeDisabled);
bool Workshop_WorkshopCanSelectRef(Entity* entity);

bool Workshop_CanScrapPlacementRef(Entity* apWorkshop, Entity* apPlacementItem, bool aExcludeSelectableItems)
{
    if (apWorkshop && !Workshop_MultiSelect && apPlacementItem
        && (Workshop_IsReferenceWithinBuildableArea(apWorkshop) || Workshop_IsActiveEditItem(apPlacementItem))
        && Workshop_WorkshopCanScrapRef(apPlacementItem, false))
    {
        if (!aExcludeSelectableItems || !Workshop_WorkshopCanSelectRef(apPlacementItem))
            return true;
    }
    return false;
}
}   // namespace ns_Workshop_CanScrapPlacementRef_TESObjectREFR

// @f4 0x140213720  shared/misc/Workshop.cpp:8359
namespace ns_Workshop_CanStoreRef {
class BGSKeyword;

class TESBoundObject {
public:
  char header[0x14];
  unsigned formID;
};

class TESObjectREFR {
public:
  struct Methods {
    void *before[0xc0];
    bool (*IsDead)(const TESObjectREFR *, bool);
  };
  Methods *vtbl;
  char formFields[0x8];
  unsigned formFlags;
  unsigned formID;
  char pad18[2];
  unsigned char formType;
  char pad1b[0xe0 - 0x1b];
  TESBoundObject *objectReference;
  bool IsDestroyed() const { return (formFlags >> 23) & 1; }
  bool IsDead(bool abNotEssential) const { return vtbl->IsDead(this, abNotEssential); }
  bool IsSpline() const;
};

extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);

static __forceinline TESBoundObject *GetObjectReference(const TESObjectREFR &arRef) {
  if ((arRef.formType == 0x41 ? &arRef : 0) != 0)
    return TESObjectREFR_GetOriginalObjectReference(&arRef);
  return arRef.objectReference;
}

struct ConditionCheckParams {
  char data[0x70];
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
};

class TESConditionItem;
class TESCondition {
public:
  TESConditionItem* head;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned aiFunction) const;
};

template <int T> class BGSTypedKeywordValueArray {
public:
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

class BGSConstructibleObject {
public:
  char header[0x58];
  TESCondition conditions;
  char pad60[0x78 - 0x60];
  BGSTypedKeywordValueArray<9> keywords;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

struct FormIDEntry {
  unsigned key;
  FormIDEntry *next;
};

struct FormIDSet {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  FormIDEntry *sentinel;
  void *allocator;
  FormIDEntry *entries;
  __forceinline bool Contains(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (entries) {
      FormIDEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key)
            return true;
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return false;
  }
};

extern TESObjectREFR *pPlayer_2;
extern BGSKeyword *WorkshopAlwaysShowIcon_pForm;
extern FormIDSet Workshop_BuildableItemsMap;

namespace Workshop {
bool IsActiveExplosive(TESObjectREFR &arRef);
BGSConstructibleObject *GetRecipe(unsigned aFormID);
bool IsInventoryItem(const TESObjectREFR &arRefr);
bool IsWorkshopItem(const TESObjectREFR &arRefr);
bool CanStoreRef(TESObjectREFR &arRef);
}

// src: PC_PDB_2019 0x140213720
bool Workshop::CanStoreRef(TESObjectREFR &arRef) {
  bool bExplosive = IsActiveExplosive(arRef);
  BGSConstructibleObject *pRecipe = GetRecipe(GetObjectReference(arRef)->formID);
  ConditionCheckParams params(pPlayer_2, pPlayer_2, 0);
  bool bScrappable = !pRecipe || pRecipe->conditions.IsTrueForAllButFunction(params, 0x12b3) ||
                     pRecipe->keywords.HasKeyword(WorkshopAlwaysShowIcon_pForm);
  bool bDead = arRef.IsDestroyed() || arRef.IsDead(false);
  return !bExplosive && !bDead && bScrappable &&
         (IsInventoryItem(arRef) || Workshop_BuildableItemsMap.Contains(GetObjectReference(arRef)->formID) ||
          (arRef.IsSpline() && IsWorkshopItem(arRef)));
}
}   // namespace ns_Workshop_CanStoreRef

// @f4 0x1402138c0  shared/misc/Workshop.cpp:8557
namespace ns_Workshop_lambda_74f91fcb_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class TESForm
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();
};

struct Request
{
    TESForm* target;   // 0x00
    uint32_t count;             // 0x08
};

extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char* Workshop_sWorkshopItemsUsed_uValue_str;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
void Workshop_RemoveItemFromWorkshopContainers(TESForm* target, int64_t value);

int Workshop_lambda_74f91fcb_operator_call(void* unused, Request* arItem)
{
    if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str) {
        const char* prefix = Workshop_sWorkshopItemsUsed_uValue_str;
        if (prefix && *prefix) {
            char ptemp[0x104];
            FormatTextBuffer(ptemp, sizeof(ptemp), "%s %s %u", prefix, arItem->target->GetName(), arItem->count);
            SendHUDMessage_ShowHUDMessage(ptemp, 0, true, true);
        }
    }
    float seconds = (float)arItem->count * Workshop_fWorkshopRepairComponentMult_uValue_str;
    float minimum = 1.0f;
    if (seconds >= minimum)
        minimum = seconds;
    Workshop_RemoveItemFromWorkshopContainers(arItem->target, (int64_t)minimum);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_74f91fcb_operator_call

// @f4 0x140213e10  shared/misc/Workshop.cpp:8614
namespace ns_Workshop_lambda_c8d4f21b_operator_call {
class TESForm;

extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

int BSsprintf_char_uint64(char* apBuffer, size_t aSize, const char* apFormat, ...);   // BSsprintf
const char* TESFullName_GetFullName_TESForm(const TESForm* apForm);                              // TESFullName::GetFullName

extern const char str_s_u[];
extern float real_3f800000;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

struct WorkshopLambda
{
    const bool* pHideCount;
    char* pText;

    int Workshop_lambda_c8d4f21b_operator_call(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140213e10
int WorkshopLambda::Workshop_lambda_c8d4f21b_operator_call(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm && auiCount)
    {
        uint32_t count;
        if (*pHideCount)
            count = 0;
        else
        {
            float scaled = (float)auiCount * Workshop_fWorkshopRepairComponentMult_uValue_str;
            float value = real_3f800000;
            if (scaled >= value)
                value = scaled;
            count = (uint32_t)value;
        }
        char cbuffer[0x100];
        BSsprintf_char_uint64(cbuffer, 0x100, str_s_u, TESFullName_GetFullName_TESForm(apForm), count);
        strcat_s(pText, 0x400, cbuffer);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_c8d4f21b_operator_call

// @f4 0x140213ee0  shared/misc/Workshop.cpp:8633
namespace ns_Workshop_lambda_6ce5cb09_operator_call {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
    uint16_t inGameFormFlags;  // 18
    uint8_t formType;       // 1a
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSComponent, form type 8 = CMPO)
class BGSComponent : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    uint32_t GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 (FormatTextBuffer)
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const float Workshop_fWorkshopRepairComponentMult_uValue_str;   // required-count scale
extern const float real_3f800000;   // minimum required count
extern const char str_s_u_u[];  // "name: have/need" line format

// src: PC_PDB_2019 (the Workshop.cpp lambda that appends one "have/need" line per required item)
struct WorkshopRequirementLineFunctor
{
    TESObjectREFR** ppContainer;    // 00
    char* pText;                    // 08

    // src: PC_PDB_2019 0x140213ee0 (<lambda_6ce5cb09dd1a0b48004079e4ef2cf62c>::operator())
    BSContainer::ForEachResult Workshop_lambda_6ce5cb09_operator_call(TESBoundObject* apObject, uint32_t auiRequired) const;
};

BSContainer::ForEachResult WorkshopRequirementLineFunctor::Workshop_lambda_6ce5cb09_operator_call(TESBoundObject* apForm, uint32_t auiCount) const
{
    if (apForm && auiCount) {
        float fRequired = auiCount * Workshop_fWorkshopRepairComponentMult_uValue_str;
        float fMin = real_3f800000;
        if (fRequired >= fMin)
            fMin = fRequired;
        uint32_t uiRequired = (uint32_t)fMin;
        uint32_t uiCount = 0;
        if (apForm->IsBoundObject()) {
            const TESObjectREFR* pContainer = *ppContainer;
            uiCount = pContainer->GetInventoryObjectCount(apForm);
        }
        if (apForm->formType == 8)
            uiCount += (*ppContainer)->GetComponentItemCount(static_cast<BGSComponent*>(apForm), true);
        char cbuffer[256];
        FormatTextBuffer(cbuffer, 256, str_s_u_u, TESFullName::GetFullName(apForm), uiCount, uiRequired);
        strcat_s(pText, 1024, cbuffer);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_6ce5cb09_operator_call

// @f4 0x140213fe0  shared/misc/Workshop.cpp:8682
namespace ns_Workshop_SetPowerConnectionType {
extern int32_t Workshop_CurrentPowerConnectionType; // current value
extern int32_t BSUntypedPointerHandle_21_5_hNull;

// The change notification.
struct Message
{
    int32_t value;  // 0x00
    uint8_t unk04;  // 0x04
    uint8_t unk05;  // 0x05
    uint8_t notify; // 0x06
};

void* Workshop_QSource_PickRefUpdateEvent();
void  BSTEventSource_PickRefUpdateEvent_Notify(void* target, Message* message);

// Sets the value and sends a notification when it changed.
void Workshop_SetPowerConnectionType(unsigned int aLinkType)
{
    int32_t old = Workshop_CurrentPowerConnectionType;
    Workshop_CurrentPowerConnectionType = aLinkType;
    if (aLinkType != old)
    {
        Message tempEvent;
        tempEvent.value = BSUntypedPointerHandle_21_5_hNull;
        tempEvent.unk04 = 0;
        tempEvent.unk05 = 0;
        tempEvent.notify = 1;
        BSTEventSource_PickRefUpdateEvent_Notify(Workshop_QSource_PickRefUpdateEvent(), &tempEvent);
    }
}
}   // namespace ns_Workshop_SetPowerConnectionType

// @f4 0x140214030  shared/misc/Workshop.cpp:8909
namespace ns_Workshop_IsMatchingMaterial {
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum FormType { kFormList = 0x5e, kMaterialType = 0x66 };
class BGSMaterialType : public TESForm {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);
    bool IsDescendant(const BGSMaterialType* parent) const;
};
namespace Workshop { struct MatchMaterial; }
class BGSListForm : public TESForm {
public:
    // Walk the list in order, stopping when the visitor finds a match.
    void ForEachInList(const Workshop::MatchMaterial& visit);
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* form;
};

namespace Workshop {
struct MatchMaterial {
    bool& matched;
    BGSMaterialType*& material;

    bool operator()(const TESForm* entry) const
    {
        const BGSMaterialType* parent = entry && entry->formType == kMaterialType ?
            static_cast<const BGSMaterialType*>(entry) : 0;
        matched = material->IsDescendant(parent);
        return !matched;
    }
};

// src: PC_PDB_2019 0x140214030
bool IsMatchingMaterial(unsigned int aeMaterial, const BGSDefaultObject& defaultObject)
{
    bool matched = false;
    BGSMaterialType* ptestMaterial = BGSMaterialType::GetMaterialFromID(aeMaterial);
    if (defaultObject.form && ptestMaterial) {
        if (defaultObject.form->formType == kFormList) {
            MatchMaterial visit = { matched, ptestMaterial };
            static_cast<BGSListForm*>(defaultObject.form)->ForEachInList(visit);
        } else {
            TESForm* form = defaultObject.form;
            return ptestMaterial->IsDescendant(form->formType == kMaterialType ? static_cast<BGSMaterialType*>(form) : 0);
        }
    }
    return matched;
}
}
}   // namespace ns_Workshop_IsMatchingMaterial

// @f4 0x1402140d0  shared/misc/Workshop.cpp:8919
namespace ns_Workshop_lambda_eeac59fc_operator_call {
struct Form
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target
{
    bool BGSMaterialType_IsDescendant(Form* form);
};

struct Closure
{
    bool* result;                   // 0x00
    Target** target;      // 0x08

    int Workshop_lambda_eeac59fc_operator_call(Form* form);
};

int Closure::Workshop_lambda_eeac59fc_operator_call(Form* apForm)
{
    Form* typed = apForm && apForm->type == 0x66 ? apForm : 0;
    *result = (*target)->BGSMaterialType_IsDescendant(typed);
    return *result == 0;
}
}   // namespace ns_Workshop_lambda_eeac59fc_operator_call

// @f4 0x140214120  shared/misc/Workshop.cpp:8942
namespace ns_Workshop_SkipHit {
class hknpBSWorld;
struct hknpCollisionResult;

extern void* TESObjectREFR_pPlayerRefr;
TESObjectREFR* TESHavokUtilities_FindBodyIdRef(const hknpBSWorld&, uint32_t);
bool Workshop_IsMovingStackedItem(TESObjectREFR&);

bool Workshop_SkipHit(const hknpBSWorld& arWorld, const hknpCollisionResult& arHit, bool aHitActors, TESObjectREFR** apHitReference)
{
    const uint8_t* hitBytes = (const uint8_t*)&arHit;
    uint32_t typeA = *(const uint32_t*)(hitBytes + 0x34);
    uint32_t typeB = *(const uint32_t*)(hitBytes + 0x4c);
    TESObjectREFR** hitReferenceOut = apHitReference;
    bool result = true;

    if (!aHitActors)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        typeA &= 0x7f;
        if (typeA == 8 ||
            (uint32_t)(typeA - 0x20) <= 1 ||
            ((typeA - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }

        typeB &= 0x7f;
        if (typeB == 8 ||
            (uint32_t)(typeB - 0x20) <= 1 ||
            ((typeB - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }
    }

    {
        uint32_t bodyId = *(const uint32_t*)(hitBytes + 0x40);
        TESObjectREFR* hitReference = TESHavokUtilities_FindBodyIdRef(arWorld, bodyId);

        if (hitReferenceOut != 0)
        {
            *hitReferenceOut = hitReference;
        }

        if (hitReference != 0)
        {
            TESForm* baseForm = *(TESForm**)((uint8_t*)hitReference + 0xe0);
            uint32_t formType = baseForm->cFormType;
            {
                uint32_t& formType_in1 = formType;
                TESObjectREFR* hitReference_in1 = hitReference;
                bool& result_in1 = result;
                formType_in1 += (uint32_t)-0x27;

                if ((formType_in1 & 0xfffffffd) != 0)
                {
                    if (Workshop_IsMovingStackedItem(*hitReference_in1) ||
                        hitReference_in1 == TESObjectREFR_pPlayerRefr)
                    {
                        result_in1 = true;
                }
                else
                {
                    result_in1 = false;
                    }
                }
            }
        }
        else
        {
            result = false;
        }
    }

Done:
    return result;
}
}   // namespace ns_Workshop_SkipHit

// @f4 0x140214220  shared/misc/Workshop.cpp:9010
namespace ns_Workshop_lambda_f4853aa7_operator_call {
struct Obj;
int* bhkNPCollisionObject_GetBodyId(Obj* obj, int* out);

class ChunkedQueue
{
public:
    uint32_t* AddEntry();
};

struct Owner
{
    char pad00[0x90];
    ChunkedQueue queue;    // 0x90
};

struct Sink
{
    Owner* owner;

    int Workshop_lambda_f4853aa7_operator_call(Obj* obj);
};

int Sink::Workshop_lambda_f4853aa7_operator_call(Obj* obj)
{
    if (obj)
    {
        int status;
        int* value = bhkNPCollisionObject_GetBodyId(obj, &status);
        uint32_t* entry = owner->queue.AddEntry();
        if (entry)
            *entry = *value;
    }
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_f4853aa7_operator_call

// @f4 0x140214e10  shared/misc/Workshop.cpp:9936

struct Object;

void SplineUtils_GetSplineSnapPointLocation(Object* a_object, void* a_arg, Point3& a_position);  // position

extern float fWorkshopWireMaxLength_uValue_str;  // range

bool Workshop_CheckSplineConnectionDistance(Object* a_lhs, Object* a_rhs)
{
	Point3 lhs;
	SplineUtils_GetSplineSnapPointLocation(a_lhs, 0, lhs);
	Point3 rhs;
	SplineUtils_GetSplineSnapPointLocation(a_rhs, 0, rhs);
	float dx = lhs.x - rhs.x;
	float dy = lhs.y - rhs.y;
	float dz = lhs.z - rhs.z;
	float distanceSq = dx * dx + dy * dy + dz * dz;
	return distanceSq <= fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str;
}

// @f4 0x140214f60  shared/misc/Workshop.cpp:9969
void TESObjectCELL_ForEachReference_lambda_d1f6400f(void*, void*);

int Workshop_lambda_67ebf12b_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_ForEachReference_lambda_d1f6400f(apArg2, *(void**)apArg1);
    return 1;
}

// @f4 0x140214fa0  shared/misc/Workshop.cpp:9994
namespace ns_Workshop_lambda_f87b9cb6_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void* ExtraDataList_GetOwnerAsRef(const void* extraData);
extern "C" void SetHightlightedItem(void* self);
extern "C" void* Workshop_WorkshopItemKeyword_pForm;

struct Cls {
    uint8_t unk00[8];
};

struct Extra {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" int Workshop_lambda_f87b9cb6_operator_call(void** self, Cls* obj)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&obj->unk00[8], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (*reinterpret_cast<void**>(obj) == Workshop_WorkshopItemKeyword_pForm) {
            Extra* extra = reinterpret_cast<Extra*>(ptr);
            void* resolved = ExtraDataList_GetOwnerAsRef(extra->unk100);
            if (*self == resolved) {
                void** vtbl = *reinterpret_cast<void***>(ptr);
                void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(ptr);
                if (r != nullptr) {
                    SetHightlightedItem(r);
                }
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_f87b9cb6_operator_call

// @f4 0x140215210  shared/misc/Workshop.cpp:10145
namespace ns_Workshop_GetNavcutCollisionLayer {
// The engine string used as the lookup key.  src: reasoned name (BSFixedString)
struct BSFixedString
{
    void* data;   // 0x00

    BSFixedString(const char* text);
    ~BSFixedString();
};

// The cached lookup result and the manager that resolves the key.
extern "C" int layer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

// Looks the key up and stores the resolved value in the cache.
extern "C" bool bhkCollisionFilter_FindLayerByName(void* manager, BSFixedString* key, int* result);

// Returns the cached "L_NAVCUT" value, resolving it on first use.
extern "C" bool Workshop_GetNavcutCollisionLayer(int* arLayer)
{
    if (layer == 0)
    {
        void* manager = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
        bool found = bhkCollisionFilter_FindLayerByName(manager, &BSFixedString("L_NAVCUT"), &layer);
        if (found)
            *arLayer = layer;
    }
    else
    {
        *arLayer = layer;
    }
    return layer != 0;
}
}   // namespace ns_Workshop_GetNavcutCollisionLayer

// @f4 0x140216b10  shared/misc/Workshop.cpp:10502
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);

uint64_t Workshop_lambda_e42b014b_operator_call(uint64_t *self,int64_t apColObj)
{
  int64_t value1;

  if (((apColObj == 0) || (value1 = bhkNPCollisionObject_GetBody((uint64_t)(apColObj)), !value1)) ||
     (value1 = bhkNPCollisionObject_GetBody((uint64_t)(apColObj)), ((*(uint32_t *)(value1 + 0x44) & 0x7f) - 2) != 0)) {
    ++*(int *)*self;
    return 0;
  }
  return 0;
}

// @f4 0x140216e90  shared/misc/Workshop.cpp:10922
extern uint32_t uicrc_Workshop;
extern uint32_t S150;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, uint32_t, int);

uint32_t Workshop_GetDefaultWaterMaterialID()
{
    if ((S150 & 1) == 0) {
        S150 |= 1;
        uicrc_Workshop = BSCRC32_GenerateCRC_char_ForceCaseMode(&uicrc_Workshop, "Water", BSCRC32::FORCE_CASE_LOWER, 0);
    }
    return uicrc_Workshop;
}

// @f4 0x140217250  shared/misc/Workshop.cpp:11532
namespace ns_Workshop_InitAssignmentCategoryActorValuePointers {
struct Singleton
{
    char pad000[0x358];
    void* first;                // 0x358
    char pad360[0x368 - 0x360];
    void* second;               // 0x368
};

Singleton* BSTSingletonImplicit_ActorValue_QInstance();

extern void* Workshop_ppAssignmentCategoryActorValueFormsA_1;
extern void* Workshop_ppAssignmentCategoryActorValueFormsA_2;

// Caches two pointers from the singleton in globals.
void Workshop_InitAssignmentCategoryActorValuePointers()
{
    Workshop_ppAssignmentCategoryActorValueFormsA_1 = BSTSingletonImplicit_ActorValue_QInstance()->first;
    Workshop_ppAssignmentCategoryActorValueFormsA_2 = BSTSingletonImplicit_ActorValue_QInstance()->second;
}
}   // namespace ns_Workshop_InitAssignmentCategoryActorValuePointers

// @f4 0x140217550  shared/misc/Workshop.cpp:11898
namespace ns_Workshop_SetBuildableAreaVisible {
struct TESObjectREFR;
struct Local18;

struct TESObjectREFR
{
	char pad00[0x100];
	unsigned __int64 spExtraList;
};

struct Local18
{
	void* p0;
};

extern unsigned __int64 Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(unsigned __int64, void*, unsigned __int64);

void Workshop_SetBuildableAreaVisible(TESObjectREFR& arWorkshop, bool aVisible)
{
	Local18 kLocal18;
	unsigned __int64 v0 = Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
	if (v0)
	{
	unsigned __int64 u1002 = arWorkshop.spExtraList;
	kLocal18.p0 = &aVisible;
	ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(u1002, &kLocal18, v0);
	}
}
}   // namespace ns_Workshop_SetBuildableAreaVisible

// @f4 0x1402175a0  shared/misc/Workshop.cpp:11904
namespace ns_Workshop_lambda_7de2ebf9_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void TESObjectREFR_Enable(void* self, bool flag);

struct Cls {
    uint8_t* unk00;
};

extern "C" int Workshop_lambda_7de2ebf9_operator_call(Cls* self, void* arhItem)
{
    void* spitem = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spitem);
    void* rbx = spitem;
    if (rbx != nullptr) {
        uint8_t* rax = self->unk00;
        if (*rax != 0) {
            TESObjectREFR_Enable(rbx, true);
        } else {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[0xb0])(rbx);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_7de2ebf9_operator_call

// @f4 0x140217620  shared/misc/Workshop.cpp:12047
namespace ns_Workshop_CreatePhysicsForScrappableWorkshopReferences {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t kind;
};

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Global
{
    uint64_t unk00;
    uint64_t m_toAddress;
    uint64_t m_toClass;
    Table* table;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Item* handler;
};

extern "C" Global* tes_2;

int TESObjectCELL_ForEachReference_lambda_e6d372fb(Item* item, void** target);
Item** GridCellArray_Get(Table* table, uint32_t outer, uint32_t inner);
Item* TES_GetSkyCell(Global* global);

void Workshop_CreatePhysicsForScrappableWorkshopReferences(void* target)
{
    Global* global = tes_2;
    void* slot = target;
    if (global->handler != 0)
    {
        TESObjectCELL_ForEachReference_lambda_e6d372fb(global->handler, &slot);
        return;
    }

    Table* table = global->table;
    int result = 1;
    uint32_t outer = 0;
    for (; outer < table->count; ++outer)
    {
        if (result != 1)
            break;
        for (uint32_t inner = 0; inner < table->count; ++inner)
        {
            if (result != 1)
                break;
            Item* item = *GridCellArray_Get(table, outer, inner);
            if (item != 0 && item->kind == 8)
                result = TESObjectCELL_ForEachReference_lambda_e6d372fb(item, &slot);
        }
    }
    if (result != 1)
        return;

    Item* item = TES_GetSkyCell(global);
    if (item != 0 && item->kind == 8)
        TESObjectCELL_ForEachReference_lambda_e6d372fb(item, &slot);
}
}   // namespace ns_Workshop_CreatePhysicsForScrappableWorkshopReferences

// @f4 0x140217bf0  shared/misc/Workshop.cpp:12099
namespace ns_Workshop_RemovePhysicsForScrappableWorkshopReferences {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int Workshop_CreatedPhysicsA_at_10;
extern void* Workshop_CreatedPhysicsA;
void BSTArray_ForEach_lambda_b5da8133(void*, void*);
void BSTArrayHeapAllocator_Deallocate(void*);

void Workshop_RemovePhysicsForScrappableWorkshopReferences()
{
    char tmp;
    BSTArray_ForEach_lambda_b5da8133(&Workshop_CreatedPhysicsA, &tmp);
    Object* value10 = (Object*)Workshop_CreatedPhysicsA;
    if (Workshop_CreatedPhysicsA != 0)
    {
        Object* value8 = (Object*)Workshop_CreatedPhysicsA;
        if (Workshop_CreatedPhysicsA_at_10 != 0)
        {
            int value2 = Workshop_CreatedPhysicsA_at_10;
            void* value3 = Workshop_CreatedPhysicsA;
            Object* cur = (Object*)value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&Workshop_CreatedPhysicsA);
        Workshop_CreatedPhysicsA_at_10 = 0;
        value10 = value8;
    }
}
}   // namespace ns_Workshop_RemovePhysicsForScrappableWorkshopReferences

// @f4 0x140217c70  shared/misc/Workshop.cpp:12100
namespace ns_Workshop_lambda_b5da8133_operator_call {
extern "C" long _InterlockedDecrement(volatile long* addend);

struct NiAVObject;

// Refcounted object held by an NiPointer slot in a scene graph object.
struct NiCollisionObject {
    void** vtable;               // 0x00
    long m_uiRefCount;               // 0x08
    NiAVObject* m_pkSceneObject; // 0x10
};

struct NiAVObject {
    void** vtable; // 0x00
    char pad08[0xF8];
    NiCollisionObject* m_spCollisionObject; // 0x100
};

struct bhkNPCollisionObject {
    void** vtable; // 0x00
    char pad08[8];
    NiAVObject* m_pkSceneObject; // 0x10
};

void bhkNPCollisionObject_ReleaseSystemInstance(bhkNPCollisionObject* collision);

// src: PDB 1.10.155 -- <lambda_b5da813330e64efcd03d6070dc13b667>::operator()
__int64 Workshop_lambda_b5da8133_operator_call(void* apLambda, bhkNPCollisionObject** aspCol)
{
    ((void (*)(bhkNPCollisionObject*))(*aspCol)->vtable[47])(*aspCol);

    bhkNPCollisionObject_ReleaseSystemInstance(*aspCol);

    NiAVObject* sceneObject = (*aspCol)->m_pkSceneObject;
    if (sceneObject != nullptr)
    {
        NiCollisionObject* collisionObject = sceneObject->m_spCollisionObject;
        if (collisionObject != nullptr)
        {
            sceneObject->m_spCollisionObject = nullptr;
            if (_InterlockedDecrement(&collisionObject->m_uiRefCount) == 0)
                ((void (*)(NiCollisionObject*))collisionObject->vtable[1])(collisionObject);
        }

        NiCollisionObject* currentCollision = sceneObject->m_spCollisionObject;
        if (currentCollision != nullptr && currentCollision->m_pkSceneObject != sceneObject)
            ((void (*)(NiCollisionObject*, NiAVObject*))currentCollision->vtable[40])(currentCollision,
                                                                                    sceneObject);

        ((void (*)(bhkNPCollisionObject*, void*))(*aspCol)->vtable[40])(*aspCol, nullptr);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_b5da8133_operator_call

// @f4 0x140217d30  shared/misc/Workshop.cpp:12211
namespace ns_Workshop_ForceCloseWorkshop {
struct Params_Workshop_Update
{
    float a[3];             // 0x00
    float b[3];             // 0x0c
    float scale;            // 0x18
    uint32_t pad1c;
    void* ref;              // 0x20
    void* extra;            // 0x28
    ~Params_Workshop_Update() throw();
};

class TESObjectCELL;
class Actor
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void Apply(Params_Workshop_Update* params, float* b, void* unused) throw();
    char pad[0xb8 - 8];
    TESObjectCELL* ref;              // 0xb8
    char padc0[8];
    float scale;            // 0xc8
};

void* TESObjectREFR_GetWorldSpace(void* actor) throw();

extern Actor* pPlayer_2;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const float NiPoint3_UNIT_Y;
extern const float NiPoint3_UNIT_Y_y;
extern const float NiPoint3_UNIT_Y_z;

void Workshop_ForceCloseWorkshop() throw()
{
    Actor* actor = pPlayer_2;
    Workshop_ExitSignaled = 1;
    Workshop_AllowReentryOnExit = 0;
    Params_Workshop_Update workshopContext;
    workshopContext.a[0] = NiPoint3_ZERO;
    workshopContext.a[1] = NiPoint3_ZERO_y;
    workshopContext.a[2] = NiPoint3_ZERO_z;
    workshopContext.b[0] = NiPoint3_UNIT_Y;
    workshopContext.b[1] = NiPoint3_UNIT_Y_y;
    workshopContext.b[2] = NiPoint3_UNIT_Y_z;
    workshopContext.scale = actor->scale;
    workshopContext.ref = actor->ref;
    workshopContext.extra = TESObjectREFR_GetWorldSpace(actor);
    actor->Apply(&workshopContext, workshopContext.b, 0);
}
}   // namespace ns_Workshop_ForceCloseWorkshop

// @f4 0x140218210  shared/misc/Workshop.cpp:12379
namespace ns_Workshop_UpdateItemZRot {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hSnappedReference;
extern unsigned int Workshop_SnapCandidateCount;
extern int Workshop_CurrentSnapCandidate;
extern bool Workshop_bRotateOutsideUpdate;
extern bool Workshop_bSnapMode;
extern float Workshop_fItemRotationSpeed_uValue_str;
extern float DEG_TO_RAD_Workshop;
extern float Workshop_fItemZRotation;
extern float Workshop_fItemZRotDelta;
extern float DEG_360_Workshop;

float fmodf_2(float value, float divisor);

// Steps the selection index when a list is active, otherwise rotates the angle by the
// scaled input amount and wraps it into [0, DEG_360_Workshop).
void Workshop_UpdateItemZRot(bool abClockwiseRotation, float afGain, bool aJump)
{
    if (Workshop_hSnappedReference != BSUntypedPointerHandle_21_5_hNull) {
        unsigned int count = Workshop_SnapCandidateCount;
        if (count > 1) {
            if (aJump) {
                int index = Workshop_CurrentSnapCandidate + (abClockwiseRotation ? 1 : -1);
                if (index < 0) {
                    Workshop_bRotateOutsideUpdate = false;
                    Workshop_CurrentSnapCandidate = count - 1;
                    return;
                }
                Workshop_CurrentSnapCandidate = index < (int)count ? index : 0;
            }
            Workshop_bRotateOutsideUpdate = false;
            return;
        }
    }

    if (afGain > 1.0f) {
        afGain = 1.0f;
    } else if (!(afGain >= 0.0f)) {
        afGain = 0.0f;
    }
    if (Workshop_bSnapMode) {
        afGain = 1.0f;
    }

    float speed = DEG_TO_RAD_Workshop * Workshop_fItemRotationSpeed_uValue_str;
    if (!abClockwiseRotation) {
        speed = -speed;
    }
    float delta = speed * afGain;
    Workshop_fItemZRotDelta = delta;

    float angle = fmodf_2(Workshop_fItemZRotation + delta, DEG_360_Workshop);
    if (!(angle >= 0.0f)) {
        angle += DEG_360_Workshop;
    }
    Workshop_fItemZRotation = angle;
    Workshop_bRotateOutsideUpdate = true;
}
}   // namespace ns_Workshop_UpdateItemZRot

// @f4 0x1402186d0  shared/misc/Workshop.cpp:12424
namespace ns_Workshop_lambda_de8d0b38_operator_call {
extern "C" {
    void PowerUtils_PowerGrid_GatherCurrentlyPowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t Workshop_lambda_de8d0b38_operator_call(TargetObject* self, void* apGrid) {
    if (apGrid != nullptr) {
        PowerUtils_PowerGrid_GatherCurrentlyPowered(apGrid, self->unk_field_0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_de8d0b38_operator_call

// @f4 0x140218710  shared/misc/Workshop.cpp:12459
namespace ns_Workshop_lambda_fe03292a_operator_call {
extern "C" {
    void PowerUtils_PowerGrid_GatherAndCachePowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t Workshop_lambda_fe03292a_operator_call(TargetObject* self, void* apGrid) {
    if (apGrid != nullptr) {
        PowerUtils_PowerGrid_GatherAndCachePowered(apGrid, self->unk_field_0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_fe03292a_operator_call

// @f4 0x140218fd0  shared/misc/Workshop.cpp:12649
namespace ns_Workshop_lambda_9ba8b5ee_operator_call {
struct CommandContext;
struct Form
{
    typedef const char* (*GetNameMethod)(Form* form);

    const char* GetName()
    {
        return reinterpret_cast<GetNameMethod>(methods[58])(this);
    }

    const void* const* methods;
};

struct FormCommand
{
    Form* form;
    uint32_t value;
};

extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char* Workshop_sWorkshopItemsUsed_uValue_str;

int BSsprintf_char_uint64(char* buffer, size_t capacity, const char* format, ...);
void SendHUDMessage_ShowHUDMessage(const char* command, void* target, bool silent, bool immediate);
void Workshop_RemoveItemFromWorkshopContainers(Form* form, uint32_t value);

int Workshop_lambda_9ba8b5ee_operator_call(CommandContext* context, FormCommand* arItem)
{
    if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str)
    {
        const char* commandName = Workshop_sWorkshopItemsUsed_uValue_str;
        if (commandName && commandName[0])
        {
            char ptemp[260];
            BSsprintf_char_uint64(ptemp, sizeof(ptemp), "%s %s %u",
                          commandName, arItem->form->GetName(), arItem->value);
            SendHUDMessage_ShowHUDMessage(ptemp, 0, true, true);
        }
    }
    Workshop_RemoveItemFromWorkshopContainers(arItem->form, arItem->value);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_9ba8b5ee_operator_call

// @f4 0x14021a8d0  shared/misc/Workshop.cpp:13664
namespace ns_Workshop_lambda_c8f80208_operator_call {
extern "C" void BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(void* arg1, void* arg2, void* arg3);

int Workshop_lambda_c8f80208_operator_call(void* self, void* arChild) {
    BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(*(void**)self, &arChild, &arChild);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_c8f80208_operator_call

// @f4 0x14021a910  shared/misc/Workshop.cpp:13687
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(void* self, void* ptr);

extern "C" int Workshop_lambda_0dd64cbf_operator_call(void* self, void* obj)
{
    if (obj != nullptr) {
        void* v = *reinterpret_cast<void**>(self);
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* r = reinterpret_cast<Fn>(vtbl[0x8C])(obj);
        BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(r, &v);
    }
    return 1;
}

// @f4 0x14021a970  shared/misc/Workshop.cpp:13789
namespace ns_Workshop_lambda_e48c2df3_operator_call {
// src: PC_PDB_2019 0x14021a970

extern void* WorkshopStackedItemParentObject_pForm;
extern char Workshop_CurrentPlacementItemData_BodyA_pBuffer;

void Workshop_AddMovingStackedItem(void*, void*, float);
void ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void*, void*, void*);
void SetHightlightedItem(void*);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void bhkUtilFunctions_GatherNPCollisionObjects(void*, void*);
void BSTObjectArena_AppendTo_bhkNPCollisionObject(void*, void*);
void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(void*);

struct LambdaState {
    void* position;
    float* magnitude;
};

struct Visitor {
    LambdaState* state;
    int* flag;
};

struct VTableStub {
    char pad[0x460];
    void* (*getCollision)(void*);
};

struct RefrStub {
    VTableStub* vtbl;
    char pad[0xf8];
    void* extraData;
};

struct ArrayPart {
    void* data;
    ArrayPart* selfRef;
    void* spare;
    int zeroInt[4];
    void* spare2;
    uint32_t count;
};

struct Arena {
    void* allocBase;
    ArrayPart array;
};

int Workshop_lambda_e48c2df3_operator_call(LambdaState* self, RefrStub* apRefr)
{
    if (!apRefr)
        return BSContainer::Continue;

    Workshop_AddMovingStackedItem(apRefr, self->position, *self->magnitude);

    LambdaState copy = *self;
    int flag = 0;
    if (void* keyword = WorkshopStackedItemParentObject_pForm) {
        Visitor visitor = { &copy, &flag };
        ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(apRefr->extraData, &visitor, keyword);
    }

    SetHightlightedItem(apRefr->vtbl->getCollision(apRefr));

    Arena scrapBodyA;
    BSTObjectArenaScrapAllocBase_ctor(&scrapBodyA);
    scrapBodyA.array.selfRef = &scrapBodyA.array;
    scrapBodyA.array.data = nullptr;
    scrapBodyA.array.zeroInt[0]=0;
    scrapBodyA.array.zeroInt[1]=0;
    scrapBodyA.array.zeroInt[2]=0;
    scrapBodyA.array.zeroInt[3]=0;
    scrapBodyA.array.spare = nullptr;
    scrapBodyA.array.spare2 = nullptr;
    scrapBodyA.array.count = 0;

    bhkUtilFunctions_GatherNPCollisionObjects(apRefr->vtbl->getCollision(apRefr), &scrapBodyA);
    BSTObjectArena_AppendTo_bhkNPCollisionObject(&scrapBodyA, &Workshop_CurrentPlacementItemData_BodyA_pBuffer);
    BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(&scrapBodyA);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e48c2df3_operator_call

// @f4 0x14021aaa0  shared/misc/Workshop.cpp:13691
namespace ns_Workshop_lambda_c99006e5_operator_call {
struct Vec4Pair
{
    __m128 min;
    __m128 max;
};

struct Vec4PairArray
{
    Vec4Pair* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern const __m128 xmm_3dcccccd3dcccccd3dcccccd3dcccccd;

bool bhkNPCollisionObject_GetAabb(void* source, Vec4Pair* out);

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

int Workshop_lambda_c99006e5_operator_call(Vec4PairArray** arrayPtr, void* apColObj)
{
    Vec4Pair aabb;
    if (!bhkNPCollisionObject_GetAabb(apColObj, &aabb))
        return BSVisit::Continue;

    aabb.max = _mm_add_ps(aabb.max, xmm_3dcccccd3dcccccd3dcccccd3dcccccd);
    aabb.min = _mm_sub_ps(aabb.min, xmm_3dcccccd3dcccccd3dcccccd3dcccccd);

    Vec4PairArray* array = *arrayPtr;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Vec4Pair* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->min = aabb.min;
        slot->max = aabb.max;
    }

    array->size++;
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_c99006e5_operator_call

// @f4 0x14021ab60  shared/misc/Workshop.cpp:13796
namespace ns_Workshop_lambda_842672ac_operator_call {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int Workshop_lambda_842672ac_operator_call(Holder* object, void* arChild)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(arChild, object->first, *value);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_842672ac_operator_call

// @f4 0x14021af60  shared/misc/Workshop.cpp:14082
namespace ns_Workshop_QNewItemMode {
extern uint8_t Workshop_bEditMode;

bool Workshop_QNewItemMode() { return Workshop_bEditMode == 0; }
}   // namespace ns_Workshop_QNewItemMode

// @f4 0x14021af80  shared/misc/Workshop.cpp:14092
namespace ns_Workshop_IsNewWorkshopItem {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bEditMode;
extern unsigned char Workshop_bEnabled;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsNewWorkshopItem(unsigned __int64 arItem)
{
	Local10 kLocal10;
	if (!Workshop_bEditMode)
	{
	if (Workshop_bEnabled)
	{
	Result0* handle = TESObjectREFR_GetHandle(arItem, &kLocal10);
	if (handle->u0 == Workshop_hPlacementItem)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Workshop_IsNewWorkshopItem

// @f4 0x14021afc0  shared/misc/Workshop.cpp:14102
namespace ns_Workshop_IsPlacementItem {
struct TESObjectREFR;

struct TESObjectREFR
{
    ReferenceHandle TESObjectREFR_GetHandle() const;
};

extern bool Workshop_bEnabled;
extern uint32_t Workshop_hPlacementItem;
extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;

bool Workshop_IsPlacementItem(TESObjectREFR& arItem)
{
    if (Workshop_bEnabled && arItem.TESObjectREFR_GetHandle().value == Workshop_hPlacementItem)
    {
        if (!Workshop_bEditMode || Workshop_bActiveEdit)
            return true;
    }
    return false;
}
}   // namespace ns_Workshop_IsPlacementItem

// @f4 0x14021b0a0  shared/misc/Workshop.cpp:15176
namespace ns_Workshop_lambda_9b3c5070_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool TESFurniture_IsWorkbench(void* self, int a);
extern "C" void TESObjectREFR_RemoveAllItems(void* self, void* a, int b);

struct Cls {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
};

extern "C" int Workshop_lambda_9b3c5070_operator_call(void** self, void* arhItem)
{
    void* spitem = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spitem);
    void* ptr = spitem;
    if (ptr != nullptr) {
        uint8_t* inner = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(ptr) + 0xe0);
        if (inner[0x1a] == 0x2a) {
            if (TESFurniture_IsWorkbench(inner, 0)) {
                void* v = *self;
                TESObjectREFR_RemoveAllItems(ptr, *reinterpret_cast<void**>(v), IRR_NONE);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_9b3c5070_operator_call

// @f4 0x14021b150  shared/misc/Workshop.cpp:15372
namespace ns_Workshop_lambda_c4c3ab25_operator_call {
// src: modding community (scene object name and reference count)
struct NiAVObject {
    const void* vtable;
    uint32_t refCount;
    const char* name;
};

// src: modding community (form layout and actor reference type)
class TESFileArray;
struct TESForm {
    const void* vtable;
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum { kActorReference = 0x41 };

// src: reasoned names for the scene traversal context and its two totals
struct SceneTotals {
    const void** filter;
    uint32_t* roundedTotal;
    uint32_t* countTotal;
};

struct SceneMeasurements {
    float* amount;
    uint32_t* count;
};

const char* BSFixedString_QString(const char* const* name);
TESForm* TESObjectREFR_FindReferenceFor3D(NiAVObject* object);
bool Workshop_IsReferenceWithinBuildableArea(const void* filter, TESForm* form);
void BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* object, SceneMeasurements* measurements);

extern const float real_3f800000;

// src: reasoned name from the filtering and accumulation of scene measurements
uint32_t AccumulateSceneObjectMeasurements(SceneTotals* totals, NiAVObject* object) {
    if (!object || _stricmp(BSFixedString_QString(&object->name), "ActorNode") == 0) {
        return BSVisit::Continue;
    }

    TESForm* form = TESObjectREFR_FindReferenceFor3D(object);
    if (!form || !Workshop_IsReferenceWithinBuildableArea(*totals->filter, form)) {
        return BSVisit::Continue;
    }
    TESForm* actor = form->formType == kActorReference ? form : nullptr;
    if (actor) {
        return BSVisit::Continue;
    }

    float amount;
    uint32_t triangles = 0;
    amount = 0.0f;
    SceneMeasurements measurements = {&amount, &triangles};
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(object, &measurements);

    float rounded = static_cast<float>(static_cast<int32_t>(amount));
    if (!(rounded - amount >= 0.0f)) {
        rounded += real_3f800000;
    }
    float nonnegative = 0.0f;
    if (rounded >= 0.0f) {
        nonnegative = rounded;
    }
    *totals->roundedTotal += static_cast<uint32_t>(nonnegative);
    *totals->countTotal += triangles;
    return BSVisit::Continue;
}
}   // namespace ns_Workshop_lambda_c4c3ab25_operator_call

// @f4 0x14021b3e0  shared/misc/Workshop.cpp:15535
namespace ns_Workshop_lambda_f7600202_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct TESForm {
    uint8_t pad00[0x14];
    uint32_t formID;
};


struct TESObjectREFR {
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    TESForm* baseObject;
};

template <class T>
struct NiPointerHolder {
    T* ptr;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR*& outRef);

struct RefCountFunctor {
    TESForm* targetForm;
    uint32_t* countOut;

    uint32_t Workshop_lambda_f7600202_operator_call(uint32_t& handle) const;
};

uint32_t RefCountFunctor::Workshop_lambda_f7600202_operator_call(uint32_t& handle) const {
    if (handle != BSUntypedPointerHandle_21_5_hNull) {
        TESObjectREFR* resolvedRef = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, resolvedRef);
        NiPointerHolder<TESObjectREFR> refHolder = { resolvedRef };
        if (refHolder.ptr) {
            if (refHolder.ptr->baseObject->formID == targetForm->formID) {
                ++(*countOut);
            }
            refHolder.ptr->handleRef.DecRefCount();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_f7600202_operator_call

// @f4 0x14021b470  shared/misc/Workshop.cpp:15663
extern "C" {
    struct Workshop_lambda_21945b2c_operator_call_VTable {
        uint8_t unk00[0x168];
        void (*func_168)(void* param_r8, void* param_rdx);
    };

    struct Workshop_lambda_21945b2c_operator_call_Base {
        void* ptr_to_vtable;
    };
}

int32_t Workshop_lambda_21945b2c_operator_call(Workshop_lambda_21945b2c_operator_call_Base* self, void* apColObj)
{
    Workshop_lambda_21945b2c_operator_call_VTable* vtable = *(Workshop_lambda_21945b2c_operator_call_VTable**)apColObj;
    void* r8 = apColObj;

    void* rdx_val = *(void**)self;
    void* rdx_deref = *(void**)rdx_val;

    vtable->func_168(r8, rdx_deref);

    return 0;
}

// @f4 0x14021b570  shared/misc/Workshop.cpp:16613
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it hands the work to, so it keeps its
// address.
//
// It answers whether the thing it was given is there.  When it is, the routine
// that works on it is given the object this function came with, the thing itself,
// and the byte this function came with; when it is not, nothing is done.  Only
// the presence is reported - whatever the routine returns is not used, and the
// answer stays true whether or not the routine did anything with it.
//
// The object is only handed along and is never looked at here, so nothing is
// claimed about what it is.  The byte is likewise only handed along; the routine
// it reaches simply tests it for zero, so a flag is all that is known of it.
extern void TESObjectREFR_ModifyKeyword(void* context, void* target, unsigned char flag);

bool SetKeywordValue(void* context, unsigned char flag, void* target)
{
    bool present = (target != 0);
    if (present)
    {
        TESObjectREFR_ModifyKeyword(context, target, flag);
    }
    return present;
}

// @f4 0x14021b5b0  shared/misc/Workshop.cpp:16659
namespace ns_Workshop_lambda_420da21a_operator_call {
struct Arg1;
struct Result0;
struct Local18;
struct Object;
struct Result1;
struct Type5_0;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local18
{
	char pad00[0x8];
};

struct Object
{
	Type5_0* p0;
};

struct Result1
{
	unsigned int u0;
};

struct Type5_0
{
	unsigned int u0;
};

extern unsigned __int64 MapMarkerRefType_DO_pForm;
Result0* TESForm_GetFormByNumericID(unsigned int);
Result1* TESObjectREFR_GetHandle(Result0*, void*);

unsigned int Workshop_lambda_420da21a_operator_call(Object* apThis, Arg1* arData)
{
	Local18 kLocal18;
	unsigned __int64 v0 = MapMarkerRefType_DO_pForm;
	if (v0)
	{
	if (arData->u0 == v0)
	{
	Result0* r0 = TESForm_GetFormByNumericID(arData->u8);
	if (r0)
	{
	if (r0->u1a == 0x40)
	{
	Result1* handle = TESObjectREFR_GetHandle(r0, &kLocal18);
	unsigned int v1 = handle->u0;
	apThis->p0->u0 = v1;
	}
	}
	return BSContainer::Stop;
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_420da21a_operator_call

// @f4 0x14021b620  shared/misc/Workshop.cpp:17137
namespace ns_Workshop_lambda_7a779191_operator_call {
// src: PC_PDB_2019 0x14021b620

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils
{
    class PowerGrid
    {
    public:
        ~PowerGrid();
        static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
        unsigned int QSize() const { return uiCapacity - uiFree; }

        unsigned __int64 unk00;
        unsigned int unk08;
        volatile unsigned int uiCapacity;
        unsigned int uiFree;
    };
}

struct Workshop_lambda_7a779191_operator_call_Lambda
{
    BSContainer::ForEachResult Workshop_lambda_7a779191_operator_call(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const;
};

BSContainer::ForEachResult Workshop_lambda_7a779191_operator_call_Lambda::Workshop_lambda_7a779191_operator_call(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const
{
    abRemove = arGrid->QSize() == 0;
    if (abRemove)
        delete arGrid;
    return BSContainer::kContinue;
}
}   // namespace ns_Workshop_lambda_7a779191_operator_call

// @f4 0x14021b6a0  shared/misc/Workshop.cpp:17144
namespace ns_Workshop_lambda_7a779191_helper_func_cdecl {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void PowerUtils_PowerGrid_dtor(__int64, __int64, unsigned char);
void MemoryManager_Deallocate(__int64, __int64, unsigned int);
void MemoryManager_UpdateInitState(__int64, __int64) throw();
static __forceinline void Help_1(__int64& v1037, __int64 v1005, __int64 v1035, unsigned int v1036)
{
    v1037 = (__int64)(v1005);
    MemoryManager_Deallocate((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
}

static __forceinline void Help_2(unsigned int& v1003, __int64 v1002, unsigned char& v1004)
{
    v1003 = (unsigned int)(*(int*)((char*)(v1002) + 12));
    v1004 = (bool)(v1003 == (unsigned int)*(int*)((char*)(v1002) + 16));
}

int Workshop_lambda_7a779191_helper_func_cdecl(__int64 arGrid, __int64 abRemove)
{
    int ret_p2;
    __int64 v1002;
    unsigned int v1003;

    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1051;
    unsigned char v1004;
    {
    unsigned int v1053;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(arGrid))));
    {
          unsigned int& v1003_in1 = v1003;
          __int64 v1002_in1 = v1002;
          unsigned char& v1004_in1 = v1004;
          v1003_in1 = (unsigned int)(*(int*)((char*)(v1002_in1) + 12));
          v1004_in1 = (bool)(v1003_in1 == (unsigned int)*(int*)((char*)(v1002_in1) + 16));
      }
    *(unsigned char*)((char*)((__int64)(abRemove))) = (unsigned char)(v1004);
    if (v1004 != (unsigned char)0) {
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(arGrid))));
        if (v1005 != (__int64)0) {
            v1006 = (__int64)(v1005);
            PowerUtils_PowerGrid_dtor((__int64)(v1006), (__int64)((__int64)(abRemove)), (unsigned char)(v1004));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1020 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1021 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1021), (__int64)(v1020));
            }
            v1035 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1036 = (unsigned int)((unsigned int)0);
            v1037 = (__int64)(v1005);
            MemoryManager_Deallocate((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
        }
    }
    return BSContainer::Continue;
    }
}
}   // namespace ns_Workshop_lambda_7a779191_helper_func_cdecl

// @f4 0x14021b750  shared/misc/Workshop.cpp:17214
namespace ns_Workshop_lambda_c37305b3_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void* Workshop_ExtraData_GetPowerGrid(void* a, void* b);
extern "C" bool PowerUtils_IsWithinRadiatorRange(void* a, void* b);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    void* unk00;
    void* unk08;
    void** unk10;
};

struct Other {
    uint32_t unk00;
};

extern "C" uint32_t Workshop_lambda_c37305b3_operator_call(Cls* self, Other* arhItem)
{
    uint32_t result = 0;
    uint32_t key = BSUntypedPointerHandle_21_5_hNull;
    if (arhItem->unk00 != key) {
        void* ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &ptr);
        void* rbx = ptr;
        if (rbx != nullptr) {
            void* rax = BSTSingletonImplicit_ActorValue_QInstance();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x58);
            float f = reinterpret_cast<float(*)(uint8_t*, void*)>(vtbl[3])(reinterpret_cast<uint8_t*>(rbx) + 0x58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x348));
            if (f > 0.0f) {
                void* r = Workshop_ExtraData_GetPowerGrid(self->unk00, rbx);
                if (r == nullptr) {
                    if (PowerUtils_IsWithinRadiatorRange(rbx, self->unk08)) {
                        *self->unk10 = rbx;
                    }
                }
            }
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
            }
        }
    }
    void* p = *self->unk10;
    result = (p == nullptr) ? 1U : 0U;
    return result;
}
}   // namespace ns_Workshop_lambda_c37305b3_operator_call

// @f4 0x14021b820  shared/misc/Workshop.cpp:17553
namespace ns_WriteReference {
extern unsigned char real_3f800000_global[];
void TESObjectREFR_GetTransform(__int64, __int64);
__int64 TESObjectREFR_GetWorldSpace(__int64);

void WriteReference(__int64 arFile, __int64 arRefr)
{
    struct { __int64 q[10]; } lframe;
    __int64 worldSpace;
    __int64 v1019;
    __int64 worldSpace2;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1038;
    int v_lh3;
    unsigned int v1039;
    unsigned int v1040;
    int v_lh1;
    __int64 v1041;
    int v_lh2;
    __int64 v1042;
    __int64 v1047;
    __int64 v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1081;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1098;
    __int64 v1107;
    __int64 v1108;
    float v1109;
    __int64 v1123;
    __int64 v1124;
    unsigned int v1125;
    __int64 v1126;
    __int64 v1131;
    if ((__int64)*(__int64*)((char*)((__int64)(arRefr)) + 224) != (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(arRefr)) + 184) != (__int64)0) {
            worldSpace = (__int64)TESObjectREFR_GetWorldSpace((__int64)(arRefr));
            if (worldSpace != (__int64)0) {
                v1019 = (__int64)(arRefr);
                worldSpace2 = (__int64)TESObjectREFR_GetWorldSpace((__int64)(v1019));
                v1033 = (unsigned int)(*(int*)((char*)(worldSpace2) + 20));
            } else {
                v1033 = (unsigned int)((unsigned int)0);
            }
            v1034 = (__int64)(*(__int64*)((char*)(arRefr) + 184));
            *(int*)((char*)((__int64)&lframe)) = (int)(v1033);
            v1035 = (__int64)((__int64)&v_lh1);
            v1036 = (unsigned int)(*(int*)((char*)(v1034) + 20));
            v1037 = (__int64)(*(__int64*)((char*)(arRefr) + 224));
            v1038 = (unsigned int)((int)4);
            v_lh3 = (int)(v1036);
            v1039 = (unsigned int)(*(int*)((char*)(v1037) + 20));
            v1040 = (unsigned int)(*(int*)((char*)(arRefr) + 20));
            v_lh1 = (int)(v1040);
            v1041 = (__int64)(*(__int64*)((char*)(arFile)));
            v_lh2 = (int)(v1039);
            v1042 = (__int64)(arFile);
            v1047 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1041) + 48)))((__int64)(v1042), (__int64)(v1035), (int)((int)(v1038)));
            v1056 = (__int64)((__int64)&v_lh2);
            v1057 = (unsigned int)((int)4);
            *(__int64*)((char*)(arFile) + 8) += v1047;
            *(__int64*)((char*)(arFile) + 368) = (__int64)(v1047);
            v1058 = (__int64)(*(__int64*)((char*)(arFile)));
            v1059 = (__int64)(arFile);
            v1064 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1058) + 48)))((__int64)(v1059), (__int64)(v1056), (int)((int)(v1057)));
            v1073 = (__int64)((__int64)&v_lh3);
            v1074 = (unsigned int)((int)4);
            *(__int64*)((char*)(arFile) + 8) += v1064;
            *(__int64*)((char*)(arFile) + 368) = (__int64)(v1064);
            v1075 = (__int64)(*(__int64*)((char*)(arFile)));
            v1076 = (__int64)(arFile);
            v1081 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1075) + 48)))((__int64)(v1076), (__int64)(v1073), (int)((int)(v1074)));
            v1090 = (__int64)((__int64)&lframe);
            v1091 = (unsigned int)((int)4);
            *(__int64*)((char*)(arFile) + 8) += v1081;
            *(__int64*)((char*)(arFile) + 368) = (__int64)(v1081);
            v1092 = (__int64)(*(__int64*)((char*)(arFile)));
            v1093 = (__int64)(arFile);
            v1098 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1092) + 48)))((__int64)(v1093), (__int64)(v1090), (int)((int)(v1091)));
            v1107 = (__int64)((__int64)&lframe + (__int64)16);
            v1108 = (__int64)(arRefr);
            v1109 = (float)((float)(*(float*)real_3f800000_global));
            *(float*)((char*)((__int64)&lframe) + 76) = (float)(v1109);
            *(__int64*)((char*)(arFile) + 8) += v1098;
            *(__int64*)((char*)(arFile) + 368) = (__int64)(v1098);
            TESObjectREFR_GetTransform((__int64)(v1108), (__int64)(v1107));
            v1123 = (__int64)(*(__int64*)((char*)(arFile)));
            v1124 = (__int64)((__int64)&lframe + (__int64)16);
            v1125 = (unsigned int)((int)64);
            v1126 = (__int64)(arFile);
            v1131 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1123) + 48)))((__int64)(v1126), (__int64)(v1124), (int)((int)(v1125)));
            *(__int64*)((char*)(arFile) + 8) += v1131;
        }
    }
    return;
}
}   // namespace ns_WriteReference

// @f4 0x14021b970  shared/misc/Workshop.cpp:17573
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t ReadReference(uint64_t arFile, uint64_t arFormID, uint64_t arBaseObjectID, uint64_t arParentCellID, uint64_t arWorldSpaceID, uint64_t arTransform)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_21*>(arFile)->Invoke(arFormID, 4);
    *reinterpret_cast<uint64_t*>(arFile + 0x8) = (*reinterpret_cast<const uint64_t*>(arFile + 0x8) + callResult1);
    *reinterpret_cast<uint64_t*>(arFile + 0x170) = callResult1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_3e*>(arFile)->Invoke(arBaseObjectID, 4);
    *reinterpret_cast<uint64_t*>(arFile + 0x8) = (*reinterpret_cast<const uint64_t*>(arFile + 0x8) + callResult2);
    *reinterpret_cast<uint64_t*>(arFile + 0x170) = callResult2;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5b*>(arFile)->Invoke(arParentCellID, 4);
    *reinterpret_cast<uint64_t*>(arFile + 0x8) = (*reinterpret_cast<const uint64_t*>(arFile + 0x8) + callResult3);
    *reinterpret_cast<uint64_t*>(arFile + 0x170) = callResult3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_7a*>(arFile)->Invoke(arWorldSpaceID, 4);
    *reinterpret_cast<uint64_t*>(arFile + 0x8) = (*reinterpret_cast<const uint64_t*>(arFile + 0x8) + callResult4);
    *reinterpret_cast<uint64_t*>(arFile + 0x170) = callResult4;
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_99*>(arFile)->Invoke(arTransform, 0x40);
    *reinterpret_cast<uint64_t*>(arFile + 0x8) = (*reinterpret_cast<const uint64_t*>(arFile + 0x8) + callResult5);
    return callResult5;
}

// @f4 0x14021ba50  shared/misc/Workshop.cpp:17602
namespace ns_Workshop_lambda_189f0dc7_operator_call {
struct MemoryManager;
struct GridNode;
struct ForEachFunctionImpl;
struct ForEachFunctionTable;
extern const ForEachFunctionTable std_Func_impl_vftable_lambda_c29ad068;
extern void (*imp_Xbad_alloc_std_YAXXZ)(void);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ForEachFunctionTable
{
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*DeleteThis)(ForEachFunctionImpl* impl, bool freeMemory);
};

struct ForEachFunctionImpl
{
    const ForEachFunctionTable* table;
    void* capturedFirst;
    void* capturedSecond;
};

struct ForEachFunction
{
    void* inlineStorage0;
    void* inlineStorage1;
    void* inlineStorage2;
    ForEachFunctionImpl* impl;
};

struct ForEachVisitor
{
    ForEachFunction* function;
};

void BSTScatterTableBase_ForEachImpl_BSTSet(void* list, ForEachVisitor* visitor);

struct VisitContext
{
    void* first;
    void* second;
    int32_t* visitedCount;
};

struct GridNode
{
    void* unk00;
    uint8_t list[1];
};

inline void* AllocateImpl(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: PC_PDB_2019 0x14021ba50
int32_t Workshop_lambda_189f0dc7_operator_call(VisitContext* context, GridNode* node)
{
    if (node)
    {
        ForEachVisitor visitor;
        ForEachFunction function;
        void* first = context->first;
        void* second = context->second;
        void* memory = AllocateImpl(0x20);
        if (!memory)
        {
            imp_Xbad_alloc_std_YAXXZ();
            __assume(0);
        }
        ForEachFunctionImpl* impl = static_cast<ForEachFunctionImpl*>(memory);
        impl->table = &std_Func_impl_vftable_lambda_c29ad068;
        (&impl->capturedFirst)[0] = first;
        impl->capturedSecond = second;
        function.impl = impl;
        visitor.function = &function;
        BSTScatterTableBase_ForEachImpl_BSTSet(node->list, &visitor);
        if (function.impl)
        {
            function.impl->table->DeleteThis(function.impl, function.impl != (ForEachFunctionImpl*)&function);
        }
        ++*context->visitedCount;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_189f0dc7_operator_call

// @f4 0x14021bb50  shared/misc/Workshop.cpp:17629
namespace ns_Workshop_lambda_1066354e_operator_call {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};
class ActorValueInfo;
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual float GetBaseValue(const ActorValueInfo &) const;
};
class ActorValue {
public:
  char actorValues[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class TESObjectREFR {
public:
  char objectData[0x20];
  NiRefObject handle;
  char formData[0x28];
  ActorValueOwner values;
  float GetPower(ActorValueInfo *ActorValue::*member) {
    ActorValueInfo *info = BSTSingletonImplicit_ActorValue_QInstance().*member;
    return values.GetBaseValue(*info);
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned &, TESObjectREFR *&);
extern bool PowerUtils_ItemIsPowerConnection(const TESObjectREFR &);
extern bool PowerUtils_ItemIsPowerReceiver(const TESObjectREFR &);
struct ItemArena {
  void *allocator;
  typedef TESObjectREFR *Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};
extern ItemArena::Value *BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(ItemArena *);
struct CollectPowerItems {
  const ItemArena &visited;
  ItemArena &powerItems;
  unsigned operator()(unsigned &arhItem) const;
};
// src: PC_PDB_2019 0x14021bb50
unsigned CollectPowerItems::operator()(unsigned &arhItem) const {
  TESObjectREFR *resolved = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, resolved);
  TESObjectREFR *spitem = resolved;
  if (spitem) {
    const ItemArena &seen = visited;
    unsigned index = 0, found = ~0u;
    ItemArena::Iterator it = seen.begin(), end = seen.end();
    for (; it.value != end.value; ++index, it.advance()) {
      if (*it.value == spitem) {
        found = index;
        break;
      }
    }
    bool absent = found == ~0u;
    if (absent && (spitem->GetPower(&ActorValue::powerGenerated) > 0 ||
                   spitem->GetPower(&ActorValue::powerRadiation) > 0 ||
                   PowerUtils_ItemIsPowerConnection(*spitem) || PowerUtils_ItemIsPowerReceiver(*spitem))) {
      ItemArena &items = powerItems;
      unsigned index = 0, found = ~0u;
      ItemArena::Iterator it = items.begin(), end = items.end();
      for (; it.value != end.value; ++index, it.advance()) {
        if (*it.value == spitem) {
          found = index;
          break;
        }
      }
      if (found == ~0u) {
        TESObjectREFR **slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(&items);
        if (slot)
          *slot = spitem;
      }
    }
    spitem->handle.Release();
  }
  return 1;
}
}   // namespace ns_Workshop_lambda_1066354e_operator_call

// @f4 0x14021bde0  shared/misc/Workshop.cpp:17700
namespace ns_Workshop_lambda_94b78796_operator_call {
namespace PowerUtils {
struct GridConnection {
  unsigned uiConnection, uiConnector;
};
struct GridSaveLoadData {
  unsigned uiNode;
  GridConnection kConnection;
};
} // namespace PowerUtils
class ChunkQueue : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ~ChunkQueue();
  ChunkQueue()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods std_Func_impl_vftable_lambda_a3113fde;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue &edges) {
    storage.methods = &std_Func_impl_vftable_lambda_a3113fde;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void BSTScatterTableBase_ForEachImpl_BSTSet(const void *, CollectEdges *const &);

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual void Seek();
  virtual void GetPosition();
  virtual void GetSize();
  virtual void Read();
  virtual void Flush();
  virtual size_t DoWrite(const void *, size_t) = 0;
  size_t m_uiAbsoluteCurrentPos;
  size_t WriteRaw(const void *data, size_t bytes) {
    size_t written = DoWrite(data, bytes);
    m_uiAbsoluteCurrentPos += written;
    return written;
  }
};
class BSFile : public NiBinaryStream {
public:
  unsigned char streamData[0x160];
  size_t uiResult;
  void WriteSize(unsigned count) { Write(count); }
  __forceinline void Write(const unsigned &value) {
    uiResult = WriteRaw(&value, sizeof(value));
  }
};
extern const char str_Exported_Connection_08x_to_08x_with_conn[], str_Exported_Wireless_Connection_08x_to_08x[];
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
namespace PowerUtils {
class PowerGrid {
public:
  GridAdjacencyMap AdjacencyMap;
};
} // namespace PowerUtils
struct lambda_94b787967fe2d7d204d47a634238ce1f {
  BSFile &stream;
  int operator()(PowerUtils::PowerGrid *apGrid) const
      throw(); // Q14: export has no exception frame
};

// src: PC_PDB_2019 0x14021bde0
int lambda_94b787967fe2d7d204d47a634238ce1f::operator()(
    PowerUtils::PowerGrid *apGrid) const throw() {
  if (apGrid) {
    ChunkQueue edgesA;
    {
      CollectEdges collect(edgesA);
      BSTScatterTableBase_ForEachImpl_BSTSet(apGrid->AdjacencyMap.table, &collect);
    }
    stream.WriteSize(edgesA.size);
    ChunkQueue::Iterator it = edgesA.begin();
    ChunkQueue::Iterator end = edgesA.end();
    for (; it.value != end.value; it.advance()) {
      BSFile &output = stream;
      const PowerUtils::GridSaveLoadData &edge = *it.value;
      output.Write(edge.uiNode);
      output.Write(edge.kConnection.uiConnection);
      output.Write(edge.kConnection.uiConnector);
      if (edge.kConnection.uiConnector)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Exported_Connection_08x_to_08x_with_conn, edge.uiNode,
                                 edge.kConnection.uiConnection,
                                 edge.kConnection.uiConnector);
      else
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_Exported_Wireless_Connection_08x_to_08x, edge.uiNode,
                                 edge.kConnection.uiConnection);
    }
  }
  return 1;
}
}   // namespace ns_Workshop_lambda_94b78796_operator_call

// @f4 0x14021c1e0  shared/misc/Workshop.cpp:17613
namespace ns_Workshop_lambda_9656ec23_operator_call {
// src: PC_PDB_2019 0x14021c1e0

class TESForm;
class TESObjectREFR;

extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR* apRef);

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t Size>
class BSTObjectArena {
public:
    struct Page {
        T aData[Size];
        Page* pNext;
    };

    struct iterator {
        T* pCurrent;
        Page* pPage;

        iterator(T* apCurrent, Page* apPage)
            : pCurrent(apPage ? apCurrent : 0)
            , pPage(apPage)
        {
        }

        iterator(T* apEnd)
            : pCurrent(apEnd)
            , pPage(0)
        {
        }

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T& operator*() const {
            return *pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            if (pCurrent >= &pPage->aData[Size]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCurrent = pPage->aData;
                }
            }
            return *this;
        }
    };

    iterator begin() const {
        return (pFirst == pNext) ? end() : iterator(static_cast<T*>(pFirst), pHead);
    }

    iterator end() const {
        Page* pPage = pCurrentPage;
        T* pEnd = static_cast<T*>(pNext);
        if (pPage && pEnd >= &pPage->aData[Size]) {
            if (pPage->pNext) {
                pEnd = pPage->pNext->aData;
            }
        }
        return iterator(pEnd);
    }

    void* pAllocator;
    Page* pHead;
    Page* pFree;
    Page* pCurrentPage;
    uint32_t uiAllocated;
    uint32_t uiPad24;
    void* pNext;
    void* pFirst;
};

extern void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* apArena);

struct GridConnection {
    uint32_t uiNodeID;
    uint32_t uiFormID;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SplineCollector {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSplines;

    ForEachResult Workshop_lambda_9656ec23_operator_call(const GridConnection& arGridConnection);
};

ForEachResult SplineCollector::Workshop_lambda_9656ec23_operator_call(const GridConnection& arGridConnection) {
    TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(arGridConnection.uiFormID));
    if (pRef && TESObjectREFR_IsSpline(pRef)) {
        typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> Arena;
        Arena* pArena = pSplines;
        int32_t iFound = -1;
        int32_t iIndex = 0;
        Arena::iterator it = pArena->begin();
        Arena::iterator itEnd = pArena->end();
        for (; it != itEnd; ++it) {
            if (*it == pRef) {
                iFound = iIndex;
                break;
            }
            ++iIndex;
        }
        if (iFound == -1) {
            void* pSlot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pArena);
            if (pSlot) {
                *static_cast<TESObjectREFR**>(pSlot) = pRef;
            }
        }
    }
    return kContinue;
}
}   // namespace ns_Workshop_lambda_9656ec23_operator_call

// @f4 0x14021c300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_bc3de99d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_bc3de99d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_bc3de99d_operator_call

// @f4 0x14021c380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_7eb145ea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_7eb145ea_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_7eb145ea_operator_call

// @f4 0x14021c400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_0bc19485_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_0bc19485_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_0bc19485_operator_call

// @f4 0x14021c480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_8d6556a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_8d6556a1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_8d6556a1_operator_call

// @f4 0x14021c500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Workshop_lambda_cb12c6b5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool Workshop_lambda_cb12c6b5_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_Workshop_lambda_cb12c6b5_operator_call

// @f4 0x14021c570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_3f23b66f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_lambda_3f23b66f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Workshop_lambda_3f23b66f_operator_call

// @f4 0x14021c5c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_3f23b66f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_lambda_3f23b66f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Workshop_lambda_3f23b66f_helper_func_cdecl

// @f4 0x14021c640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_c65fb5ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool Workshop_lambda_c65fb5ce_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_c65fb5ce_operator_call

// @f4 0x14021c660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_c65fb5ce_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Workshop_lambda_c65fb5ce_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_c65fb5ce_helper_func_cdecl

// @f4 0x14021c6d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_156586a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_lambda_156586a5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Workshop_lambda_156586a5_operator_call

// @f4 0x14021c720  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_156586a5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Workshop_lambda_156586a5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Workshop_lambda_156586a5_helper_func_cdecl

// @f4 0x14021c7c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_10b961a4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool Workshop_lambda_10b961a4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_10b961a4_operator_call

// @f4 0x14021c7e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_10b961a4_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool Workshop_lambda_10b961a4_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_10b961a4_helper_func_cdecl

// @f4 0x14021c810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_2060867f_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool Workshop_lambda_2060867f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_2060867f_operator_call

// @f4 0x14021c830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Workshop_lambda_2060867f_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool Workshop_lambda_2060867f_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_Workshop_lambda_2060867f_helper_func_cdecl

// @f4 0x14021c880  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x14021c8c0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Workshop_lambda_18a48d49_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x14021c940  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_6406f82a_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int Workshop_lambda_5a6045c1_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;

int Workshop_lambda_6406f82a_operator_call(EvaluationState* state, ObjectReference* it)
{
    if (!(state->handle->instance != 0 &&
          it->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr &&
          ConnectPointNamesMatch(state->handle->instance, &it->object->payload))) {
        if (state->handle->instance == 0)
            return Workshop_lambda_5a6045c1_operator_call(state->context, it);
        return BSContainer::Continue;
    }
    return Workshop_lambda_5a6045c1_operator_call(state->context, it);
}
}   // namespace ns_Workshop_lambda_6406f82a_operator_call

// @f4 0x14021c9c0  shared/misc/Workshop.cpp:1045
namespace ns_Workshop_lambda_2489579b_operator_call {
struct TrackedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct SourceHandle
{
    TrackedObject* object;
};

struct ResultSlot
{
    uint8_t* target;
};

struct ResultHolder
{
    ResultSlot* slot;
};

extern void* FixedStrings_strWorkshopSnapPointString;

extern "C" uint8_t IsValidSnapPoint(SourceHandle* handle);

int Workshop_lambda_2489579b_operator_call(ResultHolder* resultHolder, SourceHandle* it)
{
    TrackedObject* object = it->object;
    if (object->unk10 == FixedStrings_strWorkshopSnapPointString) {
        ResultSlot* slot = resultHolder->slot;
        uint32_t compared = IsValidSnapPoint(it);
        *slot->target = static_cast<uint8_t>(compared);
        return *slot->target == 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_2489579b_operator_call

// @f4 0x14021ca30  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_e2140722_operator_call {
// addr: 0x14021ca30
// src: reasoned predicate callback with two captured references

struct Item {
    void* vtable;
    void* type;
    char key[8];
};

struct Closure {
    void** filter;
    bool** result;
};

extern void* anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;
extern bool ConnectPointNamesMatch(void* filter, void* key);
extern bool IsValidSnapPoint(Item** item);

uint32_t Workshop_lambda_e2140722_operator_call(Closure* self, Item** it)
{
    void* filter = *self->filter;
    if ((filter && (*it)->type == anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr && ConnectPointNamesMatch(filter, (*it)->key)) || !*self->filter) {
        bool** result = self->result;
        **result = IsValidSnapPoint(it);
        return **result == 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e2140722_operator_call

// @f4 0x14021cb10  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_a3ebd9f7_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int Workshop_lambda_9dace970_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;

int Workshop_lambda_a3ebd9f7_operator_call(EvaluationState* state, ObjectReference* it)
{
    if (!(state->handle->instance != 0 &&
          it->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr &&
          ConnectPointNamesMatch(state->handle->instance, &it->object->payload))) {
        if (state->handle->instance == 0)
            return Workshop_lambda_9dace970_operator_call(state->context, it);
        return BSContainer::Continue;
    }
    return Workshop_lambda_9dace970_operator_call(state->context, it);
}
}   // namespace ns_Workshop_lambda_a3ebd9f7_operator_call

// @f4 0x14021cbe0  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_aad38bcc_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int Workshop_lambda_251b328c_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;

int Workshop_lambda_aad38bcc_operator_call(EvaluationState* state, ObjectReference* it)
{
    if (!(state->handle->instance != 0 &&
          it->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr &&
          ConnectPointNamesMatch(state->handle->instance, &it->object->payload))) {
        if (state->handle->instance == 0)
            return Workshop_lambda_251b328c_operator_call(state->context, it);
        return BSContainer::Continue;
    }
    return Workshop_lambda_251b328c_operator_call(state->context, it);
}
}   // namespace ns_Workshop_lambda_aad38bcc_operator_call

// @f4 0x14021ccb0  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_303ce1ae_operator_call {
struct Filter;
struct Collector;
struct KindTag;

// Item visited by the collector: kind tag at 0x08, payload at 0x10.
struct VisitedItem
{
    void* unk00;
    KindTag* kind;        // 0x08
    uint8_t payload[8];   // 0x10
};

extern KindTag* anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;

bool ConnectPointNamesMatch(Filter* filter, uint8_t* payload);
uint32_t Workshop_lambda_711f7a2c_operator_call(Collector* collector, VisitedItem** item);

// Callback state: the optional filter and the collector.
struct FilteredCollect
{
    Filter** filter;       // 0x00
    Collector* collector;  // 0x08

    uint32_t Workshop_lambda_303ce1ae_operator_call(VisitedItem** item);
};

// Collects the item when there is no filter, or when the filter accepts an item of the filtered kind; 1 continues.
uint32_t FilteredCollect::Workshop_lambda_303ce1ae_operator_call(VisitedItem** it)
{
    if ((*filter && (*it)->kind == anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr && ConnectPointNamesMatch(*filter, (*it)->payload)) || !*filter)
        return Workshop_lambda_711f7a2c_operator_call(collector, it);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_303ce1ae_operator_call

// @f4 0x14021cd80  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_09da1860_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch(void* instance, void* payload);
extern int Workshop_lambda_7cb17451_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;

int Workshop_lambda_09da1860_operator_call(EvaluationState* state, ObjectReference* it)
{
    if (!(state->handle->instance != 0 &&
          it->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr &&
          ConnectPointNamesMatch(state->handle->instance, &it->object->payload))) {
        if (state->handle->instance == 0)
            return Workshop_lambda_7cb17451_operator_call(state->context, it);
        return BSContainer::Continue;
    }
    return Workshop_lambda_7cb17451_operator_call(state->context, it);
}
}   // namespace ns_Workshop_lambda_09da1860_operator_call

// @f4 0x14021ce00  shared/misc/Workshop.cpp:1045
namespace ns_Workshop_lambda_d7600ad0_operator_call {
struct Inner { char pad[0x10]; void* type; };
struct Item { Inner* inner; };
struct Owner { char* base; };

extern void* FixedStrings_strWorkshopSnapPointString;
bool IsValidSnapPoint(Item* item);
void BSTArray_Add_BSTSmartPointer_BipedAnim(void* dst, Item* item);

struct Lambda {
    Owner* owner;
    int Workshop_lambda_d7600ad0_operator_call(Item* item);
};

int Lambda::Workshop_lambda_d7600ad0_operator_call(Item* it)
{
    if (it->inner->type == FixedStrings_strWorkshopSnapPointString) {
        Owner* o = owner;
        if (IsValidSnapPoint(it)) {
            BSTArray_Add_BSTSmartPointer_BipedAnim(o->base + 0x38, it);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_d7600ad0_operator_call

// @f4 0x14021ce80  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_83bbf3b8_operator_call {
extern "C" bool ConnectPointNamesMatch(void* a, void* b);
extern "C" bool IsValidSnapPoint(void* a);
extern "C" void BSTArray_Add_BSTSmartPointer_BipedAnim(void* a, void* b);
extern "C" void* anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;

struct Cls {
    void** unk00;
    uint8_t* unk08;
};

extern "C" int Workshop_lambda_83bbf3b8_operator_call(Cls* self, void** it)
{
    void* rcx = *self->unk00;
    if (rcx != nullptr) {
        void* rdx = *it;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) == anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr) {
            if (ConnectPointNamesMatch(rcx, reinterpret_cast<uint8_t*>(rdx) + 0x10)) {
                goto label_41;
            }
        }
    }
    if (*self->unk00 != nullptr) {
        return BSContainer::Continue;
    }
label_41:
    {
        uint8_t* rbx = self->unk08;
        if (IsValidSnapPoint(it)) {
            void* rcx2 = *reinterpret_cast<void**>(rbx);
            BSTArray_Add_BSTSmartPointer_BipedAnim(reinterpret_cast<uint8_t*>(rcx2) + 0x38, it);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_83bbf3b8_operator_call

// @f4 0x14021d140  shared/misc/Workshop.cpp:7711
namespace ns_Workshop_lambda_fff4f207_operator_call {
// addr: 0x14021d140
// src: reasoned from PC_PDB_2019 0x14021d140
// <lambda_fff4f2070fa520ccb1f111d86b5ee73b>::operator() (PDB 1.10.155)


template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

struct Tuple
{
    TESForm* first;
    uint32_t second;
};

struct Array
{
    Tuple* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Form
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
    uint8_t unk_1b[0x158 - 0x1b];
    Array* unk_158;
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Closure
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
};

bool Workshop_lambda_fff4f207_operator_call(Closure* self, Form* apForm, uint32_t aUseCount)
{
    Form* container = apForm;

    if (apForm != 0 && apForm->formType == 0x23)
    {
        Array* entries = apForm->unk_158;
        BSScrapArray<BSTTuple<TESForm*, uint32_t>>& items = *self->items;

        auto visit = [&items, &aUseCount](TESForm* item, uint32_t itemCount)
        {
            if (reinterpret_cast<Form*>(item)->formType == 8)
                Workshop::AggregateItemAndCount(items, item, aUseCount > itemCount ? aUseCount : itemCount);
        };

        if (entries)
        {
            Tuple* it = entries->size == 0 ? 0 : entries->data;
            Tuple* last = entries->size == 0 ? 0 : entries->data + entries->size;
            auto functor = visit;
            for (; it != last; ++it)
                functor(it->first, it->second);
        }
    }
    else
    {
        container = 0;
    }

    return container != 0;
}
}   // namespace ns_Workshop_lambda_fff4f207_operator_call

// @f4 0x14021d200  shared/misc/Workshop.cpp:7730
namespace ns_Workshop_lambda_b620b0be_operator_call {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair
{
public:
    // src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BGSConstructibleObject; only the component list is read here)
class BGSSoundDescriptorForm;
class BGSConstructibleObject : public TESForm
{
public:
    // 0x20-0x4f: the BGSPickupPutdownSounds and TESDescription bases, not read here
    void* unk20;
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
    void* unk38;
    void* unk40;
    void* unk48;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pRequiredItems;   // 0x50
};

namespace Workshop
{
// src: PC_PDB_2019 0x14021f1f0 (AggregateItemAndCount<TESForm>)
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int> >& arItems, T* apItem, unsigned int auiCount);
}

// src: reasoned name (the inner callback: adds one recipe component and its count to the list)
struct AddComponentFunctor
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    BSContainer::ForEachResult operator()(BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arComponent) const
    {
        Workshop::AggregateItemAndCount(rItems, arComponent.first, arComponent.second.i);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b620b0bed7e948f293509b9e644e5616>, Workshop.cpp: adds a recipe's components to the list)
struct lambda_b620b0bed7e948f293509b9e644e5616
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    void operator()(BGSConstructibleObject* apRecipe) const;
};

// src: PC_PDB_2019 0x14021d200
void lambda_b620b0bed7e948f293509b9e644e5616::operator()(BGSConstructibleObject* apRecipe) const
{
    if (apRecipe)
    {
        AddComponentFunctor kAddComponent = { rItems };   // Q14: built before the list's null test (the game reads the capture there)
        if (apRecipe->pRequiredItems)
            apRecipe->pRequiredItems->ForEach(kAddComponent);
    }
}
}   // namespace ns_Workshop_lambda_b620b0be_operator_call

// @f4 0x14021d290  shared/misc/Workshop.cpp:7769
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t Workshop_lambda_b620b0be_operator_call(uint64_t, uint64_t);

uint32_t Workshop_lambda_aabeb3da_operator_call(uint64_t self, uint64_t arMod)
{
    const uint64_t callResult1 = BGSConstructibleObject_FindRecipe(arMod);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
            Workshop_lambda_b620b0be_operator_call(value3, callResult1);
            return 1;
        }
        return 1;
    }
    return 1;
}

// @f4 0x140248d00  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_RegisterSink

// @f4 0x140248eb0  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink

// @f4 0x140249060  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink

// @f4 0x140249210  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_ItemMovedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_RegisterSink

// @f4 0x1402493c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink

// @f4 0x140249570  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink

// @f4 0x140249720  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_RegisterSink

// @f4 0x1402498d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PickRefUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PickRefUpdateEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_RegisterSink

// @f4 0x140249a80  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_RegisterSink

// @f4 0x140249c30  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_PowerOffEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_Workshop_PowerOffEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_RegisterSink

// @f4 0x140249de0  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_PowerOnEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Workshop_PowerOnEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_RegisterSink

// @f4 0x14024c0c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14024c100  bscore/BSTArray.inl:451
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14024c140  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14024c180  bscore/BSTArray.inl:451
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14024c1c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSTTuple_TESBoundObject {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSTTuple_TESBoundObject(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSTTuple_TESBoundObject(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BSTTuple_TESBoundObject

// @f4 0x14024d690  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_BuildableAreaEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BuildableAreaEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_UnregisterSink

// @f4 0x14024d830  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemDestroyedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemDestroyedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink

// @f4 0x14024d9d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemGrabbedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemGrabbedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink

// @f4 0x14024db70  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemMovedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemMovedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink

// @f4 0x14024dd10  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemPlacedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemPlacedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink

// @f4 0x14024deb0  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemRepairedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemRepairedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink

// @f4 0x14024e050  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_ItemScrappedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ItemScrappedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_UnregisterSink

// @f4 0x14024e1f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PickRefUpdateEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PickRefUpdateEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_PickRefUpdateEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PickRefUpdateEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_UnregisterSink

// @f4 0x14024e390  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlacementStatusEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PlacementStatusEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_UnregisterSink

// @f4 0x14024e530  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_PowerOffEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PowerOffEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Workshop_PowerOffEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PowerOffEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_UnregisterSink

// @f4 0x14024e6d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_PowerOnEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PowerOnEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Workshop_PowerOnEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_PowerOnEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_UnregisterSink

// @f4 0x14024e870  bscore/bstevent.h:166
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_WorkshopModeEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_WorkshopModeEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_UnregisterSink
