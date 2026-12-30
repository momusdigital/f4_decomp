// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <stdint.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefCounted.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "types/BSInputEnableLayer.h"
#include "types/TESTopicInfo.h"
#include "types/MenuOpenCloseEvent.h"
#include "BSTSingletonSDM.h"
#include "types/MenuTopicManager.h"
#include "types/PositionPlayerEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140ca24c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuTopic_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuTopic_lambda_3917b636_operator_call

// @f4 0x140ca2510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuTopic_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MenuTopic_lambda_4b841932_operator_call

// @f4 0x140ca2560  game/dialogue/MenuTopic.cpp:63
namespace ns_MenuTopicManager_ctor {
// MenuTopicManager constructor.
// src: PC_PDB_2019 0x140ca2560

class MenuOpenCloseEvent;
struct PositionPlayerEvent;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t BSUntypedPointerHandle_21_5_hNull_global;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Op>
struct BSTSingletonSDM {
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MenuTopicManager = static_cast<T*>(this); }
    uint32_t pad;
};

template <class T>
struct BSTEventSink {
    virtual void HandleEvent(T*) {}
};

struct NiPoint3 {
    NiPoint3(const float& aX, const float& aY, const float& aZ) : x(aX), y(aY), z(aZ) {}
    float x, y, z;
};

struct SpeakerHandles {
    SpeakerHandles(const uint32_t& s, const uint32_t& l) : speaker(s), lastSpeaker(l) {}
    uint32_t speaker;
    uint32_t lastSpeaker;
};

inline uint32_t getHandle(const uint32_t& value) { return value; }

inline uint32_t storeLast(uint32_t& dest, const uint32_t& value) {
    dest = value;
    return value;
}

void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* self, void* sink);

// src: PC_PDB_2019 0x140ca2560
class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<PositionPlayerEvent>
{
public:
    MenuTopicManager();

    SpeakerHandles handles;    // 0x14
    BSInputEnableLayer* pInputLayer;         // 0x20
    float fReLookTimer;        // 0x28
    float fNotInMenuTimer;     // 0x2c
    float fRestartMenuOnFocus; // 0x30
    float fMenuStart;          // 0x34
    float fButtonShowTimer;    // 0x38
    NiPoint3 CenterPoint;      // 0x3c
    uint32_t uiNumRefsInScene; // 0x48
    bool bMenuOpen;            // 0x4c
    bool bShutMenu;            // 0x4d
    bool bCanSkip;             // 0x4e
    bool bShuttingDown;        // 0x4f
    bool bMenuSlow;            // 0x50
    bool bDoneFOV;             // 0x51
    bool bLeaveMenuOpen;       // 0x52
    bool bShowhelpbutton;      // 0x53
    bool bNeedEnterDialogueAction; // 0x54
    bool bAllowInput;          // 0x55
    bool b3rdPersonCameraReady; // 0x56
    bool bSpeechChallengeAlwaysSucceed; // 0x57
    bool bSpeechChallengeAlwaysFail;    // 0x58
    bool overSceneActor;       // 0x59
    bool bForceCameraRotationonStart; // 0x5a
};

MenuTopicManager::MenuTopicManager()
    : handles(BSUntypedPointerHandle_21_5_hNull, BSUntypedPointerHandle_21_5_hNull_global),
      pInputLayer(nullptr),
      fReLookTimer(-1.0f),
      fNotInMenuTimer(0.0f),
      fButtonShowTimer(0.0f),
      CenterPoint(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z),
      uiNumRefsInScene(0),
      bMenuOpen(false),
      bShutMenu(false),
      bCanSkip(true),
      bShuttingDown(false),
      bMenuSlow(false),
      bDoneFOV(true),
      bLeaveMenuOpen(false),
      bShowhelpbutton(false),
      bNeedEnterDialogueAction(false),
      bAllowInput(false),
      b3rdPersonCameraReady(false),
      overSceneActor(true),
      bForceCameraRotationonStart(false)
{
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 0x72;
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + 0x18,
                  static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));
    etMemContextS = previousContext;
}
}   // namespace ns_MenuTopicManager_ctor

// @f4 0x140ca2670  game/dialogue/MenuTopic.cpp:69
namespace ns_MenuTopicManager_dtor {
struct MenuTopicManager;
struct Type;

struct MenuTopicManager
{
	void** pVtable;
	void** pVtable8;
	char pad10[0x10];
	unsigned __int64 pInputLayer;
};

struct Member18_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x18];
	Member18_Type k18;
};

extern Type* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern void* MenuTopicManager_vftable_MenuOpenCloseEvent[];
extern void* MenuTopicManager_vftable_PositionPlayerEvent[];
extern void* BSTEventSink_PositionPlayerEvent_vftable[];
extern void* BSTEventSink_MenuOpenCloseEvent_vftable[];
void MenuTopicManager_ClearData();
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, MenuTopicManager*);
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void MenuTopicManager_dtor(MenuTopicManager* apThis)
{
	apThis->pVtable = MenuTopicManager_vftable_MenuOpenCloseEvent;
	apThis->pVtable8 = MenuTopicManager_vftable_PositionPlayerEvent;
	MenuTopicManager_ClearData();
	BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->k18, apThis);
	unsigned __int64 u202 = apThis->pInputLayer;
	if (u202)
	{
	unsigned int decRef = BSInputEnableLayer_DecRef(u202);
	if (!(unsigned int)decRef)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u202, false);
	}
	}
	apThis->pVtable8 = BSTEventSink_PositionPlayerEvent_vftable;
	apThis->pVtable = BSTEventSink_MenuOpenCloseEvent_vftable;
	BSTSingletonSDMBase_pinstanceS_MenuTopicManager = 0;
}
}   // namespace ns_MenuTopicManager_dtor

