// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "shared/FixedString.h"
#include "fields/DialogueCameraState.h"
#include "types/NiNode.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSCameraPath.h"
#include "types/HUDModeType.h"
#include "types/BSInputEnableLayer.h"
#include "types/BSInputEnableManager.h"
#include "types/BGSScene.h"
#include "types/TESConditionItem.h"
#include "shared/TESCondition.h"
#include "types/PlayerCamera.h"
#include "types/MouseMoveEvent.h"
#include "types/TESModel.h"
#include "types/TESImageSpaceModifiableForm.h"
#include "types/BGSBaseAlias.h"
#include "enums/BSContainer.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140838f30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueCameraState_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_3917b636_operator_call

// @f4 0x140838f80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueCameraState_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueCameraState_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueCameraState_lambda_4b841932_operator_call

// @f4 0x140838fd0  game/ai/camera/DialogueCameraState.cpp:140
namespace ns_DialogueCameraState_ctor {
extern uint8_t DialogueCameraState_vftable;
extern uint8_t bDialgoueCameraPlayShootCameras_uValue_str;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
uint8_t ThirdPersonState_ctor(uint8_t *, uint8_t *, uint32_t);

uint8_t * DialogueCameraState_ctor(uint8_t *self,uint8_t *arCamera,uint32_t auiID)
{
    uint8_t DVar1;

    ThirdPersonState_ctor(self,arCamera,auiID);
    *(uint8_t ***)self = (uint8_t **)(&DialogueCameraState_vftable);
    *(uint64_t *)(self + 0x138) = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->pCameraList = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->pCamera = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->pImagespaceMod = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialoguePlayer_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueTarget_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueSpeaker_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueListener_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialoguePrimary_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueEventCamRef_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueEventCamTargetRef_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueMidLookAt_m_pObject = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->spDialogueMidGround_m_pObject = 0;
    *(uint64_t *)(self + 0x1c0) = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->pCameraPath = 0;
    *(uint64_t *)(self + 0x1d0) = 0;
    *(uint32_t *)&((fields::DialogueCameraState *)self)->fDialoguePathMaxTime = 0;
    *(uint64_t *)&((fields::DialogueCameraState *)self)->pForceCameraPath = 0;
    *(uint64_t *)(self + 0x1ec) = 0;
    ((fields::DialogueCameraState *)self)->CamRotation_x = NiPoint3_ZERO;
    ((fields::DialogueCameraState *)self)->CamRotation_y = NiPoint3_ZERO_y;
    ((fields::DialogueCameraState *)self)->CamRotation_z = NiPoint3_ZERO_z;
    ((fields::DialogueCameraState *)self)->CamTranslation_x = NiPoint3_ZERO;
    ((fields::DialogueCameraState *)self)->CamTranslation_y = NiPoint3_ZERO_y;
    ((fields::DialogueCameraState *)self)->CamTranslation_z = NiPoint3_ZERO_z;
    ((fields::DialogueCameraState *)self)->PlayerStartingPos_x = NiPoint3_ZERO;
    ((fields::DialogueCameraState *)self)->PlayerStartingPos_y = NiPoint3_ZERO_y;
    ((fields::DialogueCameraState *)self)->PlayerStartingPos_z = NiPoint3_ZERO_z;
    self[0x218] = (uint8_t)0x0;
    DVar1 = bDialgoueCameraPlayShootCameras_uValue_str;
    *(uint32_t *)(self + 0x21a) = 0x10000;
    self[0x219] = DVar1;
    return self;
}
}   // namespace ns_DialogueCameraState_ctor

// @f4 0x140839130  game/ai/camera/DialogueCameraState.cpp:145
namespace ns_DialogueCameraState_dtor {
// Vftables installed at each stage of the destructor chain.  // src: PDB 1.10.155
extern "C" const unsigned char DialogueCameraState_vftable[]; // DialogueCameraState
extern "C" const unsigned char ThirdPersonState_vftable[]; // ThirdPersonState
extern "C" const unsigned char BSInputEventUser_vftable[]; // BSInputEventUser

// DialogueCameraState::ClearData, BSFixedString::~BSFixedString.  // src: PDB 1.10.155
extern "C" void DialogueCameraState_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* self);

// Refcounted scene object: vftable at +0, refcount at +8, slot 1 deletes it.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // +8
};

// TESObjectREFR: its handle-refcount subobject lives at +0x20.  // src: PDB 1.10.155
struct ObjectWithHandleRef
{
    char pad[0x20];
    NiRefObject handleRef;
};


// Fields used by this destructor, at their real offsets.  // src: PDB 1.10.155
struct DialogueCameraState
{
    const unsigned char* __vftable;              // 0x000
    char pad008[0x0c8 - 0x008];
    BSFixedString AnimatedBoneName;              // 0x0c8
    char pad0d0[0x0e0 - 0x0d0];
    NiRefObject* spAnimatedBone;                 // 0x0e0
    char pad0e8[0x178 - 0x0e8];
    ObjectWithHandleRef* spDialoguePlayer;       // 0x178
    ObjectWithHandleRef* spDialogueTarget;       // 0x180
    ObjectWithHandleRef* spDialogueSpeaker;      // 0x188
    ObjectWithHandleRef* spDialogueListener;     // 0x190
    ObjectWithHandleRef* spDialoguePrimary;      // 0x198
    ObjectWithHandleRef* spDialogueEventCamRef;  // 0x1a0
    ObjectWithHandleRef* spDialogueEventCamTargetRef; // 0x1a8
    NiRefObject* spDialogueMidLookAt;            // 0x1b0
    NiRefObject* spDialogueMidGround;            // 0x1b8
};

