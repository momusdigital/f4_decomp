// Functions of shared/formcomponents/TESProduceForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/Part.h"
#include "shared/PolymorphicObject.h"
#include "NiPointer.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSTriShape.h"
#include "types/NiCamera.h"
#include "NiAVObject.h"
#include "types/TESProduceForm.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x140161dc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESProduceForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESProduceForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESProduceForm_lambda_3917b636_operator_call

// @f4 0x140161e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESProduceForm_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESProduceForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESProduceForm_lambda_4b841932_operator_call

// @f4 0x140161e80  bsmain/Setting.h:704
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

int TESProduceForm_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140161ee0  bsmain/Setting.h:728
namespace ns_TESProduceForm_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESProduceForm_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* apSetting)
{
    if (apSetting)
        *state->result &= state->checker->Check(apSetting);
    return BSContainer::Continue;
}
}   // namespace ns_TESProduceForm_lambda_8070c6ed_operator_call

// @f4 0x140161f20  shared/formcomponents/TESProduceForm.cpp:52
namespace ns_TESHarvestEvent_RegisterSink {
struct Object;
struct Owner;
Owner* TESHarvestEvent_QEventSource(Object* object);
void BSTEventSource_TESHarvestEvent_ItemHarvested_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESHarvestEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_TESHarvestEvent_ItemHarvested_RegisterSink(TESHarvestEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_TESHarvestEvent_RegisterSink

// @f4 0x140161f50  shared/formcomponents/TESProduceForm.cpp:57
namespace ns_TESHarvestEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* TESHarvestEvent_QEventSource(Object* object);
void BSTEventSource_TESHarvestEvent_ItemHarvested_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESHarvestEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_TESHarvestEvent_ItemHarvested_UnregisterSink(TESHarvestEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_TESHarvestEvent_UnregisterSink

// @f4 0x140161f80  shared/formcomponents/TESProduceForm.cpp:72
namespace ns_TESProduceForm_ctor {
struct TESProduceForm
{
	void** pVtable;
	unsigned __int64 pHarvestSound;
	unsigned __int64 pProduceItem;
	unsigned int iProduceChance;
};
extern void* TESProduceForm_vftable[];

TESProduceForm* TESProduceForm_ctor(TESProduceForm* apThis)
{
	apThis->pVtable = TESProduceForm_vftable;
	apThis->pProduceItem = 0;
	apThis->pHarvestSound = 0;
	apThis->iProduceChance = 0;
	return apThis;
}
}   // namespace ns_TESProduceForm_ctor

// @f4 0x140161fb0  shared/formcomponents/TESProduceForm.cpp:80
namespace ns_TESProduceForm_InitializeDataComponent {
// Sets a produce-form component's data to its defaults: no produce item, no harvest sound, no chances.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 FormComponents.h.
class TESBoundObject;

// src: RTTI (TESProduceForm)
class TESProduceForm
{
public:
    virtual ~TESProduceForm();

    void InitializeDataComponent();

    BGSSoundDescriptorForm* harvestSound;
    TESBoundObject* produceItem;
    int8_t produceChance[4];
};

void TESProduceForm::InitializeDataComponent()
{
    produceItem = 0;
    harvestSound = 0;
    produceChance[0] = 0;
    produceChance[1] = 0;
    produceChance[2] = 0;
    produceChance[3] = 0;
}
}   // namespace ns_TESProduceForm_InitializeDataComponent

// @f4 0x140161fd0  shared/formcomponents/TESProduceForm.cpp:90
// Does nothing (an empty override or callback).
void TESProduceForm_ClearDataComponent()
{
}

// @f4 0x140161fe0  shared/formcomponents/TESProduceForm.cpp:112
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESProduceForm_RTTI_Type_Descriptor[];
extern unsigned char BaseFormComponent_RTTI_Type_Descriptor[];

void TESProduceForm_CopyComponent(uint64_t self, uint64_t apCopyFC)
{
    const uint64_t callResult1 = RTDynamicCast(apCopyFC, 0, reinterpret_cast<uintptr_t>(BaseFormComponent_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESProduceForm_RTTI_Type_Descriptor), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value4;
    if ((callResult1 + 0x18) == 0) {
        return;
    }
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>((callResult1 + 0x18));
    *reinterpret_cast<uint32_t*>(self + 0x18) = value6;
    return;
}

// @f4 0x140162040  shared/formcomponents/TESProduceForm.cpp:173
namespace ns_TESProduceForm_InitComponent {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);
};

class TESBoundObject : public TESForm
{
};

void* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union FormRef
{
    uint32_t id;
    void* form;
};

class TESProduceForm
{
public:
    char pad00[8];
    FormRef harvest;      // 0x08
    FormRef bound;        // 0x10

    void InitComponent(TESForm* owner);
};

void TESProduceForm::InitComponent(TESForm* apOwner)
{
    uint32_t first = harvest.id;
    if (first) {
        uint32_t uiid = first;
        if (apOwner) {
            TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
            harvest.form = BGSAudio_GetSoundDescriptor_uint(uiid);
        }
    }
    uint32_t second = bound.id;
    if (second) {
        uint32_t uiid = second;
        if (apOwner) {
            TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
            bound.form = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(uiid));
        }
    }
}
}   // namespace ns_TESProduceForm_InitComponent

// @f4 0x1401626d0  shared/formcomponents/TESProduceForm.cpp:381
namespace ns_TESProduceForm_UpdateProduce3D {
class NiRTTI;
class NiNode;
class NiAVObject;
class NiSwitchNode;
class TESObjectREFR;

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI *GetRTTI() const;
    virtual const NiNode *IsNodeConst() const;
    virtual NiNode *IsNode();
};

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    void *pCallback;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pCallback(0), uiFlags(0) {}
};

