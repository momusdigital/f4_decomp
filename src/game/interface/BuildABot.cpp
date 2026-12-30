// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include "BSTArray_inst.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <utility>
#include "shared/ArenaPage.h"
#include "shared/ArrayCount.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/Counts.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/Page.h"
#include "shared/PointerBlockPool.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/ScatterTable.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/Part.h"
#include "shared/TESDataHandler.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiExtraData.h"
#include "BSExtraData.h"
#include "BSTSingletonImplicit.h"
#include "shared/PointerList.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BSDataBufferHeapAllocator.h"
#include "shared/BSTDataBuffer.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "TESFileContainer.h"
#include "types/ScrapHeap.h"
#include "types/InputEvent.h"
#include "types/MouseMoveEvent.h"
#include "types/BGSKeyword.h"
#include "types/BSGeometry.h"
#include "NiObjectNET.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TBO_InstanceData.h"
#include "types/INSTANCE_FILTER.h"
#include "types/EquippedItemData.h"
#include "types/BGSEquipSlot.h"
#include "types/BSShaderUtil.h"
#include "types/BSFixedStringCS.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/TESModel.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESRace.h"
#include "types/BSFadeNode.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x1409e6d70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BuildABot_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BuildABot_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BuildABot_lambda_3917b636_operator_call

// @f4 0x1409e6dc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BuildABot_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BuildABot_lambda_4b841932_operator_call

// @f4 0x1409e6e10  game/interface/BuildABot.cpp:559
namespace ns_BuildABot_QEnabled {
extern uint8_t BuildABot_bEnabled;

uint32_t BuildABot_QEnabled()
{
    return BuildABot_bEnabled;
}
}   // namespace ns_BuildABot_QEnabled

// @f4 0x1409e7950  game/interface/BuildABot.cpp:547
namespace ns_BuildABot_SetBuildRobot {
extern uint32_t BuildABot_hBuildRobot;  // the stored value

// src: reasoned name. Stores the value in BuildABot_hBuildRobot.
void BuildABot_SetBuildRobot(const uint32_t* ahBuildRobot)
{
    BuildABot_hBuildRobot = *ahBuildRobot;
}
}   // namespace ns_BuildABot_SetBuildRobot

// @f4 0x1409e7960  game/interface/BuildABot.cpp:549
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int BSUntypedPointerHandle_21_5_hNull;
    extern int BuildABot_hBuildRobot;
}

bool BuildABot_HasBuildRobot()
{
    return BuildABot_hBuildRobot != BSUntypedPointerHandle_21_5_hNull;
}

// @f4 0x1409e7980  game/interface/BuildABot.cpp:548
namespace ns_BuildABot_QBuildRobot {
// src: reasoned name. The fields this function touches.
struct Record {
    uint32_t value;  // 0
};

extern uint32_t BuildABot_hBuildRobot;  // the default value

// src: reasoned name. Takes the default value from BuildABot_hBuildRobot and returns the record (a constructor, written out).
Record* BuildABot_QBuildRobot(Record* record)
{
    record->value = BuildABot_hBuildRobot;
    return record;
}
}   // namespace ns_BuildABot_QBuildRobot

// @f4 0x1409e7eb0  game/interface/BuildABot.cpp:2596
namespace ns_BuildABot_HandleActorCastPermanentMagicEvent {
extern bool BuildABot_QueuedPreviewMod;      // set while the tracked id is not the current one
extern uint32_t BuildABot_hBuildRobot;  // the tracked id

// src: reasoned name. Clears the flag when the given id is the tracked one; otherwise leaves it as it is.
void BuildABot_HandleActorCastPermanentMagicEvent(const uint32_t* ahEventSource)
{
    BuildABot_QueuedPreviewMod = *ahEventSource == BuildABot_hBuildRobot ? false : BuildABot_QueuedPreviewMod;
}
}   // namespace ns_BuildABot_HandleActorCastPermanentMagicEvent

// @f4 0x1409e7ee0  game/interface/BuildABot.cpp:1400
namespace ns_BuildABot_InputHandler_ctor {
struct InputHandler
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	void** pVtable10;
	unsigned char u18;
	char pad19[0x7];
	unsigned int u20;
	unsigned char u24;
};
extern void* BuildABot_InputHandler_vftable_BSInputEventReceiver[];
extern void* BuildABot_InputHandler_vftable_BSInputEventUser[];

InputHandler* BuildABot_InputHandler_ctor(InputHandler* apThis)
{
	apThis->u8 = 0xffffffff;
	apThis->u18 = 1;
	apThis->pVtable = BuildABot_InputHandler_vftable_BSInputEventReceiver;
	apThis->u20 = 0;
	apThis->pVtable10 = BuildABot_InputHandler_vftable_BSInputEventUser;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace ns_BuildABot_InputHandler_ctor

// @f4 0x1409e7f20  game/interface/BuildABot.cpp:1403
namespace ns_BuildABot_InputHandler_dtor {
struct InputHandler
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* BuildABot_InputHandler_vftable_BSInputEventReceiver[];
extern void* BSInputEventUser_vftable[];

void BuildABot_InputHandler_dtor(InputHandler* apThis)
{
	apThis->pVtable = BuildABot_InputHandler_vftable_BSInputEventReceiver;
	apThis->pVtable10 = BSInputEventUser_vftable;
}
}   // namespace ns_BuildABot_InputHandler_dtor

// @f4 0x1409e7f40  game/interface/BuildABot.cpp:1408
namespace ns_BuildABot_InputHandler_ShouldHandleEvent {
class BSFixedString {
public:
	bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }
	void* pData;
};

class ControlMap {
public:
	char pad000[0x140];
	unsigned char ucTextEntryCount;   // 0x140 (name guessed)

	bool GetTextEntryActive() const { return ucTextEntryCount > 0; }
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap; // ControlMap::pinstanceS

enum INPUT_DEVICE {};
enum INPUT_EVENT_TYPE { BUTTON_EVENT = 0 };

class InputEvent {
public:
	virtual ~InputEvent();
	INPUT_DEVICE eDevice;          // 0x08
	int _DeviceID;                 // 0x0c
	INPUT_EVENT_TYPE eEventType;   // 0x10
	InputEvent* pNext;             // 0x18
	unsigned int uiTimeCode;       // 0x20
	int eHandled;                  // 0x24
};

class IDEvent : public InputEvent {
public:
	BSFixedString strUserEvent;    // 0x28
};

namespace UserEvents {
	const BSFixedString& QLShoulder();
	const BSFixedString& QLTrigger();
	const BSFixedString& QRTrigger();
	const BSFixedString& QRotateLeft();
	const BSFixedString& QRotateRight();
}

class BSInputEventSingleUser {
public:
	virtual ~BSInputEventSingleUser();
	virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	char pad08[0x18];
};

namespace BuildABot {
	struct InputHandler : BSInputEventSingleUser {
		float fTimeDelta;
		bool bMouseRotation;

		virtual bool ShouldHandleEvent(const InputEvent* apEvent);
	};

	// src: PC_PDB_2019 0x1409e7f40
	bool InputHandler::ShouldHandleEvent(const InputEvent* apEvent)
	{
		if (!BSTSingletonSDMBase_pinstanceS_ControlMap->GetTextEntryActive() && apEvent->eEventType == BUTTON_EVENT) {
			const BSFixedString& strUserEvent = static_cast<const IDEvent*>(apEvent)->strUserEvent;
			if (strUserEvent == UserEvents::QLShoulder()
				|| strUserEvent == UserEvents::QLTrigger()
				|| strUserEvent == UserEvents::QRTrigger()
				|| strUserEvent == UserEvents::QRotateLeft()
				|| strUserEvent == UserEvents::QRotateRight())
				return true;
		}
		return false;
	}
}
}   // namespace ns_BuildABot_InputHandler_ShouldHandleEvent

// @f4 0x1409e8210  game/interface/BuildABot.cpp:1450
namespace ns_BuildABot_InputHandler_HandleEvent_MouseMoveEvent {
// src: PC_PDB_2019 0x1409e8210


struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x98];
    float fAngleZ;

    void SetAngleOnReferenceZ(float a) throw();
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseRefr(TESObjectREFR* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0) {
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
    }
}

struct RefrHandle { unsigned int m_bits; };

extern "C" {
    bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefrHandle const* aHandle, NiPointer<TESObjectREFR>& aOut);
    extern RefrHandle BuildABot_hBuildRobot;
    extern float BuildABot_fBuildABotMouseRotationScalar_uValue_str;
}

class BSInputEventSingleUser {
public:
    virtual ~BSInputEventSingleUser();
    virtual void vfn_08();
};

namespace BuildABot {
class InputHandler : public BSInputEventSingleUser {
public:
    uint8_t pad0[0x8];
    float fTimeDelta;
    bool bMouseRotation;

    virtual void HandleEvent(MouseMoveEvent const* apEvent) throw();
};

// src: PC_PDB_2019 0x1409e8210
void InputHandler::HandleEvent(MouseMoveEvent const* apEvent) throw()
{
    if (!bMouseRotation)
        return;

    NiPointer<TESObjectREFR> sprobot;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&BuildABot_hBuildRobot, sprobot);

    TESObjectREFR* refr = sprobot.m_pObject;
    if (refr) {
        float angle = BuildABot_fBuildABotMouseRotationScalar_uValue_str * fTimeDelta * (float)apEvent->iMouseInputX + refr->fAngleZ;
        refr->SetAngleOnReferenceZ(angle);
        ((void (*)(TESObjectREFR*, bool))(*(void***)refr)[0x50])(refr, true);
        releaseRefr(refr);
    }
}
}
}   // namespace ns_BuildABot_InputHandler_HandleEvent_MouseMoveEvent

// @f4 0x1409e82c0  game/interface/BuildABot.cpp:316
namespace ns_BuildABot_ModTreeNode_BuildModTree {
// 0x1409e82c0

struct Elem16 {
    uint64_t a;
    uint64_t b;
};

struct Visitor1 {
    void** out;
};

struct Visitor2 {
    void** out;
    bool* changed;
};

extern "C" uint32_t BuildABot_lambda_c0f20f60_operator_call(Visitor1* v, const Elem16* e);
extern "C" uint32_t BuildABot_lambda_83eccdfc_operator_call(Visitor2* v, const Elem16* e);

struct Container {
    void* pad0;
    Elem16* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline const Elem16* begin() const { return size == 0 ? nullptr : data; }
    __forceinline const Elem16* end() const { return size == 0 ? nullptr : data + size; }

    template <class Fn>
    void Visit(Fn& fn) const {
        for (const Elem16* it = begin(), *e = end(); it != e; ++it) {
            if (fn(it) != 1) break;
        }
    }
};

struct F1 { Visitor1 v; uint32_t operator()(const Elem16* e) { return BuildABot_lambda_c0f20f60_operator_call(&v, e); } };
struct F2 { Visitor2 v; uint32_t operator()(const Elem16* e) { return BuildABot_lambda_83eccdfc_operator_call(&v, e); } };

extern "C" void* BuildABot_ModTreeNode_BuildModTree(const Container* self) {
    void* prootNode = nullptr;
    {
        Visitor1 v1 = { &prootNode };
        for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
            if (BuildABot_lambda_c0f20f60_operator_call(&v1, it) != 1) break;
        }
    }
    if (prootNode) {
        bool changed;
        Visitor2 v2 = { &prootNode, &changed };
        do {
            changed = false;
            for (const Elem16* it = self->begin(), *end = self->end(); it != end; ++it) {
                if (BuildABot_lambda_83eccdfc_operator_call(&v2, it) != 1) break;
            }
        } while (changed);
    }
    return prootNode;
}
}   // namespace ns_BuildABot_ModTreeNode_BuildModTree

// @f4 0x1409e83d0  game/interface/BuildABot.cpp:232
namespace ns_BuildABot_ModTreeNode_AddNodesFor3DConnectPoints {
struct Local
{
    char base[8];                   // 0x00 (initialised by BSTObjectArenaScrapAllocBase_ctor)
    void* head;                     // 0x08
    void** self;                    // 0x10
    void* pad18;                    // 0x18
    __m128i zero;                   // 0x20
    uint64_t tail;                  // 0x30
    uint32_t count;                 // 0x38
};

struct Wrapper
{
    Local* local;
};

struct Callback
{
    void* owner;
    uint8_t* result;
};

void BSTObjectArenaScrapAllocBase_ctor(Local* local);
void BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85(void* source, Wrapper* wrapper);
void BSTObjectArena_ForEach_BSConnectPoint(Local* local, Callback* callback);
void BSTObjectArena_dtor_BSConnectPoint(Local* local);

uint8_t BuildABot_ModTreeNode_AddNodesFor3DConnectPoints(void* owner, NiAVObject* ap3d)
{
    uint8_t result = 0;
    Local connectChildOriginA;
    BSTObjectArenaScrapAllocBase_ctor(&connectChildOriginA);
    connectChildOriginA.head = 0;
    connectChildOriginA.self = &connectChildOriginA.head;
    connectChildOriginA.pad18 = 0;
    connectChildOriginA.zero = _mm_setzero_si128();
    connectChildOriginA.tail = 0;
    connectChildOriginA.count = 0;
    Wrapper wrapper;
    wrapper.local = &connectChildOriginA;
    BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85(ap3d, &wrapper);
    Callback callback;
    callback.owner = owner;
    callback.result = &result;
    BSTObjectArena_ForEach_BSConnectPoint(&connectChildOriginA, &callback);
    uint8_t r = result;
    BSTObjectArena_dtor_BSConnectPoint(&connectChildOriginA);
    return r;
}
}   // namespace ns_BuildABot_ModTreeNode_AddNodesFor3DConnectPoints

// @f4 0x1409e8490  game/interface/BuildABot.cpp:214
namespace ns_BuildABot_ModTreeNode_SetSelectedMod {
struct ModTreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t selectedIndex;
    void SetSelectedMod(void* target);
};

void ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator(void* selectionSlot, uint8_t notify);
void BuildABot_ModTreeNode_RebuildChildArray(ModTreeNode* entry);

void ModTreeNode::SetSelectedMod(void* apSelectedMod)
{
    uint32_t found = 0xffffffff;
    uint32_t count = this->count;
    uint32_t i = 0;
    while (i < count) {
        if (found != 0xffffffff)
            break;
        if (items[i] == apSelectedMod) {
            found = i;
        }
        ++i;
    }
    if (found == 0xffffffff)
        return;
    if (found == selectedIndex)
        return;

    selectedIndex = found;
    ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator(&unk08, 1);

    if (items[selectedIndex] != 0)
        return BuildABot_ModTreeNode_RebuildChildArray(this);
}
}   // namespace ns_BuildABot_ModTreeNode_SetSelectedMod

// @f4 0x1409e8510  game/interface/BuildABot.cpp:435
namespace ns_BuildABot_ModTreeNode_RemoveModsWithoutRecipes {
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {};
}}

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm*);
};

namespace BSStringPool { class Entry; }
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t index) const { return GetData()[index]; }

    void Remove(uint32_t index, uint32_t count) {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }
};

template<class T, class Allocator>
void ClearArray(BSTArray<T*, Allocator>&, bool);

template<class T, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& array, const Value& value) {
    uint32_t index = UINT32_MAX;
    for (uint32_t i = 0; i < array.QSize() && index == UINT32_MAX; ++i) {
        if (array[i] == value)
            index = i;
    }
    return index;
}

class BGSKeyword;
class BuildABot {
public:
    class ModTreeNode;
};

class BuildABot::ModTreeNode {
public:
    bool RemoveModsWithoutRecipes();

    void SetSelectedMod(const BGSMod::Attachment::Mod* mod) {
        uint32_t index = Find(AvailableModA, mod);
        if (index != UINT32_MAX && index != SelectedModIdx) {
            SelectedModIdx = index;
            ClearArray(ChildrenA, true);
            if (AvailableModA[SelectedModIdx])
                RebuildChildArray();
        }
    }

private:
    void RebuildChildArray();

    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
};

// src: PC_PDB_2019 0x1409e8510
bool BuildABot::ModTreeNode::RemoveModsWithoutRecipes()
{
    bool removed = false;
    for (int i = AvailableModA.QSize() - 1; i >= 0; --i) {
        if (AvailableModA[i] && !BGSConstructibleObject::FindRecipe(AvailableModA[i])) {
            AvailableModA.Remove(i, 1);
            removed = true;
        }
    }
    if (removed) {
        if (AvailableModA.QSize())
            SetSelectedMod(AvailableModA[0]);
        else
            SelectedModIdx = 0;
    }
    return removed;
}
}   // namespace ns_BuildABot_ModTreeNode_RemoveModsWithoutRecipes

// @f4 0x1409e8640  game/interface/BuildABot.cpp:155
namespace ns_BuildABot_ModTreeNode_ctor_BGSKeyword {
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // TESDataHandler singleton

namespace BGSMod { namespace Attachment { class Mod; } }


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();  // BSTArrayHeapAllocator()
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();                // BSTArrayBase()

// TESDataHandler::ForEachFormOfType with this file's lambda (inlined body).  src: reasoned name
namespace BuildABot { class ModTreeNode; }

// The captures of the constructor's lambda that collects the mods for one attach point.  src: reasoned name
struct ModTreeNodeAddModsFunctor
{
    const BGSKeyword* pKeyword;
    unsigned char* pIdx;
    BuildABot::ModTreeNode* pNode;
};

void TESDataHandler_ForEachFormOfType_lambda_f618be34(TESDataHandler* apHandler, int aeFormType, ModTreeNodeAddModsFunctor& arFunctor) throw();

// A BSTArray<T, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (layout), BSTArray.h parts
template <class T>
struct HeapArray
{
    HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    unsigned int PushBack(const T& aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        unsigned int index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != (unsigned int)-1) {
            T* pSlot = (T*)allocator.data + index;
            if (pSlot) {
                *pSlot = aValue;
            }
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aIdx);

    // src: PC_PDB_2019 (class BuildABot::ModTreeNode, 80 bytes)
    class ModTreeNode
    {
    private:
        ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry);

    public:
        BSFixedString Name;                                  // 00
        HeapArray<ModTreeNode*> ChildrenA;                   // 08
        HeapArray<const BGSMod::Attachment::Mod*> AvailableModA;  // 20
        ModTreeNode* pParent;                                // 38
        const BGSKeyword* pKeyword;                          // 40
        unsigned int SelectedModIdx;                         // 48
        unsigned char ucIndex;                               // 4c
    };

    // src: PC_PDB_2019 0x1409e8640
    ModTreeNode::ModTreeNode(ModTreeNode& arParent, const BGSKeyword& arKeyword, unsigned char aIdx, bool aAddEmptyAvailableEntry) :
        Name(arKeyword.GetDisplayName()),
        pParent(&arParent),
        pKeyword(&arKeyword),
        SelectedModIdx(0),
        ucIndex(aIdx)
    {
        if (aAddEmptyAvailableEntry) {
            AvailableModA.PushBack(0);
        }
        {
            ModTreeNodeAddModsFunctor addMod = { &arKeyword, &aIdx, this };
            TESDataHandler_ForEachFormOfType_lambda_f618be34(BSTSingletonSDMBase_pinstanceS_TESDataHandler, OMOD_ID, addMod);
        }
    }
}
}   // namespace ns_BuildABot_ModTreeNode_ctor_BGSKeyword

// @f4 0x1409e8870  game/interface/BuildABot.cpp:467
namespace ns_BuildABot_ModTreeNode_RebuildChildArray {
// Forward declarations
struct BGSKeyword;

namespace BGSMod {
namespace Attachment {
    struct BGSTypedKeywordValue
    {
        unsigned short KeywordIndex;
    };

    struct BGSAttachParentArray
    {
        void* vptr;
        BGSTypedKeywordValue* pArray;
        unsigned int uiSize;
    };

    struct Mod
    {
        char pad00[0x98];
        BGSAttachParentArray AttachParents;
    };
}
}

namespace BuildABot {
    struct ModTreeNode
    {
        char pad00[0x08];
        BSTArrayHeapAllocator ChildrenA_alloc;
        BSTArrayBase ChildrenA_base;
        BSTArrayHeapAllocator AvailableModA_alloc;
        BSTArrayBase AvailableModA_base;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        unsigned int SelectedModIdx;
        unsigned char ucIndex;

        void RebuildChildArray();
    };
}

// BGSKeyword::GetTypedKeywordByIndex  // src: PDB 1.10.155
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(unsigned int aType, unsigned short aIndex);

// BuildABot::ModTreeNode::AddChild  // src: PDB 1.10.155
void BuildABot_ModTreeNode_AddChild(BuildABot::ModTreeNode* apThis, const BGSKeyword* apKeyword, unsigned char aucIndex, bool abFlag);

// src: PDB 1.10.155
void BuildABot::ModTreeNode::RebuildChildArray()
{
    ModTreeNode* parent = this->pParent;
    if (parent != nullptr)
    {
        unsigned char parentIndex = parent->ucIndex;
        if (parentIndex != 0)
            this->ucIndex = parentIndex;
    }

    const BGSMod::Attachment::Mod* mod = static_cast<const BGSMod::Attachment::Mod**>(this->AvailableModA_alloc.data)[this->SelectedModIdx];
    if (mod != nullptr)
    {
        for (unsigned int i = 0; i < mod->AttachParents.uiSize; ++i)
        {
            BGSKeyword* keyword = BGSKeyword_GetTypedKeywordByIndex(2, mod->AttachParents.pArray[i].KeywordIndex);
            if (keyword != nullptr)
                BuildABot_ModTreeNode_AddChild(this, keyword, this->ucIndex, true);
        }
    }
}
}   // namespace ns_BuildABot_ModTreeNode_RebuildChildArray

// @f4 0x1409e8970  game/ai/AIProcess.h:1380
namespace ns_BuildABot_lambda_d599038a_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BuildABot_lambda_d599038a_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_d599038a_operator_call

// @f4 0x1409e89a0  game/ai/AIProcess.h:1395
namespace ns_BuildABot_lambda_2b190df0_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BuildABot_lambda_2b190df0_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_2b190df0_operator_call

// @f4 0x1409e8a80  game/interface/BuildABot.cpp:1498
namespace ns_BuildABot_VATSHighlightUtils_ClearHighlightedMod {


class VatsEffectControl
{
public:
    static void ClearTargets();
    static void Disable(bool clearTargets);
};

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool fade);
};

typedef NiPointer<BSGeometry> GeometryPtr;
template<class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template<class Key, class Value, template<class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;

    static bool IsEmptySlot(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* limit)
    {
        return entry < limit && !entry->pNext;
    }
};

typedef BSTScatterTableEntry<GeometryPtr, GeometryPtr, BSTSetKeyValuePolicy> HighlightEntry;

struct TableCounts
{
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
};

extern TableCounts BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize;
extern HighlightEntry* BuildABot_VATSHighlightUtils_FadedGeometrySet_pTable;
void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry(const GeometryPtr& key, const GeometryPtr& value);

namespace BuildABot {
namespace VATSHighlightUtils {

// src: PC_PDB_2019 0x1409e8a80
void ClearHighlightedMod()
{
    VatsEffectControl::ClearTargets();
    VatsEffectControl::Disable(true);

    HighlightEntry* table = BuildABot_VATSHighlightUtils_FadedGeometrySet_pTable;
    unsigned capacity = BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiSize;
    HighlightEntry* entry = 0;
    HighlightEntry* limit = 0;
    if (table)
    {
        limit = table + capacity;
        entry = table;
        while (HighlightEntry::IsEmptySlot(entry, limit))
            ++entry;
    }
    HighlightEntry* end = BuildABot_VATSHighlightUtils_FadedGeometrySet_pTable ? BuildABot_VATSHighlightUtils_FadedGeometrySet_pTable + BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiSize : 0;
    while (entry != end)
    {
        BSShaderUtil::SetMaterialAlpha(entry->key, 1.0f, false);
        do
            ++entry;
        while (HighlightEntry::IsEmptySlot(entry, limit));
    }

    entry = BuildABot_VATSHighlightUtils_FadedGeometrySet_pTable;
    if (entry)
    {
        for (unsigned remaining = BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry(entry->key, entry->key);
                entry->pNext = 0;
                entry->~HighlightEntry();
            }
        }
    }
    else
        BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiSize = 0;
    BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiLastFree = BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiFree = BuildABot_VATSHighlightUtils_FadedGeometrySet_uiSize.uiSize;
}

}
}
}   // namespace ns_BuildABot_VATSHighlightUtils_ClearHighlightedMod

// @f4 0x1409e8db0  game/interface/BuildABot.cpp:1080
namespace ns_BuildABot_CollectModsUnderNode {
struct ModTreeNode;

struct Item
{
    ModTreeNode* node;       // 0x00
    uint8_t flag;               // 0x08
};

class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct ModTreeNode
{
    char pad00[8];
    ModTreeNode** children;  // 0x08
    uint32_t pad10;
    uint32_t pad14;
    uint32_t childCount;        // 0x18
    uint32_t pad1c;
    ModTreeNode** slots;     // 0x20
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t slotCount;         // 0x30
    char pad34[0x14];
    uint32_t slotIndex;         // 0x48
    uint8_t slotFlag;           // 0x4c

    void BuildABot_CollectModsUnderNode(ItemArray* out);
};

void ModTreeNode::BuildABot_CollectModsUnderNode(ItemArray* arModAndIdxA)
{
    if (slotIndex < slotCount)
    {
        ModTreeNode* node = slots[slotIndex];
        if (node)
        {
            uint8_t flag = slotFlag;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arModAndIdxA);
            uint32_t index = arModAndIdxA->base.AddUninitialized(functor, arModAndIdxA->capacity, sizeof(Item));
            if (index != 0xffffffff)
            {
                Item* item = (Item*)arModAndIdxA->data + index;
                if (item)
                {
                    item->node = node;
                    item->flag = flag;
                }
            }
        }
    }
    ModTreeNode** it = childCount == 0 ? 0 : children;
    ModTreeNode** last = childCount == 0 ? 0 : children + childCount;
    for (; it != last; ++it)
    {
        if (*it)
            (*it)->BuildABot_CollectModsUnderNode(arModAndIdxA);
    }
}
}   // namespace ns_BuildABot_CollectModsUnderNode

// @f4 0x1409e9110  game/interface/BuildABot.cpp:2155
namespace ns_BuildABot_UpdateSelectionExcludedMods {
extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned BuildABot_SelectionExcludedMods_uiSize;
extern unsigned BuildABot_SelectionExcludedMods_uiFree;
extern unsigned BuildABot_SelectionExcludedMods_uiLastFree;
extern unsigned __int64 BuildABot_SelectionExcludedMods_pTable;
extern unsigned BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern unsigned BuildABot_SelectionDirectionalExcludedMods_uiFree;
extern unsigned BuildABot_SelectionDirectionalExcludedMods_uiLastFree;
extern unsigned __int64 BuildABot_SelectionDirectionalExcludedMods_pTable;
extern unsigned __int64 BuildABot_pModRootNode;
extern unsigned __int64 BuildABot_ModExclusionA;
extern unsigned BuildABot_ModExclusionA_iSize;
}

extern "C" void BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(void* a, void* b);
extern "C" void BuildABot_CollectModsUnderNode(void* root, void* array);
extern "C" int BuildABot_lambda_c18696e4_operator_call(void* set, const void* element);
extern "C" void BSTBTreePolicy_dtor_uint_BSTScrapSet(void* map);
extern "C" void BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(void* map, const void* key, const void* value);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, void* functor, unsigned count, unsigned elemSize);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* arena);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* arena, unsigned size);

// BSTScatterTableEntry<BGSMod::Attachment::Mod const*, ...>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* Item;
    ScatterEntry* pNext;
};

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct __declspec(align(8)) BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const*, unsigned char>, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    void* pAllocator;
};

// BSTObjectArenaScrapAllocBase  // src: PDB 1.10.155
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node  // src: PDB 1.10.155
struct ModSetNode
{
    unsigned int Entries[8];
    ModSetNode* pNodes[9];
    unsigned int uiUsedEntries;
};

// BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>  // src: PDB 1.10.155
struct ModSetPolicy : BSTObjectArenaScrapAllocBase
{
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    ModSetNode* pRoot;
    ModSetNode* pAvailNodes;
};

// BSTScrapSet<unsigned int>  // src: PDB 1.10.155
struct ModSet
{
    ModSetPolicy Map;
};

// BSTTuple<unsigned int, unsigned int>  // src: PDB 1.10.155
struct UIntTuple
{
    unsigned int First;
    unsigned int Second;
};

// Shared stack slot: the insertion key and the set pointer have disjoint lifetimes.
union KeyOrSet
{
    UIntTuple key;
    void* pSet;
};

class BuildABot
{
public:
    static void UpdateSelectionExcludedMods();  // src: PC_PDB_2019 0x1409e9110
};

void BuildABot::UpdateSelectionExcludedMods()
{
    if (BuildABot_pModRootNode != 0)
    {
        ScatterEntry* pTable = reinterpret_cast<ScatterEntry*>(BuildABot_SelectionExcludedMods_pTable);
        unsigned int uiSize;
        if (pTable != nullptr)
        {
            uiSize = BuildABot_SelectionExcludedMods_uiSize;
            if (uiSize != 0)
            {
                do
                {
                    --uiSize;
                    if (pTable->pNext != nullptr)
                    {
                        BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&pTable->Item, &pTable->Item);
                        pTable->pNext = nullptr;
                    }
                    ++pTable;
                } while (uiSize != 0);
                uiSize = BuildABot_SelectionExcludedMods_uiSize;
            }
        }
        else
        {
            uiSize = 0;
            BuildABot_SelectionExcludedMods_uiSize = 0;
        }
        BuildABot_SelectionExcludedMods_uiFree = uiSize;
        BuildABot_SelectionExcludedMods_uiLastFree = uiSize;

        ScatterEntry* dirTable = reinterpret_cast<ScatterEntry*>(BuildABot_SelectionDirectionalExcludedMods_pTable);
        unsigned int dirSize;
        if (dirTable != nullptr)
        {
            dirSize = BuildABot_SelectionDirectionalExcludedMods_uiSize;
            if (dirSize != 0)
            {
                do
                {
                    --dirSize;
                    if (dirTable->pNext != nullptr)
                    {
                        BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&dirTable->Item, &dirTable->Item);
                        dirTable->pNext = nullptr;
                    }
                    ++dirTable;
                } while (dirSize != 0);
                dirSize = BuildABot_SelectionDirectionalExcludedMods_uiSize;
            }
        }
        else
        {
            dirSize = 0;
            BuildABot_SelectionDirectionalExcludedMods_uiSize = 0;
        }
        BuildABot_SelectionDirectionalExcludedMods_uiFree = dirSize;
        BuildABot_SelectionDirectionalExcludedMods_uiLastFree = dirSize;

        ModScrapArray currentModsAndIndx;
        currentModsAndIndx.pScrapHeap = nullptr;
        currentModsAndIndx.pBuffer = nullptr;
        currentModsAndIndx.uiAllocSize = 0;
        BSTArrayBase_ctor(&currentModsAndIndx);

        AllocatorFunctorStorage arFunctor;
        arFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        arFunctor.pAllocator = &currentModsAndIndx;
        BSTArrayBase_InitialReserve(&currentModsAndIndx, &arFunctor, 0x14u, 0x10u);

        BuildABot_CollectModsUnderNode(reinterpret_cast<void*>(BuildABot_pModRootNode), &currentModsAndIndx);

        ModSet currentMods;
        BSTObjectArenaScrapAllocBase_ctor(&currentMods.Map);
        currentMods.Map.uiActiveEntry = 0;
        currentMods.Map.uiAllocatedSize = 8;
        currentMods.Map.pRoot = nullptr;
        currentMods.Map.pAvailNodes = nullptr;
        ModSetNode* rootNode = static_cast<ModSetNode*>(BSTObjectArenaScrapAlloc_Allocate(&currentMods.Map, 0x80u));
        rootNode->uiUsedEntries = 0;
        rootNode->pNodes[0] = nullptr;
        currentMods.Map.pRoot = rootNode;

        KeyOrSet arKey;
        char* pBuffer = static_cast<char*>(currentModsAndIndx.pBuffer);
        unsigned int count = currentModsAndIndx.size;
        char* cur = count == 0 ? nullptr : pBuffer;
        char* bufferEnd;
        if (count == 0)
            bufferEnd = nullptr;
        else
            bufferEnd = pBuffer + 16 * static_cast<__int64>(count);
        for (; cur != bufferEnd; cur += 16)
        {
            const void* mod = *reinterpret_cast<const void* const*>(cur);
            if (mod != nullptr)
            {
                arKey.key.First = *reinterpret_cast<const unsigned int*>(static_cast<const char*>(mod) + 0x14);
                BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(&currentMods.Map, &arKey.key, &arKey.key);
            }
        }

        arKey.pSet = &currentMods;
        char* exBuffer = reinterpret_cast<char*>(BuildABot_ModExclusionA);
        char* exEnd = nullptr;
        unsigned int exCount = BuildABot_ModExclusionA_iSize;
        char* exCur = exCount == 0 ? nullptr : exBuffer;
        if (exCount != 0)
            exEnd = exBuffer + 8 * static_cast<__int64>(exCount);
        for (; exCur != exEnd; exCur += 8)
        {
            if (BuildABot_lambda_c18696e4_operator_call(&arKey, exCur) != 1)
                break;
        }

        BSTBTreePolicy_dtor_uint_BSTScrapSet(&currentMods.Map);
        if (currentModsAndIndx.pBuffer != nullptr)
        {
            BSScrapArrayAllocator_Deallocate(&currentModsAndIndx);
            currentModsAndIndx.size = 0;
        }
        BSTArrayBase_dtor(&currentModsAndIndx);
    }
}
}   // namespace ns_BuildABot_UpdateSelectionExcludedMods