// DialogueCameraState::~DialogueCameraState  // src: PDB 1.10.155
void DialogueCameraState_dtor(DialogueCameraState* self)
{
    self->__vftable = DialogueCameraState_vftable;
    DialogueCameraState_ClearData(self);

    NiRefObject* midGround = self->spDialogueMidGround;
    if (midGround != nullptr)
    {
        long remaining = _InterlockedDecrement(&midGround->m_uiRefCount);
        if (remaining == 0)
            midGround->DeleteThis();
    }

    NiRefObject* midLookAt = self->spDialogueMidLookAt;
    if (midLookAt != nullptr)
    {
        long remaining = _InterlockedDecrement(&midLookAt->m_uiRefCount);
        if (remaining == 0)
            midLookAt->DeleteThis();
    }

    ObjectWithHandleRef* eventCamTarget = self->spDialogueEventCamTargetRef;
    if (eventCamTarget != nullptr)
    {
        NiRefObject* handle = &eventCamTarget->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* eventCam = self->spDialogueEventCamRef;
    if (eventCam != nullptr)
    {
        NiRefObject* handle = &eventCam->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* primary = self->spDialoguePrimary;
    if (primary != nullptr)
    {
        NiRefObject* handle = &primary->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* listener = self->spDialogueListener;
    if (listener != nullptr)
    {
        NiRefObject* handle = &listener->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* speaker = self->spDialogueSpeaker;
    if (speaker != nullptr)
    {
        NiRefObject* handle = &speaker->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* target = self->spDialogueTarget;
    if (target != nullptr)
    {
        NiRefObject* handle = &target->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* player = self->spDialoguePlayer;
    if (player != nullptr)
    {
        NiRefObject* handle = &player->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    NiRefObject* animatedBone = self->spAnimatedBone;
    self->__vftable = ThirdPersonState_vftable;
    if (animatedBone != nullptr)
    {
        long remaining = _InterlockedDecrement(&animatedBone->m_uiRefCount);
        if (remaining == 0)
            animatedBone->DeleteThis();
    }

    BSFixedString_dtor(&self->AnimatedBoneName);
    self->__vftable = BSInputEventUser_vftable;
}
}   // namespace ns_DialogueCameraState_dtor

// @f4 0x1408392e0  game/ai/camera/DialogueCameraState.cpp:151
namespace ns_DialogueCameraState_Begin {



class ImageSpaceModifierInstance {
public:
    static void Stop(ImageSpaceModifierInstance* apInstance);
};
namespace HUDMode {
const HUDModeType& QDialogueCameraMode();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType& arHUDMode);
extern void BGSCameraShot_ResetContext();
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag);
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
extern bool BSInputEnableManager_GetLayerFromIDAlways(BSInputEnableManager* self, unsigned auiLayerID, InputLayerPtr& arpNewLayer);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager* self, InputLayerPtr& arpNewLayer, const char* asDebugName);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager* self, unsigned auiLayer, unsigned auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern InputLayerPtr spInputLayer;
extern unsigned iInputLayerID_2;

struct PlayerCamera {
    char pad[0x1a9];
    bool bUnk1a9;
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* pPlayer_2;
extern NiPoint2 NiPoint2_ZERO;

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad08[0xc0 - 8];
    NiPoint2 freeRotation;
    char padc8[0x138 - 0xc8];
};

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void Begin();
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
    int eCameraZoom;
    unsigned uiShootActionsAvailable;
    unsigned uiShootActionsPlayed;
    NiPoint3 CamRotation;
    NiPoint3 CamTranslation;
    NiPoint3 PlayerStartingPos;
    bool bPlayerControlsReenabled;
    bool bPlayOpening;
    bool bChangedSpeakerAndListener;
    bool bEnteredFrom1stP;
    bool bAllow1stP;
    bool bPlayingEventCam;
};

// src: PC_PDB_2019 0x1408392e0
void DialogueCameraState::Begin() {
    spDialoguePlayer = pPlayer_2;
    spDialogueEventCamRef = 0;
    spDialogueEventCamTargetRef = 0;
    fPlaybackTimer = 0.0f;
    fDialoguePathMaxTime = 0.0f;
    if (pImagespaceMod) {
        ImageSpaceModifierInstance::Stop((ImageSpaceModifierInstance*)pImagespaceMod);
        pImagespaceMod = 0;
    }
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->bUnk1a9 = false;
    PlayerStartingPos = pPlayer_2->GetLocationOnActor();
    freeRotation = NiPoint2_ZERO;
    BGSCameraShot_ResetContext();
    if (!bPlayOpening) {
        eDialogueCameraAction = 1;
        eDialogueNewCameraAction = 1;
    }
    memset(pLastCameraA, 0, sizeof(pLastCameraA));
    SendHUDMessage_PushHudMode(HUDMode::QDialogueCameraMode());
    DialogueMenuUtils::SetInDialogueCameraMode(true);
    if (iInputLayerID_2 != 0x7fffffff)
        BSInputEnableManager_GetLayerFromIDAlways(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, iInputLayerID_2, spInputLayer);
    else
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer, "DialogueCamera Input Layer");
    if (spInputLayer.ptr) {
        iInputLayerID_2 = spInputLayer.ptr->uiLayerID;
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer.ptr->uiLayerID, 0xd40, false, 2);
    }
}
}   // namespace ns_DialogueCameraState_Begin

// @f4 0x1408394d0  game/ai/camera/DialogueCameraState.cpp:205
namespace ns_DialogueCameraState_End {
void  DialogueMenuUtils_SetInDialogueCameraMode(void* unused);
void* HUDMode_QDialogueCameraMode();
void  SendHUDMessage_PopHudMode(void* camera);
void  BSIdleInputWatcher_ResetInputTime(void* menu);

extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;  // the dialogue menu
extern bool  bDelayClearData;  // whether the HUD may show

// src: reasoned
struct Settings
{
    uint8_t           unk000[0x360];
    uint32_t flags; // 0x360
    bool IsHidden() const { return (flags >> 1) & 1; }
};

extern Settings* pSaveLoadGame;

// src: RTTI
class DialogueCameraState
{
public:
    virtual void Unk00();
    virtual void ShouldHandleEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();
    virtual void End(); // slot 10
};

// Virtual slot 10: resets the dialogue camera, updates the menu and re-enables the HUD unless flag bit 1 is set.
void DialogueCameraState::End()
{
    DialogueMenuUtils_SetInDialogueCameraMode(NULL);
    SendHUDMessage_PopHudMode(HUDMode_QDialogueCameraMode());
    BSIdleInputWatcher_ResetInputTime(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
    if (!pSaveLoadGame->IsHidden())
    {
        bDelayClearData = true;
    }
}
}   // namespace ns_DialogueCameraState_End

// @f4 0x14083a700  game/ai/camera/DialogueCameraState.cpp:1187
namespace ns_DialogueCameraState_ShouldHandleEvent {
class DialogueCameraState;
struct InputEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

extern int UserEvents_QBack_local_static_guard;
extern int UserEvents_QForward_local_static_guard;
extern void* UserEvents_QBack_BackStr;
extern void* UserEvents_QForward_ForwardStr;
Object6* UserEvents_QLook(void*);
Object5* UserEvents_QMove(void*);
Object3* UserEvents_QStrafeLeft(void*);
Object4* UserEvents_QStrafeRight(void*);
Object7* UserEvents_QTogglePOV(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();
void atexit_UserEvents_QForward_ForwardStr();

bool DialogueCameraState_ShouldHandleEvent(DialogueCameraState* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QForward_ForwardStr)
    {
        if ((UserEvents_QBack_local_static_guard & 1) == 0)
        {
            UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QBack_BackStr, "Back");
            atexit_atonexit(atexit_UserEvents_QBack_BackStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QBack_BackStr)
        {
            Object3* result7 = UserEvents_QStrafeLeft(UserEvents_QBack_BackStr);
            Object2* result8 = apEvent->QUserEvent();
            Object7* value20 = (Object7*)result7;
            if (result8->m0 != result7->m0)
            {
                Object4* result9 = UserEvents_QStrafeRight(result7->m0);
                Object2* result10 = apEvent->QUserEvent();
                Object7* value19 = (Object7*)result9;
                if (result10->m0 != result9->m0)
                {
                    Object5* result11 = UserEvents_QMove(result9->m0);
                    Object2* result12 = apEvent->QUserEvent();
                    Object7* value18 = (Object7*)result11;
                    if (result12->m0 != result11->m0)
                    {
                        Object6* result13 = UserEvents_QLook(result11->m0);
                        Object2* result14 = apEvent->QUserEvent();
                        Object7* value17 = (Object7*)result13;
                        if (result14->m0 != result13->m0)
                        {
                            Object7* result15 = UserEvents_QTogglePOV(result13->m0);
                            Object2* result16 = apEvent->QUserEvent();
                            if (result16->m0 != result15->m0)
                            {
                                return false;
                            }
                            value17 = result15;
                        }
                        value18 = value17;
                    }
                    value19 = value18;
                }
                value20 = value19;
            }
        }
    }
    return true;
}
}   // namespace ns_DialogueCameraState_ShouldHandleEvent

// @f4 0x14083abc0  game/ai/camera/DialogueCameraState.cpp:1275
namespace ns_DialogueCameraState_HandleEvent_MouseMoveEvent {

struct DialogueCameraManager;

extern float fDialogueCameraMouseMoveExit_uValue_str;
extern DialogueCameraManager* pPlayer_2;
void PlayerCharacter_StopDialogueCamera(DialogueCameraManager* camera, bool enabled, bool forced);

struct DialogueCameraState {
    char unknown[0x218];
    bool acceptInput;

    void HandleEvent(const MouseMoveEvent* input);
    void UpdatePlayerInput();
};

void DialogueCameraState::HandleEvent(const MouseMoveEvent* apEvent)
{
    if (apEvent && acceptInput) {
        const float threshold = fDialogueCameraMouseMoveExit_uValue_str;
        if (static_cast<float>(abs(apEvent->iMouseInputX)) > threshold ||
            static_cast<float>(abs(apEvent->iMouseInputY)) > threshold) {
            PlayerCharacter_StopDialogueCamera(pPlayer_2, true, false);
        } else {
            UpdatePlayerInput();
        }
    }
}
}   // namespace ns_DialogueCameraState_HandleEvent_MouseMoveEvent

// @f4 0x14083b040  game/ai/camera/DialogueCameraState.cpp:1076
// src: reasoned name. An object with a position at +0x200.
class PositionedObject {
public:
    void DialogueCameraState_GetTranslation(NiPoint3* out) const;

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Copies the position out.
void PositionedObject::DialogueCameraState_GetTranslation(NiPoint3* out) const
{
    *out = position;
}

// @f4 0x14083b070  game/ai/camera/DialogueCameraState.cpp:1085
namespace ns_DialogueCameraState_SetCameraRotation {
// src: reasoned name. The fields this function touches.
struct DialogueCameraState {
    char unk0[0x1f4];
    float CamRotation_x;  // 1f4
    float CamRotation_y;  // 1f8
    float CamRotation_z;  // 1fc
    void SetCameraRotation(float x, float y, float z);
};

// src: reasoned name. Stores the three floats at +0x1f4.
void DialogueCameraState::SetCameraRotation(float afXRot, float afYRot, float afZRot)
{
    CamRotation_x = afXRot;
    CamRotation_y = afYRot;
    CamRotation_z = afZRot;
}
}   // namespace ns_DialogueCameraState_SetCameraRotation

// @f4 0x14083b090  game/ai/camera/DialogueCameraState.cpp:1092
// src: reasoned name. An object whose position at +0x200 is set from a point.
class PositionedTarget {
public:
    void DialogueCameraState_SetCameraTranslation(const NiPoint3& point);

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Sets the position.
void PositionedTarget::DialogueCameraState_SetCameraTranslation(const NiPoint3& point)
{
    position = point;
}

// @f4 0x14083b0c0  game/ai/camera/DialogueCameraState.cpp:1099
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x180.
struct ReferenceHolder180 {
    char unk000[0x180];
    HandleTargetReference* reference;  // 180
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void DialogueCameraState_SetCameraTarget(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}

// @f4 0x14083b110  game/ai/camera/DialogueCameraState.cpp:1129
namespace ns_DialogueCameraState_SetPlayOpening {
// src: reasoned name. The fields this function touches.
struct DialogueCameraState {
    char unk0[0x219];
    bool bPlayOpening;  // 219
    void SetPlayOpening(bool flag);
};

extern bool bDialgoueCameraPlayShootCameras_uValue_str;  // whether the flag may change

// src: reasoned name. Stores the flag at +0x219 while bDialgoueCameraPlayShootCameras_uValue_str allows it.
void DialogueCameraState::SetPlayOpening(bool abPlayOpening)
{
    if (bDialgoueCameraPlayShootCameras_uValue_str) {
        bPlayOpening = abPlayOpening;
    }
}
}   // namespace ns_DialogueCameraState_SetPlayOpening

// @f4 0x14083b130  game/ai/camera/DialogueCameraState.cpp:1137
// src: reasoned name. An object with a uint8_t field at +0x21b.
struct FieldHolder_u8_21b {
    char unk00[0x21b];
    uint8_t field;  // 21b
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetEnteredFrom1stP(FieldHolder_u8_21b* holder, uint8_t value)
{
    holder->field = value;
}

// @f4 0x14083b140  game/ai/camera/DialogueCameraState.cpp:1144
// src: reasoned name. An object with a uint8_t field at +0x21c.
struct FieldHolder_u8_21c {
    char unk00[0x21c];
    uint8_t field;  // 21c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetAllow1stP(FieldHolder_u8_21c* holder, uint8_t value)
{
    holder->field = value;
}

// @f4 0x14083b150  game/ai/camera/DialogueCameraState.cpp:1153
namespace ns_DialogueCameraState_PlayEventCamera_BSSimpleList {

class BGSCameraShot
{
public:
    char pad00[0x60];
    int eCameraAction;          // 0x60
};


class DialogueManager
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
    virtual BGSScene* GetCurrentScene();    // 0x2e0

    char pad08[0xd70 - 8];
    BGSScene* pDefaultScene;    // 0xd70
};

extern DialogueManager* pPlayer_2;

class DialogueCameraState
{
public:
    void PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    void PlayEventCamera(BGSCameraShot* apCameraShot, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    char pad00[0x1d4];
    int eDialogueNewCameraAction;   // 0x1d4

protected:
    void UpdateActorsAndAction(BGSScene* apScene);
};

// src: PC_PDB_2019 0x14083b150
void DialogueCameraState::PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    DialogueManager* pManager = pPlayer_2;
    BGSScene* pScene = pManager->GetCurrentScene() ? pManager->GetCurrentScene() : pManager->pDefaultScene;
    if (pScene)
    {
        UpdateActorsAndAction(pScene);
        for (BSSimpleList<BGSCameraShot*>* node = apCameraList; node; node = node->m_pkNext)
        {
            if (node->m_item->eCameraAction == eDialogueNewCameraAction)
            {
                PlayEventCamera(node->m_item, apLocationRef, apTargetRef);
                break;
            }
        }
    }
}
}   // namespace ns_DialogueCameraState_PlayEventCamera_BSSimpleList

// @f4 0x14083b210  game/ai/camera/DialogueCameraState.cpp:1174
namespace ns_DialogueCameraState_PlayEventCamera {
// src: PC_PDB_2019 0x14083b210
// The dialogue camera state starts playing an event camera: it takes the shot,
// remembers the location and target references it plays at, and resets the
// per-shot state.






class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    // The per-shot tuning data the shot carries.
    struct CAMERA_SHOT_DATA
    {
        int iCameraAction;      // 0x00
    };

    void FreeCamera();

    CAMERA_SHOT_DATA Data;      // 0x60
};


class ThirdPersonState
{
public:
    uint8_t aucUnk00[0x138];
};

// src: PC_PDB_2019 (DialogueCameraState)
class DialogueCameraState : public ThirdPersonState
{
public:
    void PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);

    float fCameraTimer;                                         // 0x138
    float fCameraMinTimer;                                      // 0x13C
    BSSimpleList<BGSCameraShot*>* pCameraList;                  // 0x140
    BGSCameraShot* pCamera;                                     // 0x148
    BGSCameraShot* pLastCameraA[4];                             // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;             // 0x170
    NiPointer<Actor> spDialoguePlayer;                          // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;                  // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;                 // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;                // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;                 // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;             // 0x1A0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;       // 0x1A8
    NiPointer<NiNode> spDialogueMidLookAt;                      // 0x1B0
    NiPointer<NiNode> spDialogueMidGround;                      // 0x1B8
    float fPlaybackTimer;                                       // 0x1C0
    float fNextSceneTimer;                                      // 0x1C4
    BGSCameraPath* pCameraPath;                                 // 0x1C8
    int eDialogueCameraAction;                                  // 0x1D0
    int eDialogueNewCameraAction;                               // 0x1D4
    float fDialoguePathMaxTime;                                 // 0x1D8
    BGSCameraPath* pForceCameraPath;                            // 0x1E0
    int eCameraZoom;                                            // 0x1E8
    unsigned int uiShootActionsAvailable;                       // 0x1EC
    unsigned int uiShootActionsPlayed;                          // 0x1F0
    NiPoint3 CamRotation;                                       // 0x1F4
    NiPoint3 CamTranslation;                                    // 0x200
    NiPoint3 PlayerStartingPos;                                 // 0x20C
    bool bPlayerControlsReenabled;                              // 0x218
    bool bPlayOpening;                                          // 0x219
    bool bChangedSpeakerAndListener;                            // 0x21A
    bool bEnteredFrom1stP;                                      // 0x21B
    bool bAllow1stP;                                            // 0x21C
    bool bPlayingEventCam;                                      // 0x21D
};

void DialogueCameraState::PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    spDialogueEventCamRef = apLocationRef;
    spDialogueEventCamTargetRef = apTargetRef;

    if (pCamera)
        pCamera->FreeCamera();

    pCamera = apCamera;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    pCameraPath = NULL;
    pCameraList = NULL;

    eDialogueCameraAction = eDialogueNewCameraAction = apCamera->Data.iCameraAction;
    bChangedSpeakerAndListener = false;
}
}   // namespace ns_DialogueCameraState_PlayEventCamera

// @f4 0x14083b310  game/ai/camera/DialogueCameraState.cpp:964
namespace ns_DialogueCameraState_CheckClearData {
extern unsigned char bDelayClearData;
void DialogueCameraState_ClearData();

void DialogueCameraState_CheckClearData()
{
    if (bDelayClearData != 0)
    {
        DialogueCameraState_ClearData();
        bDelayClearData = 0;
    }
}
}   // namespace ns_DialogueCameraState_CheckClearData

// @f4 0x14083b340  game/ai/camera/DialogueCameraState.cpp:1598
namespace ns_DialogueCameraState_ForceBackToLastSpeaker {
struct ParentedRecord;
char* ParentedRecord_GetRootBlock(ParentedRecord* record) throw();

struct ParentedRecord
{
    char pad00[0xa8];
    void* table;        // 0xa8
};

int TESQuest_GetFormIDAliasID(void* table, uint32_t key) throw();
void BGSScene_SetLastSpeakerID(ParentedRecord* record, uint32_t index) throw();

class Manager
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
    virtual ParentedRecord* GetCurrent();

    char pad08[0xd70 - 0x08];
    ParentedRecord* fallback;     // 0xd70
};

void BGSScene_SetLastTarget(ParentedRecord* record, Manager* manager) throw();

extern Manager* pPlayer_2;

struct Target
{
    char pad000[0x13c];
    uint32_t value;         // 0x13c
    char pad140[0x21a - 0x140];
    uint8_t dirty;          // 0x21a
};


void DialogueCameraState_ForceBackToLastSpeaker(Target* self, uint32_t aiFormID) throw()
{
    Manager* manager = pPlayer_2;
    ParentedRecord* record;
    if (manager->GetCurrent())
        record = manager->GetCurrent();
    else
        record = manager->fallback;
    if (record) {
        uint32_t id = (uint32_t)-1;
        if (aiFormID)
            id = TESQuest_GetFormIDAliasID(record->table, aiFormID);
        if (id == (uint32_t)-1)
            BGSScene_SetLastSpeakerID(record, **(uint32_t**)ParentedRecord_GetRootBlock(record));
        else
            BGSScene_SetLastSpeakerID(record, id);
        BGSScene_SetLastTarget(record, pPlayer_2);
    }
    self->value = 0;
    self->dirty = 1;
}
}   // namespace ns_DialogueCameraState_ForceBackToLastSpeaker

// @f4 0x14083b3f0  game/ai/camera/DialogueCameraState.cpp:1629
namespace ns_DialogueCameraState_SaveGame {
class DialogueCameraState;
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct ThirdPersonState;

// Callees
void ThirdPersonState_SaveGame(ThirdPersonState *pState, BGSSaveGameBuffer *pBuffer);  // ThirdPersonState::SaveGame
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *pBuffer, unsigned int newPosition);   // BGSSaveGameBuffer::ExpandBuffer

// Globals
extern unsigned int iInputLayerID_2;  // anonymous namespace::iInputLayerID

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer {
    char pad_0[8];              // +0x00
    void *pBuffer;              // +0x08
    unsigned int iBufferSize;   // +0x10
    unsigned int iBufferPosition; // +0x14
};

// DialogueCameraState::SaveGame  // src: PDB 1.10.155
void __fastcall DialogueCameraState_SaveGame(DialogueCameraState* pDialogueCameraState, BGSSaveGameBuffer *apSaveGameBuffer)
{
    ThirdPersonState_SaveGame((ThirdPersonState *)pDialogueCameraState, apSaveGameBuffer);

    unsigned int iInputLayerID = iInputLayerID_2;
    unsigned int newPosition = apSaveGameBuffer->iBufferPosition + 4;

    if (newPosition > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    }

    ((unsigned int *)((char *)apSaveGameBuffer->pBuffer + apSaveGameBuffer->iBufferPosition))[0] = iInputLayerID;
    apSaveGameBuffer->iBufferPosition = newPosition;
}
}   // namespace ns_DialogueCameraState_SaveGame

// @f4 0x14083b450  game/ai/camera/DialogueCameraState.cpp:1637
namespace ns_DialogueCameraState_LoadGame {
extern "C" void ThirdPersonState_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* a, uint32_t b, uint32_t c);
extern "C" char iInputLayerID_2;

struct Cls {
    void* vtable;
};

extern "C" void DialogueCameraState_LoadGame(Cls* self, Cls* apLoadGameBuffer)
{
    ThirdPersonState_LoadGame(self);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<BGSLoadFormBuffer*>(apLoadGameBuffer)->GetVersion();
    if (result >= 0x26) {
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iInputLayerID_2, 4, 4);
    }
}
}   // namespace ns_DialogueCameraState_LoadGame