// @f4 0x140ca2720  game/dialogue/MenuTopic.cpp:350
namespace ns_MenuTopicManager_ProcessEvent_MenuOpenCloseEvent {
// MenuTopicManager, virtual function slot 1 (src: RTTI).
// The manager keeps a handle to the current topic object; this function looks
// that object up, drops the temporary reference and then dispatches one of the
// topic's virtual slots depending on the class and state of the argument.

// Reference-counted shared block embedded at +0x20 of the topic object.
struct MenuTopicRefCounted
{
    void** vtable;   // 0x00
    long refCount;   // 0x08
};

struct MenuTopicTarget
{
    void* vtable;           // 0x00
    bool unk08;             // 0x08
    uint8_t unk09;          // 0x09
    uint16_t unk0a;         // 0x0a
    uint32_t unk0c;         // 0x0c
    uint32_t unk10;         // 0x10
    uint32_t unk14;         // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1a;          // 0x1a
    uint8_t unk1b;          // 0x1b
    uint32_t unk1c;         // 0x1c
    MenuTopicRefCounted ref; // 0x20
    uint64_t unk30;         // 0x30
    uint64_t unk38;         // 0x38
    uint64_t unk40;         // 0x40
    uint64_t unk48;         // 0x48
    uint64_t unk50;         // 0x50
    uint64_t unk58;         // 0x58
    uint64_t unk60;         // 0x60
    uint64_t unk68;         // 0x68
    uint64_t unk70;         // 0x70
    uint64_t unk78;         // 0x78
    uint64_t unk80;         // 0x80
    uint64_t unk88;         // 0x88
    uint64_t unk90;         // 0x90
    uint64_t unk98;         // 0x98
    uint64_t unkA0;         // 0xa0
    uint64_t unkA8;         // 0xa8
    uint64_t unkB0;         // 0xb0
    uint64_t unkB8;         // 0xb8
    uint64_t unkC0;         // 0xc0
    uint64_t unkC8;         // 0xc8
    uint64_t unkD0;         // 0xd0
    uint64_t unkD8;         // 0xd8
    uint64_t unkE0;         // 0xe0
    uint64_t unkE8;         // 0xe8
    uint64_t unkF0;         // 0xf0
    uint64_t unkF8;         // 0xf8
    uint64_t unk100;        // 0x100
    uint64_t unk108;        // 0x108
    uint64_t unk110;        // 0x110
    uint64_t unk118;        // 0x118
    uint64_t unk120;        // 0x120
    uint64_t unk128;        // 0x128
    uint64_t unk130;        // 0x130
    uint64_t unk138;        // 0x138
    uint64_t unk140;        // 0x140
    uint64_t unk148;        // 0x148
    uint64_t unk150;        // 0x150
    uint64_t unk158;        // 0x158
    uint64_t unk160;        // 0x160
    uint64_t unk168;        // 0x168
    uint64_t unk170;        // 0x170
    uint64_t unk178;        // 0x178
    uint64_t unk180;        // 0x180
    uint64_t unk188;        // 0x188
    uint64_t unk190;        // 0x190
    uint64_t unk198;        // 0x198
    uint64_t unk1A0;        // 0x1a0
    uint64_t unk1A8;        // 0x1a8
    uint64_t unk1B0;        // 0x1b0
    uint64_t unk1B8;        // 0x1b8
    uint64_t unk1C0;        // 0x1c0
    uint64_t unk1C8;        // 0x1c8
    uint64_t unk1D0;        // 0x1d0
    uint64_t unk1D8;        // 0x1d8
    uint64_t unk1E0;        // 0x1e0
    uint64_t unk1E8;        // 0x1e8
    uint64_t unk1F0;        // 0x1f0
    uint64_t unk1F8;        // 0x1f8
    uint64_t unk200;        // 0x200
    uint64_t unk208;        // 0x208
    uint64_t unk210;        // 0x210
    uint64_t unk218;        // 0x218
    uint64_t unk220;        // 0x220
    uint64_t unk228;        // 0x228
    uint64_t unk230;        // 0x230
    uint64_t unk238;        // 0x238
    uint64_t unk240;        // 0x240
    uint64_t unk248;        // 0x248
    uint64_t unk250;        // 0x250
    uint64_t unk258;        // 0x258
    uint64_t unk260;        // 0x260
    uint64_t unk268;        // 0x268
    uint64_t unk270;        // 0x270
    uint64_t unk278;        // 0x278
    uint64_t unk280;        // 0x280
    uint64_t unk288;        // 0x288
    uint64_t unk290;        // 0x290
    uint64_t unk298;        // 0x298
    uint64_t unk2A0;        // 0x2a0
    uint64_t unk2A8;        // 0x2a8
    uint64_t unk2B0;        // 0x2b0
    uint64_t unk2B8;        // 0x2b8
    uint64_t unk2C0;        // 0x2c0
    uint64_t unk2C8;        // 0x2c8
    uint32_t stateFlags;    // 0x2d0
};

// The owning singleton; the handle used below sits at +0x14.
struct MenuTopicManager
{
    uint32_t unk00;  // 0x00
    uint32_t unk04;  // 0x04
    uint32_t unk08;  // 0x08
    uint32_t unk0c;  // 0x0c
    uint32_t unk10;  // 0x10
    uint32_t hSpeaker_iBits;  // 0x14
};

// Menu singletons: their first word is the class vtable the comparisons test.
struct MenuSingleton
{
    void* vtable;  // 0x00
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, MenuTopicTarget** result);
MenuSingleton* InterfaceStrings_QBarterMenu();
MenuSingleton* InterfaceStrings_QPauseMenu();
MenuSingleton* InterfaceStrings_QPipboyMenu();

int MenuTopicManager_ProcessEvent_MenuOpenCloseEvent(MenuTopicManager* manager, MenuTopicTarget* arEvent)
{
    MenuTopicTarget* found = nullptr;
    MenuTopicTarget* temp = nullptr;
    bool isTarget;

    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&manager->hSpeaker_iBits, &temp);
    if (temp != nullptr && temp->unk1a == 0x41)
        found = temp;
    isTarget = found != nullptr;
    if (temp != nullptr)
    {
        MenuTopicRefCounted* ref = &temp->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3FF) == 0)
            reinterpret_cast<Actor*>(ref)->GetFormComponentType();
    }

    if (!isTarget)
        return Continue;

    if (!arEvent->unk08 && arEvent->vtable == InterfaceStrings_QBarterMenu()->vtable)
        ((void (*)(MenuTopicTarget*, int))((void**)found->vtable)[97])(found, 0);

    if (arEvent->vtable != InterfaceStrings_QPauseMenu()->vtable)
    {
        if (arEvent->vtable != InterfaceStrings_QBarterMenu()->vtable)
        {
            if (arEvent->vtable != InterfaceStrings_QPipboyMenu()->vtable)
                return Continue;
        }
    }
    {
        if (arEvent->unk08)
        {
            ((void (*)(MenuTopicTarget*))((void**)found->vtable)[99])(found);
            return Continue;
        }
        bool busy = (found->stateFlags >> 20) & 1;
        if (busy)
            return Continue;
        ((void (*)(MenuTopicTarget*))((void**)found->vtable)[100])(found);
    }
    return Continue;
}
}   // namespace ns_MenuTopicManager_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140ca2830  game/dialogue/MenuTopic.cpp:385
namespace ns_MenuTopicManager_ProcessEvent_PositionPlayerEvent {
extern "C" void* pPlayer_2;
extern "C" void MenuTopicManager_SpeakerShutMenu(void* self, int edx, void* r8, bool r9);

struct MenuTopicManager {
    uint8_t unk00[0x45];
    uint8_t b45;
};

extern "C" int MenuTopicManager_ProcessEvent_PositionPlayerEvent(MenuTopicManager* self, int* arEvent)
{
    if (self->b45 == 0 && *arEvent == 0) {
        void* p = pPlayer_2;
        void** vtbl = *reinterpret_cast<void***>(p);
        typedef void* (*Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtbl[0x2e0 / 8])(p);
        MenuTopicManager_SpeakerShutMenu(reinterpret_cast<uint8_t*>(self) - 8, 0, result, true);
    }
    return Continue;
}
}   // namespace ns_MenuTopicManager_ProcessEvent_PositionPlayerEvent