// @f4 0x1409e9350  game/interface/BuildABot.cpp:1377
namespace ns_BuildABot_FindModTreeNode_BGSMod {
class BGSKeyword;

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t i) { return GetData()[i]; }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }
    bool Contains(const T& aItem) const { return Find(aItem) != 0xFFFFFFFF; }
};

namespace BuildABot
{
    class ModTreeNode
    {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
        ModTreeNode* pParent;
        const BGSKeyword* pKeyword;
        uint32_t SelectedModIdx;
        unsigned char ucIndex;
    };

    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx);

    // src: PC_PDB_2019 0x1409e9350
    // Depth-first search for the node with this index whose available mods include apMod.
    ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSMod::Attachment::Mod* apMod, unsigned char ucIdx)
    {
        ModTreeNode* pResult = 0;
        if (arNode.ucIndex == ucIdx && arNode.AvailableModA.Contains(apMod))
            pResult = &arNode;
        else
        {
            for (uint32_t i = 0; i < arNode.ChildrenA.QSize() && !pResult; ++i)
            {
                if (arNode.ChildrenA[i])
                    pResult = FindModTreeNode(*arNode.ChildrenA[i], apMod, ucIdx);
            }
        }
        return pResult;
    }
}
}   // namespace ns_BuildABot_FindModTreeNode_BGSMod

// @f4 0x1409e9410  game/interface/BuildABot.cpp:1350
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BuildABot_FindModTreeNode_BGSKeyword {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;   // src: PC_PDB_2019 BGSKeyword
namespace BGSMod { namespace Attachment { class Mod; } }   // src: PC_PDB_2019 BGSMod::Attachment::Mod

namespace BuildABot {

// src: PC_PDB_2019 BuildABot::ModTreeNode (PDB class layout, 80 bytes)
class ModTreeNode {
public:
    BSFixedString Name;                                                         // 0x00
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> ChildrenA;                    // 0x08
    BSTArray<const BGSMod::Attachment::Mod*, BSTArrayHeapAllocator> AvailableModA;   // 0x20
    ModTreeNode* pParent;                                                       // 0x38
    const BGSKeyword* pKeyword;                                                 // 0x40
    unsigned int SelectedModIdx;                                                // 0x48
    unsigned char ucIndex;                                                      // 0x4c
};

// Depth-first search of the mod tree for the node with this keyword (and index, 0xFF = any index).
// src: PC_PDB_2019 0x1409e9410
ModTreeNode* FindModTreeNode(ModTreeNode& arNode, const BGSKeyword* apKeyword, unsigned char ucIdx)
{
    ModTreeNode* pResult = nullptr;   // src: reasoned (the node found below this one)
    if ((arNode.ucIndex == ucIdx || ucIdx == 0xFF) && arNode.pKeyword == apKeyword) {
        return &arNode;
    }
    for (uint32_t i = 0; i < arNode.ChildrenA.size && !pResult; ++i) {   // src: reasoned (child index)
        if (static_cast<ModTreeNode**>(arNode.ChildrenA.QBuffer())[i]) {   // Q14: the child is read through the buffer twice, as the game reloads it
            pResult = FindModTreeNode(*static_cast<ModTreeNode**>(arNode.ChildrenA.QBuffer())[i], apKeyword, ucIdx);
        }
    }
    return pResult;
}

}
}   // namespace ns_BuildABot_FindModTreeNode_BGSKeyword
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409e94b0  game/interface/BuildABot.cpp:1256
namespace ns_BuildABot_BuildModTreeArray {
struct ModTreeNode;

struct NodeList : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(ModTreeNode* const& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(ModTreeNode*));
        new (&static_cast<ModTreeNode**>(data)[index]) ModTreeNode*(value);
    }
};

template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct ModTreeNode {
    void BuildABot_BuildModTreeArray(NodeList& list);

    uint64_t unk00;
    Array<ModTreeNode*> children;
};

// Appends this node and all descendants to list.
void ModTreeNode::BuildABot_BuildModTreeArray(NodeList& arModA) {
    arModA.push_back(this);
    for (Array<ModTreeNode*>::It it = children.begin(), last = children.end(); it != last; ++it) {
        ModTreeNode* child = *it;
        if (child) {
            child->BuildABot_BuildModTreeArray(arModA);
        }
    }
}
}   // namespace ns_BuildABot_BuildModTreeArray

// @f4 0x1409e9560  game/interface/BuildABot.cpp:661
namespace ns_BuildABot_CanModBePlacedAtIdx {
// src: PC_PDB_2019 0x1409e9560
// Game/Interface/BuildABot.cpp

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


namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

namespace BuildABot
{
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);
}

// the slot index each mod is restricted to, by mod form ID
extern BSTHashMap<unsigned int, unsigned char, BSTDefaultScatterTable> BuildABot_AssignedModToIndexMap;

bool BuildABot::CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx)
{
    unsigned char ucIdx;
    return !BuildABot_AssignedModToIndexMap.GetValue(arMod.GetFormID(), ucIdx) || ucIdx == aucIdx;
}
}   // namespace ns_BuildABot_CanModBePlacedAtIdx

// @f4 0x1409e9620  game/interface/BuildABot.cpp:161
uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t, uint32_t);
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t BuildABot_CanModBePlacedAtIdx(uint64_t, uint32_t);
uint64_t BSTArray_Add_BGSMod(uint64_t, uint64_t);

uint32_t BuildABot_lambda_f618be34_operator_call(uint64_t self, uint64_t apForm)
{
    if (apForm == 0) {
        return 1;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apForm + 0xc2);
    if (value1 != 0x2d) {
        return 1;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(apForm + 0xc0);
    const uint64_t callResult1 = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, static_cast<uint32_t>(value2));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    if (callResult1 != value4) {
        return 1;
    }
    const uint64_t callResult2 = BGSConstructibleObject_FindRecipe(apForm);
    if (callResult2 == 0) {
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6);
    const uint64_t callResult3 = BuildABot_CanModBePlacedAtIdx(apForm, static_cast<uint32_t>(value7));
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    BSTArray_Add_BGSMod((value9 + 0x20), apForm);
    return 1;
}

// @f4 0x1409e9710  game/interface/BuildABot.cpp:237
namespace ns_BuildABot_lambda_50dbdd85_operator_call {
// The NiExtraData subclass behind BSConnectPoint_ChildOrigin_TagS; only its +0x20 pointer is read here.
class BuildABotExtraData
{
public:
    char pad_00[0x20];
    void* pData;   // +0x20
};


enum BSVisitControl
{
    BSVISIT_CONTINUE = 0,
    BSVISIT_STOP = 1
};

class BuildABotExtraDataCollector;


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        iterator(const iterator& aRhs) : pCur(aRhs.pCur), pPage(aRhs.pPage) {}
        T& operator*() const { return *pCur; }
        bool operator==(const iterator& aRhs) const { return pCur == aRhs.pCur; }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->kItems + N) {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->kItems;
            }
            return *this;
        }

        T* pCur;
        Page* pPage;
    };

    T* NormalizedEnd() const
    {
        T* pEnd = pWrite;
        if (pTail && pEnd >= pTail->kItems + N && pTail->pNext)
            pEnd = pTail->pNext->kItems;
        return pEnd;
    }

    iterator end() const { return iterator(NormalizedEnd(), 0); }
    iterator begin() const
    {
        return pRead == pWrite ? end() : iterator(pHead ? pRead : 0, pHead);
    }

    __forceinline unsigned int Find(const T aItem) const
    {
        unsigned int uiIndex = 0;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++uiIndex, ++it) {
            if (*it == aItem)
                return uiIndex;
        }
        return (unsigned int)-1;
    }

private:
    friend class BuildABotExtraDataCollector;
    void* Reserve();   // Reserve (this instantiation has no name in the shared symbol map)
public:

    Page* pHead;     // +0x08
    void* pUnk10;    // +0x10
    Page* pTail;     // +0x18
    void* pUnk20;    // +0x20
    T* pWrite;       // +0x28
    T* pRead;        // +0x30
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

class BuildABotExtraDataCollector
{
public:
    BSVisitControl BuildABot_lambda_50dbdd85_operator_call(NiAVObject* apObj) const;

    BSTObjectArena<BuildABotExtraData*, BSTObjectArenaScrapAlloc, 32>& kArena;
};

// src: Game/Interface/BuildABot.cpp (sibling of 0x140e87a90)
BSVisitControl BuildABotExtraDataCollector::BuildABot_lambda_50dbdd85_operator_call(NiAVObject* apGeom) const
{
    if (apGeom) {
        BuildABotExtraData* pExtra = (BuildABotExtraData*)apGeom->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
        if (pExtra && pExtra->pData && kArena.Find(pExtra) == (unsigned int)-1) {
            void* pSlot = kArena.Reserve();
            if (pSlot)
                *(BuildABotExtraData**)pSlot = pExtra;
        }
    }
    return BSVISIT_CONTINUE;
}
}   // namespace ns_BuildABot_lambda_50dbdd85_operator_call

// @f4 0x1409e9860  game/interface/BuildABot.cpp:251
namespace ns_BuildABot_lambda_8f819832_operator_call {
struct ModNode
{
    uint8_t pad0[0x20];
    void*    extra;
    uint32_t formID;
    uint8_t  attachIndex;
};

struct LambdaCtx
{
    void* tree;
    void* field;
};

struct ModList
{
    uint8_t pad0[0x18];
    void**   data;
    uint8_t pad20[0x8];
    uint32_t count;

