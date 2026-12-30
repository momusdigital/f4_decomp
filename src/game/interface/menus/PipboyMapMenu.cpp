// Functions of game/interface/menus/PipboyMapMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/EntryManager.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "TESForm.h"
#include "shared/FixedString.h"
#include "shared/PipboyValue.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTArray_inst.h"
#include "BSScaleformExternalTexture.h"
#include "types/LocalMapRenderer.h"
#include "enums/BSContainer.h"
#include "types/MapMarker.h"

// @f4 0x140b85990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMapMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMapMenu_lambda_3917b636_operator_call

// @f4 0x140b859e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMapMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyMapMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyMapMenu_lambda_4b841932_operator_call

// @f4 0x140b85a30  game/interface/menus/PipboyMapMenu.cpp:93
namespace ns_LocalMapCameraUpdate_RegisterSink {
struct Object;
struct Owner;
Owner* LocalMapCameraUpdate_QEventSource(Object* object);
void BSTEventSource_LocalMapCameraUpdate_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapCameraUpdate_RegisterSink(Object* apSink)
{
    BSTEventSource_LocalMapCameraUpdate_Event_RegisterSink(LocalMapCameraUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapCameraUpdate_RegisterSink

// @f4 0x140b85a60  game/interface/menus/PipboyMapMenu.cpp:98
namespace ns_LocalMapCameraUpdate_UnregisterSink {
struct Object;
struct Owner;
Owner* LocalMapCameraUpdate_QEventSource(Object* object);
void BSTEventSource_LocalMapCameraUpdate_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapCameraUpdate_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocalMapCameraUpdate_Event_UnregisterSink(LocalMapCameraUpdate_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapCameraUpdate_UnregisterSink

// @f4 0x140b85a90  game/interface/menus/PipboyMapMenu.cpp:102
namespace ns_LocalMapCameraUpdate_Notify {
// An empty tag object.
struct Event {
};
// Get the target.
void* LocalMapCameraUpdate_QEventSource();
void BSTEventSource_LocalMapCameraUpdate_Event_Notify(void* target, const Event& tag);

void LocalMapCameraUpdate_Notify()
{
    BSTEventSource_LocalMapCameraUpdate_Event_Notify(LocalMapCameraUpdate_QEventSource(), Event());
}
}   // namespace ns_LocalMapCameraUpdate_Notify

// @f4 0x140b85ac0  game/interface/menus/PipboyMapMenu.cpp:117
namespace ns_LocalMapRendered_RegisterSink {
struct Object;
struct Owner;
Owner* LocalMapRendered_QEventSource(Object* object);
void BSTEventSource_LocalMapRendered_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapRendered_RegisterSink(Object* apSink)
{
    BSTEventSource_LocalMapRendered_Event_RegisterSink(LocalMapRendered_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapRendered_RegisterSink

// @f4 0x140b85af0  game/interface/menus/PipboyMapMenu.cpp:122
namespace ns_LocalMapRendered_UnregisterSink {
struct Object;
struct Owner;
Owner* LocalMapRendered_QEventSource(Object* object);
void BSTEventSource_LocalMapRendered_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapRendered_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocalMapRendered_Event_UnregisterSink(LocalMapRendered_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapRendered_UnregisterSink

// @f4 0x140b85b20  game/interface/menus/PipboyMapMenu.cpp:126
namespace ns_LocalMapRendered_Notify {
// An empty tag object.
struct Event {
};
// Get the target.
void* LocalMapRendered_QEventSource();
void BSTEventSource_LocalMapRendered_Event_Notify(void* target, const Event& tag);

void LocalMapRendered_Notify()
{
    BSTEventSource_LocalMapRendered_Event_Notify(LocalMapRendered_QEventSource(), Event());
}
}   // namespace ns_LocalMapRendered_Notify

// @f4 0x140b85b50  game/interface/menus/PipboyMapMenu.cpp:141
namespace ns_LocalMapPostRendered_RegisterSink {
struct Object;
struct Owner;
Owner* LocalMapPostRendered_QEventSource(Object* object);
void BSTEventSource_LocalMapPostRendered_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapPostRendered_RegisterSink(Object* apSink)
{
    BSTEventSource_LocalMapPostRendered_Event_RegisterSink(LocalMapPostRendered_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapPostRendered_RegisterSink

// @f4 0x140b85b80  game/interface/menus/PipboyMapMenu.cpp:146
namespace ns_LocalMapPostRendered_UnregisterSink {
struct Object;
struct Owner;
Owner* LocalMapPostRendered_QEventSource(Object* object);
void BSTEventSource_LocalMapPostRendered_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocalMapPostRendered_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocalMapPostRendered_Event_UnregisterSink(LocalMapPostRendered_QEventSource(apSink), apSink);
}
}   // namespace ns_LocalMapPostRendered_UnregisterSink

// @f4 0x140b85bb0  game/interface/menus/PipboyMapMenu.cpp:150
namespace ns_LocalMapPostRendered_Notify {

struct Event {
    NiPoint3 TopLeft;
    NiPoint3 TopRight;
    NiPoint3 BottomLeft;
};

void* LocalMapPostRendered_QEventSource();
void BSTEventSource_LocalMapPostRendered_Event_Notify(void* source, Event* data);

void LocalMapPostRendered_Notify(NiPoint3& arTopLeft, NiPoint3& arTopRight, NiPoint3& arBottomLeft)
{
    Event data;
    data.TopLeft.x = arTopLeft.x;
    data.TopLeft.y = arTopLeft.y;
    data.TopLeft.z = arTopLeft.z;
    data.TopRight.x = arTopRight.x;
    data.TopRight.y = arTopRight.y;
    data.TopRight.z = arTopRight.z;
    data.BottomLeft.x = arBottomLeft.x;
    data.BottomLeft.y = arBottomLeft.y;
    data.BottomLeft.z = arBottomLeft.z;
    BSTEventSource_LocalMapPostRendered_Event_Notify(LocalMapPostRendered_QEventSource(), &data);
}
}   // namespace ns_LocalMapPostRendered_Notify

// @f4 0x140b85c30  game/interface/menus/PipboyMapMenu.cpp:361
namespace ns_PipboyMapMenu_ctor {
extern uint8_t PipboyMapMenu_vftable[];
void PipboySubMenu_ctor();
void BSScaleformExternalTexture_ctor(uint64_t);
void nsPipboy_LocalMap_CreateRenderer();

uint64_t * PipboyMapMenu_ctor(uint64_t *self)

{
  PipboySubMenu_ctor();
  *self = (uint64_t)PipboyMapMenu_vftable;
  BSScaleformExternalTexture_ctor((uint64_t)(self + 3));
  self[6] = 0;
  *(uint32_t *)(self + 7) = 0;
  self[10] = 0;
  *(uint32_t *)(self + 0xb) = 0xffffffff;
  *(uint16_t *)((int64_t)self + 0x5c) = 0;
  nsPipboy_LocalMap_CreateRenderer();
  return self;
}
}   // namespace ns_PipboyMapMenu_ctor

// @f4 0x140b85c80  game/interface/menus/PipboyMapMenu.cpp:368
namespace ns_PipboyMapMenu_dtor {
// The event-sink handle embedded in the menu.  src: reasoned name
class NiTexture;

// Pipboy map menu layout; the name comes from its RTTI vtable.  src: RTTI
struct PipboyMapMenu
{
    void* m_pVtable;              // +0x00
    uint8_t m_auGap08[0x10];
    BSScaleformExternalTexture m_sink;       // +0x18
    void* m_pOverflowList;        // +0x30
    uint32_t m_uiFlags;           // +0x38
    uint8_t m_auGap3c[0x04];
    void* m_pOverflowExtra;       // +0x40
};

extern "C" void nsPipboy_LocalMap_DestroyRenderer(void* self);
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern "C" void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* value, void** ppSlot, void* extra);
extern "C" void BSScaleformExternalTexture_ReleaseTexture(void* obj);
extern "C" void BSScaleformExternalTexture_dtor(void* obj);
extern "C" void MemoryManager_Deallocate(void* heap, void* p, bool aFlag);

extern "C" unsigned char PipboyMapMenu_vftable[];  // ??_7PipboyMapMenu@@6B@
extern "C" unsigned char BSTEventSink_PipboyValueChangedEvent_vftable[];  // ??_7?$BSTEventSink@UPipboyValueChangedEvent@@@@6B@
extern "C" void* nsPipboy_LocalMap_LocalMapTexture;            // the menu currently owned by the map
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];

// Tears the menu down: detaches its sink, releases the owned menu instance,
// frees the overflow list when the flag says so and finally restores the
// event-sink vtable.  src: RTTI + reasoned name
void PipboyMapMenu_Destroy(PipboyMapMenu* self)
{
    *(void**)self = PipboyMapMenu_vftable;

    nsPipboy_LocalMap_DestroyRenderer(self);
    BSScaleformExternalTexture_ReleaseTexture(&self->m_sink);

    if (nsPipboy_LocalMap_LocalMapTexture)
    {
        BSScaleformExternalTexture_ReleaseTexture(nsPipboy_LocalMap_LocalMapTexture);
        void* pDetached = nsPipboy_LocalMap_LocalMapTexture;
        if (pDetached)
        {
            BSScaleformExternalTexture_dtor(pDetached);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pDetached, false);
        }
        nsPipboy_LocalMap_LocalMapTexture = 0;
    }

    bool bFreeOverflow = (self->m_uiFlags >> 6) & 1;
    if (bFreeOverflow)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(self->m_pOverflowList, &self->m_pOverflowList, self->m_pOverflowExtra);
        self->m_pOverflowList = 0;
    }

    self->m_uiFlags = 0;
    BSScaleformExternalTexture_dtor(&self->m_sink);
    *(void**)self = BSTEventSink_PipboyValueChangedEvent_vftable;
}
}   // namespace ns_PipboyMapMenu_dtor

// @f4 0x140b85e00  game/interface/menus/PipboyMapMenu.cpp:392
namespace ns_PipboyMapMenu_ClearMapPageObj {
// Releases the held object.  src: reasoned name
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* aObject, void* aSub, void* aExtra);

// The flag word.  src: reasoned name
struct Flags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;  // bit 6
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The flag word, also addressable as a whole.  src: reasoned name
union SubFlags
{
    unsigned int m_uValue;
    struct
    {
        unsigned int b0 : 1;
        unsigned int b1 : 1;
        unsigned int b2 : 1;
        unsigned int b3 : 1;
        unsigned int b4 : 1;
        unsigned int b5 : 1;
        unsigned int b6 : 1;  // bit 6
        unsigned int b7 : 1;
        unsigned int b8 : 1;
        unsigned int b9 : 1;
        unsigned int b10 : 1;
        unsigned int b11 : 1;
        unsigned int b12 : 1;
        unsigned int b13 : 1;
        unsigned int b14 : 1;
        unsigned int b15 : 1;
        unsigned int b16 : 1;
        unsigned int b17 : 1;
        unsigned int b18 : 1;
        unsigned int b19 : 1;
        unsigned int b20 : 1;
        unsigned int b21 : 1;
        unsigned int b22 : 1;
        unsigned int b23 : 1;
        unsigned int b24 : 1;
        unsigned int b25 : 1;
        unsigned int b26 : 1;
        unsigned int b27 : 1;
        unsigned int b28 : 1;
        unsigned int b29 : 1;
        unsigned int b30 : 1;
        unsigned int b31 : 1;
    };
};

// The sub-record.  src: reasoned name
struct Value
{
    void* m_p0;           // 0x00
    SubFlags m_flags;     // 0x08
    char pad00c[0x04];
    void* m_p10;          // 0x10
};

// The object being reset.  src: reasoned name
struct PipboyMapMenu
{
    char pad000[0x30];
    Value MapPageObj;            // 0x30
    void ClearMapPageObj();
};

// Releases the sub-record's object and marks the sub-record ready.
// src: reasoned name
void PipboyMapMenu::ClearMapPageObj()
{
    Value* sub = &MapPageObj;
    bool release = sub->m_flags.b6;
    if (release)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m_p0, sub, sub->m_p10);
        sub->m_p0 = NULL;
    }

    sub->m_flags.m_uValue = 1;
}
}   // namespace ns_PipboyMapMenu_ClearMapPageObj

// @f4 0x140b85e40  game/interface/menus/PipboyMapMenu.cpp:1003
namespace ns_PipboyMapMenu_CheckFastTravel {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern unsigned __int64 pPlayer_2;
extern const char str_empty[];

// src: PDB 1.10.155
struct TravelMarkerFunctor
{
	TravelMarkerFunctor(const unsigned int *puiId, bool *pbMarker)
		: puiMarkerId(puiId), pbIsTravelMarker(pbMarker) {}

	const unsigned int *puiMarkerId;
	bool *pbIsTravelMarker;
};

extern "C" void BSTScatterTableBase_ForEachImpl_MapMarkerData(void *pMarkers, const TravelMarkerFunctor &rFunctor);
extern "C" bool PlayerCharacter_CanFastTravel(void *pPlayer, unsigned int auiMarkerId, void *pMessage);
extern "C" void SendHUDMessage_ShowHUDMessage(const char *pMessage, const void *pUnused, bool bShow, bool bInstant);
extern "C" void MemoryManager_UpdateInitState(void *pCbuffer, unsigned int *puiInitFence);
extern "C" void MemoryManager_Deallocate(void *pCbuffer, void *pBlock, bool bAligned);

// src: PDB 1.10.155
struct BSStringT
{
	BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

	~BSStringT() { Release(); }

	// Hands the buffer back to the game's memory manager.
	void Release()
	{
		char *pText = pString;
		if (pText)
		{
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pText, false);
		}
	}

	char *pString;
	unsigned __int16 sLen;
	unsigned __int16 sMaxLen;
};

// src: PDB 1.10.155
struct PipboyMapDataLayout
{
	char pad_0000[8];
	char TravelLocationsMarkers[0x40];
};

// src: PDB 1.10.155
struct PipboyDataManagerLayout
{
	char pad_0000[0x8E0];
	PipboyMapDataLayout MapData;
};

// src: PDB 1.10.155
class PipboyMapMenu
{
public:
	bool CheckFastTravel(unsigned int auiMarkerId);
};

// src: PC_PDB_2019 0x140b85e40
bool PipboyMapMenu::CheckFastTravel(unsigned int auiMarkerId)
{
	bool isTravelMarker = false;
	BSTScatterTableBase_ForEachImpl_MapMarkerData(((PipboyDataManagerLayout *)BSTSingletonSDMBase_pinstanceS_PipboyDataManager)->MapData.TravelLocationsMarkers,
		TravelMarkerFunctor(&auiMarkerId, &isTravelMarker));

	if (isTravelMarker)
	{
		BSStringT fastTravelFailureMessage;
		bool canFastTravel = PlayerCharacter_CanFastTravel((void *)pPlayer_2, auiMarkerId, &fastTravelFailureMessage);
		if (!canFastTravel)
			SendHUDMessage_ShowHUDMessage(fastTravelFailureMessage.pString ? fastTravelFailureMessage.pString : str_empty, nullptr, true, true);
		else
			return canFastTravel;
		return canFastTravel;
	}

	return false;
}
}   // namespace ns_PipboyMapMenu_CheckFastTravel

// @f4 0x140b85f30  game/interface/menus/PipboyMapMenu.cpp:1037
namespace ns_PipboyMapMenu_CheckPlayerMarker {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct PlayerMarkerOwner
{
    uint8_t* padding[0x178];
    uint32_t padBC0;
    uint32_t playerMarkerHandle;
};

extern PlayerMarkerOwner* pPlayer_2;

namespace Scaleform
{
namespace GFx
{

class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    union ValueUnion
    {
        bool BValue;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    uint32_t pad0C;
    ValueUnion mValue;

    Value()
        : pObjectInterface(0), Type(0)
    {
    }

    void SetBoolean(bool val)
    {
        Type = 2;
        mValue.BValue = val;
    }

    void Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, (Type & 0x8F) == 0x0A);
    }

    void ReleaseManaged()
    {
        if ((static_cast<uint8_t>(Type >> 6) & 1) != 0)
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }
};

}
}

struct AllocContextGuard
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

class PipboySubMenu
{
public:
    void* vftable;
    uint64_t subMenuField08;
    uint64_t subMenuField10;
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t worldMapTexture00;
    uint64_t worldMapTexture08;
    uint64_t worldMapTexture10;
    Scaleform::GFx::Value MapPageObj;

    void CheckPlayerMarker();
};

// src: PC_PDB_2019 0x140b85f30
void PipboyMapMenu::CheckPlayerMarker()
{
    AllocContextGuard guard;
    guard.Enter(0x44);

    Scaleform::GFx::Value hasPlayerMarker;
    hasPlayerMarker.SetBoolean(pPlayer_2->playerMarkerHandle != BSUntypedPointerHandle_21_5_hNull);
    MapPageObj.Invoke("HasSetPlayerMarker", 0, &hasPlayerMarker, 1);

    hasPlayerMarker.ReleaseManaged();
    guard.Leave();
}
}   // namespace ns_PipboyMapMenu_CheckPlayerMarker

// @f4 0x140b86620  game/interface/menus/PipboyMapMenu.cpp:452
namespace ns_PipboyMapMenu_UpdateMarkers {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Value {
    void* data;
    void* unk08;
    void* range;
};

struct PipboyMapMenu {
    void PipboyMapMenu_UpdateMarkers(Value* source, int32_t mode);
};

void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* data, void* range, uint32_t a, int32_t b);
void PipboyMapMenu_UpdateDoorMarkers(PipboyMapMenu* self, Value* source, void* inner);
void PipboyMapMenu_UpdateTravelLocationMarkers(PipboyMapMenu* self, Value* source, void* inner);
void PipboyMapMenu_UpdateQuestMarkers(PipboyMapMenu* self, Value* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdatePlayerMarker(PipboyMapMenu* self, Value* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdateCustomMarker(PipboyMapMenu* self, Value* source, void* inner, int32_t mode);
void PipboyMapMenu_UpdatePowerArmorMarker(PipboyMapMenu* self, Value* source, void* inner, int32_t mode);

void PipboyMapMenu::PipboyMapMenu_UpdateMarkers(Value* arMarkerArray, int32_t aeScope)
{
    ContextSave context(0x44);
    Scaleform_GFx_Value_ObjectInterface_RemoveElements(arMarkerArray->data, arMarkerArray->range, 0, -1);
    void* inner = ((void**)arMarkerArray->data)[1];
    switch (aeScope) {
    case MapMarker::MS_WORLD:
        PipboyMapMenu_UpdateTravelLocationMarkers(this, arMarkerArray, inner);
        break;
    case MapMarker::MS_LOCAL:
        PipboyMapMenu_UpdateDoorMarkers(this, arMarkerArray, inner);
        break;
    }
    PipboyMapMenu_UpdateQuestMarkers(this, arMarkerArray, inner, aeScope);
    PipboyMapMenu_UpdatePlayerMarker(this, arMarkerArray, inner, aeScope);
    PipboyMapMenu_UpdateCustomMarker(this, arMarkerArray, inner, aeScope);
    PipboyMapMenu_UpdatePowerArmorMarker(this, arMarkerArray, inner, aeScope);
    context.Restore();
}
}   // namespace ns_PipboyMapMenu_UpdateMarkers

// @f4 0x140b86ee0  game/interface/menus/PipboyMapMenu.cpp:659
namespace ns_PipboyMapMenu_UpdateDoorMarkers {
class PipboyMapMenu;
struct Entry {
    uint8_t x;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry** begin() const { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() const { return empty() ? 0 : static_cast<Entry**>(data) + size; }
};

struct GlobalMgr {
    uint8_t pad[0x940];
    EntryArray entries;
};

extern GlobalMgr* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

struct Result {
    void* target;
    uint32_t flags;
    uint8_t padc[0x4];
    void* extra;
    uint8_t pad18[0x10];
};

struct Ctx {
    void** pArg3;
    Result* pRes;
    void* arg2;
};

int PipboyMapMenu_lambda_8c8900bb_operator_call(Ctx* ctx, Entry* entry);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* target, Result* res, void* extra);

void PipboyMapMenu_UpdateDoorMarkers(PipboyMapMenu* self, void* arMarkerArray, void* apMovie)
{
    Result sfDoorMarker;
    Ctx ctx;
    sfDoorMarker.target = 0;
    sfDoorMarker.flags = 0;

    ctx.pArg3 = &apMovie;
    ctx.pRes = &sfDoorMarker;
    ctx.arg2 = arMarkerArray;

    for (Entry* entry : BSTSingletonSDMBase_pinstanceS_PipboyDataManager->entries) {
        if (PipboyMapMenu_lambda_8c8900bb_operator_call(&ctx, entry) != 1)
            break;
    }

    if ((uint8_t)(sfDoorMarker.flags >> 6) & 1) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sfDoorMarker.target, &sfDoorMarker, sfDoorMarker.extra);
    }
}
}   // namespace ns_PipboyMapMenu_UpdateDoorMarkers

// @f4 0x140b86fa0  game/interface/menus/PipboyMapMenu.cpp:688
namespace ns_PipboyMapMenu_UpdateQuestMarkers {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* apVal, void* apData) throw();
    };

    enum ValueType { VT_Undefined = 0 };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (((uint8_t)(Type >> 6)) & 1)
            pObjectInterface->ObjectRelease(this, mValue);
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    unsigned int pad0;
    void* mValue;
    uint64_t DataAux;
};