// @f4 0x140ca2880  game/dialogue/MenuTopic.cpp:76
namespace ns_MenuTopicManager_ClearData {
extern unsigned char MemoryManager_Instance_cbuffer[];              // MemoryManager::Instance cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                     // MemoryManager::Instance uiinitFence  // src: PDB 1.10.155
extern unsigned char bSkipVoiceAdvance;                // bSkipVoiceAdvance  // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS;   // thread-local load marker

struct BSPointerHandle  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >  // src: PDB 1.10.155
{
    unsigned int uiHandle;
};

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

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject refObject;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // BSPointerHandleSmartPointer<...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};


struct MenuTopicManager  // src: PDB 1.10.155
{
    void* pMenusSink;                        // BSTEventSink<MenuOpenCloseEvent>  // src: PDB 1.10.155
    void* pPlayerSink;                       // BSTEventSink<PositionPlayerEvent>  // src: PDB 1.10.155
    unsigned int uiSingletonBuffer;          // BSTSingletonSDMOpStaticBuffer  // src: PDB 1.10.155
    BSPointerHandle hSpeaker;                // src: PDB 1.10.155
    BSPointerHandle hLastSpeaker;            // src: PDB 1.10.155
    BSInputEnableLayer* pInputLayer;         // src: PDB 1.10.155
    float fReLookTimer;                      // src: PDB 1.10.155
    float fNotInMenuTimer;                   // src: PDB 1.10.155
    float fRestartMenuOnFocus;               // src: PDB 1.10.155
    float fMenuStart;                        // src: PDB 1.10.155
    float fButtonShowTimer;                  // src: PDB 1.10.155
    NiPoint3 CenterPoint;                    // src: PDB 1.10.155
    unsigned int uiNumRefsInScene;           // src: PDB 1.10.155
    bool bMenuOpen;                          // src: PDB 1.10.155
    bool bShutMenu;                          // src: PDB 1.10.155
    bool bCanSkip;                           // src: PDB 1.10.155
    bool bShuttingDown;                      // src: PDB 1.10.155
    bool bMenuSlow;                          // src: PDB 1.10.155
    bool bDoneFOV;                           // src: PDB 1.10.155
    bool bLeaveMenuOpen;                     // src: PDB 1.10.155
    bool bShowhelpbutton;                    // src: PDB 1.10.155
    bool bNeedEnterDialogueAction;           // src: PDB 1.10.155
    bool bAllowInput;                        // src: PDB 1.10.155
    bool b3rdPersonCameraReady;              // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysSucceed;      // src: PDB 1.10.155
    bool bSpeechChallengeAlwaysFail;         // src: PDB 1.10.155
    bool overSceneActor;                     // src: PDB 1.10.155
    bool bForceCameraRotationonStart;        // src: PDB 1.10.155

private:
    void ClearData();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle* apHandle, BSPointerHandleSmartPointer* apOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
int BSInputEnableLayer_DecRef(BSInputEnableLayer* apLayer);                                     // BSInputEnableLayer::DecRef  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool abArg);                     // MemoryManager::Deallocate  // src: PDB 1.10.155

// Saves and restores the thread-local load marker.
struct AllocationTagScope
{
    int iSaved;
    AllocationTagScope(int aiTag) : iSaved(etMemContextS) { etMemContextS = aiTag; }
};

// src: PC_PDB_2019 0x140ca2880
void MenuTopicManager::ClearData()
{
    AllocationTagScope scope(0x72);

    BSPointerHandleSmartPointer spspeaker;
    spspeaker.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hSpeaker, &spspeaker);

    BSInputEnableLayer* pLayer = pInputLayer;
    if (pLayer != nullptr)
    {
        pInputLayer = nullptr;
        if (BSInputEnableLayer_DecRef(pLayer) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pLayer, false);
        }
    }

    TESObjectREFR* pSpeaker = spspeaker.m_pObject;
    bMenuOpen = false;
    bShutMenu = false;
    bSkipVoiceAdvance = false;
    bMenuSlow = false;
    bDoneFOV = true;
    fReLookTimer = -1.0f;
    fNotInMenuTimer = 0.0f;
    fRestartMenuOnFocus = 3.402823466e+38F;
    bNeedEnterDialogueAction = false;
    overSceneActor = true;
    fButtonShowTimer = 0.0f;

    if (pSpeaker != nullptr)
        pSpeaker->refObject.DecRefHandle();

    etMemContextS = scope.iSaved;
}
}   // namespace ns_MenuTopicManager_ClearData