class NiAVObject : public NiObject {
public:
    void Update(NiUpdateData &arData);
};

class NiNode : public NiAVObject {
public:
    char pad08[0x128 - 8];
    NiAVObject **ppChildren;
    unsigned short usCapacity;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

class NiSwitchNode : public NiNode {
public:
    NiAVObject *GetActiveChild() const;
    void SetIndex(int aIndex);
};

class TaskQueueInterface {
public:
    void QueueSetSwitchnodeIndex(TESObjectREFR *apRef, unsigned int aIndex);
};

enum ENUM_FORM_ID { kFORM_FLOR = 0x28, kFORM_TREE = 0x29 };
class TESForm {
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)formType; }
    char pad00[0x10];
    unsigned int formFlags;
    char pad14[0x1a - 0x14];
    unsigned char formType;
    char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm {
public:
    char pad20[0xe0 - 0x20];
    TESForm *pObjectReference;
};

namespace {
struct FloraAlphaTestSetter {
    bool bAlphaTest;
};
struct VisitorA {
    bool bFlag;
};
struct VisitorB {
    bool bFlag;
};
}

extern const NiRTTI NiSwitchNode_ms_RTTI;          // NiSwitchNode::ms_RTTI
extern TaskQueueInterface *TaskQueueInterface_pInstance;   // TaskQueueInterface singleton
extern void *BSShaderManager_St;
extern int BSVisit_TraverseScenegraphGeometries_FloraAlphaTestSetter(NiAVObject *apAVObject, FloraAlphaTestSetter &arVisitor);
extern int BSVisit_TraverseScenegraphAVObjects_lambda_1649b116(NiAVObject *apAVObject, VisitorA &arVisitor);
extern int BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a(NiAVObject *apAVObject, VisitorB &arVisitor);

class TESProduceForm {
public:
    static void UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D);
};