class Movie;

}
}

struct MapMarker {
    enum MARKER_SCOPE { SCOPE_WORLD = 0, SCOPE_LOCAL = 1 };
};

struct MarkerEntry {
    void* key;
    void* value;
    void* next;
};

struct MarkerMap {
    MarkerEntry* entries;
    uint32_t count;
};

__forceinline bool IsEmptySlot(const MarkerEntry* cur, const MarkerEntry* end) throw() { return cur < end && cur->next == 0; }

struct MarkerData {
    char pad0[0x97c];
    uint32_t localCount;
    char pad1[0x998 - 0x980];
    MarkerEntry* localEntries;
    char pad2[0x9ac - 0x9a0];
    uint32_t worldCount;
    char pad3[0x9c8 - 0x9b0];
    MarkerEntry* worldEntries;
};

extern MarkerData* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

struct QuestMarkerLambda {
    Scaleform::GFx::Movie** ppMovie;
    Scaleform::GFx::Value* pQuestMarker;
    Scaleform::GFx::Value* pArray;
};

int PipboyMapMenu_lambda_de7ec03b_operator_call(QuestMarkerLambda* self, MapMarker::MARKER_SCOPE* apScope, void* apValue) throw();

class PipboyMapMenu {
public:
    void UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw();
};

// src: PC_PDB_2019 0x140b86fa0
void PipboyMapMenu::UpdateQuestMarkers(Scaleform::GFx::Value& arMarkerArray, Scaleform::GFx::Movie* apMovie, MapMarker::MARKER_SCOPE aeScope) throw()
{
    MapMarker::MARKER_SCOPE scopeUnused;
    Scaleform::GFx::Value sfQuestMarker;
    QuestMarkerLambda fn = { &apMovie, &sfQuestMarker, &arMarkerArray };
    MarkerData* data = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    switch (aeScope) {
    case MapMarker::SCOPE_LOCAL: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->localEntries) {
            it = data->localEntries;
            limit = data->localEntries + data->localCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->localEntries)
            end = data->localEntries + data->localCount;
        int result = 1;
        while (it != end && result == 1) {
            result = PipboyMapMenu_lambda_de7ec03b_operator_call(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    case MapMarker::SCOPE_WORLD: {
        MarkerEntry* it = 0;
        MarkerEntry* limit = 0;
        if (data->worldEntries) {
            it = data->worldEntries;
            limit = data->worldEntries + data->worldCount;
            while (IsEmptySlot(it, limit))
                ++it;
        }
        MarkerEntry* end = 0;
        if (data->worldEntries)
            end = data->worldEntries + data->worldCount;
        int result = 1;
        while (it != end && result == 1) {
            result = PipboyMapMenu_lambda_de7ec03b_operator_call(&fn, &scopeUnused, it->value);
            do {
                ++it;
            } while (it < limit && !it->next);
        }
        break;
    }
    }
}
}   // namespace ns_PipboyMapMenu_UpdateQuestMarkers