// @f4 0x140ca29a0  game/dialogue/MenuTopic.cpp:264
namespace ns_MenuTopicManager_Initialize {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class BGSScene {
public:
  char sceneData[0xb8];
  unsigned flags;
};
class TESIdleForm;
class Actor;
enum DEFAULT_OBJECT { kDialogueIdle = 0x59 };
enum GUN_STATE { kLowered = 1 };
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE { kNoResponse = 4 };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Actor *AsActor();
  struct Methods {
    void *referenceMethods[92];
    BGSScene *(*GetCurrentScene)(const TESObjectREFR *);
  };
  BGSScene *CurrentScene() const {
    return (*reinterpret_cast<const Methods *const *>(this))
        ->GetCurrentScene(this);
  }
};
class AIProcess {
public:
  void SetPickNewIdle(bool);
  bool SetupSpecialIdle(Actor &, DEFAULT_OBJECT, TESIdleForm *, bool,
                        TESObjectREFR *);
  void ClearQueueofGreetings();
};
class Actor : public TESObjectREFR {
public:
  char referenceAndActorData[0x134 - 0x30];
  unsigned : 1;
  unsigned nWeaponState : 3;
  char movementAndAIData[0x2d0 - 0x138];
  unsigned m_uFlags;
  char actorState[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  int GetWeaponState() const { return nWeaponState; }
  void SetCommandState(bool, bool);
  bool ChangeGunState(GUN_STATE);
};
inline Actor *TESObjectREFR::AsActor() {
  return cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
}
class PlayerCharacter : public Actor {
public:
  Actor *GetActorDoingPlayerCommand();
  void SetLastDialogueInput(SCENE_ACTION_PLAYER_RESPONSE_TYPE);
  void StartDialogueRotation(TESObjectREFR *, bool);
};
namespace DialogueMenuUtils {
void OpenMenu();
void HideButtons();
} // namespace DialogueMenuUtils
extern PlayerCharacter *pPlayer_2;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr && !(apPtr->m_uiRefCount & 0x3ff))
      return HandleType();
    return CreateHandle(apPtr);
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

class MenuTopicManager;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
class MenuTopicManager {
  void ClearData();

public:
  char sceneState[0x14];
  ObjectHandle hSpeaker, hLastSpeaker;
  BSInputEnableLayer* pInputLayer;
  float fReLookTimer, fNotInMenuTimer, fRestartMenuOnFocus, fMenuStart,
      fButtonShowTimer;
  NiPoint3 CenterPoint;
  unsigned uiNumRefsInScene;
  bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV,
      bLeaveMenuOpen, bShowhelpbutton;
  bool bNeedEnterDialogueAction, bAllowInput, b3rdPersonCameraReady,
      bSpeechChallengeAlwaysSucceed, bSpeechChallengeAlwaysFail, overSceneActor,
      bForceCameraRotationonStart;
  bool IsCraftingMenuOpen();
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
  void ComputeCenterPoint();
  bool Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                  TESTopicInfo *apGreetingInfo,
                  bool abSkipSpeakGreeting) throw();
  void DisableInput() {
    BGSScene *scene = pPlayer_2->CurrentScene();
    if (scene)
      scene->flags &= ~0x400u;
    bCanSkip = false;
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bShowhelpbutton = false;
    if (bAllowInput)
      DialogueMenuUtils::HideButtons();
    bAllowInput = false;
  }
};
// src: PC_PDB_2019 0x140ca29a0
bool MenuTopicManager::Initialize(TESObjectREFR *apSpeaker, bool abForceGreet,
                                  TESTopicInfo *apGreetingInfo,
                                  bool abSkipSpeakGreeting) throw() {
  NiPointer<TESObjectREFR> spcurrentspeaker;
  ReferenceHandles::GetSmartPointer(hSpeaker, spcurrentspeaker);
  Actor *actor = apSpeaker ? apSpeaker->AsActor() : 0;
  if (!IsCraftingMenuOpen()) {
    if (pPlayer_2->GetActorDoingPlayerCommand() &&
        apSpeaker != pPlayer_2->GetActorDoingPlayerCommand())
      pPlayer_2->GetActorDoingPlayerCommand()->SetCommandState(false,
                                                                   false);
    if (abForceGreet || (actor && actor->TestFlag(12)))
      b3rdPersonCameraReady = true;
    if (actor) {
      if (abForceGreet)
        actor->m_uFlags |= 0x1000;
      else
        actor->m_uFlags &= ~0x1000u;
      actor->pCurrentProcess->SetPickNewIdle(true);
      actor->pCurrentProcess->SetupSpecialIdle(*actor, kDialogueIdle, 0, true,
                                               0);
    }
    if (spcurrentspeaker && spcurrentspeaker.m_pObject != apSpeaker)
      SpeakerShutMenu(spcurrentspeaker.m_pObject,
                      spcurrentspeaker.m_pObject->CurrentScene(), false);
    ClearData();
    hSpeaker = ReferenceHandles::GetHandle(apSpeaker);
    if (apSpeaker && apSpeaker->AsActor())
      bNeedEnterDialogueAction = true;
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    if (pPlayer_2->GetWeaponState() == 3)
      pPlayer_2->ChangeGunState(kLowered);
    DialogueMenuUtils::OpenMenu();
    bMenuOpen = true;
    pPlayer_2->pCurrentProcess->ClearQueueofGreetings();
    pPlayer_2->SetLastDialogueInput(kNoResponse);
    fNotInMenuTimer = 0;
    fRestartMenuOnFocus = FLT_MAX;
    fMenuStart = 0;
    ComputeCenterPoint();
    BSTSingletonSDMBase_pinstanceS_MenuTopicManager->DisableInput();
    if (bForceCameraRotationonStart)
      pPlayer_2->StartDialogueRotation(apSpeaker, true);
    bForceCameraRotationonStart = false;
    return true;
  }
  return false;
}
}   // namespace ns_MenuTopicManager_Initialize

// @f4 0x140ca2c40  game/dialogue/MenuTopic.cpp:242
namespace ns_MenuTopicManager_IsCraftingMenuOpen {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
unsigned __int64 InterfaceStrings_QWorkshopMenu();
unsigned char UI_GetMenuOpen_BSFixedString(unsigned __int64, unsigned __int64);
unsigned __int64 InterfaceStrings_QCookingMenu();
unsigned __int64 InterfaceStrings_QCraftingMenu();
unsigned __int64 InterfaceStrings_QExamineMenu();
unsigned __int64 InterfaceStrings_QPowerArmorModMenu();
unsigned __int64 InterfaceStrings_QWorkshop_CaravanMenu();

unsigned char MenuTopicManager_IsCraftingMenuOpen()
{
	unsigned __int64 v0 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 workshopMenu = InterfaceStrings_QWorkshopMenu();
	unsigned char bSFixedString = UI_GetMenuOpen_BSFixedString(v0, workshopMenu);
	if (!(unsigned char)bSFixedString)
	{
	unsigned __int64 v1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 cookingMenu = InterfaceStrings_QCookingMenu();
	unsigned char bSFixedString2 = UI_GetMenuOpen_BSFixedString(v1, cookingMenu);
	if (!(unsigned char)bSFixedString2)
	{
	unsigned __int64 v2 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 craftingMenu = InterfaceStrings_QCraftingMenu();
	unsigned char bSFixedString3 = UI_GetMenuOpen_BSFixedString(v2, craftingMenu);
	if (!(unsigned char)bSFixedString3)
	{
	unsigned __int64 v3 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 examineMenu = InterfaceStrings_QExamineMenu();
	unsigned char bSFixedString4 = UI_GetMenuOpen_BSFixedString(v3, examineMenu);
	if (!(unsigned char)bSFixedString4)
	{
	unsigned __int64 v4 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 powerArmorModMenu = InterfaceStrings_QPowerArmorModMenu();
	unsigned char bSFixedString5 = UI_GetMenuOpen_BSFixedString(v4, powerArmorModMenu);
	if (!(unsigned char)bSFixedString5)
	{
	unsigned __int64 v5 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
	unsigned __int64 caravanMenu = InterfaceStrings_QWorkshop_CaravanMenu();
	unsigned char bSFixedString6 = UI_GetMenuOpen_BSFixedString(v5, caravanMenu);
	if (!(unsigned char)bSFixedString6)
	{
	return (unsigned char)bSFixedString6;
	}
	}
	}
	}
	}
	}
	return 1;
}
}   // namespace ns_MenuTopicManager_IsCraftingMenuOpen