// @f4 0x14083b4a0  game/ai/camera/DialogueCameraState.cpp:1646
// src: reasoned name. An object torn down in two steps.
class TwoStepObject {
public:
    void ThirdPersonState_Revert();  // first step
    void DialogueCameraState_ClearData();  // second step
    void DialogueCameraState_Revert();
};

// Runs both steps.
void TwoStepObject::DialogueCameraState_Revert()
{
    ThirdPersonState_Revert();
    DialogueCameraState_ClearData();
}

// @f4 0x14083b4d0  game/ai/camera/DialogueCameraState.cpp:1309
namespace ns_DialogueCameraState_SetCameraLocationAndTarget {
class TESObjectREFR;
struct ReferenceMethods {
  void *referenceMethods[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formState[0x12];
  unsigned char formType;
  Actor *asActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
enum BodyPart { Torso, Head1, Eye, LookAt, FlyGrab, Head2 };
extern NiAVObject *ActorUtils_GetBodyPart3D_Actor(const Actor &arActor, const BodyPart &arePart,
                                 bool abCheckFirst, bool abTarget);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene,
                                 const BSFixedString &aName,
                                 bool bTestScenegraph, bool abDefer);
extern BSFixedString FixedStrings_strLookAtNode;
class BGSCameraShot {
public:
  char shotForm[0x64];
  int locationMode, targetMode;
};
extern void BGSCameraShot_SetCameraLocation(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraLocationRef(BGSCameraShot *, TESObjectREFR *);
extern void BGSCameraShot_SetCameraTarget(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraTargetRef(BGSCameraShot *, TESObjectREFR *);
class DialogueCameraState {
protected:
  void SetCameraLocationAndTarget(BGSCameraShot *, TESObjectREFR *,
                                  TESObjectREFR *);
};
// src: PC_PDB_2019 0x14083b4d0
void DialogueCameraState::SetCameraLocationAndTarget(
    BGSCameraShot *apCamera, TESObjectREFR *apLocationRef,
    TESObjectREFR *apTargetRef) {
  NiAVObject *location =
      apLocationRef ? apLocationRef->methods->get3D(apLocationRef, false) : 0;
  NiAVObject *locationTorso = 0, *locationHead = 0;
  if (location && apLocationRef) {
    Actor *actor = apLocationRef->asActor();
    if (actor) {
      locationTorso = ActorUtils_GetBodyPart3D_Actor(*actor, Torso, false, true);
      locationHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head1, false, true);
    }
  }
  NiAVObject *target =
      apTargetRef ? apTargetRef->methods->get3D(apTargetRef, false) : 0;
  NiAVObject *targetTorso = 0, *targetHead = 0;
  if (target) {
    Actor *actor = apTargetRef ? apTargetRef->asActor() : 0;
    if (actor) {
      targetTorso = ActorUtils_GetBodyPart3D_Actor(*actor, Torso, false, true);
      targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head1, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Eye, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head2, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, LookAt, false, true);
      if (!targetHead)
        targetHead = targetTorso;
    } else {
      targetHead = targetTorso =
          BSUtilities_GetObjectByName(target, FixedStrings_strLookAtNode, true, true);
    }
  }
  switch (apCamera->locationMode) {
  case 0:
    if (locationTorso)
      BGSCameraShot_SetCameraLocation(apCamera, locationTorso);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetTorso)
      BGSCameraShot_SetCameraLocation(apCamera, targetTorso);
    else if (target)
      BGSCameraShot_SetCameraLocation(apCamera, target);
    else if (locationHead)
      BGSCameraShot_SetCameraLocation(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  }
  switch (apCamera->targetMode) {
  case 0:
    if (locationHead)
      BGSCameraShot_SetCameraTarget(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraTarget(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetHead)
      BGSCameraShot_SetCameraTarget(apCamera, targetHead);
    else if (target)
      BGSCameraShot_SetCameraTarget(apCamera, target);
    else if (apTargetRef)
      BGSCameraShot_SetCameraTargetRef(apCamera, apTargetRef);
    else
      BGSCameraShot_SetCameraTargetRef(apCamera, apLocationRef);
    break;
  }
}
}   // namespace ns_DialogueCameraState_SetCameraLocationAndTarget

// @f4 0x14083b800  game/ai/camera/DialogueCameraState.cpp:735
namespace ns_DialogueCameraState_UseNextCamera {


enum CAMERA_SHOT_DATA : int32_t {};

class BGSCameraShot {
public:
    bool IsInitialized() const;
    void FreeCamera();

