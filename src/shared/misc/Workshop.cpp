// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BaseFormComponent.h"
#include <stdlib.h>
#include <type_traits>
#include <functional>
#include <stddef.h>
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <vector>
#include <memory>
#include <xutility>
#include <emmintrin.h>
#include <utility>
#include <float.h>
#include "shared/BlockTree.h"
#include "shared/CallbackCapture.h"
#include "shared/CallbackImpl.h"
#include "shared/CallbackOwner.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/Form.h"
#include "shared/LookupKey.h"
#include "shared/MessageData.h"
#include "shared/PoolState.h"
#include "shared/QueryFilterData.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/ReferenceHandle.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TargetHandle.h"
#include "shared/TreeBlock.h"
#include "BSPointerHandle.h"
#include "TESFileContainer.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSReadWriteLock.h"
#include "shared/BSTArrayIterator.h"
#include "BSTSingletonImplicit.h"
#include "hknpCollisionTypes.h"
#include "hknpSolverInfo.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hknpShapeKeyPath.h"
#include "hkcdRay.h"
#include "shared/BGSLocalizedString.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTEventSink.h"
#include "BSExtraData.h"
#include "shared/Visitor.h"
#include "IKeywordFormBase.h"
#include "shared/HandleRefObject.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "BSTArray_inst.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/HashEntry.h"
#include "havok_base.h"
#include "types/ScrapHeap.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "types/BaseExtraList.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSMusicType.h"
#include "types/BGSEncounterZone.h"
#include "types/OverrideData.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSKeywordForm.h"
#include "NiAVObject.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdPair.h"
#include "types/hkGeometry.h"
#include "types/TESFaction.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "types/LOADED_REF_DATA.h"
#include "types/GridCellArray.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hknpShapeTagCodec.h"
#include "enums/BSContainer.h"

// @f4 0x14021d3b0  shared/misc/Workshop.cpp:1062
namespace ns_Workshop_lambda_a0bd3c64_operator_call {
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
extern int Workshop_lambda_e75324c6_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;

int Workshop_lambda_a0bd3c64_operator_call(EvaluationState* state, ObjectReference* it)
{
    if (!(state->handle->instance != 0 &&
          it->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr &&
          ConnectPointNamesMatch(state->handle->instance, &it->object->payload))) {
        if (state->handle->instance == 0)
            return Workshop_lambda_e75324c6_operator_call(state->context, it);
        return BSContainer::Continue;
    }
    return Workshop_lambda_e75324c6_operator_call(state->context, it);
}
}   // namespace ns_Workshop_lambda_a0bd3c64_operator_call

// @f4 0x14021d440  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_e4fa9703_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* WorkshopStackedItemParentObject_pForm;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Workshop_HandleUnsupportedItem(void*, void*);
void* ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int Workshop_lambda_e4fa9703_operator_call(Object* apArg1, void* arhItem)
{
    void* spchild;
    int tmp2;
    StackObj20 tmp3;
    spchild = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    void* value11 = spchild;
    if (spchild != 0)
    {
        Object4* value2 = (Object4*)spchild;
        unsigned char result2 = TESObjectREFR_IsSpline(spchild);
        if (result2 == 0)
        {
            Workshop_HandleUnsupportedItem(apArg1->m0->m0, value2);
            tmp2 = apArg1->m8->m0 + 1;
            if (WorkshopStackedItemParentObject_pForm != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(value6, &tmp3, WorkshopStackedItemParentObject_pForm);
            }
        }
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value11 = value2;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_e4fa9703_operator_call

// @f4 0x14021d520  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_1e128cbe_operator_call {
struct ExtraDataList;
struct VisitState;
struct ReferenceFilter;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    NiRefObject handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceFilter* filter;
    const float* threshold;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* WorkshopStackedItemParentObject_pForm;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void Workshop_PrepareToMoveStackedItem(TESObjectREFR* reference, ReferenceFilter* filter, float threshold);
void ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int Workshop_lambda_1e128cbe_operator_call(const VisitContext* context, const ReferenceHandle* arhItem)
{
    TESObjectREFR* spchild = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    TESObjectREFR* reference = spchild;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            Workshop_PrepareToMoveStackedItem(reference, context->collector->filter, *context->collector->threshold);

            const uint32_t nextDepth = *context->depth + 1;
            VisitState* state = WorkshopStackedItemParentObject_pForm;
            if (state)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(reference->extraList, &nested, state);
            }
        }
        reference->handle.Release();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_1e128cbe_operator_call

// @f4 0x14021d600  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_19e96a0f_operator_call {
extern void* WorkshopStackedItemParentObject_pForm;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Object {
    uint64_t unk00[2];
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    Inner inner;
    uint64_t unk30[26];
    void* unk100;

    bool GetFlag11() const { return ((flags >> 11) & 1) != 0; }
};

struct Manager {
    void* unk00;
    uint32_t* count;
};

struct Pair {
    void* first;
    uint32_t* second;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void** b);
bool TESObjectREFR_IsSpline(Object* a);
void TESObjectREFR_Enable(Object* a, int b);
void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(void* a, Pair* b, void* c);

int32_t Workshop_lambda_19e96a0f_operator_call(Manager* manager, void* arhItem)
{
    void* spchild = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    Object* obj = (Object*)spchild;
    if (obj != nullptr)
    {
        if (!TESObjectREFR_IsSpline(obj))
        {
            if (obj->GetFlag11())
            {
                TESObjectREFR_Enable(obj, 0);
            }
            uint32_t newCount = *manager->count + 1;
            if (WorkshopStackedItemParentObject_pForm != nullptr)
            {
                Pair p;
                p.first = manager->unk00;
                p.second = &newCount;
                ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(obj->unk100, &p, WorkshopStackedItemParentObject_pForm);
            }
        }
        Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
        if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))inner->vtbl[1])(inner);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_19e96a0f_operator_call

// @f4 0x14021d6e0  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_3425b214_operator_call {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long m_uiRefCount;
};

struct HandleTarget
{
	uint64_t unk00;
	uint64_t unk08;
	uint32_t flags;
	uint32_t unk14;
	uint64_t unk18;
	NiRefObject handle;
	uint8_t unk30[0xd0];
	void* extraData;

	bool IsFlagged() const { return ((flags >> 11) & 1) != 0; }
};

struct HandleVisitContext
{
	void** owner;
	uint32_t* counter;
};

struct ExtraVisitArgs
{
	void** owner;
	uint32_t* index;
};

extern void* WorkshopStackedItemParentObject_pForm;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* handle, HandleTarget** target);
bool TESObjectREFR_IsSpline(HandleTarget* target);
HandleTarget** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* owner);
void ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(void* extraData, ExtraVisitArgs* args, void* manager);

// Visits one handle: records flagged targets in the owner's slot and passes the next index to the extra data.
uint32_t Workshop_lambda_3425b214_operator_call(HandleVisitContext* context, void* arhItem)
{
	HandleTarget* spchild = NULL;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
	HandleTarget* object = spchild;
	if (!object)
		return BSContainer::Continue;
	if (!TESObjectREFR_IsSpline(object))
	{
		if (object->IsFlagged())
		{
			void* owner = *context->owner;
			HandleTarget** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(owner);
			if (slot)
				*slot = object;
		}
		uint32_t index = *context->counter + 1;
		void* manager = WorkshopStackedItemParentObject_pForm;
		if (manager)
		{
			ExtraVisitArgs args = { context->owner, &index };
			ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(object->extraData, &args, manager);
		}
	}
	object->handle.DecRefHandle();
	return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_3425b214_operator_call

// @f4 0x14021d7d0  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_6cf27b34_operator_call {
struct NiRefObject {
    virtual void v0();
    virtual void Destroy();
    uint32_t m_uiRefCount;
};

struct Head {
    virtual void h0();
    char pad[8];
    uint32_t flags;         // 0x10
    bool Bit11() const { return (flags >> 11) & 1; }
    char pad2[0xc];
};

struct Form : Head, NiRefObject {
    char pad3[0xd0];
    void* component;        // 0x100
};

struct Args {
    void* a;
    uint32_t* b;
};

struct Owner {
    void* first;
    int* counter;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* key, Form** out);
bool TESObjectREFR_IsSpline(Form* f);
void TESObjectREFR_Enable(Form* f, int arg);
void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(void* component, Args* args, void* dat);
extern void* WorkshopStackedItemParentObject_pForm;

int Workshop_lambda_6cf27b34_operator_call(Owner* self, void* arhItem)
{
    Form* spchild = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    Form* form = spchild;
    if (form) {
        if (!TESObjectREFR_IsSpline(form)) {
            if (form->Bit11())
                TESObjectREFR_Enable(form, 0);
            uint32_t count = *self->counter + 1;
            void* dat = WorkshopStackedItemParentObject_pForm;
            if (dat) {
                Args args;
                args.a = self->first;
                args.b = &count;
                ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(form->component, &args, dat);
            }
        }
        NiRefObject* b = form;
        if (((_InterlockedExchangeAdd((long*)&b->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            b->Destroy();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_6cf27b34_operator_call

// @f4 0x14021d8b0  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_7ea01dca_operator_call {
struct ExtraDataList;
struct VisitState;
struct ReferenceSet;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    NiRefObject handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceSet* visited;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* WorkshopStackedItemParentObject_pForm;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(ReferenceSet* visited, TESObjectREFR** key, TESObjectREFR** value);
void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int Workshop_lambda_7ea01dca_operator_call(const VisitContext* context, const ReferenceHandle* arhItem)
{
    TESObjectREFR* spchild = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    TESObjectREFR* reference = spchild;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            TESObjectREFR* key = reference;
            BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(context->collector->visited, &key, &key);

            const uint32_t nextDepth = *context->depth + 1;
            if (WorkshopStackedItemParentObject_pForm)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(reference->extraList, &nested, WorkshopStackedItemParentObject_pForm);
            }
        }
        reference->handle.Release();
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_7ea01dca_operator_call

// @f4 0x14021d9a0  shared/misc/Workshop.cpp:5245
namespace ns_Workshop_lambda_2babbac5_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    float m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* WorkshopStackedItemParentObject_pForm;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Workshop_PrepareToMoveStackedItem(void*, void*, float);
void* ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int Workshop_lambda_2babbac5_operator_call(Object* apArg1, void* arhItem)
{
    void* spchild;
    int tmp2;
    StackObj20 tmp3;
    spchild = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, &spchild);
    void* value11 = spchild;
    if (spchild != 0)
    {
        Object5* value2 = (Object5*)spchild;
        unsigned char result2 = TESObjectREFR_IsSpline(spchild);
        if (result2 == 0)
        {
            Workshop_PrepareToMoveStackedItem(value2, apArg1->m0->m0, apArg1->m0->m8->m0);
            tmp2 = apArg1->m8->m0 + 1;
            if (WorkshopStackedItemParentObject_pForm != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(value6, &tmp3, WorkshopStackedItemParentObject_pForm);
            }
        }
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value11 = value2;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_2babbac5_operator_call

// @f4 0x14021da80  shared/tesforms/world/BGSLocation.h:376
namespace ns_Workshop_lambda_5f65c589_operator_call {
class ObjectRefHandle
{
public:
    ObjectRefHandle() {}

    uint32_t handle;
};

class TESFileArray;
class TESForm
{
public:
    const void* const* vtable;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

extern const void* MapMarkerRefType_DO_pForm;

struct HandleEntry
{
    const void* owner;
    uint32_t formID;
};

struct HandleSearch
{
    HandleEntry* current;
    int* result;
    ObjectRefHandle** handle;

    int Workshop_lambda_5f65c589_operator_call(const HandleEntry& entry);
};

// Records the entry and, when it belongs to the tracked owner, resolves its
// reference handle; returns 0 to stop the walk, 1 to continue.
int HandleSearch::Workshop_lambda_5f65c589_operator_call(const HandleEntry& arNewData)
{
    current->owner = arNewData.owner;
    current->formID = arNewData.formID;
    HandleEntry* item = current;
    ObjectRefHandle** out = handle;
    int value = 1;
    if (MapMarkerRefType_DO_pForm && item->owner == MapMarkerRefType_DO_pForm)
    {
        TESForm* form = TESForm_GetFormByNumericID(item->formID);
        if (form && form->formType == 0x40)
        {
            **out = static_cast<TESObjectREFR*>(form)->GetHandle();
        }
        value = 0;
    }
    *result = value;
    return *result;
}
}   // namespace ns_Workshop_lambda_5f65c589_operator_call

// @f4 0x14021db30  shared/misc/Workshop.cpp:7716
namespace ns_Workshop_lambda_df16a1f2_operator_call {
uint64_t Workshop_AggregateItemAndCount_TESForm(uint64_t, uint64_t, uint32_t);

uint32_t Workshop_lambda_df16a1f2_operator_call(uint64_t self, uint64_t apComponent, uint64_t aCount)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1);
    Workshop_AggregateItemAndCount_TESForm(value2, apComponent, (value3 > static_cast<uint32_t>(aCount)) ? value4 : static_cast<uint32_t>(aCount));
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_df16a1f2_operator_call

// @f4 0x14021db70  shared/misc/Workshop.cpp:7734
namespace ns_Workshop_lambda_ecc49ca6_operator_call {
struct Target;
void Workshop_AggregateItemAndCount_TESForm(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Workshop_lambda_ecc49ca6_operator_call(Target** slot)
{
    Workshop_AggregateItemAndCount_TESForm(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_ecc49ca6_operator_call

// @f4 0x14021dbb0  game/ai/AIProcess.h:1441
namespace ns_Workshop_lambda_85e211b4_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Workshop_lambda_85e211b4_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_85e211b4_operator_call

// @f4 0x14021dc10  shared/extradata/BGSObjectInstanceExtra.h:190
namespace ns_Workshop_lambda_1e44b046_operator_call {
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t Workshop_lambda_b620b0be_operator_call(uint64_t, uint64_t);

uint32_t Workshop_lambda_1e44b046_operator_call(uint64_t self, uint64_t arMod, uint64_t arData)
{
    const uint8_t value41 = *reinterpret_cast<const uint8_t*>(arData + 0x6);
    if (!(value41 != 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(self);
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(value111);
        if ((value141 == 0) || !((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(arMod + 0x10)) >> 7)) & 1) != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self + 0x8);
            const uint64_t callResult411 = BGSConstructibleObject_FindRecipe(arMod);
            if (!((callResult411 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(callResult411 + 0x10)) >> 5)) & 1) != 0))) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value341);
                Workshop_lambda_b620b0be_operator_call(value621, callResult411);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_1e44b046_operator_call

// @f4 0x14021dc80  shared/tesforms/objects/TESObjectMISC.h:120
uint64_t Workshop_AggregateItemAndCount_TESForm(uint64_t, uint64_t, uint32_t);

uint32_t Workshop_lambda_4f1c626a_operator_call(uint64_t self, uint64_t apForm, uint64_t aCount)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apForm + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3);
    Workshop_AggregateItemAndCount_TESForm(value4, apForm, (value5 > static_cast<uint32_t>(aCount)) ? value6 : static_cast<uint32_t>(aCount));
    return 1;
}

// @f4 0x14021dcc0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_Workshop_lambda_b40b585f_operator_call {
// src: PC_PDB_2019 0x14021dcc0 (callees: BGSObjectInstanceExtra::GetModFromID(unsigned int),
//      BGSConstructibleObject::FindRecipe(TESForm const*); a for-each callback over an instance's mod entries)

class TESForm
{
public:
    bool TestFormFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    void* vtable00;
    uint64_t SourceFiles_pArray;
    uint32_t formFlags;   // 10
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSConstructibleObject : public TESForm
{
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t id);
};

struct ModEntry
{
    uint32_t modID;     // 00
    uint8_t index;      // 04
    uint8_t rank;       // 05
    uint8_t disabled;   // 06
};

struct RecipeList;
void Workshop_lambda_b620b0be_operator_call(RecipeList* list, BGSConstructibleObject* recipe);

struct Captures
{
    bool* skipFlagged;
    RecipeList** recipes;
};

struct Callback
{
    uint32_t Workshop_lambda_b40b585f_operator_call(const ModEntry& entry) const;

    Captures* captures;
};

uint32_t Callback::Workshop_lambda_b40b585f_operator_call(const ModEntry& arData) const
{
    BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(arData.modID);
    if (mod) {
        const Captures* c = captures;
        if (!arData.disabled && (!*c->skipFlagged || !mod->TestFormFlag(7))) {
            RecipeList** recipes = c->recipes;
            BGSConstructibleObject* recipe = BGSConstructibleObject::FindRecipe(mod);
            if (recipe && !recipe->TestFormFlag(5)) {
                Workshop_lambda_b620b0be_operator_call(*recipes, recipe);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Workshop_lambda_b40b585f_operator_call

// @f4 0x14021e1f0  VC/functional:673
namespace ns_std_function_ctor_lambda_054c0f92 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* heap, int* flag);
extern "C" void* MemoryManager_Allocate(void* heap, size_t sz, uint32_t a3, uint32_t a4);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl imp_Xbad_alloc_std_YAXXZ_address();
extern "C" void* std_Func_impl_vftable_lambda_054c0f92;

struct Lambda {
    uint64_t f0;
    uint64_t f8;
};

struct Impl {
    void* vftable;
    uint64_t f0;
    uint64_t f8;
};

struct Func {
    uint8_t unk00[0x18];
    Impl* impl;

    Func(const Lambda& fn);
};

// src: PC_PDB_2019 0x14021e1f0
Func::Func(const Lambda& _Func) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Impl* p = (Impl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!p) {
        imp_Xbad_alloc_std_YAXXZ_address();
    }
    p->vftable = &std_Func_impl_vftable_lambda_054c0f92;
    p->f0 = _Func.f0;
    p->f8 = _Func.f8;
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_054c0f92

// @f4 0x14021e2b0  VC/functional:673
namespace ns_std_function_ctor_lambda_0fbe6c20 {
extern "C" {
    extern uint64_t MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern const void* const std_Func_impl_vftable_lambda_0fbe6c20[];
    __declspec(dllimport, noreturn) void imp_Xbad_alloc_std_YAXXZ();
    void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
    void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair
{
    uint64_t first;
    uint64_t second;
};

struct FuncImpl
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

struct CallableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callable;
};

CallableHolder* std_function_ctor_lambda_0fbe6c20(CallableHolder* holder, const SourcePair* _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!impl)
        imp_Xbad_alloc_std_YAXXZ();

    impl->vtable = std_Func_impl_vftable_lambda_0fbe6c20;
    impl->unk08 = _Func->first;
    impl->unk10 = _Func->second;
    holder->callable = impl;

    return holder;
}
}   // namespace ns_std_function_ctor_lambda_0fbe6c20

// @f4 0x14021e5b0  VC/functional:673
namespace ns_std_function_ctor_lambda_99b9e662 {
extern "C" {

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_99b9e662[];
extern void (*imp_Xbad_alloc_std_YAXXZ_address)();

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

}

struct FuncImpl {
    const void* const* vtable;
    uint64_t data0;
    uint64_t data1;
    uint64_t unk18;
};

struct Source {
    uint64_t data0;
    uint64_t data1;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* func;
};

Container* std_function_ctor_lambda_99b9e662(Container* target, const Source* _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (impl == 0) {
        imp_Xbad_alloc_std_YAXXZ_address();
        __assume(0);
    }

    impl->vtable = std_Func_impl_vftable_lambda_99b9e662;
    impl->data0 = _Func->data0;
    impl->data1 = _Func->data1;
    target->func = impl;
    return target;
}
}   // namespace ns_std_function_ctor_lambda_99b9e662

// @f4 0x14021e6e0  VC/functional:673
namespace ns_std_function_ctor_lambda_ad2bacf6 {
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_ad2bacf6[];

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}
extern "C" void MemoryManager_UpdateInitState(uint64_t*, int*);
extern "C" void* MemoryManager_Allocate(uint64_t*, size_t, int, int);

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Impl {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Impl* impl;
};

Holder* std_function_ctor_lambda_ad2bacf6(Holder* holder, const Source* _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Impl* impl = (Impl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (!impl)
        std::_Xbad_alloc();

    impl->vtable = std_Func_impl_vftable_lambda_ad2bacf6;
    impl->unk08 = _Func->unk00;
    impl->unk10 = _Func->unk08;
    impl->unk18 = _Func->unk10;
    impl->unk20 = _Func->unk18;
    holder->impl = impl;
    return holder;
}
}   // namespace ns_std_function_ctor_lambda_ad2bacf6

// @f4 0x14021e7b0  VC/functional:673
namespace ns_std_function_ctor_lambda_c29ad068 {
// The local static's one-time guard and the object it guards.  src: modding community (game memory manager)
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

// Game allocator: this in rcx, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint64_t bytes, uint32_t align, uint8_t aligned);
// Local-static initializer: object pointer and guard.
extern "C" void MemoryManager_UpdateInitState(void* obj, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// vtable of the std::function implementation stored in the block.  src: RTTI/vtable
extern void* std_Func_impl_vftable_lambda_c29ad068;

struct Lambda {
    void* a;
    void* b;
};

struct Holder {
    unsigned char pad[0x18];
    void* callback;
};

Holder* std_function_ctor_lambda_c29ad068(Holder* self, Lambda* _Func)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 32, 0, 0);
    void* block = raw;
    if (!raw)
        std::_Xbad_alloc();

    *(void**)block = (void*)&std_Func_impl_vftable_lambda_c29ad068;
    ((void**)block)[1] = _Func->a;
    ((void**)block)[2] = _Func->b;
    self->callback = block;
    return self;
}
}   // namespace ns_std_function_ctor_lambda_c29ad068

// @f4 0x14021e9c0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator(void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator

// @f4 0x14021ea30  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TESForm_uint {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_TESForm_uint(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_TESForm_uint(void* aP0, uint32_t aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(aP0, aP1);
    return index;
}
}   // namespace ns_BSTArray_Add_TESForm_uint

// @f4 0x14021eb60  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSPointerHandleSmartPointer {
extern "C" void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSPointerHandleSmartPointer(Cls* self, void** aP0)
{
    void* p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self);
    if (p != nullptr) {
        *static_cast<void**>(p) = *aP0;
    }
    uint32_t result = self->count - 1;
    void* obj = *aP0;
    if (obj != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_Add_BSPointerHandleSmartPointer

// @f4 0x14021ebc0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_BSTTuple3_int {
struct RefCount {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref {
    char pad[0x20];
    RefCount count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

struct RefPtr { Ref* p; };

struct Item {
    Ref* ref;     // 0x00
    float value;            // 0x08
    uint32_t pad0c;
    int flags;              // 0x10
    uint32_t pad14;
};

class Array : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTTuple3(RefPtr* item, float value, int flags);
};

uint32_t Array::BSTArray_Add_BSTTuple3(RefPtr* aP0, float aP1, int aP2)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Item));
    if (index != 0xffffffff)
    {
        Ref* p = aP0->p;
        if (p)
            p->AddRef();
        Item* slot = &((Item*)data)[index];
        if (slot)
        {
            slot->value = aP1;
            slot->ref = p;
            slot->flags = aP2;
        }
        if (p)
            p->Release();
    }
    if (aP0->p)
        aP0->p->Release();
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple3_int

// @f4 0x14021ecb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter {
struct ScrapHeap;


// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class NiRefObject
{
public:
    virtual ~NiRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    NiRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter(TrackedObject** aP0)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *aP0;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*aP0)
        (*aP0)->counted.DecRef();
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_TESObjectREFR_BSScrapArrayAllocator_PlayerCharacter

// @f4 0x14021ee30  bscore/bstarrayalg.h:364
namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop {
struct ScratchHeap;
struct EntryPage;
struct QueueEntry;

struct PagedEntryList {
    ScratchHeap* heap;
    EntryPage* firstPage;
    EntryPage* tailPage;
    EntryPage* activePage;
    EntryPage* recycledPages;
    QueueEntry** writeCursor;
    QueueEntry** readCursor;
    uint32_t count;
};

struct EntryLocation {
    QueueEntry** slot;
};

uint32_t Find_Workshop(const PagedEntryList*, QueueEntry* const& entry, EntryLocation* location);
QueueEntry** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PagedEntryList*);

uint32_t AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop(PagedEntryList* arObjectArena, QueueEntry* const& arValue)
{
    EntryLocation location;
    uint32_t index = Find_Workshop(arObjectArena, arValue, &location);
    if (index == UINT32_MAX) {
        index = arObjectArena->count;
        QueueEntry** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(arObjectArena);
        if (slot)
            *slot = arValue;
    }
    return index;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop

// @f4 0x14021ee80  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESObjectREFR_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESObjectREFR_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSScrapArrayAllocator

// @f4 0x14021ef30  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESObjectREFR_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_TESObjectREFR_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTArrayHeapAllocator

// @f4 0x14021efe0  bscore/bstarrayalg.h:395
uint64_t Find_GridSaveLoadData(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTObjectArena_Reserve_PowerUtils(uint64_t);

uint64_t AddUnique_PowerUtils(uint64_t arObjectArena, uint64_t arValue, uint64_t arFunctor, uint64_t arg4)
{
    const uint64_t callResult1 = Find_GridSaveLoadData(arObjectArena, arValue, arFunctor, arg4);
    if (!(static_cast<uint32_t>(callResult1) != 0xffffffffu)) {
        const uint64_t callResult2 = BSTObjectArena_Reserve_PowerUtils(arObjectArena);
        if (!(callResult2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arValue);
            *reinterpret_cast<uint32_t*>(callResult2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arValue + 0x4);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x4) = value5;
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arValue + 0x8);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x8) = value7;
            const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arObjectArena + 0x38);
            return static_cast<uint64_t>((value9 - 1));
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arObjectArena + 0x38);
        return static_cast<uint64_t>((value3 - 1));
    }
    return callResult1;
}

// @f4 0x14021f030  bscore/bstarrayalg.h:364
struct ChunkedQueue
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;

    unsigned int* AddEntry();
};

int Find_hknpBodyId_BSTObjectArenaScrapAlloc(ChunkedQueue* queue, const uint32_t* value, uint32_t* outValue);

uint32_t AddUnique_hknpBodyId_BSTObjectArenaScrapAlloc_32(ChunkedQueue* queue, const uint32_t* value)
{
    uint32_t outValue;
    uint32_t index = Find_hknpBodyId_BSTObjectArenaScrapAlloc(queue, value, &outValue);
    if (index == -1)
    {
        index = queue->unknown038;
        unsigned int* entry = queue->AddEntry();
        if (entry != NULL)
            *entry = *value;
    }
    return index;
}

// @f4 0x14021f080  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSPointerHandle_TESObjectREFR {

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& val) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            new (&(*this)[idx]) T(val);
        }
        return idx;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x14021f080
template <>
unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>(
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& arArray,
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arValue) {
    uint32_t found = arArray.Find(arValue);
    if (found == 0xFFFFFFFFu) {
        found = arArray.Add(arValue);
    }
    return found;
}
}   // namespace ns_AddUnique_BSPointerHandle_TESObjectREFR

// @f4 0x14021f130  shared/misc/Workshop.cpp:7666
namespace ns_Workshop_AggregateItemAndCount_TESBoundObject {
struct Entry {
    void* item;
    uint32_t count;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }

    void Workshop_AggregateItemAndCount_TESBoundObject(void* item, uint32_t count);
};

void ScrapArray::Workshop_AggregateItemAndCount_TESBoundObject(void* apItem, uint32_t aCount)
{
    if (!apItem || !aCount) {
        return;
    }

    for (Entry& e : *this) {
        if (e.item == apItem) {
            e.count += aCount;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != 0xffffffff) {
        Entry* slot = (Entry*)((uint8_t*)data + (uint64_t)index * sizeof(Entry));
        if (slot) {
            slot->item = apItem;
            slot->count = aCount;
        }
    }
}
}   // namespace ns_Workshop_AggregateItemAndCount_TESBoundObject

// @f4 0x14021f1f0  shared/misc/Workshop.cpp:7666
namespace ns_Workshop_AggregateItemAndCount_TESForm {
// addr: 0x14021f1f0
// src: reasoned from PC_PDB_2019 0x14021f1f0
// Workshop::AggregateItemAndCount<TESForm>(arArray, apItem, aCount)

class TESForm;
class BSScrapArrayAllocator;

struct Tuple
{
    TESForm* first;     // 0x00
    uint32_t second;    // 0x08
};

struct ScrapArray
{
    void* allocator;            // 0x00
    Tuple* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

void Workshop_AggregateItemAndCount_TESForm(ScrapArray& arArray, TESForm* apItem, uint32_t aCount)
{
    if (!apItem || !aCount)
        return;

    Tuple* pIter = arArray.base.size == 0 ? 0 : arArray.data;
    Tuple* pEnd = arArray.base.size == 0 ? 0 : arArray.data + arArray.base.size;
    for (; pIter != pEnd; ++pIter)
    {
        if (pIter->first == apItem)
        {
            pIter->second += aCount;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&arArray));
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.capacity, sizeof(Tuple));
    if (index != 0xffffffff)
    {
        Tuple* pEntry = &arArray.data[index];
        if (pEntry)
        {
            pEntry->first = apItem;
            pEntry->second = aCount;
        }
    }
}
}   // namespace ns_Workshop_AggregateItemAndCount_TESForm

// @f4 0x14021f480  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_PowerUtils_GridConnection_Workshop: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_PowerUtils_GridConnection_Workshop(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x14021f4a0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_PowerUtils_GridConnection_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_BSIntToType

// @f4 0x14021f4c0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator {
// ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    void ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(abFreeMemory);
}
}   // namespace ns_ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator

// @f4 0x14021f580  bscore/bstarrayalg.h:137
namespace ns_ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void PowerUtils_PowerGrid_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            PowerUtils_PowerGrid_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator

// @f4 0x14021f650  bscore/bstarrayalg.h:137
namespace ns_ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct OwnedEntry {
    unsigned char pad[0x10];
    unsigned char member[8];
};
void Workshop_WorkshopMenuNode_Clear(OwnedEntry*) throw();
void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor(void*) throw();

struct OwnedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

void ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(OwnedEntryArray* arArray, bool abFreeMemory)
{
    OwnedEntry** it = arArray->entries.size == 0 ? 0 : (OwnedEntry**)arArray->allocator.data;
    OwnedEntry** last = arArray->entries.size == 0 ? 0 : (OwnedEntry**)arArray->allocator.data + arArray->entries.size;
    for (; it != last; ++it) {
        OwnedEntry* entry = *it;
        if (entry) {
            Workshop_WorkshopMenuNode_Clear(entry);
            BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor(entry->member);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(entry, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->entries.size = 0;
    }
}
}   // namespace ns_ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator

// @f4 0x14021f8e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSet {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTSet

// @f4 0x14021f9b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection {
// Two-part key: equal when both halves are equal.  src: reasoned (compare from use)
struct ScatterTableKey
{
    uint32_t first;
    uint32_t second;
    bool operator==(const ScatterTableKey& other) const { return first == other.first && second == other.second; }
};

struct ScatterTableEntry
{
    ScatterTableKey key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const ScatterTableKey* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection

// @f4 0x140220020  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_BSTTuple3_int {
class TESFileArray;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
};
template<class Interface>
class BSPointerHandleSmartPointer {
public:
    typename Interface::Object* ptr;
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSPointerHandleSmartPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrPointer;

template<class A, class B>
struct BSTTuple2 {
    A first;
    B second;
    BSTTuple2(A a, B b) : first(a), second(b) {}
};
template<class A, class B, class C>
struct BSTTuple3 : BSTTuple2<A, B> {
    C third;
    BSTTuple3(A a, B b, C c) : BSTTuple2<A, B>(a, b), third(c) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};
typedef BSTTuple3<TESObjectREFR*, float, unsigned> Entry;
template<> template<>
// src: PC_PDB_2019 0x140220020
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<RefrPointer, float, int>(
    unsigned aiStartIndex, unsigned aiCount, RefrPointer aP0, float aP1, int aP2) {
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0.ptr, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple3_int

// @f4 0x140220180  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESObjectREFR {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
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

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_TESObjectREFR(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_TESObjectREFR

// @f4 0x140220310  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_Workshop {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESBoundObject;

// An object and a count.  src: PC_PDB_2019 0x140220310 (BSTTuple<TESBoundObject*, unsigned int>)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}
    Unknown_Tuple& operator=(const Unknown_Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    TESBoundObject* first;
    uint32_t second;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_Tuple* item) : item(item) {}
    const Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_Tuple* item;
};

class Unknown_Array;

bool BSTArray_SetSize_BSTTuple_TESBoundObject(Unknown_Array* array, uint32_t size);

// A BSTArray of tuples on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Tuple& operator[](uint32_t index) { return static_cast<Unknown_Tuple*>(data)[index]; }
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArray of tuples on the scrap heap.  src: PC_PDB_2019 0x140220310
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<const Unknown_Tuple*>(pBuffer);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(pBuffer) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_Workshop(Unknown_Array& arDestArray) const;
};

// src: PC_PDB_2019 0x140220310
bool Unknown_ScrapArray::BSTArray_CopyTo_Workshop(Unknown_Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_BSTTuple_TESBoundObject(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Tuple));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_Workshop

// @f4 0x1402204a0  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_bhkNPCollisionObject {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkNPCollisionObject*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            bhkNPCollisionObject** pSlot = static_cast<bhkNPCollisionObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(bhkNPCollisionObject*));
        }
        return true;
    }
    bhkNPCollisionObject*& operator[](uint32_t auiIndex) { return static_cast<bhkNPCollisionObject**>(data)[auiIndex]; }
};



// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1402204a0
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkNPCollisionObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkNPCollisionObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        bhkNPCollisionObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkNPCollisionObject** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo_bhkNPCollisionObject(Unknown_Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown_Arena::BSTObjectArena_CopyTo_bhkNPCollisionObject(Unknown_Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_bhkNPCollisionObject

// @f4 0x140220720  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_BuildableAreaEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_BuildableAreaEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& arArray, BSTEventSinkWorkshop_BuildableAreaEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_BuildableAreaEvent_ArrayEqualFunctor

// @f4 0x140220770  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& arArray, BSTEventSinkWorkshop_BuildableAreaEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_BuildableAreaEvent

// @f4 0x1402207c0  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemDestroyedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemDestroyedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemDestroyedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemDestroyedEvent_ArrayEqualFunctor

// @f4 0x140220810  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemDestroyedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemDestroyedEvent

// @f4 0x140220860  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemGrabbedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemGrabbedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemGrabbedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemGrabbedEvent_ArrayEqualFunctor

// @f4 0x1402208b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemGrabbedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemGrabbedEvent

// @f4 0x140220900  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemMovedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemMovedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemMovedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemMovedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemMovedEvent_ArrayEqualFunctor

// @f4 0x140220950  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemMovedEvent(BSTEventSinkWorkshop_ItemMovedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemMovedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemMovedEvent

// @f4 0x1402209a0  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemPlacedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemPlacedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemPlacedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemPlacedEvent_ArrayEqualFunctor

// @f4 0x1402209f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemPlacedEvent(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemPlacedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemPlacedEvent

// @f4 0x140220a40  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemRepairedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemRepairedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemRepairedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemRepairedEvent_ArrayEqualFunctor

// @f4 0x140220a90  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemRepairedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemRepairedEvent

// @f4 0x140220ae0  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_ItemScrappedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_ItemScrappedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemScrappedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_ItemScrappedEvent_ArrayEqualFunctor

// @f4 0x140220b30  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemScrappedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_ItemScrappedEvent

// @f4 0x140220b80  bscore/bstarrayalg.h:197
namespace ns_Find_PickRefUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_PickRefUpdateEvent_ArrayEqualFunctor(BSTEventSinkPickRefUpdateEventPtrArray& arArray, BSTEventSinkPickRefUpdateEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkPickRefUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPickRefUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PickRefUpdateEvent_ArrayEqualFunctor

// @f4 0x140220bd0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PickRefUpdateEvent {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_PickRefUpdateEvent(BSTEventSinkPickRefUpdateEventPtrArray& arArray, BSTEventSinkPickRefUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PickRefUpdateEvent

// @f4 0x140220c20  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_PlacementStatusEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTEventSink<Workshop::PlacementStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PlacementStatusEvent* a, const BSTEventSinkWorkshop_PlacementStatusEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_PlacementStatusEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& arArray, BSTEventSinkWorkshop_PlacementStatusEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_PlacementStatusEvent_ArrayEqualFunctor

// @f4 0x140220c70  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& arArray, BSTEventSinkWorkshop_PlacementStatusEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_PlacementStatusEvent

// @f4 0x140220cc0  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_PowerOffEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent>*, BSTEventSink<Workshop::PowerOffEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOffEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOffEvent* a, const BSTEventSinkWorkshop_PowerOffEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_PowerOffEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PowerOffEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOffEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_PowerOffEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_PowerOffEvent_ArrayEqualFunctor

// @f4 0x140220d10  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_PowerOffEvent {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_PowerOffEvent(BSTEventSinkWorkshop_PowerOffEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOffEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_PowerOffEvent

// @f4 0x140220d60  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_PowerOnEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent>*, BSTEventSink<Workshop::PowerOnEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOnEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOnEvent* a, const BSTEventSinkWorkshop_PowerOnEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_PowerOnEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PowerOnEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOnEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_PowerOnEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_PowerOnEvent_ArrayEqualFunctor

// @f4 0x140220db0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_PowerOnEvent {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_PowerOnEvent(BSTEventSinkWorkshop_PowerOnEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOnEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_PowerOnEvent

// @f4 0x140220e00  bscore/bstarrayalg.h:197
namespace ns_Find_Workshop_WorkshopModeEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTEventSink<Workshop::WorkshopModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_WorkshopModeEvent* a, const BSTEventSinkWorkshop_WorkshopModeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_WorkshopModeEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& arArray, BSTEventSinkWorkshop_WorkshopModeEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_WorkshopModeEvent_ArrayEqualFunctor

// @f4 0x140220e50  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_Workshop_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_Workshop_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& arArray, BSTEventSinkWorkshop_WorkshopModeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Workshop_WorkshopModeEvent

// @f4 0x140220ea0  bscore/bstarrayalg.h:197
int32_t Find_BGSLocation(const void* self, const uint64_t* val, uint32_t startIdx) {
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

// @f4 0x140220ef0  bscore/bstarrayalg.h:220
// A table of 64-bit values.  src: reasoned name
struct LookupTable {
    void* unknown00;             // 0x00
    uint64_t* values;            // 0x08
    unsigned char unknown10[8];  // 0x10
    uint32_t count;              // 0x18
};

// Finds the index of the value, or -1.  src: reasoned name
int32_t LookupTable_FindIndex(LookupTable* table, const uint64_t* value)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < table->count; ++i) {
        if (index != -1)
            break;
        if (table->values[i] == *value)
            index = i;
    }
    return index;
}

// @f4 0x140220f40  bscore/bstarrayalg.h:197
namespace ns_Find_PowerGrid {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<PowerUtils::PowerGrid*, PowerUtils::PowerGrid*>: tells whether two items are the same.
struct PowerUtils_PowerGridEqualFunctor {
    bool operator()(const PowerUtils_PowerGrid* a, const PowerUtils_PowerGrid* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_PowerGrid(PowerUtils_PowerGridPtrArray& arArray, PowerUtils_PowerGrid*& arValue, uint32_t aiStartIndex, PowerUtils_PowerGridEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<PowerUtils_PowerGrid**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PowerGrid

// @f4 0x140220f90  bscore/bstarrayalg.h:220
namespace ns_Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid(PowerUtils_PowerGridPtrArray& arArray, PowerUtils_PowerGrid*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<PowerUtils_PowerGrid**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid

// @f4 0x140220fe0  bscore/bstarrayalg.h:226
namespace ns_Find_TESObjectREFR_ArrayEqualFunctor_BSTObjectArenaScrapAlloc_Workshop {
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
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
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
}   // namespace ns_Find_TESObjectREFR_ArrayEqualFunctor_BSTObjectArenaScrapAlloc_Workshop

// @f4 0x1402210b0  bscore/bstarrayalg.h:197
int32_t Find_TESObjectREFR_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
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

// @f4 0x140221100  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectREFR_ArrayEqualFunctor {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectREFR*, TESObjectREFR*>: tells whether two items are the same.
struct TESObjectREFREqualFunctor {
    bool operator()(const TESObjectREFR* a, const TESObjectREFR* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectREFR_ArrayEqualFunctor(TESObjectREFRPtrArray& arArray, TESObjectREFR*& arValue, uint32_t aiStartIndex, TESObjectREFREqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESObjectREFR**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_ArrayEqualFunctor

// @f4 0x140221150  bscore/bstarrayalg.h:226
namespace ns_Find_Workshop {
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
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* arObjectArena, void* const* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    void** end = arObjectArena->Normalize(arObjectArena->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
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
}   // namespace ns_Find_Workshop

// @f4 0x140221220  bscore/bstarrayalg.h:197
int32_t Find_TESObjectREFR_ArrayEqualFunctor_BSPointerHandleSmartPointer(const void* self, const uint64_t* val, uint32_t startIdx) {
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

// @f4 0x140221290  bscore/bstarrayalg.h:220
// Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(const ArrQword* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}

// @f4 0x1402212e0  bscore/bstarrayalg.h:220
namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_BSPointerHandleSmartPointer {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESObjectREFR_BSScrapArrayAllocator_BSPointerHandleSmartPointer(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_BSPointerHandleSmartPointer

// @f4 0x140221330  bscore/bstarrayalg.h:220
namespace ns_Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR(TESObjectREFRPtrArray& arArray, TESObjectREFR*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectREFR**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR

// @f4 0x140221380  bscore/bstarrayalg.h:197
namespace ns_Find_PowerUtils_GridConnection_ArrayEqualFunctor_BSScrapArrayAllocator {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct GridConnection
{
    uint32_t first;
    uint32_t second;
};

int Find_PowerUtils_GridConnection_ArrayEqualFunctor_BSScrapArrayAllocator(SearchArray* arArray, GridConnection* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    for (; aiStartIndex < count; ++aiStartIndex)
    {
        if (result != -1)
            break;
        Entry* entry = arArray->entries + aiStartIndex;
        if (entry->first == arValue->first && entry->second == arValue->second)
            result = aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_PowerUtils_GridConnection_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x1402213e0  bscore/bstarrayalg.h:220
namespace ns_Find_PowerUtils_GridConnection_BSScrapArrayAllocator_BSTArray {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct GridConnection
{
    uint32_t first;
    uint32_t second;
};

int Find_PowerUtils_GridConnection_BSScrapArrayAllocator_BSTArray(SearchArray* arArray, const GridConnection* arValue)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = arArray->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = arArray->entries;
            if (entry[offset] == arValue->first && entry[offset + 1] == arValue->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_PowerUtils_GridConnection_BSScrapArrayAllocator_BSTArray

// @f4 0x140221440  bscore/bstarrayalg.h:226
namespace ns_Find_GridSaveLoadData {
// 12-byte element: an unordered pair of ids and a value.  src: reasoned layout (pair compared both ways)
struct IdPair {
    uint32_t first;
    uint32_t second;
    uint32_t value;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    IdPair items[32];
    Block* next;
};

struct SegmentIterator {
    IdPair* current;
    Block* block;

    SegmentIterator(IdPair* position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    IdPair* writeCursor;
    IdPair* readCursor;

    inline IdPair* Normalize(IdPair* position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (IdPair*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedEdgeArray_IndexOf(SegmentedArray* arObjectArena, const IdPair* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    IdPair* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    IdPair* current = it.current;
    Block* block = it.block;
    while (current != end) {
        if ((current->first == arValue->first && current->second == arValue->second) || (current->first == arValue->second && current->second == arValue->first))
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (IdPair*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_GridSaveLoadData

// @f4 0x140221520  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt60Stride70FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 28 + 24] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140221570  bscore/bstarrayalg.h:226
namespace ns_Find_hknpBodyId_BSTObjectArenaScrapAlloc {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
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
int SegmentedDwordArray_IndexOf(SegmentedDwordArray* arObjectArena, const uint32_t* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    uint32_t* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *arValue)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_hknpBodyId_BSTObjectArenaScrapAlloc

// @f4 0x140221650  bscore/bstarrayalg.inl:262
void FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_Workshop(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(apA, apB, apC, acBuffer);
}

// @f4 0x140221670  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool {
struct WorkshopMenuNode;
struct WorkshopNodePointer {
  WorkshopMenuNode *node;
};
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {
  WorkshopMenuNode *get(unsigned index) const {
    return static_cast<const WorkshopNodePointer *>(data)[index].node;
  }
};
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
// src: modding community workshop menu and constructible object layouts
static int compareNodes(const WorkshopMenuNode &left,
                        const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = TESFullName_GetFullName_TESForm(a);
        const char *second = TESFullName_GetFullName_TESForm(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = BGSListForm_GetItemIndex(a, left.form);
    int y = BGSListForm_GetItemIndex(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
int FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(const WorkshopChildren &arArray, const WorkshopNodePointer &arValue,
                  void *, bool &arbFoundExact) {
  arbFoundExact = false;
  int result = -1;
  if (!arArray.size) {
    result = 0;
  } else {
    int low = 0;
    int high = arArray.size - 1;
    while (low <= high && result == -1) {
      int mid = low + ((high - low) >> 1);
      int cmp = compareNodes(*arValue.node, *arArray.get(mid));
      if (cmp > 0)
        low = mid + 1;
      else if (cmp < 0)
        high = mid - 1;
      else {
        result = mid;
        arbFoundExact = true;
      }
    }
    if (result == -1)
      result = low;
  }
  return result;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool

// @f4 0x1402219c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_DeletedItemInfo {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AllocationArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void** GetIterator(uint32_t index) const
    {
        void** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t BSTArray_ForEach_Workshop(const AllocationArray* allocations)
{
    for (void** entry = allocations->GetIterator(0), **end = allocations->GetIterator(allocations->count);
         entry != end; ++entry)
    {
        void* memory = *entry;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_DeletedItemInfo

// @f4 0x140221a40  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_PowerUtils {
// PowerUtils::PowerGrid is a private element type.  src: PDB 1.10.155
struct PowerGrid;

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// PowerUtils::PowerGrid::~PowerGrid  // src: PDB 1.10.155
void PowerUtils_PowerGrid_dtor(PowerGrid* grid);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* heap, PowerGrid* ptr, bool freeMemory);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>>  // src: PDB 1.10.155
__int64 BSTArray_ForEach_PowerUtils(BSTArray<PowerGrid*, BSTArrayHeapAllocator>* array,
                      BSContainer::ArrayElementDeleter<PowerGrid>* functor)
{
    PowerGrid** it = array->begin();
    PowerGrid** itEnd = array->end();
    for (; it != itEnd; ++it) {
        PowerGrid* element = *it;
        if (element != nullptr) {
            PowerUtils_PowerGrid_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, element, false);
        }
    }
    return ::BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_PowerUtils

// @f4 0x140221b70  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_02b4f902 {
struct Item;
struct Target;

void TESObjectREFR_CopyInventoryList(Item* a_item, Target* a_target, void* a_extra, bool a_flag);

// The caller's context: a reference to the target every item is applied to.
struct ApplyContext
{
	Target*& target;
};

// An array of item pointers (block at +8, count at +0x18).
struct ItemList
{
	void* unk00;
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Item** begin() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data);
	}

	Item** end() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data) + base.size;
	}

	int BSTArray_ForEach_lambda_02b4f902(ApplyContext& a_context);
};

// Applies every item of the list to the context's target; always carries on.
int ItemList::BSTArray_ForEach_lambda_02b4f902(ApplyContext& functor)
{
	for (Item* item : *this)
	{
		if (item)
			TESObjectREFR_CopyInventoryList(item, functor.target, 0, true);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_02b4f902

// @f4 0x140221be0  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_06d9d0e3(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_06d9d0e3(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_06d9d0e3(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x140221c10  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a3ebd9f7 {
// One entry of the engine's shared string pool.  src: PDB 1.10.155
namespace BSStringPool {
struct Entry;
}


namespace BSConnectPoint {
// BSConnectPoint::Parent: one connect-point parent definition; only the name
// fields are read here.  src: PDB 1.10.155
struct Parent : BSIntrusiveRefCounted {
    BSFixedString ParentName;
    BSFixedString Name;
};
}  // namespace BSConnectPoint

// BSTSmartPointer<T>: owning handle to a refcounted object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// WouldSnap's connect-point visitor lambda.  src: PDB 1.10.155
struct ConnectPointVisitor;

// ForEachConnectPoint's filter lambda: captures the parent-name filter and the
// visitor by reference.  src: PDB 1.10.155
struct ParentNameFilterVisitor {
    const BSFixedString** apParentNameFilter;
    const ConnectPointVisitor* arVisitor;
};

// `anonymous namespace'::ConnectPointNamesMatch  // src: PDB 1.10.155
bool ConnectPointNamesMatch(const BSFixedString* a_expected, const BSFixedString* a_actual);

// WouldSnap::__l17::<lambda_9dace97028ed6782c305bf9b35cffcb0>::operator()  // src: PDB 1.10.155
int Workshop_lambda_9dace970_operator_call(const ConnectPointVisitor* visitor,
                  const BSTSmartPointer<BSConnectPoint::Parent>* parent);

// The shared parent-name filter string.  src: STRING "Workshop"
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::ForEach<<lambda_a3ebd9f70314a547167d74a7bfd74781> >  // src: PDB 1.10.155
int BSTArray_ForEach_lambda_a3ebd9f7(BSTArray<BSTSmartPointer<BSConnectPoint::Parent>, BSTArrayHeapAllocator>* parents,
                  const ParentNameFilterVisitor* functor)
{
    int cont = 1;
    for (BSTSmartPointer<BSConnectPoint::Parent>* it = parents->begin(),
                                                  *itEnd = parents->end();
         it != itEnd; ++it) {
        auto visit = [&functor](BSTSmartPointer<BSConnectPoint::Parent>* item) -> int {
            int result = 1;
            if ((*functor->apParentNameFilter != nullptr &&
                 item->pPtr->ParentName.pData == anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr.pData &&
                 ConnectPointNamesMatch(*functor->apParentNameFilter, &item->pPtr->Name)) ||
                *functor->apParentNameFilter == nullptr) {
                result = Workshop_lambda_9dace970_operator_call(functor->arVisitor, item);
            }
            return result;
        };
        cont = visit(it);
        if (cont != 1) {
            break;
        }
    }
    return cont;
}
}   // namespace ns_BSTArray_ForEach_lambda_a3ebd9f7

// @f4 0x140221ce0  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_0befc65d(void* self, void** value);

void BSTSetBase_ForEach_lambda_0befc65d(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_0befc65d((uint8_t*)self + 8, &saved);
}

// @f4 0x140221d00  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_0dd64cbf(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_0dd64cbf(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_0dd64cbf(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x140221d30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a0bd3c64 {
// BSTArray_ForEach_lambda_a0bd3c64: hands each item of an array that passes the filter to Workshop_lambda_e75324c6_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr and ConnectPointNamesMatch matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;
bool ConnectPointNamesMatch(Name* name, ItemKey* key);
uint32_t Workshop_lambda_e75324c6_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr && ConnectPointNamesMatch(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = Workshop_lambda_e75324c6_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_a0bd3c64(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_a0bd3c64(NameFilter& functor)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0bd3c64

// @f4 0x140221e00  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_188a7328(void* self, void** value);

void BSTSetBase_ForEach_lambda_188a7328(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_188a7328((uint8_t*)self + 8, &saved);
}

// @f4 0x140221e20  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_d7600ad0 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A connect point's parent; its intrusive reference count at 0x00.  src: PC_PDB_2019 (BSConnectPoint::Parent)
struct Unknown_Parent {
    uint32_t refCount;
    uint32_t unk04;
    uint64_t unk08;
    const char* name;
};

// A BSTSmartPointer<BSConnectPoint::Parent>.  src: PC_PDB_2019 (BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>)
struct Unknown_Ptr {
    Unknown_Ptr(const Unknown_Ptr& rhs)
    {
        pObject = rhs.pObject;
        if (rhs.pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pObject->refCount));
        }
    }

    Unknown_Parent* pObject;
};

// The snap point name compared against.
extern const char* FixedStrings_strWorkshopSnapPointString;

// IsValidSnapPoint (anonymous namespace).  src: PC_PDB_2019 0x1401fc4e0
bool IsValidSnapPoint(const Unknown_Ptr& arspItemConnectPoint);

// A BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >.
struct Unknown_Array {
    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(allocator.data) + index) Unknown_Ptr(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The object that collects the snap points.
struct Unknown_Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown_Array snapPoints;
};

// The lambda visited on every parent: collects the valid snap points.
struct Unknown_Lambda {
    Unknown_Owner** owner;
};
// The array of parent pointers ForEach walks.  src: PC_PDB_2019 0x140221e20 (BSConnectPoint::Parents::ForEach)
class Unknown_Parents {
public:
    const Unknown_Ptr* begin() const
    {
        const Unknown_Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Ptr*>(data);
        }
        return first;
    }
    const Unknown_Ptr* end() const
    {
        const Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Ptr*>(data) + size;
        }
        return last;
    }

    // Collects the parents named like the snap point that are valid snap points.  src: PC_PDB_2019 0x140221e20
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d7600ad0(const Unknown_Lambda& arFunc) const;

    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult Unknown_Parents::BSTArray_ForEach_lambda_d7600ad0(const Unknown_Lambda& functor) const
{
    const Unknown_Ptr* item = begin();
    const Unknown_Ptr* last = end();
    for (; item != last; ++item) {
        const Unknown_Ptr& arspParent = *item;
        if (arspParent.pObject->name == FixedStrings_strWorkshopSnapPointString) {
            Unknown_Owner** ppOwner = functor.owner;
            if (IsValidSnapPoint(arspParent)) {
                (*ppOwner)->snapPoints.Add(arspParent);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d7600ad0

// @f4 0x140221f20  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2823f0f8 {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int Workshop_lambda_711f7a2c_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_2823f0f8(List_BSTArray_ForEach_lambda_2823f0f8* list, void** functor)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = Workshop_lambda_711f7a2c_operator_call(*functor, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2823f0f8

// @f4 0x140221fc0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_2ddf7558 {
// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* arFunctor)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == arFunctor->key->key) {
            if (*arFunctor->override != 0 || p->value != 0)
                *arFunctor->found = 1;
        }
        keepGoing = (*arFunctor->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2ddf7558

// @f4 0x140222060  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_09da1860 {
// BSTArray_ForEach_lambda_09da1860: hands each item of an array that passes the filter to Workshop_lambda_7cb17451_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr and ConnectPointNamesMatch matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;
bool ConnectPointNamesMatch(Name* name, ItemKey* key);
uint32_t Workshop_lambda_7cb17451_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr && ConnectPointNamesMatch(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = Workshop_lambda_7cb17451_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_09da1860(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_09da1860(NameFilter& functor)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_09da1860

// @f4 0x140222130  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_303ce1ae {
// BSTArray_ForEach_lambda_303ce1ae: hands each item of an array that passes the filter to Workshop_lambda_711f7a2c_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr and ConnectPointNamesMatch matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
bool ConnectPointNamesMatch(Name* name, ItemKey* key);
uint32_t Workshop_lambda_711f7a2c_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr && ConnectPointNamesMatch(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = Workshop_lambda_711f7a2c_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_303ce1ae(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_303ce1ae(NameFilter& functor)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_303ce1ae

// @f4 0x140222200  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_aad38bcc {
// BSTArray_ForEach_lambda_aad38bcc: hands each item of an array that passes the filter to Workshop_lambda_251b328c_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr and ConnectPointNamesMatch matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;
bool ConnectPointNamesMatch(Name* name, ItemKey* key);
uint32_t Workshop_lambda_251b328c_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr && ConnectPointNamesMatch(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = Workshop_lambda_251b328c_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_aad38bcc(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_aad38bcc(NameFilter& functor)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_aad38bcc

// @f4 0x1402222d0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_5067e6c8 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int Workshop_lambda_5067e6c8_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_5067e6c8(Table* table, void* arFunctor) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = Workshop_lambda_5067e6c8_operator_call(arFunctor, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5067e6c8

// @f4 0x140222380  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_5f65c589 {
struct Elem
{
    void* ptr;
    int value;
    int pad;
};

struct ElemArray
{
    Elem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }
};

struct SpecialRefData
{
    void* pType;
    int RefData_iRefID;
};

struct Form
{
    char pad[0x1a];
    uint8_t type;
};

struct Ctx
{
    SpecialRefData* slot;
    int* result;
    int** out;
};

extern void* MapMarkerRefType_DO_pForm;
Form* TESForm_GetFormByNumericID(int id);
int* TESObjectREFR_GetHandle(Form* form, void* tmp);

int BSTArray_ForEach_lambda_5f65c589(ElemArray* arr, Ctx* functor)
{
    Elem* it = arr->begin();
    Elem* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        functor->slot->pType = it->ptr;
        functor->slot->RefData_iRefID = it->value;
        int r = 1;
        SpecialRefData* slot = functor->slot;
        int** out = functor->out;
        if (MapMarkerRefType_DO_pForm && slot->pType == MapMarkerRefType_DO_pForm)
        {
            Form* form = TESForm_GetFormByNumericID(slot->RefData_iRefID);
            if (form && form->type == 0x40)
            {
                char tmp[8];
                **out = *TESObjectREFR_GetHandle(form, tmp);
            }
            r = 0;
        }
        *functor->result = r;
        result = *functor->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5f65c589

// @f4 0x140222460  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_6c7925db {
void BSTScatterTableBase_ForEachImpl_lambda_6c7925db(void* self, void** value);

void BSTSetBase_ForEach_lambda_6c7925db(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_6c7925db((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6c7925db

// @f4 0x140222480  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_8b289238 {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int Workshop_lambda_5a6045c1_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_8b289238(List_BSTArray_ForEach_lambda_2823f0f8* list, void** functor)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = Workshop_lambda_5a6045c1_operator_call(*functor, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8b289238

// @f4 0x140222520  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_7181ea85 {
// addr: 0x140222520
// src: reasoned

struct Arena {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_7181ea85(Arena* self, uint64_t*** aFunctor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **aFunctor = *cur;
        result = (**aFunctor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_7181ea85

// @f4 0x140222590  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_74f91fcb {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t Workshop_lambda_74f91fcb_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_74f91fcb(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_74f91fcb(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->Workshop_lambda_74f91fcb_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_74f91fcb

// @f4 0x140222660  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_77471199 {
// src: PC_PDB_2019 0x140222660


struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    BSAutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

class TESFileArray;
class TESBoundObject {
public:
    void* vfptr;
    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

struct InvItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem* begin() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data); }
    BGSInventoryItem* end() { if (!size) return 0; return static_cast<BGSInventoryItem*>(data) + size; }
};

struct FindFirstLambda {
    TESBoundObject** pResult;
};

class BGSInventoryList {
public:
    void ForEach(const FindFirstLambda& arFunctor) const;

    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    InvItemArray DataA;
    float fCachedWeight;
    unsigned int hOwner;
    mutable BSReadWriteLock RWLock;
};

void BGSInventoryList::ForEach(const FindFirstLambda& arFunctor) const
{
    BSAutoReadLock kLock(&RWLock);
    BGSInventoryItem* it = const_cast<InvItemArray&>(DataA).begin();
    BGSInventoryItem* last = const_cast<InvItemArray&>(DataA).end();
    if (it != last) {
        TESBoundObject* pObj = it->pObject;
        if (pObj && pObj->cFormType == 0x32)
            *arFunctor.pResult = pObj;
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_77471199

// @f4 0x1402226e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_83bbf3b8 {
struct InternedName
{
    const char* value;
};

struct SceneObject
{
    long referenceCount;
    const char* category;
    InternedName name;
};

struct SceneObjectArray
{
    SceneObject** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct SceneCollector
{
    SceneObjectArray* Objects()
    {
        return reinterpret_cast<SceneObjectArray*>(reinterpret_cast<uint8_t*>(this) + 0x38);
    }
};
struct ArrayOperations;
extern const ArrayOperations BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const ArrayOperations BSTArrayBase_IAllocatorFunctor_vftable;

struct ArrayAllocation
{
    const ArrayOperations* operations;
    SceneObjectArray* storage;

    explicit ArrayAllocation(SceneObjectArray* array) : operations(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), storage(array) {}
};

struct SceneFilter
{
    const InternedName* name;
};

struct CollectionContext
{
    const SceneFilter* filter;
    SceneCollector** output;
};

extern const char* anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;

bool ConnectPointNamesMatch(const InternedName* filter, const InternedName* name);
bool IsValidSnapPoint(SceneObject** entry);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocation* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_ForEach_lambda_83bbf3b8(SceneObjectArray* source, CollectionContext* functor)
{
    SceneObject** entry = 0;
    if (source->count)
        entry = source->entries;
    SceneObject** end = 0;
    if (source->count)
        end = source->entries + source->count;

    for (; entry != end; ++entry)
    {
        const InternedName* name = functor->filter->name;
        if ((name && (*entry)->category == anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr && ConnectPointNamesMatch(name, &(*entry)->name)) ||
            !functor->filter->name)
        {
            SceneCollector** output = functor->output;
            if (IsValidSnapPoint(entry))
            {
                SceneObjectArray* destination = (*output)->Objects();
                uint32_t capacity = destination->capacity;
                ArrayAllocation allocator(destination);
                uint32_t index = BSTArrayBase_AddUninitialized(&destination->count, &allocator, capacity, sizeof(SceneObject*));
                allocator.operations = &BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != uint32_t(-1))
                {
                    SceneObject** slot = destination->entries + index;
                    if (slot)
                    {
                        *slot = *entry;
                        SceneObject* object = *entry;
                        if (object)
                            _InterlockedIncrement(&object->referenceCount);
                    }
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_83bbf3b8

// @f4 0x140222800  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_7d192be0(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_7d192be0(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_7d192be0(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x140222830  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_93215e38 {
// addr: 0x140222830
// src: reasoned from disassembly

struct Arena {
    uint8_t pad[8];
    uint8_t* page;
    uint8_t pad2[0x20];
    uint64_t** cursor;
    uint32_t count;
};

uint32_t BSTObjectArena_ForEach_lambda_93215e38(Arena* self, uint64_t*** aFunctor)
{
    uint32_t result = 1;
    uint8_t* page = self->page;
    uint32_t count = self->count;
    uint64_t** cur = self->cursor;
    uint8_t* end = page + 0x100;
    while (count != 0) {
        count--;
        if (result != 1)
            break;
        **aFunctor = *cur;
        result = (**aFunctor == 0);
        cur++;
        if (reinterpret_cast<uint8_t*>(cur) >= end) {
            page = *reinterpret_cast<uint8_t**>(page + 0x100);
            if (page) {
                cur = reinterpret_cast<uint64_t**>(page);
                end = page + 0x100;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_93215e38

// @f4 0x1402228a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_9ba8b5ee {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t Workshop_lambda_9ba8b5ee_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_9ba8b5ee(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_9ba8b5ee(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->Workshop_lambda_9ba8b5ee_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_9ba8b5ee

// @f4 0x140222910  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e {
extern "C" int BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(void* self, void** out);
extern "C" void PowerUtils_ConnectToRadiator(void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

extern "C" void BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e(Cls* self, void* arFunctor)
{
    uint8_t* rdi = self->unk10;
    void* rax = arFunctor;
    void* slot = arFunctor;
    if (rdi == nullptr) {
        return;
    }
    uint32_t esi = *reinterpret_cast<uint32_t*>(rdi + 0x68);
    if (esi == 0) {
        return;
    }
    uint8_t* rbx = rdi + 0x30;
    ptrdiff_t delta = rdi - rbx;
    do {
        void* rcx = *reinterpret_cast<void**>(rbx);
        if (rcx != nullptr) {
            if (BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(rcx, &slot) != 1) {
                break;
            }
            rax = slot;
        }
        void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 8);
        void* rdx = *reinterpret_cast<void**>(rbx + delta);
        void* rcx2 = *reinterpret_cast<void**>(rax);
        PowerUtils_ConnectToRadiator(rcx2, rdx, r8);
        rbx += 8;
        --esi;
        if (esi == 0) {
            void* rcx3 = *reinterpret_cast<void**>(rbx);
            if (rcx3 != nullptr) {
                BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(rcx3, &slot);
            }
            break;
        }
        rax = slot;
    } while (true);
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_9c9d2e4e

// @f4 0x1402229a0  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_9fa51917(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_9fa51917(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_9fa51917(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x1402229d0  bscore/bstset.h:102
void BSTScatterTableBase_ForEachImpl_lambda_a291ff69(void* self, void** value);

void BSTSetBase_ForEach_lambda_a291ff69(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_a291ff69((uint8_t*)self + 8, &saved);
}

// @f4 0x1402229f0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_047dffff {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int Workshop_lambda_9dace970_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_047dffff(List_BSTArray_ForEach_lambda_2823f0f8* list, void** functor)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = Workshop_lambda_9dace970_operator_call(*functor, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_047dffff

// @f4 0x140222a90  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a51ed7bf {
// BSTArray_ForEach_lambda_a51ed7bf: hands each 16-byte entry of a small array to Workshop_lambda_a51ed7bf_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t Workshop_lambda_a51ed7bf_operator_call(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t BSTArray_ForEach_lambda_a51ed7bf(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::BSTArray_ForEach_lambda_a51ed7bf(EntryVisitor& functor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = Workshop_lambda_a51ed7bf_operator_call(functor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a51ed7bf

// @f4 0x140222b30  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2489579b {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

bool IsValidSnapPoint(Item** item);

struct Result
{
    bool* pValid;
};

struct Visitor
{
    Result* pResult;
};

struct ItemList
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

inline int Visit(Visitor* visitor, Item** it)
{
    int result = 1;
    if ((*it)->type == FixedStrings_strWorkshopSnapPointString)
    {
        Result* r = visitor->pResult;
        *r->pValid = IsValidSnapPoint(it);
        result = *r->pValid == 0;
    }
    return result;
}

int BSTArray_ForEach_lambda_2489579b(ItemList* list, Visitor* functor)
{
    Item** it = list->begin();
    Item** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(functor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2489579b

// @f4 0x140222bf0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_6406f82a {
// BSTArray_ForEach_lambda_6406f82a: hands each item of an array that passes the filter to Workshop_lambda_5a6045c1_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr and ConnectPointNamesMatch matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;
bool ConnectPointNamesMatch(Name* name, ItemKey* key);
uint32_t Workshop_lambda_5a6045c1_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr && ConnectPointNamesMatch(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = Workshop_lambda_5a6045c1_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_6406f82a(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_6406f82a(NameFilter& functor)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6406f82a

// @f4 0x140222d00  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_b5d9fab4 {
void BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(void* self, void** value);

void BSTSetBase_ForEach_lambda_b5d9fab4(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_b5d9fab4

// @f4 0x140222d20  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESBoundObject;


// IKeywordFormBase.h layout, plus its HasKeyword (slot 1; the shared header leaves the slot unnamed)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BGSKeywordForm : BaseFormComponent, IKeywordFormBase)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);   // 0x1401414d0
};


// src: PC_PDB_2019 (BSTSmartPointer<T>: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;   // 0x0
};

// src: PC_PDB_2019 (BGSInventoryItem, 0x10)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack : BSIntrusiveRefCounted)
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack> spNextStack;        // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;    // 0x18
        unsigned int iCount;                       // 0x20
    };

    // Calls the functor on every stack until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = spStackData.get();
        while (eResult == BSContainer::kContinue && pStack)   // Q14: result test first keeps the stack walk top-tested, as in the game
        {
            eResult = arFunctor(*pStack);
            pStack = pStack->spNextStack.get();
        }
        return eResult;
    }

    TESBoundObject* pObject;            // 0x00
    BSTSmartPointer<Stack> spStackData; // 0x08
};

class TESBoundObject : public TESForm
{
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: reasoned name (the inner lambda: adds one stack's count to the keyword it carries)
struct CountStackLambda
{
    BGSKeywordForm*& rpKeywordForm;
    const BGSKeyword*& rpKeyword1;
    unsigned int& ruiCount1;
    const BGSKeyword*& rpKeyword2;
    unsigned int& ruiCount2;

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        if (rpKeywordForm->HasKeyword(rpKeyword1, arStack.spExtra->GetInstanceData()))
            ruiCount1 += arStack.iCount;
        else if (rpKeywordForm->HasKeyword(rpKeyword2, arStack.spExtra->GetInstanceData()))
            ruiCount2 += arStack.iCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b936e10c806ebe91ac6aee7897ab0cd1>, Workshop.cpp: counts the items that carry either keyword)
struct lambda_b936e10c806ebe91ac6aee7897ab0cd1
{
    const BGSKeyword*& rpKeyword1;   // 0x00 src: reasoned name
    unsigned int& ruiCount1;         // 0x08 src: reasoned name
    const BGSKeyword*& rpKeyword2;   // 0x10 src: reasoned name
    unsigned int& ruiCount2;         // 0x18 src: reasoned name

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (pKeywordForm)
        {
            const CountStackLambda kCount = { pKeywordForm, rpKeyword1, ruiCount1, rpKeyword2, ruiCount2 };
            arItem.ForEachStack(kCount);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140222d20
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<lambda_b936e10c806ebe91ac6aee7897ab0cd1>(
    const lambda_b936e10c806ebe91ac6aee7897ab0cd1& functor) const;
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c

// @f4 0x140222e80  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b936e10c {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b936e10c(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b936e10c(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b936e10c(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b936e10c

// @f4 0x140222ed0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_50e27358 {
extern "C" unsigned __int64 FixedStrings_strWorkshopSnapPointString;

struct TargetEntry {
    unsigned __int64 field00;
    unsigned __int64 field08;
    unsigned __int64 type;
};

struct TargetCollection {
    void* data;
    unsigned __int64 field08;
    unsigned int size;

    bool empty() const { return size == 0; }
    TargetEntry** begin() const { return empty() ? 0 : static_cast<TargetEntry**>(data); }
    TargetEntry** end() const { return empty() ? 0 : static_cast<TargetEntry**>(data) + size; }
};

struct TargetContext {
    void* value;
};

extern "C" int Workshop_lambda_7cb17451_operator_call(void* value, TargetEntry** entry);

int BSTArray_ForEach_lambda_50e27358(TargetCollection* collection, TargetContext* functor)
{
    TargetEntry** begin = collection->begin();
    TargetEntry** end = collection->end();

    int result = 1;
    while (begin != end) {
        TargetEntry* entry = *begin;
        int current = 1;
        if (entry->type == FixedStrings_strWorkshopSnapPointString)
            current = Workshop_lambda_7cb17451_operator_call(functor->value, begin);
        result = current;
        if (result != 1)
            break;
        ++begin;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_50e27358

// @f4 0x140223000  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e2140722 {
extern "C" unsigned __int64 anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;

extern "C" bool ConnectPointNamesMatch(const void* text, const void* name);
extern "C" bool IsValidSnapPoint(const void* connectPoint);

// BSContainer::ForEachResult  // src: RTTI
enum ForEachResult
{
    kAbort = 0,
    kContinue = 1
};

struct BSFixedString
{
    const char* pData;
};

struct ConnectPointParent
{
    void* unk00;
    BSFixedString ParentName;
    BSFixedString Name;
};

struct ConnectPointHandle
{
    ConnectPointParent* pPtr;
};

struct SnapPointVisitor
{
    bool& bresult;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        bresult = IsValidSnapPoint(&handle);
        return !bresult ? kContinue : kAbort;
    }
};

struct ForEachParentFilterFunctor
{
    BSFixedString*& apParentNameFilter;
    SnapPointVisitor& arVisitor;

    ForEachResult operator()(const ConnectPointHandle& handle) const
    {
        ForEachResult result = kContinue;
        if ((apParentNameFilter != nullptr
             && handle.pPtr->ParentName.pData == (const char*)anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr
             && ConnectPointNamesMatch(apParentNameFilter, &handle.pPtr->Name))
            || apParentNameFilter == nullptr)
        {
            result = arVisitor(handle);
        }
        return result;
    }
};

struct ConnectPointArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    const ConnectPointHandle* begin() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data;
    }

    const ConnectPointHandle* end() const
    {
        return size == 0 ? nullptr : (const ConnectPointHandle*)data + size;
    }

    ForEachResult ForEachParent(const ForEachParentFilterFunctor& functor) const;
};

// Iterates connect point parents matching the optional filter until the visitor aborts.  // src: reasoned
ForEachResult ConnectPointArray::ForEachParent(const ForEachParentFilterFunctor& functor) const
{
    const ConnectPointHandle* it = begin();
    const ConnectPointHandle* endIt = end();
    ForEachResult result = kContinue;
    for (; it != endIt; ++it)
    {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_e2140722

// @f4 0x1402231b0  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_da5f5823(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_da5f5823(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_da5f5823(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x1402231e0  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_lambda_e48c2df3(void* object, void** value);
int Workshop_lambda_e48c2df3_operator_call(void* value, void* object);

void BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3(SlotOwner* owner, void* arFunctor)
{
    void* value = arFunctor;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_lambda_e48c2df3(*slot, &value) != 1) {
                        return;
                    }
                }
                if (Workshop_lambda_e48c2df3_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_lambda_e48c2df3(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_e48c2df3

// @f4 0x140223270  bscore/bstscrapset.h:82
extern "C" {
    void BSTBTreePolicy_IterateNode_lambda_e509066e(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_e509066e(void* self, void* arFunctor)
{
    void* param_rcx_10 = *(void**)((uint8_t*)self + 0x10);
    void* param_rdx_ptr = arFunctor;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_lambda_e509066e(param_rcx_10, &param_rdx_ptr);
    }
}

// @f4 0x1402232a0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_f102c039 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* arFunctor)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == arFunctor->key->key) {
            if (*arFunctor->override != 0 || p->value != 0)
                *arFunctor->found = 1;
        }
        keepGoing = (*arFunctor->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_f102c039

// @f4 0x140223340  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_ebfd69bd {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

int Workshop_lambda_e75324c6_operator_call(void* context, Item** item);

struct TypeVisitor
{
    void* context;              // 0x00

    int operator()(Item** item)
    {
        int result = 1;
        if ((*item)->type == FixedStrings_strWorkshopSnapPointString)
            result = Workshop_lambda_e75324c6_operator_call(context, item);
        return result;
    }
};

struct ItemArray
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_ebfd69bd(TypeVisitor& visit);
};

// Visits the items of type FixedStrings_strWorkshopSnapPointString until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_lambda_ebfd69bd(TypeVisitor& functor)
{
    Item** it = begin();
    Item** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = functor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ebfd69bd

// @f4 0x1402233e0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_f87b9cb6 {
// BSTArray_ForEach_lambda_f87b9cb6: hands each 16-byte entry of a small array to Workshop_lambda_f87b9cb6_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps one entry in
// place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class EntryVisitor;

struct SmallEntry
{
    uint8_t unknown000[0x10];
};

uint32_t Workshop_lambda_f87b9cb6_operator_call(EntryVisitor& visitor, SmallEntry& entry);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[0x10];
    };
};

struct SmallEntryArray
{
    uint32_t BSTArray_ForEach_lambda_f87b9cb6(EntryVisitor& visitor);

    bool empty() const { return base.size == 0; }
    SmallEntry* begin() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()); }
    SmallEntry* end() { return empty() ? 0 : static_cast<SmallEntry*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallEntryArray::BSTArray_ForEach_lambda_f87b9cb6(EntryVisitor& functor)
{
    uint32_t result = 1;
    for (SmallEntry& entry : *this)
    {
        result = Workshop_lambda_f87b9cb6_operator_call(functor, entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f87b9cb6

// @f4 0x140223480  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_f4a1570d {
struct Item
{
    char pad00[0x10];
    void* type;                 // 0x10
};

extern void* FixedStrings_strWorkshopSnapPointString;

int Workshop_lambda_251b328c_operator_call(void* context, Item** item);

struct TypeVisitor
{
    void* context;              // 0x00

    int operator()(Item** item)
    {
        int result = 1;
        if ((*item)->type == FixedStrings_strWorkshopSnapPointString)
            result = Workshop_lambda_251b328c_operator_call(context, item);
        return result;
    }
};

struct ItemArray
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_f4a1570d(TypeVisitor& visit);
};

// Visits the items of type FixedStrings_strWorkshopSnapPointString until the visitor returns something other than 1.
int ItemArray::BSTArray_ForEach_lambda_f4a1570d(TypeVisitor& functor)
{
    Item** it = begin();
    Item** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = functor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f4a1570d

// @f4 0x1402235a0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_4ff8b408 {
class ActorValueInfo;


// src: PC_PDB_2019 (BSTArray<T> as used here: storage, capacity, count)
template <class T>
class ArrayView {
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };

    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && arFunctor(*it) == 0)
                break;
        }
    }

    T* pData;               // 00
    uint32_t uiCapacity;    // 08
    uint32_t uiPad;         // 0c
    uint32_t uiSize;        // 10
};

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo {
public:
    bool GetIsHidden() const { return ((uiFlags >> 1) & 1) != 0; }

    char unk000[0x16c];
    uint32_t uiFlags;       // 16c
    uint32_t eType;         // 170
};

// src: PC_PDB_2019 (ActorValue)
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    enum AVType {
        kDerived = 5,
        kAll = 10
    };

    // ForEachActorValue<lambda> (its lambda type name cannot be written in source)
    static void ForEachActorValue(const struct ClearDamageLambda& arFunctor, AVType aeType);

    ActorValueInfo* pNamedValues[0x87];             // 000 the named actor values (pABSORB_CHANCE...)
    ArrayView<ActorValueInfo*> DerivedA;   // 438
};

// src: PC_PDB_2019 (TESDataHandler, reduced)
class TESDataHandler {
public:
    char unk000[0x998];
    ArrayView<ActorValueInfo*> ActorValueInfoA;   // 998 formArrays[ACTOR_VALUE_INFO]
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner {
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
};

class Actor {
public:
    char unk00[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda of the workshop: clears the damage of each actor value.
struct ClearDamageLambda {
    Actor* pActor;      // 00

    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        pActor->kActorValueOwner.RestoreActorValue(*apInfo, -pActor->kActorValueOwner.GetModifier(2, *apInfo));
        pActor->kActorValueOwner.SetBaseActorValue(*apInfo, 0.0f);
        return BSContainer::kContinue;
    }

    // The same call operator, as compiled out of line in the game.
    BSContainer::ForEachResult Workshop_lambda_4ff8b408_operator_call(ActorValueInfo* apInfo) const;
};

// The filter of ForEachActorValue: the values of a type that are not hidden.
struct FilteredActorValueVisitor {
    FilteredActorValueVisitor(const ClearDamageLambda& arFunctor, ActorValue::AVType aeType) : rFunctor(arFunctor), eType(aeType) {}
    __forceinline BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if ((eType == ActorValue::kAll || apInfo->eType == (uint32_t)eType) && !apInfo->GetIsHidden())
            return rFunctor.Workshop_lambda_4ff8b408_operator_call(apInfo);
        return BSContainer::kContinue;
    }
    const ClearDamageLambda& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1402235a0
void ActorValue::ForEachActorValue(const ClearDamageLambda& arFunctor, AVType aeType)
{
    if (aeType == kDerived)
    {
        QInstance().DerivedA.ForEach(arFunctor);
    }
    else
    {
        FilteredActorValueVisitor kVisitor(arFunctor, aeType);
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->ActorValueInfoA.ForEach(kVisitor);
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_4ff8b408

// @f4 0x1402236d0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_73807de3 {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();
int32_t Workshop_lambda_73807de3_operator_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_lambda_73807de3(EntryVisitor* arFunctor, uint32_t aeType)
{
    if (aeType == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && Workshop_lambda_73807de3_operator_call(arFunctor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_TESDataHandler->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (aeType == 10 || entry->category == aeType) && !entry->IsHidden() &&
                Workshop_lambda_73807de3_operator_call(arFunctor, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_73807de3

// @f4 0x1402237b0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_b030d93a {
struct VisitEntry
{
    uint8_t formData[0x16c];
    uint32_t flags;
    uint32_t category;

    bool IsHidden() const { return (flags & 2) ? true : false; }
};

struct EntryRange
{
    VisitEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    VisitEntry** Begin() const
    {
        VisitEntry** begin = 0;
        if (count)
            begin = entries;
        return begin;
    }

    VisitEntry** End() const
    {
        VisitEntry** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

struct LocalEntries
{
    uint8_t managerData[0x438];
    EntryRange activeEntries;
};

struct GlobalEntries
{
    uint8_t managerData[0x998];
    EntryRange allEntries;
};

struct EntryVisitor;
extern GlobalEntries* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
LocalEntries* BSTSingletonImplicit_ActorValue_QInstance();
int32_t Workshop_lambda_b030d93a_operator_call(EntryVisitor* visitor, VisitEntry* entry);

void ActorValue_ForEachActorValue_lambda_b030d93a(EntryVisitor* arFunctor, uint32_t aeType)
{
    if (aeType == 5)
    {
        const EntryRange& range = BSTSingletonImplicit_ActorValue_QInstance()->activeEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && Workshop_lambda_b030d93a_operator_call(arFunctor, entry) == 0)
                break;
        }
    }
    else
    {
        const EntryRange& range = BSTSingletonSDMBase_pinstanceS_TESDataHandler->allEntries;
        VisitEntry** current = range.Begin();
        VisitEntry** end = range.End();
        for (; current != end; ++current)
        {
            VisitEntry* entry = *current;
            if (entry && (aeType == 10 || entry->category == aeType) && !entry->IsHidden() &&
                Workshop_lambda_b030d93a_operator_call(arFunctor, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_b030d93a

// @f4 0x140223890  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_fda6ddcd {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int Workshop_lambda_fda6ddcd_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_fda6ddcd(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!Workshop_lambda_fda6ddcd_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!Workshop_lambda_fda6ddcd_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_fda6ddcd

// @f4 0x140223970  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_0d86108d(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_0d86108d(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d

// @f4 0x140223a20  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_lambda_e6d372fb(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_lambda_e6d372fb(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb

// @f4 0x140223ad0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_1b331e43 {
struct TESObjectCELL
{
    uint64_t unk0;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t flags;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t cCellState;
    uint8_t bAutoWaterLoaded;
    uint8_t bCellDetached;
    uint8_t unk47;
    uint64_t spExtraList;
    uint64_t pCellData;
    uint64_t pCellLand;
    uint64_t unk60;
    uint64_t pNavMeshes;
    uint64_t ReferencesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t spAutoWater;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t WaterSet_pTerminator;
    uint64_t unkB0;
    uint64_t WaterSet_pTable;
    uint64_t kSpinLock;
    void* pWorldSpace;
};

struct NodeRef
{
    TESObjectCELL* node;
};

struct Request
{
    TESObjectCELL** source;
    void* argument;
};

class GridCellArray
{
public:
    NodeRef* GridCellArray_Get(uint32_t row, uint32_t column);
    int GridCellArray_ForEachAttachedCell_lambda_1b331e43(Request* request, TESObjectCELL* filter);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t iDimension;
};

void TESObjectCELL_ForEachReference_lambda_3f2169cc(TESObjectCELL* node, void* argument);

int GridCellArray::GridCellArray_ForEachAttachedCell_lambda_1b331e43(Request* arFunctor, TESObjectCELL* apStartCell)
{
    for (uint32_t row = 0; row < iDimension; ++row) {
        for (uint32_t column = 0; column < iDimension; ++column) {
            TESObjectCELL* node = GridCellArray_Get(row, column)->node;
            if (!node || node->cCellState != 8)
                continue;
            if (apStartCell) {
                if (apStartCell != node)
                    continue;
                apStartCell = 0;
            }
            void* a = (node->flags & 1) ? 0 : node->pWorldSpace;
            TESObjectCELL* other = *arFunctor->source;
            void* b = (other->flags & 1) ? 0 : other->pWorldSpace;
            if (a != b)
                continue;
            TESObjectCELL_ForEachReference_lambda_3f2169cc(node, arFunctor->argument);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_1b331e43

// @f4 0x140223ba0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_67ebf12b {
// GridCellArray_ForEachAttachedCell_lambda_67ebf12b
// Visits every cell of a square grid. The grid's Get returns the address of
// the slot; a cell is taken only when its type byte is 8 and it is not the
// caller's excluded cell. The excluded cell is cleared once it is matched.


struct GridCellArray
{
    uint8_t pad00[0x10];
    uint32_t size; // +0x10
    int ForEachAttachedCell(void** context, TESObjectCELL* skip);
};

extern TESObjectCELL** GridCellArray_Get(GridCellArray* cells, uint32_t row, uint32_t column);
extern void TESObjectCELL_ForEachReference_lambda_d1f6400f(TESObjectCELL* cell, void* context);

int GridCellArray::ForEachAttachedCell(void** arFunctor, TESObjectCELL* apStartCell)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        for (uint32_t j = 0; j < size; ++j)
        {
            TESObjectCELL* cell = *GridCellArray_Get(this, i, j);
            if (!cell)
                continue;
            if (cell->cCellState != 8)
                continue;
            if (apStartCell)
            {
                if (apStartCell != cell)
                    continue;
                apStartCell = 0;
            }
            TESObjectCELL_ForEachReference_lambda_d1f6400f(cell, *arFunctor);
        }
    }
    return true;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_67ebf12b

// @f4 0x140223c40  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_d67039b4 {
extern "C" void* GridCellArray_Get(void* self, uint32_t a, uint32_t b);
extern "C" void TESObjectCELL_ForEachReference_lambda_1ffa9604(void* self, void* a);

struct GridCellArray {
    uint8_t unk00[0x10];
    uint32_t iDimension;
};

extern "C" int GridCellArray_ForEachAttachedCell_lambda_d67039b4(GridCellArray* self, void** arFunctor, void* apStartCell)
{
    uint32_t eax = self->iDimension;
    uint32_t ebp = 0;
    if (eax != 0) {
        do {
            uint32_t ebx = 0;
            if (eax != 0) {
                do {
                    void* rax = GridCellArray_Get(self, ebp, ebx);
                    void* rcx = *static_cast<void**>(rax);
                    if (rcx != nullptr && *(reinterpret_cast<uint8_t*>(rcx) + 0x44) == 8) {
                        if (apStartCell != nullptr) {
                            if (apStartCell != rcx) {
                                goto next;
                            }
                            apStartCell = nullptr;
                        }
                        TESObjectCELL_ForEachReference_lambda_1ffa9604(rcx, *arFunctor);
                    }
                next:
                    ++ebx;
                } while (ebx < self->iDimension);
            }
            eax = self->iDimension;
            ++ebp;
        } while (ebp < eax);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_d67039b4

// @f4 0x140223e80  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_aabeb3da

// @f4 0x140223f10  shared/tesforms/objects/TESObjectMISC.h:118
namespace ns_TESObjectMISC_ForEachComponentAndCount_lambda_df16a1f2 {
class TESForm;

// The value half of a component pair.  src: reasoned
struct ComponentVal
{
    uint32_t m_uCount;   // 0x08
    uint32_t m_pad00c;
};

// One component entry.  src: reasoned
struct ComponentTuple
{
    TESForm* m_pForm;       // 0x00
    ComponentVal m_kValue;  // 0x08
};

// The component array.  src: reasoned (BSTArray<..., BSTArrayHeapAllocator>)
struct ComponentArray
{
    ComponentTuple* m_pData;   // 0x00
    uint32_t m_uCapacity;      // 0x08
    uint32_t m_pad00c;
    uint32_t m_uSize;          // 0x10
};

// The counting functor: the array to fill and the running maximum.  src: reasoned
struct CountFunctor
{
    void* m_pArray;          // 0x00
    uint32_t* m_puiCount;    // 0x08

    void operator()(TESForm* pForm, uint32_t uiCount) const;
};

class TESObjectMISC
{
public:
    char m_pad000[0x158];
    ComponentArray* pComponentDataA;   // 0x158

    template <class F>
    void ForEachComponentAndCount(const F& aFunctor) const;
};

extern "C" void Workshop_AggregateItemAndCount_TESForm(void* apArray, TESForm* apForm, unsigned int auiCount);

// A by-value iteration range: the empty case keeps the bounds at NULL.
struct ComponentRange
{
    ComponentTuple* m_pBegin;   // 0x00
    ComponentTuple* m_pEnd;     // 0x08
};

inline ComponentRange GetComponentRange(const ComponentArray* apArray)
{
    ComponentRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apArray->m_uSize != 0)
    {
        kRange.m_pBegin = apArray->m_pData;
        kRange.m_pEnd = apArray->m_pData + apArray->m_uSize;
    }
    return kRange;
}

// src: reasoned 0x140223f10
template <class F>
void TESObjectMISC::ForEachComponentAndCount(const F& aFunctor) const
{
    if (pComponentDataA == NULL)
        return;

    const ComponentRange kRange = GetComponentRange(pComponentDataA);

    for (ComponentTuple* pCur = kRange.m_pBegin; pCur != kRange.m_pEnd; ++pCur)
    {
        TESForm* pForm = pCur->m_pForm;
        uint32_t uiCount = pCur->m_kValue.m_uCount;
        if (*(const uint8_t*)((const char*)pForm + 0x1a) != 8)
            continue;

        uint32_t uiMax = *aFunctor.m_puiCount;
        if (uiMax > uiCount)
            uiCount = uiMax;

        Workshop_AggregateItemAndCount_TESForm(aFunctor.m_pArray, pForm, uiCount);
    }
}

template void TESObjectMISC::ForEachComponentAndCount<CountFunctor>(const CountFunctor& aFunctor) const;
}   // namespace ns_TESObjectMISC_ForEachComponentAndCount_lambda_df16a1f2

// @f4 0x140223f90  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_09033b36 {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36;
void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_09033b36();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* m_kName_pData;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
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
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs { void* visitor; };
struct ParentArgs { const BSFixedString* const* filter; void* visitor; };

void BSTArray_ForEach_lambda_d7600ad0(void* points, const ChildArgs* args);
void BSTArray_ForEach_lambda_83bbf3b8(void* points, const ParentArgs* args);

void ForEachConnectPoint_lambda_09033b36(const TESObjectREFR* ref, void* arVisitor, bool abParents, const BSFixedString* apParentNameFilter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!abParents) {
        NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
        if (!extra)
            return;
        ChildArgs args = { arVisitor };
        BSTArray_ForEach_lambda_d7600ad0(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
    if (!extra)
        return;
    if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36 & 1)) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36 |= 1;
        new (&anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr) BSFixedString("WorkshopConnectPoints");
        atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_09033b36);
    }
    ParentArgs args = { &apParentNameFilter, arVisitor };
    BSTArray_ForEach_lambda_83bbf3b8(&extra->points, &args);
}
}   // namespace ns_ForEachConnectPoint_lambda_09033b36

// @f4 0x140224060  shared/misc/Workshop.cpp:1034
namespace ns_ForEachConnectPoint_lambda_4b299c8a {
class BSFixedString { public: BSFixedString(const char*) throw(); const char* data; };
extern BSFixedString BSConnectPoint_Parents_TagS;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a;
void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_4b299c8a();

class NiExtraData {
public:
    void* unk00;
    void* unk08;
    void* m_kName_pData;
    void* points;
};

class NiObjectNET { public: NiExtraData* GetExtraData(const BSFixedString& key) const; };

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
public:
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
    virtual NiAVObject* Get3D() const;
};

struct ChildArgs { void* visitor; };
struct ParentArgs { const BSFixedString* const* filter; void* visitor; };

void BSTArray_ForEach_lambda_2489579b(void* points, const ChildArgs* args);
void BSTArray_ForEach_lambda_e2140722(void* points, const ParentArgs* args);

void ForEachConnectPoint_lambda_4b299c8a(const TESObjectREFR* ref, void* arVisitor, bool abParents, const BSFixedString* apParentNameFilter)
{
    if (!ref)
        return;
    NiAVObject* node = ref->Get3D();
    if (!node)
        return;
    if (!abParents) {
        NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
        if (!extra)
            return;
        ChildArgs args = { arVisitor };
        BSTArray_ForEach_lambda_2489579b(&extra->points, &args);
        return;
    }
    NiExtraData* extra = node->GetExtraData(BSConnectPoint_Parents_TagS);
    if (!extra)
        return;
    if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a & 1)) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_4b299c8a |= 1;
        new (&anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr) BSFixedString("WorkshopConnectPoints");
        atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_4b299c8a);
    }
    ParentArgs args = { &apParentNameFilter, arVisitor };
    BSTArray_ForEach_lambda_e2140722(&extra->points, &args);
}
}   // namespace ns_ForEachConnectPoint_lambda_4b299c8a

// @f4 0x140224790  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_36a0db9a {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct ContainerObject {
    uint32_t count;
    uint32_t unk04;
    TESForm* value;
};

struct Stack {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct BGSInventoryItem {
    TESForm* value;
    Stack* spStackData;
};

struct FindFunctor {
    __forceinline uint32_t operator()(ContainerObject* entry) {
        uint32_t result = 1;
        if (entry) {
            uint32_t count = entry->count;
            BGSInventoryItem* current = target;
            current->value = entry->value;
            Stack* sub = current->spStackData;
            if (sub) {
                sub->count = count < 1 ? 1 : count;
            }
            TESForm* form = target->value;
            if (form && form->formType == 0x32) {
                **out = form;
            }
            result = 0;
        }
        return result;
    }

    BGSInventoryItem* target;
    TESForm*** out;
};

struct TESContainer {
    uint32_t TESContainer_ForEachContainerObject_lambda_36a0db9a(FindFunctor* functor);

    uint64_t unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits entries until the functor stops.
uint32_t TESContainer::TESContainer_ForEachContainerObject_lambda_36a0db9a(FindFunctor* arFunc) {
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        result = (*arFunc)(pContainerObjectsA[i]);
        if (result != 1) {
            i = uiNumContainerObjects;
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_36a0db9a

// @f4 0x140224820  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_8b423114 {
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BaseFormComponent, public KeywordFormInterface {
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

template <class T>
struct SmartPointer {
    T* pPtr;
};

struct ContainerObject {
    uint32_t i_count;
    TESForm* pObj;
};

struct BGSInventoryItem {
    struct Stack {
        uint8_t pad00[0x10];
        SmartPointer<Stack> spNextStack;
        SmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
    };

    TESForm* pObject;
    SmartPointer<Stack> spStackData;

    template <class Func>
    int ForEachStack(Func& arFunc)
    {
        Stack* stack = spStackData.pPtr;
        int result = 1;
        do {
            if (stack == nullptr) {
                break;
            }
            result = arFunc(*stack);
            if (result == 0) {
                break;
            }
            stack = stack->spNextStack.pPtr;
        } while (result == 1);
        return result;
    }
};

struct TESContainer {
    void* vftable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct FoodWaterFunctor {
    const BGSKeyword** pfoodKeyword;
    uint32_t* storedFood;
    const BGSKeyword** pwaterKeyword;
    uint32_t* storedWater;

    struct StackFunctor {
        BGSKeywordForm* keywordForm;
        const BGSKeyword** pfoodKeyword;
        uint32_t* storedFood;
        const BGSKeyword** pwaterKeyword;
        uint32_t* storedWater;

        int operator()(BGSInventoryItem::Stack& arStack) const
        {
            if (keywordForm->HasKeyword(*pfoodKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedFood += arStack.uiCount;
                return 1;
            }
            if (keywordForm->HasKeyword(*pwaterKeyword, arStack.spExtra.pPtr->GetInstanceData())) {
                *storedWater += arStack.uiCount;
            }
            return 1;
        }
    };

    void operator()(BGSInventoryItem& arItem) const
    {
        BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(arItem.pObject);
        if (keywordForm != nullptr) {
            StackFunctor stackFunctor;
            stackFunctor.keywordForm = keywordForm;
            stackFunctor.pfoodKeyword = pfoodKeyword;
            stackFunctor.storedFood = storedFood;
            stackFunctor.pwaterKeyword = pwaterKeyword;
            stackFunctor.storedWater = storedWater;
            arItem.ForEachStack(stackFunctor);
        }
    }
};

struct ContainerFunctor {
    BGSInventoryItem* ritem;
    const FoodWaterFunctor* arFunctor;
};

// Iterates container entries and accumulates keyword-matched stack counts.
// src: PC_PDB_2019 0x140224820
int TESContainer_ForEachContainerObject_lambda_8b423114(TESContainer* apContainer, ContainerFunctor* arFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < apContainer->uiNumContainerObjects; ++i) {
        ContainerObject* pEntry = apContainer->pContainerObjectsA[i];
        if (pEntry != nullptr) {
            uint32_t i_count = pEntry->i_count;
            BGSInventoryItem& rItem = *arFunc->ritem;
            rItem.pObject = pEntry->pObj;
            if (rItem.spStackData.pPtr != nullptr) {
                rItem.spStackData.pPtr->uiCount = i_count < 1 ? 1 : i_count;
            }
            (*arFunc->arFunctor)(*arFunc->ritem);
            result = 1;
            if (result == 0) {
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8b423114

// @f4 0x140224a00  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_5fc654ea {
struct ChildReference;
struct ChildVisitor;
int Workshop_lambda_5fc654ea_operator_call(ChildVisitor* visitor, ChildReference* child);

struct ChildArray
{
    ChildReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct TESDataHandler
{
    std::aligned_storage<0x68, 8>::type cellState;
    ChildArray groups[4];

    void TESDataHandler_ForEachFormOfType_lambda_5fc654ea(int group, ChildVisitor* visitor);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_5fc654ea(int aeType, ChildVisitor* arFunc)
{
    ChildArray& children = groups[aeType];
    ChildReference** current = 0;
    if (children.count)
        current = children.entries;
    ChildReference** end = 0;
    if (children.count)
        end = children.entries + children.count;
    for (; current != end; ++current)
    {
        ChildReference* child = *current;
        if (child && !Workshop_lambda_5fc654ea_operator_call(arFunc, child))
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_5fc654ea

// @f4 0x140224a70  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_65b5a74c {
struct Candidate
{
    void* vtable;
    uint8_t eventState[0x164];
    uint32_t flags;
    int32_t category;
};

struct CandidateGroup
{
    Candidate** entries;
    uint64_t capacity;
    uint32_t count;

    Candidate** Iterator(uint32_t index, uint32_t length)
    {
        Candidate** iterator = 0;
        if (length)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct TESDataHandler
{
    uint8_t registryState[0x68];
    CandidateGroup groups[1];
};

struct CategoryFilter
{
    int32_t category;
};

struct CandidateVisitor
{
    CategoryFilter* filter;
    void* destination;

    bool Continue(Candidate* candidate);
};

int Workshop_lambda_73807de3_operator_call(void* destination, Candidate* candidate);

inline bool CandidateVisitor::Continue(Candidate* candidate)
{
    if (candidate)
    {
        const int32_t category = filter->category;
        if ((category == 10 || candidate->category == category) &&
            !(static_cast<uint8_t>(candidate->flags >> 1) & 1))
        {
            return Workshop_lambda_73807de3_operator_call(destination, candidate) != 0;
        }
    }
    return true;
}

void TESDataHandler_ForEachFormOfType_lambda_65b5a74c(TESDataHandler* registry, int32_t aeType, CandidateVisitor* arFunc)
{
    CandidateGroup& group = registry->groups[aeType];
    const uint32_t count = group.count;
    Candidate** current = group.Iterator(0, count);
    Candidate** end = group.Iterator(count, count);

    if (current != end)
    {
        do
        {
            if (!arFunc->Continue(*current))
            {
                break;
            }
            ++current;
        } while (current != end);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_65b5a74c

// @f4 0x140224b00  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d41476b {
struct ListedItem {
    void* unk000;  // 000
    void* unk008;  // 008
    void* unk010;  // 010
    void* unk018;  // 018
    void* unk020;  // 020
    void* unk028;  // 028
    void* unk030;  // 030
    void* unk038;  // 038
    void* unk040;  // 040
    void* unk048;  // 048
    void* unk050;  // 050
    void* unk058;  // 058
    void* unk060;  // 060
    void* unk068;  // 068
    void* unk070;  // 070
    void* unk078;  // 078
    void* unk080;  // 080
    void* unk088;  // 088
    void* unk090;  // 090
    void* unk098;  // 098
    void* unk0A0;  // 0A0
    void* unk0A8;  // 0A8
    void* unk0B0;  // 0B0
    void* unk0B8;  // 0B8
    void* unk0C0;  // 0C0
    void* unk0C8;  // 0C8
    void* unk0D0;  // 0D0
    void* unk0D8;  // 0D8
    void* unk0E0;  // 0E0
    void* unk0E8;  // 0E8
    void* unk0F0;  // 0F0
    void* unk0F8;  // 0F8
    void* unk100;  // 100
    void* unk108;  // 108
    void* unk110;  // 110
    void* unk118;  // 118
    void* unk120;  // 120
    void* unk128;  // 128
    void* unk130;  // 130
    void* unk138;  // 138
    void* unk140;  // 140
    void* unk148;  // 148
    void* unk150;  // 150
    void* unk158;  // 158
    void* unk160;  // 160
    uint32_t unk168;  // 168
    uint32_t flags;  // 16C: bit 1 set while the item is skipped

    bool IsSkipped() const { return (flags >> 1) & 1; }
    int32_t type;    // 170
};

struct ItemVisitor {
    int32_t Workshop_lambda_b030d93a_operator_call(ListedItem* item);
};

// The type every visited item must have (10: any type) and the visitor that sees them.
struct ItemFilter {
    const int32_t* type;   // 00
    ItemVisitor* visitor;  // 08
};

// An array of item pointers.
struct ItemList : BSTArrayHeapAllocator, BSTArrayBase {
};

struct TESDataHandler {
    void* mLock;  // 00
    void* pSinksA_pBuffer;  // 08
    void* unk10;  // 10
    void* unk18;  // 18
    void* pPendingRegistersA_pBuffer;  // 20
    void* unk28;  // 28
    void* unk30;  // 30
    void* pPendingUnregistersA_pBuffer;  // 38
    void* unk40;  // 40
    void* unk48;  // 48
    void* unk50;  // 50
    void* unk58;  // 58
    void* pObjectList;  // 60
    ItemList lists[1];  // 68

    void TESDataHandler_ForEachFormOfType_lambda_7d41476b(int32_t listIndex, ItemFilter& filter);
};

// Shows the visitor every item of one list that has the filter's type and is not skipped; stops when it says so.
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_7d41476b(int32_t aeType, ItemFilter& arFunc)
{
    ItemList& list = lists[aeType];
    ListedItem** it = NULL;
    if (list.size) {
        it = static_cast<ListedItem**>(list.data);
    }
    ListedItem** end = NULL;
    if (list.size) {
        end = static_cast<ListedItem**>(list.data) + list.size;
    }
    for (; it != end; ++it) {
        ListedItem* item = *it;
        if (item) {
            int32_t type = *arFunc.type;
            if (type == 10 || item->type == type) {
                if (!item->IsSkipped()) {
                    if (arFunc.visitor->Workshop_lambda_b030d93a_operator_call(item) == 0) {
                        return;
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_7d41476b

// @f4 0x140224b90  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int Workshop_lambda_4ff8b408_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (Workshop_lambda_4ff8b408_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f0e8aa7

// @f4 0x140224c20  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f4fa36a {
struct GroupEntry;
struct GroupVisitor;

struct EntryArray
{
    GroupEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    GroupEntry** GetIterator(uint32_t index, uint32_t size) const
    {
        GroupEntry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

struct TESDataHandler
{
    static const size_t GroupsOffset = 0x68;

    const EntryArray& GetGroup(int32_t groupIndex) const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return reinterpret_cast<const EntryArray*>(storage + GroupsOffset)[groupIndex];
    }

    void TESDataHandler_ForEachFormOfType_lambda_9f4fa36a(int32_t groupIndex, GroupVisitor* visitor);
};

int32_t Workshop_lambda_9f4fa36a_operator_call(GroupVisitor* visitor, GroupEntry* entry);

void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_9f4fa36a(int32_t aeType, GroupVisitor* arFunc)
{
    const EntryArray& group = GetGroup(aeType);
    const uint32_t count = group.count;
    GroupEntry** entry = group.GetIterator(0, count);
    GroupEntry** end = group.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        GroupEntry* current = *entry;
        if (current && Workshop_lambda_9f4fa36a_operator_call(arFunc, current) == 0)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9f4fa36a

// @f4 0x140224c90  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_a75a944e {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int Workshop_lambda_a75a944e_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && Workshop_lambda_a75a944e_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_a75a944e

// @f4 0x140224d00  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_cc0c30fc {
class TESFile;


class TESForm : public BaseFormComponent {
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSKeyword : public TESForm {};
class BGSConstructibleObject : public TESForm {};

class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* objects[394];
};


namespace Workshop {
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

struct WorkshopRecipeFilterFunctor {
    BGSKeyword** pKeyword;
    bool* pbCanShow;

    void operator()(TESForm* apForm) const {
        if (!apForm) {
            return;
        }
        if (*pKeyword && !(*pKeyword)->IsDeleted()) {
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pFilter = *pKeyword;
            if (rManager.objects[382] == pFilter) {
                pFilter = 0;
            }
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), pFilter)) {
                *pbCanShow = true;
            }
        }
    }
};


class TESDataHandler {
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const Functor& arFunc);

    uint64_t eventSource[12];
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x140224d00
template <>
void TESDataHandler::ForEachFormOfType<WorkshopRecipeFilterFunctor>(ENUM_FORM_ID aeType, const WorkshopRecipeFilterFunctor& arFunc) {
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it) {
        arFunc(*it);
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_cc0c30fc

// @f4 0x140224dc0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_ef5863bb {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int Workshop_lambda_fda6ddcd_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_ef5863bb(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (Workshop_lambda_fda6ddcd_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_ef5863bb

// @f4 0x140224e50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSTSet {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode {
    unsigned int id;
    void* connections;
};
}

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T, template <class> class H> struct BSTSet {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

struct GridAdjacencyLambda {
    std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>& fn;
    BSContainer::ForEachResult operator()(unsigned int const& k, BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* const& v) const {
        PowerUtils::GridAdjacencyMapNode node;
        node.id = k;
        node.connections = v;
        return fn(node);
    }
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int count;
    unsigned char pad1[0x18];
    Entry* pTable;
};

typedef BSTSet<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy>* GridSetPtr;
typedef BSTScatterTableTraits<
    unsigned int,
    GridSetPtr,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, GridSetPtr, BSTScatterTableDefaultKVStorage> >,
    8> GridTraits;

typedef BSTScatterTableBase<GridTraits> Table;

// src: PC_PDB_2019 0x140224e50
extern "C" void BSTScatterTableBase_ForEachImpl_BSTSet(Table const* self, GridAdjacencyLambda const& aFunctor)
{
    typedef Table::Entry Entry;
    Entry* p = 0;
    Entry* end1 = 0;
    if (self->pTable) {
        p = self->pTable;
        end1 = self->pTable + self->count;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    Entry* end2 = self->pTable ? self->pTable + self->count : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (p != end2) {
        do {
            if (result != BSContainer::kContinue) break;
            result = aFunctor(p->key, p->value);
            do { p += 1; } while (p < end1 && p->next == 0);
        } while (p != end2);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSTSet

// @f4 0x140224f20  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSTTuple3 {
struct Value;

struct Entry {
    uint64_t key;
    Value* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;
};

struct Target;

int Workshop_lambda_752d9629_operator_call(Target* target, uint64_t key, Value* value);

static bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Calls a function on every key and value of a hash table while the result stays 1.
int BSTScatterTableBase_ForEachImpl_BSTTuple3(Table* table, Target* aFunctor)
{
    Entry* begin = 0;
    Entry* end = 0;
    if (table->entries) {
        begin = table->entries;
        end = begin + table->count;
        while (IsEmpty(begin, end)) {
            ++begin;
        }
    }
    Entry* last = table->entries ? table->entries + table->count : 0;
    int result = 1;
    while (begin != last && result == 1) {
        result = Workshop_lambda_752d9629_operator_call(aFunctor, begin->key, begin->value);
        do {
            ++begin;
        } while (begin < end && begin->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSTTuple3

// @f4 0x140224fd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0befc65d {
// src: PC_PDB_2019 0x140224fd0
// BSTScatterTableBase<...PowerUtils::GridConnection...>::ForEachImpl<...SetForEachConstShimFunctor<lambda>>
// Walk the occupied slots of a GridConnection set and hand each one to the
// caller's shim functor; stop as soon as the functor asks to.

namespace PowerUtils
{
    struct GridConnection
    {
        unsigned __int64 handle;    // 0x00
    };
}

struct GridSetEntry
{
    PowerUtils::GridConnection key;     // 0x00
    GridSetEntry*              next;    // 0x08  null while the slot is free
};

// A cursor over the slot array that knows whether the slot it sits on is free.
struct GridSetCursor
{
    GridSetEntry* cur;      // 0x00
    GridSetEntry* end;      // 0x08

    bool AtFreeSlot() const { return cur < end && cur->next == 0; }
};

struct GridSetIterator
{
    GridSetEntry* first;    // 0x00  slot the iterator sits on
    GridSetEntry* second;   // 0x08  one past the last slot

    GridSetEntry& operator*() const { return *first; }
    bool operator!=(const GridSetIterator& a_rhs) const { return first != a_rhs.first; }

    GridSetIterator& operator++()
    {
        do
        {
            ++first;
        }
        while (first < second && first->next == 0);
        return *this;
    }
};

// The caller's own callable, reached through a std::function it captured by
// reference; a slot handler answers 1 to keep walking, 0 to stop.
struct GridSetLambda
{
    const std::function<int(const GridSetEntry&)>& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridSetShimFunctor
{
    const GridSetLambda& m_functor;

    int operator()(const GridSetEntry& a_entry) const { return m_functor(a_entry); }
};

struct GridScatterTable
{
    unsigned int      unk00;        // 0x00
    unsigned int      capacity;     // 0x04  slot count, a power of two
    unsigned int      unk08;        // 0x08
    unsigned int      unk0c;        // 0x0c
    void*             chainEnd;     // 0x10
    unsigned __int64  unk18;        // 0x18
    GridSetEntry*     table;        // 0x20  slot array

    GridSetIterator begin() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
        {
            GridSetCursor cursor;
            cursor.cur = table;
            cursor.end = table + capacity;
            while (cursor.AtFreeSlot())
                cursor.cur += 1;
            it.first = cursor.cur;
            it.second = cursor.end;
        }
        return it;
    }

    GridSetIterator end() const
    {
        GridSetIterator it = { 0, 0 };
        if (table)
            it.first = table + capacity;
        return it;
    }

    void ForEachImpl(const GridSetShimFunctor& aFunctor) const;
};

void GridScatterTable::ForEachImpl(const GridSetShimFunctor& aFunctor) const
{
    GridSetIterator it = begin();
    GridSetIterator last = end();
    int keepGoing = 1;
    while (it != last && keepGoing == 1)
    {
        keepGoing = aFunctor(*it);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0befc65d

// @f4 0x140225250  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5067e6c8 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int Workshop_lambda_5067e6c8_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_5067e6c8(SlotTable* table, void** aFunctor)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = Workshop_lambda_5067e6c8_operator_call(*aFunctor, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5067e6c8

// @f4 0x1402252f0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6c7925db {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI
class TESForm {
public:
    // TESForm::GetFormByNumericID  // src: modding community (Buffout 4 PDB)
    static TESForm* TESForm_GetFormByNumericID(uint32_t formID);
};

namespace PowerUtils {
// A connection in a power grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a form id first)
struct GridConnection {
    uint32_t formID;
    uint32_t other;
};
}

// A hash table: a set of power grid connections.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConnectionSet {
public:
    struct Entry {
        PowerUtils::GridConnection key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<PowerUtils::GridConnection,BSTScatterTableDefaultHashP  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_6c7925db(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_6c7925db8600b0aa50275bec08451a92_: finds the first connection whose form exists (its type has no name in C++).
struct FindConnectedForm {
    BSContainer::ForEachResult operator()(const PowerUtils::GridConnection& connection) const
    {
        form = TESForm::TESForm_GetFormByNumericID(connection.formID);
        return form ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESForm*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(PowerUtils::GridConnection const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ConnectionSet::BSTScatterTableBase_ForEachImpl_lambda_6c7925db<SetForEachConstShimFunctor<FindConnectedForm>>(SetForEachConstShimFunctor<FindConnectedForm>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6c7925db

// @f4 0x1402253e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a291ff69 {
extern "C" {
    void* __fastcall TESForm_GetFormByNumericID(uint32_t formId);
    bool __fastcall PowerUtils_PowerGrid_CollectNodesExcludingEdge(void* a1, void* form, void* a3, uint64_t a4, void* a5, bool a6);
}

struct Context {
    uint64_t* f00;
    uint64_t* f08;
    void** f10;
    bool* out18;
    void* f20;
    void* f28;
    bool* f30;
};

struct Wrapper {
    Context* ctx;
};

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    IterEntry* next;
};

struct Iter {
    IterEntry* cur;
    IterEntry* end;

    __forceinline Iter(IterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    IterEntry* entries;

    // Iterates occupied scatter table form IDs and invokes the filter callback until a non-null result is produced.
    // src: PC_PDB_2019 0x1402253e0
    void ForEach(Wrapper* w);
};

void IterTable::ForEach(Wrapper* aFunctor) {
    Iter it(entries, capacity);
    IterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        Context* c = aFunctor->ctx;
        void* form = TESForm_GetFormByNumericID(it.cur->key);
        if (*c->f00 != *c->f08 || form != *c->f10) {
            *c->out18 = PowerUtils_PowerGrid_CollectNodesExcludingEdge(c->f20, form, c->f28, *c->f08, *c->f10, *c->f30);
        }
        cont = (*c->out18 == 0) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a291ff69

// @f4 0x1402254e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

namespace PowerUtils {
// A connection of a power grid.  src: PC_PDB_2019 (PowerUtils::GridConnection layout)
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};
}

// A BSScrapArray<PowerUtils::GridConnection>.
class Unknown_Array : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    void Add(const PowerUtils::GridConnection& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(PowerUtils::GridConnection));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<PowerUtils::GridConnection*>(data) + index) PowerUtils::GridConnection(arItem);
        }
    }
};

// One entry of a BSTSet<PowerUtils::GridConnection>; a free entry has no next pointer.
// src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    PowerUtils::GridConnection value;
    Unknown_Entry* pNext;
};

// Collects every connection of the set into the array.
struct Unknown_Collect {
    void operator()(const PowerUtils::GridConnection& arConnection) const { connections.Add(arConnection); }

    Unknown_Array& connections;
};

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachConstShimFunctor)
struct Unknown_Shim {
    void operator()(const Unknown_Entry& arEntry) const { func(arEntry.value); }

    const Unknown_Collect& func;
};

// A position in the set: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTSet<PowerUtils::GridConnection>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown_Set {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end() const
    {
        Unknown_Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(const Unknown_Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown_Entry* pTerminator;
    uint64_t unk18;
    Unknown_Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1402254e0
void Unknown_Set::BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(const Unknown_Shim& aFunctor) const
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4

// @f4 0x140225750  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_251a9a04 {
struct ArrayElement;
struct Visitor;

int Workshop_lambda_251a9a04_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

class TESFileArray;
struct BGSListForm
{
	void* m_unk00;
	TESFileArray* SourceFiles;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_251a9a04(Visitor* a_visitor);
};

// Offers every element to the visitor (Workshop_lambda_251a9a04_operator_call) in order, stopping at the first one it declines.
void BGSListForm::BGSListForm_ForEachInList_lambda_251a9a04(Visitor* arFunc)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!Workshop_lambda_251a9a04_operator_call(arFunc, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_251a9a04

// @f4 0x1402257b0  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_2d05d3c4 {
struct ArrayElement;
struct Visitor;

int Workshop_lambda_2d05d3c4_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

class TESFileArray;
struct BGSListForm
{
	void* m_unk00;
	TESFileArray* SourceFiles;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_2d05d3c4(Visitor* a_visitor);
};

// Offers every element to the visitor (Workshop_lambda_2d05d3c4_operator_call) in order, stopping at the first one it declines.
void BGSListForm::BGSListForm_ForEachInList_lambda_2d05d3c4(Visitor* arFunc)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!Workshop_lambda_2d05d3c4_operator_call(arFunc, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_2d05d3c4

// @f4 0x140225810  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_42820167 {
struct Item {
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Context {
    void* first;
    void** second;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(Context* ctx);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ItemArray items;
};

void Workshop_lambda_4835b2d0_operator_call(void* a, void* b, void* c, void* d, void* e);

void Holder::Run(Context* arFunc)
{
    for (Item* item : items) {
        void* target = *arFunc->second;
        if (item->type == 4) {
            Workshop_lambda_4835b2d0_operator_call(arFunc->first, target, item, target, 0);
        } else {
            Workshop_lambda_4835b2d0_operator_call(arFunc->first, target, 0, target, item);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_42820167

// @f4 0x1402258a0  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_73129c84 {
struct ArrayElement;
struct Visitor;

int Workshop_lambda_73129c84_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

class TESFileArray;
struct BGSListForm
{
	void* m_unk00;
	TESFileArray* SourceFiles;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void BGSListForm_ForEachInList_lambda_73129c84(Visitor* a_visitor);
};

// Offers every element to the visitor (Workshop_lambda_73129c84_operator_call) in order, stopping at the first one it declines.
void BGSListForm::BGSListForm_ForEachInList_lambda_73129c84(Visitor* arFunc)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!Workshop_lambda_73129c84_operator_call(arFunc, *it))
			break;
	}
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_73129c84

// @f4 0x140225900  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_eeac59fc {
struct Form
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct BGSMaterialType
{
    bool BGSMaterialType_IsDescendant(Form* form);
};

struct Closure
{
    bool* result;                   // 0x00
    BGSMaterialType** target;      // 0x08
};

struct BGSListForm
{
    char pad00[0x20];
    Form** ArrayOfForms_pBuffer;          // 0x20
    uint32_t ArrayOfForms_iAllocSize;              // 0x28
    uint32_t pad2c;
    uint32_t ArrayOfForms_iSize;                  // 0x30

    Form** begin() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer; }
    Form** end() { return ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize; }

    void BGSListForm_ForEachInList_lambda_eeac59fc(Closure* c);
};

void BGSListForm::BGSListForm_ForEachInList_lambda_eeac59fc(Closure* arFunc)
{
    Form** it = begin();
    Form** last = end();
    for (; it != last; ++it)
    {
        Form* form = *it;
        Form* typed = form && form->type == 0x66 ? form : 0;
        *arFunc->result = (*arFunc->target)->BGSMaterialType_IsDescendant(typed);
        if (*arFunc->result != 0)
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_eeac59fc

// @f4 0x140225990  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_77471199 {
extern "C" void BGSInventoryList_ForEach_lambda_77471199(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_36a0db9a(void* self, void* param);

class BGSInventoryList;

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_77471199(TESObjectREFR* self, void* arFunctor, uint8_t abSkipIfOriginalContainer)
{
    void* p = self->pInventoryList;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_77471199(p, arFunctor);
        return;
    }
    if (abSkipIfOriginalContainer != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = arFunctor;
        TESContainer_ForEachContainerObject_lambda_36a0db9a(obj, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_77471199

// @f4 0x140225b60  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1066354e {
struct FormVisitor;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ReadAccess
{
    BSReadWriteLock* lock;

    explicit ReadAccess(BSReadWriteLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    BSExtraData* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    BSReadWriteLock lock;
};

ExtraFormList* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
int Workshop_lambda_1066354e_operator_call(FormVisitor* visitor, const uint32_t* value);

void ExtraDataList_ForEachLinkedRefChild_lambda_1066354e(ExtraDataOwner* owner, FormVisitor* arFunc, Form* apKeyword)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = BaseExtraList_GetExtraData(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == apKeyword)
            {
                const uint32_t value = entry->value;
                if (Workshop_lambda_1066354e_operator_call(arFunc, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_1066354e

// @f4 0x140225c30  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f {
struct FormVisitor;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ReadAccess
{
    BSReadWriteLock* lock;

    explicit ReadAccess(BSReadWriteLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct FormEntry
{
    Form* form;
    uint32_t value;
    uint32_t flags;
};

struct ExtraFormList
{
    void* operations;
    void* next;
    uint8_t type;
    uint32_t flags;
    uint32_t capacityFlags;
    uint32_t allocatorState;
    union
    {
        FormEntry inlineEntry;
        FormEntry* heapEntries;
    };
    uint32_t count;

    FormEntry* Storage()
    {
        return capacityFlags & 0x80000000u ? &inlineEntry : heapEntries;
    }

    FormEntry* Begin()
    {
        FormEntry* entry;
        if (!count)
            entry = 0;
        else
            entry = Storage();
        return entry;
    }

    FormEntry* GetIterator(uint32_t index)
    {
        FormEntry* iterator = 0;
        if (count)
            iterator = Storage() + index;
        return iterator;
    }
};

struct ExtraDataList
{
    void* first;
    BSExtraData* lastLink;
    const uint8_t* presence;
};

struct ExtraDataOwner
{
    void* operations;
    ExtraDataList extra;
    BSReadWriteLock lock;
};

ExtraFormList* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
int Workshop_lambda_19e96a0f_operator_call(FormVisitor* visitor, const uint32_t* value);

void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(ExtraDataOwner* owner, FormVisitor* arFunc, Form* apKeyword)
{
    ReadAccess access(owner->lock);
    ExtraFormList* list = BaseExtraList_GetExtraData(&owner->extra, 0x51);
    access.Release();

    if (list)
    {
        FormEntry* entry = list->Begin();
        FormEntry* end = list->GetIterator(list->count);
        for (; entry != end; ++entry)
        {
            if (entry->form == apKeyword)
            {
                const uint32_t value = entry->value;
                if (Workshop_lambda_19e96a0f_operator_call(arFunc, &value) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f

// @f4 0x1402261e0  shared/extradata/ExtraDataList.h:1210
namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca {
struct VisitContext;

struct LinkedReference
{
    BGSKeyword* keyword;
    ReferenceHandle handle;
};

struct LinkedReferenceStorage
{
    uint32_t capacityAndFlags;
    union
    {
        LinkedReference* heap;
        LinkedReference inlineReference;
    };

    const LinkedReference* Data() const
    {
        return capacityAndFlags & 0x80000000u ? &inlineReference : heap;
    }
};

struct ExtraLinkedReferences
{
    const void* vtable;
    void* next;
    uint8_t recordFlags;
    uint8_t listFlags;
    uint8_t type;
    uint32_t extraFlags;
    LinkedReferenceStorage storage;
    uint32_t count;

    const LinkedReference* Begin() const
    {
        if (!count)
            return nullptr;
        return storage.Data();
    }

    const LinkedReference* End() const
    {
        if (!count)
            return nullptr;
        return storage.Data() + count;
    }
};



struct ExtraDataList
{
    const void* vtable;
    BaseExtraList records;
    BSReadWriteLock lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
ExtraLinkedReferences* BaseExtraList_GetExtraData(BaseExtraList* list, uint8_t type);
int Workshop_lambda_7ea01dca_operator_call(const VisitContext* context, const ReferenceHandle* handle);

struct ReadLockScope
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(ExtraDataList* extraList, const VisitContext* arFunc, BGSKeyword* apKeyword)
{
    ReadLockScope scope;
    scope.Enter(&extraList->lock);
    const ExtraLinkedReferences* linked = BaseExtraList_GetExtraData(&extraList->records, 0x51);
    scope.Leave();

    if (linked)
    {
        const LinkedReference* entry = linked->Begin();
        const LinkedReference* end = linked->End();
        for (; entry != end; ++entry)
        {
            if (entry->keyword == apKeyword)
            {
                ReferenceHandle handle = entry->handle;
                if (Workshop_lambda_7ea01dca_operator_call(arFunc, &handle) != 1)
                    break;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca

// @f4 0x140226970  shared/extradata/ExtraDataList.h:1227
namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735 {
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

struct Entry
{
    void* key;
    uint32_t value;
    uint32_t pad;
};

struct Found
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    Entry* dataSlot;      // 0x20 (inline storage start, or the data pointer)
    char pad28[0x30 - 0x28];
    uint32_t count;                 // 0x30

    Entry* Data() { return (flags & 0x80000000) ? (Entry*)&dataSlot : dataSlot; }
    Entry* begin() { return count == 0 ? 0 : Data(); }
    Entry* end() { return count == 0 ? 0 : Data() + count; }
};

Found* BaseExtraList_GetExtraData(void* chain, uint8_t type) throw();
int Workshop_lambda_6a510735_operator_call(void* visitor, void* key, uint32_t* value) throw();

class ExtraDataList
{
public:
    char pad00[8];
    char chain[0x18];                        // 0x08
    BSReadWriteLock ExtraRWLock;          // 0x20

    void ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(void* visitor);
};

void ExtraDataList::ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735(void* arFunc)
{
    Found* found;
    {
        BSAutoWriteLock guard(&ExtraRWLock);
        found = BaseExtraList_GetExtraData(chain, 0x51);
    }
    if (found)
    {
        Entry* it = found->begin();
        Entry* last = found->end();
        for (; it != last; ++it)
        {
            uint32_t value = it->value;
            if (Workshop_lambda_6a510735_operator_call(arFunc, it->key, &value) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRefChildPair_lambda_6a510735

// @f4 0x140226a40  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0d86108d {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_0d86108d(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_0d86108d(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_0d86108d(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_0d86108d

// @f4 0x140226ad0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_e6d372fb {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_lambda_e6d372fb(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_lambda_e6d372fb(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_lambda_e6d372fb(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_lambda_e6d372fb

// @f4 0x140226b60  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_1b331e43 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}
using BSContainer::ForEachResult;

class TESWorldSpace;

class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

template <class T>
struct BSTSmartPointer { T* pPtr; };
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class TESObjectLAND;
class NavMeshArray;
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

class INTERIOR_DATA;
class TESObjectCELL : public TESForm, public TESFullName {
public:
    TESWorldSpace* GetWorldSpace() const
    {
        return (sCellFlags & 1) ? 0 : pWorldSpace;
    }

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }
struct PositionPlayerEvent;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    TESObjectCELL* GetSkyCell() const;
    template <class Func>
    ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
};
extern TES* tes_2;

// Capture names are inferred from the world-space comparison and reference traversal.
struct lambda_3f2169ccefc70eb09a2669d4a0b9edc6;
ForEachResult TESObjectCELL_ForEachReference_lambda_3f2169cc(TESObjectCELL*, const lambda_3f2169ccefc70eb09a2669d4a0b9edc6&);
struct lambda_1b331e4343800d0e4e1fa335c350a4a7 {
    TESObjectCELL* const& rpCell;
    const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& rVisitReferences;

    ForEachResult operator()(TESObjectCELL* pCell) const
    {
        if (pCell->GetWorldSpace() == rpCell->GetWorldSpace())
            TESObjectCELL_ForEachReference_lambda_3f2169cc(pCell, rVisitReferences);
        return BSContainer::Continue;
    }
};

ForEachResult GridCellArray_ForEachAttachedCell_lambda_1b331e43(GridCellArray*, const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// Out-of-line copy of lambda_1b331e4343800d0e4e1fa335c350a4a7::operator().
ForEachResult Workshop_lambda_1b331e43_operator_call(const lambda_1b331e4343800d0e4e1fa335c350a4a7&, TESObjectCELL*);

// src: PC_PDB_2019 0x140226b60
template <>
ForEachResult TES::ForEachLoadedCell<lambda_1b331e4343800d0e4e1fa335c350a4a7>(const lambda_1b331e4343800d0e4e1fa335c350a4a7& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* pCell = tes_2->pInteriorCell;
    if (pCell) {
        result = arFunc(pCell);
    } else {
        result = GridCellArray_ForEachAttachedCell_lambda_1b331e43(pGridCellA, arFunc, apStartCell);
        if (result == BSContainer::Continue) {
            TESObjectCELL* pSkyCell = GetSkyCell();
            if (pSkyCell && pSkyCell->cCellState == 8)
                result = Workshop_lambda_1b331e43_operator_call(arFunc, pSkyCell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_1b331e43

// @f4 0x140226c20  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_d67039b4 {
struct GridDistantArray;
struct NiDirectionalLight;
class LambdaD67039b4 { public: void* pArg; };
typedef LambdaD67039b4 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell(LoadedRefFunc const& arFunc);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    void ForEachReference(void* apArg);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell, LoadedRefFunc const& arFunc)
{
    apCell->ForEachReference(arFunc.pArg);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140226c20
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_2->pInteriorCell) {
        result = VisitCell(interior, arFunc);
    } else {
        ForEachResult r = pGridCellA->ForEachAttachedCell(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                VisitCell(sky, arFunc);
                result = r;
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_d67039b4

// @f4 0x140226cb0  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_0d86108d {
struct GridDistantArray;
struct NiDirectionalLight;
class Lambda0d86108d;
typedef Lambda0d86108d LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_0d86108d(const Lambda0d86108d& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140226cb0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_0d86108d(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_0d86108d(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_0d86108d(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_0d86108d

// @f4 0x140226d40  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_lambda_e6d372fb {
struct GridDistantArray;
struct NiDirectionalLight;
class lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
class lambda_e6d372fb0353050c23c27b164e4f5965 : public lambda_3f2169ccefc70eb09a2669d4a0b9edc6 {};
typedef lambda_e6d372fb0353050c23c27b164e4f5965 LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_lambda_e6d372fb(const lambda_3f2169ccefc70eb09a2669d4a0b9edc6& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140226d40
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_ForEachReferenceFunc_lambda_e6d372fb(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_lambda_e6d372fb(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_lambda_e6d372fb(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_lambda_e6d372fb

// @f4 0x140226dd0  shared/extradata/BGSObjectInstanceExtra.h:162
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_1e44b046(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(owner, &saved);
}

// @f4 0x140226df0  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f {
extern "C" void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
extern "C" void* BGSConstructibleObject_FindRecipe(void* object);
extern "C" void Workshop_lambda_b620b0be_operator_call(void* target, void* object);

struct SubBlock {
    void* base;
    uint32_t offset;
};

struct BGSObjectInstanceExtra {
    uint64_t reserved0;
    uint64_t pNext;
    uint64_t reserved10;
    SubBlock* pValues;
};

// Walks a packed table of records, resolves each id and notifies a listener.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f(BGSObjectInstanceExtra* owner, void** arFunctor)
{
    SubBlock* sub = owner->pValues;
    if (!sub)
        return;

    void* base = sub->base;
    uint32_t index = 0;
    uint32_t sum;
    uint32_t passes;
    uint32_t count;
    uint8_t* items;

    if (!base)
        goto empty;
    uint8_t* cursor = (uint8_t*)base + sub->offset;
    if (!cursor)
        goto empty;

    sum = index;
    passes = index;
parse_loop:
    {
        uint8_t tag = cursor[3];
        if (tag == 0)
            goto parse_zero;
        if (tag == 0xff)
            goto empty;
        uint32_t word = *(uint32_t*)cursor;
        ++passes;
        cursor += 4;
        sum += word & 0xffffff;
        if (passes < 1)
            goto parse_loop;
    }

empty:
    items = (uint8_t*)index;
    count = index;

loop_check:
    {
        uint8_t* entry = items;
        for (; index < count; ++index, entry += 8) {
            uint32_t value = *(uint32_t*)entry;
            void* resolved = BGSObjectInstanceExtra_GetModFromID(value);
            if (!resolved)
                goto next_item;
            void** node = (void**)*arFunctor;
            if (entry[6] != 0)
                goto next_item;
            if (*(uint8_t*)node[0] != 0) {
                uint8_t bit = (uint8_t)(*(uint32_t*)((uint8_t*)resolved + 0x10) >> 7);
                if ((bit & 1) != 0)
                    goto next_item;
            }
            void* sink = node[1];
            void* next = BGSConstructibleObject_FindRecipe(resolved);
            if (!next)
                goto next_item;
            uint8_t bit2 = (uint8_t)(*(uint32_t*)((uint8_t*)next + 0x10) >> 5);
            if ((bit2 & 1) != 0)
                goto next_item;
            Workshop_lambda_b620b0be_operator_call(*(void**)sink, next);
        next_item:
            ;
        }
    }
    return;

parse_zero:
    {
        uint32_t packed = *(uint32_t*)cursor;
        uint32_t shifted = packed >> 3;
        items = (uint8_t*)((uintptr_t)sum + (uintptr_t)base);
        count = shifted & 0x1fffff;
        goto loop_check;
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_b40b585f

// @f4 0x140226f00  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a {
// addr: 0x140226f00
// src: reasoned from PC_PDB_2019 0x140226f00
// BGSTypedFormValuePair::ForEachPair with a forwarding closure


template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}


struct Pair
{
    TESForm* form;
    uint32_t value;
};

struct Pairs
{
    Pair* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Captures
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
    uint32_t* count;
};

struct Func
{
    Captures* captures;
};

void BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a(Func& arFunc, const Pairs* apPairs)
{
    if (apPairs)
    {
        Pair* it = apPairs->size == 0 ? 0 : apPairs->data;
        Pair* last = apPairs->size == 0 ? 0 : apPairs->data + apPairs->size;
        for (; it != last; ++it)
        {
            TESForm* form = it->form;
            uint32_t value = it->value;
            if (reinterpret_cast<Form*>(form)->formType == 8)
            {
                uint32_t count = *arFunc.captures->count;
                Workshop::AggregateItemAndCount(*arFunc.captures->items, form, count > value ? count : value);
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4f1c626a

// @f4 0x140226fc0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09 {
// Offers each pair of the given list to this object in order, until one is refused.


class Object;

struct Pair
{
    Object* object;
    uint32_t value;
};

// A BSTArray of pairs; a private stand-in until include/ has the BSTArray template.
struct PairArray
{
    bool empty() const { return items.size == 0; }
    Pair* begin() const { return empty() ? 0 : static_cast<Pair*>(allocator.data); }
    Pair* end() const { return empty() ? 0 : static_cast<Pair*>(allocator.data) + items.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

class Receiver
{
public:
    uint32_t Workshop_lambda_6ce5cb09_operator_call(Object* object, uint32_t value);  // takes one pair; 0 refuses it
    void BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09(const PairArray* pairs);
};

void Receiver::BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09(const PairArray* apPairs)
{
    if (apPairs)
    {
        for (const Pair& pair : *apPairs)
        {
            if (!Workshop_lambda_6ce5cb09_operator_call(pair.object, pair.value))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_6ce5cb09

// @f4 0x140227030  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8 {
struct TESForm;

struct ItemCount {
    TESForm* item;
    uint32_t count;
};

struct ItemCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemCount* begin() const
    {
        ItemCount* first = 0;
        if (size)
            first = static_cast<ItemCount*>(data);
        return first;
    }
    ItemCount* end() const
    {
        ItemCount* last = 0;
        if (size)
            last = static_cast<ItemCount*>(data) + size;
        return last;
    }
};

struct ItemAdder {
    void* unk00;

    int Workshop_lambda_0c7c8bb8_operator_call(TESForm* item, uint32_t count);
    void BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8(const ItemCountArray* items);
};

// Passes every item/count pair of the list on, stopping at the first one that fails.
void ItemAdder::BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8(const ItemCountArray* apPairs)
{
    if (apPairs) {
        for (const ItemCount& entry : *apPairs) {
            if (!Workshop_lambda_0c7c8bb8_operator_call(entry.item, entry.count))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_0c7c8bb8

// @f4 0x1402270a0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b {
struct Target;
struct Entry {
    void* key;
    int32_t value;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

struct Source {
    EntryArray entries;
};

uint32_t Workshop_lambda_c8d4f21b_operator_call(Target* target, void* key, int32_t value);

// Passes each entry of the source to the target until one is refused.
void BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b(Target* arFunc, Source* apPairs)
{
    if (apPairs) {
        for (Entry& entry : apPairs->entries) {
            if (!Workshop_lambda_c8d4f21b_operator_call(arFunc, entry.key, entry.value))
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_c8d4f21b

// @f4 0x140227110  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6 {
class TESForm;

template <class T> class BSScrapArray;
template <class T1, class T2>
struct BSTTuple
{
    T1 first;    // 0x00
    T2 second;   // 0x08
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int>>& arArray, T* pItem, unsigned int uiCount);
}

typedef BSTTuple<TESForm*, unsigned int> SharedValPair;

struct PairArray
{
    void* data;              // 0x00
    unsigned int capacity;   // 0x08
    char m_pad00c[4];
    unsigned int size;       // 0x10
};

struct Lambda
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int>>* m_pArray;   // 0x00
};

struct PairRange
{
    SharedValPair* m_pBegin;   // 0x00
    SharedValPair* m_pEnd;     // 0x08
};

inline PairRange GetPairRange(PairArray const* apPairs)
{
    PairRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apPairs->size != 0)
    {
        kRange.m_pBegin = (SharedValPair*)apPairs->data;
        kRange.m_pEnd = kRange.m_pBegin + apPairs->size;
    }
    return kRange;
}

// src: PC_PDB_2019 0x140227110
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6(Lambda const& arFunc, PairArray const* apPairs)
{
    if (apPairs == NULL)
        return;

    const PairRange kRange = GetPairRange(apPairs);
    for (SharedValPair* pPair = kRange.m_pBegin; pPair != kRange.m_pEnd; ++pPair)
        Workshop::AggregateItemAndCount<TESForm>(*arFunc.m_pArray, pPair->first, pPair->second);
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_ecc49ca6

// @f4 0x140227180  shared/misc/Workshop.h:383
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7 {
struct ArrayElement;
struct Visitor;

int Workshop_lambda_189f0dc7_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ExtraData
{
	void* m_unk00;
	void* pNext;
	void* m_unk10;
	void* pCurrentPowerGrid;
	PointerArray m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7(Visitor* a_visitor);
};

// Offers every element to the visitor (Workshop_lambda_189f0dc7_operator_call) in order, stopping at the first one it declines.
void ExtraData::Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7(Visitor* arVisitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!Workshop_lambda_189f0dc7_operator_call(arVisitor, *it))
			break;
	}
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_189f0dc7

// @f4 0x1402271e0  shared/misc/Workshop.h:383
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796 {
struct PowerGrid;
struct GridExporter;
int Workshop_lambda_94b78796_operator_call(GridExporter* exporter, PowerGrid* grid);

struct ExtraData
{
    uint8_t collectionState[0x20];
    PowerGrid** entries;
    uint64_t capacity;
    uint32_t count;

    PowerGrid** Iterator(uint32_t index) const
    {
        PowerGrid** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    void Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796(GridExporter* exporter) const;
};

void ExtraData::Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796(GridExporter* arVisitor) const
{
    PowerGrid** current = Iterator(0);
    PowerGrid** end = Iterator(count);
    for (; current != end; ++current)
    {
        if (!Workshop_lambda_94b78796_operator_call(arVisitor, *current))
            break;
    }
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_94b78796

// @f4 0x140227240  shared/misc/Workshop.h:383
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43 {
struct ArrayElement;
struct Visitor;

int Workshop_lambda_9dd53f43_operator_call(Visitor* a_visitor, ArrayElement* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement** begin() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data); }
	ArrayElement** end() { if (!m_size) return 0; return static_cast<ArrayElement**>(m_block.data) + m_size; }
};

struct ExtraData
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray m_elements;   // 20

	void Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43(Visitor* a_visitor);
};

// Offers every element to the visitor (Workshop_lambda_9dd53f43_operator_call) in order, stopping at the first one it declines.
void ExtraData::Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43(Visitor* arVisitor)
{
	ArrayElement** it = m_elements.begin();
	ArrayElement** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!Workshop_lambda_9dd53f43_operator_call(arVisitor, *it))
			break;
	}
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_9dd53f43

// @f4 0x140227300  shared/misc/Workshop.h:383
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38 {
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

};




// src: PC_PDB_2019 (BSTBTreePolicy)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

// A set of values in a scrap-heap B-tree.  src: PC_PDB_2019 (BSTScrapSet)
template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    bool Insert(const T& arValue) { return kTree.SetAtImpl(arValue, arValue); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

// src: PC_PDB_2019 (PowerUtils::PowerGrid: the form IDs of its references at 0x50)
namespace PowerUtils
{
    class PowerGrid
    {
    public:
        char cData[0x50];
        BSTArray<unsigned int> kRefIDs;
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData, 88 bytes)
    class ExtraData
    {
    public:
        template <class F>
        void ForEachPowerGrid(const F&& arVisitor);

        char cBSExtraData[0x18];
        PowerUtils::PowerGrid* pCurrentPowerGrid;
        BSTArray<PowerUtils::PowerGrid*> PowerGridA;
    };
}

// The lambda in Workshop.cpp that gathers the references of a power grid.
class lambda_de8d0b3865768fee91b4c3947348a755
{
public:
    void operator()(const PowerUtils::PowerGrid& arGrid) const
    {
        BSTScrapSet<TESObjectREFR*>& rkSet = rkRefs;
        for (BSTArray<unsigned int>::const_iterator it = arGrid.kRefIDs.begin(), itEnd = arGrid.kRefIDs.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(*it));
            if (pRef)
                rkSet.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*>& rkRefs;
};

// Calls the visitor for each power grid of the workshop.
// src: PC_PDB_2019 0x140227300
template <class F>
void Workshop::ExtraData::ForEachPowerGrid(const F&& arVisitor)
{
    for (BSTArray<PowerUtils::PowerGrid*>::const_iterator it = PowerGridA.begin(), itEnd = PowerGridA.end(); it != itEnd; ++it)
    {
        if (*it)
            arVisitor(**it);
    }
}

template void Workshop::ExtraData::ForEachPowerGrid<lambda_de8d0b3865768fee91b4c3947348a755>(const lambda_de8d0b3865768fee91b4c3947348a755&& arVisitor);
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_de8d0b38

// @f4 0x1402273d0  shared/misc/Workshop.h:383
namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a {
class Visitor;

extern "C" void PowerUtils_PowerGrid_GatherAndCachePowered(void* element, Visitor* visitor);

class ExtraData
{
public:
    void Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a(Visitor* const& visitor);

    uint8_t unknown000[0x20];
    void** items;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ExtraData::Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a(Visitor* const& arVisitor)
{
    void** current = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* item = *current;
        if (item)
            PowerUtils_PowerGrid_GatherAndCachePowered(item, arVisitor);
    }
}
}   // namespace ns_Workshop_ExtraData_ForEachPowerGrid_lambda_fe03292a

// @f4 0x140227430  shared/extradata/ExtraDataList.h:1251
namespace ns_ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc {
// addr: 0x140227430
// src: public symbol name, PC_PDB_2019 0x140227430
// ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>(arFunc)

class TESForm;
struct Handle;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);
extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* self, uint8_t type) throw();
extern TESForm* TESForm_GetFormByNumericID(uint32_t formId);

struct Handle {
    Handle() : m_value(BSUntypedPointerHandle_21_5_hNull) {}
    Handle(const Handle& o) : m_value(o.m_value) {}
    uint32_t m_value;
};

struct RefHandle : Handle {
};

class TESForm {
public:
    RefHandle TESObjectREFR_GetHandle();
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};


struct PowerLink {
    uint32_t formId;
    uint32_t linkType;
};

class ExtraPowerLinks {
public:
    uint8_t pad00[0x18];
    PowerLink* data;
    uint8_t pad20[0x8];
    uint32_t size;

    PowerLink* range(PowerLink*& e)
    {
        uint32_t n = size;
        PowerLink* b = 0;
        if (n) b = data;
        e = 0;
        if (n) e = data + n;
        return b;
    }
};

struct FindOtherEndpointFunc {
    uint32_t hRef;
    uint32_t hFoundRef;
    uint32_t FoundLinkType;

    bool operator()(Handle h, uint32_t linkType)
    {
        if (h.m_value != hRef) {
            hFoundRef = h.m_value;
            FoundLinkType = linkType;
        }
        return hFoundRef == BSUntypedPointerHandle_21_5_hNull;
    }
};

class ExtraDataList {
public:
    void ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc(FindOtherEndpointFunc& arFunc);

    uint64_t refCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

void ExtraDataList::ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc(FindOtherEndpointFunc& arFunc)
{
    ExtraPowerLinks* links;
    {
        BSAutoReadLock guard(&ExtraRWLock);
        links = (ExtraPowerLinks*)BaseExtraList_GetExtraData(&ExtraData, 0xd0);
    }
    if (links) {
        PowerLink* e;
        PowerLink* it = links->range(e);
        for (; it != e; ++it) {
            TESForm* form = TESForm_GetFormByNumericID(it->formId);
            if (!arFunc(form ? form->TESObjectREFR_GetHandle() : Handle(), it->linkType))
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_SplineUtils_FindOtherEndpointFunc

// @f4 0x140227500  shared/extradata/ExtraDataList.h:1251
namespace ns_ExtraDataList_ForEachPowerLink {
// A mod entry of the owner's mod list: the mod's form id and its count.
struct ModEntry {
    int formId;
    int count;
};

// The dynamic array of mod entries.  src: RTTI (class key of the array types)
struct ModEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    ModEntry* begin();
    ModEntry* end();
};
inline ModEntry* ModEntryArray::begin() { if (!size) return 0; return static_cast<ModEntry*>(data); }
inline ModEntry* ModEntryArray::end() { if (!size) return 0; return static_cast<ModEntry*>(data) + size; }

// The per-type mod list held by the owner object.
struct ModEntryList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ModEntryArray entries;  // 0x18
};

// The map from type code to mod list on the owner.

// The object that owns the type map and its lock.
struct ExtraDataList {
    uint64_t unk00;
    BaseExtraList ExtraData;      // 0x08
    BSSpinLock lock;  // 0x20
    void ForEachPowerLink(void* out);
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the owner's lock for the lookup and releases it afterwards.
struct SpinLockHolder {
    explicit SpinLockHolder(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    void Unlock() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSSpinLock* lock;
};

extern int BSUntypedPointerHandle_21_5_hNull;

void* BaseExtraList_GetExtraData(BaseExtraList* map, uint8_t type);
void* TESForm_GetFormByNumericID(int formId);
int* TESObjectREFR_GetHandle(void* form, int* out);
int SplineUtils_GatherDirectlyConnectedSplines_operator_call(void* out, int* value, int count);

// Adds the form id of every entry in the owner's mod list to the output.
void ExtraDataList::ForEachPowerLink(void* arFunc)
{
    ModEntryList* list;
    {
        SpinLockHolder holder(&lock);
        list = (ModEntryList*)BaseExtraList_GetExtraData(&ExtraData, 0xd0);
        holder.Unlock();
    }
    if (!list)
        return;
    ModEntry* first = list->entries.begin();
    ModEntry* last = list->entries.end();
    for (ModEntry* it = first; it != last; ++it) {
        void* form = TESForm_GetFormByNumericID(it->formId);
        int tmp;
        int a;
        int b;
        int* p = form ? &(a = *TESObjectREFR_GetHandle(form, &tmp)) : &(b = BSUntypedPointerHandle_21_5_hNull);
        int value = *p;
        if (SplineUtils_GatherDirectlyConnectedSplines_operator_call(arFunc, &value, it->count) != 1)
            break;
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink

// @f4 0x1402275d0  shared/extradata/ExtraDataList.h:1251
namespace ns_ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc {
struct ObjectReference;
struct ChangeVisitor;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ReadAccess
{
    BSReadWriteLock* lock;

    explicit ReadAccess(BSReadWriteLock& source) : lock(&source) { BSReadWriteLock_LockForRead(lock); }
    void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

struct ChangeEntry
{
    uint32_t formId;
    uint32_t changeFlags;
};

struct ChangeIterator
{
    ChangeEntry* entry;

    explicit ChangeIterator(ChangeEntry* position) : entry(position) {}
    bool operator!=(const ChangeIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    ChangeEntry* operator->() const { return entry; }
};

struct ChangeList
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    ChangeEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ChangeIterator GetIterator(uint32_t index) const
    {
        ChangeIterator iterator(0);
        if (count)
            iterator.entry = entries + index;
        return iterator;
    }

    ChangeIterator Begin() const { return GetIterator(0); }
    ChangeIterator End() const { return GetIterator(count); }
};

struct ExtraDataList
{
    void* vtable;
    struct ExtraList
    {
        void* firstEntry;
        void* presenceBits;
        uint64_t mutationState;
    } extra;
    BSReadWriteLock ExtraRWLock;
    void ForEachPowerLink(ChangeVisitor* visitor);
};

extern const ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

ChangeList* BaseExtraList_GetExtraData(ExtraDataList::ExtraList* extra, uint8_t type);
ObjectReference* TESForm_GetFormByNumericID(uint32_t formId);
ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* object, ReferenceHandle* handle);
int Workshop_UpdateAllSplinesFunc_operator_call(ChangeVisitor* visitor, ReferenceHandle* handle, uint32_t flags);

void ExtraDataList::ForEachPowerLink(ChangeVisitor* arFunc)
{
    ReadAccess access(ExtraRWLock);
    ChangeList* list = BaseExtraList_GetExtraData(&extra, 0xd0);
    access.Release();

    if (list)
    {
        ChangeIterator entry = list->Begin();
        ChangeIterator end = list->End();
        for (; entry != end; ++entry)
        {
            ReferenceHandle temporary;
            ObjectReference* object = TESForm_GetFormByNumericID(entry->formId);
            const ReferenceHandle& resolved = object
                ? *TESObjectREFR_GetHandle(object, &temporary)
                : ReferenceHandle(BSUntypedPointerHandle_21_5_hNull);
            ReferenceHandle handle = resolved;
            if (Workshop_UpdateAllSplinesFunc_operator_call(arFunc, &handle, entry->changeFlags) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc

// @f4 0x140227990  shared/extradata/ExtraDataList.h:1266
namespace ns_ExtraDataList_ForEachPowerLink_lambda_8ba356db {

struct ExtraDataList
{
    void* first;
    BSExtraData* presence;
    void* allocator;
};

struct ReferenceInventory
{
    void* methods;
    ExtraDataList extraData;
    BSReadWriteLock lock;
};

struct InventoryItem
{
    uint32_t formId;
    uint32_t count;
};

struct InventoryExtra
{
    uint8_t extraHeader[0x18];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    InventoryItem* Iterator(uint32_t index) const
    {
        InventoryItem* iterator = 0;
        if (count)
            iterator = items + index;
        return iterator;
    }
};

struct InventoryVisitor;
struct FormHandle
{
    uint32_t value;

    FormHandle() {}
    explicit FormHandle(uint32_t id) : value(id) {}
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
InventoryExtra* BaseExtraList_GetExtraData(ExtraDataList* list, uint8_t type);
Form* TESForm_GetFormByNumericID(uint32_t formId);
const FormHandle* TESObjectREFR_GetHandle(Form* form, FormHandle* output);
uint32_t Workshop_lambda_8ba356db_operator_call(InventoryVisitor* visitor, const FormHandle* form, uint32_t count);

struct ReadGuard
{
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

void ExtraDataList_ForEachPowerLink_lambda_8ba356db(ReferenceInventory* inventory, InventoryVisitor* arFunc)
{
    ReadGuard guard;
    guard.Enter(&inventory->lock);
    InventoryExtra* extra = BaseExtraList_GetExtraData(&inventory->extraData, 0xd0);
    guard.Leave();

    if (extra)
    {
        InventoryItem* item = extra->Iterator(0);
        InventoryItem* end = extra->Iterator(extra->count);
        for (; item != end; ++item)
        {
            Form* form = TESForm_GetFormByNumericID(item->formId);
            FormHandle resolved;
            const FormHandle& handle = form ? FormHandle(*TESObjectREFR_GetHandle(form, &resolved)) : FormHandle(BSUntypedPointerHandle_21_5_hNull);
            FormHandle argument(handle);
            if (Workshop_lambda_8ba356db_operator_call(arFunc, &argument, item->count) != 1)
                break;
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachPowerLink_lambda_8ba356db

// @f4 0x140227b40  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_0d86108d {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item;

int Workshop_lambda_0d86108d_operator_call(Visitor* visitor, Item* item) throw();

struct TESObjectCELL
{
    int TESObjectCELL_ForEachReference_lambda_0d86108d(Visitor* visitor) throw();

    char pad00[0x70];
    Item** ReferencesA_pBuffer;     // 0x70
    char pad78[0x80 - 0x78];
    int ReferencesA_iSize;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

int TESObjectCELL::TESObjectCELL_ForEachReference_lambda_0d86108d(Visitor* aFunc) throw()
{
    BSAutoLock guard(&lock);
    int result = 1;
    for (int i = ReferencesA_iSize - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item* item = ReferencesA_pBuffer[i];
        result = Workshop_lambda_0d86108d_operator_call(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_0d86108d

// @f4 0x140227be0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_lambda_1ffa9604 {
// The object holding the element list and the lock at +0xc0.  src: reasoned name
struct Object
{
    uint8_t pad000[0x70];
    void**  items;     // +0x70
    uint8_t pad078[8];
    int32_t count;     // +0x80
    uint8_t pad084[0x3c];
    BSSpinLock lock;   // +0xc0
};

// The filtered part of an element, at +0x50.  src: reasoned name
struct TESObjectREFR
{
    virtual void slot0();
    virtual bool GetFormComponentType(void* owner, bool flag) throw();
};

// One element of the list.  src: reasoned name
struct Element
{
    uint8_t       pad000[0x50];
    TESObjectREFR filter;   // +0x50
};

// The argument carrying the target container.  src: reasoned name
struct Argument
{
    void* container;   // +0x00
};

// The global owner the filter is called with.  src: reasoned name
extern "C" void* Workshop_WorkshopKeyword_pForm;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused) throw();
extern "C" void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* container) throw();

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock) throw()
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock) throw() : m_pLock(lock) { BSSpinLock_Lock(lock, 0); }
    ~ScopedLock() throw()
    {
        if (m_pLock != NULL)
            Unlock(m_pLock);
    }
    BSSpinLock* m_pLock;
};

// Collects the elements whose filter accepts the global owner.  src: reasoned name
int32_t TESObjectCELL_ForEachReference_lambda_1ffa9604(Object* self, Argument* aFunc) throw()
{
    ScopedLock guard(&self->lock);

    for (int32_t i = self->count - 1; i >= 0; --i)
    {
        Element* element = (Element*)self->items[i];

        if (Workshop_WorkshopKeyword_pForm != NULL)
        {
            if (element->filter.GetFormComponentType(Workshop_WorkshopKeyword_pForm, false))
            {
                void** slot = (void**)BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(aFunc->container);
                if (slot != NULL)
                    *slot = element;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_1ffa9604

// @f4 0x140227f40  shared/tesforms/objects/BGSConstructibleObject.h:103
namespace ns_BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6 {

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return first;
    }

    T* end()
    {
        T* last = nullptr;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return last;
    }
};

namespace Workshop
{
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t> >& items, T* item, uint32_t count);
}

typedef BSTTuple<TESForm*, uint32_t> ComponentEntry;

class BGSConstructibleObject
{
public:
    char base[0x50];
    BSTArray<ComponentEntry, BSTArrayHeapAllocator>* requiredItems;
};

struct ComponentGatherer
{
    BSScrapArray<ComponentEntry>* items;
};

void BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6(BGSConstructibleObject* object, ComponentGatherer& arFunc)
{
    if (object->requiredItems) {
        for (ComponentEntry& entry : *object->requiredItems) {
            Workshop::AggregateItemAndCount(*arFunc.items, entry.first, entry.second);
        }
    }
}
}   // namespace ns_BGSConstructibleObject_ForEachRequiredItem_lambda_ecc49ca6

// @f4 0x140227fb0  bscore/BSTArray.h:740
// BSTArray_ForEachReverse_uint: removes the referenced objects listed by the caller's slot array.
// src: reasoned name from the executable's control flow (slot list + refcounted entry table).

// A reference-counted object. The low half of refAndFlags is the count and the high half is a flag word.
struct F4RefObject {
    void* vtable;
    long refAndFlags;
};

// One 0x80-byte entry of the object table.
struct F4Entry {
    char reserved[0x50];
    F4RefObject* object;
    char tail[0x28];
};

struct F4Table {
    F4Entry* entries;
    int32_t count;
};

struct F4Holder {
    F4Table* table;
};

struct F4Remover {
    char reserved[8];
    int32_t* slots;
    char pad[8];
    int32_t count;
};

typedef void (*F4DestroyFn)(F4RefObject*);

int BSTArray_ForEachReverse_uint(F4Remover* remover, F4Holder* holder)
{
    for (int32_t remaining = remover->count - 1; remaining >= 0; --remaining) {
        int32_t index = remover->slots[remaining];
        F4Table* table = holder->table;
        F4Entry* entries = table->entries;
        size_t byteOffset = (size_t)index * sizeof(F4Entry);

        F4RefObject* object = entries[index].object;
        if (object != nullptr && (uint16_t)(object->refAndFlags >> 16) != 0) {
            uint32_t oldValue, newValue;
            do {
                oldValue = (uint32_t)object->refAndFlags;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange(&object->refAndFlags,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                ((F4DestroyFn)((void**)object->vtable)[3])(object);
        }

        entries[index].object = nullptr;
        --table->count;
        int32_t last = table->count;
        if (last != index) {
            uint64_t* src = (uint64_t*)&table->entries[last];
            uint64_t* dst = (uint64_t*)((char*)table->entries + byteOffset);
            for (uint32_t k = 0; k < 16; ++k)
                dst[k] = src[k];
        }
    }
    return 1;
}

// @f4 0x140228490  shared/tesforms/world/BGSLocation.h:362
namespace ns_BGSLocation_ForEachSpecialRef_lambda_420da21a {
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}
using BSContainer::ForEachResult;
using BSContainer::kContinue;
using BSContainer::kStop;

struct UniqueNPCData;

template<int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class TESObjectREFR : public TESForm {
public:
    RefHandle GetHandle();
};

struct UnloadedRefData {
    UnloadedRefData() : iRefID(0), iParentSpaceID(0), uiCellKey(0x7fff7fff) {}
    unsigned iRefID;
    unsigned iParentSpaceID;
    unsigned uiCellKey;
};
struct SpecialRefData {
    SpecialRefData() : pType(0) {}
    BGSLocationRefType* pType;
    UnloadedRefData RefData;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};
template<class T, class U> struct BSTTuple;

class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;
};
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm {
public:
    BGSLocation* pParentLoc;
    TESFaction* pUnreportedCrimeFaction;
    BGSMusicType* pMusicType;
    BGSEncounterZone* pZone;
    RefHandle hWorldLocMarker;
    float fWorldLocRadius;
    float fActorFadeMult;
    RefHandle hHorseLocMarker;
    BSTArray<SpecialRefData> SpecialRefsA;
    BSTArray<UniqueNPCData> UniqueNPCsA;
    OverrideData* pOverrideData;
    BSTArray<unsigned> NewUnloadedRefsA;
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned> > NewSpecialRefsA;

    template<class Visitor> ForEachResult ForEachSpecialRef(Visitor& aVisitor) const;
};

extern BGSLocationRefType* MapMarkerRefType_DO_pForm;
extern TESForm* TESForm_GetFormByNumericID(unsigned id);

struct WorkshopVisitor {
    RefHandle& result;

    ForEachResult operator()(const SpecialRefData& ref) const {
        ForEachResult visitResult = kContinue;
        if (MapMarkerRefType_DO_pForm && ref.pType == MapMarkerRefType_DO_pForm) {
            TESForm* form = TESForm_GetFormByNumericID(ref.RefData.iRefID);
            if (form && form->cFormType == 0x40)
                result = static_cast<TESObjectREFR*>(form)->GetHandle();
            visitResult = kStop;
        }
        return visitResult;
    }
};

struct NewSpecialRefVisitor {
    SpecialRefData& tempdata;
    ForEachResult& eres;
    WorkshopVisitor& aVisitor;
};
extern void BSTArray_ForEach_lambda_5f65c589(const BSTArray<BSTTuple<BGSLocationRefType*, unsigned> >* refs, NewSpecialRefVisitor& visitor);

// src: PC_PDB_2019 0x140228490
template<> ForEachResult BGSLocation::ForEachSpecialRef(WorkshopVisitor& aVisitor) const
{
    ForEachResult eres = kContinue;
    const unsigned count = SpecialRefsA.size;
    for (unsigned i = 0; i < count && eres == kContinue; ++i)
        eres = aVisitor(SpecialRefsA[i]);

    if (eres == kContinue) {
        SpecialRefData tempdata;
        NewSpecialRefVisitor visitor = { tempdata, eres, aVisitor };
        BSTArray_ForEach_lambda_5f65c589(&NewSpecialRefsA, visitor);
    }
    return eres;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_lambda_420da21a

// @f4 0x140228590  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_2a35e3c5 {
class TESBoundObject;



class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* operator->() const { return ptr; }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Capture names inferred from their use in the workshop inventory visitor.
struct WorkshopKeywordCounts {
    BGSKeywordForm*& keywordForm;
    const BGSKeyword*& firstKeyword;
    unsigned int& firstCount;
    const BGSKeyword*& secondKeyword;
    unsigned int& secondCount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        if (keywordForm->HasKeyword(firstKeyword, stack.spExtra->GetInstanceData()))
            firstCount += stack.uiCount;
        else if (keywordForm->HasKeyword(secondKeyword, stack.spExtra->GetInstanceData()))
            secondCount += stack.uiCount;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140228590
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<WorkshopKeywordCounts>(const WorkshopKeywordCounts& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_2a35e3c5

// @f4 0x140228640  shared/misc/Workshop.cpp:5240
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace ns_Workshop_ForEachStackedItem_lambda_77b646b0 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};


struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};



struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    OBJ_REFR transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem_lambda_77b646b0(TESObjectREFR* apParent, void* arFunc, uint32_t aLevel)
{
    if (apParent && WorkshopStackedItemParentObject_pForm) {
        LinkedChildVisit visit = { arFunc, &aLevel };
        ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(apParent->extraList, visit, WorkshopStackedItemParentObject_pForm);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_77b646b0
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x140228680  shared/misc/Workshop.cpp:5240
#pragma push_macro("F4_LINKED_CHILD_VISIT_TYPES")
namespace ns_Workshop_ForEachStackedItem_lambda_81d1e7e1 {
#ifndef F4_LINKED_CHILD_VISIT_TYPES
#define F4_LINKED_CHILD_VISIT_TYPES
struct TESFileArray;
struct TESBoundObject;
struct LoadedReferenceData;
struct BGSInventoryList;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t inGameFlags;
    uint8_t type;
};


struct SinkArrayStorage {
    void** data;
    uint32_t capacity;
};

struct SinkArray {
    SinkArrayStorage storage;
    uint32_t size;
};

struct EventSourceLayout {
    uint32_t lockOwner;
    uint32_t lockCount;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    int8_t notifying;
};



struct TESObjectREFR {
    FormHeader form;
    HandleRefObject handle;
    const void* inactiveGraphSink;
    const void* animationGraphSink;
    const void* inventoryEventSink;
    const void* animationGraphManager;
    const void* keywordForm;
    const void* actorValueOwner;
    EventSourceLayout actorValueEvents;
    TESObjectCELL* parentCell;
    OBJ_REFR transform;
    LoadedReferenceData* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    uint16_t scale;
    int8_t modelState;
    bool predestroyed;
};

struct LinkedChildVisit {
    void* context;
    const uint32_t* depth;
};

#endif

extern BGSKeyword* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(ExtraDataList* list, const LinkedChildVisit& visit, BGSKeyword* keyword);

extern "C" void Workshop_ForEachStackedItem_lambda_81d1e7e1(TESObjectREFR* apParent, void* arFunc, uint32_t aLevel)
{
    if (apParent && WorkshopStackedItemParentObject_pForm) {
        LinkedChildVisit visit = { arFunc, &aLevel };
        ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(apParent->extraList, visit, WorkshopStackedItemParentObject_pForm);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_81d1e7e1
#pragma pop_macro("F4_LINKED_CHILD_VISIT_TYPES")

// @f4 0x1402286c0  shared/misc/Workshop.cpp:5240
namespace ns_Workshop_ForEachStackedItem_lambda_842672ac {
extern void* WorkshopStackedItemParentObject_pForm;

void ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void* owner, void* request, void* key);

// Stand-in layout: only the pointer at 0x100 is used by this function.
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class ExtraDataList;
struct TESObjectREFR
{
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* unk70;
    void* unk78;
    void* pPendingRegistersA_pBuffer;
    void* unk88;
    void* unk90;
    void* pPendingUnregistersA_pBuffer;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    TESObjectCELL* pParentCell;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    TESBoundObject* data_pObjectReference;
    void* unkE8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};

struct QueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_lambda_842672ac(TESObjectREFR* apParent, const void* arFunc, int aLevel)
{
    if (!apParent)
        return;
    if (!WorkshopStackedItemParentObject_pForm)
        return;
    QueryRequest request;
    request.item = arFunc;
    request.value = &aLevel;
    ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(apParent->spExtraList, &request, WorkshopStackedItemParentObject_pForm);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_842672ac

// @f4 0x140228700  shared/misc/Workshop.cpp:5240
namespace ns_Workshop_ForEachStackedItem_lambda_c8f80208 {
extern void* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(void* owner, void* request, void* key);

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* spExtraList;
};

struct LocalQueryRequest
{
    const void* item;
    const int* value;
};

void Workshop_ForEachStackedItem_lambda_c8f80208(TESObjectREFR* apParent, const void* arFunc, int aLevel)
{
    if (apParent == nullptr)
        return;
    if (WorkshopStackedItemParentObject_pForm == nullptr)
        return;
    LocalQueryRequest request;
    request.item = arFunc;
    request.value = &aLevel;
    ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(apParent->spExtraList, &request, WorkshopStackedItemParentObject_pForm);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_c8f80208

// @f4 0x140228740  shared/misc/Workshop.cpp:5240
namespace ns_Workshop_ForEachStackedItem_lambda_e8f54d4d {
struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t data_pObjectReference;
    uint64_t unkE8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* spExtraList;
};

struct ForwardedArguments
{
    void* value;
    uint32_t* count;

    ForwardedArguments(void* initialValue, uint32_t* initialCount) : value(initialValue), count(initialCount)
    {
    }
};

extern void* WorkshopStackedItemParentObject_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(void* context, const ForwardedArguments& arguments, void* shared, void* fourth);

void Workshop_ForEachStackedItem_lambda_e8f54d4d(TESObjectREFR* apParent, void* arFunc, uint32_t aLevel, void* fourth)
{
    if (apParent == 0)
        return;

    void* shared = WorkshopStackedItemParentObject_pForm;
    if (shared == 0)
        return;

    ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(apParent->spExtraList, ForwardedArguments(arFunc, &aLevel), shared, fourth);
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_e8f54d4d

// @f4 0x140228780  shared/misc/Workshop.cpp:5240
namespace ns_Workshop_ForEachStackedItem_lambda_f78f5459 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct TESObjectREFR {
    char pad0000[0x100];
    ExtraDataList* spExtraList;               // 0x100
};

extern void* WorkshopStackedItemParentObject_pForm;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_lambda_f78f5459(TESObjectREFR* apParent, void* arFunc, unsigned int aLevel)
{
    if (apParent == NULL) {
        return;
    }

    void* handler = WorkshopStackedItemParentObject_pForm;
    if (handler != NULL) {
        void* args[2];
        args[0] = arFunc;
        args[1] = &aLevel;
        ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(apParent->spExtraList, args, handler);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_f78f5459

// @f4 0x1402287c0  shared/misc/Workshop.cpp:5240
namespace ns_Workshop_ForEachStackedItem_lambda_fa8d5452 {
// Private stand-in (Q5 debt): subject pointer behind a wide header.
struct TESObjectREFR {
    char pad0000[0x100];
    ExtraDataList* spExtraList;               // 0x100
};

extern void* WorkshopStackedItemParentObject_pForm;      // the current handler, process-wide

void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(void* payload, void** args, void* handler);

// Forwards to the current handler when one is installed, passing the holder's
// subject and a two-slot argument pack.
void Workshop_ForEachStackedItem_lambda_fa8d5452(TESObjectREFR* apParent, void* arFunc, unsigned int aLevel)
{
    if (apParent == NULL) {
        return;
    }

    void* handler = WorkshopStackedItemParentObject_pForm;
    if (handler != NULL) {
        void* args[2];
        args[0] = arFunc;
        args[1] = &aLevel;
        ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(apParent->spExtraList, args, handler);
    }
}
}   // namespace ns_Workshop_ForEachStackedItem_lambda_fa8d5452

// @f4 0x140228800  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop

// @f4 0x140228870  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSet_PowerUtils_Workshop(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x140228990  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(const ScatterTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    HashEntry* found = 0;
    if (apTable)
    {
        const size_t bucket = size_t(table->capacity - 1) & auiHashValue;
        HashEntry* entry = apTable + bucket;
        if (entry && entry->next)
        {
            const uint32_t searchKey = aKey;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor

// @f4 0x140228aa0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_BuildableAreaEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_BuildableAreaEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& arArray, BSTEventSinkWorkshop_BuildableAreaEvent*& arValue, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_BuildableAreaEvent_ArrayEqualFunctor

// @f4 0x140228b00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& arArray, BSTEventSinkWorkshop_BuildableAreaEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_BuildableAreaEvent

// @f4 0x140228b60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemDestroyedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemDestroyedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemDestroyedEvent*& arValue, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemDestroyedEvent_ArrayEqualFunctor

// @f4 0x140228bc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemDestroyedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemDestroyedEvent

// @f4 0x140228c20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemGrabbedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemGrabbedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemGrabbedEvent*& arValue, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemGrabbedEvent_ArrayEqualFunctor

// @f4 0x140228c80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemGrabbedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemGrabbedEvent

// @f4 0x140228ce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemMovedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemMovedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemMovedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemMovedEvent*& arValue, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemMovedEvent_ArrayEqualFunctor

// @f4 0x140228d40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemMovedEvent(BSTEventSinkWorkshop_ItemMovedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemMovedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemMovedEvent

// @f4 0x140228da0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemPlacedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemPlacedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemPlacedEvent*& arValue, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemPlacedEvent_ArrayEqualFunctor

// @f4 0x140228e00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemPlacedEvent(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemPlacedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemPlacedEvent

// @f4 0x140228e60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemRepairedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemRepairedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemRepairedEvent*& arValue, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemRepairedEvent_ArrayEqualFunctor

// @f4 0x140228ec0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemRepairedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemRepairedEvent

// @f4 0x140228f20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_ItemScrappedEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_ItemScrappedEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemScrappedEvent*& arValue, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_ItemScrappedEvent_ArrayEqualFunctor

// @f4 0x140228f80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& arArray, BSTEventSinkWorkshop_ItemScrappedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_ItemScrappedEvent

// @f4 0x140228fe0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PickRefUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_PickRefUpdateEvent_ArrayEqualFunctor(BSTEventSinkPickRefUpdateEventPtrArray& arArray, BSTEventSinkPickRefUpdateEvent*& arValue, BSTEventSinkPickRefUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPickRefUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PickRefUpdateEvent_ArrayEqualFunctor

// @f4 0x140229040  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PickRefUpdateEvent {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_PickRefUpdateEvent(BSTEventSinkPickRefUpdateEventPtrArray& arArray, BSTEventSinkPickRefUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PickRefUpdateEvent

// @f4 0x1402290a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_PlacementStatusEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTEventSink<Workshop::PlacementStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PlacementStatusEvent* a, const BSTEventSinkWorkshop_PlacementStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_PlacementStatusEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& arArray, BSTEventSinkWorkshop_PlacementStatusEvent*& arValue, BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_PlacementStatusEvent_ArrayEqualFunctor

// @f4 0x140229100  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& arArray, BSTEventSinkWorkshop_PlacementStatusEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_PlacementStatusEvent

// @f4 0x140229160  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_PowerOffEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent>*, BSTEventSink<Workshop::PowerOffEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOffEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOffEvent* a, const BSTEventSinkWorkshop_PowerOffEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_PowerOffEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PowerOffEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOffEvent*& arValue, BSTEventSinkWorkshop_PowerOffEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_PowerOffEvent_ArrayEqualFunctor

// @f4 0x1402291c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_PowerOffEvent {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_PowerOffEvent(BSTEventSinkWorkshop_PowerOffEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOffEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_PowerOffEvent

// @f4 0x140229220  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_PowerOnEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent>*, BSTEventSink<Workshop::PowerOnEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOnEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOnEvent* a, const BSTEventSinkWorkshop_PowerOnEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_PowerOnEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_PowerOnEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOnEvent*& arValue, BSTEventSinkWorkshop_PowerOnEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_PowerOnEvent_ArrayEqualFunctor

// @f4 0x140229280  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_PowerOnEvent {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_PowerOnEvent(BSTEventSinkWorkshop_PowerOnEventPtrArray& arArray, BSTEventSinkWorkshop_PowerOnEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_PowerOnEvent

// @f4 0x1402292e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Workshop_WorkshopModeEvent_ArrayEqualFunctor {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTEventSink<Workshop::WorkshopModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_WorkshopModeEvent* a, const BSTEventSinkWorkshop_WorkshopModeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Workshop_WorkshopModeEvent_ArrayEqualFunctor(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& arArray, BSTEventSinkWorkshop_WorkshopModeEvent*& arValue, BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Workshop_WorkshopModeEvent_ArrayEqualFunctor

// @f4 0x140229340  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Workshop_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_Workshop_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& arArray, BSTEventSinkWorkshop_WorkshopModeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Workshop_WorkshopModeEvent

// @f4 0x1402293a0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_06d9d0e3 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

namespace Workshop
{
    struct ExtraData
    {
        void RemoveConnection(TESObjectREFR& arA, TESObjectREFR& arB, TESObjectREFR* apC, bool abD);
    };
}

struct DisconnectLambda
{
    Workshop::ExtraData* workshop;
    TESObjectREFR* refr;
};

struct DisconnectShim
{
    const DisconnectLambda* lambda;
};

struct ScrapSetNode
{
    TESObjectREFR* entries[6];
    ScrapSetNode* children[7];
    uint32_t count;
};

// src: PC_PDB_2019 0x1402293a0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_06d9d0e3(const ScrapSetNode* apNode, const DisconnectShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapSetNode* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_lambda_06d9d0e3(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const DisconnectLambda& lam = *arFunctor.lambda;
            TESObjectREFR* e = *entry;
            if (e)
                lam.workshop->RemoveConnection(*lam.refr, *e, 0, true);
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_lambda_06d9d0e3(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_06d9d0e3

// @f4 0x140229450  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_0dd64cbf {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TargetRef;

class TESObjectREFR
{
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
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
    virtual void vf050();
    virtual void vf051();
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
    virtual void vf076();
    virtual void vf077();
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
    virtual TargetRef* GetTarget();
};

struct ScrapLambda
{
    void* captured;
};

struct ScrapShim
{
    const ScrapLambda* lambda;
};

struct ScrapNode
{
    TESObjectREFR* entries[6];
    ScrapNode* children[7];
    uint32_t count;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(TargetRef* apTarget, void** apCaptured);

// src: PC_PDB_2019 0x140229450
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_0dd64cbf(const ScrapNode* apNode, const ScrapShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapNode* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_lambda_0dd64cbf(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            TESObjectREFR* e = *entry;
            if (e)
            {
                void* captured = arFunctor.lambda->captured;
                BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(e->GetTarget(), &captured);
            }
            ++child;
            ++entry;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_lambda_0dd64cbf(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_0dd64cbf

// @f4 0x140229510  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_7d192be0 {
// addr: 0x140229510
// src: public symbol PC_PDB_2019 0x140229510

class LocalTESObjectREFR;

extern void PowerUtils_UpdateReferencePower(LocalTESObjectREFR* apRef, bool abPower) throw();

struct BTreeNode
{
    LocalTESObjectREFR* m_keys[6];            // 0x00
    BTreeNode* m_children[7];            // 0x30
    int32_t m_count;                                // 0x68
};

struct BTreeRoot
{
    char m_pad[0x10];                               // 0x00
    BTreeNode* m_root;                    // 0x10
};

struct ScrapSet
{
    BTreeRoot* m_tree;                    // 0x00
    LocalTESObjectREFR** m_single;             // 0x08
};

struct Functor
{
    ScrapSet* m_set;                      // 0x00
};

uint32_t BSTBTreePolicy_IterateNode_lambda_7d192be0(BTreeNode* apNode, const Functor& arFunctor) throw()
{
    int32_t count = apNode->m_count;
    const Functor* pf = &arFunctor;
    BTreeNode* pNode = apNode;
    char* pDelta = reinterpret_cast<char*>(pNode);
    if (count)
    {
    uint32_t result = 1;
    BTreeNode** children = pNode->m_children;
    ptrdiff_t delta = pDelta - reinterpret_cast<char*>(children);

    do
    {
        BTreeNode* child = *children;
        if (child)
        {
            uint32_t result = BSTBTreePolicy_IterateNode_lambda_7d192be0(child, *pf);
            if (result != 1)
                return result;
        }

        LocalTESObjectREFR* key = *reinterpret_cast<LocalTESObjectREFR**>(
            reinterpret_cast<char*>(children) + delta);
        ScrapSet* set = pf->m_set;
        if (key)
        {
            BTreeNode* node = set->m_tree->m_root;
            while (node)
            {
                uint32_t n = static_cast<uint32_t>(node->m_count);
                uint32_t lo = 0;
                uint32_t hi = n;
                while (lo < hi)
                {
                    uint32_t mid = (lo + hi) >> 1;
                    if (key <= node->m_keys[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                }
                if (hi >= n || node->m_keys[hi] != key)
                {
                    node = node->m_children[hi];
                    continue;
                }
                goto next_entry;
            }

            if (key != *set->m_single)
                PowerUtils_UpdateReferencePower(key, false);
        }

    next_entry:
        ++children;
    } while (--count);

    BTreeNode* last = *children;
    if (last)
        result = BSTBTreePolicy_IterateNode_lambda_7d192be0(last, *pf);
    else
        result = 1;
    return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_7d192be0

// @f4 0x140229630  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_9c9d2e4e {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectREFR;

namespace Workshop
{
    class ExtraData;
}

namespace PowerUtils
{
    void ConnectToRadiator(TESObjectREFR& arRadiator, TESObjectREFR& arTarget, Workshop::ExtraData& arWorkshop);
}

struct ConnectLambda
{
    TESObjectREFR* radiator;
    Workshop::ExtraData* workshop;
};

struct ConnectShim
{
    const ConnectLambda* lambda;
};

struct ScrapSetNode
{
    TESObjectREFR* entries[6];
    ScrapSetNode* children[7];
    uint32_t count;
};
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(const ScrapSetNode* apNode, const ConnectShim& arFunctor)
{
    uint32_t count = apNode->count;
    if (count != 0)
    {
        ScrapSetNode* const* child = apNode->children;
        TESObjectREFR* const* entry = apNode->entries;
        do
        {
            if (*child)
            {
                BSContainer::ForEachResult result = BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(*child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }
            const ConnectLambda& lam = *arFunctor.lambda;
            TESObjectREFR* e = *entry;
            ++entry;
            PowerUtils::ConnectToRadiator(*lam.radiator, *e, *lam.workshop);
            ++child;
        } while (--count);
        return *child ? BSTBTreePolicy_IterateNode_lambda_9c9d2e4e(*child, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_9c9d2e4e

// @f4 0x1402296d0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_9fa51917 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// BSTScrapSet<TESObjectREFR *>::Entry  // src: PDB 1.10.155
struct ScrapSetEntry {
    TESObjectREFR* Elem;
};

// BSTBTreePolicy<...>::Node  // src: PDB 1.10.155
struct BTreeNode {
    ScrapSetEntry Entries[6];
    BTreeNode* pNodes[7];
    unsigned int uiUsedEntries;
};

// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    unsigned int uiConnection;
    unsigned int uiConnector;
};

// BSScrapArray<PowerUtils::GridConnection>: allocator, then BSTArrayBase::size.  // src: PDB 1.10.155
struct GridConnections {
    void* pScrapHeap;
    GridConnection* pBuffer;
    unsigned int uiAllocSize;
    unsigned int pad14;
    unsigned int size;
    unsigned int pad1c;
};

// PowerUtils::UpdateMovingWirelessItem::<lambda_9fa51917c5786ba2fef4daa9f2738f3e>  // src: PDB 1.10.155
struct UpdateMovingWirelessItemLambda {
    GridConnections* myGridConnectionsA;
    void* deferredAdditionSet;  // BSTScrapSet<TESObjectREFR *>
};

// BSTScrapSet<TESObjectREFR *>::SetForEachConstShimFunctor<lambda>  // src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const UpdateMovingWirelessItemLambda* rFunctor;
};

// BSTBTreePolicy<...>::SetAtImpl  // src: PDB 1.10.155
bool BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(void* apSet, const void* apKey, const void* apValue);

// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::IterateNode<...>  // src: PC_PDB_2019 0x1402296d0
ForEachResult BSTBTreePolicy_IterateNode_lambda_9fa51917(const BTreeNode* apNode, const SetForEachConstShimFunctor& arFunctor)
{
    unsigned int uiUsedEntries = apNode->uiUsedEntries;
    if (uiUsedEntries != 0)
    {
        BTreeNode* const* pNode = apNode->pNodes;
        const ScrapSetEntry* pEntry = apNode->Entries;
        unsigned int remaining = uiUsedEntries;
        while (true)
        {
            BTreeNode* pChild = *pNode;
            if (pChild != nullptr)
            {
                ForEachResult result = BSTBTreePolicy_IterateNode_lambda_9fa51917(pChild, arFunctor);
                if (result != kContinue)
                    return result;
            }
            TESObjectREFR* pKey = pEntry->Elem;
            const UpdateMovingWirelessItemLambda* pLambda = arFunctor.rFunctor;
            if (pKey != nullptr)
            {
                GridConnections* pConnections = pLambda->myGridConnectionsA;
                unsigned int uiFormID = pKey->iFormID;
                unsigned int index = 0xFFFFFFFF;
                unsigned int uiSize = pConnections->size;
                for (unsigned int j = 0; j < uiSize && index == 0xFFFFFFFF; ++j)
                {
                    const GridConnection* pConn = pConnections->pBuffer + j;
                    if (pConn->uiConnection == uiFormID && pConn->uiConnector == 0)
                        index = j;
                }
                if (index == -1)
                    BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(pLambda->deferredAdditionSet, &pKey, &pKey);
            }
            ++pNode;
            ++pEntry;
            if (--remaining == 0)
            {
                BTreeNode* pLast = *pNode;
                if (pLast != nullptr)
                    return BSTBTreePolicy_IterateNode_lambda_9fa51917(pLast, arFunctor);
                return kContinue;
            }
        }
    }
    return kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_9fa51917

// @f4 0x1402297d0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_da5f5823 {
// addr: 0x1402297d0
// src: public symbol PC_PDB_2019 0x1402297d0

struct Node
{
    void * keys[6];
    Node * children[7];
    unsigned int count;
};

struct Holder
{
    void * first;
    void * second;
};

struct Context
{
    char pad[0x10];
    Node * root;
};

struct Functor
{
    Holder * holder;
};

extern "C" uint32_t BSTBTreePolicy_IterateNode_lambda_da5f5823(Node * apNode, Functor & arFunctor);
extern "C" void PowerUtils_UpdateReferencePower(void * apRef, bool abFullUpdate);

uint32_t BSTBTreePolicy_IterateNode_lambda_da5f5823(Node * apNode, Functor & arFunctor)
{
    unsigned int uiCount = apNode->count;
    switch (uiCount)
    {
    case 0:
        return BSContainer::Continue;
    default:
        break;
    }

    Node ** ppChild = apNode->children;
    void ** ppKey = apNode->keys;
    do
    {
        Node * pChild = *ppChild;
        if (pChild)
        {
            uint32_t iChildResult = BSTBTreePolicy_IterateNode_lambda_da5f5823(pChild, arFunctor);
            if (iChildResult != 1)
                return iChildResult;
        }
        void * pRef = *ppKey;
        Holder * pHolder = arFunctor.holder;
        if (pRef)
        {
            Node * pNode = ((Context *)pHolder->first)->root;
            if (pNode)
            {
                while (pNode)
                {
                    unsigned int n = pNode->count;
                    unsigned int lo = 0;
                    unsigned int hi = n;
                    if (n)
                    {
                        do
                        {
                            unsigned int mid = (lo + hi) >> 1;
                            if (pRef <= pNode->keys[mid])
                                hi = mid;
                            else
                                lo = mid + 1;
                        } while (lo < hi);
                        if (hi < n && pNode->keys[hi] == pRef)
                            goto found;
                    }
                    pNode = pNode->children[hi];
                }
            }
            if (pRef != *(void **)pHolder->second)
                PowerUtils_UpdateReferencePower(pRef, true);
        }
    found:
        ++ppChild;
        ++ppKey;
    } while (--uiCount);

    Node * pLast = *ppChild;
    return pLast ? BSTBTreePolicy_IterateNode_lambda_da5f5823(pLast, arFunctor) : 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_da5f5823

// @f4 0x1402298f0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_e48c2df3 {
int Workshop_lambda_e48c2df3_operator_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_lambda_e48c2df3(Node* apNode, void** arFunctor)
{
    uint32_t count = *(uint32_t*)((uint8_t*)apNode + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)apNode + 0x30);
        void** item = (void**)apNode;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_lambda_e48c2df3(*kid, arFunctor);
                if (r != 1)
                    return r;
            }
            r = Workshop_lambda_e48c2df3_operator_call(*arFunctor, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_lambda_e48c2df3(*kid, arFunctor);
        return r;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_e48c2df3

// @f4 0x140229af0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BSTSet_PowerUtils_GridConnection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_BSTSet_PowerUtils_GridConnection(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BSTSet_PowerUtils_GridConnection
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140229bb0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSTTuple3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSTTuple3(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTTuple3
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140229c70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_PowerUtils_GridConnection {
struct Entry
{
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(Entry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_PowerUtils_GridConnection(ScatterTable* table, void (*aFunctor)(Entry* target, Entry* source), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(entry, entry);
                entry->next = 0;
            }
            ++entry;
        }

        if (abFreeMemory)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    const uint32_t capacity = table->capacity;
    table->freeCount = capacity;
    table->freeHint = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_PowerUtils_GridConnection

// @f4 0x140229d30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTSet_PowerUtils_GridConnection_BSContainer {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, PoolState*);
inline void Free(void* p) {
    if (MemoryManager_Instance_uiinitFence.state != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}
struct Inner { void BSTScatterTableBase_dtor_PowerUtils_GridConnection(); };
struct Value { char pad[8]; Inner inner; };
struct Entry { unsigned int key; Value* value; Entry* next; };
struct Table {
    char pad[4]; unsigned int capacity; unsigned int free; unsigned int good; char pad2[0x10]; Entry* entries;
    void BSTScatterTableBase_KillTable_BSTSet_PowerUtils_GridConnection_BSContainer(void* unused, bool release);
};
void Table::BSTScatterTableBase_KillTable_BSTSet_PowerUtils_GridConnection_BSContainer(void* aFunctor, bool abFreeMemory) {
    if (entries) {
        Entry* e = entries;
        unsigned int n = capacity;
        while (n) {
            --n;
            if (e->next) {
                Value* v = e->value;
                if (v) {
                    v->inner.BSTScatterTableBase_dtor_PowerUtils_GridConnection();
                    Free(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (abFreeMemory) {
            Free(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTSet_PowerUtils_GridConnection_BSContainer

// @f4 0x140229e40  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_BuildableAreaEvent {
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

extern EventSourceState Workshop_QSource_Workshop_BuildableAreaEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_BuildableAreaEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_BuildableAreaEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_BuildableAreaEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_BuildableAreaEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_BuildableAreaEvent);
    }
    return &Workshop_QSource_Workshop_BuildableAreaEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_BuildableAreaEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229ee0  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemDestroyedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemDestroyedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemDestroyedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemDestroyedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemDestroyedEvent);
    }
    return &Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemDestroyedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140229f80  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemGrabbedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemGrabbedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemGrabbedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemGrabbedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemGrabbedEvent);
    }
    return &Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemGrabbedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a020  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemMovedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemMovedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemMovedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemMovedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemMovedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemMovedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemMovedEvent);
    }
    return &Workshop_QSource_Workshop_ItemMovedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemMovedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a0c0  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemPlacedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemPlacedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemPlacedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemPlacedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemPlacedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemPlacedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemPlacedEvent);
    }
    return &Workshop_QSource_Workshop_ItemPlacedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemPlacedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a160  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemRepairedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemRepairedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemRepairedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemRepairedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemRepairedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemRepairedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemRepairedEvent);
    }
    return &Workshop_QSource_Workshop_ItemRepairedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemRepairedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a200  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_ItemScrappedEvent {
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

extern EventSourceState Workshop_QSource_Workshop_ItemScrappedEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_ItemScrappedEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_ItemScrappedEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_ItemScrappedEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_ItemScrappedEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_ItemScrappedEvent);
    }
    return &Workshop_QSource_Workshop_ItemScrappedEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_ItemScrappedEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a2a0  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_PickRefUpdateEvent {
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

extern EventSourceState Workshop_QSource_PickRefUpdateEvent_eventSource;
extern uint32_t Workshop_QSource_PickRefUpdateEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_PickRefUpdateEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_PickRefUpdateEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_PickRefUpdateEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_PickRefUpdateEvent_local_static_guard |= initialized;
        Workshop_QSource_PickRefUpdateEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_PickRefUpdateEvent);
    }
    return &Workshop_QSource_PickRefUpdateEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_PickRefUpdateEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a340  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PlacementStatusEvent {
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

extern EventSourceState Workshop_QSource_Workshop_PlacementStatusEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_PlacementStatusEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PlacementStatusEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PlacementStatusEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PlacementStatusEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_PlacementStatusEvent);
    }
    return &Workshop_QSource_Workshop_PlacementStatusEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PlacementStatusEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a3e0  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PowerOffEvent {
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

extern EventSourceState Workshop_QSource_Workshop_PowerOffEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PowerOffEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_PowerOffEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PowerOffEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PowerOffEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PowerOffEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PowerOffEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_PowerOffEvent);
    }
    return &Workshop_QSource_Workshop_PowerOffEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PowerOffEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a480  shared/misc/Workshop.cpp:4544
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_Workshop_QSource_Workshop_PowerOnEvent {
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

extern EventSourceState Workshop_QSource_Workshop_PowerOnEvent_eventSource;
extern uint32_t Workshop_QSource_Workshop_PowerOnEvent_local_static_guard;
extern void atexit_Workshop_QSource_eventSource_PowerOnEvent();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* Workshop_QSource_Workshop_PowerOnEvent()
{
    const uint32_t initialized = 1;
    if ((Workshop_QSource_Workshop_PowerOnEvent_local_static_guard & initialized) == 0) {
        Workshop_QSource_Workshop_PowerOnEvent_local_static_guard |= initialized;
        Workshop_QSource_Workshop_PowerOnEvent_eventSource.Initialize();
        atexit_atonexit(&atexit_Workshop_QSource_eventSource_PowerOnEvent);
    }
    return &Workshop_QSource_Workshop_PowerOnEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_PowerOnEvent
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14022a520  shared/misc/Workshop.cpp:4544
namespace ns_Workshop_QSource_Workshop_WorkshopModeEvent {
struct EventArrayStorage;

struct DispatchLock
{
    union
    {
        uint32_t owner;
        volatile uint64_t state;
    };
};

extern DispatchLock Workshop_QSource_Workshop_WorkshopModeEvent_eventSource;
extern uint32_t eventSource_mLock_uiLockCount;
extern EventArrayStorage eventSource_pSinksA_pBuffer_Workshop;
extern uint32_t eventSource_pSinksA_iSize;
extern EventArrayStorage eventSource_pPendingRegistersA_pBuffer_Workshop;
extern uint32_t eventSource_pPendingRegistersA_iSize;
extern EventArrayStorage eventSource_pPendingUnregistersA_pBuffer_Workshop;
extern uint32_t eventSource_pPendingUnregistersA_iSize;
extern bool eventSource_cNotifying;
extern uint32_t Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard;

void BSTArrayHeapAllocator_ctor(EventArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);
void atexit_Workshop_QSource_eventSource_WorkshopModeEvent();
int atexit_atonexit(void (*cleanup)());

DispatchLock* Workshop_QSource_Workshop_WorkshopModeEvent()
{
    if (!(Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard & 1))
    {
        Workshop_QSource_Workshop_WorkshopModeEvent_local_static_guard |= 1;
        Workshop_QSource_Workshop_WorkshopModeEvent_eventSource.owner = 0;
        eventSource_mLock_uiLockCount = 0;
        (void)Workshop_QSource_Workshop_WorkshopModeEvent_eventSource.state;
        BSTArrayHeapAllocator_ctor(&eventSource_pSinksA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pSinksA_iSize);
        BSTArrayHeapAllocator_ctor(&eventSource_pPendingRegistersA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pPendingRegistersA_iSize);
        BSTArrayHeapAllocator_ctor(&eventSource_pPendingUnregistersA_pBuffer_Workshop);
        BSTArrayBase_ctor(&eventSource_pPendingUnregistersA_iSize);
        void (*cleanup)() = atexit_Workshop_QSource_eventSource_WorkshopModeEvent;
        eventSource_cNotifying = false;
        atexit_atonexit(cleanup);
    }
    return &Workshop_QSource_Workshop_WorkshopModeEvent_eventSource;
}
}   // namespace ns_Workshop_QSource_Workshop_WorkshopModeEvent

// @f4 0x14022a5c0  bscore/bstbtree.h:666
namespace ns_BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet {
struct Node {
    uint8_t pad0[0x30];
    Node* next;
    uint8_t pad38[0x30];
    int state;
};

struct Pool {
    uint8_t pad0[0x8];
    int count;
    uint8_t padc[0xc];
    Node* freeList;
};

bool BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet_BSTObjectArenaScrapAlloc_uint(Pool* self, Node* node, int* out, void* a, void* b);

bool BSTBTreePolicy_RemoveEntry_TESObjectREFR(Pool* self, Node** arpNode, void* arKey, void* arFunctor)
{
    Node* n = *arpNode;
    int removed = 0;
    bool r = BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet_BSTObjectArenaScrapAlloc_uint(self, n, &removed, arKey, arFunctor);
    if (removed != 0) {
        if (n->state == 0) {
            Node* nx = n->next;
            if (nx) {
                *arpNode = nx;
                Node* head = self->freeList;
                n->next = head;
                (&n->state)[0] = 0;
                self->freeList = n;
            }
        }
    }
    self->count -= r;
    return r;
}
}   // namespace ns_BSTBTreePolicy_RemoveEntry_TESObjectREFR_BSTScrapSet

// @f4 0x14022a640  bscore/bstbtree.h:695
namespace ns_BSTBTreePolicy_RemoveEntry_TESObjectREFR_uint {

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };
};



template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct NoOpFunctor
    {
    };

    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

private:
    static void ShiftLeft(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
    void HandleUnderflow(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    void RemoveEntryFromNonLeaf(Node* apNode, Node* apChild, unsigned int& aruiHeightModified, unsigned int auiIndex);
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor);
};

// src: PC_PDB_2019 0x14022a640
template <class Key, class Value, class EntryType, class Allocator, unsigned int SIZE, unsigned int FLAGS>
template <class Functor>
bool BSTBTreePolicy<Key, Value, EntryType, Allocator, SIZE, FLAGS>::RemoveEntry(Node* apNode, unsigned int& aruiHeightModified, const Key& arKey, Functor& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiLow = 0;
    unsigned int uiUsed = apNode->uiUsedEntries;
    unsigned int uiHigh = uiUsed;
    while (uiLow < uiHigh)
    {
        unsigned int uiMid = (uiLow + uiHigh) >> 1;
        if (arKey <= apNode->Entries[uiMid].Elem)
            uiHigh = uiMid;
        else
            uiLow = uiMid + 1;
    }
    Node* pChild = apNode->pNodes[uiHigh];
    if (uiHigh < uiUsed && apNode->Entries[uiHigh].Elem == arKey)
    {
        if (pChild == NULL)
        {
            --uiUsed;
            ShiftLeft(apNode, uiHigh, uiUsed);
            apNode->uiUsedEntries = uiUsed;
            aruiHeightModified = uiUsed < 3;
        }
        else
        {
            RemoveEntryFromNonLeaf(apNode, pChild, aruiHeightModified, uiHigh);
            if (aruiHeightModified)
                HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
        }
        bRemoved = true;
    }
    else if (pChild)
    {
        bRemoved = RemoveEntry(pChild, aruiHeightModified, arKey, arFunctor);
        if (aruiHeightModified)
            HandleUnderflow(apNode, pChild, aruiHeightModified, uiHigh);
    }
    return bRemoved;
}

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ReferenceTreePolicy;
template bool ReferenceTreePolicy::RemoveEntry<ReferenceTreePolicy::NoOpFunctor>(Node*, unsigned int&, TESObjectREFR* const&, NoOpFunctor&);
}   // namespace ns_BSTBTreePolicy_RemoveEntry_TESObjectREFR_uint

// @f4 0x14022a780  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_uint_BSTScrapSet {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search_uint_BSTScrapSet(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search_uint_BSTScrapSet(const uint32_t* arKey)
{
    BTreeNode* node = this;
    do
    {
        uint32_t count = node->count;
        uint32_t low = 0;
        uint32_t index = node->count;
        if (count != 0)
        {
            uint32_t target = *arKey;
            while (low < index)
            {
                uint32_t mid = (low + index) / 2;
                if (target <= node->keys[mid])
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->keys[index] == target)
                return true;
        }
        node = node->children[index];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_uint_BSTScrapSet

// @f4 0x14022a800  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTSet(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTSet(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor

// @f4 0x14022a970  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple3(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTTuple3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop

// @f4 0x14022aae0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct GridConnection { uint32_t a; uint32_t b; };

struct ScatterEntry {
    GridConnection key;
    ScatterEntry* next;
    ScatterEntry(const GridConnection& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PowerUtils_GridConnection(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, GridConnection key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const GridConnection* key);
};

// src: PC_PDB_2019 0x14022aae0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const GridConnection* aKey) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.a == aKey->a && cur->key.b == aKey->b) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PowerUtils_GridConnection(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x14022ac20  bscore/bstbtree.h:251
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint_NoOpFunctor(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_uint_BSTScrapSet(a, b, c, d, false);
}

// @f4 0x14022ac40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop {
struct FormMapEntry
{
    uint32_t formId;
    void* value;
    FormMapEntry* next;
};

struct FormMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    FormMapEntry* chainEnd;
    void* allocator;
    FormMapEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t formId, uint32_t seed);
void BSTScatterTableBase_Rehash_BSTSet(FormMap* map);
bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(FormMap* map, FormMapEntry* entries, uint32_t hash,
                  const uint32_t* formId, void* const* value, void* insertionContext);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop(FormMap* map, const uint32_t* aKey, void* const* aValue,
                   void* arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, *aKey, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTSet(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop

// @f4 0x14022acd0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSTTuple3(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSTTuple3(table);
    }
}

// @f4 0x14022ad60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_PowerUtils_GridConnection_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct InsertPolicy;

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* chainEnd;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash,
                   const uint64_t* key, const InsertPolicy* policy, bool* inserted);
void BSTScatterTableBase_Rehash_PowerUtils_GridConnection(HashTable* table);

inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PowerUtils_GridConnection_BSTSetKeyValuePolicy_BSTScatterTableKernel(HashTable* table, const uint64_t* aKey,
                   const InsertPolicy* aValue, bool* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);

    while (!BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_PowerUtils_GridConnection(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PowerUtils_GridConnection_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x14022adf0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_Workshop {
template <class T, class Allocator> class BSTArray;
class SortedEntry;
typedef BSTArray<SortedEntry*, BSTArrayHeapAllocator> SortedEntries;

int FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(const SortedEntries& entries, SortedEntry* const& entry,
                  void* context, bool& found);
void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert(SortedEntries& entries, uint32_t index, SortedEntry* const& entry);

// src: binary search followed by insertion of a pointer at the returned index.
int InsertSortedEntry(SortedEntries& arArray, SortedEntry* const& arValue, void* arFunctor)
{
    bool found;
    int index = FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(arArray, arValue, arFunctor, found);
    if (index != -1)
        BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_Workshop

// @f4 0x14022ae40  shared/misc/Workshop.cpp:3096
namespace ns_PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340 {
struct Registry;
struct VisitContext;

class TESFileArray;

struct TraverseConnectionsOptions
{
    uint32_t IgnoreNode;
};

struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    TraverseConnectionsOptions* pBuffer;
    uint32_t uiAllocSize;
};

struct ScratchArray : BSScrapArrayAllocator
{
    uint32_t insertionState;
};

struct ScratchAllocator
{
    const void* dispatch;
    BSScrapArrayAllocator* array;
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_ctor(uint32_t* state);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* state, ScratchAllocator* allocator, uint32_t size, uint32_t elementSize);
void BSTArrayBase_dtor(uint32_t* state);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* array);
bool PowerUtils_PowerGrid_ContainsNode(Registry* registry, TESObjectREFR* entry);
void PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(Registry* registry, uint32_t id, const TraverseConnectionsOptions& handle, ScratchArray* handles, VisitContext* context);

bool PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340(Registry* registry, TESObjectREFR* arNode, const TraverseConnectionsOptions& arOptions, VisitContext* arFunc)
{
    if (PowerUtils_PowerGrid_ContainsNode(registry, arNode))
    {
        ScratchArray processedNodes;
        processedNodes.pScrapHeap = 0;
        processedNodes.pBuffer = 0;
        processedNodes.uiAllocSize = 0;
        BSTArrayBase_ctor(&processedNodes.insertionState);
        if (arOptions.IgnoreNode)
        {
            ScratchAllocator allocator = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, &processedNodes };
            uint32_t index = BSTArrayBase_AddUninitialized(&processedNodes.insertionState, &allocator, processedNodes.uiAllocSize, sizeof(TraverseConnectionsOptions));
            if (index != UINT32_MAX)
            {
                TraverseConnectionsOptions* destination = processedNodes.pBuffer + index;
                if (destination)
                    *destination = arOptions;
            }
        }
        PowerUtils_PowerGrid_TraverseConnectionsRecursive_lambda_7cd65340(registry, arNode->iFormID, arOptions, &processedNodes, arFunc);
        if (processedNodes.pBuffer)
        {
            BSScrapArrayAllocator_Deallocate(&processedNodes);
            processedNodes.insertionState = 0;
        }
        BSTArrayBase_dtor(&processedNodes.insertionState);
        return true;
    }
    return false;
}
}   // namespace ns_PowerUtils_PowerGrid_TraverseConnections_lambda_7cd65340

// @f4 0x14022b0f0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int Workshop_lambda_0ea8e36a_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = Workshop_lambda_0ea8e36a_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a

// @f4 0x14022b1b0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Workshop_lambda_a927b49a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Workshop_lambda_a927b49a_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a927b49a

// @f4 0x14022b290  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_21945b2c {
// BSVisit::TraverseScenegraphNPCollision<<lambda_21945b2c6aac364fe12c1c26eb244ac0> >
// src: PC_PDB_2019 0x14022b290
class NiNode;

class NiCollisionObject
{
public:
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf03();
    virtual void vf04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsNPCollisionObject();     // slot 25
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void SetSceneGraphObject(); virtual void UpdateWorldData();
    virtual void Initialize(); virtual void Convert(); virtual void LockMotionImpl();
    virtual void Apply(void* apData);         // slot 45
};


class NiAVObject
{
public:
    virtual void vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void vf03();
    virtual NiNode* IsNode();          // slot 4
    char pad008[0x100 - 0x8];
    NiPointer<NiCollisionObject> spCollisionObject; // +0x100
};

template <class T> class NiTObjectArray
{
public:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - 0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren; // +0x128
};

namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };

template <class F> BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const F& visitor)
{
    BSVisitControl eResult = kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollision = apAVObject->spCollisionObject;
        if (pCollision && pCollision->IsNPCollisionObject())
            eResult = visitor(pCollision);
        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_kChildren.GetSize();
            for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                eResult = TraverseScenegraphNPCollision(pNode->m_kChildren.GetAt(i), visitor);
        }
    }
    return eResult;
}
}

struct Lambda
{
    void** ppData;
    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollision) const
    {
        apCollision->Apply(*ppData);
        return BSVisit::kContinue;
    }
};

template BSVisit::BSVisitControl BSVisit::TraverseScenegraphNPCollision<Lambda>(NiAVObject*, const Lambda&);
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_21945b2c

// @f4 0x14022b360  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Workshop_lambda_4a399da0_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Workshop_lambda_4a399da0_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4a399da0

// @f4 0x14022b440  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Workshop_lambda_c99006e5_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Workshop_lambda_c99006e5_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5

// @f4 0x14022b520  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40 {
struct NiNode;
struct NiAVObject;
struct NiCollisionObject;
struct BhkNPCollisionObject;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual BhkNPCollisionObject* IsBhkNPCollisionObject();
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

    uint32_t referenceCount;
};

struct NiCollisionObject : NiObject
{
    NiAVObject* sceneObject;
};



struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

struct hkAabb
{
    __m128 minimum;
    __m128 maximum;
};

struct BoundsAccumulator
{
    hkAabb* bounds;
};

enum TraversalResult { Continue, Stop };

void bhkNPCollisionObject_GetAabb(NiCollisionObject* collision, hkAabb* bounds);

TraversalResult BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(NiAVObject* apAVObject, const BoundsAccumulator& visitor)
{
    uint32_t index = 0;
    TraversalResult result = Continue;
    if (apAVObject)
    {
        NiCollisionObject* collision = apAVObject->collisionObject;
        if (collision && collision->IsBhkNPCollisionObject())
        {
            hkAabb bounds;
            bhkNPCollisionObject_GetAabb(collision, &bounds);
            hkAabb* combined = visitor.bounds;
            const __m128 minimum = combined->minimum;
            const __m128 maximum = combined->maximum;
            combined->minimum = _mm_min_ps(minimum, bounds.minimum);
            combined->maximum = _mm_max_ps(maximum, bounds.maximum);
        }

        if (NiNode* node = apAVObject->IsNode())
        {
            const uint32_t count = node->children.length;
            for (; index < count; ++index)
            {
                if (result == Stop)
                {
                    break;
                }
                NiAVObject* child = node->children.entries[index];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d513ff40

// @f4 0x14022b600  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_df449300 {
namespace BSVisit {
enum BSVisitControl { kContinue = 0, kStop = 1 };
}



extern hkVector4 Workshop_EditItemAABB;
extern hkVector4 Workshop_EditItemAABB_m_max_m_quad_m128_f32_0;

typedef void* (*VirtualSlotFn)(void* self);

template <int Slot>
inline void* CallVirtualSlot(void* self) {
    VirtualSlotFn* vtable = *reinterpret_cast<VirtualSlotFn**>(self);
    return vtable[Slot](self);
}

inline unsigned int NodeChildCount(NiNode* node) {
    return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(node) + 0x132);
}

inline NiAVObject* NodeChildAt(NiNode* node, unsigned int index) {
    NiAVObject** children = *reinterpret_cast<NiAVObject***>(reinterpret_cast<char*>(node) + 0x128);
    return children[index];
}

BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_df449300(NiAVObject* apAVObject, const void* visitor)
{
    unsigned int i = 0;
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    if (apAVObject != nullptr) {
        bhkNPCollisionObject* collision =
            *reinterpret_cast<bhkNPCollisionObject**>(reinterpret_cast<char*>(apAVObject) + 0x100);
        if (collision != nullptr && CallVirtualSlot<25>(collision) != nullptr) {
            hkAabb aabb;
            collision->GetAabb(aabb);
            Workshop_EditItemAABB.setMin(Workshop_EditItemAABB, aabb.m_min);
            Workshop_EditItemAABB_m_max_m_quad_m128_f32_0.setMax(Workshop_EditItemAABB_m_max_m_quad_m128_f32_0, aabb.m_max);
        }
        NiNode* node = static_cast<NiNode*>(CallVirtualSlot<4>(apAVObject));
        if (node != nullptr) {
            unsigned int count = NodeChildCount(node);
            if (count != 0) {
                do {
                    if (result == BSVisit::kStop) {
                        break;
                    }
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_df449300(NodeChildAt(node, i), visitor);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_df449300

// @f4 0x14022b6f0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Workshop_lambda_e42b014b_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = Workshop_lambda_e42b014b_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e42b014b

// @f4 0x14022b7d0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Workshop_lambda_f4853aa7_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = Workshop_lambda_f4853aa7_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7

// @f4 0x14022b8b0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25 {
// BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25: walks a scene graph depth first. Each node is handed to Workshop_lambda_c4c3ab25_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t Workshop_lambda_c4c3ab25_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = Workshop_lambda_c4c3ab25_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_c4c3ab25

// @f4 0x14022cbb0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_054c0f92 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern "C" {
    extern void MemoryManager_UpdateInitState(void* allocator, void* state);
    extern void* MemoryManager_Allocate(void* allocator, size_t bytes, unsigned int a3, unsigned int a4);
    extern char MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
}

// src: reasoned name; allocates a block of 32-byte records from the engine global allocator.
void* AllocateRecordBlock(size_t _Count)
{
    void* block = nullptr;
    if (_Count != 0) {
        if (_Count <= 0x7ffffffffffffffull) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            block = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 32, 0, 0);
        }
        if (block == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return block;
}
}   // namespace ns_std_Allocate_lambda_054c0f92

// @f4 0x14022cc20  VC/xmemory0:22
namespace ns_std_Allocate_lambda_0fbe6c20 {
// std_Allocate_lambda_0fbe6c20: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_0fbe6c20(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_0fbe6c20

// @f4 0x14022cc90  VC/xmemory0:22
namespace ns_std_Allocate_lambda_1e2e2f32 {
// std_Allocate_lambda_1e2e2f32: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_1e2e2f32(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_1e2e2f32

// @f4 0x14022cd00  VC/xmemory0:22
namespace ns_std_Allocate_lambda_8ecb0e8b {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Stored callable of a std::function over grid adjacency map nodes (24 bytes).
struct GridAdjacencyFunctionImpl {  // std::_Func_impl<...>  // src: PDB 1.10.155
    void* vtable;
    void* callable;
    void* allocator;
};

// std::_Allocate<std::_Func_impl<...>>  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

GridAdjacencyFunctionImpl* std_Allocate_lambda_8ecb0e8b(unsigned __int64 _Count, GridAdjacencyFunctionImpl*)
{
    void* block = 0;
    if (_Count != 0) {
        if (_Count > (unsigned __int64)-1 / sizeof(GridAdjacencyFunctionImpl)
            || (block = GameAllocate(_Count * sizeof(GridAdjacencyFunctionImpl))) == 0)
            std::_Xbad_alloc();
    }
    return (GridAdjacencyFunctionImpl*)block;
}
}   // namespace ns_std_Allocate_lambda_8ecb0e8b

// @f4 0x14022cd70  VC/xmemory0:22
namespace ns_std_Allocate_lambda_929d9fe2 {
// std_Allocate_lambda_929d9fe2: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_929d9fe2(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_929d9fe2

// @f4 0x14022cde0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_9656ec23 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ArrayElement
{
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates raw storage for count elements; throws bad_alloc when the size overflows or allocation fails.
ArrayElement* std_Allocate_lambda_9656ec23(size_t _Count)
{
    ArrayElement* storage = 0;
    if (_Count != 0)
    {
        if (_Count > static_cast<size_t>(-1) / sizeof(ArrayElement)
            || !(storage = static_cast<ArrayElement*>(AllocateMemory(_Count * sizeof(ArrayElement)))))
        {
            std::_Xbad_alloc();
        }
    }
    return storage;
}
}   // namespace ns_std_Allocate_lambda_9656ec23

// @f4 0x14022ce50  VC/xmemory0:22
namespace ns_std_Allocate_lambda_99b9e662 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

const size_t entrySize = 32;

inline void* AllocateEntries(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * entrySize, 0, false);
}

void* std_Allocate_lambda_99b9e662(size_t _Count)
{
    void* entries = 0;
    if (_Count)
    {
        if (_Count > static_cast<size_t>(-1) / entrySize || !(entries = AllocateEntries(_Count)))
            std::_Xbad_alloc();
    }
    return entries;
}
}   // namespace ns_std_Allocate_lambda_99b9e662

// @f4 0x14022cf30  VC/xmemory0:22
namespace ns_std_Allocate_lambda_ad2bacf6 {
// std_Allocate_lambda_ad2bacf6: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_ad2bacf6(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_ad2bacf6

// @f4 0x14022cfa0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_c29ad068 {
// std_Allocate_lambda_c29ad068: allocates room for a_count 32-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_c29ad068(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_c29ad068

// @f4 0x14022d010  VC/xmemory0:22
namespace ns_std_Allocate_lambda_e0e04721 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Element
{
    char data[16];
};

Element* std_Allocate_lambda_e0e04721(size_t _Count)
{
    Element* result = 0;
    if (_Count != 0)
    {
        if (_Count <= 0xfffffffffffffffULL)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            result = (Element*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * sizeof(Element), 0, false);
        }
        if (!result)
            std::_Xbad_alloc();
    }
    return result;
}
}   // namespace ns_std_Allocate_lambda_e0e04721

// @f4 0x14022d080  VC/xmemory0:22
namespace ns_std_Allocate_lambda_f84b8c60 {
// std_Allocate_lambda_f84b8c60: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_f84b8c60(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_f84b8c60

// @f4 0x14022d150  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_GridAdjacencyMapNode {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float real_bf800000;

extern "C" int32_t std_Callable_obj_ApplyX_GridAdjacencyMapNode(void* self, uint32_t* _V0)
{
    void* obj = TESForm_GetFormByNumericID(*_V0);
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
}   // namespace ns_std_Callable_obj_ApplyX_GridAdjacencyMapNode

// @f4 0x14022d1f0  VC/xrefwrap:431
struct LinkTable;

struct LinkEntry
{
    uint32_t id;
    uint32_t weight;
};

struct LinkVisitor
{
    const uint32_t& sourceId;
    LinkTable* const& table;

    int32_t std_Callable_obj_ApplyX_GridConnection(const LinkEntry& entry) const;
};

void PowerUtils_PowerGrid_AddEdgeToNode(LinkTable* table, uint32_t source, uint32_t destination, uint32_t weight);

int32_t LinkVisitor::std_Callable_obj_ApplyX_GridConnection(const LinkEntry& entry) const
{
    const uint32_t source = sourceId;
    const uint32_t destination = entry.id;
    const uint32_t weight = entry.weight;
    LinkTable* const links = table;
    if (source != destination)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(links, source, destination, weight);
        PowerUtils_PowerGrid_AddEdgeToNode(links, destination, source, weight);
    }
    return 1;
}

// @f4 0x14022d260  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_054c0f92 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_054c0f92;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_054c0f92(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_054c0f92;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_054c0f92

// @f4 0x14022d2e0  VC/functional:515
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0fbe6c20;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_0fbe6c20(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0fbe6c20;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}

// @f4 0x14022d4e0  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_99b9e662 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_99b9e662;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_99b9e662(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_99b9e662;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_99b9e662

// @f4 0x14022d620  VC/functional:515
namespace ns_std_Func_class_Do_alloc_lambda_c29ad068 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_c29ad068;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Do_alloc_lambda_c29ad068(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_c29ad068;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_c29ad068

// @f4 0x14022d6f0  VC/functional:515
namespace ns_std_Func_class_Reset_lambda_054c0f92 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_054c0f92;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_054c0f92(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_054c0f92;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_054c0f92

// @f4 0x14022d770  VC/functional:515
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0fbe6c20;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_0fbe6c20(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0fbe6c20;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}

// @f4 0x14022d970  VC/functional:515
namespace ns_std_Func_class_Reset_lambda_99b9e662 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_99b9e662;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_99b9e662(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_99b9e662;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_99b9e662

// @f4 0x14022dab0  VC/functional:515
namespace ns_std_Func_class_Reset_lambda_c29ad068 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_c29ad068;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_lambda_c29ad068(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_c29ad068;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_lambda_c29ad068

// @f4 0x14022db80  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_054c0f92 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_054c0f92;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_054c0f92(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_054c0f92;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_054c0f92

// @f4 0x14022dc00  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_0fbe6c20 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_0fbe6c20;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_0fbe6c20(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_0fbe6c20;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0fbe6c20

// @f4 0x14022de00  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_99b9e662 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_99b9e662;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_99b9e662(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_99b9e662;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_99b9e662

// @f4 0x14022df40  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_c29ad068 {
// Shared engine heap manager and its one-time setup guard.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
// Vtable of the callback implementation class.
extern char std_Func_impl_vftable_lambda_c29ad068;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint64_t size, unsigned int flags, bool zeroed);

// Stores a new callback implementation holding a copy of the capture.
void std_Func_class_Reset_alloc_lambda_c29ad068(CallbackOwner* owner, const CallbackCapture* _Val)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    CallbackImpl* impl = static_cast<CallbackImpl*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &std_Func_impl_vftable_lambda_c29ad068;
    impl->field_08 = _Val->field_00;
    impl->field_10 = _Val->field_08;
    owner->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_c29ad068

// @f4 0x14022e010  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_Workshop {
// isCollisionEnabled_2_hknpShapeCastQuery_Workshop: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class hknpCollisionFilter
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool isCollisionEnabled_2_hknpShapeCastQuery_Workshop(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    hknpCollisionFilter* target;
    MessageKey key;
    uint8_t deleteThisReferencedObject[0x8];
    void* extra;
};

bool Sender::isCollisionEnabled_2_hknpShapeCastQuery_Workshop(const MessageData& queryShapeInfo, void* targetShape, const MessageKey& targetShapeFilterData, const MessageData& targetShapeInfo, bool queryAndTargetSwapped)
{
    if (target)
    {
        Message shapeFilterInputA(key, queryShapeInfo, extra);
        Message shapeFilterInputB(targetShapeFilterData, targetShapeInfo, targetShape);
        if (!target->unknown028(2, !queryAndTargetSwapped, &shapeFilterInputA, &shapeFilterInputB))
            return false;
    }
    return true;
}
}   // namespace ns_isCollisionEnabled_2_hknpShapeCastQuery_Workshop

// @f4 0x14022e0f0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:72
namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_Workshop {
struct Object;
struct Localm78;
struct Arg1;
struct Arg3;
struct Arg4;
class hknpCollisionFilter;

struct Object
{
	hknpCollisionFilter* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
	unsigned __int64 u10;
	char pad18[0x8];
	unsigned __int64 u20;
};

struct Localm78
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned short u38;
	char pad3a[0x2];
	unsigned int u3c;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned int u60;
	char pad64[0x4];
	unsigned __int64 u68;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

struct Arg3
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};

struct Arg4
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
};

class hknpCollisionFilter
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void filterBodyPairs();
	virtual unsigned char V5(unsigned int, unsigned char, void*, void*);
};

unsigned char isCollisionEnabled_4_hknpClosestPointsQuery_Workshop(Object* query, Arg1* queryShapeInfo, unsigned __int64 targetShape, Arg3* targetShapeFilterData, Arg4* targetShapeInfo, unsigned char queryAndTargetSwapped)
{
	Localm78 shapeFilterInputB;
	hknpCollisionFilter* v0 = query->p0;
	if (v0)
	{
	shapeFilterInputB.u38 = (unsigned short)query->u8;
	shapeFilterInputB.u3c = query->uc;
	shapeFilterInputB.u40 = query->u10;
	shapeFilterInputB.u48 = queryShapeInfo->u0;
	shapeFilterInputB.u50 = queryShapeInfo->u8;
	shapeFilterInputB.u58 = queryShapeInfo->u10;
	shapeFilterInputB.u60 = queryShapeInfo->u18;
	shapeFilterInputB.u68 = query->u20;
	shapeFilterInputB.u0 = (unsigned short)targetShapeFilterData->u0;
	shapeFilterInputB.u4 = targetShapeFilterData->u4;
	shapeFilterInputB.u8 = targetShapeFilterData->u8;
	shapeFilterInputB.u10 = targetShapeInfo->u0;
	shapeFilterInputB.u18 = targetShapeInfo->u8;
	shapeFilterInputB.u20 = targetShapeInfo->u10;
	shapeFilterInputB.u28 = targetShapeInfo->u18;
	shapeFilterInputB.u30 = targetShape;
	unsigned char r0 = v0->V5(4, !(unsigned char)queryAndTargetSwapped, &shapeFilterInputB.u38, &shapeFilterInputB);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_isCollisionEnabled_4_hknpClosestPointsQuery_Workshop

// @f4 0x14022e1e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
struct CollisionContext;
struct CollisionBody;
struct CollisionInput;
struct ShapeKeyPath;
struct ShapeTagCodec;
struct HitCollector;
struct ContactCollector;

void hknpCompressedMeshShape_castShapeImpl(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  bool swapped, HitCollector* hits, ContactCollector* contacts);

void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop(const CollisionContext* context, const CollisionInput* input,
                  const CollisionBody* queryBody, const CollisionBody* targetBody,
                  const ShapeKeyPath* queryPath, const ShapeKeyPath* targetPath,
                  const ShapeTagCodec* tagCodec, bool swapped, HitCollector* hits,
                  ContactCollector* contacts)
{
    hknpCompressedMeshShape_castShapeImpl(context, input, queryBody, targetBody, queryPath, targetPath,
                  swapped, hits, contacts);
}

// @f4 0x14022e230  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpDynamicCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpDynamicCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x14022e280  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void* hknpExternMeshShape_castShapeImpl(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, bool a7, void* a8, void* a9);

// Forwards to the full form, dropping the seventh argument.
void* hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop(void* queryContext, void* query, void* queryShapeInfo, void* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* unused, bool queryAndTargetSwapped, void* collector, void* startCollector)
{
    return hknpExternMeshShape_castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}

// @f4 0x14022e2d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpHeightFieldShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpHeightFieldShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x14022e320  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:771
void hknpStaticCompoundShape_castShapeImpl(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint8_t flag, uint64_t result, uint64_t limit);

void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop(void* object, void* context, void* source, void* destination, uint64_t value, uint64_t count, uint64_t reserved, uint8_t flag, uint64_t result, uint64_t limit)
{
    hknpStaticCompoundShape_castShapeImpl(object, context, source, destination, value, count, flag, result, limit);
}

// @f4 0x14022e370  Havok/common/base/container/array/hkArrayUtil.inl:15
void hknpBodyCinfo_ctor(uint64_t);

void hkArrayUtil_construct_hknpBodyCinfo(int64_t t,uint32_t n)

{

  uint64_t value1;

  if (0 < (int)n) {

    value1 = (uint64_t)n;

    do {

      if (t != 0) {

        hknpBodyCinfo_ctor((uint64_t)(t));

      }

      t = t + 0x60;

      value1 = value1 - 1;

    } while (value1 != 0);

  }

  return;

}

// @f4 0x14022e550  Havok/common/base/container/array/hkArrayUtil.inl:66

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct LocalHkRefPtr {
    // Drops the reference.
    ~LocalHkRefPtr()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement {
    uint8_t unk00[0x50];
    LocalHkRefPtr object;
    uint8_t unk58[0x28];
};

// src: reasoned name (destroys count elements, last first, as hkArrayUtil does)
void DestructHavokElements(HavokReferenceElement* elements, int count)
{
    for (int i = count - 1; i >= 0; --i)
        elements[i].~HavokReferenceElement();
}

// @f4 0x14022e910  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_Workshop(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Workshop(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop

// @f4 0x14022ea90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=(const hknpQueryFilterData& rhs) {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToConvex(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf targetToQuery;
    targetToQuery.setInverse(*queryToTarget);

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpCompressedMeshShapeUtil_getClosestPointsToConvex(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop

// @f4 0x14022ec10  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=(const hknpQueryFilterData& rhs) {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpDynamicCompoundShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf targetToQuery;
    targetToQuery.setInverse(*queryToTarget);

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpDynamicCompoundShape_getClosestPointsImpl(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop

// @f4 0x14022ed90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=(const hknpQueryFilterData& rhs) {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpExternMeshShapeUtil_getClosestPointsToConvex(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf targetToQuery;
    targetToQuery.setInverse(*queryToTarget);

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpExternMeshShapeUtil_getClosestPointsToConvex(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop

// @f4 0x14022ef10  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData // src: reasoned
{
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=( const hknpQueryFilterData& rhs )
    {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery // src: reasoned
{
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpHeightFieldShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse( *queryToTarget );

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpHeightFieldShape_getClosestPointsImpl(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop

// @f4 0x14022f090  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData // src: reasoned
{
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=( const hknpQueryFilterData& rhs )
    {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery // src: reasoned
{
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpStaticCompoundShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

class hknpTriangleShape;
struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse( *queryToTarget );

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpStaticCompoundShape_getClosestPointsImpl(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop

// @f4 0x14022f210  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=(const hknpQueryFilterData& rhs) {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpClosestPointFuncs_externMeshVsShape_Workshop(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf targetToQuery;
    targetToQuery.setInverse(*queryToTarget);

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpClosestPointFuncs_externMeshVsShape_Workshop(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop

// @f4 0x14022f390  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}



struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionQueryContext;

struct hknpQueryFilterData // src: reasoned
{
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData& operator=( const hknpQueryFilterData& rhs )
    {
        m_materialId = rhs.m_materialId;
        m_collisionFilterInfo = rhs.m_collisionFilterInfo;
        m_userData = rhs.m_userData;
        return *this;
    }
};

struct hknpClosestPointsQuery // src: reasoned
{
    uint64_t m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t userData;
    const hknpShape* m_shape;
    uint64_t transformPtr;
    uint64_t m_body;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = g_vectorfConstants_34_m128_f32_0;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
    hknpCollisionQueryContext* context,
    const hknpClosestPointsQuery* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpQueryFilterData* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    hknpTriangleShape* targetDataA;
    hknpTriangleShape* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop(
        const hknpClosestPointsQuery* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpQueryFilterData* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop(
    const hknpClosestPointsQuery* query,
    const hknpShapeQueryInfo* queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData* targetShapeFilterData,
    const hknpShapeQueryInfo* targetShapeInfo,
    const hkTransformf* queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf targetToQuery;
    targetToQuery.setInverse( *queryToTarget );

    hknpClosestPointsQuery flippedQuery = *query;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData = *targetShapeFilterData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
        this,
        &flippedQuery,
        targetShapeInfo,
        query->m_shape,
        &query->m_filterData,
        queryShapeInfo,
        &targetToQuery,
        !queryAndTargetSwapped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop

// @f4 0x14022f6a0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpShapeInstance {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadBlockAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    char* end;
};

extern void* hkLifoAllocator_allocateFromNewSlab(ThreadBlockAllocator* allocator, int bytes);

// src: reasoned name; allocates 128-byte blocks from thread-local scratch storage.
void* AllocateThreadScratchBlocks(int n)
{
    ThreadBlockAllocator* allocator = static_cast<ThreadBlockAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (n * 128 + 127) & ~127;
    char* memory = allocator->top;
    char* next = memory + bytes;
    if (bytes <= allocator->smallAllocationLimit && next <= allocator->end) {
        allocator->top = next;
        return memory;
    }
    return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
}
}   // namespace ns_hkAllocateStack_hknpShapeInstance

// @f4 0x14022f6f0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkAabb {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct hkAabb {
    uint64_t d[4];
};

hkAabb* hkAllocateStack_hkAabb(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkAabb)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkAabb*)cur;
    }
    return (hkAabb*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkAabb

// @f4 0x14022f740  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpShapeInstance {
struct hkLifoAllocator
{
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int dwTlsIndex);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* ptr, int size);

void hkDeallocateStack_hknpShapeInstance(void* ptr, int n)
{
    int numBytes = n * 128;
    int rounded = (numBytes + 127) & ~127;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (rounded + 15) & 0xfffffff0;
    if (rounded > alloc->m_slabSize || (char*)ptr + size != alloc->m_cur || alloc->m_firstNonLifoEnd == ptr)
        hkLifoAllocator_slowBlockFree(alloc, ptr, size);
    else
        alloc->m_cur = ptr;
}
}   // namespace ns_hkDeallocateStack_hknpShapeInstance

// @f4 0x14022f7b0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkAabb {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkAabb>(hkAabb* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkAabb)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkAabb

// @f4 0x140230790  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_1_Workshop {
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>.
// src: PC_PDB_2019 0x140230790
static const int UNWRAP = 1;
void unwrapLodShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_1_Workshop

// @f4 0x140230a60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_2_Workshop {
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>.
// src: PC_PDB_2019 0x140230a60
void unwrapLodShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2((int)updatedQuery.m_levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_closestPointsFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_2_Workshop

// @f4 0x140230d90  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:276
namespace ns_unwrapLodShapeClosestPointsFunc_0_Workshop {
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>.
// src: PC_PDB_2019 0x140230d90
static const int UNWRAP = 0;
void unwrapLodShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lod = hkMath::min2((int)updatedQuery.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_unwrapLodShapeClosestPointsFunc_0_Workshop

// @f4 0x140231060  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:308
namespace ns_unwrapLodShapeShapeCastFunc_1_Workshop {
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo* source)
    {
        m_body = source->m_body;
        m_rootShape = source->m_rootShape;
        m_parentShape = source->m_parentShape;
        m_shapeKeyPath = source->m_shapeKeyPath;
        m_shapeToWorld = source->m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source->m_shapeIsScaled;
        m_shapeScaleMode = source->m_shapeScaleMode;
        m_shapeScale = source->m_shapeScale;
        m_shapeScaleOffset = source->m_shapeScaleOffset;
        m_shapeConvexRadius = source->m_shapeConvexRadius;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<1>.
// src: PDB 1.10.155 0x140828ed0
void unwrapLodShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(&queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(&targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = &updatedTargetShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector,
        startCollector);
}
}   // namespace ns_unwrapLodShapeShapeCastFunc_1_Workshop

// @f4 0x140231360  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:308
namespace ns_unwrapLodShapeShapeCastFunc_2_Workshop {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpShapeKeyMask;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpWorld;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

struct hknpShapeType { enum Enum { NUM_SHAPE_TYPES = 20 }; };
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T> struct hknpSparseCompactMap
{
    unsigned m_secondaryKeyMask;
    unsigned m_sencondaryKeyBits;
    hkArray<T> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    unsigned m_key;
    int m_size;

    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}

    unsigned makeKey(unsigned subkey, int sizeInBits) const
    {
        const int newSize = m_size + sizeInBits;
        const unsigned suffix = ((subkey + 1) << (sizeof(m_key) * 8 - newSize)) - 1;
        return (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | suffix;
    }

    void appendSubKey(unsigned subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled;
    hkPadSpu<unsigned> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    explicit hknpShapeQueryInfo(const hknpShapeQueryInfo* source)
    {
        setFromInfo(*source);
    }

    void setFromInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
    }
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo { float m_maxDistance; float m_maxShrink; };
    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    const hknpShape* m_shapes[8];

    const hknpShape* resolveLod(int level, hknpShapeQueryInfo* info) const
    {
        level = hkMath::min2(level, m_numLevelsOfDetail - 1);
        info->m_shapeKeyPath.appendSubKey(level, m_numShapeKeyBits);
        return m_shapes[level];
    }
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void ShapeCast(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
    const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
typedef void ClosestPoints(hknpCollisionQueryContext*, const struct hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType { NUM_BASE_TYPES = 11 };
    template<class F> struct DispatchTable
    {
        F m_dispatchTable[NUM_BASE_TYPES][NUM_BASE_TYPES];
        F getFunction(BaseType queryType, BaseType targetType) const
        {
            return m_dispatchTable[queryType][targetType];
        }
    };
    BaseType getBaseShapeType(hknpShapeType::Enum shapeType) const { return m_baseTypeMap[shapeType]; }
    BaseType m_baseTypeMap[hknpShapeType::NUM_SHAPE_TYPES];
    DispatchTable<ClosestPoints*> m_closestPointsDispatchTable;
    DispatchTable<ShapeCast*> m_shapeCastDispatchTable;
};

namespace {
template<hknpCollisionQueryType::Enum queryType, class Query>
inline bool _isCollisionEnabled(const Query& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, bool queryAndTargetSwapped)
{
    if (query.m_filter.val())
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData = query.m_filterData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = query.m_shape;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData = targetShapeFilterData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = targetShape;
        if (!query.m_filter->isCollisionEnabled(queryType, !queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
            return false;
    }

    return true;
}

inline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCast*>& table,
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    if (!_isCollisionEnabled<hknpCollisionQueryType::SHAPE_CAST>(query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped))
        return;
    hknpCollisionQueryDispatcherBase::BaseType queryType = queryContext->m_dispatcher->getBaseShapeType(query.m_shape->getType());
    hknpCollisionQueryDispatcherBase::BaseType targetType = queryContext->m_dispatcher->getBaseShapeType(targetShape->getType());
    table.getFunction(queryType, targetType)(queryContext, query, queryShapeInfo, targetShape,
        targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template<int mode> void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&,
    const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
    const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x140231360
template<> void unwrapLodShapeShapeCastFunc<2>(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery(query);
    hknpShapeQueryInfo updatedQueryShapeInfo(&queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(&targetShapeInfo);
    updatedQuery.m_shape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val())->resolveLod(
        updatedQuery.m_levelOfDetail, &updatedQueryShapeInfo);
    targetShape = static_cast<const hknpLodShape*>(targetShape)->resolveLod(query.m_levelOfDetail, &updatedTargetShapeInfo);

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;
    const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCast*>& table = dispatcher->m_shapeCastDispatchTable;
    _dispatchShapeCastQuery(table, queryContext, updatedQuery, updatedQueryShapeInfo, targetShape,
        targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
}   // namespace ns_unwrapLodShapeShapeCastFunc_2_Workshop

// @f4 0x1402319f0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_1_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1402319f0
template <>
void unwrapMaskedShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_1_Workshop

// @f4 0x140231c80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:212
namespace ns_unwrapMaskedShapeClosestPointsFunc_2_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x140231c80
template <>
void unwrapMaskedShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapMaskedShapeClosestPointsFunc_2_Workshop

// @f4 0x140232190  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:244
namespace ns_unwrapMaskedShapeShapeCastFunc_1_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x140232190
template <>
void unwrapMaskedShapeShapeCastFunc<1>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                       bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;

    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, updatedQuery,
                            updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                            queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace ns_unwrapMaskedShapeShapeCastFunc_1_Workshop

// @f4 0x140232440  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:244
namespace ns_unwrapMaskedShapeShapeCastFunc_2_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x140232440
template <>
void unwrapMaskedShapeShapeCastFunc<2>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                       bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(updatedQuery.m_shape.val());
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, updatedQuery,
                            updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                            queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace ns_unwrapMaskedShapeShapeCastFunc_2_Workshop

// @f4 0x1402329b0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1402329b0
template <>
void unwrapScaledConvexShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_1_Workshop

// @f4 0x140232c70  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:354
namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x140232c70
template <>
void unwrapScaledConvexShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledQueryShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_childShape;
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledTargetShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector);
}
}
}   // namespace ns_unwrapScaledConvexShapeClosestPointsFunc_2_Workshop

// @f4 0x140233250  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:389
namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x140233250
template <>
void unwrapScaledConvexShapeShapeCastFunc<1>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledShape->m_convexRadius;
    if (!scaledShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledShape->m_translation;
    }
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace ns_unwrapScaledConvexShapeShapeCastFunc_1_Workshop

// @f4 0x140233540  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:389
namespace ns_unwrapScaledConvexShapeShapeCastFunc_2_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };


class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_SHAPE_CAST = 2, QUERY_GET_CLOSEST_POINTS = 4 }; }


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};


struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
    DispatchTable<ShapeCastFunc> m_shapeCastDispatchTable;
};

// A convex shape drawn with a non-uniform scale and an offset.
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                             hknpCollisionQueryCollector* startCollector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_SHAPE_CAST,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template <int SCALED_SIDE>
void unwrapScaledConvexShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PC_PDB_2019 0x140233540
template <>
void unwrapScaledConvexShapeShapeCastFunc<2>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    const hknpScaledConvexShapeBase* scaledTargetShape = static_cast<const hknpScaledConvexShapeBase*>(targetShape);
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo queryShapeInfoWithScale(queryShapeInfo);
    hknpShapeQueryInfo targetShapeInfoWithScale(targetShapeInfo);
    const hknpScaledConvexShapeBase* scaledQueryShape = static_cast<const hknpScaledConvexShapeBase*>(updatedQuery.m_shape.val());
    queryShapeInfoWithScale.m_shapeConvexRadius = scaledQueryShape->m_convexRadius;
    if (!scaledQueryShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        queryShapeInfoWithScale.m_shapeIsScaled = 1;
        queryShapeInfoWithScale.m_shapeScale = scaledQueryShape->m_scale;
        queryShapeInfoWithScale.m_shapeScaleOffset = scaledQueryShape->m_translation;
    }
    updatedQuery.m_shape = scaledQueryShape->m_childShape;
    targetShapeInfoWithScale.m_shapeConvexRadius = scaledTargetShape->m_convexRadius;
    if (!scaledTargetShape->m_scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
    {
        targetShapeInfoWithScale.m_shapeIsScaled = 1;
        targetShapeInfoWithScale.m_shapeScale = scaledTargetShape->m_scale;
        targetShapeInfoWithScale.m_shapeScaleOffset = scaledTargetShape->m_translation;
    }
    _dispatchShapeCastQuery(queryContext->m_dispatcher->m_shapeCastDispatchTable, queryContext, updatedQuery, queryShapeInfoWithScale,
        scaledTargetShape->m_childShape, targetShapeFilterData, targetShapeInfoWithScale, queryToTarget,
        queryAndTargetSwapped, collector, startCollector);
}
}
}   // namespace ns_unwrapScaledConvexShapeShapeCastFunc_2_Workshop

// @f4 0x140233bc0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSLocation_ctor_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BGSLocation_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BGSLocation_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSLocation_ctor_Workshop

// @f4 0x140233bf0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESObjectREFR_ctor_uint {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESObjectREFR_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESObjectREFR_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140233c60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESObjectREFR_ctor_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESObjectREFR_ctor_Workshop();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESObjectREFR_ctor_Workshop()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESObjectREFR_ctor_Workshop

// @f4 0x140233c90  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_ctor

// @f4 0x140233cc0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_ctor {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_BSTTuple_TESForm_unsigned_int_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140233d30  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_PowerUtils_GridConnection_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_PowerUtils_GridConnection_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_PowerUtils_GridConnection_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_PowerUtils_GridConnection_ctor

// @f4 0x140233d60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_Workshop();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_Workshop()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_Workshop

// @f4 0x140233d90  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager

// @f4 0x140233dc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x140233df0  bscore/BSTArray.inl:43
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_ctor

// @f4 0x140233e10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BuildableAreaEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BuildableAreaEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BuildableAreaEvent

// @f4 0x140233e30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ItemDestroyedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ItemDestroyedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ItemDestroyedEvent

// @f4 0x140233e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ItemGrabbedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ItemGrabbedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ItemGrabbedEvent

// @f4 0x140233e70  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140233e90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ItemPlacedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ItemPlacedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ItemPlacedEvent

// @f4 0x140233eb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ItemRepairedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ItemRepairedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ItemRepairedEvent

// @f4 0x140233ed0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ItemScrappedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ItemScrappedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ItemScrappedEvent

// @f4 0x140233ef0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140233f10  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PlacementStatusEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PlacementStatusEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlacementStatusEvent

// @f4 0x140233f30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140233f50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140233f70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_WorkshopModeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_WorkshopModeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_WorkshopModeEvent

// @f4 0x140233f90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_Workshop();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_Workshop()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_Workshop

// @f4 0x140233fc0  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_uint {
class ScrapHeap;


// src: PDB 1.10.155
struct BSTArrayAllocatorFunctor_BSScrapArrayAllocator
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, BSTArrayAllocatorFunctor_BSScrapArrayAllocator* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTArray_TESObjectREFR_BSScrapArrayAllocator
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<TESObjectREFR *,BSScrapArrayAllocator>::BSTArray<TESObjectREFR *,BSScrapArrayAllocator>  // src: PDB 1.10.155
BSTArray_TESObjectREFR_BSScrapArrayAllocator* BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_uint(BSTArray_TESObjectREFR_BSScrapArrayAllocator* this_, unsigned int aiReserveSize)
{
    this_->allocator.heap = nullptr;
    this_->allocator.data = nullptr;
    this_->allocator.capacity = 0;
    BSTArrayBase_ctor(&this_->base);
    BSTArrayAllocatorFunctor_BSScrapArrayAllocator arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, aiReserveSize, 8);
    return this_;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_uint

// @f4 0x140234030  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_Workshop();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_Workshop()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_ctor_Workshop

// @f4 0x140234060  bscore/BSTArray.inl:43
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_ctor

// @f4 0x140234080  bscore/BSTArray.inl:43
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_ctor_Workshop

// @f4 0x1402340a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_hknpShape_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_ctor

// @f4 0x1402340c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTTuple3_TESObjectREFR {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTTuple3_TESObjectREFR(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTTuple3_TESObjectREFR

// @f4 0x1402340e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x140234110  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_Workshop {
struct ArrayEntry
{
    void* key;
    void* value;
};


struct BSTArrayCount
{
    uint32_t count;
};


struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    EntryArray* BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_Workshop(uint32_t capacity);
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayCount* count);
bool BSTArrayBase_InitialReserve(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

EntryArray* EntryArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_Workshop(uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    BSTArrayBase_InitialReserve(&count, &reserve, aiReserveSize, sizeof(ArrayEntry));
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_Workshop

// @f4 0x140234170  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 16);
    return storage;
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402341e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_ctor

// @f4 0x140234210  bscore/BSTArray.inl:43
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_ctor

// @f4 0x140234230  bscore/BSTArray.inl:43
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_ctor

// @f4 0x140234250  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPointerHandle_Workshop {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BSPointerHandle_Workshop();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BSPointerHandle_Workshop()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandle_Workshop

// @f4 0x140234280  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BSPointerHandleSmartPointer();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BSPointerHandleSmartPointer()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer

// @f4 0x1402342b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_Workshop {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmartPointer_Workshop(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_Workshop

// @f4 0x140234680  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_TESObjectREFR_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_TESObjectREFR_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_TESObjectREFR_uint

// @f4 0x1402346d0  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_TESObjectREFR_uint {
struct ArenaAllocator
{
    void* arena;
};

struct TableStorage
{
    uint64_t allocationWord00;
    uint64_t allocationWord08;
    uint64_t allocationWord10;
    uint64_t allocationWord18;
    uint64_t allocationWord20;
    uint64_t allocationWord28;
    void* firstEntry;
    uint64_t storageWord38;
    uint64_t storageWord40;
    uint64_t storageWord48;
    uint64_t storageWord50;
    uint64_t storageWord58;
    uint64_t storageWord60;
    uint32_t entryCount;
};

struct ArenaTable
{
    ArenaAllocator allocator;
    uint32_t entryCount;
    uint32_t bucketShift;
    TableStorage* storage;
    void* lastEntry;
};

ArenaAllocator* BSTObjectArenaScrapAllocBase_ctor(ArenaAllocator* allocator);
TableStorage* BSTObjectArenaScrapAlloc_Allocate(ArenaAllocator* allocator, uint32_t size);

ArenaTable* BSTBTreePolicy_ctor_TESObjectREFR_uint(ArenaTable* table)
{
    BSTObjectArenaScrapAllocBase_ctor(&table->allocator);
    table->bucketShift = 6;
    table->entryCount = 0;
    table->storage = 0;
    table->lastEntry = 0;
    TableStorage* storage = BSTObjectArenaScrapAlloc_Allocate(&table->allocator, 128);
    storage->entryCount = 0;
    storage->firstEntry = 0;
    table->storage = storage;
    return table;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESObjectREFR_uint

// @f4 0x1402347b0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_BuildableAreaEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234820  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_ItemDestroyedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234890  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_ItemGrabbedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234900  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_ItemMovedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234970  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_ItemPlacedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1402349e0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_ItemRepairedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234a50  bscore/bstevent.h:126
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_ctor {
extern "C" void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern "C" void* BSTArrayBase_ctor(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock() : owningThread(0), lockCount(0) {}
};

struct SinkArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTEventSource {
    EventLock lock;
    SinkArray sinks;
    SinkArray addBuffer;
    SinkArray removeBuffer;
    bool notifying;

    BSTEventSource();
};

BSTEventSource::BSTEventSource() {
    notifying = false;
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_ctor

// @f4 0x140234ac0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_PickRefUpdateEvent_ctor {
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
EventSourceState* BSTEventSource_PickRefUpdateEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234b30  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_PlacementStatusEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234ba0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PowerOffEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_PowerOffEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c10  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_PowerOnEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_PowerOnEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c80  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_ctor {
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
EventSourceState* BSTEventSource_Workshop_WorkshopModeEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234d50  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_TESObjectREFR_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint {
struct PooledBlock {
    char pad00[0x30];
    PooledBlock* next; // 30
    char pad38[0x30];
    uint32_t used;     // 68
};

struct PooledBlockAllocator {
    char pad00[8];
    uint32_t blockCount;   // 08
    uint32_t growShift;    // 0c
    PooledBlock* current;  // 10
    PooledBlock* freeList; // 18
};

void BSTObjectArenaScrapAllocBase_ctor(PooledBlockAllocator* allocator);
PooledBlock* BSTObjectArenaScrapAlloc_Allocate(PooledBlockAllocator* allocator, uint32_t size);

// src: reasoned name (sets up the allocator and its first empty block)
PooledBlockAllocator* InitPooledBlockAllocator(PooledBlockAllocator* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->growShift = 6;
    allocator->blockCount = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace ns_BSTHashMapBase_ctor_TESObjectREFR_BSTBTreePolicy_BSTScrapSet_Entry_BSTObjectArenaScrapAlloc_128_0_uint

// @f4 0x140234dc0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor_Workshop

// @f4 0x140234e00  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140234e40  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_PowerUtils {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_PowerUtils(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_PowerUtils

// @f4 0x140234e80  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1402350a0  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_TESObjectREFR_ctor_uint {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_TESObjectREFR_ctor_uint(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ctor_uint

// @f4 0x140235140  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_unsigned_int_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_unsigned_int_4_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_unsigned_int_4_ctor

// @f4 0x1402359f0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpShapeInstance_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
struct hknpShapeInstance {
    uint8_t data[0x80];  // src: reasoned (the size the code uses)
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeInstance>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpShapeInstance>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hknpShapeInstance_ctor

// @f4 0x140235a70  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkAabb_ctor {
// Lifo allocator state.  src: PDB 1.10.155
struct hkLifoAllocator
{
    char  pad0[0x10];
    int   m_slabSize;  // +0x10
    char  pad14[4];
    char* m_cur;       // +0x18
    char* m_end;       // +0x20
};


// Local array with inline storage from the thread's lifo allocator.  src: PDB 1.10.155
struct hkLocalArray_hkAabb
{
    hkAabb* m_data;          // +0x00
    int     m_size;          // +0x08
    int     m_capacityAndFlags; // +0x0c
    hkAabb* m_localMemory;   // +0x10
    int     m_initialCapacity; // +0x18

    hkLocalArray_hkAabb* hkLocalArray_hkAabb_ctor(int capacity);
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID  src: PDB 1.10.155
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);

hkAabb* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int sizeInBytes, char* current);  // allocateFromNewSlab  src: PDB 1.10.155

hkLocalArray_hkAabb* hkLocalArray_hkAabb::hkLocalArray_hkAabb_ctor(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = nullptr;
    m_size = 0;

    hkAabb* current = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        current = (hkAabb*)allocator->m_cur;
        int sizeInBytes = (32 * capacity + 127) & 0xFFFFFF80;
        char* newCurrent = (char*)current + sizeInBytes;
        if (sizeInBytes > allocator->m_slabSize || newCurrent > allocator->m_end)
            current = hkLifoAllocator_allocateFromNewSlab(allocator, sizeInBytes, newCurrent);
        else
            allocator->m_cur = newCurrent;
    }
    m_data = current;
    m_localMemory = current;
    m_capacityAndFlags = capacity | 0x80000000;
    return this;
}
}   // namespace ns_hkLocalArray_hkAabb_ctor

// @f4 0x140235ba0  shared/misc/Workshop.cpp:5353
namespace ns_Workshop_CheckBuildRadiusCollector_ctor {
class TESObjectREFR;
struct CheckBuildRadiusCollector;

struct CheckBuildRadiusCollector
{
    void* __restrict m0; // +0x0
    int m_hints; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m_hit_m_fraction; // +0x40
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId; // +0x48
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m_hit_m_queryBodyInfo_m_shapeKey; // +0x50
    int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x54
    void* m_hit_m_queryBodyInfo_m_shapeUserData; // +0x58
    int m_hit_m_hitBodyInfo_m_bodyId; // +0x60
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId; // +0x64
    uint8_t pad66[0x2];
    unsigned int m_hit_m_hitBodyInfo_m_shapeKey; // +0x68
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0x6c
    void* m_hit_m_hitBodyInfo_m_shapeUserData; // +0x70
    void* __restrict m78; // +0x78
    unsigned char m_hasHit; // +0x80
    uint8_t pad81[0xf];
    void* pIgnoreRef; // +0x90
    void* pPhysicsWorld; // +0x98
};


extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char Workshop_CheckBuildRadiusCollector_vftable[];

CheckBuildRadiusCollector* Workshop_CheckBuildRadiusCollector_ctor(CheckBuildRadiusCollector* apArg1, void* arWorld, void* apIgnoreRef)
{
    apArg1->m0 = hknpCollisionQueryCollector_vftable;
    apArg1->m_hints = 0;
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    apArg1->m0 = hknpClosestHitCollector_vftable;
    apArg1->m78 = 0;
    (&apArg1->m_hit_m_fraction)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m_hit_m_queryBodyInfo_m_bodyId)[0] = 0x7fffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeKey = 0xffffffff;
    (&apArg1->m_hit_m_queryBodyInfo_m_shapeMaterialId)[0] = 0xffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_queryBodyInfo_m_shapeUserData = 0;
    apArg1->m_hit_m_hitBodyInfo_m_bodyId = 0x7fffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeKey = 0xffffffff;
    (&apArg1->m_hit_m_hitBodyInfo_m_shapeMaterialId)[0] = 0xffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_hitBodyInfo_m_shapeUserData = 0;
    apArg1->m10 = g_vectorfConstants_34_m128_f32_0;
    (&apArg1->m78)[0] = 0;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m_hit_m_fraction)[0] = 0x7f7fffee;
    apArg1->m30 = _mm_setzero_ps();
    (&apArg1->m_hit_m_queryBodyInfo_m_bodyId)[0] = 0x7fffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeKey = 0xffffffff;
    (&apArg1->m_hit_m_queryBodyInfo_m_shapeMaterialId)[0] = 0xffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_queryBodyInfo_m_shapeUserData = 0;
    apArg1->m_hit_m_hitBodyInfo_m_bodyId = 0x7fffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeKey = 0xffffffff;
    (&apArg1->m_hit_m_hitBodyInfo_m_shapeMaterialId)[0] = 0xffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_hitBodyInfo_m_shapeUserData = 0;
    apArg1->m_hasHit = 0;
    (&apArg1->m_hints)[0] |= 1;
    apArg1->pIgnoreRef = apIgnoreRef;
    (&apArg1->m0)[0] = Workshop_CheckBuildRadiusCollector_vftable;
    (&apArg1->pPhysicsWorld)[0] = arWorld;
    return apArg1;
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_ctor