// @f4 0x140ca3080  game/dialogue/MenuTopic.cpp:652
namespace ns_MenuTopicManager_ResetLookTimer {
struct MenuTopicManager
{
    void MenuTopicManager_ResetLookTimer();

    uint8_t unk00[0x28];
    uint32_t fReLookTimer; // 0x28
};

// Sets the field at 0x28 to 0xc0000000.
void MenuTopicManager::MenuTopicManager_ResetLookTimer()
{
    fReLookTimer = 0xc0000000;
}
}   // namespace ns_MenuTopicManager_ResetLookTimer

// @f4 0x140ca30c0  game/dialogue/MenuTopic.cpp:100
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; int f028;
    float value;
};

// src: reasoned - field accessor at offset 0x2c
void MenuTopicManager_SetOutofDialogueMenuTimer(Self* self, float value)
{
    self->value = value;
}

// @f4 0x140ca30d0  game/dialogue/MenuTopic.cpp:95


extern float appTimer_fDelta;

void MenuTopicManager::UpdateOutofDialogueMenuTimer()
{
	float v0 = fNotInMenuTimer - appTimer_fDelta;
	fNotInMenuTimer = v0;
}

// @f4 0x140ca30f0  game/dialogue/MenuTopic.cpp:336
// Does nothing (an empty override or callback).
void MenuTopicManager_StartCamera()
{
}

// @f4 0x140ca3100  game/dialogue/MenuTopic.cpp:342
// Does nothing (an empty override or callback).
void MenuTopicManager_StopCamera()
{
}

// @f4 0x140ca3110  game/dialogue/MenuTopic.cpp:564
namespace ns_MenuTopicManager_GetActorIsInDialogue {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);

struct MenuTopicManager {
    uint8_t unk00[0x14];
};

extern "C" void* MenuTopicManager_GetActorIsInDialogue(MenuTopicManager* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&self->unk00[0x14], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace ns_MenuTopicManager_GetActorIsInDialogue

// @f4 0x140ca3e90  game/dialogue/MenuTopic.cpp:233
namespace ns_MenuTopicManager_SetLastSpeaker {
char* TESObjectREFR_GetHandle(char*, uint64_t*);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MenuTopicManager_SetLastSpeaker(char* self, char* apActor)
{
    uint64_t out1;
    if (apActor != 0) {
        char* result2 = TESObjectREFR_GetHandle(apActor, &out1);
        uint32_t value3 = *reinterpret_cast<uint32_t*>(result2);
        *reinterpret_cast<uint32_t*>((self + 0x18)) = value3;
        return;
    }
    uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>((self + 0x18)) = value1;
}
}   // namespace ns_MenuTopicManager_SetLastSpeaker

// @f4 0x140ca3ed0  game/dialogue/MenuTopic.cpp:399
namespace ns_MenuTopicManager_GetSpeakerAsActor {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);

struct MenuTopicManager {
    uint8_t unk00[0x14];
};

extern "C" bool MenuTopicManager_GetSpeakerAsActor(MenuTopicManager* self, void** arpActor)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&self->unk00[0x14], &result);
    void* rax = result;
    void* rbx = nullptr;
    if (rax != nullptr) {
        if (*(reinterpret_cast<uint8_t*>(rax) + 0x1a) == 0x41) {
            rbx = rax;
        }
    }
    *arpActor = rbx;
    bool ok = (rbx != nullptr);
    if (rax != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rax) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return ok;
}
}   // namespace ns_MenuTopicManager_GetSpeakerAsActor

// @f4 0x140ca41c0  game/dialogue/MenuTopic.cpp:321
namespace ns_MenuTopicManager_ComputeCenterPoint {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);
extern "C" void* BGSScene_FindSceneCenterPoint(void* self, void* out, uint32_t flags);
extern "C" uint32_t BGSScene_GetActorCount(void* self);

struct MenuTopicManager {
    uint8_t unk00[0x14];
    uint32_t hSpeaker;
    uint8_t unk18[0x24];
    uint32_t CenterPoint_x;
    uint32_t CenterPoint_y;
    uint32_t CenterPoint_z;
    uint32_t uiNumRefsInScene;
};

extern "C" void MenuTopicManager_ComputeCenterPoint(MenuTopicManager* self)
{
    uint32_t handle = self->hSpeaker;
    void* spspeaker = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spspeaker);
    void* ptr = spspeaker;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[0x5c])(ptr);
        if (obj != nullptr) {
            uint32_t tmp[4];
            void* v = BGSScene_FindSceneCenterPoint(obj, tmp, 0);
            self->CenterPoint_x = *reinterpret_cast<uint32_t*>(v);
            self->CenterPoint_y = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 4);
            self->CenterPoint_z = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(v) + 8);
            self->uiNumRefsInScene = BGSScene_GetActorCount(obj);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
}
}   // namespace ns_MenuTopicManager_ComputeCenterPoint

// @f4 0x140ca4270  game/dialogue/MenuTopic.cpp:104
namespace ns_MenuTopicManager_SaveGame {
// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: PC_PDB_2019 (NiPoint3)
struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: reasoned name (saves the form ID of the reference behind a handle)
inline void SaveRef(BGSSaveGameBuffer* buffer, const ObjectRefHandle& handle)
{
    RefPointer ref = LookupRef(handle);
    buffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefCount();
}

class BSTSmartPointerIntrusiveRefCount;



// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pointer;
};