// src: PC_PDB_2019 0x1401626d0
void TESProduceForm::UpdateProduce3D(TESObjectREFR &arRef, NiAVObject *apRef3D, bool aDeferUpdate3D)
{
    FloraAlphaTestSetter alphaset;
    if (!apRef3D)
        return;
    ENUM_FORM_ID eType = arRef.pObjectReference->GetFormType();
    if (eType != kFORM_FLOR && eType != kFORM_TREE)
        return;
    NiNode *pNode = apRef3D->IsNode();
    if (!pNode)
        return;
    NiSwitchNode *pSwitch = 0;
    if (pNode->usSize > 0) {
        NiAVObject *pChild = pNode->ppChildren[0];
        if (pChild && pChild->GetRTTI() == &NiSwitchNode_ms_RTTI)
            pSwitch = static_cast<NiSwitchNode *>(pChild);
    }
    if (pSwitch) {
        if (pSwitch->usESize == 2) {
            unsigned int uiIndex = (arRef.formFlags >> 13) & 1;
            if (aDeferUpdate3D) {
                TaskQueueInterface_pInstance->QueueSetSwitchnodeIndex(&arRef, uiIndex);
            } else {
                VisitorA kVisitorA;
                VisitorB kVisitorB;
                void *pManager = BSShaderManager_St;
                NiAVObject *pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorA = VisitorA();
                    BSVisit_TraverseScenegraphAVObjects_lambda_1649b116(pActive, kVisitorA);
                }
                pSwitch->SetIndex(uiIndex);
                pActive = pSwitch->GetActiveChild();
                if (pManager && pActive) {
                    kVisitorB = VisitorB();
                    BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a(pActive, kVisitorB);
                }
                NiUpdateData upd;
                pSwitch->Update(upd);
            }
        }
    } else {
        alphaset.bAlphaTest = (arRef.formFlags >> 13) & 1;
        BSVisit_TraverseScenegraphGeometries_FloraAlphaTestSetter(pNode, alphaset);
    }
}
}   // namespace ns_TESProduceForm_UpdateProduce3D

// @f4 0x140162870  shared/formcomponents/TESProduceForm.cpp:318

class ExtraDataList;
void* TESForm_GetFormComponent_2(ExtraDataList* list, uint32_t type);

class TESObjectREFR;
void TESForm_SetEmpty(TESObjectREFR* ref, bool flag);
void TESProduceForm_UpdateProduce3D(TESObjectREFR* ref, void* data, bool flag);
void* TESObjectREFR_GetOriginalObjectReference(TESObjectREFR* ref);

struct ResetEvent {
    __forceinline ResetEvent(void* cell, TESObjectREFR* ref) : cell(cell), ref(ref), extra(0) {}

    void* cell;
    TESObjectREFR* ref;
    void* extra;
};

struct EventSource;
EventSource* TESHarvestEvent_QEventSource();
void BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(EventSource* source, const ResetEvent& event);

class TESObjectREFR {
public:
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
    virtual void ClearFlags(uint32_t flags);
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
    virtual void* GetLinked();

    uint8_t unk08[0xd8];
    ExtraDataList* extraList;
};

// Resets the reference when it has the reset data; returns whether it did.
bool TESProduceForm::SetHarvested(TESObjectREFR* ref, bool flag) {
    if (ref && TESForm_GetFormComponent_2(ref->extraList, 0x44525043)) {
        ref->ClearFlags(0x200000);
        TESForm_SetEmpty(ref, flag);
        if (ref->GetLinked()) {
            TESProduceForm_UpdateProduce3D(ref, ref->GetLinked(), true);
        }
        ResetEvent event(TESObjectREFR_GetOriginalObjectReference(ref), ref);
        BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(TESHarvestEvent_QEventSource(), event);
        return true;
    }
    return false;
}


// @f4 0x140162970  shared/formcomponents/TESProduceForm.cpp:45
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_TESHarvestEvent_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_TESProduceForm;
extern uint32_t S20_TESProduceForm;
extern void atexit_TESHarvestEvent_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* TESHarvestEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S20_TESProduceForm & initialized) == 0) {
        S20_TESProduceForm |= initialized;
        evtSource_TESProduceForm.Initialize();
        atexit_atonexit(&atexit_TESHarvestEvent_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESProduceForm;
}
}   // namespace ns_TESHarvestEvent_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140162a10  shared/formcomponents/TESProduceForm.cpp:62
namespace ns_TESHarvestEvent_NotifyOfHarvest {
uint64_t TESHarvestEvent_QEventSource();
void BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(uint64_t object, uint64_t* values);

void TESHarvestEvent_NotifyOfHarvest(uint64_t apItem, uint64_t apReference, uint64_t apBy)
{
    uint64_t values[3] = { apItem, apReference, apBy };
    uint64_t object = TESHarvestEvent_QEventSource();
    BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(object, values);
}
}   // namespace ns_TESHarvestEvent_NotifyOfHarvest

// @f4 0x140162a40  shared/formcomponents/TESProduceForm.cpp:414
// src: reasoned callback enabling an object with a nonempty virtual query.
uint32_t EnableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    true);
  }
  return 0;
}

// @f4 0x140162a80  shared/formcomponents/TESProduceForm.cpp:419

int TESProduceForm_lambda_1649b116_helper_func_cdecl(NiAVObject* object)
{
    if (object->IsLight())
        object->SetAppCulled(1);
    return 0;
}