    enum FlagBit {
        kForceFirstPerson = 3
    };

    uint8_t formFields[0x60];
    CAMERA_SHOT_DATA action;
    uint8_t shotFields[0x8];
    uint32_t flags;
    uint8_t timingFields[0x10];
    float minimumDuration;
    uint8_t cameraFields[0x1c];
    TESCondition conditions;
};

typedef BSSimpleList<BGSCameraShot*> CameraShotList;

class BGSCameraPath {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* subject, TESObjectREFR* target);

    uint8_t formFields[0x20];
    TESCondition conditions;
    CameraShotList shots;
};


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BGSCameraPath* FailSafeCameraPath_DO_pForm;
extern bool btryFailSafe;

class DialogueCameraState {
protected:
    bool UseNextCamera();
    bool FindNewCameraList();

private:
    void ClearCameraPathFields()
    {
        currentShot = nullptr;
        shotTimeRemaining = 0.0f;
        minimumTimeRemaining = 0.0f;
        cameraPath = nullptr;
        cameraList = nullptr;
    }

    uint8_t thirdPersonState[0x138];
    float shotTimeRemaining;
    float minimumTimeRemaining;
    CameraShotList* cameraList;
    BGSCameraShot* currentShot;
    BGSCameraShot* previousShots[4];
    uint8_t cameraTargetFields[0x10];
    TESObjectREFR* conditionTarget;
    uint8_t participantFields[0x10];
    TESObjectREFR* conditionSubject;
    uint8_t dialogueFields[0x28];
    BGSCameraPath* cameraPath;
    CAMERA_SHOT_DATA previousAction;
    CAMERA_SHOT_DATA action;
};

// src: shared symbol map
bool DialogueCameraState::UseNextCamera()
{
    const TESCondition* pathConditions = cameraPath ? &cameraPath->conditions : nullptr;
    if (pathConditions && !pathConditions->IsTrue(conditionSubject, conditionTarget)) {
        FindNewCameraList();
    }

    CameraShotList* head = cameraList;
    const CAMERA_SHOT_DATA shotAction = action;
    BGSCameraShot* lastShot = previousShots[shotAction];
    CameraShotList* entry = head;
    BGSCameraShot* nextShot = nullptr;
    bool switched = false;
    if (lastShot) {
        while (entry) {
            if (entry->m_item == lastShot) {
                entry = entry->m_pkNext;
                if (!entry) {
                    entry = head->m_pkNext;
                }
                if (entry) {
                    nextShot = entry->m_item;
                    if (nextShot && nextShot->action > shotAction) {
                        nextShot = nullptr;
                        entry = head;
                    }
                }
                goto skipUnavailableShots;
            }
            entry = entry->m_pkNext;
        }
        currentShot = nullptr;
    }

skipUnavailableShots:
    while (entry && nextShot &&
           (nextShot->action != action || !nextShot->conditions.IsTrue(conditionSubject, conditionTarget))) {
        entry = entry->m_pkNext;
        if (entry) {
            nextShot = entry->m_item;
        } else {
            entry = cameraList;
            nextShot = nullptr;
        }
    }

    if (!entry) {
        entry = cameraList;
    }
    if (entry) {
        BGSCameraShot* selectedShot;
        do {
            selectedShot = entry->m_item;
            if (selectedShot && selectedShot->action == action &&
                selectedShot->conditions.IsTrue(conditionSubject, conditionTarget)) {
                break;
            }
            entry = entry->m_pkNext;
            selectedShot = nullptr;
        } while (entry);

        if (selectedShot || (nextShot && nextShot->action == action)) {
            if (currentShot) {
                currentShot->FreeCamera();
                currentShot = nullptr;
            }
            currentShot = selectedShot ? selectedShot : nextShot;
            if (currentShot) {
                if (currentShot->minimumDuration > minimumTimeRemaining) {
                    minimumTimeRemaining = currentShot->minimumDuration;
                }
                const uint8_t shotFlags = static_cast<uint8_t>(currentShot->flags >> BGSCameraShot::kForceFirstPerson);
                if (shotFlags & 1) {
                    BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force1stPerson();
                }
            }
            switched = true;
        }
    } else if (currentShot && !currentShot->IsInitialized()) {
        currentShot->FreeCamera();
        currentShot = nullptr;
    }

    if (!currentShot || currentShot->action != action) {
        BGSCameraPath* defaultPath = FailSafeCameraPath_DO_pForm;
        BGSCameraPath* savedPath = cameraPath;
        CameraShotList* savedList = cameraList;
        if (currentShot) {
            currentShot->FreeCamera();
        }
        if (btryFailSafe) {
            ClearCameraPathFields();
            if (!defaultPath) {
                goto rememberShot;
            }
            TESObjectREFR* target = conditionTarget;
            TESObjectREFR* subject = conditionSubject;
            btryFailSafe = false;
            cameraPath = defaultPath->GetCameraPathToPlay(subject, target);
            cameraList = &cameraPath->shots;
            if (UseNextCamera()) {
                currentShot->FreeCamera();
                cameraPath = savedPath;
                cameraList = savedList;
                switched = true;
            }
            btryFailSafe = true;
        } else {
            ClearCameraPathFields();
        }
    }

rememberShot:
    previousShots[action] = currentShot;
    return switched;
}
}   // namespace ns_DialogueCameraState_UseNextCamera

// @f4 0x14083bb00  game/ai/camera/DialogueCameraState.cpp:911
namespace ns_DialogueCameraState_FindNewCameraList {


// src: reasoned name for the path's embedded camera-shot list
class BGSCameraPath {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Conditions_pHead;

public:
    BSSimpleList<BGSCameraShot*> cameraShots;
};

// src: PC_PDB_2019 0x1404a21f0
class BGSCameraPathManager {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* primary, TESObjectREFR* target, float& maxTime);
};


// src: reasoned name for the player object consulted before switching the camera
class PlayerCharacter {
public:
    virtual void Unk_000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_028();
    virtual void Unk_030();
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
    virtual void Unk_190();
    virtual void Unk_198();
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
    virtual void Unk_260();
    virtual void Unk_268();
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
    virtual void Unk_380();
    virtual void Unk_388();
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
    virtual void Unk_458();
    virtual void Unk_460();
    virtual void GetFullyLoaded3D();
    virtual bool Is3rdPersonVisible();
};

extern "C" BGSCameraPathManager* pCameraPathManager;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PC_PDB_2019 0x14083bb00
class ThirdPersonState {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t rCamera;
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t AnimatedBoneName_pData;
    uint64_t p3rdPersonCameraObj;
    uint64_t p3rdPersonFOVControl;
    uint64_t spAnimatedBone_m_pObject;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};

// src: PC_PDB_2019 0x14083bb00
class DialogueCameraState : public ThirdPersonState {
protected:
    bool FindNewCameraList();

private:
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
};

// src: PC_PDB_2019 0x14083bb00
bool DialogueCameraState::FindNewCameraList()
{
    if (pForceCameraPath) {
        pCameraPath = pForceCameraPath;
    } else {
        pCameraPath = pCameraPathManager->GetCameraPathToPlay(spDialoguePrimary, spDialogueTarget, fDialoguePathMaxTime);
    }

    if (!pCameraPath && !pPlayer_2->Is3rdPersonVisible()) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force3rdPerson();
    }