// src: PC_PDB_2019 (MenuTopicManager)
class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ObjectRefHandle hSpeaker;                           // 14
    ObjectRefHandle hLastSpeaker;                       // 18
    BSTSmartPointer<BSInputEnableLayer> pInputLayer;    // 20
    float fReLookTimer;                                 // 28
    float fNotInMenuTimer;                              // 2c
    float fRestartMenuOnFocus;                          // 30
    float fMenuStart;                                   // 34
    float fButtonShowTimer;                             // 38
    NiPoint3 CenterPoint;                               // 3c
    uint32_t uiNumRefsInScene;                          // 48
    bool bMenuOpen;                                     // 4c
    bool bShutMenu;                                     // 4d
    bool bCanSkip;                                      // 4e
    bool bShuttingDown;                                 // 4f
    bool bMenuSlow;                                     // 50
    bool bDoneFOV;                                      // 51
    bool bLeaveMenuOpen;                                // 52
    bool bShowhelpbutton;                               // 53
    bool bNeedEnterDialogueAction;                      // 54
    bool bAllowInput;                                   // 55
    bool b3rdPersonCameraReady;                         // 56
    bool bSpeechChallengeAlwaysSucceed;                 // 57
    bool bSpeechChallengeAlwaysFail;                    // 58
    bool overSceneActor;                                // 59
    bool bForceCameraRotationonStart;                   // 5a
};

// src: PC_PDB_2019 0x140ca4270
void MenuTopicManager::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    SaveRef(apSaveGameBuffer, hLastSpeaker);
    SaveRef(apSaveGameBuffer, hSpeaker);
    apSaveGameBuffer->Write(fReLookTimer);
    apSaveGameBuffer->Write(fNotInMenuTimer);
    apSaveGameBuffer->Write(CenterPoint);
    apSaveGameBuffer->Write(uiNumRefsInScene);
    apSaveGameBuffer->Write(bMenuOpen);
    apSaveGameBuffer->Write(bShutMenu);
    apSaveGameBuffer->Write(bCanSkip);
    apSaveGameBuffer->Write(bShuttingDown);
    apSaveGameBuffer->Write(bMenuSlow);
    apSaveGameBuffer->Write(bLeaveMenuOpen);
    apSaveGameBuffer->Write(b3rdPersonCameraReady);
}
}   // namespace ns_MenuTopicManager_SaveGame

// @f4 0x140ca4510  game/dialogue/MenuTopic.cpp:122
namespace ns_MenuTopicManager_LoadGame {
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void*);};struct Point{float x,y,z;};struct MenuTopicManager{unsigned f0;unsigned f4;unsigned f8;unsigned fc;unsigned f10;unsigned f14;unsigned f18;unsigned f1c;unsigned f20;unsigned f24;unsigned f28;unsigned f2c;unsigned f30;unsigned f34;unsigned f38;Point p3c;unsigned f48;unsigned char f4c;unsigned char f4d;unsigned char f4e;unsigned char f4f;unsigned char f50;unsigned char f51;unsigned char f52;unsigned char f53;unsigned char f54;unsigned char f55;unsigned char f56;void MenuTopicManager_LoadGame(BGSLoadGameBuffer*);};
void MenuTopicManager::MenuTopicManager_LoadGame(BGSLoadGameBuffer*apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&f18);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&f14);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f28,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&p3c,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f48,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f4c,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f4d,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f4e,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f4f,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f50,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f52,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&f56,1,1);}
}   // namespace ns_MenuTopicManager_LoadGame

// @f4 0x140ca4630  game/dialogue/MenuTopic.cpp:139
#pragma push_macro("LocalBSInputEnableLayer")
#pragma push_macro("LocalBSTSmartPointerIntrusiveRefCount")
#pragma push_macro("LocalBSTSmartPointer")
#pragma push_macro("LocalMemoryManager")
#pragma push_macro("LocalMenuTopicManager")
#pragma push_macro("LocalObjectRefHandle")
namespace ns_MenuTopicManager_Revert {
// addr: 0x140ca4630
// src: Fallout dialogue menu topic manager revert (PC_PDB_2019 0x140ca4630)

#define LocalMemoryManager MemoryManager
#define LocalBSInputEnableLayer BSInputEnableLayer
#define LocalBSTSmartPointerIntrusiveRefCount BSTSmartPointerIntrusiveRefCount
#define LocalBSTSmartPointer BSTSmartPointer
#define LocalObjectRefHandle ObjectRefHandle
#define LocalMenuTopicManager MenuTopicManager

// LocalMenuTopicManager::Revert: on a game load, forgets the current and last speakers, releases the menu's input
// layer and resets the dialogue menu state.

extern unsigned int MemoryManager_Instance_uiinitFence;
class LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

class LocalMemoryManager
{
public:
    static LocalMemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern LocalMemoryManager MemoryManager_Instance_cbuffer;   // the engine heap
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state (2 = ready)


class LocalBSInputEnableLayer
{
public:
    unsigned int DecRef();