// @f4 0x140162ad0  shared/formcomponents/TESProduceForm.cpp:431
// src: reasoned callback disabling an object with a nonempty virtual query.
uint32_t DisableQueriedObject(void *, void *object) {
  typedef void *(*Query)(void *);
  if (reinterpret_cast<Query>((*static_cast<void ***>(object))[20])(object)) {
    typedef void (*SetEnabled)(void *, bool);
    reinterpret_cast<SetEnabled>((*static_cast<void ***>(object))[45])(object,
                                                                    false);
  }
  return 0;
}

// @f4 0x140162b10  shared/formcomponents/TESProduceForm.cpp:436
namespace ns_TESProduceForm_lambda_71105d9a_helper_func_cdecl {
class NiAVObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight();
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
    virtual void SetAppCulled(void* context);
};

int TESProduceForm_lambda_71105d9a_helper_func_cdecl(NiAVObject* apObj)
{
    if (apObj->IsLight())
        apObj->SetAppCulled(0);
    return BSVisit::Continue;
}
}   // namespace ns_TESProduceForm_lambda_71105d9a_helper_func_cdecl

// @f4 0x140162b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESProduceForm_lambda_e25c1e7b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESProduceForm_lambda_e25c1e7b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESProduceForm_lambda_e25c1e7b_operator_call

// @f4 0x140162bf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESProduceForm_lambda_5663f41e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESProduceForm_lambda_5663f41e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESProduceForm_lambda_5663f41e_operator_call

// @f4 0x140162c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESProduceForm_lambda_e7f54d15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESProduceForm_lambda_e7f54d15_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESProduceForm_lambda_e7f54d15_operator_call

// @f4 0x140162cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESProduceForm_lambda_e7f54d15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESProduceForm_lambda_e7f54d15_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESProduceForm_lambda_e7f54d15_helper_func_cdecl

// @f4 0x140162d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESProduceForm_lambda_24aa363e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESProduceForm_lambda_24aa363e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESProduceForm_lambda_24aa363e_operator_call

// @f4 0x140162d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESProduceForm_lambda_24aa363e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESProduceForm_lambda_24aa363e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESProduceForm_lambda_24aa363e_helper_func_cdecl

// @f4 0x140162e10  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESHarvestEvent_ItemHarvested_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140162e60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESHarvestEvent_ItemHarvested {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESHarvestEvent_ItemHarvested(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& arArray, BSTEventSinkTESHarvestEvent_ItemHarvested*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESHarvestEvent_ItemHarvested