// @f4 0x140b87b20  game/interface/menus/PipboyMapMenu.cpp:859
namespace ns_PipboyMapMenu_CheckForMapTexturesLoaded {
// src: PC_PDB_2019 0x140b87b20
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class NiTexture;

class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const throw();
    char data[0x18];
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    enum { VT_DisplayObject = 0x0a, VTC_TypeMask = 0x8f };
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(pData, presult, name, 0, 0, IsDisplayObject());
    }
    ObjectInterface* pObjectInterface; // +0x00
    unsigned int Type;                 // +0x08
    void* pData;                       // +0x10
    void* pad18;
};
} }

extern BSScaleformExternalTexture* nsPipboy_LocalMap_LocalMapTexture;

class PipboySubMenu
{
public:
    char pad[0x18];
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void CheckForMapTexturesLoaded();
    BSScaleformExternalTexture WorldMapTexture; // +0x18
    Scaleform::GFx::Value MapPageObj;           // +0x30
    unsigned int CenteredQuestMarkerID;         // +0x50
    unsigned int CenteredMapMarkerID;           // +0x54
    unsigned int uiQueuedFastTravelId;          // +0x58
    bool bMapTexturesSentToMenu;                // +0x5c
    bool bRequestedDelayedLocalMapRender;       // +0x5d
};

void PipboyMapMenu::CheckForMapTexturesLoaded()
{
    MemoryContextScope kContext(0x44);
    if (!bMapTexturesSentToMenu && WorldMapTexture.QGamebryoTexture() && nsPipboy_LocalMap_LocalMapTexture && nsPipboy_LocalMap_LocalMapTexture->QGamebryoTexture()
        && MapPageObj.IsDisplayObject())
    {
        MapPageObj.Invoke("onMapTexturesLoaded");
        bMapTexturesSentToMenu = true;
    }
}
}   // namespace ns_PipboyMapMenu_CheckForMapTexturesLoaded

// @f4 0x140b88100  game/interface/menus/PipboyMapMenu.cpp:972
namespace ns_PipboyMapMenu_ClearPlayerMarker {
extern void* pPlayer_2;
void PlayerCharacter_RemovePlayerMapMarker(void*);

void PipboyMapMenu_ClearPlayerMarker()
{
    PlayerCharacter_RemovePlayerMapMarker(pPlayer_2);
}
}   // namespace ns_PipboyMapMenu_ClearPlayerMarker

// @f4 0x140b884e0  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PipboyMapMenu_lambda_e8367ac4_operator_call: notify the optional object, then report success.
int PipboyMapMenu_lambda_e8367ac4_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140b88510  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyMapMenu_lambda_e8367ac4_helper_func_cdecl(char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(apAlias);
        (*reinterpret_cast<void (***)(char*)>(apAlias))[6](apAlias);
    }
    return 1;
}

// @f4 0x140b88540  game/interface/menus/PipboyMapMenu.cpp:87
namespace ns_LocalMapCameraUpdate_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S20_PipboyMapMenu;
extern LocalBSTEventSource evtSource_PipboyMapMenu;
void atexit_LocalMapCameraUpdate_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S20_PipboyMapMenu & 1)) {
        S20_PipboyMapMenu |= 1;
        evtSource_PipboyMapMenu.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_LocalMapCameraUpdate_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_PipboyMapMenu;
}
}   // namespace ns_LocalMapCameraUpdate_QEventSource

// @f4 0x140b885e0  game/interface/menus/PipboyMapMenu.cpp:111
namespace ns_LocalMapRendered_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S21_PipboyMapMenu;
extern LocalBSTEventSource evtSource_PipboyMapMenu_2;
void atexit_LocalMapRendered_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S21_PipboyMapMenu & 1)) {
        S21_PipboyMapMenu |= 1;
        evtSource_PipboyMapMenu_2.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_LocalMapRendered_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_PipboyMapMenu_2;
}
}   // namespace ns_LocalMapRendered_QEventSource

// @f4 0x140b88680  game/interface/menus/PipboyMapMenu.cpp:135
namespace ns_LocalMapPostRendered_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S22_PipboyMapMenu;
extern LocalBSTEventSource evtSource_PipboyMapMenu_3;
void atexit_LocalMapPostRendered_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S22_PipboyMapMenu & 1)) {
        S22_PipboyMapMenu |= 1;
        evtSource_PipboyMapMenu_3.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_LocalMapPostRendered_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_PipboyMapMenu_3;
}
}   // namespace ns_LocalMapPostRendered_QEventSource