    void operator delete(void* apMemory) { LocalMemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

struct LocalBSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = LocalBSTSmartPointerIntrusiveRefCount>
class LocalBSTSmartPointer
{
public:
    void reset()
    {
        T* pOld = _ptr;
        if (pOld)
        {
            _ptr = 0;
            RefManager::Release(pOld);
        }
    }

    T* _ptr;
};

struct LocalObjectRefHandle
{
    uint32_t uiHandle;
    LocalObjectRefHandle& operator=(const LocalObjectRefHandle& o) { uiHandle = o.uiHandle; return *this; }
};

extern const LocalObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the null handle

class BGSLoadGameBuffer;

class MenuTopicManager
{
public:
    void Revert(BGSLoadGameBuffer* apBuffer);
    void ClearState()
    {
        b3rdPersonCameraReady = false; bFlag57 = false;
        bSpeechChallengeAlwaysFail = false;
        fRestartMenuOnFocus = 3.402823466e+38F;
        fMenuStart = 0;
        bShutMenu = false;
        fNotInMenuTimer = 0;
        bAllowInput = false;
        bShowhelpbutton = false;
    }

    uint8_t unk00[0x14];
    LocalObjectRefHandle hSpeaker;
    LocalObjectRefHandle hCurrentSpeaker;
    uint8_t unk1c[0x20 - 0x1c];
    LocalBSTSmartPointer<LocalBSInputEnableLayer> spInputLayer;
    uint8_t unk28[0x2c - 0x28];
    uint32_t fNotInMenuTimer;
    float fRestartMenuOnFocus;
    float fMenuStart;
    uint8_t unk38[0x4d - 0x38];
    bool bShutMenu;
    uint8_t unk4e[0x53 - 0x4e];
    bool bShowhelpbutton;
    bool bNeedEnterDialogueAction;
    bool bAllowInput;
    bool b3rdPersonCameraReady; bool bFlag57;
    bool bSpeechChallengeAlwaysFail;
};

void MenuTopicManager::Revert(BGSLoadGameBuffer*)
{
    hCurrentSpeaker = BSUntypedPointerHandle_21_5_hNull;
    hSpeaker = BSUntypedPointerHandle_21_5_hNull;
    bNeedEnterDialogueAction = false;
    spInputLayer.reset();
    ClearState();
}
}   // namespace ns_MenuTopicManager_Revert
#pragma pop_macro("LocalBSInputEnableLayer")
#pragma pop_macro("LocalBSTSmartPointerIntrusiveRefCount")
#pragma pop_macro("LocalBSTSmartPointer")
#pragma pop_macro("LocalMemoryManager")
#pragma pop_macro("LocalMenuTopicManager")
#pragma pop_macro("LocalObjectRefHandle")

// @f4 0x140ca47a0  game/dialogue/MenuTopic.cpp:227
namespace ns_MenuTopicManager_ResetInputLayer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

uint32_t BSInputEnableLayer_DecRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MenuTopicManager_ResetInputLayer(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x20));
    if (value1 != 0) {
        *reinterpret_cast<char**>((self + 0x20)) = 0;
        uint32_t result2 = BSInputEnableLayer_DecRef(value1);
        if (result2 == 0) {
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_MenuTopicManager_ResetInputLayer

// @f4 0x140ca4810  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// MenuTopic_lambda_8d1841b5_operator_call: notify the optional object, then report success.
int MenuTopic_lambda_8d1841b5_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140ca4840  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int MenuTopic_lambda_8d1841b5_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140ca4880  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MenuTopic_lambda_f4daca99_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140ca48b0  game/ai/AIProcess.h:1395
namespace ns_MenuTopic_lambda_2ed9bd8a_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MenuTopic_lambda_2ed9bd8a_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MenuTopic_lambda_2ed9bd8a_operator_call

// @f4 0x140ca48e0  game/dialogue/MenuTopic.cpp:204
namespace ns_MenuTopic_lambda_0183a108_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    const char* pData;
};

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESForm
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
    virtual const char* GetFullName() const;

    char pad8[0x14 - 8];
    uint32_t uiFormID;
};

struct SpeakerMessageFunctor
{
    TESForm** ppSpeaker;

    void operator()(BSFixedString& arsStringOut) const;
};

// src: PC_PDB_2019 0x140ca48e0
void SpeakerMessageFunctor::operator()(BSFixedString& arsStringOut) const
{
    TESForm* pSpeaker = *ppSpeaker;
    uint32_t uiFormID = pSpeaker->uiFormID;
    char acBuffer[0x100];
    FormatTextBuffer(acBuffer, sizeof(acBuffer), "%s (%08X) now dialogue speaker", pSpeaker->GetFullName(), uiFormID);
    arsStringOut = acBuffer;
}
}   // namespace ns_MenuTopic_lambda_0183a108_operator_call

// @f4 0x140ca4960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuTopic_lambda_257f5a26_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_257f5a26_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuTopic_lambda_257f5a26_operator_call

// @f4 0x140ca49e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuTopic_lambda_c1200408_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_c1200408_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuTopic_lambda_c1200408_operator_call

// @f4 0x140ca4a60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuTopic_lambda_d57f17d2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_d57f17d2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuTopic_lambda_d57f17d2_operator_call

// @f4 0x140ca4ae0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MenuTopic_lambda_5b75cdc1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_5b75cdc1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MenuTopic_lambda_5b75cdc1_operator_call

// @f4 0x140ca4b60  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool MenuTopic_lambda_58e1c74f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140ca4bf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_32d471e4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuTopic_lambda_32d471e4_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MenuTopic_lambda_32d471e4_operator_call

// @f4 0x140ca4c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_32d471e4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuTopic_lambda_32d471e4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MenuTopic_lambda_32d471e4_helper_func_cdecl

// @f4 0x140ca4cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_01d302f4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MenuTopic_lambda_01d302f4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MenuTopic_lambda_01d302f4_operator_call

// @f4 0x140ca4ce0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool MenuTopic_lambda_01d302f4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140ca4d30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_09abf3ec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuTopic_lambda_09abf3ec_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MenuTopic_lambda_09abf3ec_operator_call

// @f4 0x140ca4d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_09abf3ec_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MenuTopic_lambda_09abf3ec_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MenuTopic_lambda_09abf3ec_helper_func_cdecl

// @f4 0x140ca4de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_7cb67293_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool MenuTopic_lambda_7cb67293_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_MenuTopic_lambda_7cb67293_operator_call

// @f4 0x140ca4e00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool MenuTopic_lambda_7cb67293_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x140ca4e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_b661747a_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool MenuTopic_lambda_b661747a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_MenuTopic_lambda_b661747a_operator_call

// @f4 0x140ca4e50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MenuTopic_lambda_b661747a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool MenuTopic_lambda_b661747a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
	return true;
}
}   // namespace ns_MenuTopic_lambda_b661747a_helper_func_cdecl

// @f4 0x140ca4ea0  game/ai/AIProcess.h:1441
namespace ns_MenuTopic_lambda_ddb6fbbb_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MenuTopic_lambda_ddb6fbbb_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_MenuTopic_lambda_ddb6fbbb_operator_call

// @f4 0x140ca4ee0  game/ai/AIProcess.h:1453
namespace ns_MenuTopic_lambda_0a820ad1_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MenuTopic_lambda_0a820ad1_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_MenuTopic_lambda_0a820ad1_operator_call

// @f4 0x140ca4f20  game/ai/AIProcess.h:1441
namespace ns_MenuTopic_lambda_6061ab7a_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t MenuTopic_lambda_6061ab7a_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_MenuTopic_lambda_6061ab7a_operator_call