    if (pCameraPath) {
        pCameraList = &pCameraPath->cameraShots;
    } else {
        pCameraList = nullptr;
    }
    return pCameraList != nullptr;
}
}   // namespace ns_DialogueCameraState_FindNewCameraList

// @f4 0x14083be80  game/ai/camera/DialogueCameraState.cpp:947
namespace ns_DialogueCameraState_ClearCurrentCamera {
class ReleasedTarget;

// src: reasoned name. An object with a target at +0x148 and the fields cleared with it.
class BGSCameraPath;
struct DialogueCameraState {
    char unk000[0x138];
    void* targetData;          // 138
    void* pCameraList;         // 140
    ReleasedTarget* pCamera;    // 148
    char unk150[0x78];
    BGSCameraPath* pCameraPath;        // 1C8
    void ClearCurrentCamera(bool full);
};

void BGSCameraShot_FreeCamera(ReleasedTarget* target);  // lets the target go

// src: reasoned name. Lets the target go and clears it with its data; a full reset also clears the extra fields.
void DialogueCameraState::ClearCurrentCamera(bool abAlsoClearPath)
{
    if (pCamera) {
        BGSCameraShot_FreeCamera(pCamera);
    }
    pCamera = 0;
    targetData = 0;
    if (abAlsoClearPath) {
        pCameraPath = 0;
        pCameraList = 0;
    }
}
}   // namespace ns_DialogueCameraState_ClearCurrentCamera