// @f4 0x140b88aa0  game/interface/menus/PipboyMapMenu.cpp:196
namespace ns_nsPipboy_LocalMap_GetLoadedAreaExtents_bool {

class TESWorldSpace : public TESForm {
public:
    void AdjustMapMarkerCoord(NiPoint3& position, bool toWorld);
    bool HasOwnMapData() const { return (worldFlags & 0x40) != 0; }

private:
    unsigned char worldData[0x68];
    unsigned char worldFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetInterior() const;
    TESWorldSpace* GetWorldspace();
    const NiPoint3& GetPosition() const { return position; }

private:
    unsigned char referenceData[0xb0];
    NiPoint3 position;
};

class PlayerCharacter : public TESObjectREFR {};
extern PlayerCharacter* pPlayer_2;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalMapLoadedAreaRadius_Interior;
extern SettingT<INISettingCollection> fLocalCompanionMapRatio;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius;
extern SettingT<INISettingCollection> fLocalCompanionMapLoadedAreaRadius_Interior;

namespace nsPipboy_LocalMap {
// src: PC_PDB_2019 0x140b88aa0
void GetLoadedAreaExtents(NiPoint3& arMinExtent, NiPoint3& arMaxExtent, bool abIsCompanion)
{
    NiPoint3 playerLoc = pPlayer_2->GetPosition();
    float radius;
    if (pPlayer_2->GetInterior()) {
        radius = abIsCompanion ? fLocalCompanionMapRatio.uValue.f * fLocalCompanionMapLoadedAreaRadius_Interior.uValue.f
                              : fLocalMapLoadedAreaRadius_Interior.uValue.f;
    } else {
        radius = abIsCompanion ? fLocalCompanionMapLoadedAreaRadius.uValue.f * fLocalCompanionMapRatio.uValue.f
                              : fLocalMapLoadedAreaRadius.uValue.f;
    }
    if (pPlayer_2->GetWorldspace() && !pPlayer_2->GetWorldspace()->HasOwnMapData())
        pPlayer_2->GetWorldspace()->AdjustMapMarkerCoord(playerLoc, false);

    arMinExtent.x = playerLoc.x - radius;
    arMinExtent.y = playerLoc.y - radius;
    arMinExtent.z = playerLoc.z - radius;
    arMaxExtent.x = playerLoc.x + radius;
    arMaxExtent.y = playerLoc.y + radius;
    arMaxExtent.z = playerLoc.z + radius;
}
}
}   // namespace ns_nsPipboy_LocalMap_GetLoadedAreaExtents_bool

// @f4 0x140b88bf0  game/interface/menus/PipboyMapMenu.cpp:219
namespace ns_nsPipboy_LocalMap_GetLoadedAreaExtents_PipboyMapMenu {
void nsPipboy_LocalMap_GetLoadedAreaExtents_bool(void*, void*, int);

void nsPipboy_LocalMap_GetLoadedAreaExtents_PipboyMapMenu(void* arMinExtent, void* arMaxExtent)
{
    nsPipboy_LocalMap_GetLoadedAreaExtents_bool(arMinExtent, arMaxExtent, 0);
}
}   // namespace ns_nsPipboy_LocalMap_GetLoadedAreaExtents_PipboyMapMenu

// @f4 0x140b88c00  game/interface/menus/PipboyMapMenu.cpp:224
namespace ns_nsPipboy_LocalMap_InitRenderer {
struct Object2;
struct Object3;
struct Object4;


struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct Object3
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object4
{
    uint8_t pad0[0x88];
    unsigned char m88;
    uint8_t pad89[0x2f];
    void* mb8;
};

extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern void* pPlayer_2;
    extern float fLocalCompanionMapRatio_uValue_str;
    extern float fLocalCompanionMapMinFrustumWidth_Interior_G_uValue_str;
    extern float fLocalMapMinFrustumWidth_Interior_G_uValue_str;
    extern float fLocalCompanionMapMinFrustumWidth_G_uValue_str;
    extern float fLocalMapMinFrustumWidth_G_uValue_str;
}

extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, int, int, int);
extern "C" void* LocalMapRenderer_ctor(void*, bool);
extern "C" bool TESObjectREFR_GetInterior(void*);
extern "C" void* TESObjectREFR_GetWorldSpace(void*);
extern "C" void TESWorldSpace_AdjustMapMarkerCoord(void*, void*, bool);
extern "C" void LocalMapCamera_SetInitialPosition(void*, Object2*);
extern "C" void LocalMapCamera_SetMinFrustum(void*, float, float);
extern "C" void nsPipboy_LocalMap_GetLoadedAreaExtents_bool(Object2*, Object2*, int);
extern "C" void LocalMapCamera_SetExtents(void*, Object2*, Object2*);
extern "C" float TESObjectCELL_GetNorthRotation(void*);
extern "C" void LocalMapCamera_SetZRotation(void*, float);

LocalMapRenderer* nsPipboy_LocalMap_InitRenderer(bool abIsCompanion)
{
    LocalMapRenderer* renderer;
    Object2 playerLoc;
    Object2 minExtent;
    Object2 maxExtent;
    float minFrustum;

    if (2 != MemoryManager_Instance_uiinitFence)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x2b0, 0, 0);
    if (mem != 0)
    {
        renderer = (LocalMapRenderer*)LocalMapRenderer_ctor(mem, abIsCompanion);
    }
    else
    {
        renderer = 0;
    }
    if (TESObjectREFR_GetInterior(pPlayer_2))
    {
        if (abIsCompanion)
        {
            minFrustum = fLocalCompanionMapMinFrustumWidth_Interior_G_uValue_str * fLocalCompanionMapRatio_uValue_str;
        }
        else
        {
            minFrustum = fLocalMapMinFrustumWidth_Interior_G_uValue_str;
        }
    }
    else
    {
        if (abIsCompanion)
        {
            minFrustum = fLocalCompanionMapMinFrustumWidth_G_uValue_str * fLocalCompanionMapRatio_uValue_str;
        }
        else
        {
            minFrustum = fLocalMapMinFrustumWidth_G_uValue_str;
        }
    }
    Object3* player = (Object3*)pPlayer_2;
    playerLoc.m0 = player->md0;
    playerLoc.m4 = player->md4;
    playerLoc.m8 = player->md8;
    void* worldspace = TESObjectREFR_GetWorldSpace(pPlayer_2);
    if (worldspace != 0)
    {
        if ((((Object4*)TESObjectREFR_GetWorldSpace(pPlayer_2))->m88 & 0x40) == 0)
        {
            TESWorldSpace_AdjustMapMarkerCoord(TESObjectREFR_GetWorldSpace(pPlayer_2), &playerLoc, false);
        }
    }
    auto t1 = (uint8_t*)renderer;
    LocalMapCamera_SetInitialPosition(t1 + 0x1a0, &playerLoc);
    LocalMapCamera_SetMinFrustum((uint8_t*)renderer + 0x1a0, minFrustum, minFrustum * 0.5625f);
    nsPipboy_LocalMap_GetLoadedAreaExtents_bool(&minExtent, &maxExtent, abIsCompanion);
    LocalMapCamera_SetExtents((uint8_t*)renderer + 0x1a0, &maxExtent, &minExtent);
    Object4* __restrict playerObj = (Object4*)pPlayer_2;
    if (playerObj->mb8 != 0)
    {
        float rot = TESObjectCELL_GetNorthRotation(playerObj->mb8);
        LocalMapCamera_SetZRotation((uint8_t*)renderer + 0x1a0, -rot);
    }
    return renderer;
}
}   // namespace ns_nsPipboy_LocalMap_InitRenderer

// @f4 0x140b88dc0  game/interface/menus/PipboyMapMenu.cpp:254
namespace ns_nsPipboy_LocalMap_CreateCompanionMapRenderer {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// nsPipboy_LocalMap::InitRenderer  // src: PDB 1.10.155
extern void* nsPipboy_LocalMap_InitRenderer(bool enabled);

// nsPipboy_LocalMap statics  // src: PDB 1.10.155
extern int nsPipboy_LocalMap_companionRenderDoneCounter;
extern void* nsPipboy_LocalMap_pCompanionMapRenderer;
extern BSSpinLock nsPipboy_LocalMap_RendererLock;

// nsPipboy_LocalMap::CreateCompanionMapRenderer  // src: PDB 1.10.155
void nsPipboy_LocalMap_CreateCompanionMapRenderer()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, nullptr);

    if (nsPipboy_LocalMap_pCompanionMapRenderer == nullptr && nsPipboy_LocalMap_companionRenderDoneCounter == -1)
        nsPipboy_LocalMap_pCompanionMapRenderer = nsPipboy_LocalMap_InitRenderer(true);

    long lockCount = nsPipboy_LocalMap_RendererLock.lockCount;
    if (lockCount - 1 == 0) {
        nsPipboy_LocalMap_RendererLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&nsPipboy_LocalMap_RendererLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&nsPipboy_LocalMap_RendererLock.lockCount);
    }
}
}   // namespace ns_nsPipboy_LocalMap_CreateCompanionMapRenderer