// @f4 0x140162eb0  bscore/bstarrayalg.h:197
namespace ns_Find_PickRefStateChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_PickRefStateChangedEvent_ArrayEqualFunctor(BSTEventSinkPickRefStateChangedEventPtrArray& arArray, BSTEventSinkPickRefStateChangedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkPickRefStateChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPickRefStateChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PickRefStateChangedEvent_ArrayEqualFunctor

// @f4 0x140162f00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_PickRefStateChangedEvent(BSTEventSinkPickRefStateChangedEventPtrArray& arArray, BSTEventSinkPickRefStateChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140162f70  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")
namespace ns_TESForm_InitItemTT_TESBoundObject {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESBoundObject_DEFINED
#define F4_FORM_REFERENCE_TESBoundObject_DEFINED
class TESBoundObject : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESBoundObject(FormReference<TESBoundObject>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESBoundObject*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESBoundObject
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESBoundObject_DEFINED")

// @f4 0x140162ff0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PickRefStateChangedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
void* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_PickRefStateChangedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_PickRefStateChangedEvent

// @f4 0x140163020  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PickRefStateChangedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
void* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_PickRefStateChangedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_PickRefStateChangedEvent

// @f4 0x140163050  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESHarvestEvent_ItemHarvested_ArrayEqualFunctor {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTEventSink<TESHarvestEvent::ItemHarvested>*>: tells whether two items are the same.
struct BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor {
    bool operator()(const BSTEventSinkTESHarvestEvent_ItemHarvested* a, const BSTEventSinkTESHarvestEvent_ItemHarvested* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESHarvestEvent_ItemHarvested_ArrayEqualFunctor(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& arArray, BSTEventSinkTESHarvestEvent_ItemHarvested*& arValue, BSTEventSinkTESHarvestEvent_ItemHarvestedEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESHarvestEvent_ItemHarvested_ArrayEqualFunctor

// @f4 0x1401630b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESHarvestEvent_ItemHarvested {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESHarvestEvent_ItemHarvested(BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray& arArray, BSTEventSinkTESHarvestEvent_ItemHarvested*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHarvestEvent_ItemHarvested**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESHarvestEvent_ItemHarvested

// @f4 0x140163110  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PickRefStateChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent>*, BSTEventSink<PickRefStateChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefStateChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefStateChangedEvent* a, const BSTEventSinkPickRefStateChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_PickRefStateChangedEvent_ArrayEqualFunctor(BSTEventSinkPickRefStateChangedEventPtrArray& arArray, BSTEventSinkPickRefStateChangedEvent*& arValue, BSTEventSinkPickRefStateChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPickRefStateChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PickRefStateChangedEvent_ArrayEqualFunctor

// @f4 0x140163170  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_PickRefStateChangedEvent(BSTEventSinkPickRefStateChangedEventPtrArray& arArray, BSTEventSinkPickRefStateChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefStateChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PickRefStateChangedEvent

// @f4 0x1401631d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PickRefStateChangedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
Owner* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_PickRefStateChangedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PickRefStateChangedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PickRefStateChangedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PickRefStateChangedEvent

// @f4 0x140163220  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1649b116 {
class NiNode;

class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* GetAsNiNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight();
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
    virtual void SetAppCulled(bool a_flag);
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject* GetAt(uint32_t a_index) const { return data[a_index]; }
    uint16_t GetSize() const { return size; }

    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    NiTObjectArray children;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_1649b116(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (apAVObject->IsLight()) {
            apAVObject->SetAppCulled(true);
        }
        NiNode* node = apAVObject->GetAsNiNode();
        if (node) {
            uint32_t count = node->children.GetSize();
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1) {
                    break;
                }
                result = BSVisit_TraverseScenegraphAVObjects_lambda_1649b116(node->children.GetAt(i), visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_1649b116

// @f4 0x1401632f0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a {
struct NiAVObject;

struct NiPointer {
    NiAVObject* ptr;
    operator NiAVObject*() const { return ptr; }
};

struct NiTArray {
    void* vtbl;
    NiPointer* data;
    uint16_t size;
    uint16_t esize;
};

struct Node {
    uint64_t pad[0x24];
    NiTArray children;
};

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual Node* v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void* IsLight();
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
    virtual void SetAppCulled(void* arg);
};

int BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (apAVObject->IsLight()) {
            apAVObject->SetAppCulled(nullptr);
        }
        Node* node = apAVObject->v4();
        if (node) {
            uint32_t count = node->children.esize;
            for (uint32_t i = 0; i < count && result != 1; ++i) {
                result = BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a(node->children.data[i], visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_71105d9a

// @f4 0x1401633c0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_FloraAlphaTestSetter {
class NiNode;
class BSShaderProperty;
class BSGeometry;

class NiAVObject
{
public:
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();  // slot 10
};

class BSGeometry : public NiAVObject
{
public:
    char pad008[0x130 - 0x8];
    BSShaderProperty* pShaderProperty;   // +0x130
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;                    // +0x00
    unsigned short m_usMaxSize;    // +0x08
    unsigned short m_usSize;       // +0x0a
    unsigned short m_usESize;      // +0x0c
    unsigned short m_usGrowBy;     // +0x0e
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};


class NiNode : public NiAVObject
{
public:
    char pad008[0x128 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

class BSShaderProperty
{
public:
    char pad00[0x2a];
    unsigned char ucAlphaTestRef;
};

extern uint32_t iFloraFullAlpha_uValue_str;   // alpha-test reference used when the flora flag is clear
extern uint32_t iFloraEmptyAlpha_uValue_str;   // alpha-test reference used when it is set

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        BSGeometry* pGeometry = apAVObject->IsGeometry();
        if (pGeometry)
        {
            eResult = visitor(pGeometry);
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                unsigned int uiCount = pNode->m_kChildren.GetSize();
                for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                    eResult = TraverseScenegraphGeometries(pNode->m_kChildren.GetAt(i), visitor);
            }
        }
    }
    return eResult;
}
}

namespace
{
    // Swaps each geometry's alpha-test reference between the two flora values.
    struct FloraAlphaTestSetter
    {
        bool bEnable;
        BSVisit::BSVisitControl operator()(BSGeometry* apGeometry) const
        {
            BSShaderProperty* pProperty = apGeometry->pShaderProperty;
            if (pProperty)
            {
                unsigned int uiRef = pProperty->ucAlphaTestRef;
                if (bEnable)
                {
                    if (uiRef == iFloraFullAlpha_uValue_str)
                        pProperty->ucAlphaTestRef = (unsigned char)iFloraEmptyAlpha_uValue_str;
                }
                else if (uiRef == iFloraEmptyAlpha_uValue_str)
                    pProperty->ucAlphaTestRef = (unsigned char)iFloraFullAlpha_uValue_str;
            }
            return BSVisit::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x1401633c0
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphGeometries<FloraAlphaTestSetter>(NiAVObject*, FloraAlphaTestSetter&);
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_FloraAlphaTestSetter

// @f4 0x1401634c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESHarvestEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESHarvestEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESHarvestEvent

// @f4 0x1401634e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_PickRefStateChangedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_PickRefStateChangedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140163540  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_TESHarvestEvent_ItemHarvested_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401635b0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_PickRefStateChangedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_PickRefStateChangedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_PickRefStateChangedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401637d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESHarvestEvent {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESHarvestEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::BSTArray_dtor_TESHarvestEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESHarvestEvent

// @f4 0x140163810  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_PickRefStateChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_dtor_BSTEventSink_PickRefStateChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140163890
namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_dtor {
struct TESHarvestEvent_ItemHarvestedSink;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct TESHarvestEvent_ItemHarvestedSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<TESHarvestEvent::ItemHarvested>
struct TESHarvestEvent_ItemHarvestedSource {
    BSSpinLock lock;
    TESHarvestEvent_ItemHarvestedSinkPtrArray sinks;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingRegisters;
    TESHarvestEvent_ItemHarvestedSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_TESHarvestEvent_ItemHarvested_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void TESHarvestEvent_ItemHarvestedSource::BSTEventSource_TESHarvestEvent_ItemHarvested_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_dtor

// @f4 0x140163930
namespace ns_BSTEventSource_PickRefStateChangedEvent_dtor {
struct PickRefStateChangedEventSink;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct PickRefStateChangedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<PickRefStateChangedEvent>
struct PickRefStateChangedEventSource {
    BSSpinLock lock;
    PickRefStateChangedEventSinkPtrArray sinks;
    PickRefStateChangedEventSinkPtrArray pendingRegisters;
    PickRefStateChangedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_PickRefStateChangedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void PickRefStateChangedEventSource::BSTEventSource_PickRefStateChangedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_PickRefStateChangedEvent_dtor

// @f4 0x140163a20
namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PickRefStateChangedEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PickRefStateChangedEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PickRefStateChangedEvent_dtor()
{
    BSTEventSource_PickRefStateChangedEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_dtor

// @f4 0x140163b10  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESBoundObject_operator_call {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESBoundObject.
TESBoundObject* TESForm_DefaultFormIDResolver_TESBoundObject_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESBoundObject_operator_call

// @f4 0x140163b90
namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_PickRefStateChangedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfPickRefStateChangedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfPickRefStateChangedEvent(void* object, uint32_t flags) {
    BSTEventSource_PickRefStateChangedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_scalar_deleting_dtor

// @f4 0x140163c00
namespace ns_TESProduceForm_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BaseFormComponent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESProduceForm_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BaseFormComponent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESProduceForm_scalar_deleting_dtor

// @f4 0x140163c50  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_TESHarvestEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x140163cb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PickRefStateChangedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_PickRefStateChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefStateChangedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_BSTEventSink_PickRefStateChangedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefStateChangedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefStateChangedEvent**>(data)[index]) BSTEventSinkPickRefStateChangedEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefStateChangedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140163d10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESHarvestEvent {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESHarvestEvent

// @f4 0x140163d50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefStateChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140163dc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESHarvestEvent {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESHarvestEvent

// @f4 0x140163df0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPickRefStateChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140163e50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESHarvestEvent {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESHarvestEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_TESHarvestEvent

// @f4 0x140163e60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PickRefStateChangedEvent()
{
}

// @f4 0x140163e70  bscore/BSTOptional.h:368
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

void BSTOptional_bool_DestructValue(UnkObject* self) {
    self->unk01 = 0;
}

// @f4 0x140163f60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PickRefStateChangedEvent {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_PickRefStateChangedEvent

// @f4 0x140163f90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PickRefStateChangedEvent {
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePickRefStateChangedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
};

extern BSTGlobalEvent_EventSourcePickRefStateChangedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>
struct BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePickRefStateChangedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global->~BSTGlobalEvent_EventSourcePickRefStateChangedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_PickRefStateChangedEvent

// @f4 0x140163fc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESHarvestEvent {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
}
}   // namespace ns_BSTArray_MoveItems_TESHarvestEvent

// @f4 0x140163ff0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPickRefStateChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPickRefStateChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140164020  bscore/bstevent.h:207
namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_TESHarvestEvent_ItemHarvested_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_Notify

// @f4 0x140164320  bscore/bstevent.h:207
namespace ns_BSTEventSource_PickRefStateChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PickRefStateChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PickRefStateChangedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PickRefStateChangedEvent_Notify

// @f4 0x140164640  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


struct PickRefStateChangedEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PickRefStateChangedEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ProcessEvent

// @f4 0x140164710  bscore/bstevent.h:131
namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_RegisterSink {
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
void BSTEventSource_TESHarvestEvent_ItemHarvested_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_RegisterSink

// @f4 0x1401648c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESHarvestEvent {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESHarvestEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::BSTArray_RemoveFast_TESHarvestEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESHarvestEvent

// @f4 0x140164920  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkPickRefStateChangedEventPtrArray::BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_PickRefStateChangedEvent

// @f4 0x140164990  gamebryo/corelibs/nimain/NiSwitchNode.inl:25
namespace ns_NiSwitchNode_SetIndex {
extern "C" void NiAVObject_SetScenegraphChange(void* self);

struct NiAVObject {
    uint8_t unk00[0x132];
    uint16_t scenegraphChange;
    uint8_t unk134[0x10];
    int32_t lastScenegraphChange;
};

extern "C" void NiSwitchNode_SetIndex(NiAVObject* self, int32_t aIndex)
{
    if (aIndex >= -1) {
        uint16_t scenegraphChange = self->scenegraphChange;
        if (aIndex < (int32_t)scenegraphChange) {
            if (self->lastScenegraphChange != aIndex) {
                NiAVObject_SetScenegraphChange(self);
            }
            self->lastScenegraphChange = aIndex;
        }
    }
}
}   // namespace ns_NiSwitchNode_SetIndex

// @f4 0x1401649f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_TESHarvestEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_TESHarvestEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_TESHarvestEvent_ItemHarvested_UnregisterSink

// @f4 0x1429aca30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESProduceForm {
extern float DEG_1_TESProduceForm;
extern float DEG_15_TESProduceForm;

// Derives one global setting from another at startup.
void init_DEG_15_TESProduceForm()
{
    DEG_15_TESProduceForm = DEG_1_TESProduceForm * 15.0f;
}
}   // namespace ns_init_DEG_15_TESProduceForm

// @f4 0x1429aca50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESProduceForm {
extern float DEG_TO_RAD_TESProduceForm;
extern float DEG_1_TESProduceForm;

void init_DEG_1_TESProduceForm()
{
    DEG_1_TESProduceForm = DEG_TO_RAD_TESProduceForm;
}
}   // namespace ns_init_DEG_1_TESProduceForm

// @f4 0x1429aca70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESProduceForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESProduceForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESProduceForm, 0);
}

// @f4 0x1429aca80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESProduceForm {
extern float fHk2BSScaleSC_TESProduceForm;
extern float fBS2HkScaleSC_TESProduceForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESProduceForm()
{
    fBS2HkScaleSC_TESProduceForm = 1.0f / fHk2BSScaleSC_TESProduceForm;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESProduceForm

// @f4 0x1429acaa0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESProduceForm {
extern float DEG_15_TESProduceForm;
extern float fMaxAngleToConsiderForwardC_TESProduceForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESProduceForm()
{
    fMaxAngleToConsiderForwardC_TESProduceForm = DEG_15_TESProduceForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESProduceForm

// @f4 0x1429acac0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESProduceForm {
extern float DEG_1_TESProduceForm;
extern float fSmallAngleS_TESProduceForm;

void init_Movement_Constants_fSmallAngleS_TESProduceForm()
{
    fSmallAngleS_TESProduceForm = DEG_1_TESProduceForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESProduceForm

// @f4 0x1429acae0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESProduceForm {
extern float DEG_1_TESProduceForm;
extern float fSmallAngleSpeedS_TESProduceForm;

void init_Movement_Constants_fSmallAngleSpeedS_TESProduceForm()
{
    fSmallAngleSpeedS_TESProduceForm = DEG_1_TESProduceForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESProduceForm

// @f4 0x1429acb00  shared/formcomponents/TESProduceForm.cpp:38
namespace ns_init_iFloraEmptyAlpha {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iFloraEmptyAlpha[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iFloraEmptyAlpha();
int atexit_atonexit(void (*callback)());

// src: string iFloraEmptyAlpha; registers the game setting and its exit handler.
int RegisterIFloraEmptyAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iFloraEmptyAlpha);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iFloraEmptyAlpha);
}
}   // namespace ns_init_iFloraEmptyAlpha

// @f4 0x1429acb60  shared/formcomponents/TESProduceForm.cpp:39
namespace ns_init_iFloraFullAlpha {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char iFloraFullAlpha[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_iFloraFullAlpha();
int atexit_atonexit(void (*callback)());

// src: string iFloraFullAlpha; registers the game setting and its exit handler.
int RegisterIFloraFullAlpha() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(iFloraFullAlpha);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_iFloraFullAlpha);
}
}   // namespace ns_init_iFloraFullAlpha

// @f4 0x1429acbc0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESProduceForm {
extern "C" float fBS2HkScaleSC_TESProduceForm;
extern "C" float vBS2HkScaleSC_TESProduceForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESProduceForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESProduceForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESProduceForm()
{
    float v = fBS2HkScaleSC_TESProduceForm;
    vBS2HkScaleSC_TESProduceForm = v;
    vBS2HkScaleSC_m128_f32_1_TESProduceForm = v;
    vBS2HkScaleSC_m128_f32_2_TESProduceForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESProduceForm

// @f4 0x1429acbf0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESProduceForm {
extern "C" float fHk2BSScaleSC_TESProduceForm;
extern "C" float vHk2BSScaleSC_TESProduceForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESProduceForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESProduceForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESProduceForm()
{
    float v = fHk2BSScaleSC_TESProduceForm;
    vHk2BSScaleSC_TESProduceForm = v;
    vHk2BSScaleSC_m128_f32_1_TESProduceForm = v;
    vHk2BSScaleSC_m128_f32_2_TESProduceForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESProduceForm

// @f4 0x142b581f0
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

// @f4 0x142b58280
namespace ns_atexit_TESHarvestEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TESHarvestEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESProduceForm;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESProduceForm;
extern ElementArray evtSource_pSinksA_pBuffer_TESProduceForm;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TESHarvestEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_TESHarvestEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESProduceForm);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESProduceForm);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESProduceForm);
}
}   // namespace ns_atexit_TESHarvestEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b58370
namespace ns_atexit_iFloraEmptyAlpha {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iFloraEmptyAlpha".
extern SettingT<GameSettingCollection> iFloraEmptyAlpha;

// Exit-time destructor of the game setting "iFloraEmptyAlpha".  src: STRING "iFloraEmptyAlpha" (the setting's key)
void DestroyGameSetting_iFloraEmptyAlpha()
{
    iFloraEmptyAlpha.~SettingT();
}
}   // namespace ns_atexit_iFloraEmptyAlpha

// @f4 0x142b583b0
namespace ns_atexit_iFloraFullAlpha {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iFloraFullAlpha".
extern SettingT<GameSettingCollection> iFloraFullAlpha;

// Exit-time destructor of the game setting "iFloraFullAlpha".  src: STRING "iFloraFullAlpha" (the setting's key)
void DestroyGameSetting_iFloraFullAlpha()
{
    iFloraFullAlpha.~SettingT();
}
}   // namespace ns_atexit_iFloraFullAlpha