// @f4 0x14083bee0  game/ai/camera/DialogueCameraState.cpp:974
namespace ns_DialogueCameraState_ClearData {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void deleteThis();
  long m_uiRefCount;
  void retain() { _InterlockedIncrement(&m_uiRefCount); }
  long release() {
    const long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!remaining)
      deleteThis();
    return remaining;
  }
};
struct HandleRef : NiRefObject {
  void release() {
    if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
      deleteThis();
  }
};
struct CameraTarget {
  unsigned char form[32];
  HandleRef handle;
  void retain() { handle.retain(); }
  void release() { handle.release(); }
};
template <class T> struct CameraPointer {
  T *ptr;
  void set(T *value) {
    T *previous = ptr;
    if (previous != value) {
      if (value)
        value->retain();
      ptr = value;
      if (previous)
        previous->release();
    }
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct DialogueCameraState {
  void DialogueCameraState_ClearData();
  char cameraState[0x138];
  void *previousTarget, *currentTarget, *activeShot;
  char shotState[0x20];
  ImageSpaceModifierInstanceForm* animation;
  CameraPointer<CameraTarget> actors[6];
  TESObjectREFR* scene;
  CameraPointer<NiRefObject> nodes[2];
  void *focus, *target, *subject, *transition, *speaker;
  unsigned shotIndex;
  float time, duration;
  NiPoint3 from, to;
  char tracking[12];
  bool active, enabled, pending;
  char modes[2];
  bool transitioning;
};
struct PlayerCamera {
  char state[0x1a9];
  bool refresh;
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void *spInputLayer;
extern int MemoryManager_Instance_uiinitFence, iInputLayerID_2;
extern bool bPlayerInputThisFrame, bDialgoueCameraPlayShootCameras_uValue_str;
extern float fPlayerControlsTimer;
struct MemoryManager {
  void UpdateInitState(int *);
  void Deallocate(void *, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void BGSCameraShot_FreeCamera(void *);
extern int BSInputEnableLayer_DecRef(void *);
extern void ImageSpaceModifierInstance_Stop(void *);
void DialogueCameraState::DialogueCameraState_ClearData() {
  this->speaker = 0;
  this->subject = 0;
  if (this->activeShot)
    BGSCameraShot_FreeCamera(this->activeShot);
  this->actors[0].set(0);
  this->actors[1].set(0);
  this->actors[2].set(0);
  this->actors[3].set(0);
  this->actors[4].set(0);
  this->actors[5].set(0);
  this->nodes[0].set(0);
  this->nodes[1].set(0);
  this->target = 0;
  this->currentTarget = 0;
  this->activeShot = 0;
  this->previousTarget = 0;
  this->focus = 0;
  this->from = NiPoint3_ZERO;
  this->to = NiPoint3_ZERO;
  void *shot = spInputLayer;
  if (shot) {
    spInputLayer = 0;
    if (!BSInputEnableLayer_DecRef(shot)) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(shot, false);
    }
  }
  iInputLayerID_2 = 0x7fffffff;
  bPlayerInputThisFrame = false;
  fPlayerControlsTimer = 0;
  if (this->animation) {
    ImageSpaceModifierInstance_Stop(this->animation);
    this->animation = 0;
  }
  this->time = 0;
  this->duration = 0;
  this->active = false;
  this->enabled = bDialgoueCameraPlayShootCameras_uValue_str;
  this->pending = false;
  this->transitioning = false;
  BSTSingletonSDMBase_pinstanceS_PlayerCamera->refresh = true;
}
}   // namespace ns_DialogueCameraState_ClearData

// @f4 0x14083c1c0  game/ai/camera/DialogueCameraState.cpp:1027
struct Node { char pad[0x24]; uint32_t flags; };
struct Inner { char pad[0x58]; void* handle; };

struct Owner {
    char pad0[0x148];
    Inner* inner;
    char pad1[0x170 - 0x150];
    Node* node;

    void DialogueCameraState_StartCameraImagespaceMod(void* arg);
};


extern float fVATSImageSpaceTransitionTime_uValue_str;

void ImageSpaceModifierInstanceForm_StartTransition(Node* node, void* handle, float a, float b, void* arg);
Node* ImageSpaceModifierInstanceForm_Trigger(void* handle, float a, void* arg);

static Node* CreateNode(void* handle, void* arg)
{
    return ImageSpaceModifierInstanceForm_Trigger(handle, 1.0f, arg);
}
void Owner::DialogueCameraState_StartCameraImagespaceMod(void* arg)
{
    if (node) {
        ImageSpaceModifierInstanceForm_StartTransition(node, inner->handle, fVATSImageSpaceTransitionTime_uValue_str, 1.0f, arg);
    } else {
        node = CreateNode(inner->handle, arg);
        if (node)
            node->flags |= 1;
    }
}

// @f4 0x14083c380  game/ai/camera/DialogueCameraState.cpp:1290
namespace ns_DialogueCameraState_UpdatePlayerInput {

// src: reasoned name
struct Actor {
    unsigned char pad00[0xc0];
    float pitch;      // 0xc0
    float yaw;        // 0xc4
    unsigned char padC8[0x20c - 0xc8];
    float x;          // 0x20c
    float y;          // 0x210
    float z;          // 0x214
};

extern "C" NiPoint3* Actor_GetLocationOnActor(void* apObject);
extern "C" void PlayerCharacter_StopDialogueCamera(void* apObject, bool aFirst, bool aSecond);
extern "C" void* pPlayer_2;
extern "C" unsigned char bPlayerInputThisFrame;
extern float fDialogueCameraPlayerPosDeltaExit_uValue_str;
extern float fDialogueCameraPlayerRotDeltaExit_uValue_str;
extern float DEG_TO_RAD_DialogueCameraState;

// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// src: reasoned name
void DialogueCameraState_UpdatePlayerInput(Actor* self)
{
    NiPoint3* pTarget = Actor_GetLocationOnActor(pPlayer_2);
    float dx = self->x - pTarget->x;
    float dy = self->y - pTarget->y;
    float dz = self->z - pTarget->z;
    float limit = fDialogueCameraPlayerPosDeltaExit_uValue_str * fDialogueCameraPlayerPosDeltaExit_uValue_str;

    if (dx * dx + dy * dy + dz * dz > limit)
        PlayerCharacter_StopDialogueCamera(pPlayer_2, false, false);

    float angle = DEG_TO_RAD_DialogueCameraState * fDialogueCameraPlayerRotDeltaExit_uValue_str;
    if (Abs(self->yaw) > angle || Abs(self->pitch) > angle)
        PlayerCharacter_StopDialogueCamera(pPlayer_2, bPlayerInputThisFrame == 0, false);
}
}   // namespace ns_DialogueCameraState_UpdatePlayerInput

// @f4 0x14083ce70  game/ai/AIProcess.h:1380
namespace ns_DialogueCameraState_lambda_e5903311_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DialogueCameraState_lambda_e5903311_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_DialogueCameraState_lambda_e5903311_operator_call

// @f4 0x14083cea0  game/ai/AIProcess.h:1395
namespace ns_DialogueCameraState_lambda_c6182fc8_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DialogueCameraState_lambda_c6182fc8_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_DialogueCameraState_lambda_c6182fc8_operator_call

// @f4 0x14083cec0  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t DialogueCameraState_lambda_d4b35411_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::DialogueCameraState_lambda_d4b35411_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x14083cef0  shared/tesforms/character/BGSBaseAlias.h:166

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t DialogueCameraState_lambda_d4b35411_helper_func_cdecl(BGSBaseAlias* object)
{
    if (object) {
        object->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x14083cf30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueCameraState_lambda_254be112_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_254be112_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_254be112_operator_call

// @f4 0x14083cfb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueCameraState_lambda_1daed4a8_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_1daed4a8_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_1daed4a8_operator_call

// @f4 0x14083d060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueCameraState_lambda_18948491_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool DialogueCameraState_lambda_18948491_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_18948491_operator_call

// @f4 0x14083d080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueCameraState_lambda_18948491_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool DialogueCameraState_lambda_18948491_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_18948491_helper_func_cdecl

// @f4 0x14083d0d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueCameraState_lambda_6ba8fdd5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueCameraState_lambda_6ba8fdd5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueCameraState_lambda_6ba8fdd5_operator_call

// @f4 0x14083d120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl {
// DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(a_object);
        state = a_object->stateFlags;
    }
}

bool DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl(StatefulObject** aHandle)
{
    QueueIfPending(*aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl

// @f4 0x14083d1e0  game/ai/AIProcess.h:1441
namespace ns_DialogueCameraState_lambda_aa89d414_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int DialogueCameraState_lambda_aa89d414_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_DialogueCameraState_lambda_aa89d414_operator_call

// @f4 0x14083d220  game/ai/AIProcess.h:1453
namespace ns_DialogueCameraState_lambda_ff38ce62_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t DialogueCameraState_lambda_ff38ce62_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_DialogueCameraState_lambda_ff38ce62_operator_call

// @f4 0x14083d260  game/ai/AIProcess.h:1441
namespace ns_DialogueCameraState_lambda_85c25bac_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int DialogueCameraState_lambda_85c25bac_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_DialogueCameraState_lambda_85c25bac_operator_call

// @f4 0x14083d2a0  game/ai/camera/ThirdPersonState.h:28
namespace ns_ThirdPersonState_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* ThirdPersonState_vftable;
extern "C" void* BSInputEventUser_vftable;

struct NiAVObject {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState {
    void* vtable;
    uint8_t unk08[0xC0];
    void* AnimatedBoneName_pData;
    uint8_t unkD0[0x10];
    NiAVObject* spAnimatedBone_m_pObject;
};

extern "C" void ThirdPersonState_dtor(ThirdPersonState* self)
{
    self->vtable = &ThirdPersonState_vftable;
    NiAVObject* ref = self->spAnimatedBone_m_pObject;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(NiAVObject*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_ThirdPersonState_dtor

// @f4 0x14083d2f0  bsmain/bspointerhandlesmartpointer.h:94
namespace ns_BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer {
class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    NiRefObject counted;  // 0x20
};

struct Ref
{
    Ref* BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer(Ref* source);

    Target* ptr;
};

Ref* Ref::BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer(Ref* aPtr)
{
    Target* newObj = aPtr->ptr;
    Target* old = ptr;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->counted.refCount);
        ptr = newObj;
        if (old)
        {
            NiRefObject* c = &old->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    return this;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer

// @f4 0x14083d340
namespace ns_DialogueCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_DialogueCameraState_scalar_deleting_dtor

// @f4 0x14083d3a0
namespace ns_ThirdPersonState_scalar_deleting_dtor {
struct ThirdPersonState;
struct NiAVObject;

struct ThirdPersonState
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    NiAVObject* spAnimatedBone; // +0xe0
};

struct NiAVObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ThirdPersonState_scalar_deleting_dtor(ThirdPersonState* apArg1, int apArg2)
{
    apArg1->m0 = ThirdPersonState_vftable;
    if (apArg1->spAnimatedBone != 0)
    {
        NiAVObject* value = apArg1->spAnimatedBone;
        if (_InterlockedDecrement((long*)&apArg1->spAnimatedBone->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->mc8);
    apArg1->m0 = BSInputEventUser_vftable;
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
}   // namespace ns_ThirdPersonState_scalar_deleting_dtor

// @f4 0x14083d480  bsdevices/UserEventDefines.h:105
namespace ns_UserEvents_QBack {
extern int UserEvents_QBack_local_static_guard;
extern unsigned char UserEvents_QBack_BackStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();

void* UserEvents_QBack()
{
    if ((UserEvents_QBack_local_static_guard & 1) == 0)
    {
        UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QBack_BackStr, "Back");
        atexit_atonexit(atexit_UserEvents_QBack_BackStr);
    }
    return UserEvents_QBack_BackStr;
}
}   // namespace ns_UserEvents_QBack

// @f4 0x14083d4f0  bsdevices/UserEventDefines.h:124
namespace ns_UserEvents_QForward {
extern int UserEvents_QForward_local_static_guard;
extern unsigned char UserEvents_QForward_ForwardStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QForward_ForwardStr();

void* UserEvents_QForward()
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    return UserEvents_QForward_ForwardStr;
}
}   // namespace ns_UserEvents_QForward

// @f4 0x14083d5a0  bsdevices/UserEventDefines.h:130

extern FixedString UserEvents_QLook_LookStr;
extern uint32_t UserEvents_QLook_local_static_guard;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_UserEvents_QLook_LookStr();

const FixedString* UserEvents_QLook()
{
    if ((UserEvents_QLook_local_static_guard & 1) == 0)
    {
        UserEvents_QLook_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QLook_LookStr, "Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    return &UserEvents_QLook_LookStr;
}

// @f4 0x14083d630  bsdevices/UserEventDefines.h:136
namespace ns_UserEvents_QMove {
extern int UserEvents_QMove_local_static_guard;
extern unsigned char UserEvents_QMove_MoveStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMove_MoveStr();

void* UserEvents_QMove()
{
    if ((UserEvents_QMove_local_static_guard & 1) == 0)
    {
        UserEvents_QMove_local_static_guard = UserEvents_QMove_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMove_MoveStr, "Move");
        atexit_atonexit(atexit_UserEvents_QMove_MoveStr);
    }
    return UserEvents_QMove_MoveStr;
}
}   // namespace ns_UserEvents_QMove

// @f4 0x14083d6b0  bsdevices/UserEventDefines.h:207
namespace ns_UserEvents_QStrafeLeft {
extern int UserEvents_QStrafeLeft_local_static_guard;
extern unsigned char UserEvents_QStrafeLeft_StrafeLeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeLeft_StrafeLeftStr();

void* UserEvents_QStrafeLeft()
{
    if ((UserEvents_QStrafeLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeLeft_local_static_guard = UserEvents_QStrafeLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeLeft_StrafeLeftStr, "StrafeLeft");
        atexit_atonexit(atexit_UserEvents_QStrafeLeft_StrafeLeftStr);
    }
    return UserEvents_QStrafeLeft_StrafeLeftStr;
}
}   // namespace ns_UserEvents_QStrafeLeft

// @f4 0x14083d710  bsdevices/UserEventDefines.h:208
namespace ns_UserEvents_QStrafeRight {
extern int UserEvents_QStrafeRight_local_static_guard;
extern unsigned char UserEvents_QStrafeRight_StrafeRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeRight_StrafeRightStr();

void* UserEvents_QStrafeRight()
{
    if ((UserEvents_QStrafeRight_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeRight_local_static_guard = UserEvents_QStrafeRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeRight_StrafeRightStr, "StrafeRight");
        atexit_atonexit(atexit_UserEvents_QStrafeRight_StrafeRightStr);
    }
    return UserEvents_QStrafeRight_StrafeRightStr;
}
}   // namespace ns_UserEvents_QStrafeRight

// @f4 0x14083d780  bsdevices/UserEventDefines.h:210
namespace ns_UserEvents_QTogglePOV {
extern int UserEvents_QTogglePOV_local_static_guard;
extern unsigned char UserEvents_QTogglePOV_TogglePOVStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QTogglePOV_TogglePOVStr();

void* UserEvents_QTogglePOV()
{
    if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
    {
        UserEvents_QTogglePOV_local_static_guard = UserEvents_QTogglePOV_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    return UserEvents_QTogglePOV_TogglePOVStr;
}
}   // namespace ns_UserEvents_QTogglePOV

// @f4 0x142a6eb40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState

// @f4 0x142a6eb70  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueCameraState()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6eb80  bscore/bstsingleton.h:138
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

// @f4 0x142a6ebd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState

// @f4 0x142a6ebe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState

// @f4 0x142a6ebf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState

// @f4 0x142a6ec00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState

// @f4 0x142a6ec10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState

// @f4 0x142a6ec20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState

// @f4 0x142a6ec30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float DEG_15_DialogueCameraState;

// Derives one global setting from another at startup.
void init_DEG_15_DialogueCameraState()
{
    DEG_15_DialogueCameraState = DEG_1_DialogueCameraState * 15.0f;
}
}   // namespace ns_init_DEG_15_DialogueCameraState

// @f4 0x142a6ec50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DialogueCameraState {
extern float DEG_TO_RAD_DialogueCameraState;
extern float DEG_1_DialogueCameraState;

void init_DEG_1_DialogueCameraState()
{
    DEG_1_DialogueCameraState = DEG_TO_RAD_DialogueCameraState;
}
}   // namespace ns_init_DEG_1_DialogueCameraState

// @f4 0x142a6ec70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DialogueCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialogueCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialogueCameraState, 0);
}

// @f4 0x142a6ee00  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueCameraState {
extern float fHk2BSScaleSC_DialogueCameraState;
extern float fBS2HkScaleSC_DialogueCameraState;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DialogueCameraState()
{
    fBS2HkScaleSC_DialogueCameraState = 1.0f / fHk2BSScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueCameraState

// @f4 0x142a6f590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState {
extern float DEG_15_DialogueCameraState;
extern float fMaxAngleToConsiderForwardC_DialogueCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState()
{
    fMaxAngleToConsiderForwardC_DialogueCameraState = DEG_15_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState

// @f4 0x142a6f5b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState {
extern float DEG_15_DialogueCameraState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState = DEG_15_DialogueCameraState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState

// @f4 0x142a6f5d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float fSmallAngleS_DialogueCameraState;

void init_Movement_Constants_fSmallAngleS_DialogueCameraState()
{
    fSmallAngleS_DialogueCameraState = DEG_1_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DialogueCameraState

// @f4 0x142a6f5f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float fSmallAngleSpeedS_DialogueCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState()
{
    fSmallAngleSpeedS_DialogueCameraState = DEG_1_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState

// @f4 0x142a6f610  game/ai/camera/DialogueCameraState.cpp:89
namespace ns_init_spInputLayer_DialogueCameraState {
void atexit_spInputLayer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInputLayer_DialogueCameraState()
{
    atexit_atonexit(atexit_spInputLayer_DialogueCameraState);
}
}   // namespace ns_init_spInputLayer_DialogueCameraState

// @f4 0x142a6f620  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueCameraState {
extern float fBS2HkScaleSC_DialogueCameraState;
extern float vBS2HkScaleSC_DialogueCameraState;
extern float vBS2HkScaleSC_m128_f32_1_DialogueCameraState;
extern float vBS2HkScaleSC_m128_f32_2_DialogueCameraState;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_DialogueCameraState()
{
    vBS2HkScaleSC_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
    vBS2HkScaleSC_m128_f32_1_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
    vBS2HkScaleSC_m128_f32_2_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueCameraState

// @f4 0x142a6f650  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueCameraState {
extern float fHk2BSScaleSC_DialogueCameraState;
extern float vHk2BSScaleSC_DialogueCameraState;
extern float vHk2BSScaleSC_m128_f32_1_DialogueCameraState;
extern float vHk2BSScaleSC_m128_f32_2_DialogueCameraState;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_DialogueCameraState()
{
    vHk2BSScaleSC_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
    vHk2BSScaleSC_m128_f32_1_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
    vHk2BSScaleSC_m128_f32_2_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueCameraState

// @f4 0x142bc39c0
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

// @f4 0x142bc3a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState

// @f4 0x142bc3a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState

// @f4 0x142bc3a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState

// @f4 0x142bc3a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState

// @f4 0x142bc3a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState

// @f4 0x142bc3a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState

// @f4 0x142bc3a80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QBack_BackStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QBack_BackStr() { BSFixedString_dtor(&UserEvents_QBack_BackStr); }

// @f4 0x142bc3a90
namespace ns_atexit_UserEvents_QForward_ForwardStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QForward_ForwardStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QForward_ForwardStr() { BSFixedString_dtor(&UserEvents_QForward_ForwardStr); }
}   // namespace ns_atexit_UserEvents_QForward_ForwardStr

// @f4 0x142bc3aa0
namespace ns_atexit_UserEvents_QLook_LookStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLook_LookStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLook_LookStr() { BSFixedString_dtor(&UserEvents_QLook_LookStr); }
}   // namespace ns_atexit_UserEvents_QLook_LookStr

// @f4 0x142bc3ab0
namespace ns_atexit_UserEvents_QMove_MoveStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMove_MoveStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMove_MoveStr() { BSFixedString_dtor(&UserEvents_QMove_MoveStr); }
}   // namespace ns_atexit_UserEvents_QMove_MoveStr

// @f4 0x142bc3ac0
namespace ns_atexit_UserEvents_QStrafeLeft_StrafeLeftStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QStrafeLeft_StrafeLeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QStrafeLeft_StrafeLeftStr() { BSFixedString_dtor(&UserEvents_QStrafeLeft_StrafeLeftStr); }
}   // namespace ns_atexit_UserEvents_QStrafeLeft_StrafeLeftStr

// @f4 0x142bc3ad0
namespace ns_atexit_UserEvents_QStrafeRight_StrafeRightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QStrafeRight_StrafeRightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QStrafeRight_StrafeRightStr() { BSFixedString_dtor(&UserEvents_QStrafeRight_StrafeRightStr); }
}   // namespace ns_atexit_UserEvents_QStrafeRight_StrafeRightStr

// @f4 0x142bc3ae0
namespace ns_atexit_UserEvents_QTogglePOV_TogglePOVStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QTogglePOV_TogglePOVStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QTogglePOV_TogglePOVStr() { BSFixedString_dtor(&UserEvents_QTogglePOV_TogglePOVStr); }
}   // namespace ns_atexit_UserEvents_QTogglePOV_TogglePOVStr

// @f4 0x142bc4030
namespace ns_atexit_spInputLayer_DialogueCameraState {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* spInputLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void atexit_spInputLayer_DialogueCameraState()
{
    void* value = spInputLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
}
}   // namespace ns_atexit_spInputLayer_DialogueCameraState