// @f4 0x140b88eb0  game/interface/menus/PipboyMapMenu.cpp:276
namespace ns_nsPipboy_LocalMap_DestroyRenderer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t nsPipboy_LocalMap_RendererLock;
extern long nsPipboy_LocalMap_RendererLock_uiLockCount;
extern void* nsPipboy_LocalMap_pMapRenderer;
void BSSpinLock_Lock(void*, int);
void LocalMapRenderer_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void nsPipboy_LocalMap_DestroyRenderer()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, 0);
    void* obj = nsPipboy_LocalMap_pMapRenderer;
    if (obj != nullptr)
    {
        LocalMapRenderer_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
    }
    long count = nsPipboy_LocalMap_RendererLock_uiLockCount;
    nsPipboy_LocalMap_pMapRenderer = nullptr;
    if (count - 1 == 0)
    {
        nsPipboy_LocalMap_RendererLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&nsPipboy_LocalMap_RendererLock_uiLockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement(&nsPipboy_LocalMap_RendererLock_uiLockCount);
    }
}
}   // namespace ns_nsPipboy_LocalMap_DestroyRenderer

// @f4 0x140b88f50  game/interface/menus/PipboyMapMenu.cpp:284
namespace ns_nsPipboy_LocalMap_RenderLocalMap {

struct NiTexture
{
    uint8_t unk00[0x10];
    FixedString name;
};


struct CallbackTarget
{
    uint8_t unk00;
};

extern "C" uint32_t nsPipboy_LocalMap_RendererLock;
extern "C" uint32_t nsPipboy_LocalMap_RendererLock_uiLockCount;
extern "C" void* nsPipboy_LocalMap_pMapRenderer;
extern "C" uint32_t S23_PipboyMapMenu;
extern "C" FixedString localMapTextureID;
extern "C" const char str_LocalMap[];
extern "C" CallbackTarget atexit_nsPipboy_LocalMap_RenderLocalMap_localMapTextureID;
extern "C" BSScaleformExternalTexture* nsPipboy_LocalMap_LocalMapTexture;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;

extern "C" void BSSpinLock_Lock(void* lock, uint32_t mode);
extern "C" NiTexture* LocalMapRenderer_Render(void* source, bool flag);
extern "C" void BSFixedString_ctor_char(FixedString* self, const char* text);
extern "C" void atexit_atonexit(CallbackTarget* target);
extern "C" void BSFixedString_operator_assign(FixedString* dest, FixedString* src);
extern "C" void MemoryManager_UpdateInitState(void* allocator, int* lockState);
extern "C" BSScaleformExternalTexture* BSScaleformExternalTexture_ctor(void* storage);
extern "C" void BSScaleformExternalTexture_SetTexture(BSScaleformExternalTexture* manager, NiTexture* object);

void nsPipboy_LocalMap_RenderLocalMap()
{
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, 0);

    void* source = nsPipboy_LocalMap_pMapRenderer;
    if (source != 0) {
        NiTexture* object = LocalMapRenderer_Render(source, true);
        if (object != 0) {
            if ((S23_PipboyMapMenu & 1) == 0) {
                S23_PipboyMapMenu |= 1;
                BSFixedString_ctor_char(&localMapTextureID, str_LocalMap);
                atexit_atonexit(&atexit_nsPipboy_LocalMap_RenderLocalMap_localMapTextureID);
            }
            BSFixedString_operator_assign(&object->name, &localMapTextureID);

            BSScaleformExternalTexture* manager = nsPipboy_LocalMap_LocalMapTexture;
            if (manager == 0) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
                if (storage != 0)
                    manager = BSScaleformExternalTexture_ctor(storage);
                else
                    manager = 0;
                nsPipboy_LocalMap_LocalMapTexture = manager;
            }
            BSScaleformExternalTexture_SetTexture(manager, object);
        }
    }

    const uint32_t count = nsPipboy_LocalMap_RendererLock_uiLockCount;
    const uint32_t remaining = count - 1;
    if (remaining == 0) {
        nsPipboy_LocalMap_RendererLock = remaining;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&nsPipboy_LocalMap_RendererLock_uiLockCount, static_cast<long>(remaining), static_cast<long>(count));
    } else {
        _InterlockedDecrement((long*)&nsPipboy_LocalMap_RendererLock_uiLockCount);
    }
}
}   // namespace ns_nsPipboy_LocalMap_RenderLocalMap

// @f4 0x140b89cd0  game/interface/menus/PipboyMapMenu.cpp:691
namespace ns_PipboyMapMenu_lambda_de7ec03b_operator_call {
// src: reasoned names for the captured movie and its values
namespace Scaleform {
namespace GFx {

class MovieRoot;

class Value {
public:
    class ObjectInterface {
    public:
        bool PushBack(void* object, const Value& value);
    };

    bool PushBack(const Value& value)
    {
        return objectInterface->PushBack(object, value);
    }

private:
    ObjectInterface* objectInterface;
    unsigned type;
    void* object;
};

} // namespace GFx
} // namespace Scaleform

// src: reasoned names for interned strings and the quest marker properties
struct BSFixedString {
    const char* data;
};

extern const BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;
extern const BSFixedString PipboyMapData_QuestMarkerOnDoorFlagSC;
extern const BSFixedString PipboyMapData_MarkerNameKeySC;

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, uint64_t value, unsigned seed);
}


template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyObject : public PipboyValue {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key) const
    {
        PipboyValue* member = nullptr;
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        GetAt(entries, hash, key, member);
        return static_cast<const PipboyPrimitiveValue<T>*>(member);
    }

private:
    bool GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key, PipboyValue*& value) const
    {
        const Entry* entry = GetAt(buckets, hash, key);
        if (!entry) {
            return false;
        }
        value = entry->value;
        return true;
    }

    const Entry* HashToEntry(const Entry* buckets, unsigned hash) const
    {
        if (!buckets) {
            return nullptr;
        }
        const unsigned bucket = hash & (capacity - 1);
        return &buckets[bucket];
    }

    const Entry* GetAt(const Entry* buckets, unsigned hash, const BSFixedString& key) const
    {
        const Entry* entry = HashToEntry(buckets, hash);
        if (!entry || !entry->next) {
            return nullptr;
        }
        do {
            if (entry->key.data == key.data) {
                goto found;
            }
            entry = entry->next;
            if (!entry) {
                goto found;
            }
        } while (entry != end);

        return nullptr;

    found:
        return entry;
    }

    uint64_t tableGeneration;
    unsigned tableFlags;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* end;
    void* allocator;
    Entry* entries;
};

// src: PC_PDB_2019 0x141b0f450
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern const char str_empty[];


template <class Char, int MaxLength, class MemoryPolicy>
class BSStringT {
public:
    BSStringT(const Char* text) : data(nullptr), length(0), capacity(0)
    {
        Set(text, 0);
    }

    Char* GetData() const
    {
        return data;
    }

    bool Set(const Char* text, size_t length);

private:
    Char* data;
    uint16_t length;
    uint16_t capacity;
};

// src: reasoned names for quest marker variants
enum MARKER_TYPE {
    QuestMarker = 82,
    SelectedQuestMarker = 83,
    AlternateQuestMarker = 84,
};

class PipboyMapMenu {
public:
    static void UpdateMarker(Scaleform::GFx::Value& marker, const PipboyObject& questMarker,
                             const char* label, MARKER_TYPE type);
};

void Scaleform_GFx_Movie_CreateObject(Scaleform::GFx::MovieRoot* movie, Scaleform::GFx::Value* object,
                   const char* className, const Scaleform::GFx::Value* arguments, unsigned argumentCount);

// src: reasoned names for the map menu callback captures
struct QuestMarkerCallback {
    Scaleform::GFx::MovieRoot** movie;
    Scaleform::GFx::Value* marker;
    Scaleform::GFx::Value* markers;

    unsigned PipboyMapMenu_lambda_de7ec03b_operator_call(unsigned index, const PipboyObject& questMarker) const;
};

// src: PC_PDB_2019 0x140b89cd0
unsigned QuestMarkerCallback::PipboyMapMenu_lambda_de7ec03b_operator_call(unsigned, const PipboyObject& apQuestMarker) const
{
    Scaleform_GFx_Movie_CreateObject(*movie, marker, nullptr, nullptr, 0);

    const bool alternate = apQuestMarker.GetPrimitiveMember<bool>(PipboyMapData_QuestMarkerSharedFlagSC)->value;
    const bool selected = apQuestMarker.GetPrimitiveMember<bool>(PipboyMapData_QuestMarkerOnDoorFlagSC)->value;
    const MARKER_TYPE type = selected ? SelectedQuestMarker : (alternate ? AlternateQuestMarker : QuestMarker);

    const char* label = apQuestMarker.GetPrimitiveMember<BSFixedString>(PipboyMapData_MarkerNameKeySC)->value.data;
    BSStringT<char, -1, DynamicMemoryManagementPol> markerLabel(label ? label : str_empty);
    char* const labelBuffer = markerLabel.GetData();
    PipboyMapMenu::UpdateMarker(*marker, apQuestMarker, labelBuffer ? labelBuffer : str_empty, type);
    if (labelBuffer) {
        MemoryManager::GetSingleton()->Deallocate(labelBuffer, false);
    }

    markers->PushBack(*marker);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMapMenu_lambda_de7ec03b_operator_call

// @f4 0x140b89f40  game/interface/menus/PipboyMapMenu.cpp:881
namespace ns_PipboyMapMenu_lambda_8f66fd66_operator_call {
// PipboyMapMenu_lambda_8f66fd66_operator_call: a Pip-Boy object visitor that searches the object's array member for an element matching a value and
// records the object's ID.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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
struct BSTScatterTableDefaultHashPolicy;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (aValue != Value)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    T Value;    // 18
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMemberAs(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    PipboyValue** pElements;    // 18
};

// the array member searched
extern BSFixedString PipboyMapData_QuestMarkerQuestIdSC;

struct SearchTarget
{
    char cPad00[0x50];
    unsigned int uiValue;   // 50
};

// Finds the object whose array holds an element matching the target.
class FindArrayElementFunctor
{
public:
    BSContainer::ForEachResult PipboyMapMenu_lambda_8f66fd66_operator_call(unsigned int auiIndex, PipboyObject* apObject);

    bool KeepSearching(const PipboyArray* apArray, unsigned int auiIndex) const
    {
        return *puiID == 0xFFFFFFFF && auiIndex < apArray->GetSize();
    }

    unsigned int* puiID;    // 00
    SearchTarget* pTarget;  // 08
};

BSContainer::ForEachResult FindArrayElementFunctor::PipboyMapMenu_lambda_8f66fd66_operator_call(unsigned int auiIndex, PipboyObject* apQuestMarker)
{
    PipboyArray* pArray = apQuestMarker->GetMemberAs<PipboyArray>(PipboyMapData_QuestMarkerQuestIdSC);
    unsigned int i = 0;
    if (pArray)
    {
        for (; KeepSearching(pArray, i); ++i)
        {
            if (static_cast<PipboyPrimitiveValue<unsigned int>*>(pArray->pElements[i])->Value == pTarget->uiValue)
                *puiID = apQuestMarker->GetId();
        }
    }
    return (BSContainer::ForEachResult)(*puiID == 0xFFFFFFFF);
}
}   // namespace ns_PipboyMapMenu_lambda_8f66fd66_operator_call

// @f4 0x140b8a050  game/interface/menus/PipboyMapMenu.cpp:903
namespace ns_PipboyMapMenu_lambda_90dd128d_operator_call {
// PipboyMapMenu_lambda_90dd128d_operator_call: a Pip-Boy array visitor that finds the element whose form ID member matches a form and records the
// element's ID.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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
struct BSTScatterTableDefaultHashPolicy;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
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
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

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

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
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

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};


template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (aValue != Value)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    T Value;    // 18
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
};