    bool empty() const { return count == 0; }
    void** begin() { return empty() ? nullptr : data; }
    void** end() { return empty() ? nullptr : data + count; }
};

struct ApplyFrame
{
    void** pmod;
    void** pnode;
    void*  field;
};

extern unsigned char BSConnectPoint_Parents_TagS[];

void* TESForm_GetFormByNumericID(unsigned int);
void* BuildABot_FindModTreeNode_BGSMod(void*, void*, unsigned char);
void* NiObjectNET_GetExtraData(void*, void*);
int   BuildABot_lambda_f1e3f634_operator_call(void*, void*);

int BuildABot_lambda_8f819832_operator_call(LambdaCtx* ctx, ModNode* node)
{
    void* pmod = TESForm_GetFormByNumericID(node->formID);
    void* pnode = BuildABot_FindModTreeNode_BGSMod(ctx->tree, pmod, node->attachIndex);
    if (pnode != 0)
    {
        void* extra = node->extra;
        if (extra != 0)
        {
            ModList* list = (ModList*)NiObjectNET_GetExtraData(extra, BSConnectPoint_Parents_TagS);
            if (list != 0)
            {
                ApplyFrame frame;
                frame.pmod = &pmod;
                frame.pnode = &pnode;
                frame.field = ctx->field;

                for (void* ap : *list)
                {
                    if (ap != 0)
                        _InterlockedIncrement((long*)ap);
                    if (BuildABot_lambda_f1e3f634_operator_call(&frame, &ap) != 1)
                        return BSContainer::Continue;
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_8f819832_operator_call

// @f4 0x1409e9960  game/interface/BuildABot.cpp:261
namespace ns_BuildABot_lambda_f1e3f634_operator_call {
class MemoryManager;
uint64_t BuildABot_lambda_f1e3f634_operator_call(uint64_t *a1,int64_t *a2);
class MemoryManager {
    friend uint64_t BuildABot_lambda_f1e3f634_operator_call(uint64_t *a1,int64_t *a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_e651b510(int64_t, char * *);

void BSFixedString_dtor(uint8_t *);

uint64_t BuildABot_lambda_f1e3f634_operator_call(uint64_t *self,int64_t *apParent)
{
    int *v1;
    uint32_t v2;
    char *v3;
    char *v4;
    uint64_t v5;
    int index;
    struct { char *f0; uint64_t f1; int *f2; uint64_t f3; } m_s138;
    char childNameTemp [256];

    v2 = ((BSFixedString *)((uint8_t *)(*apParent + 0x10)))->QLength();
    if (2 < v2) {
        v3 = ((char *)(((BSFixedString *)((uint8_t *)(*apParent + 0x10)))->QString()));
        v3 = v3 + 2;
        v4 = strrchr(v3,0x7c);
        if (v4 != (char *)0x0) {
            v5 = strlen(v4);
            if ((1 < v5) && (index = atoi(v4 + 1), index != 0)) {
                childNameTemp[0] = '\0';
                memset(childNameTemp + 1,0,0xff);
                strcpy_s(childNameTemp,0x100,v3);
                childNameTemp[v4 - v3] = '\0';
                m_s138.f0 = childNameTemp;
                m_s138.f1 = self[1];
                m_s138.f2 = &index;
                m_s138.f3 = self[2];
                BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_e651b510(*(int64_t *)*self + 0xa0,&m_s138.f0);
            }
        }
    }
    v1 = (int *)*apParent;
    if (v1 != (int *)0x0) {
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            BSFixedString_dtor((uint8_t *)(v1 + 4));
            BSFixedString_dtor((uint8_t *)(v1 + 2));
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)((uint8_t *)(v1)), false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_f1e3f634_operator_call

// @f4 0x1409e9b00  game/interface/BuildABot.cpp:281
namespace ns_BuildABot_lambda_e651b510_operator_call {
struct SceneObject;
struct ObjectRegistry;
struct RegistryEntry;

struct SceneObjectDispatch
{
    void (*precedingMethods[0x1d0 / sizeof(void*)])();
    const char* (*GetName)(SceneObject* object);
};

struct SceneObject
{
    const SceneObjectDispatch* dispatch;

    const char* GetName()
    {
        return dispatch->GetName(this);
    }
};

const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* pattern);
RegistryEntry* BuildABot_FindModTreeNode_BGSKeyword(ObjectRegistry* registry, SceneObject* object, uint8_t kind);
RegistryEntry* BuildABot_ModTreeNode_AddChild(ObjectRegistry* registry, SceneObject* object, uint8_t kind, bool create);

struct NamedObjectVisitor
{
    const char* pattern;
    ObjectRegistry*& registry;
    const uint8_t& kind;
    bool& inserted;

    uint32_t BuildABot_lambda_e651b510_operator_call(SceneObject* object);
};

uint32_t NamedObjectVisitor::BuildABot_lambda_e651b510_operator_call(SceneObject* apKeyword)
{
    if (BSstristr_BGSModelMaterialSwap(strrchr(apKeyword->GetName(), '_'), pattern))
    {
        const uint8_t entryKind = kind;
        ObjectRegistry* entries = registry;
        if (!BuildABot_FindModTreeNode_BGSKeyword(entries, apKeyword, entryKind))
        {
            BuildABot_ModTreeNode_AddChild(entries, apKeyword, entryKind, true);
            inserted = true;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_e651b510_operator_call

// @f4 0x1409e9bc0  game/interface/BuildABot.cpp:320
namespace ns_BuildABot_lambda_c0f20f60_operator_call {
struct Node;
struct TESForm;

struct TESForm {
    uint8_t pad0[0xa0];
    uint16_t* mA0;
    uint32_t mA8;
    uint8_t padac[0x14];
    uint16_t mC0;
};

struct Form {
    TESForm* m0;
    uint8_t m8;
};

struct Holder {
    Node** m0;
};

struct Node {
    uint8_t pad0[0x20];
    TESForm** m20;
    uint8_t pad28[0x8];
    uint32_t m30;
    uint8_t pad34[0x14];
    int m48;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* RobotWorkBench_TorsoKeyword_pForm;
extern void* RobotWorkBench_LegsKeyword_pForm;
void* BGSKeyword_GetTypedKeywordByIndex(int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* BGSConstructibleObject_FindRecipe(void*);
Node* BuildABot_ModTreeNode_ctor(void*);
Node* BuildABot_ModTreeNode_AddChild(Node*, void*, uint8_t, bool);

int BuildABot_lambda_c0f20f60_operator_call(Holder* holder, Form* arModAndIdx)
{
    if (BGSKeyword_GetTypedKeywordByIndex(2, arModAndIdx->m0->mC0) == RobotWorkBench_TorsoKeyword_pForm ||
        BGSKeyword_GetTypedKeywordByIndex(2, arModAndIdx->m0->mC0) == RobotWorkBench_LegsKeyword_pForm)
    {
        if (*holder->m0 == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, 0);
            *holder->m0 = memory != nullptr ? BuildABot_ModTreeNode_ctor(memory) : nullptr;
        }
        if (BGSConstructibleObject_FindRecipe(arModAndIdx->m0) != nullptr)
        {
            void* keyword = BGSKeyword_GetTypedKeywordByIndex(2, arModAndIdx->m0->mC0);
            Node* child = BuildABot_ModTreeNode_AddChild(*holder->m0, keyword, arModAndIdx->m8, false);
            int index = -1;
            uint32_t count = child->m30;
            for (uint32_t j = 0; j < count && index == -1; ++j)
            {
                if (child->m20[j] == arModAndIdx->m0)
                    index = (int)j;
            }
            if (index != -1)
                child->m48 = index;
            TESForm* tesForm = arModAndIdx->m0;
            for (uint32_t i = 0; i < tesForm->mA8; ++i)
            {
                void* childKeyword = BGSKeyword_GetTypedKeywordByIndex(2, tesForm->mA0[i]);
                if (childKeyword != nullptr)
                    BuildABot_ModTreeNode_AddChild(child, childKeyword, 0, true);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_c0f20f60_operator_call

// @f4 0x1409e9d70  game/interface/BuildABot.cpp:364
namespace ns_BuildABot_lambda_83eccdfc_operator_call {
class TESForm;
class BGSKeyword;

template <class T0, class T1> struct BSTTuple {
  T0 first;
  T1 second;
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
  char pad00[0xa0];
  unsigned short *attachParents;  // BGSAttachParentArray: keyword indices
  unsigned int attachParentCount;
  char padac[0xc0 - 0xac];
  unsigned short attachPoint;  // BGSTypedKeywordValue<KeywordType 2>
};
} // namespace Attachment
} // namespace BGSMod

typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;

class BGSConstructibleObject {
public:
  static BGSConstructibleObject *FindRecipe(const TESForm *apForm);
};

class BGSKeyword {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short aIndex);
};

namespace BuildABot {
class ModTreeNode {
public:
  BSFixedString Name;
  BSTArray<ModTreeNode *, BSTArrayHeapAllocator> ChildrenA;
  BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> AvailableModA;
  ModTreeNode *pParent;
  const BGSKeyword *pKeyword;
  unsigned int SelectedModIdx;
  unsigned char ucIndex;
  // private in the game; the lambda is defined inside a ModTreeNode scope there
  ModTreeNode *AddChild(const BGSKeyword &arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);
};
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSMod::Attachment::Mod *apMod, unsigned char ucIdx);
ModTreeNode *FindModTreeNode(ModTreeNode &arNode, const BGSKeyword *apKeyword, unsigned char ucIdx);
} // namespace BuildABot

// Find<const Mod*, BSTArrayHeapAllocator, const Mod*>
extern unsigned int Find_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_BGSMod_Attachment_Mod(const BSTArray<const BGSMod::Attachment::Mod *, BSTArrayHeapAllocator> &arArray,
                                  const BGSMod::Attachment::Mod *const &arValue);

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

// the lambda's captures, by reference, in capture order
struct Closure {
  BuildABot::ModTreeNode *&rpRoot;
  bool &rbChanged;
};

// src: PC_PDB_2019 0x1409e9d70
// <lambda_83eccdfc1702795ec98f7af9c1c9ac2b>::operator(), written as the closure's call function
BSContainer::ForEachResult BuildABot_lambda_83eccdfc_operator_call(Closure *self, const ModAndIndex &arModAndIdx) {
  using namespace BuildABot;
  if (BGSConstructibleObject::FindRecipe(reinterpret_cast<const TESForm *>(arModAndIdx.first))) {
    const BGSMod::Attachment::Mod *pmod = arModAndIdx.first;
    ModTreeNode *pnode = FindModTreeNode(*self->rpRoot, pmod, arModAndIdx.second);
    if (!pnode || pnode->ChildrenA.size == 0) {
      if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->attachPoint)) {
        ModTreeNode *ptarget =
            pnode ? pnode
                  : FindModTreeNode(*self->rpRoot,
                                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT,
                                                                       arModAndIdx.first->attachPoint),
                                    arModAndIdx.second);
        if (!ptarget) {
          const BGSKeyword *pkeyword =
              BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, arModAndIdx.first->attachPoint);
          ModTreeNode *proot = self->rpRoot;
          ModTreeNode *pparent = 0;
          if (proot->pKeyword == pkeyword) {
            pparent = proot;
          } else {
            for (unsigned int i = 0, count = proot->ChildrenA.size; i < count && !pparent; ++i) {
              ModTreeNode *pchild = static_cast<ModTreeNode **>(proot->ChildrenA.data)[i];
              if (pchild)
                pparent = FindModTreeNode(*pchild, pkeyword, 0xff);
            }
          }
          if (pparent) {
            ptarget = pparent->pParent->AddChild(*pparent->pKeyword, arModAndIdx.second, true);
            self->rbChanged = true;
          }
        }
        if (ptarget) {
          unsigned int idx = Find_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_BGSMod_Attachment_Mod(ptarget->AvailableModA, arModAndIdx.first);
          if (idx != 0xffffffff)
            ptarget->SelectedModIdx = idx;
          const BGSMod::Attachment::Mod *pattachMod = arModAndIdx.first;
          // the game loads this capture once before the loop (likely an inner lambda's by-reference capture);
          // without the alias it is reloaded after every AddChild
          bool &rbChanged = self->rbChanged;
          for (unsigned int i = 0; i < pattachMod->attachParentCount; ++i) {
            if (BGSKeyword *pkeyword =
                    BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pattachMod->attachParents[i])) {
              ptarget->AddChild(*pkeyword, ptarget->ucIndex, true);
              rbChanged = true;
            }
          }
        }
      }
    }
  }
  return self->rbChanged ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_BuildABot_lambda_83eccdfc_operator_call

// @f4 0x1409e9f80  game/interface/BuildABot.cpp:342
namespace ns_BuildABot_lambda_fb5de576_operator_call {
void BuildABot_ModTreeNode_AddChild(void* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context held two levels
// down, mode 0 and true, when there is one; asks to continue.
uint32_t BuildABot_lambda_fb5de576_operator_call(void** const* functor, void* apKeyword)
{
    if (apKeyword) {
        BuildABot_ModTreeNode_AddChild(**functor, apKeyword, 0, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_fb5de576_operator_call

// @f4 0x1409e9fd0  game/interface/BuildABot.cpp:395
class AppliedItem;

// src: reasoned name. The object items are applied to; its byte at +0x4c is passed along as a mode.
class ApplyTarget {
public:
    void BuildABot_ModTreeNode_AddChild(AppliedItem* item, uint8_t mode, bool flag);  // applies one item

    char unk00[0x4c];
    uint8_t mode;  // 4c
};

// src: reasoned name. A visitor that applies each item to its target and records that something was applied.
struct ApplyItemVisitor {
    uint32_t BuildABot_lambda_2c232a36_operator_call(AppliedItem* item);

    ApplyTarget** target;  // 00
    bool* applied;         // 08
};

// Applies a non-null item to the target with the target's mode and the flag set, marks the visit as having
// applied something, and asks for the next item.
uint32_t ApplyItemVisitor::BuildABot_lambda_2c232a36_operator_call(AppliedItem* item)
{
    if (item) {
        ApplyTarget* to = *target;
        to->BuildABot_ModTreeNode_AddChild(item, to->mode, true);
        *applied = true;
    }
    return 1;
}

// @f4 0x1409ea020  game/interface/BuildABot.cpp:478
namespace ns_BuildABot_lambda_375966a2_operator_call {
// src: reasoned name. The functor's context: a byte at +0x4c is passed on.
struct VisitContext020 {
    char unk00[0x4c];
    uint8_t mode;  // 4C
};

void BuildABot_ModTreeNode_AddChild(VisitContext020* context, void* item, uint8_t mode, bool flag);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item with the context's mode and true when
// there is one; asks to continue.
uint32_t BuildABot_lambda_375966a2_operator_call(VisitContext020* const* functor, void* apKeyword)
{
    if (apKeyword) {
        VisitContext020* context = *functor;
        BuildABot_ModTreeNode_AddChild(context, apKeyword, context->mode, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_375966a2_operator_call

// @f4 0x1409ea470  game/interface/BuildABot.cpp:2512
namespace ns_BuildABot_ChangeRace {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESFileArray;
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int formID);

    void* vtable;                // 00
    TESFileArray* sourceFiles;           // 08
    unsigned int formFlags;      // 10
    unsigned int formID;         // 14
    unsigned short inGameFormFlags;  // 18
    unsigned char formType;      // 1a
};

class TESBoundObject;

// src: PC_PDB_2019 (ExtraDataList, reduced)
class ExtraDataList
{
public:
    bool RemoveExtra(unsigned char type);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* pObject, bool bForce);
};

enum RESET_3D_FLAGS
{
    RESET_3D_SKIN = 4
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    void Clear3DUpdateFlag(RESET_3D_FLAGS flag);
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    void SetScale(float scale);

    char pad[0xe0];
    TESBoundObject* pObjectReference;   // e0
    char pad2[0x18];
    ExtraDataList* pExtraList;          // 100
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    void DispelPermanentMagic(bool a, bool b, bool c, bool d, bool e);
    void UpdateMagic(float delta);
    void SwitchRace(TESRace* pRace, bool a, bool b);
    void Reset3D(bool bReloadAll, unsigned int additionalFlags, bool bQueueReset, unsigned int excludeFlags);

    char pad3[0x1f8];
    AIProcess* pCurrentProcess;         // 300
};


// BSTHashMap<unsigned int, unsigned int> entry
struct RaceMapEntry
{
    unsigned int key;       // 00
    unsigned int value;     // 04
    RaceMapEntry* next;     // 08
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable>, reduced)
struct RaceMap
{
    __forceinline RaceMapEntry* find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceMapEntry* pResult = 0;
        if (entries) {
            RaceMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned int key, unsigned int& arValue) const
    {
        RaceMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;      // 0c
    char unk10[0x8];
    RaceMapEntry* sentinel;     // 18
    char unk20[0x8];
    RaceMapEntry* entries;      // 28
};

// The robot workbench data: the list of robot forms and the selected one.
struct BuildABotData
{
    char unk00[0x20];
    BSTArrayHeapAllocator robots;   // 20 (BSTArray<TESForm*>)
    BSTArrayBase robotsSize;        // 30
    char unk34[0x14];
    unsigned int selected;      // 48
};

extern BuildABotData* BuildABot_pCurrentModNode;
extern RaceMap BuildABot_ModFormToRaceFormMap;           // robot form ID -> race form ID
extern bool BuildABot_bQueueAnimInit;
extern bool BuildABot_InitializedAnimation;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pBuffer;             // scrap buffer
extern ScrapHeap* BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap;
extern unsigned int BuildABot_AnimLoadFormBuffer_Buffer_uiSize;
extern unsigned __int64 BuildABot_AnimLoadFormBuffer_iBufferSize;

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea470
void ChangeRace(Actor& arRobot)
{
    BuildABotData* pData = BuildABot_pCurrentModNode;
    if (pData && pData->selected < pData->robotsSize.size) {
        TESForm* pRobot = ((TESForm**)pData->robots.data)[pData->selected];
        if (pRobot) {
            unsigned int raceID;
            if (BuildABot_ModFormToRaceFormMap.GetAt(pRobot->formID, raceID)) {
                TESForm* pRace = TESForm::GetFormByNumericID(raceID);
                if (pRace && pRace->formType == 0x11) {
                    arRobot.DispelPermanentMagic(true, true, true, true, true);
                    arRobot.UpdateMagic(0.0f);
                    arRobot.SwitchRace((TESRace*)pRace, false, false);
                    arRobot.pCurrentProcess->Clear3DUpdateFlag(RESET_3D_SKIN);
                    arRobot.pExtraList->RemoveExtra(0xba);
                    arRobot.pExtraList->CreateInstanceData(arRobot.pObjectReference, true);
                    arRobot.SetScale(1.0f);
                    arRobot.Reset3D(false, 0, false, 4);
                    BuildABot_bQueueAnimInit = true;
                    BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap->Deallocate(BuildABot_AnimLoadFormBuffer_Buffer_pBuffer);
                    BuildABot_AnimLoadFormBuffer_Buffer_pBuffer = 0;
                    BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap = 0;
                    BuildABot_AnimLoadFormBuffer_Buffer_uiSize = 0;
                    BuildABot_AnimLoadFormBuffer_iBufferSize = 0;
                    BuildABot_InitializedAnimation = false;
                }
            }
        }
    }
}
}
}   // namespace ns_BuildABot_ChangeRace

// @f4 0x1409ea630  game/interface/BuildABot.cpp:2557
namespace ns_BuildABot_UpdateRobot3D {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Actor;

class AIProcess;
struct Actor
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
    virtual void* Set3DUpdateFlag(int);
    uint8_t pad8[0xc];
    int iFormID; // +0x14
    uint8_t pad18[0x2];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0x2d];
    unsigned char m48; // +0x48
    uint8_t pad49[0x2b7];
    AIProcess* pCurrentProcess; // +0x300
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj40
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x4];
    int m14; // +0x14
    uint8_t pad18[0x10];
    void* m28; // +0x28
};

extern int BuildABot_AnimLoadFormBuffer_Buffer_uiSize;
extern unsigned char AnimationStreamSaveGame_vftable[];
extern unsigned char BuildABot_Inpsect3dConnectPointsForModNodes;
extern unsigned char BuildABot_bQueueAnimInit;
extern unsigned char BuildABot_AnimLoadFormBuffer[];
extern unsigned char BuildABot_AnimLoadFormBuffer_cVersion;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pBuffer;
extern void* BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap;
extern void* BuildABot_AnimLoadFormBuffer_iBufferSize;
extern void* pSaveLoadManager;
void* BGSLoadGameBuffer_CopyBuffer(void*, void*, int);
void* IAnimationGraphManagerHolder_SaveAnimationGraphManager(void*, void*, unsigned char);
unsigned char BGSSaveLoadManager_GetMinorVersion(void*);
void* BGSSaveFormBuffer_ctor(void*);
void* BGSSaveFormBuffer_SetHeader(void*, int, int, int, unsigned char);
void* BGSSaveGameBuffer_dtor(void*);
void* AIProcess_Update3dModel(void*, Actor*, unsigned char);
void* AnimationStreamSaveGame_dtor(void*);
void* ScrapHeap_Deallocate(void*, void*);

namespace BuildABot
{
// src: PC_PDB_2019 0x1409ea630
void UpdateRobot3D(Actor& arRobot)
{
    StackObj40 saveFormBuffer;
    StackObj30 saveStream;
    BuildABot_Inpsect3dConnectPointsForModNodes = 1;
    arRobot.Set3DUpdateFlag(0x33);
    if (arRobot.pCurrentProcess != 0)
    {
        if (BuildABot_bQueueAnimInit == 0)
        {
            ScrapHeap_Deallocate(BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap, BuildABot_AnimLoadFormBuffer_Buffer_pBuffer);
            BuildABot_AnimLoadFormBuffer_Buffer_pBuffer = 0;
            BuildABot_AnimLoadFormBuffer_Buffer_pScrapHeap = 0;
            BuildABot_AnimLoadFormBuffer_Buffer_uiSize = 0;
            BuildABot_AnimLoadFormBuffer_iBufferSize = 0;
            BGSSaveFormBuffer_ctor(&saveFormBuffer);
            int value4 = arRobot.cFormType;
            int value5 = arRobot.iFormID;
            unsigned char result4 = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
            BGSSaveFormBuffer_SetHeader(&saveFormBuffer, value5, 0x10000000, value4, result4);
            saveStream.m0 = AnimationStreamSaveGame_vftable;
            saveFormBuffer.m28 = &arRobot;
            saveStream.m8 = &saveFormBuffer;
            IAnimationGraphManagerHolder_SaveAnimationGraphManager(&arRobot.m48, &saveStream, 1);
            BGSLoadGameBuffer_CopyBuffer(BuildABot_AnimLoadFormBuffer, saveFormBuffer.m8, saveFormBuffer.m14);
            unsigned char result8 = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
            BuildABot_AnimLoadFormBuffer_cVersion = result8;
            AnimationStreamSaveGame_dtor(&saveStream);
            BGSSaveGameBuffer_dtor(&saveFormBuffer);
        }
        AIProcess_Update3dModel(arRobot.pCurrentProcess, &arRobot, 1);
        BuildABot_bQueueAnimInit = 1;
    }
}
}
}   // namespace ns_BuildABot_UpdateRobot3D

// @f4 0x1409eaaf0  game/interface/BuildABot.cpp:578
namespace ns_BuildABot_InitializeToIdleAnimation {
class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  ~BSFixedString() throw();
};
class TESIdleForm;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState() throw();
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState() throw();

namespace BuildABot {
// src: PC_PDB_2019 0x1409eaaf0
bool InitializeToIdleAnimation(Actor &arActor, bool abInstant) {
  BGSAction *pAction = abInstant ? AnimationSystemUtils_GetDefaultObjectForActionInstantInitializeToBaseState() : AnimationSystemUtils_GetDefaultObjectForActionInitializeToBaseState();
  TESActionData instantActionData(ActionInput::Normal, &arActor, pAction, 0, ActionInput::Data(0));
  bool bResult = instantActionData.DoIt();
  BGSDefaultObjectManager &rTurnDefaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  TESActionData turnStopActionData(ActionInput::Normal, &arActor, rTurnDefaults.objects[98], 0,
                                   ActionInput::Data(0));
  turnStopActionData.DoIt();
  BGSDefaultObjectManager &rMoveDefaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  TESActionData moveStopActionData(ActionInput::Normal, &arActor, rMoveDefaults.objects[95], 0,
                                   ActionInput::Data(0));
  moveStopActionData.DoIt();
  return bResult;
}
} // namespace BuildABot
}   // namespace ns_BuildABot_InitializeToIdleAnimation

// @f4 0x1409eace0  game/interface/BuildABot.cpp:602
namespace ns_BuildABot_InitializeAnimation {
// The thread flag read into the lookup context.  src: reasoned name
extern "C" uint8_t BuildABot_bEnabled;

// The sticky flag set when the step reports success.  src: reasoned name
extern "C" uint8_t BuildABot_InitializedAnimation;

// The intrusively reference-counted object handed back by the query.
// src: reasoned name
class BSAnimationGraphManager {
public:
    virtual void Delete(uint32_t uiFree);   // +0x00
    virtual void ProcessEvent();               // +0x08

    long uiRefCount;                       // +0x08
};

// Releases the object, deleting it when the count reaches zero.  src: reasoned name
inline void ReleaseResult(BSAnimationGraphManager* pObject)
{
    if (pObject != NULL && _InterlockedDecrement(&pObject->uiRefCount) == 0)
        pObject->Delete(1);
}

// The local lookup context.  src: reasoned name
struct LookupContext {
    void* m_pSelf;      // +0x00
    uint8_t m_ucFlag;   // +0x08
};

// The query object at owner+0x48; its slot-0x20 virtual fills the result.
// src: reasoned name
class IAnimationGraphManagerHolder {
public:
    virtual void Unknown00();   // +0x00
    virtual void NotifyAnimationGraphImpl();   // +0x08
    virtual void EventSuccessfullyProcessed();   // +0x10
    virtual void ModifyInitialAnimationStateImpl();   // +0x18
    virtual bool GetResult(BSAnimationGraphManager** ppResult);  // +0x20
};

// The step object: the query at +0x48.  src: reasoned name
struct Actor {
    char pad00[0x48];
    IAnimationGraphManagerHolder m_kQuery;   // +0x48
};

// Applies the context to the result.  src: reasoned name
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(BSAnimationGraphManager* pResult, LookupContext** ppContext);

// Runs the step and returns whether it succeeded.  src: reasoned name
extern "C" bool BuildABot_InitializeToIdleAnimation(Actor* pOwner, bool bArg);

// Queries the current result, forwards it, and records success.
// src: reasoned name
bool BuildABot_InitializeAnimation(Actor& pOwner)
{
    LookupContext moveRegisterFunctor;
    moveRegisterFunctor.m_ucFlag = BuildABot_bEnabled;
    moveRegisterFunctor.m_pSelf = &pOwner;

    BSAnimationGraphManager* pResult = NULL;
    LookupContext* hkbgraphVisitor = &moveRegisterFunctor;
    if (pOwner.m_kQuery.GetResult(&pResult))
        BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(pResult, &hkbgraphVisitor);

    ReleaseResult(pResult);

    bool bResult = BuildABot_InitializeToIdleAnimation(&pOwner, false);
    BuildABot_InitializedAnimation = bResult ? 1 : BuildABot_InitializedAnimation;
    return bResult;
}
}   // namespace ns_BuildABot_InitializeAnimation

// @f4 0x1409ead80  game/interface/BuildABot.cpp:617
namespace ns_BuildABot_FillModSwapData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown_Tuple {
    Unknown_Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown_AddReplacement {
    Unknown_Array* replacements;
    const TESForm** original;
};

// A form list.  src: f4decomp_symbols.json (BGSListForm)
class BGSListForm : public TESForm {
public:
    // src: f4decomp_symbols.json (BGSListForm::QSizeOfArray)
    uint32_t QSizeOfArray() const;
    // src: f4decomp_symbols.json (BGSListForm::GetItemAtIndex)
    const TESForm* GetItemAtIndex(uint32_t auiIndex) const;
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void ForEachInList(Unknown_AddReplacement& arFunc) const;
};

namespace BuildABot {
    void FillModSwapData(Unknown_Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList);
}

// Pairs each object mod of arOriginalModList with the mod (or list of mods) at the same place in arReplacementModList.
// src: PC_PDB_2019 0x1409ead80
void BuildABot::FillModSwapData(Unknown_Array& arReplacementA, const BGSListForm& arOriginalModList, const BGSListForm& arReplacementModList)
{
    uint32_t count = arOriginalModList.QSizeOfArray();
    for (uint32_t i = 0; i < count; ++i) {
        const TESForm* poriginalMod = arOriginalModList.GetItemAtIndex(i);
        const TESForm* replacement = arReplacementModList.GetItemAtIndex(i);
        if (poriginalMod && poriginalMod->cFormType == 0x90) {
            if (replacement) {
                if (replacement->cFormType == 0x5e) {
                    Unknown_AddReplacement addReplacement;
                    addReplacement.replacements = &arReplacementA;
                    addReplacement.original = &poriginalMod;
                    static_cast<const BGSListForm*>(replacement)->ForEachInList(addReplacement);
                } else if (replacement->cFormType == 0x90) {
                    arReplacementA.Add(Unknown_Tuple(poriginalMod->iFormID, replacement->iFormID));
                }
            } else {
                arReplacementA.Add(Unknown_Tuple(poriginalMod->iFormID, 0));
            }
        }
    }
}
}   // namespace ns_BuildABot_FillModSwapData

// @f4 0x1409eaf40  game/interface/BuildABot.cpp:632
namespace ns_BuildABot_lambda_c26b93d3_operator_call {
struct Pair
{
    uint32_t first;
    uint32_t second;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

struct Form
{
    char pad[0x14];
    uint32_t id;
    char pad2[2];
    uint8_t type;
};


struct Collector
{
    Array* array;
    Form** source;
};

int BuildABot_lambda_c26b93d3_operator_call(Collector* self, Form* apForm)
{
    if (apForm && apForm->type == 0x90) {
        uint32_t first = (*self->source)->id;
        uint32_t second = apForm->id;
        Array* array = self->array;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Pair));
        Pair* slot = (Pair*)array->data + index;
        if (slot) {
            slot->first = first;
            slot->second = second;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_c26b93d3_operator_call

// @f4 0x1409eaff0  game/interface/BuildABot.cpp:742
namespace ns_BuildABot_lambda_f3564348_operator_call {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t data, uint32_t seed);
}


template <class Key> struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize> struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits> struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* entries, uint32_t hash, const key_type& key, const mapped_type& value, Functor& functor);

    uint32_t unk00;       // +0x00
    uint32_t size;        // +0x04
    uint32_t capacity;    // +0x08
    uint32_t free;        // +0x0C
    uint32_t lastFree;    // +0x10
    uint32_t unk14;       // +0x14
    entry_type* sentinel; // +0x18
    entry_type* entries;  // +0x20
};

template <class Traits> struct BSTScatterTableBase : BSTScatterTableKernel<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    // Adds or replaces the value for key, growing the table until it fits.
    bool Insert(const key_type& key, const mapped_type& value) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        uint32_t hash = crc;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, hash, key, value, functor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> >
    FormIDMap;

extern FormIDMap BuildABot_ModFormToRaceFormMap_at_8;

class TESFileArray;
class TESForm {
public:
    const void* const* vtable; // +0x00
    TESFileArray* sourceFiles;         // +0x08
    uint32_t formFlags;        // +0x10
    uint32_t formID;           // +0x14
    uint16_t inGameFormFlags;  // +0x18
    uint8_t formType;          // +0x1A
};

// Visitor over the mod forms: records each object mod (form type 0x90) in the map with the captured value.
struct RecordModFormVisitor {
    int BuildABot_lambda_f3564348_operator_call(TESForm* apModForm) const;

    const uint32_t& value;
};

int RecordModFormVisitor::BuildABot_lambda_f3564348_operator_call(TESForm* apModForm) const
{
    if (apModForm && apModForm->formType == 0x90) {
        uint32_t formID = apModForm->formID;
        BuildABot_ModFormToRaceFormMap_at_8.Insert(formID, value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_f3564348_operator_call

// @f4 0x1409eb0d0  game/interface/BuildABot.cpp:798
namespace ns_BuildABot_lambda_7f379cf0_operator_call {
struct Node
{
    char pad00[0x14];
    uint32_t value;
    char pad18[2];
    uint8_t type;
};

struct Holder
{
    Node** node;
};

struct Pair
{
    uint32_t first;
    uint32_t second;
};

struct Slot
{
    Node** target;
};

extern BSTArrayHeapAllocator BuildABot_ModExclusionA;
extern BSTArrayBase BuildABot_ModExclusionA_iSize;

void BGSListForm_ForEachInList_lambda_64928907(Node* node, Slot* slot);

int BuildABot_lambda_7f379cf0_operator_call(Holder* self, Node* apExclusionMod)
{
    if (apExclusionMod && apExclusionMod->type == 0x90)
    {
        Node* node = *self->node;
        if (node->type == 0x90)
        {
            uint32_t otherValue = apExclusionMod->value;
            uint32_t nodeValue = node->value;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BuildABot_ModExclusionA);
            uint32_t capacity = BuildABot_ModExclusionA.capacity;
            uint32_t index = BuildABot_ModExclusionA_iSize.AddUninitialized(functor, capacity, sizeof(Pair));
            Pair* element = &((Pair*)BuildABot_ModExclusionA.data)[index];
            if (element)
            {
                element->first = otherValue;
                element->second = nodeValue;
            }
        }
        else
        {
            Slot slot = { &apExclusionMod };
            BGSListForm_ForEachInList_lambda_64928907(node, &slot);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_7f379cf0_operator_call

// @f4 0x1409eb1a0  game/interface/BuildABot.cpp:827
namespace ns_BuildABot_lambda_d2a1c1bd_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult BuildABot_lambda_d2a1c1bd_operator_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::BuildABot_lambda_d2a1c1bd_operator_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BuildABot_lambda_d2a1c1bd_operator_call

// @f4 0x1409eb240  game/interface/BuildABot.cpp:843
namespace ns_BuildABot_lambda_a986462d_operator_call {
// src: reasoned name. A pair of 32-bit ids.
struct IdPair {
    IdPair(const IdPair& other) : first(other.first), second(other.second) {}

    uint32_t first;   // 00
    uint32_t second;  // 04
};

// A BSTArray of id pairs on the engine heap.
struct IdPairArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern IdPairArray BuildABot_ModExclusionA;  // the pairs already known (stored mirrored)
extern IdPairArray BuildABot_DirectionalExclusionA;  // the pairs queued for adding

// src: reasoned name (a visitor callback). Queues the pair unless its mirror is already known; always asks
// for the next item.
uint32_t BuildABot_lambda_a986462d_operator_call(void* visitor, const IdPair* exclusionAndRemovalForms)
{
    uint32_t count = BuildABot_ModExclusionA.size;
    uint32_t second = exclusionAndRemovalForms->second;
    uint32_t first = exclusionAndRemovalForms->first;
    uint32_t index = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        const IdPair& known = static_cast<IdPair*>(BuildABot_ModExclusionA.data)[i];
        if (known.first == second && known.second == first) {
            index = i;
        }
    }
    if (index == static_cast<uint32_t>(-1)) {
        uint32_t capacity = BuildABot_DirectionalExclusionA.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BuildABot_DirectionalExclusionA);
        uint32_t slot = BuildABot_DirectionalExclusionA.AddUninitialized(allocator, capacity, sizeof(IdPair));
        if (slot != static_cast<uint32_t>(-1)) {
            new (&static_cast<IdPair*>(BuildABot_DirectionalExclusionA.data)[slot]) IdPair(*exclusionAndRemovalForms);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_a986462d_operator_call

// @f4 0x1409eb300  game/interface/BuildABot.cpp:850
namespace ns_BuildABot_lambda_a986462d_helper_func_cdecl {
// src: reasoned name. A pair of 32-bit values.
struct ValuePair300 {
    uint32_t first;
    uint32_t second;
};

void BuildABot_lambda_a986462d_operator_call(void* owner, ValuePair300* pair);  // the call

// src: reasoned name. Passes a copy of the pair to 0x1409eb240 with no owner.
void BuildABot_lambda_a986462d_helper_func_cdecl(const ValuePair300* pair)
{
    ValuePair300 copy;
    copy.first = pair->first;
    copy.second = pair->second;
    BuildABot_lambda_a986462d_operator_call(0, &copy);
}
}   // namespace ns_BuildABot_lambda_a986462d_helper_func_cdecl

// @f4 0x1409eb350  game/interface/BuildABot.cpp:873
namespace ns_BuildABot_lambda_f060e465_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

extern unsigned char BuildABot_AssignedModToIndexMap_at_8[];
extern void* BuildABot_AssignedModToIndexMap_pTable;
unsigned char BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_uint_uchar(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);

int BuildABot_lambda_f060e465_operator_call(Object2* apArg1, Object* apArg2)
{
    int tmp;
    unsigned char tmp2;
    int tmp3;
    char tmp4;
    if (apArg2 != 0 && apArg2->m1a == 0x90)
    {
        int value2 = apArg1->m0->m0;
        tmp = apArg2->m14;
        int value3 = apArg2->m14;
        tmp2 = value2;
        BSCRC32_GenerateCRC_2(&tmp3, value3, 0);
        int value4 = tmp3;
        if ((BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(BuildABot_AssignedModToIndexMap_at_8, BuildABot_AssignedModToIndexMap_pTable, tmp3, &tmp, &tmp2, &tmp4)) == 0)
        {
            do
            {
                BSTScatterTableBase_Rehash_uint_uchar(BuildABot_AssignedModToIndexMap_at_8);
            } while ((BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(BuildABot_AssignedModToIndexMap_at_8, BuildABot_AssignedModToIndexMap_pTable, value4, &tmp, &tmp2, &tmp4)) == 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_f060e465_operator_call

// @f4 0x1409eb420  game/interface/BuildABot.cpp:890
namespace ns_BuildABot_lambda_c21c5f34_operator_call {
struct Entry
{
    void* key;
    Entry* next;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t type;
};

extern uint32_t BuildABot_EquipWeapFirstKeywords_uiSize;
extern uint32_t BuildABot_EquipWeapFirstKeywords_uiFree;
extern uint32_t BuildABot_EquipWeapFirstKeywords_uiLastFree;
extern uint8_t BuildABot_EquipWeapFirstKeywords_at_8;
extern Entry* BuildABot_EquipWeapFirstKeywords_pTerminator;
extern Entry* BuildABot_EquipWeapFirstKeywords_pTable;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(uint8_t* table);

int BuildABot_lambda_c21c5f34_operator_call(void* context, Object* object)
{
    if (object == 0 || object->type != 4)
        return true;

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, object, 0);
    uint32_t h = hash;

    Entry* freeSlot = 0;
    for (;;)
    {
        Entry* table = BuildABot_EquipWeapFirstKeywords_pTable;
        if (table == 0)
            goto grow;

        uint32_t mask = BuildABot_EquipWeapFirstKeywords_uiSize - 1;
        uint32_t index = h & mask;
        Entry* head = &table[index];

        if (head->next == 0)
        {
            Entry* sentinel = BuildABot_EquipWeapFirstKeywords_pTerminator;
            head->key = object;
            head->next = sentinel;
            --BuildABot_EquipWeapFirstKeywords_uiFree;
            return true;
        }

        Entry* current = head;
        do
        {
            if (current->key == object)
                return true;
            current = current->next;
        } while (current != BuildABot_EquipWeapFirstKeywords_pTerminator);

        if (BuildABot_EquipWeapFirstKeywords_uiFree != 0)
            goto insert;

    grow:
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(&BuildABot_EquipWeapFirstKeywords_at_8);
        continue;

    insert:
        uint32_t hint = BuildABot_EquipWeapFirstKeywords_uiLastFree;
        do
        {
            hint = (hint - 1) & mask;
            BuildABot_EquipWeapFirstKeywords_uiLastFree = hint;
            Entry* slot = &table[hint];
            if (slot->next == 0)
                freeSlot = slot;
        } while (freeSlot == 0);

        --BuildABot_EquipWeapFirstKeywords_uiFree;

        uint32_t rehash;
        BSCRC32_GenerateCRC_uint64(&rehash, head->key, 0);
        uint32_t newIndex = rehash & (BuildABot_EquipWeapFirstKeywords_uiSize - 1);
        Entry* target = &table[newIndex];

        if (head == target)
        {
            Entry* next = head->next;
            freeSlot->key = object;
            freeSlot->next = next;
            head->next = freeSlot;
        }
        else
        {
            Entry* previous = target;
            while (previous->next != head)
            {
                Entry** field = &previous->next;
                previous = *field;
            }
            memcpy_s(freeSlot, sizeof(Entry), head, sizeof(Entry));
            previous->next = freeSlot;
            head->next = BuildABot_EquipWeapFirstKeywords_pTerminator;
            head->key = object;
        }
        return true;
    }
}
}   // namespace ns_BuildABot_lambda_c21c5f34_operator_call

// @f4 0x1409eb5e0  game/interface/BuildABot.cpp:807
namespace ns_BuildABot_lambda_64928907_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

struct ModEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t uiFormID;
    uint16_t unk18;
    uint8_t cFormType;
};

struct FormPair {
    uint32_t uiFirst;
    uint32_t uiSecond;

    FormPair(uint32_t a, uint32_t b) : uiFirst(a), uiSecond(b) {}
};

template <typename T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <typename T1, typename T2>
    void Add(T1 aFirst, T2 aSecond) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        new (static_cast<T*>(data) + idx) T(aFirst, aSecond);
    }
};

extern BSTArray<FormPair> BuildABot_ModExclusionA;

struct BuildABotVisitor {
    ModEntry** ppOwnerMod;

    BSContainer::ForEachResult BuildABot_lambda_64928907_operator_call(ModEntry* apRemovalMod) const;
};

// src: PC_PDB_2019 0x1409eb5e0
BSContainer::ForEachResult BuildABotVisitor::BuildABot_lambda_64928907_operator_call(ModEntry* apRemovalMod) const {
    if (apRemovalMod && apRemovalMod->cFormType == 0x90) {
        uint32_t ownerID = (*ppOwnerMod)->uiFormID;
        uint32_t removalID = apRemovalMod->uiFormID;
        BuildABot_ModExclusionA.Add(ownerID, removalID);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BuildABot_lambda_64928907_operator_call

// @f4 0x1409eb780  game/interface/BuildABot.cpp:918
namespace ns_BuildABot_lambda_afbc0fb9_operator_call {
struct SelectableEntry;

struct Mod {
    uint8_t unk00[0xc0];
    uint16_t unkC0;
};

struct List {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    void** items;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t index;
};

struct Context {
    void** unk00;
    void** unk08;
    uint8_t* flag;
};

extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t formId);
void* BuildABot_FindModTreeNode_BGSKeyword(void* manager, void* form, uint8_t flag);
void BuildABot_ModTreeNode_SetSelectedMod(SelectableEntry*, void*);
void BGSObjectInstanceExtra_AddMod(void* target, Mod* form, uint8_t flag, bool a, bool b);

int BuildABot_lambda_afbc0fb9_operator_call(Context* context, Mod* arMod, uint8_t aIndex)
{
    if (!BGSKeyword_GetTypedKeywordByIndex(2, arMod->unkC0))
        return BSContainer::Continue;

    void* resolved = BGSKeyword_GetTypedKeywordByIndex(2, arMod->unkC0);
    void* list = BuildABot_FindModTreeNode_BGSKeyword(BuildABot_pModRootNode, resolved, aIndex);
    if (BuildABot_pCurrentModNode == list || list == 0)
        return BSContainer::Continue;

    List* typedList = (List*)list;
    void* entry;
    if (typedList->index < typedList->count)
        entry = typedList->items[typedList->index];
    else
        entry = 0;

    if (entry == arMod)
        return BSContainer::Continue;

    BuildABot_ModTreeNode_SetSelectedMod(reinterpret_cast<SelectableEntry*>(list), arMod);

    void* current = *context->unk00;
    if (current != *context->unk08 && current != 0)
        BGSObjectInstanceExtra_AddMod(current, arMod, aIndex, true, true);

    *context->flag = 1;
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_afbc0fb9_operator_call

// @f4 0x1409eb870  game/interface/BuildABot.cpp:1089
extern "C" {
    void BuildABot_CollectModsUnderNode(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t BuildABot_lambda_bb5ba120_operator_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        BuildABot_CollectModsUnderNode(value, self->unk_field_0);
    }

    return 1;
}

// @f4 0x1409ebaf0  game/interface/BuildABot.cpp:1110
namespace ns_BuildABot_lambda_0d46497f_operator_call {
// src: PC_PDB_2019 0x1409ebaf0 (declaration types; members are read and written at byte offsets)

extern uint8_t BSConnectPoint_ChildOrigin_TagS[];
uint64_t BSTObjectArena_Add_BSGeometry(uint64_t, uint64_t);
uint8_t* BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint8_t* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve(uint8_t*);
uint8_t* NiObjectNET_GetExtraData(uint8_t*, uint8_t*);

uint32_t BuildABot_lambda_0d46497f_operator_call(uint64_t self, uint8_t* apAVObj)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    uint8_t* extraData;
    uint32_t t4;
    uint8_t* modFromID;
    uint64_t t6;
    uint64_t r7;
    uint64_t t8;
    uint8_t* reserve;
    t0 = *(uint64_t*)(apAVObj);
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(apAVObj);
    t2 = *(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40);
    if ((r1 != (uint64_t)0)) {
        extraData = NiObjectNET_GetExtraData((uint8_t*)r1, BSConnectPoint_ChildOrigin_TagS);
        if (((uint64_t)extraData != (uint64_t)0)) {
            t4 = *(uint32_t*)(extraData + 0x28);
            modFromID = BGSObjectInstanceExtra_GetModFromID(t4);
            if (((uint64_t)modFromID == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8)))) {
                if ((*(uint8_t*)(extraData + 0x2c) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x8) + 0x8))) {
                    BSTObjectArena_Add_BSGeometry(*(uint64_t*)((uint8_t*)(uint8_t*)self + 0x10), r1);
                    return BSVisit::Continue;
                } else {
                    return BSVisit::Continue;
                }
            } else {
                return BSVisit::Continue;
            }
        } else {
            return BSVisit::Continue;
        }
    } else {
        t6 = *(uint64_t*)(apAVObj);
        r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x30))(apAVObj);
        if ((r7 != (uint64_t)0)) {
            t8 = *(uint64_t*)((uint8_t*)(uint8_t*)self + 0x18);
            reserve = BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve((uint8_t*)t8);
            if (((uint64_t)reserve != (uint64_t)0)) {
                *(uint64_t*)(reserve) = (uint64_t)apAVObj;
                _InterlockedIncrement((long*)(apAVObj + 0x8));
                v0 = reserve;
            } else {
                v0 = 0;
            }
            v1 = v0;
        } else {
            v1 = 0;
        }
        return BSVisit::Continue;
    }
}
}   // namespace ns_BuildABot_lambda_0d46497f_operator_call

// @f4 0x1409ebfc0  game/interface/BuildABot.cpp:1236
namespace ns_BuildABot_SwapRace {

struct Container {
    void* unk00;
    void** items;
    void* unk10;
    uint32_t count;
    uint8_t unk1c[0x24];
    void* selected;
};

extern void* RobotWorkBench_LegsKeyword_pForm;
extern void* BuildABot_pModRootNode;
extern void* BuildABot_pCurrentModNode;

void* BuildABot_FindModTreeNode_BGSKeyword(void* item, void* needle, uint8_t flags);
void BuildABot_ChangeRace(TESObjectREFR* context);

void BuildABot_SwapRace(TESObjectREFR& arRobot)
{
    void* needle = RobotWorkBench_LegsKeyword_pForm;
    if (needle == 0)
        return;

    Container* container = (*reinterpret_cast<Container**>(&BuildABot_pModRootNode));
    if (container == 0)
        return;

    void* found = 0;
    void* saved = BuildABot_pCurrentModNode;

    if (container->selected == needle) {
        found = container;
    } else {
        uint32_t count = container->count;
        uint32_t index = 0;
        if (count != 0) {
            do {
                if (found)
                    break;
                void* item = (container->items)[index];
                if (item)
                    found = BuildABot_FindModTreeNode_BGSKeyword(item, needle, 0xff);
                ++index;
            } while (index < count);
        }
    }

    if (found == 0)
        return;

    BuildABot_pCurrentModNode = found;
    BuildABot_ChangeRace(arRobot.cFormType == 0x41 ? &arRobot : 0);
    BuildABot_pCurrentModNode = saved;
}
}   // namespace ns_BuildABot_SwapRace

// @f4 0x1409ec0c0  game/interface/BuildABot.cpp:1260
namespace ns_BuildABot_lambda_f469b709_operator_call {
// The object the lookup runs on.  src: reasoned name
struct Object;

// The target record.  src: reasoned name
struct Target;

struct LookupOwner {
    Object* object;  // +0x00
};

// Registers the target with the object.  src: reasoned name
extern "C" void BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_Add(Object* object, Target** target);

// Records the resolved object on the target's second part.  src: reasoned name
extern "C" void BSTArray_ForEach_lambda_f469b709(void* part, Object** object);

// Registers the target, if there is one.  src: reasoned name
int32_t BuildABot_lambda_f469b709_operator_call(LookupOwner* self, Target* target)
{
    if (target != NULL)
    {
        Target* local = target;

        Object* object = self->object;
        BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_Add(object, &local);

        Object* copy = object;
        BSTArray_ForEach_lambda_f469b709(reinterpret_cast<char*>(local) + 8, &copy);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_f469b709_operator_call

// @f4 0x1409ec120  game/interface/BuildABot.cpp:1283
namespace ns_BuildABot_lambda_f3875e8c_operator_call {
// src: PC_PDB_2019 0x1409ec120
// Real name: <lambda_f3875e8ca8916f1b55a4da74238955a4>::operator()
// Original source file: Game/Interface/BuildABot.cpp

class BSScrapArrayAllocator;

struct BuildABotModEntry
{
	void* pMod;		// 0x00
	uint8_t ucIdx;	// 0x08
};

struct BuildABotModArray
{
	void* pAllocator;				// 0x00
	BuildABotModEntry* pData;		// 0x08
	uint32_t uiCapacity;			// 0x10
	uint32_t _pad14;				// 0x14
	BSTArrayBase arrayBase;			// 0x18
};

int BuildABot_lambda_f3875e8c_operator_call(BuildABotModArray** ppArray, void* arMod, uint8_t ucIdx)
{
	BuildABotModArray* pArray = *ppArray;
	uint32_t uiCapacity = pArray->uiCapacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)pArray);
	uint32_t uiIndex = pArray->arrayBase.AddUninitialized(functor, uiCapacity, 0x10);

	if (uiIndex != (uint32_t)-1)
	{
		BuildABotModEntry* pEntry = pArray->pData + uiIndex;
		if (pEntry)
		{
			pEntry->pMod = arMod;
			pEntry->ucIdx = ucIdx;
		}
	}

	return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_f3875e8c_operator_call

// @f4 0x1409ec1a0  game/interface/BuildABot.cpp:1469
namespace ns_BuildABot_HasModsWithRecipes {
namespace BGSMod { namespace Attachment { class Mod : public TESForm {}; } }

class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(TESForm const* pForm);
};

typedef BGSMod::Attachment::Mod const* ModPtr;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T const& operator[](uint32_t i) const { T const* p = (T const*)data; return *(p + (uint64_t)i); }
};

class BuildABot {
public:
    static bool HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA);
};

// src: PC_PDB_2019 0x1409ec1a0
bool BuildABot::HasModsWithRecipes(BSTArray<ModPtr, BSTArrayHeapAllocator> const& arModA)
{
    bool bFound = false;
    for (uint32_t i = 0; i < arModA.size && !bFound; ++i)
        bFound = (arModA[i] != nullptr) && (BGSConstructibleObject::FindRecipe(arModA[i]) != nullptr);
    return bFound;
}
}   // namespace ns_BuildABot_HasModsWithRecipes

// @f4 0x1409ec200  game/interface/BuildABot.cpp:1503
namespace ns_BuildABot_lambda_d84a282d_operator_call {
void BSShaderUtil_SetMaterialAlpha(void*, float, int);

int BuildABot_lambda_d84a282d_operator_call(void* apArg1, void* apGeom)
{
    BSShaderUtil_SetMaterialAlpha(apGeom, 1.0f, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_d84a282d_operator_call

// @f4 0x1409ec230  game/interface/BuildABot.cpp:1506
namespace ns_BuildABot_lambda_d84a282d_helper_func_cdecl {
void BSShaderUtil_SetMaterialAlpha(void*, float, int);

int BuildABot_lambda_d84a282d_helper_func_cdecl(void* apGeom)
{
    BSShaderUtil_SetMaterialAlpha(apGeom, 1.0f, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_d84a282d_helper_func_cdecl

// @f4 0x1409ec290  game/interface/BuildABot.cpp:1530
namespace ns_BuildABot_lambda_3981d107_operator_call {
// src: PC_PDB_2019 0x1409ec290

namespace BGSMod {
    namespace Attachment {
        struct Mod;
    }
}

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

typedef BSTTuple<const BGSMod::Attachment::Mod*, uint8_t> ModTuple;


template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? nullptr : (T*)data; }
    const T* begin() const { return empty() ? nullptr : data; }
    T* end() { return empty() ? nullptr : (T*)data + size; }
    const T* end() const { return empty() ? nullptr : data + size; }
};

typedef BSTArray<ModTuple, BSScrapArrayAllocator> ModScrapArray;

typedef struct {
    const BGSMod::Attachment::Mod* const* apExludedMod;
    void* captured_1;
} InnerClosure;

extern "C" uint32_t BuildABot_lambda_30e194a1_operator_call(void* closure, const ModTuple* item);

typedef struct {
    ModScrapArray* array;
    void* captured_1;

    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apExludedMod) const;
} lambda_3981d10734893980a0e46d7b2f8411af;

BSContainer::ForEachResult lambda_3981d10734893980a0e46d7b2f8411af::operator()(const BGSMod::Attachment::Mod* apExludedMod) const
{
    InnerClosure closure;
    closure.apExludedMod = &apExludedMod;
    closure.captured_1 = this->captured_1;

    for (const auto& item : *this->array) {
        if (BuildABot_lambda_30e194a1_operator_call(&closure, &item) != BSContainer::kContinue) {
            break;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BuildABot_lambda_3981d107_operator_call

// @f4 0x1409ec340  game/interface/BuildABot.cpp:1560
namespace ns_BuildABot_lambda_87b840ec_operator_call {
struct BSGeometry {
  virtual void Destroy() = 0;
  virtual void DeleteThis() = 0;
  volatile long references;
};
struct ModExtra {
  char extraData[0x28];
  unsigned modID;
  unsigned char index;
};
struct Mod;
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;
extern ModExtra *NiObjectNET_GetExtraData(BSGeometry *, const BSFixedString &);
extern Mod *BGSObjectInstanceExtra_GetModFromID(unsigned);
extern void BuildABot_VATSHighlightUtils_SetHightlightedAvObject(BSGeometry *);
extern void BSShaderUtil_SetMaterialAlpha(BSGeometry *, float, bool);
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const void *, unsigned);
extern float BuildABot_VATSHighlightUtils_fCurrentRemoveFade;
struct QueueAllocator {
  void *heap;
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct GeometrySet;
void BSTScatterTableBase_Rehash_NiPointer_BSGeometry(GeometrySet *);
struct GeometrySet {
  struct Entry {
    Entry(BSGeometry *value, Entry *link) : key(value) {
      if (value)
        _InterlockedIncrement(&value->references);
      key = value;
      next = link;
    }
    BSGeometry *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(BSGeometry *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, BSGeometry *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};

extern GeometrySet BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8;
struct ModAndIndex {
  Mod *mod;
  unsigned char index;
};
struct lambda_87b840ec8ae3dde552d1244bb67683b9 {
  ModAndIndex selected;
  void *context;
  bool *highlighted;
  ChunkQueue<ModAndIndex> *mods;
  int operator()(BSGeometry *apGeom) const;
};
// src: PC_PDB_2019 0x1409ec340
int lambda_87b840ec8ae3dde552d1244bb67683b9::operator()(
    BSGeometry *apGeom) const {
  if (apGeom) {
    ModExtra *extra = NiObjectNET_GetExtraData(apGeom, BSConnectPoint_ChildOrigin_TagS);
    if (extra) {
      Mod *mod = BGSObjectInstanceExtra_GetModFromID(extra->modID);
      if (selected.mod == mod && selected.index == extra->index) {
        *highlighted = true;
        BuildABot_VATSHighlightUtils_SetHightlightedAvObject(apGeom);
      } else {
        unsigned char index = extra->index;
        unsigned found = ~0u, i = 0;
        for (const ModAndIndex &item : *mods) {
          if (item.mod == mod && item.index == index) {
            found = i;
            break;
          }
          ++i;
        }
        if (found != ~0u) {
          BSShaderUtil_SetMaterialAlpha(apGeom, BuildABot_VATSHighlightUtils_fCurrentRemoveFade, false);
          _InterlockedIncrement(&apGeom->references);
          unsigned value = GeometrySet::hash(apGeom);
          for (;;) {
            GeometrySet::Entry *cells = BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.entries;
            if (cells) {
              unsigned mask = BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.capacity - 1;
              GeometrySet::Entry *home = BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.bucket(value);
              if (!home->next) {
                new (home) GeometrySet::Entry(apGeom, BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.sentinel);
                --BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeCount;
                break;
              }
              if (BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.contains(home, apGeom))
                break;
              GeometrySet::Entry *slot = 0;
              if (BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeCount) {
                do {
                  BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeIndex =
                      (BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeIndex - 1) & mask;
                  GeometrySet::Entry *entry = cells + BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeIndex;
                  if (!entry->next)
                    slot = entry;
                } while (!slot);
                --BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.freeCount;
                GeometrySet::Entry *prev =
                    cells + (size_t(BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.hash(home->key)) &
                             (BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.capacity - 1));
                if (home == prev) {
                  new (slot) GeometrySet::Entry(apGeom, home->next);
                  home->next = slot;
                } else {
                  while (prev->next != home)
                    prev = prev->next;
                  memcpy_s(slot, sizeof(GeometrySet::Entry), home,
                           sizeof(GeometrySet::Entry));
                  prev->next = slot;
                  new (home) GeometrySet::Entry(apGeom, BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8.sentinel);
                }
                break;
              }
            }
            BSTScatterTableBase_Rehash_NiPointer_BSGeometry(&BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8);
          }
          if (!_InterlockedDecrement(&apGeom->references))
            apGeom->DeleteThis();
        }
      }
    }
  }
  return 0;
}
}   // namespace ns_BuildABot_lambda_87b840ec_operator_call

// @f4 0x1409ec650  game/interface/BuildABot.cpp:1533
namespace ns_BuildABot_lambda_30e194a1_operator_call {
// Name fixed by the shared functor's RTTI/vtable mangling; declaration only.
class BSScrapArrayAllocator;

class Target {
public:
    void* unk00;
};

class Owner {
public:
    Target* unk00;
    void* unk08;
};

class Arg {
public:
    void* unk00;
    uint8_t unk08;
};

// The array handle embedded in the allocator block below (Q5 flagged stand-in).
class Arr {
public:
    uint32_t unk00;
    uint32_t unk04;
};

// Allocator block: two pointers, a count, a filler dword, and the array at +0x18 (Q5 flagged).
class ScrapAlloc {
public:
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    Arr unk18;
};

extern void* BuildABot_pModRootNode;

extern void* BuildABot_FindModTreeNode_BGSMod(void*, void*, uint8_t);
extern void BSTArrayBase_ctor(void*);
extern void BSTArrayBase_InitialReserve(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);
extern void BuildABot_CollectModsUnderNode(void*, void*);
extern void BSTArray_ForEach_lambda_e66688cd(void*, void*);
extern void BSScrapArrayAllocator_Deallocate(void*);
extern void BSTArrayBase_dtor(void*);

// Returns 1 on every path: guard on the expected target, then queue and process the entry.
int BuildABot_lambda_30e194a1_operator_call(Owner* owner, Arg* arModAndIdx)
{
    if (arModAndIdx->unk00 == owner->unk00->unk00) {
        void* entry = BuildABot_FindModTreeNode_BGSMod(BuildABot_pModRootNode, arModAndIdx->unk00, arModAndIdx->unk08);
        if (entry) {
            ScrapAlloc childrenOfExcludedModA;
            childrenOfExcludedModA.unk00 = 0;
            childrenOfExcludedModA.unk08 = 0;
            childrenOfExcludedModA.unk10 = 0;
            BSTArrayBase_ctor(&childrenOfExcludedModA.unk18);
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
                reinterpret_cast<BSScrapArrayAllocator*>(&childrenOfExcludedModA));
            BSTArrayBase_InitialReserve(&childrenOfExcludedModA.unk18, functor, 0x14, 0x10);
            BuildABot_CollectModsUnderNode(entry, &childrenOfExcludedModA);
            void* copied = owner->unk08;
            BSTArray_ForEach_lambda_e66688cd(&childrenOfExcludedModA, &copied);
            if (childrenOfExcludedModA.unk08 != 0) {
                BSScrapArrayAllocator_Deallocate(&childrenOfExcludedModA);
                childrenOfExcludedModA.unk18.unk00 = 0;
            }
            BSTArrayBase_dtor(&childrenOfExcludedModA.unk18);
            return BSContainer::Continue;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_30e194a1_operator_call

// @f4 0x1409ec770  game/interface/BuildABot.cpp:1543
namespace ns_BuildABot_lambda_e66688cd_operator_call {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

WordAndByte* BSTObjectArena_Reserve_Mod(void* table);  // the slot to fill (null when none)

// src: reasoned name. A holder of the table.
struct TableHolder {
    void* table;  // 00
};

// src: reasoned name (one instance of a visitor template). Copies the value into the table's slot, if any; always
// asks for more.
uint32_t BuildABot_lambda_e66688cd_operator_call(TableHolder* holder, const WordAndByte* arExcludedModAndIdx)
{
    WordAndByte* slot = BSTObjectArena_Reserve_Mod(holder->table);
    if (slot) {
        slot->word = arExcludedModAndIdx->word;
        slot->byte = arExcludedModAndIdx->byte;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_e66688cd_operator_call

// @f4 0x1409eccf0  game/interface/BuildABot.cpp:2090
namespace ns_BuildABot_lambda_1ef4ff48_operator_call {
// BuildABot_lambda_1ef4ff48_operator_call: the build-a-bot twin of the ExamineMenu loose-mod lambda 0x140b256e0 (src: PC_PDB_2019 for the
// sibling; this one's lambda and parameter names are reasoned). Lambdas get compiler-made names, so the closure is spelled out as a struct and the
// call operator keeps its address name. For each mod on the examined item that has a loose-mod item (and is not
// tagged with the default object keyword at 0xb18), gives the player that loose mod unless the item already
// carries the same mod at the same rank.

class TESBoundObject;
class TESObjectMISC;

// src: PC_PDB_2019 (BGSTypedKeywordValueArray<4>::HasKeyword)
template <int N>
class BGSTypedKeywordValueArray
{
public:
    bool HasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 (BGSMod::Attachment::Mod::GetLooseMod)
        class Mod
        {
        public:
            TESObjectMISC* GetLooseMod() const;

            char unk00[0xb0];
            BGSTypedKeywordValueArray<4> kKeywords;   // b0
        };
    }
}

// src: PC_PDB_2019 (BGSDefaultObjectManager, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance)
class BGSDefaultObjectManager
{
public:
    char unk000[0xb18];
    BGSKeyword* pModNoLooseModKeyword;   // b18 (reasoned name)
};


// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetModRank(unsigned int auiRank);

    volatile long iRefCount;        // 00
    BSExtraData* pHead;             // 08
    BSExtraData** ppTail;           // 10
    unsigned char* pPresence;       // 18
    unsigned int uiLockOwner;       // 20
    volatile long iLockCount;       // 24
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, BSTSmartPointer)
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
            delete pObject;
    }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                _InterlockedIncrement(&apObject->iRefCount);
            T* pOld = pObject;
            pObject = apObject;
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (TESObjectREFR::AddInventoryItem)
class TESObjectREFR
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, unsigned int auiCount,
                          TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apNewContainer);
};

extern TESObjectREFR* pPlayer_2;   // the player

// Callback state of the mod walk: finds whether the item already has this mod at this rank.
struct HasModAtRankFunctor
{
    const BGSMod::Attachment::Mod& rMod;
    const unsigned char& rRank;
    bool& rbFound;
};

// Wrapper the mod walk builds around a callback (skip flag, callback).
struct ModIndexDataVisitor
{
    const bool& rbSkipDisabled;
    HasModAtRankFunctor& rFunctor;
};

// The callback the mod walk is handed (a reference to the visitor).
struct BuildABotModFunctor
{
    ModIndexDataVisitor& rVisitor;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>)
class BGSObjectInstanceExtra
{
public:
    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    void ForEachMod(HasModAtRankFunctor& aFunctor, bool abSkipDisabled = false) const
    {
        ModIndexDataVisitor kVisitor = { abSkipDisabled, aFunctor };
        BuildABotModFunctor kFunctor = { kVisitor };
        ForEachModIndexData(kFunctor);
    }
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BuildABotAddLooseModFunctor
{
    BGSObjectInstanceExtra*& rpInstanceExtra;

    BSContainer::ForEachResult BuildABot_lambda_1ef4ff48_operator_call(const BGSMod::Attachment::Mod& arMod, unsigned char acRank, unsigned char acNewRank) const throw();
};

BSContainer::ForEachResult BuildABotAddLooseModFunctor::BuildABot_lambda_1ef4ff48_operator_call(const BGSMod::Attachment::Mod& arMod, unsigned char aIndex, unsigned char aRank) const throw()
{
    bool found = false;
    TESObjectMISC* pLooseMod = arMod.GetLooseMod();
    if (pLooseMod && !arMod.kKeywords.HasKeyword(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pModNoLooseModKeyword))
    {
        HasModAtRankFunctor kFunctor = { arMod, aIndex, found };
        rpInstanceExtra->ForEachMod(kFunctor);
        if (!found)
        {
            BSTSmartPointer<ExtraDataList> spExtra;
            spExtra = new ExtraDataList;
            spExtra->SetModRank(aRank);
            pPlayer_2->AddInventoryItem((TESBoundObject*)pLooseMod, spExtra, 1, 0, 0, 0);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BuildABot_lambda_1ef4ff48_operator_call

// @f4 0x1409ecef0  game/interface/BuildABot.cpp:2126
namespace ns_BuildABot_QModPreviewQueued {
extern uint8_t BuildABot_QueuedPreviewMod;

uint32_t BuildABot_QModPreviewQueued()
{
    return BuildABot_QueuedPreviewMod;
}
}   // namespace ns_BuildABot_QModPreviewQueued

// @f4 0x1409ed0d0  game/interface/BuildABot.cpp:2167
namespace ns_BuildABot_lambda_6fb9b56f_operator_call {
class IdTarget;

// src: modding community (TESForm: formID at +0x14)
struct TESForm {
    char unk00[0x14];
    uint32_t formID;  // 14
};

void BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(IdTarget* target, uint32_t* key, uint32_t* value);  // records the id

// src: reasoned name. A visitor recording the id of each form into its target.
struct RecordFormIdVisitor {
    uint32_t BuildABot_lambda_6fb9b56f_operator_call(TESForm* const& form);

    IdTarget* target;  // 00
};

// Records a non-null form's id (as both key and value) and asks for the next form.
uint32_t RecordFormIdVisitor::BuildABot_lambda_6fb9b56f_operator_call(TESForm* const& form)
{
    if (form) {
        uint32_t id = form->formID;
        BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(target, &id, &id);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_6fb9b56f_operator_call

// @f4 0x1409ed120  game/interface/BuildABot.cpp:2177
namespace ns_BuildABot_lambda_c18696e4_operator_call {
struct Form;
extern Form *TESForm_GetFormByNumericID(unsigned id);
void BSCRC32_GenerateCRC_uint64(unsigned *, const void *, unsigned);
struct FormSet;
void BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(FormSet *);
struct FormSet {
  struct Entry {
    Entry(Form *value, Entry *link) : key(value), next(link) {}
    Form *key;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(Form *key) {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  Entry *bucket(unsigned value) const {
    return entries + (static_cast<size_t>(value) & (capacity - 1));
  }
  bool contains(Entry *p, Form *key) const {
    do {
      if (p->key == key)
        return true;
      p = p->next;
    } while (p != sentinel);
    return false;
  }
};
struct FormPair {
  unsigned first, second;
  bool operator==(const FormPair &b) const {
    return first == b.first && second == b.second;
  }
};
struct FormReader;
struct LoadContext {
  FormReader *reader;
};
bool BSTBTreePolicy_QContainsKeyImpl_uint(FormReader *, unsigned *);
extern FormSet BuildABot_SelectionExcludedMods_at_8, BuildABot_SelectionDirectionalExcludedMods_at_8;
extern FormPair *BuildABot_DirectionalExclusionA;
extern unsigned BuildABot_DirectionalExclusionA_iSize;
int BuildABot_lambda_c18696e4_operator_call(LoadContext *context, FormPair *arModExlusion) {
  if (BSTBTreePolicy_QContainsKeyImpl_uint(context->reader, &arModExlusion->first)) {
    Form *form = TESForm_GetFormByNumericID(arModExlusion->second);
    if (form) {
      if (BSTBTreePolicy_QContainsKeyImpl_uint(context->reader, &arModExlusion->second)) {
        unsigned value = BuildABot_SelectionExcludedMods_at_8.hash(form);
        for (;;) {
          FormSet::Entry *cells = BuildABot_SelectionExcludedMods_at_8.entries;
          if (cells) {
            unsigned mask = BuildABot_SelectionExcludedMods_at_8.capacity - 1;
            FormSet::Entry *home = BuildABot_SelectionExcludedMods_at_8.bucket(value);
            if (!home->next) {
              new (home) FormSet::Entry(form, BuildABot_SelectionExcludedMods_at_8.sentinel);
              --BuildABot_SelectionExcludedMods_at_8.freeCount;
              break;
            }
            if (BuildABot_SelectionExcludedMods_at_8.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (BuildABot_SelectionExcludedMods_at_8.freeCount) {
              do {
                BuildABot_SelectionExcludedMods_at_8.freeIndex = (BuildABot_SelectionExcludedMods_at_8.freeIndex - 1) & mask;
                FormSet::Entry *entry = cells + BuildABot_SelectionExcludedMods_at_8.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --BuildABot_SelectionExcludedMods_at_8.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(BuildABot_SelectionExcludedMods_at_8.hash(home->key)) &
                           (BuildABot_SelectionExcludedMods_at_8.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = BuildABot_SelectionExcludedMods_at_8.sentinel;
                home->key = form;
              }
              break;
            }
          }
          BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&BuildABot_SelectionExcludedMods_at_8);
        }
      }
      unsigned found = ~0u;
      for (unsigned i = 0; i < BuildABot_DirectionalExclusionA_iSize && found == ~0u; ++i)
        if (BuildABot_DirectionalExclusionA[i] == *arModExlusion)
          found = i;
      if (found != ~0u) {
        unsigned value = BuildABot_SelectionDirectionalExcludedMods_at_8.hash(form);
        for (;;) {
          FormSet::Entry *cells = BuildABot_SelectionDirectionalExcludedMods_at_8.entries;
          if (cells) {
            unsigned mask = BuildABot_SelectionDirectionalExcludedMods_at_8.capacity - 1;
            FormSet::Entry *home =
                cells + (size_t(value) & static_cast<size_t>(mask));
            if (!home->next) {
              new (home) FormSet::Entry(form, BuildABot_SelectionDirectionalExcludedMods_at_8.sentinel);
              --BuildABot_SelectionDirectionalExcludedMods_at_8.freeCount;
              break;
            }
            if (BuildABot_SelectionDirectionalExcludedMods_at_8.contains(home, form))
              break;
            FormSet::Entry *slot = 0;
            if (BuildABot_SelectionDirectionalExcludedMods_at_8.freeCount) {
              do {
                BuildABot_SelectionDirectionalExcludedMods_at_8.freeIndex = (BuildABot_SelectionDirectionalExcludedMods_at_8.freeIndex - 1) & mask;
                FormSet::Entry *entry =
                    BuildABot_SelectionDirectionalExcludedMods_at_8.entries + BuildABot_SelectionDirectionalExcludedMods_at_8.freeIndex;
                if (!entry->next)
                  slot = entry;
              } while (!slot);
              --BuildABot_SelectionDirectionalExcludedMods_at_8.freeCount;
              FormSet::Entry *prev =
                  cells + (size_t(BuildABot_SelectionDirectionalExcludedMods_at_8.hash(home->key)) &
                           (BuildABot_SelectionDirectionalExcludedMods_at_8.capacity - 1));
              if (home == prev) {
                new (slot) FormSet::Entry(form, home->next);
                home->next = slot;
              } else {
                while (prev->next != home)
                  prev = prev->next;
                memcpy_s(slot, sizeof(FormSet::Entry), home,
                         sizeof(FormSet::Entry));
                prev->next = slot;
                home->next = BuildABot_SelectionDirectionalExcludedMods_at_8.sentinel;
                home->key = form;
              }
              break;
            }
          }
          BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&BuildABot_SelectionDirectionalExcludedMods_at_8);
        }
      }
    }
  }
  return true;
}
}   // namespace ns_BuildABot_lambda_c18696e4_operator_call

// @f4 0x1409ed740  game/interface/BuildABot.cpp:2330
extern unsigned char BuildABot_QueueRevertMod;
void BuildABot_QueuePreviewMod(int, int);

void BuildABot_RevertMod()
{
    BuildABot_QueuePreviewMod(0, 0);
    BuildABot_QueueRevertMod = 1;
}

// @f4 0x1409ed820  game/interface/BuildABot.cpp:2348
namespace ns_BuildABot_lambda_0180d530_operator_call {
uint64_t BGSKeywordForm_GetFormAsKeywordForm(uint64_t);
uint64_t BGSKeywordForm_GetInstanceKeywordData(uint64_t, uint64_t);
uint64_t BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(uint64_t, uint64_t);

extern unsigned char BuildABot_EquipWeapFirstKeywords_at_8[];

uint32_t BuildABot_lambda_0180d530_operator_call(uint64_t self, uint64_t arEquippedItem)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t pkeywordBase;
    uint64_t localState3;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x10);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x38);
    if ((static_cast<uint8_t>((value2 >> 2)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arEquippedItem);
    const uint64_t callResult1 = BGSKeywordForm_GetFormAsKeywordForm(value3);
    if (callResult1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arEquippedItem + 0x8);
    const uint64_t callResult2 = BGSKeywordForm_GetInstanceKeywordData(callResult1, value5);
    if (callResult2 == 0) {
        return BSContainer::Continue;
    }
    pkeywordBase = (callResult2 + 8);
    if ((callResult2 + 8) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value1 = value8;
    localState1.value2 = reinterpret_cast<uintptr_t>(&pkeywordBase);
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(reinterpret_cast<uintptr_t>(BuildABot_EquipWeapFirstKeywords_at_8), reinterpret_cast<uintptr_t>(&localState3));
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_0180d530_operator_call

// @f4 0x1409ed8d0  game/interface/BuildABot.cpp:2358
// src: reasoned name. The object asked (vtable slot 1 answers for an argument).
class AnsweringObject {
public:
    virtual void V00();
    virtual bool Answer(void* argument, uint32_t mode);  // 08
};

// src: reasoned name. Holds the object asked.
struct AnsweringHolder {
    AnsweringObject* object;  // 00
};

// src: reasoned name. A visitor functor: where to store the answer and the holder of the object asked.
struct AnswerFunctor {
    bool* answer;              // 00
    AnsweringHolder* holder;   // 08
};

// src: reasoned name (one instance of a visitor template). Stores the object's answer for the argument; asks for the
// next one while the answer is false.
uint32_t BuildABot_lambda_5b65a8b5_operator_call(AnswerFunctor* functor, void* argument)
{
    *functor->answer = functor->holder->object->Answer(argument, 0);
    return *functor->answer == false;
}

// @f4 0x1409ed920  game/interface/BuildABot.cpp:2389
namespace ns_BuildABot_lambda_02efe055_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

// src: reasoned name. The object whose part at +0x110 is updated.
struct HandlePartOwner {
    char unk000[0x110];
    char part[8];  // 110
};

void MagicTarget_Dispel_BSPointerHandle(void* part, void* argument, uint32_t* handle, void* extra);  // updates the part

// src: reasoned name. A functor holding (through a pointer) the object.
struct HandlePartFunctor {
    HandlePartOwner** owner;  // 00
};

// src: reasoned name (one instance of a visitor template). Updates the owner's part for the argument with an invalid
// handle; always asks for the next one.
uint32_t BuildABot_lambda_02efe055_operator_call(HandlePartFunctor* functor, void* apEnch)
{
    uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
    MagicTarget_Dispel_BSPointerHandle((*functor->owner)->part, apEnch, &handle, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_02efe055_operator_call

// @f4 0x1409ed970  game/interface/BuildABot.cpp:2400
namespace ns_BuildABot_lambda_d4369bdd_operator_call {

class TESForm
{
public:
    uint64_t unknown00, unknown08, unknown10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

// src: modding community; F4SE GameObjects.h
class TESObjectWEAP : public TESBoundObject
{
public:
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    uint64_t unknown60, unknown68, unknown70, unknown78;
    uint64_t unknown80, unknown88, unknown90, unknown98;
    uint64_t unknownA0, unknownA8, unknownB0, unknownB8;
    uint64_t unknownC0, unknownC8, unknownD0, unknownD8;
    uint64_t unknownE0, unknownE8, unknownF0, unknownF8;
    uint64_t unknown100, unknown108, unknown110, unknown118;
    uint64_t unknown120, unknown128, unknown130, unknown138;
    uint64_t unknown140, unknown148, unknown150, unknown158;
    uint64_t unknown160, unknown168, unknown170, unknown178;
    uint64_t unknown180, unknown188, unknown190, unknown198;
    uint64_t unknown1A0, unknown1A8, unknown1B0, unknown1B8;
    uint64_t unknown1C0, unknown1C8, unknown1D0, unknown1D8;
    uint64_t unknown1E0, unknown1E8, unknown1F0;
    TESForm* addAmmoList;
};

class TBO_InstanceData
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18;
    uint64_t unknown20, unknown28, unknown30, unknown38;
    uint64_t unknown40, unknown48, unknown50, unknown58;
    TESForm* addAmmoList;
};

class BGSInventoryItem
{
public:
    TBO_InstanceData* GetInstanceData(unsigned int stackIndex) const;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}

    uint32_t capacity : 31;
    uint32_t local : 1;
    void* heapData;
    uint64_t inlineStorage;
};

struct RemovalData
{
    BSTSmallArrayHeapAllocatorCore allocation;
    BSTArrayBase array;
    TESForm* item;
    uint64_t count;
    __m128i extra;
    void* context;
};

class TESObjectREFR;
struct InventoryRemovalVtable
{
    void* precedingSlots[109];
    void (*RemoveItem)(TESObjectREFR*, TESForm**, RemovalData*);
};

class TESObjectREFR
{
public:
    void RemoveAllFromLeveledItem(TESForm* object);
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject* object) const;

    InventoryRemovalVtable* vtable;
};

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);

struct BuildABotRemoval
{
    TESObjectREFR* workshop;
};

// src: reasoned name; removes the item selected by the build-a-bot callback
int RemoveBuildABotItem(const BuildABotRemoval* callback, TESForm* apObj)
{
    TESForm* removeData = apObj;
    if (removeData) {
        const uint8_t leveledItemForm = 0x38;
        const uint8_t weaponForm = 0x2b;
        if (removeData->formType == leveledItemForm) {
            callback->workshop->RemoveAllFromLeveledItem(removeData);
            return BSContainer::Continue;
        }

        if (removeData->formType == weaponForm) {
            const TESObjectWEAP* object = static_cast<const TESObjectWEAP*>(removeData);
            const BGSInventoryItem* item = callback->workshop->GetInventoryItem(object);
            TBO_InstanceData* instance = item ? item->GetInstanceData(0) : nullptr;
            TESForm* leveledItem = instance ? instance->addAmmoList : object->addAmmoList;
            callback->workshop->RemoveAllFromLeveledItem(leveledItem);
        }

        RemovalData removal;
        BSTArrayBase_ctor(&removal.array);
        TESObjectREFR* workshop = callback->workshop;
        removal.extra = _mm_setzero_si128();
        removal.item = removeData;
        removal.count = 1;
        removal.context = nullptr;
        TESForm* removedItem;
        workshop->vtable->RemoveItem(workshop, &removedItem, &removal);
        if (removal.allocation.local || removal.allocation.heapData) {
            removal.allocation.Deallocate();
            removal.array.size = 0;
        }
        BSTArrayBase_dtor(&removal.array);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_d4369bdd_operator_call

// @f4 0x1409eda90  game/interface/BuildABot.cpp:2461
namespace ns_BuildABot_lambda_00226b03_operator_call {
class TESForm {
public:
    char pad00[0x1A];
    uint8_t formType;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pAllocator;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void push_back(const T& arVal) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->uiCapacity, sizeof(T));
        if (idx != static_cast<uint32_t>(-1)) {
            T* slot = static_cast<T*>(this->pData) + idx;
            if (slot) {
                ::new (slot) T(arVal);
            }
        }
    }
};

struct InnerLambda {
    TESForm** apObj;
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;
    bool* pAdded;
};

struct SetShim {
    InnerLambda* pLambda;
};

extern "C" {
extern char BuildABot_EquipWeapFirstKeywords_at_8[];
void BSTScatterTableBase_ForEachImpl_lambda_a2667641(void* pSet, SetShim* pShim);
}

// src: PC_PDB_2019 0x1409eda90
struct BuildABotFormCollector {
    BSTArray<TESForm*, BSScrapArrayAllocator>* pArray;

    uint32_t operator()(TESForm* apObj) const {
        if (apObj && TESContainer::ContainerCanHoldForm(apObj)) {
            bool added = false;
            if (apObj->formType == 0x2B) {
                InnerLambda inner = { &apObj, pArray, &added };
                SetShim shim = { &inner };
                BSTScatterTableBase_ForEachImpl_lambda_a2667641(BuildABot_EquipWeapFirstKeywords_at_8, &shim);
                if (added) {
                    return 1;
                }
            }
            pArray->push_back(apObj);
        }
        return 1;
    }
};

uint32_t (BuildABotFormCollector::*g_ForceEmit)(TESForm*) const = &BuildABotFormCollector::operator();
}   // namespace ns_BuildABot_lambda_00226b03_operator_call

// @f4 0x1409edc20  game/interface/BuildABot.cpp:2469
namespace ns_BuildABot_lambda_a2667641_operator_call {
// The polymorphic query object stored inline at offset 0x158 of the inner
// object.  Its second virtual slot is the predicate tested below.
struct BGSKeywordForm {
    virtual void Unused();
    virtual bool Evaluate(void* context, void* reserved);
};

struct Inner158 {
    char pad[0x158];
    BGSKeywordForm query;
};

struct Level0 {
    Inner158* inner;
};

// Receiver of BuildABot_lambda_a2667641_operator_call: three pointers.
struct Holder {
    Level0* level0;
    void* array;
    bool* flag;
};

extern "C" void BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert(void* array, uint32_t index, void* source);

bool BuildABot_lambda_a2667641_operator_call(Holder* self, void* apKeyword)
{
    if (self->level0->inner->query.Evaluate(apKeyword, 0)) {
        BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert(self->array, 0, self->level0);
        *self->flag = true;
    }
    return !*self->flag;
}
}   // namespace ns_BuildABot_lambda_a2667641_operator_call

// @f4 0x1409edc80  bsmain/BSQueuedResourceCollection.h:216
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BuildABot_lambda_d208a4e3_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}

// @f4 0x1409edd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BuildABot_lambda_2fc8691b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BuildABot_lambda_2fc8691b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BuildABot_lambda_2fc8691b_operator_call

// @f4 0x1409edd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BuildABot_lambda_26932a30_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool BuildABot_lambda_26932a30_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_BuildABot_lambda_26932a30_operator_call

// @f4 0x1409ede10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_3796fd18_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BuildABot_lambda_3796fd18_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BuildABot_lambda_3796fd18_operator_call

// @f4 0x1409ede60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_3796fd18_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BuildABot_lambda_3796fd18_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BuildABot_lambda_3796fd18_helper_func_cdecl

// @f4 0x1409edee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_58191772_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BuildABot_lambda_58191772_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BuildABot_lambda_58191772_operator_call

// @f4 0x1409edf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_58191772_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool BuildABot_lambda_58191772_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BuildABot_lambda_58191772_helper_func_cdecl

// @f4 0x1409edf30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_41deef7d_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BuildABot_lambda_41deef7d_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BuildABot_lambda_41deef7d_operator_call

// @f4 0x1409edf80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BuildABot_lambda_41deef7d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BuildABot_lambda_41deef7d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BuildABot_lambda_41deef7d_helper_func_cdecl

// @f4 0x1409ee070  game/ai/AIProcess.h:1441
namespace ns_BuildABot_lambda_95d94ec2_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BuildABot_lambda_95d94ec2_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_95d94ec2_operator_call

// @f4 0x1409ee0b0  game/ai/AIProcess.h:1453
namespace ns_BuildABot_lambda_07226dc8_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t BuildABot_lambda_07226dc8_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_07226dc8_operator_call

// @f4 0x1409ee2d0  game/ai/AIProcess.h:1441
namespace ns_BuildABot_lambda_4c7f5157_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BuildABot_lambda_4c7f5157_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_lambda_4c7f5157_operator_call

// @f4 0x1409ee320  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BuildABot_lambda_6698172e_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t BuildABot_lambda_afbc0fb9_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = BuildABot_lambda_afbc0fb9_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t BuildABot_lambda_6698172e_operator_call(const Entry* entry);
};

int32_t EntryVisitor::BuildABot_lambda_6698172e_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_BuildABot_lambda_6698172e_operator_call

// @f4 0x1409ee3a0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BuildABot_lambda_89f2ec48_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t BuildABot_lambda_f3875e8c_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = BuildABot_lambda_f3875e8c_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t BuildABot_lambda_89f2ec48_operator_call(const Entry* entry);
};

int32_t EntryVisitor::BuildABot_lambda_89f2ec48_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_BuildABot_lambda_89f2ec48_operator_call

// @f4 0x1409ee420  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_BuildABot_lambda_878728b6_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t BuildABot_lambda_1ef4ff48_operator_call(Target* target, LookupForm* form, bool option, uint8_t);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = BuildABot_lambda_1ef4ff48_operator_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t BuildABot_lambda_878728b6_operator_call(const Entry* entry);
};

int32_t EntryVisitor::BuildABot_lambda_878728b6_operator_call(const Entry* arData)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(arData->formID);
    if (form)
        result = context->Visit(form, arData);
    return result;
}
}   // namespace ns_BuildABot_lambda_878728b6_operator_call

// @f4 0x1409ee4b0  shared/extradata/BGSObjectInstanceExtra.h:164
__int64 BGSObjectInstanceExtra_GetModFromID(int);

int BuildABot_lambda_ad5a55a4_operator_call(__int64 self, __int64 arData)
{
    int ret_p2;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 modFromID;
    __int64 v1022;
    __int64 v1021;

    unsigned int v1023;

    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;

    __int64 v1029;
    unsigned int v1030;
    unsigned int v1032;
    {
      unsigned int v1024;
    unsigned char t5;
    v1004 = (__int64)((__int64)(self));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(arData))));
    v1006 = (__int64)((__int64)(arData));
    v1007 = (unsigned int)((int)1);
    modFromID = (__int64)BGSObjectInstanceExtra_GetModFromID((int)((int)(v1005)));

        if (modFromID != (__int64)0) {
          __int64 v1028;
            v1021 = (__int64)(*(__int64*)((char*)(v1004)));
            if ((unsigned char)*(unsigned char*)((char*)(v1006) + 6) == (unsigned char)0) {
                v1022 = (__int64)(*(__int64*)((char*)(v1021)));
                if ((unsigned char)*(unsigned char*)((char*)(v1022)) != (unsigned char)0) {
                    v1023 = (unsigned int)(*(int*)((char*)(modFromID) + 16));
                    v1024 = (unsigned int)(v1023 >> (unsigned char)7);
                    t5 = (unsigned char)((unsigned char)(v1007) & (unsigned char)(v1024));
                    if (t5 != (unsigned char)0) {
                        ;
        v1032 = (unsigned int)(v1007);
        { ret_p2 = (int)((int)(v1032)); goto exit_p2;
                    }
                }
                }
              {
                auto t1 = *(__int64*)((char*)(v1021) + 8);
                v1025 = (__int64)(t1);
              }
                if (modFromID == (__int64)*(__int64*)((char*)(v1025))) {
                    v1026 = (__int64)(*(__int64*)((char*)(v1025) + 8));
                    v1027 = (unsigned int)(*(unsigned char*)((char*)(v1026)));
                    if ((unsigned char)*(unsigned char*)((char*)(v1006) + 4) == (unsigned char)(v1027)) {
                        v1028 = (__int64)(((*(__int64*)((char*)(v1025) + 16))));
                        *(unsigned char*)((char*)(v1028)) = (unsigned char)((unsigned char)(v1007));
                    }
                }
                v1029 = (__int64)(*(__int64*)((char*)(v1025) + 16));
                v1030 = (unsigned int)((unsigned int)0);
                v1007 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1029)) == (unsigned char)(v1030));
            }
        }
    } while (0);
    v1032 = (unsigned int)(v1007);
    ret_p2 = (int)((int)(v1032));
    exit_p2:
    return ret_p2;
}

// @f4 0x1409ee570  bscore/BSTArray.inl:629
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_Add_std_nullptr_t(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}

// @f4 0x1409ee5d0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_NiPointer_BSFadeNode {

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer5D0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

BSFadeNode** BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve(PushContainer5D0* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t BSTObjectArena_Add_NiPointer_BSFadeNode(PushContainer5D0* container, BSFadeNode* aP0)
{
    BSFadeNode** slot = BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve(container);
    if (slot) {
        *slot = aP0;
        if (aP0) {
            _InterlockedIncrement(&aP0->m_uiRefCount);
        }
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_NiPointer_BSFadeNode

// @f4 0x1409ee610  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_BSGeometry {

// src: reasoned name. A container whose item count is at +0x38.
struct PushContainer610 {
    char unk00[0x38];
    uint32_t count;  // 38
};

BSGeometry** BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Reserve(PushContainer610* container);  // makes room for one more item

// src: reasoned name (one instance of a push template). Appends a counted reference to the object and returns the
// new item's index.
uint32_t BSTObjectArena_Add_BSGeometry(PushContainer610* container, BSGeometry* aP0)
{
    BSGeometry** slot = BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Reserve(container);
    if (slot) {
        *slot = aP0;
        if (aP0) {
            _InterlockedIncrement(&aP0->m_uiRefCount);
        }
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSGeometry

// @f4 0x1409ee650  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSMod {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSMod(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSMod

// @f4 0x1409ee6b0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSMod {
// src: PC_PDB_2019 0x1409ee6b0

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T, class U>
bool operator==(BSTTuple<T, U> const& lhs, BSTTuple<T, U> const& rhs)
{
    return lhs.first == rhs.first && lhs.second == rhs.second;
}

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // 0x10
};

typedef BSTTuple<BGSMod::Attachment::Mod const*, unsigned char> ModIndexPair;
typedef BSTArray<ModIndexPair, BSTArrayHeapAllocator> ModIndexArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
        {
            pEntry->first = arValue.first;
            pEntry->second = arValue.second;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<ModIndexPair, BSTArrayHeapAllocator>(
    ModIndexArray& arArray, ModIndexPair const& arValue);
}   // namespace ns_AddUnique_BGSMod

// @f4 0x1409ee770  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiPointer_BSGeometry_BuildABot: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiPointer_BSGeometry_BuildABot(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1409ee790  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiPointer_BSGeometry_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_NiPointer_BSGeometry_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_BSGeometry_BSIntToType

// @f4 0x1409ee7b0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BuildABot_ModTreeNode_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BuildABot_ModTreeNode_dtor(element);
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
}   // namespace ns_ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator

// @f4 0x1409ee9a0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_uchar {
class Unknown_Mod;

// A pair of a mod and its index.  src: PC_PDB_2019 0x1409ee9a0 (BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>)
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

    const Unknown_Mod* first;
    uint8_t second;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSScrapArray of the tuples.
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool BSTArray_SetSize_BGSMod(uint32_t auiSize);

    Unknown_Tuple& operator[](uint32_t index) { return static_cast<Unknown_Tuple*>(data)[index]; }
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Tuple* item) : item(item) {}
    Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Tuple*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Tuple*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_BGSMod(Unknown_ScrapArray& arDestArray) const;
};

bool Unknown_Array::BSTArray_CopyTo_BGSMod(Unknown_ScrapArray& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_SetSize_BGSMod(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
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
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Tuple));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_uchar

// @f4 0x1409eeb40  bscore/bstarrayalg.h:226
namespace ns_Find_BSConnectPoint {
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
}   // namespace ns_Find_BSConnectPoint

// @f4 0x1409eec20  bscore/bstarrayalg.h:197
namespace ns_Find_BGSMod_Attachment_Mod_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BGSMod_Attachment_Mod_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSMod_Attachment_Mod_ArrayEqualFunctor

// @f4 0x1409eec70  bscore/bstarrayalg.h:220
namespace ns_Find_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_BGSMod_Attachment_Mod {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_BGSMod_Attachment_Mod(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_BGSMod_Attachment_Mod

// @f4 0x1409eed00  bscore/bstarrayalg.h:226
namespace ns_Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor_BSTObjectArenaScrapAlloc {
// 16-byte element: a pointer and a byte tag.  src: reasoned layout (both compared)
struct TaggedPointer {
    void* pointer;
    uint8_t tag;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    TaggedPointer items[32];
    Block* next;
};

struct SegmentIterator {
    TaggedPointer* current;
    Block* block;

    SegmentIterator(TaggedPointer* position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    TaggedPointer* writeCursor;
    TaggedPointer* readCursor;

    inline TaggedPointer* Normalize(TaggedPointer* position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (TaggedPointer*)block->next;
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
int SegmentedPairArray_IndexOf(SegmentedArray* arObjectArena, const TaggedPointer* arValue)
{
    int index = 0;
    SegmentIterator it = arObjectArena->Begin();
    TaggedPointer* end = arObjectArena->Normalize(arObjectArena->writeCursor);
    TaggedPointer* current = it.current;
    Block* block = it.block;
    while (current != end) {
        if (current->pointer == arValue->pointer && current->tag == arValue->tag)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (TaggedPointer*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor_BSTObjectArenaScrapAlloc

// @f4 0x1409eede0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor_BSTArray {
struct Object;

struct ObjectEntry
{
    Object* object;
    uint8_t kind;

    bool operator==(const ObjectEntry& other) const
    {
        return object == other.object && kind == other.kind;
    }
};

struct ObjectEntryArray
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor(const ObjectEntry& key, uint32_t startIndex) const;
};

uint32_t ObjectEntryArray::Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor(const ObjectEntry& arValue, uint32_t aiStartIndex) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = aiStartIndex; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_BGSMod_Attachment_Mod_uchar_ArrayEqualFunctor_BSTArray

// @f4 0x1409eee50  bscore/bstarrayalg.h:220
struct KeyedFlag {
    uint64_t key;
    uint8_t kind;
};

struct KeyedFlagArray {
    KeyedFlag* data;
    uint64_t unk08;
    uint32_t size;

    int32_t Find_BSTTuple_BGSMod_Attachment_Mod_uchar_BSTArray(const KeyedFlag& item) const;
};

// Index of the entry equal to item (key and kind), or -1.
int32_t KeyedFlagArray::Find_BSTTuple_BGSMod_Attachment_Mod_uchar_BSTArray(const KeyedFlag& item) const {
    int32_t found = -1;
    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (data[i].key == item.key && data[i].kind == item.kind) {
            found = i;
        }
    }
    return found;
}

// @f4 0x1409eeeb0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BuildABot_ModTreeNode {
// BSTArray_ForEach_BuildABot_ModTreeNode: destroys every item an array points to with BuildABot_ModTreeNode_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BuildABot_ModTreeNode_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_BuildABot_ModTreeNode(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BuildABot_ModTreeNode_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BuildABot_ModTreeNode

// @f4 0x1409eef40  bscore/BSTArray.h:712
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_00226b03 {
class WalkedElement;

// src: reasoned name. The visitor each element is handed to; it returns 1 to go on.
class ElementWalker {
public:
    uint32_t BuildABot_lambda_00226b03_operator_call(WalkedElement* element);
};

// A BSTArray of element pointers.
struct WalkedElementArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each element to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_00226b03(WalkedElementArray* array, ElementWalker* functor)
{
    WalkedElement** it = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data);
    WalkedElement** end = array->size == 0 ? 0 : static_cast<WalkedElement**>(array->data) + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = functor->BuildABot_lambda_00226b03_operator_call(*it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_00226b03

// @f4 0x1409eefb0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530 {
class TESFile;
class TBO_InstanceData;
class KeywordSet;


// src: modding community (equip slot layout and flags).
class BGSEquipSlot : public TESForm
{
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> parentSlots;
    uint32_t slotFlags;
};

// src: PC_PDB_2019 (EquippedItem); reasoned names for the item fields.
class EquippedItem
{
public:
    TESForm* form;
    const TBO_InstanceData* instanceData;
    const BGSEquipSlot* equipSlot;
    EquippedItemData* equippedData;
    uint32_t stackID;
};

// src: PC_PDB_2019 (BGSKeywordForm and its methods).
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* form);
    const BGSKeywordForm* GetInstanceKeywordData(const TBO_InstanceData* instanceData) const;

    // src: reasoned name for the form's keyword list.
    struct KeywordList
    {
        BGSKeyword** entries;
        uint32_t count;
    } keywords;
};

// src: reasoned names for the state captured during keyword iteration.
struct EquippedItemVisitor
{
    void* context;
};

struct EquippedKeywordVisitor
{
    void* context;
    const BGSKeywordForm::KeywordList* const& keywords;
};

struct KeywordSetVisitor
{
    const EquippedKeywordVisitor& visitor;
};

extern const KeywordSet BuildABot_EquipWeapFirstKeywords_at_8;
void BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(const KeywordSet* set, const KeywordSetVisitor& visitor);

// src: PC_PDB_2019 (ForEachResult).
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// src: PC_PDB_2019 0x1409eefb0
BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>& items, const EquippedItemVisitor& functor)
{
    const EquippedItem* current = nullptr;
    if (items.size)
        current = static_cast<const EquippedItem*>(items.data);
    const EquippedItem* end;
    if (!items.size)
        end = nullptr;
    else
        end = static_cast<const EquippedItem*>(items.data) + items.size;
    for (; current != end; ++current)
    {
        if (current->equipSlot && (static_cast<uint8_t>(current->equipSlot->slotFlags >> 2) & 1))
        {
            const BGSKeywordForm* keywordForm = BGSKeywordForm::GetFormAsKeywordForm(current->form);
            const BGSKeywordForm* instanceKeywords =
                keywordForm ? keywordForm->GetInstanceKeywordData(current->instanceData) : nullptr;
            const BGSKeywordForm::KeywordList* keywords =
                instanceKeywords ? &instanceKeywords->keywords : nullptr;
            if (keywords)
            {
                const EquippedKeywordVisitor keywordVisitor = {functor.context, keywords};
                const KeywordSetVisitor visitor = {keywordVisitor};
                BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(&BuildABot_EquipWeapFirstKeywords_at_8, visitor);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530

// @f4 0x1409ef090  bscore/BSTArray.h:700
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_02efe055 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void** m0; // +0x0
    uint8_t pad8[0x8];
    uint32_t m10; // +0x10

    bool empty() const { return m10 == 0; }
    void** begin() const { return empty() ? 0 : m0; }
    void** end() const { return empty() ? 0 : m0 + m10; }
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    Object5* volatile m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x110];
    unsigned char m110; // +0x110
};

extern volatile int BSUntypedPointerHandle_21_5_hNull;
void MagicTarget_Dispel_BSPointerHandle(void*, void*, void*, int);

int BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_02efe055(Object* apArg1, Object3* functor)
{
    void** cur = apArg1->begin();
    void** last = apArg1->end();
    for (; cur != last; ++cur)
    {
        void* item = (*cur);
        int tmp = BSUntypedPointerHandle_21_5_hNull;
        MagicTarget_Dispel_BSPointerHandle(&functor->m0->m0->m110, item, &tmp, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_02efe055

// @f4 0x1409ef110  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_059a822c {
struct Item;

// Arguments forwarded to each visit.
struct VisitArgs
{
    void* first;   // 0x00
    void* second;  // 0x08
};

uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f(Item* item, void* first, void* second);

// BSTArray<Item*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Item** items() const { return static_cast<Item**>(data); }
    Item** begin() const { return size == 0 ? 0 : items(); }
    Item** end() const { return size == 0 ? 0 : items() + size; }
};

// Holds the items being visited.
struct ItemOwner
{
    ItemArray items;  // 0x00

    uint32_t BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_059a822c(const VisitArgs& args);
};

// Visits every item while the visit asks to continue (1); returns the result that stopped it.
uint32_t ItemOwner::BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_059a822c(const VisitArgs& functor)
{
    uint32_t result = 1;
    for (Item* item : items)
    {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f(item, functor.first, functor.second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_059a822c

// @f4 0x1409ef200  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_30e194a1 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t BuildABot_lambda_30e194a1_operator_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_lambda_30e194a1(ScrapItem10Array* array, ScrapItem10Visitor* functor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BuildABot_lambda_30e194a1_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_30e194a1

// @f4 0x1409ef270  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BGSMod {
void BSTScatterTableBase_ForEachImpl_BGSMod(void* self, void** value);

void BSTSetBase_ForEach_BGSMod(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_BGSMod((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_BGSMod

// @f4 0x1409ef290  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c {
struct TESBoundObject;


class BGSObjectInstance
{
public:
    TESForm* form;
    TBO_InstanceData* smart;
    BGSObjectInstance(TESForm* form_, TBO_InstanceData* data);
};

struct ActorEquipManager
{
    bool EquipObject(Actor* actor, const BGSObjectInstance& instance, unsigned int a3, unsigned int a4,
                     const BGSEquipSlot* slot, bool a6, bool a7, bool a8, bool a9, bool a10);
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct Lambda
{
    Actor* actor;
};

struct BSTArrayStandin
{
    uint64_t field0;
    TESBoundObject** data;
    uint64_t field10;
    uint32_t count;
    int BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(const Lambda& functor);
};

// src: PC_PDB_2019 0x1409ef290
int BSTArrayStandin::BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c(const Lambda& functor)
{
    struct Iter
    {
        TESBoundObject** pCurrent;
    };
    TESBoundObject** beginPtr = nullptr;
    if (count)
        beginPtr = data;
    Iter it;
    it.pCurrent = beginPtr;
    TESBoundObject** endPtr;
    if (!count)
        endPtr = nullptr;
    else
        endPtr = data + count;
    Iter e;
    e.pCurrent = endPtr;
    TESBoundObject*** itCur = &it.pCurrent;

    while (*itCur != e.pCurrent)
    {
        BGSObjectInstance instance((TESForm*)*(*itCur), nullptr);
        BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(functor.actor, instance, 0, 1, nullptr, false, false, false, true, false);
        TBO_InstanceData* p = instance.smart;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
        ++(*itCur);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_ForEach_lambda_5340594c

// @f4 0x1409ef380  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_5b65a8b5 {
void BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(void* self, void** value);

void BSTSetBase_ForEach_lambda_5b65a8b5(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5b65a8b5

// @f4 0x1409ef3a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6fb9b56f {
struct FormIdSet;
void BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(FormIdSet* forms, const uint32_t* key, const uint32_t* value);

struct Form
{
    void* dispatch;
    void* file;
    uint32_t flags;
    uint32_t id;
};

struct FormEntry
{
    Form* form;
    void* metadata;
};

struct FormArray
{
    void* allocator;
    FormEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    FormEntry* GetIterator(uint32_t index) const
    {
        if (!count)
            return 0;
        return entries + index;
    }

    uint32_t BSTArray_ForEach_lambda_6fb9b56f(FormIdSet* const& output) const;
};

uint32_t FormArray::BSTArray_ForEach_lambda_6fb9b56f(FormIdSet* const& functor) const
{
    FormEntry* current = GetIterator(0);
    FormEntry* end = GetIterator(count);
    for (; current != end; ++current)
    {
        if (Form* form = current->form)
        {
            const uint32_t id = form->id;
            BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(functor, &id, &id);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_6fb9b56f

// @f4 0x1409ef410  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_7de3b4a7 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t BuildABot_lambda_7de3b4a7_operator_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_lambda_7de3b4a7(ScrapItem10Array* array, ScrapItem10Visitor* functor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BuildABot_lambda_7de3b4a7_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7de3b4a7

// @f4 0x1409ef480  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_83eccdfc {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t BuildABot_lambda_83eccdfc_operator_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_lambda_83eccdfc(ScrapItem10Array* array, ScrapItem10Visitor* functor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BuildABot_lambda_83eccdfc_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_83eccdfc

// @f4 0x1409ef4f0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BSConnectPoint {
// src: PC_PDB_2019 0x1409ef4f0

extern "C" {
extern unsigned char BSConnectPoint_Parents_TagS;
void * TESForm_GetFormByNumericID(unsigned int formID);
void * BuildABot_FindModTreeNode_BGSMod(void * aBot, void * aTree, unsigned char aFlag);
struct Found;
struct CallbackArgs;
struct RefObject;
Found * NiObjectNET_GetExtraData(void * aObject, void * aName);
int BuildABot_lambda_f1e3f634_operator_call(CallbackArgs * aArgs, RefObject ** aItem);
}

struct RefObject
{
    long refCount;
};

struct CallbackArgs
{
    void ** first;
    void ** second;
    void * third;
};

struct Found
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefObject ** items;
    uint64_t unk20;
    uint32_t count;
};

struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void * owner;
    unsigned int key;
    unsigned char flag;
};

struct Chunk
{
    Entry * entries[0x20];
    Chunk * next;
};

struct Queue
{
    uint64_t unk00;
    Chunk * chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry ** current;
    unsigned int remaining;
};

struct Context
{
    void * unk00;
    void * unk08;
};

int BSTObjectArena_ForEach_BSConnectPoint(Queue * queue, Context * aFunctor)
{
    Chunk * chunk = queue->chunk;
    unsigned int remaining = queue->remaining;
    Entry ** current = queue->current;
    Entry ** endOfChunk = reinterpret_cast<Entry **>(&chunk->next);

    while (remaining != 0)
    {
        Entry * __restrict entry = *current;
        --remaining;

        void * first = TESForm_GetFormByNumericID(entry->key);
        void * second = BuildABot_FindModTreeNode_BGSMod(aFunctor->unk00, first, entry->flag);
        if (second != 0 && entry->owner != 0)
        {
            Found * found = NiObjectNET_GetExtraData(entry->owner, &BSConnectPoint_Parents_TagS);
            if (found != 0)
            {
                CallbackArgs args;
                args.first = &first;
                args.second = &second;
                args.third = aFunctor->unk08;

                RefObject ** items = found->count == 0 ? 0 : found->items;
                RefObject ** end = found->count == 0 ? 0 : found->items + found->count;
                for (RefObject ** it = items; it != end; ++it)
                {
                    RefObject * object = *it;
                    if (object != 0)
                        _InterlockedIncrement(&object->refCount);
                    if (BuildABot_lambda_f1e3f634_operator_call(&args, &object) != 1)
                        break;
                }
            }
        }

        ++current;
        if (current >= endOfChunk)
        {
            chunk = chunk->next;
            if (chunk != 0)
            {
                current = chunk->entries;
                endOfChunk = reinterpret_cast<Entry **>(&chunk->next);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_BSConnectPoint

// @f4 0x1409ef650  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_a2667641 {
void BSTScatterTableBase_ForEachImpl_lambda_a2667641(void* self, void** value);

void BSTSetBase_ForEach_lambda_a2667641(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_a2667641((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_a2667641

// @f4 0x1409ef670  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_a986462d {
struct BSTTuple {
    uint32_t first;
    uint32_t second;
};

struct TupleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTTuple* begin()
    {
        if (base.size == 0)
            return nullptr;
        return static_cast<BSTTuple*>(allocator.data);
    }

    BSTTuple* end()
    {
        BSTTuple* p = nullptr;
        if (base.size != 0)
            p = static_cast<BSTTuple*>(allocator.data) + base.size;
        return p;
    }
};

extern "C" uint32_t BuildABot_lambda_a986462d_operator_call(void* functor, BSTTuple* pair);

// src: PC_PDB_2019 0x1409ef670
uint32_t BSTArray_ForEach_lambda_a986462d(TupleArray* array, void* functor)
{
    uint32_t result = 1;
    for (BSTTuple* current = array->begin(), *end = array->end(); current != end; ++current) {
        BSTTuple pair = {current->first, current->second};
        result = BuildABot_lambda_a986462d_operator_call(functor, &pair);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a986462d

// @f4 0x1409ef6f0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_bb5ba120 {

void BuildABot_CollectModsUnderNode(void* element, void* value);

// Passes the value to every non-null element of the list.
int BSTArray_ForEach_lambda_bb5ba120(PointerList* list, void** functor)
{
    for (void* element : *list) {
        if (element != 0) {
            BuildABot_CollectModsUnderNode(element, *functor);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_bb5ba120

// @f4 0x1409ef750  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c0f20f60 {
class ScrapItem10Visitor;

// src: reasoned name. A 0x10-byte item of the array.
struct ScrapItem10 {
    char bytes[0x10];
};

// src: reasoned name. A scrap-heap array of 0x10-byte items (block at +8, count at +0x18).
struct ScrapItem10Array {
    void* heap;           // 00
    ScrapItem10* data;    // 08
    uint32_t capacity;    // 10
    uint32_t pad14;       // 14
    uint32_t size;        // 18
};

uint32_t BuildABot_lambda_c0f20f60_operator_call(ScrapItem10Visitor* visitor, ScrapItem10* item);  // visits one item; 1 continues the walk

// src: reasoned name (one instance of a walk template). Visits the items while the visitor answers 1 and returns
// the last answer (1 when the array is empty).
uint32_t BSTArray_ForEach_lambda_c0f20f60(ScrapItem10Array* array, ScrapItem10Visitor* functor)
{
    ScrapItem10* it = array->size == 0 ? 0 : array->data;
    ScrapItem10* end = array->size == 0 ? 0 : array->data + array->size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = BuildABot_lambda_c0f20f60_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c0f20f60

// @f4 0x1409ef7c0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c18696e4 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BuildABot_lambda_c18696e4_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_c18696e4(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BuildABot_lambda_c18696e4_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c18696e4

// @f4 0x1409ef830  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_d4369bdd {
struct Entry;
struct EntryVisitor;

struct EntryArray
{
    Entry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry** Iterator(uint32_t index, uint32_t size) const
    {
        Entry** iterator = 0;
        if (size)
            iterator = entries + index;
        return iterator;
    }
};

uint32_t BuildABot_lambda_d4369bdd_operator_call(EntryVisitor* visitor, Entry* entry);

uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_d4369bdd(const EntryArray* array, EntryVisitor* functor)
{
    uint32_t result = 1;
    const uint32_t count = array->count;
    Entry** entry = array->Iterator(0, count);
    Entry** end = array->Iterator(count, count);
    for (; entry != end; ++entry)
    {
        result = BuildABot_lambda_d4369bdd_operator_call(functor, *entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_d4369bdd

// @f4 0x1409ef8a0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_BSGeometry {

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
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

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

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

public:
public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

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

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};


// The lambda passed to ForEach: restore full alpha on every geometry.
struct ResetAlphaFunctor
{
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& arspGeometry) const
    {
        BSShaderUtil::SetMaterialAlpha(arspGeometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

typedef BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TargetSet;

// BSTSetBase<...>::ForEach<ResetAlphaFunctor>; a lambda type cannot be named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x1409ef8a0
void BSTSetBase_ForEach_BSGeometry(const TargetSet* apSet, const ResetAlphaFunctor& arFunctor)
{
    apSet->ForEach(arFunctor);
}
}   // namespace ns_BSTSetBase_ForEach_BSGeometry

// @f4 0x1409ef940  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_e66688cd {
// One captured attachment entry: a 16-byte { pointer, byte flag } tuple.
struct Entry
{
    Entry() {}
    Entry(const Entry& other) : object(other.object), flag(other.flag) {}

    void* object;
    unsigned char flag;
};

// A 0x200-byte page holds 0x20 entries; the next-page link sits at its end.
struct Page
{
    Entry entries[0x20];
    Page* next; // 0x200
};

struct Arena
{
    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);

    Entry* Allocate()
    {
        if (!current || cursor == current->entries + 0x20)
        {
            Page* page = freePages;
            if (page)
                freePages = page->next;
            else
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(0x208);
            if (page)
            {
                page->next = nullptr;
                *tail = page;
                tail = &page->next;
            }
            else
                page = nullptr;
            current = page;
            cursor = page->entries;
            if (!first)
                first = page;
        }
        Entry* entry = cursor;
        ++count;
        cursor = entry + 1;
        return entry;
    }

    void* unk00;
    void* unk08;
    Page** tail;   // 0x10
    Page* current; // 0x18
    Page* freePages; // 0x20
    Entry* cursor; // 0x28
    Page* first;   // 0x30
    uint32_t count;          // 0x38
};

struct Iter
{
    Entry* p;
    Iter& operator++() { p += 1; return *this; }
    bool operator!=(const Iter& o) const { return p != o.p; }
    Entry& operator*() const { return *p; }
};
struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;

    Entry* begin() { return base.size == 0 ? nullptr : (Entry*)data; }
    Entry* end() { return base.size == 0 ? nullptr : (Entry*)data + base.size; }
};

struct Source
{
    void* vtable;
    EntryArray entries;

    int BSTArray_ForEach_lambda_e66688cd(Arena** arena);
};

int Source::BSTArray_ForEach_lambda_e66688cd(Arena** functor)
{
    Iter it = { entries.begin() };
    Entry* last = entries.end();
    for (; it.p != last; ++it)
    {
        Arena* a = *functor;
        Entry* entry = a->Allocate();
        if (entry)
            new (entry) Entry(*it);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_e66688cd

// @f4 0x1409efa50  bscore/BSTArray.h:712
struct Shared {
    volatile long refCount;
};

struct SharedRef {
    __forceinline SharedRef(Shared* object) : object(object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }
    SharedRef(const SharedRef& other);
    ~SharedRef();

    Shared* object;
};

struct SharedVisitor {
    uint32_t BuildABot_lambda_f1e3f634_operator_call(SharedRef value);
};

struct SharedIterator {
    __forceinline SharedIterator() : position(0) {}
    __forceinline bool operator!=(const SharedIterator& other) const {
        return position != other.position;
    }
    __forceinline SharedIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline Shared*& operator*() const {
        return *position;
    }

    Shared** position;
};

struct SharedArray {
    __forceinline SharedIterator begin() {
        SharedIterator it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline SharedIterator end() {
        SharedIterator it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }

    uint32_t BSTArray_ForEach_lambda_f1e3f634(SharedVisitor* visitor);

    Shared** data;
    uint64_t capacity;
    uint32_t size;
};

// Visits every element until the visitor stops.
uint32_t SharedArray::BSTArray_ForEach_lambda_f1e3f634(SharedVisitor* visitor) {
    uint32_t result = 1;
    for (Shared* element : *this) {
        result = visitor->BuildABot_lambda_f1e3f634_operator_call(SharedRef(element));
        if (result != 1) {
            break;
        }
    }
    return result;
}

// @f4 0x1409efae0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_f469b709 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    unsigned int Add(T&& arItem);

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

namespace BuildABot
{
// src: PC_PDB_2019 (BuildABot::ModTreeNode: its child nodes at 0x8)
class ModTreeNode
{
public:
    void* unk00;                          // 0x00 (not read here)
    BSTArray<ModTreeNode*> ChildrenA;     // 0x08
};
}

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes);

// src: PC_PDB_2019 (<lambda_f469b7090e0e7d30a1eda196568530e4>, BuildABot.cpp: collects a child node and everything below it)
struct lambda_f469b7090e0e7d30a1eda196568530e4
{
    BSScrapArray<BuildABot::ModTreeNode*>& rNodes;   // 0x00

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode* apChild) const
    {
        if (apChild)
            CollectNodes(apChild, rNodes);
        return BSContainer::kContinue;
    }
};

// src: reasoned name (adds the node, then every node below it, depth first; takes the node by value and moves it into the list)
inline void CollectNodes(BuildABot::ModTreeNode* apNode, BSScrapArray<BuildABot::ModTreeNode*>& arNodes)
{
    arNodes.Add(std::move(apNode));
    const lambda_f469b7090e0e7d30a1eda196568530e4 kCollect = { arNodes };
    apNode->ChildrenA.ForEach(kCollect);
}

// src: PC_PDB_2019 0x1409efae0
template BSContainer::ForEachResult BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>::ForEach<lambda_f469b7090e0e7d30a1eda196568530e4>(
    const lambda_f469b7090e0e7d30a1eda196568530e4& arFunctor) const;
}   // namespace ns_BSTArray_ForEach_lambda_f469b709

// @f4 0x1409efb70  bsanimation/BSAnimationGraphManager.h:157
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int BuildABot_ChangeRegistrationForTransformDelta_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct BSAnimationGraphManager
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* spGraphA_ExtendedBuffer_Core_Buffer;       // 48: inline storage or heap pointer
    uint32_t spGraphA_iSize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(BSAnimationGraphManager* owner, void** arFunctor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->spGraphA_iSize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->spGraphA_ExtendedBuffer_Core_Buffer : (void**)owner->spGraphA_ExtendedBuffer_Core_Buffer;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = BuildABot_ChangeRegistrationForTransformDelta_operator_call(*arFunctor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BuildABot

// @f4 0x1409efc90  shared/animation/IAnimationGraphManagerHolder.h:98
namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_BuildABot {
// IAnimationGraphManagerHolder_ForEachAnimationGraph_BuildABot: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph_BuildABot, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(BSAnimationGraphManager* a_result, void* a_arg);

class IAnimationGraphManagerHolder {
public:
    virtual void Unk00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool GetAnimationGraphManagerImpl(BSAnimationGraphManager** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph_BuildABot(void* a_arg);
};

void IAnimationGraphManagerHolder::IAnimationGraphManagerHolder_ForEachAnimationGraph_BuildABot(void* arFunctor)
{
    BSAnimationGraphManager* spmanager = 0;
    if (GetAnimationGraphManagerImpl(&spmanager)) {
        BSAnimationGraphManager_ForEachAnimationGraph_BuildABot(spmanager, arFunctor);
    }
    BSAnimationGraphManager* held = spmanager;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace ns_IAnimationGraphManagerHolder_ForEachAnimationGraph_BuildABot

// @f4 0x1409efce0  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_afbc0fb9 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_afbc0fb9(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_afbc0fb9

// @f4 0x1409efd10  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_f3875e8c {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_f3875e8c(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_f3875e8c

// @f4 0x1409efd40  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_1ef4ff48 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_1ef4ff48(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_1ef4ff48

// @f4 0x1409efd70  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_6c918f0f {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_6c918f0f(void* object, void* value, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_6c918f0f

// @f4 0x1409efda0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e0ef3388_lambda_326af00f

// @f4 0x1409eff00  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f618be34 {


template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(empty() ? nullptr : static_cast<T*>(data) + size);
    }

    template<class U> unsigned Add(U item);
};

class BGSKeyword {
public:
    enum KeywordType { AttachPoint = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, unsigned short index);
};
class BGSConstructibleObject {
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

namespace BSResource { class ID; }
template<int Type> struct BGSTypedKeywordValue { unsigned short KeywordIndex; };
template<int Type> class BGSTypedKeywordValueArray {
    BGSTypedKeywordValue<Type>* pArray;
    unsigned uiSize;
};
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};
namespace BGSMod {
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {};
namespace Attachment {
class Mod : public TESForm, public TESFullName, public TESDescription,
            public BGSModelMaterialSwap, public Container {
public:
    BGSAttachParentArray AttachParents;
    BGSTypedKeywordValueArray<4> FilterKeywords;
    BGSTypedKeywordValue<2> pAttachPoint;
    unsigned char cTargetFormType;
};
}
}

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BuildABot {
using BGSMod::Attachment::Mod;
bool CanModBePlacedAtIdx(const Mod& mod, unsigned char index);

class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const Mod*> AvailableModA;
};

struct AvailableModFilter {
    const BGSKeyword& arKeyword;
    unsigned char& aIdx;
    ModTreeNode* node;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        Mod* mod = static_cast<Mod*>(form);
        if (mod && mod->cTargetFormType == 0x2d &&
            BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::AttachPoint,
                mod->pAttachPoint.KeywordIndex) == &arKeyword &&
            BGSConstructibleObject::FindRecipe(mod) && CanModBePlacedAtIdx(*mod, aIdx))
            node->AvailableModA.Add(mod);
        return BSContainer::Continue;
    }
};
}

class BGSHotloadCompletedEvent;
class TESObjectList;
template<class Traits> struct BSTSingletonSDMBase;
template<class T, class Storage>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Storage> > : BSTSDMTraits<T, Storage>, Storage {};
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer> {
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
public:
    template<class F> void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);
};

// src: PC_PDB_2019 0x1409eff00
template<class F> void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    static_assert(offsetof(TESDataHandler, pFormArrayA) == 0x68, "form arrays");
    static_assert(offsetof(BGSMod::Attachment::Mod, cTargetFormType) == 0xc2, "mod target");
    static_assert(offsetof(BuildABot::ModTreeNode, AvailableModA) == 0x20, "available mods");
    for (TESForm* form : pFormArrayA[aeType])
        if (arFunc(form) == BSContainer::Stop)
            break;
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, const BuildABot::AvailableModFilter&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f618be34

// @f4 0x1409effc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BGSMod {
namespace BGSMod { namespace Attachment { struct Mod; } }

struct ModEntry {
    const BGSMod::Attachment::Mod* key;
    ModEntry* next;
};

struct ModTable {
    uint32_t pad0;
    uint32_t capacity;
    uint64_t pad8[3];
    ModEntry* entries;
    struct iterator {
        iterator(ModEntry* entry, ModEntry* end) : pEntry(entry), pEnd(end) {}
        explicit iterator(ModEntry* end) : pEntry(end), pEnd(end) {}
        iterator& operator++() { do { ++pEntry; } while (pEntry < pEnd && !pEntry->next); return *this; }
        bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }
        ModEntry* pEntry;
        ModEntry* pEnd;
    };
    iterator begin() const {
        ModEntry* pEntry = 0;
        ModEntry* pEnd = 0;
        if (entries) {
            pEntry = entries;
            pEnd = entries + capacity;
            while (entries && pEntry < pEnd && !pEntry->next)
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const {
        if (entries)
            return iterator(entries + capacity);
        return iterator(0);
    }
};

struct ModList {
    uint64_t pad0;
    ModEntry* data;
    uint64_t pad10;
    uint32_t count;
};

struct OuterLambda {
    ModList* owner;
    void* captured;
};

struct InnerLambda {
    const BGSMod::Attachment::Mod** keyRef;
    void* captured;
};

struct ShimFunctor {
    OuterLambda* lambda;
};

int BuildABot_lambda_30e194a1_operator_call(InnerLambda* closure, ModEntry* element);

// src: PC_PDB_2019 0x1409effc0
void BSTScatterTableBase_ForEachImpl_BGSMod(ModTable* table, ShimFunctor* aFunctor)
{
    ModTable::iterator it2 = table->begin();
    ModTable::iterator itEnd2 = table->end();
    ModEntry*& cur = it2.pEntry;
    const BGSMod::Attachment::Mod* key;
    InnerLambda inner;
    if (it2 != itEnd2) {
        inner.keyRef = &key;
    while (it2 != itEnd2) {
        OuterLambda* outer = aFunctor->lambda;
        key = cur->key;
        inner.captured = outer->captured;
        ModList* list = outer->owner;
        ModEntry* it = !list->count ? 0 : list->data;
        ModEntry* itEnd = !list->count ? 0 : list->data + list->count;
        while (it != itEnd) {
            if (BuildABot_lambda_30e194a1_operator_call(&inner, it) != 1)
                break;
            ++it;
        }
        ++it2;
    }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSMod

// @f4 0x1409f00d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5 {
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


// A keyword.  src: RTTI
// The data of one instance of an object.  src: RTTI

// The keywords of a form.  src: RTTI; virtual functions src: modding community (CommonLibF4, names)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* keyword, TBO_InstanceData* data);
};

// A hash table: a set of keywords.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class KeywordSet {
public:
    struct Entry {
        BGSKeyword* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BGSKeyword*,BSTScatterTableDefaultHashPolicy,BSTScatte  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_5b65a8b54432dcb9c63fc9a0e26454bf_: stops at the first keyword the form has (its type has no name in C++).
struct FindKeyword {
    BSContainer::ForEachResult operator()(BGSKeyword* keyword) const
    {
        has = form->HasKeyword(keyword, 0);
        return has ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& has;
    IKeywordFormBase*& form;
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BGSKeyword* const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void KeywordSet::BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5<SetForEachConstShimFunctor<FindKeyword>>(SetForEachConstShimFunctor<FindKeyword>& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5b65a8b5

// @f4 0x1409f0190  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a2667641 {
class BGSKeyword;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::InsertUninitialized.  src: f4decomp_symbols.json
bool BSTArrayBase_InsertUninitialized(BSTArrayBase& base, const Unknown_Functor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// The keyword component.  src: RTTI (BGSKeywordForm)
class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apData) const;
};

// The part of the object before its keyword component.
class Unknown_ObjectHead {
public:
    virtual ~Unknown_ObjectHead();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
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
};

// The object whose keywords are tested; its keyword component sits at 0x158.
class Unknown_Object : public Unknown_ObjectHead, public BGSKeywordForm {
};

// A BSScrapArray of objects.
struct Unknown_Array {
    void InsertFirst(Unknown_Object* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        bool inserted = BSTArrayBase_InsertUninitialized(base, functor, allocator.data, allocator.capacity, 0, sizeof(Unknown_Object*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (inserted) {
            new (allocator.data) Unknown_Object*(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The lambda's captures: the object, the array and the found flag, all by reference.
struct Unknown_Lambda {
    Unknown_Object** object;
    Unknown_Array* objects;
    bool* found;
};

// BSTSetBase::SetForEachConstShimFunctor: holds the lambda by reference.
struct Unknown_Func {
    Unknown_Lambda* lambda;
};

// One entry of a BSTSet<const BGSKeyword*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    const BGSKeyword* key;
    Unknown_Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTSet<const BGSKeyword*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown {
public:
    Unknown_Iterator begin()
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end()
    {
        Unknown_Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_a2667641(Unknown_Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown_Entry* sentinel;
    uint64_t allocator;
    Unknown_Entry* table;
};

// Calls the functor on the keywords of the set until it asks to stop: the first keyword the object has puts the
// object at the front of the array.  src: PC_PDB_2019 0x1409f0190
void Unknown::BSTScatterTableBase_ForEachImpl_lambda_a2667641(Unknown_Func& aFunctor)
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        if (result != 1) {
            break;
        }
        Unknown_Lambda* lambda = aFunctor.lambda;
        if ((*lambda->object)->HasKeyword(it.entry->key, nullptr)) {
            lambda->objects->InsertFirst(*lambda->object);
            *lambda->found = true;
        }
        result = !*lambda->found;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a2667641

// @f4 0x1409f02e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSGeometry {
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


namespace BSShaderUtil {
// BSShaderUtil::SetMaterialAlpha  // src: modding community (Buffout 4 PDB)
void SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);
}

// A hash table: a set of geometries.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class GeometrySet {
public:
    struct Entry {
        NiPointer<BSGeometry> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<NiPointer<BSGeometry>,BSTScatterTableDefaultHashPolicy  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSGeometry(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_d84a282d2677b08028b729488a375301_>: makes each geometry fully opaque (the lambda's type has no name in C++).
struct Opaqued84a282d {
    BSContainer::ForEachResult operator()(const NiPointer<BSGeometry>& geometry)
    {
        BSShaderUtil::SetMaterialAlpha(geometry, 1.0f, false);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void GeometrySet::BSTScatterTableBase_ForEachImpl_BSGeometry<Opaqued84a282d>(Opaqued84a282d& functor)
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
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSGeometry

// @f4 0x1409f0380  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_64928907 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;


// Two form ids.
struct Unknown_Tuple {
    Unknown_Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown_Array BuildABot_ModExclusionA;

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown_Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0380
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0380 (BGSListForm::ForEachInList)
    void ForEachInList(const Unknown_Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            BuildABot_ModExclusionA.Add(Unknown_Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_64928907

// @f4 0x1409f0470  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_7f379cf0 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t BuildABot_lambda_7f379cf0_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!BuildABot_lambda_7f379cf0_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_7f379cf0

// @f4 0x1409f04d0  shared/tesforms/gameplay/BGSListForm.h:87
namespace ns_BGSListForm_ForEachInList_lambda_c21c5f34 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t BuildABot_lambda_c21c5f34_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!BuildABot_lambda_c21c5f34_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_c21c5f34

// @f4 0x1409f0530  shared/tesforms/gameplay/BGSListForm.h:87
namespace ns_BGSListForm_ForEachInList_lambda_c26b93d3 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// Two form ids.  src: PC_PDB_2019 0x1409ead80 (BSTTuple<unsigned int, unsigned int>)
struct Unknown_Tuple {
    Unknown_Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.  src: PC_PDB_2019 0x1409ead80
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(item);
    }
};

// Adds (original mod, each mod of a replacement list) to the replacements.  src: PC_PDB_2019 0x1409f0530 (lambda)
struct Unknown_AddReplacement {
    Unknown_Array* replacements;
    const TESForm** original;
};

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

// A BSTArray<TESForm*> on the heap allocator.
class Unknown_FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<TESForm*> begin() const
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown_Iterator<TESForm*>(first);
    }
    Unknown_Iterator<TESForm*> end() const
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown_Iterator<TESForm*>(last);
    }
};

// A form list.  src: f4decomp_symbols.json (BGSListForm), PC_PDB_2019 (ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc for every form of the list.  src: PC_PDB_2019 0x1409f0530 (BGSListForm::ForEachInList)
    void ForEachInList(Unknown_AddReplacement& arFunc) const;

    Unknown_FormArray ArrayOfForms;
};

// Pairs the original mod with every object mod of the list.
void BGSListForm::ForEachInList(Unknown_AddReplacement& arFunc) const
{
    for (auto form : ArrayOfForms) {
        if (form && form->cFormType == 0x90) {
            arFunc.replacements->Add(Unknown_Tuple((*arFunc.original)->iFormID, form->iFormID));
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_c26b93d3

// @f4 0x1409f0610  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_d2a1c1bd {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;


// Two form ids.
struct Unknown_Tuple {
    Unknown_Tuple(uint32_t first, uint32_t second) : first(first), second(second) {}
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

// A BSTArray of form id pairs on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Tuple& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(item);
    }
};

// The pairs of (original mod, replacement mod).
extern Unknown_Array BuildABot_ModExclusionA;

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// The engine's dynamic array.  src: PC_PDB_2019 BGSListForm (field type)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    Unknown_Iterator<T> begin()
    {
        T* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<T*>(this->data);
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + size;
        }
        return Unknown_Iterator<T>(last);
    }
};

// The capture of the lambda: the original mod.
struct Unknown_Lambda {
    const TESForm** original;
};

// A list of forms.  src: PC_PDB_2019 0x1409f0610
class BGSListForm : public TESForm {
public:
    // Pairs the original mod with each object mod of the list.  src: PC_PDB_2019 0x1409f0610 (BGSListForm::ForEachInList)
    void ForEachInList(const Unknown_Lambda& arFunc);

    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;
    BSTArray<uint32_t, BSTArrayHeapAllocator>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

void BGSListForm::ForEachInList(const Unknown_Lambda& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        TESForm* pListForm = pForm;
        if (pListForm && pListForm->cFormType == 0x90) {
            BuildABot_ModExclusionA.Add(Unknown_Tuple((*arFunc.original)->iFormID, pListForm->iFormID));
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_d2a1c1bd

// @f4 0x1409f0700  shared/tesforms/gameplay/BGSListForm.h:87
namespace ns_BGSListForm_ForEachInList_lambda_f060e465 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t BuildABot_lambda_f060e465_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!BuildABot_lambda_f060e465_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_f060e465

// @f4 0x1409f0760  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_f3564348 {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t BuildABot_lambda_f3564348_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!BuildABot_lambda_f3564348_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_f3564348

// @f4 0x1409f07c0  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_2c232a36 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint16_t b);
extern "C" void BuildABot_ModTreeNode_AddChild(void* a, void* b, uint8_t c, bool d);

struct Cls {
    uint16_t* data;
    uint32_t size;
};

struct ModTreeNode {
    uint8_t unk00[0x4c];
    uint8_t ucIndex;
};

struct Out {
    ModTreeNode** inner;
    uint8_t* flag;
};

extern "C" void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_2c232a36(Cls* self, Out* aFunc)
{
    uint32_t i = 0;
    while (i < self->size) {
        uint16_t* data = self->data;
        uint16_t val = data[i];
        void* rax = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, val);
        if (rax != nullptr) {
            ModTreeNode* inner = *aFunc->inner;
            BuildABot_ModTreeNode_AddChild(inner, rax, inner->ucIndex, true);
            aFunc->flag[0] = 1;
        }
        ++i;
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_2c232a36

// @f4 0x1409f0830  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_375966a2 {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int type, uint16_t id);
extern "C" void BuildABot_ModTreeNode_AddChild(void* a, void* b, uint8_t c, bool d);

struct Cls {
    uint16_t* data;
    uint32_t count;
};

extern "C" void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_375966a2(Cls* self, void* aFunc)
{
    for (uint32_t i = 0; i < self->count; ++i) {
        void* p = BGSKeyword_GetTypedKeywordByIndex(2, self->data[i]);
        if (p != nullptr) {
            void* owner = *static_cast<void**>(aFunc);
            BuildABot_ModTreeNode_AddChild(owner, p, *(static_cast<uint8_t*>(owner) + 0x4c), true);
        }
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_375966a2

// @f4 0x1409f0890  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_e651b510 {
typedef uint64_t code_t(...);

int64_t BSstristr_BGSModelMaterialSwap(int64_t, char *a2);
uint64_t BGSKeyword_GetTypedKeywordByIndex(int, int);
int64_t * BuildABot_ModTreeNode_AddChild(int64_t a1,int64_t a2,char a3, char a4);
uint64_t BuildABot_FindModTreeNode_BGSKeyword(uint64_t a1,int64_t a2,char a3);

void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_e651b510(int64_t *self,uint64_t *aFunc)
{
    uint32_t ebx = 0;
    uint64_t *rdi = aFunc;
    int64_t *r15 = self;
    if (*(uint32_t*)(r15 + 1) <= ebx) return;
    do {
        auto t1 = *(uint16_t*)(*r15 + (uint64_t)ebx * 2);
        uint64_t typedKeywordByIndex = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, t1);
        uint64_t rdx = *(uint64_t*)typedKeywordByIndex;
        uint64_t rax = ((uint64_t(*)(uint64_t))(*(uint64_t*)(rdx + 0x1d0)))(typedKeywordByIndex);
        int64_t bGSModelMaterialSwap = BSstristr_BGSModelMaterialSwap((int64_t)(strrchr((char*)rax, 0x5f)), (char*)(*rdi));
        if (bGSModelMaterialSwap) {
            uint64_t rax2 = *(uint64_t*)(rdi + 2);
            uint8_t sil = *(uint8_t*)rax2;
            uint64_t rax3;
            rax3 = *(uint64_t*)(rdi + 1);
            uint64_t rbp = *(uint64_t*)rax3;
            if ((BuildABot_FindModTreeNode_BGSKeyword(rbp, typedKeywordByIndex, sil)) == 0) {
                BuildABot_ModTreeNode_AddChild(rbp, typedKeywordByIndex, sil, 1);
                *(uint8_t*)*(uint64_t*)(rdi + 3) = 1;
            }
        }
        ebx++;
    } while (ebx < *(uint32_t*)(r15 + 1));
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_e651b510

// @f4 0x1409f0960  shared/tesforms/character/BGSKeyword.h:463
namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_fb5de576 {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint32_t id);
void BuildABot_ModTreeNode_AddChild(void* target, void* object, uint32_t arg, bool flag);

struct IdArray
{
    void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_fb5de576(void*** context);

    uint16_t* data;     // 0x00
    uint32_t size;      // 0x08
};

void IdArray::BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_fb5de576(void*** aFunc)
{
    for (uint32_t i = 0; i < size; ++i)
    {
        void* object = BGSKeyword_GetTypedKeywordByIndex(2, data[i]);
        if (object)
            BuildABot_ModTreeNode_AddChild(**aFunc, object, 0, true);
    }
}
}   // namespace ns_BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_fb5de576

// @f4 0x1409f09d0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_471fe2f1 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_471fe2f1(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_471fe2f1

// @f4 0x1409f09f0  shared/extradata/BGSObjectInstanceExtra.h:162
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_5f958e03(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(owner, &copy);
}

// @f4 0x1409f0a10  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6ab004c5 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_6ab004c5(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6ab004c5

// @f4 0x1409f0a30  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c19da631 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_lambda_c19da631(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4(owner, &copy);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_c19da631

// @f4 0x1409f0a50  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int BuildABot_lambda_afbc0fb9_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!BuildABot_lambda_afbc0fb9_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e

// @f4 0x1409f0b40  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6 {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct BGSObjectInstanceExtra
{
    uint8_t unk_00[0x18];
    Stream* pValues;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int BuildABot_lambda_1ef4ff48_operator_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6(BGSObjectInstanceExtra* holder, Environment* arFunctor)
{
    Stream* stream = holder->pValues;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = arFunctor->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!BuildABot_lambda_1ef4ff48_operator_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_878728b6

// @f4 0x1409f0c30  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct BGSObjectInstanceExtra {
    uint8_t pad[0x18];
    Source* pValues;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int BuildABot_lambda_f3875e8c_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48(BGSObjectInstanceExtra* self, Context** arFunctor)
{
    Source* source = self->pValues;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *arFunctor;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!BuildABot_lambda_f3875e8c_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_89f2ec48

// @f4 0x1409f0d20  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4 {
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

// src: PC_PDB_2019 0x1409f0d20 (BGSObjectInstanceExtra::ForEachModIndexData<lambda>, Game/Interface/BuildABot.cpp)
// Walks the mod-index chunk of the instance data buffer and hands each entry to the functor until it says stop.

// src: PC_PDB_2019 (BSDataBufferHeapAllocator)
struct BSDataBufferHeapAllocator
{
    char* pBuffer;            // 00
    uint32_t uiHeaderOffset;  // 08: the chunk headers start here
};

// One chunk header of a data buffer: bits 0-23 the chunk size, byte 3 the chunk type (0xff ends the list).
union BSDataBufferChunkHeader
{
    uint32_t uiValue;
    struct
    {
        unsigned char ucSize[3];
        unsigned char ucType;
    };
};

// src: PC_PDB_2019 (BSTDataBuffer<N, Allocator>)
template <unsigned int N, class Allocator>
class BSTDataBuffer : public Allocator
{
public:
    template <class T>
    struct ChunkView
    {
        ChunkView(const T* apData, uint32_t auiCount) : pData(apData), uiCount(auiCount) {}

        const T* pData;
        uint32_t uiCount;
    };

    template <class T>
    ChunkView<T> GetChunk(unsigned char aucType) const
    {
        const BSDataBufferChunkHeader* pHeader;
        if (this->pBuffer && (pHeader = (const BSDataBufferChunkHeader*)(this->pBuffer + this->uiHeaderOffset)) != 0)
        {
            uint32_t uiOffset = 0;
            for (uint32_t i = 0; i < N; ++i, ++pHeader)
            {
                unsigned char ucType = pHeader->ucType;
                if (ucType == aucType)
                    return ChunkView<T>((const T*)(this->pBuffer + uiOffset), (pHeader->uiValue & 0xffffff) / sizeof(T));
                if (ucType == 0xff)
                    break;
                uiOffset += pHeader->uiValue & 0xffffff;
            }
        }
        return ChunkView<T>(0, 0);
    }
};

namespace BGSMod { namespace Attachment {
// Only the TESForm flags word is needed here.
class Mod
{
public:
    void* vtable;
    char pad_08[8];
    uint32_t iFormFlags;  // 10

    bool IsFormFlag7Set() const { return (iFormFlags >> 7) & 1; }
};
}}

// One attached mod of an object instance (8 bytes).
struct ModIndexData
{
    uint32_t uiModFormID;    // 00
    uint8_t ucAttachIndex;   // 04
    uint8_t ucRank;          // 05
    bool bDisabled;          // 06
};

// What the Build-a-Bot menu is looking for: one mod at one attach index.
struct BuildABotModSearch
{
    const BGSMod::Attachment::Mod* pMod;  // 00
    const uint8_t* pAttachIndex;          // 08
    bool* pFound;                         // 10

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (apMod == pMod && arData.ucAttachIndex == *pAttachIndex)
            *pFound = true;
        return *pFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct BuildABotModFilter
{
    const bool* pSkipFlagged;          // 00
    const BuildABotModSearch* pSearch; // 08

    __forceinline BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        if (!arData.bDisabled && (!*pSkipFlagged || !apMod->IsFormFlag7Set()))
            return (*pSearch)(apMod, arData);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t auiFormID);

    template <class F>
    void ForEachModIndexData(const F& arFunctor) const;

    char unk00[0x18];
    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;  // 18
    unsigned short usItemIndex;                                   // 20
};

// The Build-a-Bot lambda this instance was made for.
struct BuildABotModFunctor
{
    const BuildABotModFilter* pFilter;

    __forceinline BSContainer::ForEachResult operator()(const ModIndexData& arData) const
    {
        BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra::GetModFromID(arData.uiModFormID);
        if (pMod)
            return (*pFilter)(pMod, arData);
        return BSContainer::kContinue;
    }
};


template <class F>
void BGSObjectInstanceExtra::ForEachModIndexData(const F& arFunctor) const
{
    if (pValues)
    {
        BSTDataBuffer<1, BSDataBufferHeapAllocator>::ChunkView<ModIndexData> mods = pValues->GetChunk<ModIndexData>(0);
        for (uint32_t i = 0; i < mods.uiCount; ++i)
        {
            if (arFunctor(mods.pData[i]) == BSContainer::kStop)
                break;
        }
    }
}

template void BGSObjectInstanceExtra::ForEachModIndexData<BuildABotModFunctor>(const BuildABotModFunctor&) const;
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_ad5a55a4

// @f4 0x1409f0ee0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_uchar {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_uint_uchar(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_uint_uchar(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_uchar

// @f4 0x1409f0fa0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BuildABot {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_BuildABot(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_BuildABot

// @f4 0x1409f1060  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f1120  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSGeometry {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Entry
{
    NiRefObject* key;               // 0x00
    Entry* next;          // 0x08
};

typedef void (*Functor)(const Entry&, const Entry&);

struct Table
{
    void BSTScatterTableBase_KillTable_NiPointer_BSGeometry(Functor aFunctor, bool abFreeMemory);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t mask;                  // 0x0c
    char pad10[0x10];
    Entry* pTable;        // 0x20
};

void Table::BSTScatterTableBase_KillTable_NiPointer_BSGeometry(Functor aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        Entry* entry = pTable;
        int32_t remaining = capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    aFunctor(*entry, *entry);
                    NiRefObject* object = entry->key;
                    entry->next = 0;
                    if (object)
                    {
                        long count = _InterlockedDecrement(&object->refCount);
                        if (count == 0)
                            object->DeleteThis();
                    }
                }
                ++entry;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry* memory = pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
            capacity = 0;
            pTable = 0;
        }
    }
    else
        capacity = 0;
    freeCount = capacity;
    mask = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSGeometry

// @f4 0x1409f11f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    uint8_t value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_uchar(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint8_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_uchar(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor

// @f4 0x1409f1360  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BuildABot {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BuildABot(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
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
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BuildABot(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BuildABot

// @f4 0x1409f1490  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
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
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot

// @f4 0x1409f15c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSGeometry {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr {
    BSGeometry* ptr;
    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        BSGeometry* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    NiPtr key;
    ScatterEntry* next;
    ScatterEntry(const NiPtr& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_BSGeometry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, BSGeometry* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const NiPtr* key);
};

// src: PC_PDB_2019 0x1409f15c0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const NiPtr* aKey) {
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
                if (cur->key.ptr == aKey->ptr) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiPointer_BSGeometry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.ptr, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1409f1720  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_uchar(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_uchar(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableKernel

// @f4 0x1409f17b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BuildABot {
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BuildABot(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BuildABot(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BuildABot(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BuildABot

// @f4 0x1409f1840  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot {
void BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot

// @f4 0x1409f18d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_NiPointer_BSGeometry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiPointer_BSGeometry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1409f1960  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f {
struct TraversalVisitor;

int BuildABot_lambda_0d46497f_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BuildABot_lambda_0d46497f_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f

// @f4 0x1409f1a30  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85 {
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
int BuildABot_lambda_50dbdd85_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BuildABot_lambda_50dbdd85_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_50dbdd85

// @f4 0x1409f1af0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_87b840ec {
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
int BuildABot_lambda_87b840ec_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BuildABot_lambda_87b840ec_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_87b840ec

// @f4 0x1409f1be0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_uint {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_uint(ScrapArray10* array, uint32_t auiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, auiReserveSize, 0x10);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_uint

// @f4 0x1409f1c50  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_BuildABot {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_BuildABot();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_BuildABot()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_ctor_BuildABot

// @f4 0x1409f1c80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x1409f1ca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_ctor

// @f4 0x1409f1cc0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator_uint {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSTArray_ctor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator_uint(ScrapArray10* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, aiReserveSize, 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator_uint

// @f4 0x1409f1d30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BuildABot {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_BuildABot();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_BuildABot()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_BuildABot

// @f4 0x1409f1d60  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSTTuple_BGSMod_Attachment_Mod_uchar_uint {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, aiReserveSize, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BGSMod_Attachment_Mod_uchar_uint

// @f4 0x1409f1e80  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSConnectPoint {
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

void* BSTObjectArena_ctor_BSConnectPoint(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BSConnectPoint

// @f4 0x1409f1ec0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_Mod {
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

void* BSTObjectArena_ctor_Mod(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_Mod

// @f4 0x1409f1f00  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1409f1f40  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1409f24d0  game/interface/BuildABot.h:115
namespace ns_BuildABot_ModTreeNode_ctor {
// A dynamically grown array of pointers with a heap allocator.  src: PDB 1.10.155
struct ArrayHeapBase {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// One slot of the weapon/robot mod tree.  src: PDB 1.10.155
struct ModTreeNode {
    char Name[8];                 // BSFixedString
    ArrayHeapBase ChildrenA;      // 0x08
    ArrayHeapBase AvailableModA;  // 0x20
    ModTreeNode* pParent;         // 0x38
    const void* pKeyword;         // 0x40
    uint32_t SelectedModIdx;      // 0x48
    unsigned char ucIndex;        // 0x4c
};

void BSFixedString_ctor(void* fixedString);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

// BuildABot::ModTreeNode::ModTreeNode  // src: PDB 1.10.155
ModTreeNode* BuildABot_ModTreeNode_ctor(ModTreeNode* self)
{
    ArrayHeapBase* pChildren = &self->ChildrenA;
    BSFixedString_ctor(&self->Name);
    BSTArrayHeapAllocator_ctor(&pChildren->allocator);
    BSTArrayBase_ctor(&pChildren->base);
    BSTArrayHeapAllocator_ctor(&self->AvailableModA.allocator);
    BSTArrayBase_ctor(&self->AvailableModA.base);
    self->pParent = nullptr;
    self->pKeyword = nullptr;
    self->SelectedModIdx = 0;
    self->ucIndex = 0;
    return self;
}
}   // namespace ns_BuildABot_ModTreeNode_ctor

// @f4 0x1409f25b0
namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_dtor {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSMod_Attachment_ModUcharArrayScrap::BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_BGSMod_Attachment_Mod_unsigned_char_dtor

// @f4 0x1409f25e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_dtor {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BuildABot_ModTreeNodePtrArray::BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x1409f2620  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_dtor {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMod_Attachment_ModPtrArray::BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_dtor

// @f4 0x1409f2660  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator

// @f4 0x1409f2690  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BuildABot {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BuildABot();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBGSMod_Attachment_ModUcharArray::BSTArray_dtor_BuildABot()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BuildABot

// @f4 0x1409f2740  bscore/BSTObjectArena.h:149
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_BSConnectPoint(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}

// @f4 0x1409f2860  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_Mod {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_Mod(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_Mod

// @f4 0x1409f2980  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&m_uiRefCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases remaining smart-pointer items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1409f2ab0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1409f2c20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_uchar {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_uchar(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_uchar(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_uchar(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_uchar

// @f4 0x1409f2ce0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BuildABot {
struct TableEntry
{
    void* key;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BuildABot(TableEntry* entry, void** key);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTScatterTableBase_dtor_BSTScatterTableTraits_BuildABot(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BuildABot(entry, &entry->key);
                entry->next = 0;
            }
        }

        TableEntry* allocation = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);

        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BuildABot

// @f4 0x1409f2da0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f2e60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiPointer_BSGeometry {
struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object2
{
    NiRefObject* m0;
    void* m8;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry(void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_dtor_NiPointer_BSGeometry(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry(pTable, pTable);
                    NiRefObject* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
                        if (refCount == 0)
                        {
                            value->DeleteThis();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiPointer_BSGeometry

// @f4 0x1409f30f0  game/interface/BuildABot.h:75
namespace ns_BuildABot_ModTreeNode_dtor {
// A heap array laid out as the engine's BSTArray: allocator block, then element count.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ModTreeNode
{
    void* Name;
    HeapArray ChildrenA;
    HeapArray AvailableModA;
};

void ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator(HeapArray* array, bool release);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSFixedString_dtor(ModTreeNode* owner);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

// Releases both arrays, destroys them, then runs the base teardown.
void BuildABot_ModTreeNode_dtor(ModTreeNode* owner)
{
    ClearArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator(&owner->ChildrenA, true);
    ClearArray(&owner->AvailableModA);
    ClearArray(&owner->AvailableModA);
    BSTArrayBase_dtor(&owner->AvailableModA.base);
    BSTArrayHeapAllocator_dtor(&owner->AvailableModA.allocator);
    ClearArray(&owner->ChildrenA);
    BSTArrayBase_dtor(&owner->ChildrenA.base);
    BSTArrayHeapAllocator_dtor(&owner->ChildrenA.allocator);
    BSFixedString_dtor(owner);
}
}   // namespace ns_BuildABot_ModTreeNode_dtor

// @f4 0x1409f3510  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BuildABot_ModTreeNode_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BuildABot_ModTreeNode_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_BuildABot_ModTreeNode_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BuildABot_ModTreeNode_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BuildABot_ModTreeNode_operator_call

// @f4 0x1409f35a0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5b65a8b5_operator_call {
// The inner handler interface.  src: reasoned name
struct IKeywordFormBase {
    virtual void Unknown00();
    virtual bool Run(void* argument, uint32_t flags);  // +0x08
};

// The lookup record: a result byte and a handle to the handler.  src: reasoned name
struct LookupRecord {
    uint8_t* result;   // +0x00
    void** handle;     // +0x08
};

// An object that owns a lookup record.  src: reasoned name
struct LookupOwner {
    LookupRecord* record;  // +0x00
};

// Runs the handler and stores its verdict, returning whether it failed.
// src: reasoned name
bool RunLookup(LookupOwner* self, void** akKey)
{
    LookupRecord* record = self->record;
    IKeywordFormBase* handler = *(IKeywordFormBase**)record->handle;

    bool value = handler->Run(*akKey, 0);
    *record->result = value;
    return *record->result == 0;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5b65a8b5_operator_call

// @f4 0x1409f35e0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a2667641_operator_call {
class BGSKeywordForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t GetFormComponentType(uint64_t, uint32_t) = 0;
};
uint64_t BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert(uint64_t, uint32_t, uint64_t);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_a2667641_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value151);
    const uint64_t callResult311 = reinterpret_cast<BGSKeywordForm*>((value181 + 0x158))->GetFormComponentType(value91, 0);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value61);
        const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value61 + 0x8);
        BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert(value411, 0, value381);
        const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
        *reinterpret_cast<uint8_t*>(value521) = 1;
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value61 + 0x10);
    const uint8_t value651 = *reinterpret_cast<const uint8_t*>(value591);
    return value651 == static_cast<uint8_t>(0);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a2667641_operator_call

// @f4 0x1409f3630  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_d84a282d_operator_call {
extern float real_3f800000;  // the value passed

void BSShaderUtil_SetMaterialAlpha(void* object, float value, uint32_t flags);  // the call

// src: reasoned name (one instance of a functor template; the first parameter is the unused functor). Calls
// 0x14281a880 on the item with real_3f800000 and 0; asks to continue.
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_d84a282d_operator_call(void* functor, void* const* akKey)
{
    BSShaderUtil_SetMaterialAlpha(*akKey, real_3f800000, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_d84a282d_operator_call

// @f4 0x1409f3660  shared/animation/animationsystemutils_visitor.h:28
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BuildABot {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int BuildABot_ChangeRegistrationForTransformDelta_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BuildABot(UnkOwner* owner, void** aspGraph)
{
    int result = 1;
    if (*aspGraph)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*aspGraph);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = BuildABot_ChangeRegistrationForTransformDelta_operator_call(owner->handler, *aspGraph, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BuildABot

// @f4 0x1409f36c0  game/interface/BuildABot.cpp:105
namespace ns_BuildABot_ChangeRegistrationForTransformDelta_operator_call {

void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(void* list, Part* part);
void BSTEventSource_BSTransformDeltaEvent_RegisterSink(void* list, Part* part);

// src: reasoned
struct Source
{
    uint8_t        unk000[0x140];
    Part part; // 0x140
};

// src: reasoned
struct Target
{
    uint8_t unk000[0x170];
    uint8_t list[0x10]; // 0x170
};

// src: reasoned
struct Action
{
    int32_t BuildABot_ChangeRegistrationForTransformDelta_operator_call(Target* target);

    Source* source; // 0x00
    bool              add;    // 0x08
};

// Adds the source's part to the target's list, or removes it. Always succeeds.
int32_t Action::BuildABot_ChangeRegistrationForTransformDelta_operator_call(Target* arhkbGraph)
{
    if (add)
    {
        BSTEventSource_BSTransformDeltaEvent_UnregisterSink(arhkbGraph->list, source ? &source->part : NULL);
    }
    else
    {
        BSTEventSource_BSTransformDeltaEvent_RegisterSink(arhkbGraph->list, source ? &source->part : NULL);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildABot_ChangeRegistrationForTransformDelta_operator_call

// @f4 0x1409f3750
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_uchar_BSTScatterTableDefaultKVStorage

// @f4 0x1409f37a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BuildABot {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BuildABot(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSKeyword_BuildABot

// @f4 0x1409f37f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t f08;           // +0x08

    Cls* BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(bool flags);
};

Cls* Cls::BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(bool flags)
{
    f08 = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f3840
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSGeometry {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSGeometry(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSGeometry

// @f4 0x1409f38b0
namespace ns_NiPointer_BSFadeNode_scalar_deleting_dtor {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_BSFadeNode_scalar_deleting_dtor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_NiPointer_BSFadeNode_scalar_deleting_dtor

// @f4 0x1409f3920
namespace ns_BSInputEventSingleUser_scalar_deleting_dtor {
extern "C" void* BSInputEventUser_vftable;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSInputEventUser {
    uint8_t unk00[0x10];
    void* vtable;
};

extern "C" BSInputEventUser* BSInputEventSingleUser_scalar_deleting_dtor(BSInputEventUser* self, uint32_t flags)
{
    self->vtable = &BSInputEventUser_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSInputEventSingleUser_scalar_deleting_dtor

// @f4 0x1409f3970
namespace ns_BuildABot_InputHandler_scalar_deleting_dtor {
extern "C" void* BuildABot_InputHandler_vftable_BSInputEventReceiver;
extern "C" void* BSInputEventUser_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct InputHandler {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" InputHandler* BuildABot_InputHandler_scalar_deleting_dtor(InputHandler* self, uint32_t flags)
{
    self->vtable = &BuildABot_InputHandler_vftable_BSInputEventReceiver;
    self->vtable10 = &BSInputEventUser_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BuildABot_InputHandler_scalar_deleting_dtor

// @f4 0x1409f39d0
namespace ns_BuildABot_ModTreeNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BuildABot_ModTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BuildABot_ModTreeNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BuildABot_ModTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BuildABot_ModTreeNode_scalar_deleting_dtor

// @f4 0x1409f3a30  bscore/BSTArray.inl:602
namespace ns_BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_Add {
// src: modding community (Buffout 4 PDB)
namespace BuildABot {
class ModTreeNode;
}

class ScrapHeap;

// BSTArray<BuildABot::ModTreeNode*, BSScrapArrayAllocator>
struct BuildABotModTreeNodePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BuildABot::ModTreeNode*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BuildABotModTreeNodePtrArrayScrap::Add(BuildABot::ModTreeNode*&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BuildABot::ModTreeNode*));
    new (&static_cast<BuildABot::ModTreeNode**>(data)[index]) BuildABot::ModTreeNode*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_Add

// @f4 0x1409f3a90  bscore/BSTArray.inl:584
namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_Add

// @f4 0x1409f3af0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_BuildABot {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESBoundObject_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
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
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Add_BuildABot

// @f4 0x1409f3b50  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add_BuildABot {
// The same machine code as BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Add(BSTTuple<hknpBodyId,hknpBodyId>&&) (0x14063a330); the declarations below are named after that copy's types.

// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add(BSTTupleHknpBodyIdHknpBodyId&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Add_BuildABot

// @f4 0x1409f3bb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArrayScrap::Add(const BSTTupleBGSMod_Attachment_ModUchar& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator

// @f4 0x1409f3c20  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BuildABot {
// BSTTuple<BGSMod::Attachment::Mod*,uchar>
struct BSTTupleBGSMod_Attachment_ModUchar {
    BSTTupleBGSMod_Attachment_ModUchar(const BSTTupleBGSMod_Attachment_ModUchar& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSMod_Attachment_ModUchar& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSMod_Attachment_ModUcharArray::Add(const BSTTupleBGSMod_Attachment_ModUchar& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSMod_Attachment_ModUchar));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSMod_Attachment_ModUchar*>(data)[index]) BSTTupleBGSMod_Attachment_ModUchar(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BuildABot

// @f4 0x1409f3c90  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSConnectPoint {
void** BSTObjectArena_Reserve_BSConnectPoint(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BSConnectPoint(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_BSConnectPoint(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSConnectPoint

// @f4 0x1409f3cc0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_Mod {
// src: reasoned name. A word and a byte.
struct WordAndByte {
    void* word;    // 00
    uint8_t byte;  // 08
};

// src: reasoned name. A table with a count at +0x38.
struct CountedSlotTable {
    char unk00[0x38];
    int32_t count;  // 38
};

WordAndByte* BSTObjectArena_Reserve_Mod(CountedSlotTable* table);  // the slot to fill (null when none)

// src: reasoned name. Copies the value into the table's slot, if any; returns the last index.
int32_t BSTObjectArena_Add_Mod(CountedSlotTable* table, const WordAndByte* arElem)
{
    WordAndByte* slot = BSTObjectArena_Reserve_Mod(table);
    if (slot) {
        slot->word = arElem->word;
        slot->byte = arElem->byte;
    }
    return table->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_Mod

// @f4 0x1409f3d30  bscore/BSTArray.inl:731
namespace ns_BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1409f3d70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1409f3db0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1409f3df0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator

// @f4 0x1409f3e30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BuildABot {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BuildABot(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_BuildABot

// @f4 0x1409f3e70  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_uchar_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x1409f3ec0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BuildABot {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BuildABot(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BuildABot

// @f4 0x1409f3f10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f3f60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_BSGeometry {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiPointer_BSGeometry(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiPointer_BSGeometry

// @f4 0x1409f3fb0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSConnectPoint {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_Begin_BSConnectPoint();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_Begin_BSConnectPoint()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_Begin_BSConnectPoint

// @f4 0x1409f4020  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_Mod {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_Begin_Mod();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader::BSTObjectArena_Begin_Mod()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_Begin_Mod

// @f4 0x1409f4090  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Begin {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1409f4100  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Begin {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1409f4230  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_Clear {
struct BuildABot_ModTreeNode;  // BuildABot::ModTreeNode

// BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator>
struct BuildABot_ModTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BuildABot_ModTreeNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BuildABot_ModTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x1409f4260  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_Clear {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod

// BSTArray<BGSMod::Attachment::Mod*, BSTArrayHeapAllocator>
struct BGSMod_Attachment_ModPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSMod_Attachment_ModPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_Clear

// @f4 0x1409f4290  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BGSMod(bool enable);
};

void NiCamera::BSTArray_Clear_BGSMod(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator

// @f4 0x1409f42c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BuildABot {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSTArrayHeapAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBGSMod_Attachment_ModUcharArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BuildABot

// @f4 0x1409f42f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSConnectPoint {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_Clear_BSConnectPoint(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSConnectPoint

// @f4 0x1409f4440  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_Mod {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_Mod(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Mod

// @f4 0x1409f4590  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        NiRefObject* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1409f46f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&m_uiRefCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        NiRefObject* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1409f4890  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSConnectPoint {
// BSTObjectArena_ClearFront_BSConnectPoint: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSConnectPoint(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSConnectPoint(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSConnectPoint

// @f4 0x1409f4920  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_Mod {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<BGSMod::Attachment::Mod*,uchar> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleBGSMod_Attachment_ModUcharItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBGSMod_Attachment_ModUcharItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleBGSMod_Attachment_ModUcharItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_Mod

// @f4 0x1409f49b0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSFadeNode {

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSFadeNode(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSFadeNode(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSFadeNode(bool abFreeMemory)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BSFadeNode(this, abFreeMemory);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSFadeNode

// @f4 0x1409f4a10  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSGeometry {

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSGeometry(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSGeometry(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSGeometry(bool abFreeMemory)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		BSTObjectArena_RemoveHeadPage_BSGeometry(this, abFreeMemory);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSGeometry

// @f4 0x1409f4b20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_uchar {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_uchar(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_uchar

// @f4 0x1409f4b60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_BuildABot {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_BuildABot(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_BuildABot

// @f4 0x1409f4ba0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f4be0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSGeometry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSGeometry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSGeometry

// @f4 0x1409f4ca0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BGSMod()
{
}

// @f4 0x1409f4cb0  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_End_BSConnectPoint {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_End_BSConnectPoint() const;
};

Position PagedBuffer::BSTObjectArena_End_BSConnectPoint() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_End_BSConnectPoint

// @f4 0x1409f4cf0  bscore/BSTObjectArena.h:535
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}

// @f4 0x1409f4d30  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_End {
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_End() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_End

// @f4 0x1409f4d70  bscore/BSTObjectArena.h:535
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_End {
struct Page
{
    uint8_t unk000[0x100];
    void**  overflow; // 0x100
};

struct Position
{
    Position(void** item, void* owner) : item(item), owner(owner) {}

    void** item;  // 0x00
    void*  owner; // 0x08
};

struct Container
{
    Position BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_End();

    uint8_t         unk00[0x18];
    Page* page;  // 0x18
    uint64_t        unk20;
    void**          first; // 0x28
};

// Returns the position of the start of the storage in use, with no owner.
Position Container::BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_End()
{
    void** item = first;
    if (page && item >= reinterpret_cast<void**>(&page->overflow) && page->overflow)
    {
        item = page->overflow;
    }
    return Position(item, NULL);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_End

// @f4 0x1409f4db0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_BGSKeyword {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_BGSKeyword();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends::BSTScatterTableBase_EndImpl_BGSKeyword()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSKeyword

// @f4 0x1409f4de0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_BGSMod {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_BGSMod();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends::BSTScatterTableBase_EndImpl_BGSMod()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BGSMod

// @f4 0x1409f4e10  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_BSGeometry {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_BSGeometry();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends::BSTScatterTableBase_EndImpl_BSGeometry()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_BSGeometry

// @f4 0x1409f4e40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_uchar {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_uint_uchar(void*);

void BSTHashMapBase_GetAt_uchar(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_uint_uchar(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_uchar

// @f4 0x1409f4e50  bscore/BSTScatterTable.h:301
struct HashEntry1581f0 {
    uint32_t key;
    uint32_t unk04;
    HashEntry1581f0* next;
};

struct HashTable1581f0 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry1581f0* end;
};

HashEntry1581f0* BSTScatterTableKernel_GetAt_uchar_BSTScatterTableHeapAllocator(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}

// @f4 0x1409f4ea0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
namespace BGSMod { namespace Attachment { class Mod; } }


template <class T>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};


template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue,
                       BGSMod::Attachment::Mod const* const& aKey) const;
};

template <class KeyT, class ValueT, class Policy, class HashPolicy, class Allocator, unsigned int Buckets>
struct BSTScatterTableTraits {
    typedef KeyT Key;
    typedef ValueT Value;
    typedef BSTScatterTableEntry<KeyT, ValueT, Policy> Entry;
};

// src: PC_PDB_2019 0x1409f4ea0
BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const*
BSTScatterTableKernel<BSTScatterTableTraits<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<BGSMod::Attachment::Mod const*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> >, 8> >::GetAt(
    BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> const* apTable,
    unsigned int aHashValue,
    BGSMod::Attachment::Mod const* const& aKey) const
{
    typedef BSTScatterTableEntry<BGSMod::Attachment::Mod const*, BGSMod::Attachment::Mod const*, BSTSetKeyValuePolicy> Entry;

    Entry const* result = nullptr;
    BSTScatterTableKernel const* table = this;
    if (apTable) {
        uint64_t index = (uint64_t)(*(uint32_t*)(table + 4) - 1) & (uint64_t)aHashValue;
        Entry const* entry = apTable + index;
        if (entry && entry->next) {
            BGSMod::Attachment::Mod const* key = aKey;
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != *(Entry const**)(table + 0x10));
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f4ef0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_uchar {
struct HashEntry {
    int key;
    uint8_t value;
    uint8_t unk_05[3];
    HashEntry* next;
};

struct HashTable {
    uint8_t unk_00[4];
    uint32_t bucketCount;
    uint8_t unk_08[8];
    HashEntry* end;
    uint8_t unk_18[8];
    HashEntry* buckets;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, int key, int seed);

// BSTScatterTableBase_GetAtImpl_uint_uchar: finds the entry for a key in the bucket table and copies its byte value out.
bool BSTScatterTableBase_GetAtImpl_uint_uchar(HashTable* table, const int* aKey, uint8_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* match = 0;
    if (table->buckets) {
        HashEntry* node = table->buckets + ((table->bucketCount - 1) & hash);
        if (node && node->next) {
            int key = *aKey;
            do {
                if (node->key == key) {
                    match = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool found = match != 0;
    if (found) {
        *aValue = match->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_uchar

// @f4 0x1409f4f80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct Entry {
    uint64_t val;
    Entry* next;
};

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;
    uint64_t f18;
    Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find(const uint64_t* key, uint64_t* out);
};

bool Table::Find(const uint64_t* aKey, uint64_t* aValue) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, *aKey, 0);
    Entry* found = 0;
    if (entries) {
        Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *aKey;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f5050  bscore/bstset.h:68
namespace ns_BSTSetBase_GetIsElement_BGSMod {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains(Owner* owner, const uint64_t& arElem)
{
    return owner->table.find(arElem) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_BGSMod

// @f4 0x1409f50e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_uchar {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_uint_uchar(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_uchar

// @f4 0x1409f5130  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BuildABot {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BuildABot(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BuildABot

// @f4 0x1409f5180  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f51d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_BSGeometry {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_BSGeometry(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiPointer_BSGeometry

// @f4 0x1409f5220  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BuildABot {
// BSTScatterTableKernel_GetOccupied_BuildABot: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BuildABot(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BuildABot

// @f4 0x1409f5240  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSMod {
// BSTScatterTableKernel_GetOccupied_BGSMod: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSMod(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSMod

// @f4 0x1409f5260  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSGeometry {
// BSTScatterTableKernel_GetOccupied_BSGeometry: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSGeometry(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSGeometry

// @f4 0x1409f5280  bsdevices/BSInputEvent.h:381
namespace ns_BSInputEventUser_HandleInputEvent {
struct InputEvent {
    char unk00[0x10];
    int type;
    char unk14[0x10];
    int handled;
};

struct BSInputEventUser {
    virtual void v00();
    virtual bool ShouldHandleEvent(const InputEvent* ev);
    virtual void On6(const InputEvent* ev);
    virtual void On5(const InputEvent* ev);
    virtual void On4(const InputEvent* ev);
    virtual void On2(const InputEvent* ev);
    virtual void On1(const InputEvent* ev);
    virtual void On3(const InputEvent* ev);
    virtual void On0(const InputEvent* ev);
    unsigned char enabled;

    void HandleInputEvent(const InputEvent* ev);
};

// src: PC_PDB_2019 0x1409f5280
void BSInputEventUser::HandleInputEvent(const InputEvent* apEvent) {
    if (enabled && apEvent && apEvent->handled != 2 && ShouldHandleEvent(apEvent)) {
        switch (apEvent->type) {
        case 0:
            On0(apEvent);
            break;
        case 3:
            On3(apEvent);
            break;
        case 1:
            On1(apEvent);
            break;
        case 2:
            On2(apEvent);
            break;
        case 4:
            On4(apEvent);
            break;
        case 5:
            On5(apEvent);
            break;
        case 6:
            On6(apEvent);
            break;
        default:
            break;
        }
    }
}
}   // namespace ns_BSInputEventUser_HandleInputEvent

// @f4 0x1409f53a0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_BSGeometry_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiPointer_BSGeometry_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_BSGeometry_Hash

// @f4 0x1409f54c0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator

// @f4 0x1409f5500  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BuildABot {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x10 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_BuildABot(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BuildABot

// @f4 0x1409f55c0  bscore/BSTArray.inl:745
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, void* const& aValue)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, aiIndex, sizeof(void*));
    if (inserted)
    {
        void** slot = static_cast<void**>(array->items) + aiIndex;
        if (slot)
            *slot = aValue;
    }
    return inserted;
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_Insert

// @f4 0x1409f56a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator_uint {
namespace BGSMod
{
namespace Attachment
{
struct Mod; // src: PDB 1.10.155
}
}

class ScrapHeap; // src: PDB 1.10.155

// BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>  // src: PDB 1.10.155
struct ModAttachmentTuple
{
    const BGSMod::Attachment::Mod* First;
    unsigned char Second;
};

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ModAttachmentTupleArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapArrayAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, ScrapArrayAllocatorFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod const *,unsigned char>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155
bool BSTArray_Insert_BGSMod(ModAttachmentTupleArray* pArray, uint32_t aiIndex, const ModAttachmentTuple* aValue)
{
    uint32_t uiAllocSize = pArray->allocator.capacity;
    void* pBuffer = pArray->allocator.data;
    ScrapArrayAllocatorFunctor functor;
    functor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.pAllocator = &pArray->allocator;
    bool result = BSTArrayBase_InsertUninitialized(&pArray->base, &functor, pBuffer, uiAllocSize, aiIndex, 0x10u);
    if (result)
    {
        ModAttachmentTuple* pDest = &((ModAttachmentTuple*)pArray->allocator.data)[aiIndex];
        if (pDest != nullptr)
        {
            pDest->First = aValue->First;
            pDest->Second = aValue->Second;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Insert_BSTTuple_BGSMod_Attachment_Mod_uchar_BSScrapArrayAllocator_uint

// @f4 0x1409f5720  bscore/BSTArray.inl:1024
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InsertUninitialized {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x8-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_TESBoundObject_BSScrapArrayAllocator_InsertUninitialized(ScrapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x8);
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x1409f5760  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BGSMod {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x10-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_BGSMod(ScrapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x10);
}
}   // namespace ns_BSTArray_InsertUninitialized_BGSMod

// @f4 0x1409f57a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_MoveItems

// @f4 0x1409f57d0  bscore/BSTArray.inl:1478
struct ScratchHeap;
struct RecordBuffer;

struct ArrayState
{
    uint32_t count;
};

struct ScratchArrayStorage
{
    ScratchHeap* heap;
    RecordBuffer* buffer;
    uint32_t capacity;
};

struct RecordArray : ScratchArrayStorage
{
    ArrayState state;
};

int BSTArrayBase_MoveItems(ArrayState* state, RecordBuffer* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t count, uint32_t elementSize);

int BSTArray_MoveItems_BGSMod(RecordArray* array, uint32_t destinationIndex, uint32_t sourceIndex, uint32_t count)
{
    return BSTArrayBase_MoveItems(&array->state, array->buffer, destinationIndex, sourceIndex, count, 16);
}

// @f4 0x1409f5800  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_uchar {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_uchar()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_uchar

// @f4 0x1409f5810  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BuildABot {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BuildABot()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BuildABot

// @f4 0x1409f5820  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f5830  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSGeometry

// @f4 0x1409f5840  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSConnectPoint {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BSConnectPoint(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BSConnectPoint

// @f4 0x1409f5850  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BGSMod {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BGSMod(MemberOwner200* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSMod

// @f4 0x1409f5860  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEnd {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEnd(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1409f5870  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEnd {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEnd(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1409f5880  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSConnectPoint {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BSConnectPoint(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BSConnectPoint

// @f4 0x1409f5890  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BGSMod {
// src: reasoned name. An owner with an embedded member at +0x200.
struct MemberOwner200 {
    char unk00[0x200];
    char member[1];  // 200
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BGSMod(MemberOwner200* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSMod

// @f4 0x1409f58a0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEndT {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEndT(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1409f58b0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEndT {
// src: reasoned name. An owner with an embedded member at +0x100.
struct MemberOwner100 {
    char unk00[0x100];
    char member[1];  // 100
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEndT(MemberOwner100* apPage)
{
    return apPage->member;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1409f58c0  bsdevices/BSInputEvent.h:420
namespace ns_BSInputEventSingleUser_PerformInputProcessing {
// src: PC_PDB_2019 0x1409f58c0

extern uint8_t lambda_1472f570_operator_call_helper;


class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing();
    virtual bool AcceptEvent(InputEvent const* apEvent);
    virtual void HandleType6(InputEvent const* apEvent);
    virtual void HandleType5(InputEvent const* apEvent);
    virtual void HandleType4(InputEvent const* apEvent);
    virtual void HandleType2(InputEvent const* apEvent);
    virtual void HandleType1(InputEvent const* apEvent);
    virtual void HandleType3(InputEvent const* apEvent);
    virtual void HandleType0(InputEvent const* apEvent);
};

class BSInputEventSingleUser
{
protected:
    virtual void PerformInputProcessing(InputEvent const* apQueueHead);

public:
    uint8_t unk08[8];
    BSInputEventReceiver receiver;           // 0x10
    bool bEnabled;                           // 0x18
};

void BSInputEventSingleUser::PerformInputProcessing(InputEvent const* apQueueHead)
{
    if (!apQueueHead)
        return;

    InputEvent const* pEvent = apQueueHead;
    while (pEvent) {
        if (pEvent->eHandled != InputEvent::HR_HANDLED_STOP && bEnabled && receiver.AcceptEvent(pEvent)) {
            switch (pEvent->eEventType) {
            case IET_BUTTON:
                receiver.HandleType0(pEvent);
                break;
            case IET_CHAR:
                receiver.HandleType3(pEvent);
                break;
            case IET_MOUSE_MOVE:
                receiver.HandleType1(pEvent);
                break;
            case IET_CURSOR_MOVE:
                receiver.HandleType2(pEvent);
                break;
            case IET_THUMBSTICK:
                receiver.HandleType4(pEvent);
                break;
            case IET_DEVICE_CONNECT:
                receiver.HandleType5(pEvent);
                break;
            case IET_KINECT:
                receiver.HandleType6(pEvent);
                break;
            }
        }
        pEvent = pEvent->pNext;
    }
}
}   // namespace ns_BSInputEventSingleUser_PerformInputProcessing

// @f4 0x1409f5ba0  bsdevices/UserEventDefines.h:131
namespace ns_UserEvents_QLShoulder {
extern int UserEvents_QLShoulder_local_static_guard;
extern unsigned char UserEvents_QLShoulder_LShoulderStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QLShoulder_LShoulderStr();

void* UserEvents_QLShoulder()
{
    if ((UserEvents_QLShoulder_local_static_guard & 1) == 0)
    {
        UserEvents_QLShoulder_local_static_guard = UserEvents_QLShoulder_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QLShoulder_LShoulderStr, "LShoulder");
        atexit_atonexit(atexit_UserEvents_QLShoulder_LShoulderStr);
    }
    return UserEvents_QLShoulder_LShoulderStr;
}
}   // namespace ns_UserEvents_QLShoulder

// @f4 0x1409f5c00  bsdevices/UserEventDefines.h:132
namespace ns_UserEvents_QLTrigger {
extern int UserEvents_QLTrigger_local_static_guard;
extern unsigned char UserEvents_QLTrigger_LTriggerStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QLTrigger_LTriggerStr();

void* UserEvents_QLTrigger()
{
    if ((UserEvents_QLTrigger_local_static_guard & 1) == 0)
    {
        UserEvents_QLTrigger_local_static_guard = UserEvents_QLTrigger_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QLTrigger_LTriggerStr, "LTrigger");
        atexit_atonexit(atexit_UserEvents_QLTrigger_LTriggerStr);
    }
    return UserEvents_QLTrigger_LTriggerStr;
}
}   // namespace ns_UserEvents_QLTrigger

// @f4 0x1409f5c70  bsdevices/UserEventDefines.h:195
extern int UserEvents_QRTrigger_local_static_guard;
extern unsigned char UserEvents_QRTrigger_RTriggerStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRTrigger_RTriggerStr();

void* UserEvents_QRTrigger()
{
    if ((UserEvents_QRTrigger_local_static_guard & 1) == 0)
    {
        UserEvents_QRTrigger_local_static_guard = UserEvents_QRTrigger_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRTrigger_RTriggerStr, "RTrigger");
        atexit_atonexit(atexit_UserEvents_QRTrigger_RTriggerStr);
    }
    return UserEvents_QRTrigger_RTriggerStr;
}

// @f4 0x1409f5ce0  bsdevices/UserEventDefines.h:192
namespace ns_UserEvents_QRotateLeft {
extern int UserEvents_QRotateLeft_local_static_guard;
extern unsigned char UserEvents_QRotateLeft_RotateLeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRotateLeft_RotateLeftStr();

void* UserEvents_QRotateLeft()
{
    if ((UserEvents_QRotateLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QRotateLeft_local_static_guard = UserEvents_QRotateLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRotateLeft_RotateLeftStr, "RotateLeft");
        atexit_atonexit(atexit_UserEvents_QRotateLeft_RotateLeftStr);
    }
    return UserEvents_QRotateLeft_RotateLeftStr;
}
}   // namespace ns_UserEvents_QRotateLeft

// @f4 0x1409f5d40  bsdevices/UserEventDefines.h:193
namespace ns_UserEvents_QRotateRight {
extern int UserEvents_QRotateRight_local_static_guard;
extern unsigned char UserEvents_QRotateRight_RotateRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRotateRight_RotateRightStr();

void* UserEvents_QRotateRight()
{
    if ((UserEvents_QRotateRight_local_static_guard & 1) == 0)
    {
        UserEvents_QRotateRight_local_static_guard = UserEvents_QRotateRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRotateRight_RotateRightStr, "RotateRight");
        atexit_atonexit(atexit_UserEvents_QRotateRight_RotateRightStr);
    }
    return UserEvents_QRotateRight_RotateRightStr;
}
}   // namespace ns_UserEvents_QRotateRight

// @f4 0x1409f5f60  bscore/BSTArray.inl:1098
namespace ns_BSTArray_RRemoveAt_BSTTuple {
// src: PC_PDB_2019 0x1409f5f60

// Private stand-ins until include/ has the types.

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType first;
    SecondType second;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, GetIndex, Remove, RRemoveAt with their
// parameters); the inline members with their bodies as the template defines them; an empty array gives a null iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (size == aiHowMany)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    BSTArrayIterator<T> RRemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >
BSTArray<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>, BSScrapArrayAllocator>::RRemoveAt(
    BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> > aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(0);
    return BSTArrayIterator<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char> >(
        static_cast<BSTTuple<const BGSMod::Attachment::Mod*, unsigned char>*>(QBuffer()) + (uiIndex - 1));
}
}   // namespace ns_BSTArray_RRemoveAt_BSTTuple

// @f4 0x1409f6000  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_uchar {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_uint_uchar
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_uint_uchar* next;
};

struct Table_BSTScatterTableBase_Rehash_uint_uchar
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_uint_uchar* entries;
};

void BSTScatterTableKernel_SetAt_uchar_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_uchar* table, Entry_BSTScatterTableBase_Rehash_uint_uchar* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_uint_uchar* source);

void BSTScatterTableBase_Rehash_uint_uchar(Table_BSTScatterTableBase_Rehash_uint_uchar* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_uint_uchar* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_uint_uchar* entries = (Entry_BSTScatterTableBase_Rehash_uint_uchar*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_uint_uchar), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_uint_uchar* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_uchar_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_uchar

// @f4 0x1409f6110  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* entries;
};

void BSTScatterTableKernel_SetAt_BuildABot_2(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* table, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* source);

void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* entries = (Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BuildABot_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot

// @f4 0x1409f6220  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2(Table_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy

// @f4 0x1409f6330  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiPointer_BSGeometry {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* next;
};

struct Table_BSTScatterTableBase_Rehash_NiPointer_BSGeometry
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* entries;
};

void BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* table, Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* source);

void BSTScatterTableBase_Rehash_NiPointer_BSGeometry(Table_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* entries = (Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_NiPointer_BSGeometry* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiPointer_BSGeometry

// @f4 0x1409f6440  bscore/BSTArray.inl:1040
void BSTArray_BGSMod_Attachment_Mod_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1409f64a0  bscore/BSTArray.inl:1040
void BSTArray_Remove_BGSMod(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}

// @f4 0x1409f6510  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSConnectPoint {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSConnectPoint(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSConnectPoint

// @f4 0x1409f6590  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Mod {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_Mod(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Mod

// @f4 0x1409f6610  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSFadeNode {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSFadeNode(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFadeNode

// @f4 0x1409f6690  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSGeometry {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSGeometry(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSGeometry

// @f4 0x1409f6710  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSConnectPoint {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_Reserve_BSConnectPoint(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BSConnectPoint

// @f4 0x1409f67a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Mod {
void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint64_t size);

struct Chunk
{
    uint8_t items[0x200];
    Chunk* next;      // 0x200
};

struct ChunkQueue
{
    void* BSTObjectArena_Reserve_Mod();

    uint8_t pad[0x10];
    Chunk** tailLink; // 0x10
    Chunk* chunk;     // 0x18
    Chunk* freeList;  // 0x20
    uint8_t* cursor;            // 0x28
    Chunk* first;     // 0x30
    uint32_t count;             // 0x38
};

void* ChunkQueue::BSTObjectArena_Reserve_Mod()
{
    if (!chunk || cursor == chunk->items + 0x200) {
        Chunk* newChunk = freeList;
        if (newChunk) {
            freeList = newChunk->next;
        } else {
            newChunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
        }
        if (newChunk) {
            newChunk->next = 0;
            *tailLink = newChunk;
            tailLink = &newChunk->next;
        }
        chunk = newChunk;
        cursor = newChunk->items;
        if (!first)
            first = newChunk;
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 0x10;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_Mod

// @f4 0x1409f6830  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1409f68c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Reserve {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap {
public:
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 32 items of 8 bytes, then the link to the next block.
struct PoolBlock8 {
    char items[0x100];  // 000
    PoolBlock8* next;   // 100
};

// src: reasoned name. A pool of 8-byte items carved out of linked blocks.
struct ItemPool8 {
    EmbeddedPoolHeap heap;    // 00
    void* unk08;              // 08
    PoolBlock8** tail;        // 10  link field of the last block
    PoolBlock8* current;      // 18  block items are taken from
    PoolBlock8* freeBlocks;   // 20  blocks to reuse
    char* cursor;             // 28  next free item in the current block
    PoolBlock8* first;        // 30
    uint32_t count;           // 38
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Reserve(ItemPool8* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0x100) {
        PoolBlock8* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock8*>(pool->heap.BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock8)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 8;
    return item;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1409f6970  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSMod {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BGSMod(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BGSMod(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSMod

// @f4 0x1409f69c0  bscore/BSTScatterTable.h:370
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_uchar_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}

// @f4 0x1409f6b50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BuildABot_2 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BuildABot_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BuildABot_2

// @f4 0x1409f6cf0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2

// @f4 0x1409f6e90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1409f7030  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_uchar(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_uchar_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_uchar(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_uchar_BSTScatterTableHeapAllocator

// @f4 0x1409f70c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BuildABot_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BuildABot(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BuildABot_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BuildABot(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BuildABot(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BuildABot_2

// @f4 0x1409f7150  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSMod_Attachment_BuildABot(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSMod_Attachment_BuildABot_2

// @f4 0x1409f71e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiPointer_BSGeometry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiPointer_BSGeometry_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiPointer_BSGeometry(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPointer_BSGeometry_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1409f7280  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BGSMod {
struct BSTTupleBGSMod_Attachment_ModUchar;  // BSTTuple<BGSMod::Attachment::Mod*,uchar>
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSMod::Attachment::Mod*,uchar>, BSScrapArrayAllocator>
struct BSTTupleBGSMod_Attachment_ModUcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSMod_Attachment_ModUcharArrayScrap::SetSize(uint32_t aiNewSize)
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
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSMod::Attachment::Mod*,uchar>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BGSMod

// @f4 0x1409f7460  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSConnectPoint {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_begin_BSConnectPoint();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_begin_BSConnectPoint()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_begin_BSConnectPoint

// @f4 0x1409f74d0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BGSMod {
// src: reasoned name. A block of a chunked queue: 0x200 bytes of items, then the link to the next block.
struct QueueBlock200 {
    char items[0x200];    // 000
    QueueBlock200* next;  // 200
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition200 {
    QueuePosition200(char* item, QueueBlock200* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock200* block;  // 08
};

// src: reasoned name. A chunked queue of 0x200-byte blocks.
struct ChunkedQueue200 {
    void* unk00;           // 00
    QueueBlock200* first;  // 08
    void* unk10;           // 10
    QueueBlock200* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue200Reader : public ChunkedQueue200 {
public:
    QueuePosition200 BSTObjectArena_begin_BGSMod();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition200 ChunkedQueue200Reader::BSTObjectArena_begin_BGSMod()
{
    return writePosition == readPosition ? QueuePosition200(ReadStart(), 0)
                                         : QueuePosition200(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_begin_BGSMod

// @f4 0x1409f7540  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_begin {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSFadeNode_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1409f75b0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_begin {
// src: reasoned name. A block of a chunked queue: 0x100 bytes of items, then the link to the next block.
struct QueueBlock100 {
    char items[0x100];    // 000
    QueueBlock100* next;  // 100
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition {
    QueuePosition(char* item, QueueBlock100* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock100* block;  // 08
};

// src: reasoned name. A chunked queue of 0x100-byte blocks.
struct ChunkedQueue100 {
    void* unk00;           // 00
    QueueBlock100* first;  // 08
    void* unk10;           // 10
    QueueBlock100* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueueReader : public ChunkedQueue100 {
public:
    QueuePosition BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_begin();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition ChunkedQueueReader::BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_begin()
{
    return writePosition == readPosition ? QueuePosition(ReadStart(), 0)
                                         : QueuePosition(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSGeometry_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x142a75830  game/interface/BuildABot.cpp:565
namespace ns_init_BuildABot_AnimLoadFormBuffer {
extern unsigned char BGSLoadFormBuffer_vftable[];
extern unsigned char BuildABot_AnimLoadFormBuffer_iFormID[];
extern void* BuildABot_AnimLoadFormBuffer;
void BGSLoadFormData_ctor(void*);
void BGSLoadGameBuffer_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_AnimLoadFormBuffer();

void init_BuildABot_AnimLoadFormBuffer()
{
    BGSLoadGameBuffer_ctor(&BuildABot_AnimLoadFormBuffer);
    BGSLoadFormData_ctor(BuildABot_AnimLoadFormBuffer_iFormID);
    BuildABot_AnimLoadFormBuffer = BGSLoadFormBuffer_vftable;
    atexit_atonexit(atexit_BuildABot_AnimLoadFormBuffer);
}
}   // namespace ns_init_BuildABot_AnimLoadFormBuffer

// @f4 0x142a75870  game/interface/BuildABot.cpp:522
namespace ns_init_BuildABot_AssignedModToIndexMap {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_AssignedModToIndexMap;

void init_BuildABot_AssignedModToIndexMap()
{
    atexit_atonexit(&atexit_BuildABot_AssignedModToIndexMap);
}
}   // namespace ns_init_BuildABot_AssignedModToIndexMap

// @f4 0x142a75880  game/interface/BuildABot.cpp:525
namespace ns_init_BuildABot_CodsworthReplacementA {
extern unsigned char BuildABot_CodsworthReplacementA[];
extern unsigned char BuildABot_CodsworthReplacementA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_CodsworthReplacementA();

void init_BuildABot_CodsworthReplacementA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_CodsworthReplacementA);
    BSTArrayBase_ctor(BuildABot_CodsworthReplacementA_iSize);
    atexit_atonexit(atexit_BuildABot_CodsworthReplacementA);
}
}   // namespace ns_init_BuildABot_CodsworthReplacementA

// @f4 0x142a758b0  game/interface/BuildABot.cpp:526
extern unsigned char BuildABot_CurieReplacementA[];
extern unsigned char BuildABot_CurieReplacementA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_CurieReplacementA();

void init_BuildABot_CurieReplacementA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_CurieReplacementA);
    BSTArrayBase_ctor(BuildABot_CurieReplacementA_iSize);
    atexit_atonexit(atexit_BuildABot_CurieReplacementA);
}

// @f4 0x142a758e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BuildABot {
extern float DEG_1_BuildABot;
extern float real_41700000;
extern float DEG_15_BuildABot;

void init_DEG_15_BuildABot()
{
	DEG_15_BuildABot = real_41700000 * DEG_1_BuildABot;
}
}   // namespace ns_init_DEG_15_BuildABot

// @f4 0x142a75900  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BuildABot {
extern float DEG_TO_RAD_BuildABot;
extern float DEG_1_BuildABot;

void init_DEG_1_BuildABot()
{
    DEG_1_BuildABot = DEG_TO_RAD_BuildABot;
}
}   // namespace ns_init_DEG_1_BuildABot

// @f4 0x142a75920  game/interface/BuildABot.cpp:533
namespace ns_init_BuildABot_DirectionalExclusionA {
extern unsigned char BuildABot_DirectionalExclusionA[];
extern unsigned char BuildABot_DirectionalExclusionA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_DirectionalExclusionA();

void init_BuildABot_DirectionalExclusionA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_DirectionalExclusionA);
    BSTArrayBase_ctor(BuildABot_DirectionalExclusionA_iSize);
    atexit_atonexit(atexit_BuildABot_DirectionalExclusionA);
}
}   // namespace ns_init_BuildABot_DirectionalExclusionA

// @f4 0x142a75950  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BuildABot[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BuildABot()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BuildABot, 0);
}

// @f4 0x142a75960  game/interface/BuildABot.cpp:543
namespace ns_init_BuildABot_EquipWeapFirstKeywords {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_EquipWeapFirstKeywords;

void init_BuildABot_EquipWeapFirstKeywords()
{
    atexit_atonexit(&atexit_BuildABot_EquipWeapFirstKeywords);
}
}   // namespace ns_init_BuildABot_EquipWeapFirstKeywords

// @f4 0x142a75970  game/interface/BuildABot.cpp:1481
namespace ns_init_BuildABot_VATSHighlightUtils_FadedGeometrySet {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_VATSHighlightUtils_FadedGeometrySet;

void init_BuildABot_VATSHighlightUtils_FadedGeometrySet()
{
    atexit_atonexit(&atexit_BuildABot_VATSHighlightUtils_FadedGeometrySet);
}
}   // namespace ns_init_BuildABot_VATSHighlightUtils_FadedGeometrySet

// @f4 0x142a75980  game/interface/BuildABot.cpp:569
namespace ns_init_BuildABot_ModAndIdxRemovedFromCurrentNodeA {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BuildABot_ModAndIdxRemovedFromCurrentNodeA[];
extern unsigned char BuildABot_ModAndIdxRemovedFromCurrentNodeA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_ModAndIdxRemovedFromCurrentNodeA();

void init_BuildABot_ModAndIdxRemovedFromCurrentNodeA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_ModAndIdxRemovedFromCurrentNodeA);
    BSTArrayBase_ctor(BuildABot_ModAndIdxRemovedFromCurrentNodeA_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = BuildABot_ModAndIdxRemovedFromCurrentNodeA;
        BSTArrayBase_InitialReserve(BuildABot_ModAndIdxRemovedFromCurrentNodeA_iSize, &tmp, 0x10 + 4, 0x10);
    }
    atexit_atonexit(atexit_BuildABot_ModAndIdxRemovedFromCurrentNodeA);
}
}   // namespace ns_init_BuildABot_ModAndIdxRemovedFromCurrentNodeA

// @f4 0x142a759e0  game/interface/BuildABot.cpp:529
namespace ns_init_BuildABot_ModExclusionA {
extern unsigned char BuildABot_ModExclusionA[];
extern unsigned char BuildABot_ModExclusionA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BuildABot_ModExclusionA();

void init_BuildABot_ModExclusionA()
{
    BSTArrayHeapAllocator_ctor(BuildABot_ModExclusionA);
    BSTArrayBase_ctor(BuildABot_ModExclusionA_iSize);
    atexit_atonexit(atexit_BuildABot_ModExclusionA);
}
}   // namespace ns_init_BuildABot_ModExclusionA

// @f4 0x142a75a10  game/interface/BuildABot.cpp:519
void atexit_atonexit(void* object);
extern char atexit_BuildABot_ModFormToRaceFormMap;

void init_BuildABot_ModFormToRaceFormMap()
{
    atexit_atonexit(&atexit_BuildABot_ModFormToRaceFormMap);
}

// @f4 0x142a75a20  game/interface/BuildABot.cpp:539
namespace ns_init_BuildABot_SelectionDirectionalExcludedMods {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_SelectionDirectionalExcludedMods;

void init_BuildABot_SelectionDirectionalExcludedMods()
{
    atexit_atonexit(&atexit_BuildABot_SelectionDirectionalExcludedMods);
}
}   // namespace ns_init_BuildABot_SelectionDirectionalExcludedMods

// @f4 0x142a75a30  game/interface/BuildABot.cpp:536
namespace ns_init_BuildABot_SelectionExcludedMods {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_SelectionExcludedMods;

void init_BuildABot_SelectionExcludedMods()
{
    atexit_atonexit(&atexit_BuildABot_SelectionExcludedMods);
}
}   // namespace ns_init_BuildABot_SelectionExcludedMods

// @f4 0x142a75a40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BuildABot {
extern float fHk2BSScaleSC_BuildABot;
extern float fBS2HkScaleSC_BuildABot;

float init_bhkConvert_fBS2HkScaleSC_BuildABot()
{
    fBS2HkScaleSC_BuildABot = 1.0f / fHk2BSScaleSC_BuildABot;
    return 1.0f / fHk2BSScaleSC_BuildABot;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BuildABot

// @f4 0x142a75ad0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BuildABot {
extern float DEG_15_BuildABot;
extern float fMaxAngleToConsiderForwardC_BuildABot;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BuildABot()
{
    fMaxAngleToConsiderForwardC_BuildABot = DEG_15_BuildABot;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BuildABot

// @f4 0x142a75af0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BuildABot {
extern float DEG_15_BuildABot;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BuildABot;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BuildABot()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BuildABot = DEG_15_BuildABot;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BuildABot

// @f4 0x142a75b10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BuildABot {
extern float DEG_1_BuildABot;
extern float fSmallAngleS_BuildABot;

void init_Movement_Constants_fSmallAngleS_BuildABot()
{
    fSmallAngleS_BuildABot = DEG_1_BuildABot;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BuildABot

// @f4 0x142a75b30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BuildABot {
extern float DEG_1_BuildABot;
extern float fSmallAngleSpeedS_BuildABot;

void init_Movement_Constants_fSmallAngleSpeedS_BuildABot()
{
    fSmallAngleSpeedS_BuildABot = DEG_1_BuildABot;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BuildABot

// @f4 0x142a75b50  game/interface/BuildABot.cpp:546
extern int BSUntypedPointerHandle_21_5_hNull;
extern int BuildABot_hBuildRobot;

void init_BuildABot_hBuildRobot()
{
	BuildABot_hBuildRobot = BSUntypedPointerHandle_21_5_hNull;
}

// @f4 0x142a75b60  game/interface/BuildABot.cpp:128
namespace ns_init_BuildABot_inputHandler {
void atexit_BuildABot_inputHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BuildABot_inputHandler is statically initialised with the BuildABot::InputHandler vtable)
// Registers the exit-time destructor of that BuildABot::InputHandler object.
int RegisterExitDestructor_BuildABot_InputHandler()
{
    return atexit_atonexit(atexit_BuildABot_inputHandler);
}
}   // namespace ns_init_BuildABot_inputHandler

// @f4 0x142a75b70  game/interface/BuildABot.cpp:129
namespace ns_init_BuildABot_spInputLayer {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_spInputLayer;

void init_BuildABot_spInputLayer()
{
    atexit_atonexit(&atexit_BuildABot_spInputLayer);
}
}   // namespace ns_init_BuildABot_spInputLayer

// @f4 0x142a75b80  game/interface/BuildABot.cpp:500
namespace ns_init_BuildABot_spOriginalInstanceData {
void atexit_atonexit(void* object);
extern char atexit_BuildABot_spOriginalInstanceData;

void init_BuildABot_spOriginalInstanceData()
{
    atexit_atonexit(&atexit_BuildABot_spOriginalInstanceData);
}
}   // namespace ns_init_BuildABot_spOriginalInstanceData

// @f4 0x142a75b90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BuildABot {
extern float fBS2HkScaleSC_BuildABot;
extern float vBS2HkScaleSC_BuildABot;
extern float vBS2HkScaleSC_m128_f32_1_BuildABot;
extern float vBS2HkScaleSC_m128_f32_2_BuildABot;

void init_bhkConvert_vBS2HkScaleSC_BuildABot()
{
	vBS2HkScaleSC_BuildABot = fBS2HkScaleSC_BuildABot;
	vBS2HkScaleSC_m128_f32_1_BuildABot = fBS2HkScaleSC_BuildABot;
	vBS2HkScaleSC_m128_f32_2_BuildABot = fBS2HkScaleSC_BuildABot;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BuildABot

// @f4 0x142a75bc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BuildABot {
extern float fHk2BSScaleSC_BuildABot;
extern float vHk2BSScaleSC_BuildABot;
extern float vHk2BSScaleSC_m128_f32_1_BuildABot;
extern float vHk2BSScaleSC_m128_f32_2_BuildABot;

void init_bhkConvert_vHk2BSScaleSC_BuildABot()
{
	vHk2BSScaleSC_BuildABot = fHk2BSScaleSC_BuildABot;
	vHk2BSScaleSC_m128_f32_1_BuildABot = fHk2BSScaleSC_BuildABot;
	vHk2BSScaleSC_m128_f32_2_BuildABot = fHk2BSScaleSC_BuildABot;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BuildABot

// @f4 0x142bc6dd0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc6e70
namespace ns_atexit_BuildABot_AnimLoadFormBuffer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_AnimLoadFormBuffer;
void BGSLoadGameBuffer_dtor(void *object);

void atexit_BuildABot_AnimLoadFormBuffer() { BGSLoadGameBuffer_dtor(&BuildABot_AnimLoadFormBuffer); }
}   // namespace ns_atexit_BuildABot_AnimLoadFormBuffer

// @f4 0x142bc6e80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_AssignedModToIndexMap_at_8;
void BSTScatterTableBase_dtor_uint_uchar(void *object);

void atexit_BuildABot_AssignedModToIndexMap() { BSTScatterTableBase_dtor_uint_uchar(&BuildABot_AssignedModToIndexMap_at_8); }

// @f4 0x142bc6e90
namespace ns_atexit_BuildABot_CodsworthReplacementA {
extern BSTArrayHeapAllocator BuildABot_CodsworthReplacementA;
extern BSTArrayBase BuildABot_CodsworthReplacementA_iSize;

void BSTArray_DestructItems_BGSLocation(BSTArrayHeapAllocator* allocator, uint32_t firstIndex, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Clears the global heap-backed array, then rebuilds its bookkeeping and releases the allocator.
void atexit_BuildABot_CodsworthReplacementA()
{
    if (BuildABot_CodsworthReplacementA.data) {
        BSTArray_DestructItems_BGSLocation(&BuildABot_CodsworthReplacementA, 0, BuildABot_CodsworthReplacementA_iSize.size);
        BuildABot_CodsworthReplacementA.Deallocate();
        BuildABot_CodsworthReplacementA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_CodsworthReplacementA_iSize);
    BSTArrayHeapAllocator_dtor(&BuildABot_CodsworthReplacementA);
}
}   // namespace ns_atexit_BuildABot_CodsworthReplacementA

// @f4 0x142bc6ef0
namespace ns_atexit_BuildABot_CurieReplacementA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_CurieReplacementA;
void BSTArray_DestructItems_BGSLocation(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BuildABot_CurieReplacementA()
{
    if (BuildABot_CurieReplacementA.heap.data) {
        BSTArray_DestructItems_BGSLocation(&BuildABot_CurieReplacementA, 0, BuildABot_CurieReplacementA.base.size);
        BuildABot_CurieReplacementA.heap.Deallocate();
        BuildABot_CurieReplacementA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_CurieReplacementA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_CurieReplacementA.heap);
}
}   // namespace ns_atexit_BuildABot_CurieReplacementA

// @f4 0x142bc6f50
namespace ns_atexit_BuildABot_DirectionalExclusionA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_DirectionalExclusionA;
void BSTArray_DestructItems_BGSLocation(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BuildABot_DirectionalExclusionA()
{
    if (BuildABot_DirectionalExclusionA.heap.data) {
        BSTArray_DestructItems_BGSLocation(&BuildABot_DirectionalExclusionA, 0, BuildABot_DirectionalExclusionA.base.size);
        BuildABot_DirectionalExclusionA.heap.Deallocate();
        BuildABot_DirectionalExclusionA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_DirectionalExclusionA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_DirectionalExclusionA.heap);
}
}   // namespace ns_atexit_BuildABot_DirectionalExclusionA

// @f4 0x142bc6fb0
namespace ns_atexit_BuildABot_EquipWeapFirstKeywords {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_EquipWeapFirstKeywords_at_8;
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BuildABot(void *object);

void atexit_BuildABot_EquipWeapFirstKeywords() { BSTScatterTableBase_dtor_BSTScatterTableTraits_BuildABot(&BuildABot_EquipWeapFirstKeywords_at_8); }
}   // namespace ns_atexit_BuildABot_EquipWeapFirstKeywords

// @f4 0x142bc6fc0
namespace ns_atexit_BuildABot_VATSHighlightUtils_FadedGeometrySet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8;
void BSTScatterTableBase_dtor_NiPointer_BSGeometry(void *object);

void atexit_BuildABot_VATSHighlightUtils_FadedGeometrySet() { BSTScatterTableBase_dtor_NiPointer_BSGeometry(&BuildABot_VATSHighlightUtils_FadedGeometrySet_at_8); }
}   // namespace ns_atexit_BuildABot_VATSHighlightUtils_FadedGeometrySet

// @f4 0x142bc6fd0
namespace ns_atexit_UserEvents_QLShoulder_LShoulderStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLShoulder_LShoulderStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLShoulder_LShoulderStr() { BSFixedString_dtor(&UserEvents_QLShoulder_LShoulderStr); }
}   // namespace ns_atexit_UserEvents_QLShoulder_LShoulderStr

// @f4 0x142bc6fe0
namespace ns_atexit_UserEvents_QLTrigger_LTriggerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLTrigger_LTriggerStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLTrigger_LTriggerStr() { BSFixedString_dtor(&UserEvents_QLTrigger_LTriggerStr); }
}   // namespace ns_atexit_UserEvents_QLTrigger_LTriggerStr

// @f4 0x142bc6ff0
namespace ns_atexit_BuildABot_ModAndIdxRemovedFromCurrentNodeA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_ModAndIdxRemovedFromCurrentNodeA;
void BSTArray_DestructItems_BGSMod(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BuildABot_ModAndIdxRemovedFromCurrentNodeA()
{
    if (BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap.data) {
        BSTArray_DestructItems_BGSMod(&BuildABot_ModAndIdxRemovedFromCurrentNodeA, 0, BuildABot_ModAndIdxRemovedFromCurrentNodeA.base.size);
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap.Deallocate();
        BuildABot_ModAndIdxRemovedFromCurrentNodeA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_ModAndIdxRemovedFromCurrentNodeA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_ModAndIdxRemovedFromCurrentNodeA.heap);
}
}   // namespace ns_atexit_BuildABot_ModAndIdxRemovedFromCurrentNodeA

// @f4 0x142bc7050
namespace ns_atexit_BuildABot_ModExclusionA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BuildABot_ModExclusionA;
void BSTArray_DestructItems_BGSLocation(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BuildABot_ModExclusionA()
{
    if (BuildABot_ModExclusionA.heap.data) {
        BSTArray_DestructItems_BGSLocation(&BuildABot_ModExclusionA, 0, BuildABot_ModExclusionA.base.size);
        BuildABot_ModExclusionA.heap.Deallocate();
        BuildABot_ModExclusionA.base.size = 0;
    }
    BSTArrayBase_dtor(&BuildABot_ModExclusionA.base);
    BSTArrayHeapAllocator_dtor(&BuildABot_ModExclusionA.heap);
}
}   // namespace ns_atexit_BuildABot_ModExclusionA

// @f4 0x142bc70b0
namespace ns_atexit_BuildABot_ModFormToRaceFormMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_ModFormToRaceFormMap_at_8;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *object);

void atexit_BuildABot_ModFormToRaceFormMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&BuildABot_ModFormToRaceFormMap_at_8); }
}   // namespace ns_atexit_BuildABot_ModFormToRaceFormMap

// @f4 0x142bc70c0
namespace ns_atexit_UserEvents_QRTrigger_RTriggerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRTrigger_RTriggerStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRTrigger_RTriggerStr() { BSFixedString_dtor(&UserEvents_QRTrigger_RTriggerStr); }
}   // namespace ns_atexit_UserEvents_QRTrigger_RTriggerStr

// @f4 0x142bc70d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRotateLeft_RotateLeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRotateLeft_RotateLeftStr() { BSFixedString_dtor(&UserEvents_QRotateLeft_RotateLeftStr); }

// @f4 0x142bc70e0
namespace ns_atexit_UserEvents_QRotateRight_RotateRightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRotateRight_RotateRightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRotateRight_RotateRightStr() { BSFixedString_dtor(&UserEvents_QRotateRight_RotateRightStr); }
}   // namespace ns_atexit_UserEvents_QRotateRight_RotateRightStr

// @f4 0x142bc70f0
namespace ns_atexit_BuildABot_SelectionDirectionalExcludedMods {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_SelectionDirectionalExcludedMods_at_8;
void BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(void *object);

void atexit_BuildABot_SelectionDirectionalExcludedMods() { BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&BuildABot_SelectionDirectionalExcludedMods_at_8); }
}   // namespace ns_atexit_BuildABot_SelectionDirectionalExcludedMods

// @f4 0x142bc7100
namespace ns_atexit_BuildABot_SelectionExcludedMods {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BuildABot_SelectionExcludedMods_at_8;
void BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(void *object);

void atexit_BuildABot_SelectionExcludedMods() { BSTScatterTableBase_dtor_BGSMod_Attachment_Mod_BSTSetKeyValuePolicy(&BuildABot_SelectionExcludedMods_at_8); }
}   // namespace ns_atexit_BuildABot_SelectionExcludedMods

// @f4 0x142bc7110
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fBuildABotMouseRotationScalar:Interface".
extern SettingT<INISettingCollection> BuildABot_fBuildABotMouseRotationScalar;

// Exit-time destructor of the INI setting "fBuildABotMouseRotationScalar:Interface".  src: STRING "fBuildABotMouseRotationScalar:Interface" (the setting's key)
void DestroyINISetting_fBuildABotMouseRotationScalar_Interface()
{
    BuildABot_fBuildABotMouseRotationScalar.~SettingT();
}

// @f4 0x142bc7150
namespace ns_atexit_BuildABot_inputHandler {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSInputEventUser_vftable[];
extern unsigned char BuildABot_InputHandler_vftable_BSInputEventReceiver[];
extern void* BuildABot_inputHandler;
extern void* BuildABot_inputHandler_at_10;

void* atexit_BuildABot_inputHandler()
{
    BuildABot_inputHandler = BuildABot_InputHandler_vftable_BSInputEventReceiver;
    BuildABot_inputHandler_at_10 = BSInputEventUser_vftable;
    return BSInputEventUser_vftable;
}
}   // namespace ns_atexit_BuildABot_inputHandler

// @f4 0x142bc7170
namespace ns_atexit_BuildABot_spInputLayer {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BuildABot_spInputLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void atexit_BuildABot_spInputLayer()
{
    void* value = BuildABot_spInputLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
}
}   // namespace ns_atexit_BuildABot_spInputLayer

// @f4 0x142bc71d0
namespace ns_atexit_BuildABot_spOriginalInstanceData {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    volatile long refs;
};
extern TBO_InstanceData* BuildABot_spOriginalInstanceData;

void atexit_BuildABot_spOriginalInstanceData()
{
    TBO_InstanceData* object = BuildABot_spOriginalInstanceData;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace ns_atexit_BuildABot_spOriginalInstanceData