// @f4 0x140ca4f50  bsdevices/BSInputEnableManager.h:157
namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_0183a108 {
extern const void* const BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable[];
struct DebugNameFunctor { const void* const* vtable; void* name; };
void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, DebugNameFunctor* functor);
void ForEachWithDebugName(void* a, void* arpNewLayer, void* arFunctor) { DebugNameFunctor f; f.vtable = BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable; f.name = arFunctor; BSInputEnableManager_AllocateNewLayerImpl(a, arpNewLayer, &f); }
}   // namespace ns_BSInputEnableManager_AllocateNewLayer_lambda_0183a108

// @f4 0x140ca5050  bsdevices/BSInputEnableManager.h:148
extern "C" int BSsprintf_char_uint64(char* buffer, uint64_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" char str_s_08X_now_dialogue_speaker;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
};

struct Vtbl {
    uint8_t unk00[0x1d0];
    const char* (*getText)(void* self);
};

struct Obj {
    Vtbl* vtable;
    uint8_t unk08[0xc];
    uint32_t unk14;
};

extern "C" void BSInputEnableManager_DebugNameFunctor_lambda_0183a108_operator_call(Cls* self, void* out)
{
    Obj* obj = *reinterpret_cast<Obj**>(*reinterpret_cast<void**>(self->unk08));
    uint32_t ebx = obj->unk14;
    const char* text = obj->vtable->getText(obj);
    char buffer[0x100];
    BSsprintf_char_uint64(buffer, 0x100, &str_s_08X_now_dialogue_speaker, text, ebx);
    BSFixedString_operator_shl(out, buffer);
}

// @f4 0x140ca50c0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_dtor_lambda_0183a108(void** self, uint32_t flags) {
    *self = BSInputEnableManager_DebugNameFunctor_lambda_0183a108_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140ca5110
namespace ns_MenuTopicManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MenuTopicManager;

void MenuTopicManager_dtor(MenuTopicManager* object);  // MenuTopicManager's destructor

// src: RTTI (slot 0 of MenuTopicManager's vtable, .?AVMenuTopicManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MenuTopicManager* object, unsigned int flags)
{
    MenuTopicManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MenuTopicManager_scalar_deleting_dtor

// @f4 0x142a9aa30  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuTopic {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuTopic();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuTopic() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuTopic);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MenuTopic

// @f4 0x142a9aa60  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MenuTopic()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9aa70  bscore/bstsingleton.h:138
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

// @f4 0x142a9aac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic

// @f4 0x142a9aad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic

// @f4 0x142a9aae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic

// @f4 0x142a9aaf0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic);
}

// @f4 0x142a9ab00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic

// @f4 0x142a9ab10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic

// @f4 0x142a9ab20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MenuTopic {
extern float DEG_1_MenuTopic;
extern float real_41700000;
extern float DEG_15_MenuTopic;

void init_DEG_15_MenuTopic()
{
	DEG_15_MenuTopic = real_41700000 * DEG_1_MenuTopic;
}
}   // namespace ns_init_DEG_15_MenuTopic

// @f4 0x142a9ab40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MenuTopic;
extern float DEG_1_MenuTopic;

void init_DEG_1_MenuTopic()
{
    DEG_1_MenuTopic = DEG_TO_RAD_MenuTopic;
}

// @f4 0x142a9ab60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MenuTopic[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MenuTopic()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MenuTopic, 0);
}

// @f4 0x142a9ac90  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MenuTopic {
extern float fHk2BSScaleSC_MenuTopic;
extern float fBS2HkScaleSC_MenuTopic;

float init_bhkConvert_fBS2HkScaleSC_MenuTopic()
{
    fBS2HkScaleSC_MenuTopic = 1.0f / fHk2BSScaleSC_MenuTopic;
    return 1.0f / fHk2BSScaleSC_MenuTopic;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MenuTopic

// @f4 0x142a9acb0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuTopic {
extern float DEG_15_MenuTopic;
extern float fMaxAngleToConsiderForwardC_MenuTopic;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuTopic()
{
    fMaxAngleToConsiderForwardC_MenuTopic = DEG_15_MenuTopic;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MenuTopic

// @f4 0x142a9acd0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_MenuTopic;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuTopic;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuTopic()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MenuTopic = DEG_15_MenuTopic;
}

// @f4 0x142a9acf0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MenuTopic {
extern float DEG_1_MenuTopic;
extern float fSmallAngleS_MenuTopic;

void init_Movement_Constants_fSmallAngleS_MenuTopic()
{
    fSmallAngleS_MenuTopic = DEG_1_MenuTopic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MenuTopic

// @f4 0x142a9ad10  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MenuTopic {
extern float DEG_1_MenuTopic;
extern float fSmallAngleSpeedS_MenuTopic;

void init_Movement_Constants_fSmallAngleSpeedS_MenuTopic()
{
    fSmallAngleSpeedS_MenuTopic = DEG_1_MenuTopic;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MenuTopic

// @f4 0x142a9ad30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MenuTopic {
extern float fBS2HkScaleSC_MenuTopic;
extern float vBS2HkScaleSC_MenuTopic;
extern float vBS2HkScaleSC_m128_f32_1_MenuTopic;
extern float vBS2HkScaleSC_m128_f32_2_MenuTopic;

void init_bhkConvert_vBS2HkScaleSC_MenuTopic()
{
	vBS2HkScaleSC_MenuTopic = fBS2HkScaleSC_MenuTopic;
	vBS2HkScaleSC_m128_f32_1_MenuTopic = fBS2HkScaleSC_MenuTopic;
	vBS2HkScaleSC_m128_f32_2_MenuTopic = fBS2HkScaleSC_MenuTopic;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MenuTopic

// @f4 0x142a9ad60  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_MenuTopic;
extern float vHk2BSScaleSC_MenuTopic;
extern float vHk2BSScaleSC_m128_f32_1_MenuTopic;
extern float vHk2BSScaleSC_m128_f32_2_MenuTopic;

void init_bhkConvert_vHk2BSScaleSC_MenuTopic()
{
	vHk2BSScaleSC_MenuTopic = fHk2BSScaleSC_MenuTopic;
	vHk2BSScaleSC_m128_f32_1_MenuTopic = fHk2BSScaleSC_MenuTopic;
	vHk2BSScaleSC_m128_f32_2_MenuTopic = fHk2BSScaleSC_MenuTopic;
}

// @f4 0x142bd72a0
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

// @f4 0x142bd7300
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MenuTopic

// @f4 0x142bd7310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MenuTopic

// @f4 0x142bd7320
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_MenuTopic()
{
}

// @f4 0x142bd7330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MenuTopic

// @f4 0x142bd7340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_MenuTopic

// @f4 0x142bd7350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_MenuTopic