// the element member holding a form ID
extern BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;

class TESForm
{
public:
    char cPad00[0x54];
    unsigned int uiFormID;  // 54
};

// Finds the array element that stands for a form.
class FindFormElementFunctor
{
public:
    BSContainer::ForEachResult PipboyMapMenu_lambda_90dd128d_operator_call(unsigned int auiIndex, PipboyObject* apElement);

    void SetFound(unsigned int auiID) { *puiID = auiID; }

    TESForm* pForm;         // 00
    unsigned int* puiID;    // 08
};

BSContainer::ForEachResult FindFormElementFunctor::PipboyMapMenu_lambda_90dd128d_operator_call(unsigned int auiIndex, PipboyObject* apTravelLocationMarker)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (apTravelLocationMarker->GetMember<unsigned int>(PipboyMapData_LocationMarkerFormIdKeySC)->Value == pForm->uiFormID)
    {
        SetFound(apTravelLocationMarker->GetId());
        eResult = BSContainer::kStop;
    }
    return eResult;
}
}   // namespace ns_PipboyMapMenu_lambda_90dd128d_operator_call

// @f4 0x140b8a140  game/interface/menus/PipboyMapMenu.cpp:1006
namespace ns_PipboyMapMenu_lambda_e1e330ed_operator_call {
uint32_t PipboyValue_GetId(void* object);

class Closure
{
public:
    int PipboyMapMenu_lambda_e1e330ed_operator_call(void* unused, void* object);

    uint32_t* id;       // 0x00
    bool* found;        // 0x08
};

int Closure::PipboyMapMenu_lambda_e1e330ed_operator_call(void* unused, void* apTravelLocationMarker)
{
    uint32_t wanted = *id;
    if (PipboyValue_GetId(apTravelLocationMarker) == wanted || wanted == 0xffffffff)
    {
        *found = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMapMenu_lambda_e1e330ed_operator_call

// @f4 0x140b8a1a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMapMenu_lambda_0b66e37f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapMenu_lambda_0b66e37f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMapMenu_lambda_0b66e37f_operator_call

// @f4 0x140b8a220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyMapMenu_lambda_7c18f615_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyMapMenu_lambda_7c18f615_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyMapMenu_lambda_7c18f615_operator_call

// @f4 0x140b8a2b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMapMenu_lambda_277abc5e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMapMenu_lambda_277abc5e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMapMenu_lambda_277abc5e_operator_call

// @f4 0x140b8a300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMapMenu_lambda_277abc5e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyMapMenu_lambda_277abc5e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyMapMenu_lambda_277abc5e_helper_func_cdecl

// @f4 0x140b8a380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMapMenu_lambda_d2d236ce_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyMapMenu_lambda_d2d236ce_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMapMenu_lambda_d2d236ce_operator_call

// @f4 0x140b8a3a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyMapMenu_lambda_d2d236ce_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyMapMenu_lambda_d2d236ce_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyMapMenu_lambda_d2d236ce_helper_func_cdecl

// @f4 0x140b8a500  bscore/bstarrayalg.h:197
namespace ns_Find_LocalMapCameraUpdate_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_LocalMapCameraUpdate_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LocalMapCameraUpdate_Event_ArrayEqualFunctor

// @f4 0x140b8a550  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocalMapCameraUpdate_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LocalMapCameraUpdate_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocalMapCameraUpdate_Event

// @f4 0x140b8a5a0  bscore/bstarrayalg.h:197
namespace ns_Find_LocalMapPostRendered_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_LocalMapPostRendered_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LocalMapPostRendered_Event_ArrayEqualFunctor

// @f4 0x140b8a5f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocalMapPostRendered_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LocalMapPostRendered_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocalMapPostRendered_Event

// @f4 0x140b8a640  bscore/bstarrayalg.h:197
namespace ns_Find_LocalMapRendered_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_LocalMapRendered_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LocalMapRendered_Event_ArrayEqualFunctor

// @f4 0x140b8a690  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocalMapRendered_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LocalMapRendered_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocalMapRendered_Event

// @f4 0x140b8a6e0  bscore/BSTArray.h:712
namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_8c8900bb {
struct Item;
struct Context;

uint32_t PipboyMapMenu_lambda_8c8900bb_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_8c8900bb(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = PipboyMapMenu_lambda_8c8900bb_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_PipboyObject_BSTArrayHeapAllocator_ForEach_lambda_8c8900bb

// @f4 0x140b8a7c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f66fd66 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int PipboyMapMenu_lambda_8f66fd66_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_8f66fd66(VisitArray* list, void* aFunctor)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = PipboyMapMenu_lambda_8f66fd66_operator_call(aFunctor, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f66fd66

// @f4 0x140b8a860  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_90dd128d {
extern "C" uint32_t PipboyMapMenu_lambda_90dd128d_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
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

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = PipboyMapMenu_lambda_90dd128d_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_90dd128d

// @f4 0x140b8a900  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ccbe45fa {
extern "C" uint32_t PipboyMapMenu_lambda_ccbe45fa_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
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

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = PipboyMapMenu_lambda_ccbe45fa_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ccbe45fa

// @f4 0x140b8a9a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de7ec03b {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int PipboyMapMenu_lambda_de7ec03b_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_de7ec03b(VisitArray* list, void* aFunctor)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = PipboyMapMenu_lambda_de7ec03b_operator_call(aFunctor, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de7ec03b

// @f4 0x140b8aa40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e1e330ed {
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


// The data of a map marker.  src: RTTI
struct MapMarkerData;

// A value shown on the Pipboy.  src: RTTI
class PipboyValue {
public:
    // PipboyValue::GetId  // src: modding community (Buffout 4 PDB)
    uint32_t PipboyValue_GetId();
};

// An object shown on the Pipboy.  src: RTTI
class PipboyObject : public PipboyValue {
};

// A hash table: map markers to their Pipboy objects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MarkerTable {
public:
    struct Entry {
        MapMarkerData* key;
        PipboyObject* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_MapMarkerData(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_e1e330edd353cdaa6b073f5fcf6bc5cb_: looks for the marker with the wanted id, or for any marker when the id is -1 (its type has no name in C++).
struct FindMarker {
    BSContainer::ForEachResult operator()(MapMarkerData*& marker, PipboyObject*& object)
    {
        uint32_t wanted = id;
        if (object->PipboyValue_GetId() == wanted || wanted == 0xFFFFFFFF) {
            found = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }

    uint32_t& id;
    bool& found;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MarkerTable::BSTScatterTableBase_ForEachImpl_MapMarkerData<FindMarker>(FindMarker& functor)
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
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e1e330ed

// @f4 0x140b8ab10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1f1bb7a {
extern "C" uint32_t PipboyMapMenu_lambda_f1f1bb7a_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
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

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = PipboyMapMenu_lambda_f1f1bb7a_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_f1f1bb7a

// @f4 0x140b8ac60  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_unsigned_char_PipboyMapMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_unsigned_char_PipboyMapMenu

// @f4 0x140b8acf0  game/interface/PipboyObject.h:126
namespace ns_PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu

// @f4 0x140b8ad80  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2 {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu_2

// @f4 0x140b8ae10  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_PipboyMapMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_PipboyMapMenu

// @f4 0x140b8aea0  game/interface/PipboyObject.h:138
namespace ns_PipboyObject_GetPrimitiveMember_BGSLocalizedString {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_BGSLocalizedString

// @f4 0x140b8af30  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocalMapCameraUpdate_Event_ArrayEqualFunctor {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTEventSink<LocalMapCameraUpdate::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapCameraUpdate_Event* a, const BSTEventSinkLocalMapCameraUpdate_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& arArray, BSTEventSinkLocalMapCameraUpdate_Event*& arValue, BSTEventSinkLocalMapCameraUpdate_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocalMapCameraUpdate_Event_ArrayEqualFunctor

// @f4 0x140b8af90  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocalMapCameraUpdate_Event {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapCameraUpdate_EventPtrArray& arArray, BSTEventSinkLocalMapCameraUpdate_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapCameraUpdate_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocalMapCameraUpdate_Event

// @f4 0x140b8aff0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocalMapPostRendered_Event_ArrayEqualFunctor {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event>*, BSTEventSink<LocalMapPostRendered::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocalMapPostRendered_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocalMapPostRendered_Event* a, const BSTEventSinkLocalMapPostRendered_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& arArray, BSTEventSinkLocalMapPostRendered_Event*& arValue, BSTEventSinkLocalMapPostRendered_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocalMapPostRendered_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocalMapPostRendered_Event_ArrayEqualFunctor

// @f4 0x140b8b050  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocalMapPostRendered_Event {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapPostRendered_EventPtrArray& arArray, BSTEventSinkLocalMapPostRendered_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapPostRendered_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocalMapPostRendered_Event

// @f4 0x140b8b0b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocalMapRendered_Event_ArrayEqualFunctor {
// Private type for IsInArray_LocalMapRendered (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_LocalMapRendered(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_LocalMapRendered_Event_ArrayEqualFunctor

// @f4 0x140b8b110  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocalMapRendered_Event {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocalMapRendered_EventPtrArray& arArray, BSTEventSinkLocalMapRendered_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocalMapRendered_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocalMapRendered_Event

// @f4 0x140b8b170  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LocalMapCameraUpdate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_LocalMapCameraUpdate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_LocalMapCameraUpdate

// @f4 0x140b8b190  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LocalMapPostRendered {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_LocalMapPostRendered(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_LocalMapPostRendered

// @f4 0x140b8b1b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140b8b240  bscore/bstevent.h:126
namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B240();
};

// Starts unlocked with empty lists.
LockedLists140B8B240::LockedLists140B8B240() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_ctor

// @f4 0x140b8b2b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_LocalMapPostRendered_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B2B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B2B0();
};

// Starts unlocked with empty lists.
LockedLists140B8B2B0::LockedLists140B8B2B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocalMapPostRendered_Event_ctor

// @f4 0x140b8b320  bscore/bstevent.h:126
namespace ns_BSTEventSource_LocalMapRendered_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B8B320 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B8B320();
};

// Starts unlocked with empty lists.
LockedLists140B8B320::LockedLists140B8B320() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocalMapRendered_Event_ctor

// @f4 0x140b8b3f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LocalMapCameraUpdate {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_LocalMapCameraUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::BSTArray_dtor_LocalMapCameraUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_LocalMapCameraUpdate

// @f4 0x140b8b430  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LocalMapPostRendered {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_LocalMapPostRendered();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::BSTArray_dtor_LocalMapPostRendered()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_LocalMapPostRendered

// @f4 0x140b8b470  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocalMapRendered_EventPtrArray::BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140b8b520
namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LocalMapCameraUpdate_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_dtor

// @f4 0x140b8b5c0
namespace ns_BSTEventSource_LocalMapPostRendered_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LocalMapPostRendered_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LocalMapPostRendered_Event_dtor

// @f4 0x140b8b660
namespace ns_BSTEventSource_LocalMapRendered_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_LocalMapRendered_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_LocalMapRendered_Event_dtor

// @f4 0x140b8b7d0  game/interface/PipboyPrimitiveValue.h:111
namespace ns_PipboyPrimitiveValue_operator_cast_BSStringT_char_1_DynamicMemoryManagementPol {
void BSStringT_char_1_DynamicMemoryManagementPol_Set(char*, char*, uint32_t);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_operator_cast_BSStringT_char_1_DynamicMemoryManagementPol(char* arg0, char* arg1)
{
    *reinterpret_cast<char**>(arg1) = 0;
    *reinterpret_cast<uint32_t*>((arg1 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = value1 != 0 ? value1 : str_empty;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arg1, value2, 0);
    return arg1;
}
}   // namespace ns_PipboyPrimitiveValue_operator_cast_BSStringT_char_1_DynamicMemoryManagementPol

// @f4 0x140b8b810  game/interface/PipboyPrimitiveValue.h:111
namespace ns_PipboyPrimitiveValue_BGSLocalizedString_operator_cast_BGSLocalizedString {
extern "C" {
    void BSFixedStringCS_ctor_2(void* param1, void* param2);
}

struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
};

TargetObject* PipboyPrimitiveValue_BGSLocalizedString_operator_cast_BGSLocalizedString(TargetObject* self, TargetObject* param_rdx) {
    void* arg_rcx_offset = (void*)((uintptr_t)self + 0x18);

    BSFixedStringCS_ctor_2(param_rdx, arg_rcx_offset);

    return param_rdx;
}
}   // namespace ns_PipboyPrimitiveValue_BGSLocalizedString_operator_cast_BGSLocalizedString

// @f4 0x140b8b920
namespace ns_BSScaleformExternalTexture_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScaleformExternalTexture_dtor(void*, int);

void* BSScaleformExternalTexture_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScaleformExternalTexture_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScaleformExternalTexture_scalar_deleting_dtor

// @f4 0x140b8b980
namespace ns_LocalMapRenderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LocalMapRenderer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LocalMapRenderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LocalMapRenderer_dtor(apArg1, apArg2);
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
}   // namespace ns_LocalMapRenderer_scalar_deleting_dtor

// @f4 0x140b8b9e0
namespace ns_PipboyMapMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyMapMenu;

void PipboyMapMenu_dtor(PipboyMapMenu* object);  // PipboyMapMenu's destructor

// src: RTTI (slot 0 of PipboyMapMenu's vtable, .?AVPipboyMapMenu@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyMapMenu* object, unsigned int flags)
{
    PipboyMapMenu_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyMapMenu_scalar_deleting_dtor

// @f4 0x140b8ba40  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_LocalMapCameraUpdate {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_LocalMapCameraUpdate(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_LocalMapCameraUpdate

// @f4 0x140b8baa0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_LocalMapPostRendered {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_LocalMapPostRendered(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_LocalMapPostRendered

// @f4 0x140b8bb00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_Add

// @f4 0x140b8bb60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocalMapCameraUpdate {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapCameraUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocalMapCameraUpdate

// @f4 0x140b8bba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocalMapPostRendered {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapPostRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocalMapPostRendered

// @f4 0x140b8bbe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocalMapRendered {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocalMapRendered_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocalMapRendered

// @f4 0x140b8bca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LocalMapCameraUpdate {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LocalMapCameraUpdate

// @f4 0x140b8bcd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LocalMapPostRendered {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LocalMapPostRendered

// @f4 0x140b8bd00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocalMapRendered_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LocalMapRendered_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140b8bd30  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocalMapCameraUpdate {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocalMapCameraUpdate()
{
}
}   // namespace ns_BSTArray_DestructItems_LocalMapCameraUpdate

// @f4 0x140b8bd40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocalMapPostRendered {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocalMapPostRendered()
{
}
}   // namespace ns_BSTArray_DestructItems_LocalMapPostRendered

// @f4 0x140b8bd50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocalMapRendered {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocalMapRendered()
{
}
}   // namespace ns_BSTArray_DestructItems_LocalMapRendered

// @f4 0x140b8bd60  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_MapMarkerData {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_MapMarkerData(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_MapMarkerData

// @f4 0x140b8bd90  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR_PipboyObject {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_TESObjectREFR_PipboyObject(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR_PipboyObject

// @f4 0x140b8bdc0  game/interface/PipboyMapData.h:133
namespace ns_PipboyMapData_GetLocalMapExtents {
class PipboyObject;
struct PipboyMapData {
    char m_pad_0x0[0x230];
    PipboyObject* pLocalMapExtents;
    void* GetLocalMapExtents();
};

void* PipboyMapData::GetLocalMapExtents() { return pLocalMapExtents; }
}   // namespace ns_PipboyMapData_GetLocalMapExtents

// @f4 0x140b8bdd0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_MapMarkerData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_MapMarkerData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_MapMarkerData

// @f4 0x140b8bdf0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_PipboyObject {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSPointerHandle_PipboyObject(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_PipboyObject

// @f4 0x140b8be10  game/interface/PipboyMapData.h:132
namespace ns_PipboyMapData_GetWorldMapExtents {
class PipboyObject;
struct PipboyMapData {
    char m_pad_0x0[0x228];
    PipboyObject* pWorldMapExtents;
    void* GetWorldMapExtents();
};

void* PipboyMapData::GetWorldMapExtents() { return pWorldMapExtents; }
}   // namespace ns_PipboyMapData_GetWorldMapExtents

// @f4 0x140b8be20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocalMapCameraUpdate {
struct BSTEventSinkLocalMapCameraUpdate_Event;  // BSTEventSink<LocalMapCameraUpdate::Event>

// BSTArray<BSTEventSink<LocalMapCameraUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapCameraUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapCameraUpdate_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocalMapCameraUpdate_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LocalMapCameraUpdate

// @f4 0x140b8be50  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocalMapPostRendered {
struct BSTEventSinkLocalMapPostRendered_Event;  // BSTEventSink<LocalMapPostRendered::Event>

// BSTArray<BSTEventSink<LocalMapPostRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapPostRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapPostRendered_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocalMapPostRendered_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LocalMapPostRendered

// @f4 0x140b8be80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocalMapRendered {
struct BSTEventSinkLocalMapRendered_Event;  // BSTEventSink<LocalMapRendered::Event>

// BSTArray<BSTEventSink<LocalMapRendered::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocalMapRendered_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocalMapRendered_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocalMapRendered_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LocalMapRendered

// @f4 0x140b8beb0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_Notify {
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

    void BSTEventSource_LocalMapCameraUpdate_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocalMapCameraUpdate_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_Notify

// @f4 0x140b8c1b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocalMapPostRendered_Event_Notify {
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

    void BSTEventSource_LocalMapPostRendered_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocalMapPostRendered_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_LocalMapPostRendered_Event_Notify

// @f4 0x140b8c4b0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocalMapRendered_Event_Notify {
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

    void BSTEventSource_LocalMapRendered_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocalMapRendered_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_LocalMapRendered_Event_Notify

// @f4 0x140b8c830  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_RegisterSink

// @f4 0x140b8c9e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocalMapPostRendered_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapPostRendered_Event_RegisterSink

// @f4 0x140b8cb90  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocalMapRendered_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapRendered_Event_RegisterSink

// @f4 0x140b8cd40  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocalMapCameraUpdate {
void BSTArray_RemoveFast_LocalMapCameraUpdate(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocalMapCameraUpdate

// @f4 0x140b8cda0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocalMapPostRendered {
void BSTArray_RemoveFast_LocalMapPostRendered(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocalMapPostRendered

// @f4 0x140b8ce00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocalMapRendered {
void BSTArray_RemoveFast_LocalMapRendered(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocalMapRendered

// @f4 0x140b8ce60  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocalMapCameraUpdate(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_LocalMapCameraUpdate(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapCameraUpdate_Event_UnregisterSink

// @f4 0x140b8d000  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocalMapPostRendered_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocalMapPostRendered(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_LocalMapPostRendered(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapPostRendered_Event_UnregisterSink

// @f4 0x140b8d1a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocalMapRendered_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocalMapRendered(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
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
            BSTArray_RemoveFast_LocalMapRendered(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_LocalMapRendered_Event_UnregisterSink

// @f4 0x142a870f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu

// @f4 0x142a87120  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyMapMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a87130  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a87180  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu

// @f4 0x142a87190  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu

// @f4 0x142a871a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu

// @f4 0x142a871b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu

// @f4 0x142a871c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu

// @f4 0x142a871d0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu);
}

// @f4 0x142a871e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyMapMenu {
extern float DEG_1_PipboyMapMenu;
extern float DEG_15_PipboyMapMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyMapMenu()
{
    DEG_15_PipboyMapMenu = DEG_1_PipboyMapMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyMapMenu

// @f4 0x142a87200  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyMapMenu {
extern float DEG_TO_RAD_PipboyMapMenu;
extern float DEG_1_PipboyMapMenu;

void init_DEG_1_PipboyMapMenu()
{
    DEG_1_PipboyMapMenu = DEG_TO_RAD_PipboyMapMenu;
}
}   // namespace ns_init_DEG_1_PipboyMapMenu

// @f4 0x142a87220  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyMapMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyMapMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyMapMenu, 0);
}

// @f4 0x142a87230  game/interface/menus/PipboyMapMenu.cpp:160
namespace ns_init_nsPipboy_LocalMap_RendererLock {
extern uint32_t nsPipboy_LocalMap_RendererLock_uiLockCount;

void init_nsPipboy_LocalMap_RendererLock() { nsPipboy_LocalMap_RendererLock_uiLockCount = 0; }
}   // namespace ns_init_nsPipboy_LocalMap_RendererLock

// @f4 0x142a87240  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMapMenu {
extern float fHk2BSScaleSC_PipboyMapMenu;
extern float fBS2HkScaleSC_PipboyMapMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyMapMenu()
{
    fBS2HkScaleSC_PipboyMapMenu = 1.0f / fHk2BSScaleSC_PipboyMapMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyMapMenu

// @f4 0x142a876c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapMenu {
extern float DEG_15_PipboyMapMenu;
extern float fMaxAngleToConsiderForwardC_PipboyMapMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapMenu()
{
    fMaxAngleToConsiderForwardC_PipboyMapMenu = DEG_15_PipboyMapMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyMapMenu

// @f4 0x142a876e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMapMenu {
extern float DEG_1_PipboyMapMenu;
extern float fSmallAngleS_PipboyMapMenu;

void init_Movement_Constants_fSmallAngleS_PipboyMapMenu()
{
    fSmallAngleS_PipboyMapMenu = DEG_1_PipboyMapMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyMapMenu

// @f4 0x142a87700  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMapMenu {
extern float DEG_1_PipboyMapMenu;
extern float fSmallAngleSpeedS_PipboyMapMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyMapMenu()
{
    fSmallAngleSpeedS_PipboyMapMenu = DEG_1_PipboyMapMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyMapMenu

// @f4 0x142a87780  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyMapMenu {
extern float fBS2HkScaleSC_PipboyMapMenu;
extern float vBS2HkScaleSC_PipboyMapMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyMapMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyMapMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyMapMenu()
{
    vBS2HkScaleSC_PipboyMapMenu = fBS2HkScaleSC_PipboyMapMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyMapMenu = fBS2HkScaleSC_PipboyMapMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyMapMenu = fBS2HkScaleSC_PipboyMapMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyMapMenu

// @f4 0x142a877b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMapMenu {
extern float fHk2BSScaleSC_PipboyMapMenu;
extern float vHk2BSScaleSC_PipboyMapMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyMapMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyMapMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyMapMenu()
{
    vHk2BSScaleSC_PipboyMapMenu = fHk2BSScaleSC_PipboyMapMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyMapMenu = fHk2BSScaleSC_PipboyMapMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyMapMenu = fHk2BSScaleSC_PipboyMapMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyMapMenu

// @f4 0x142bce6a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyMapMenu

// @f4 0x142bce700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyMapMenu

// @f4 0x142bce710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PipboyMapMenu

// @f4 0x142bce720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyMapMenu

// @f4 0x142bce730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PipboyMapMenu

// @f4 0x142bce740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PipboyMapMenu()
{
}

// @f4 0x142bce750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyMapMenu

// @f4 0x142bce760
namespace ns_atexit_LocalMapCameraUpdate_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocalMapCameraUpdate(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu;
extern ElementArray evtSource_pSinksA_pBuffer_PipboyMapMenu;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocalMapCameraUpdate(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocalMapCameraUpdate_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu);
    DestroyArray(&evtSource_pSinksA_pBuffer_PipboyMapMenu);
}
}   // namespace ns_atexit_LocalMapCameraUpdate_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bce850
namespace ns_atexit_LocalMapPostRendered_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocalMapPostRendered(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu_3;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu_3;
extern ElementArray evtSource_pSinksA_pBuffer_PipboyMapMenu_3;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocalMapPostRendered(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocalMapPostRendered_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu_3);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu_3);
    DestroyArray(&evtSource_pSinksA_pBuffer_PipboyMapMenu_3);
}
}   // namespace ns_atexit_LocalMapPostRendered_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bce940
namespace ns_atexit_LocalMapRendered_anonymous_namespace_QEventSource_evtSource {
struct EntryBuffer
{
    void* entries;
    uint32_t capacity;
};

extern EntryBuffer evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu_2;
extern EntryBuffer evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu_2;
extern EntryBuffer evtSource_pSinksA_pBuffer_PipboyMapMenu_2;
extern uint32_t evtSource_pPendingUnregistersA_iSize_PipboyMapMenu;
extern uint32_t evtSource_pPendingRegistersA_iSize_PipboyMapMenu;
extern uint32_t evtSource_pSinksA_iSize_PipboyMapMenu;

void BSTArray_DestructItems_LocalMapRendered(EntryBuffer* buffer, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(EntryBuffer* buffer);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(EntryBuffer* buffer);

__forceinline void DestroyEntryBuffer(EntryBuffer& buffer, uint32_t& count)
{
    if (buffer.entries)
    {
        BSTArray_DestructItems_LocalMapRendered(&buffer, 0, count);
        BSTArrayHeapAllocator_Deallocate(&buffer);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(&buffer);
}

void atexit_LocalMapRendered_anonymous_namespace_QEventSource_evtSource()
{
    DestroyEntryBuffer(evtSource_pPendingUnregistersA_pBuffer_PipboyMapMenu_2, evtSource_pPendingUnregistersA_iSize_PipboyMapMenu);
    DestroyEntryBuffer(evtSource_pPendingRegistersA_pBuffer_PipboyMapMenu_2, evtSource_pPendingRegistersA_iSize_PipboyMapMenu);
    return DestroyEntryBuffer(evtSource_pSinksA_pBuffer_PipboyMapMenu_2, evtSource_pSinksA_iSize_PipboyMapMenu);
}
}   // namespace ns_atexit_LocalMapRendered_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bcecb0
namespace ns_atexit_nsPipboy_LocalMap_RenderLocalMap_localMapTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char localMapTextureID;
void BSFixedString_dtor(void *object);

void atexit_nsPipboy_LocalMap_RenderLocalMap_localMapTextureID() { BSFixedString_dtor(&localMapTextureID); }
}   // namespace ns_atexit_nsPipboy_LocalMap_RenderLocalMap_localMapTextureID

// @f4 0x142bced00
namespace ns_atexit_PipboyMapMenu_InitMapTextures_worldMapTextureID {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char worldMapTextureID;
void BSFixedString_dtor(void *object);

void atexit_PipboyMapMenu_InitMapTextures_worldMapTextureID() { BSFixedString_dtor(&worldMapTextureID); }
}   // namespace ns_atexit_PipboyMapMenu_InitMapTextures_worldMapTextureID
