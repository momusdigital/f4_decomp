#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/ProcessLists.h"
#include "enums/DEFAULT_OBJECT.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    char components[0x128];
    struct { int time; } data;
};
class TESObjectWEAP : public TESBoundObject {
public:
    char components[0x178];
    struct { char instanceData[311]; signed char eType; } WeaponData;
};
class PlayerCharacter : public Actor {
public:
    ExtraDataList *GetExtraList() { return spExtraList.pPtr; }
};
class NiLight : public NiRefObject {};
class BSLight : public NiRefObject {};
struct REFR_LIGHT {
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};
class NiObjectNET : public NiRefObject {
public:
    void SetName(BSFixedString &&);
};
class NiAVObject : public NiObjectNET {};
// Clone assignment calls the out-of-line specialization.
template<> NiPointer<NiAVObject>& NiPointer<NiAVObject>::operator=(NiAVObject*);
struct BGSObjectInstance {
    TESForm *pObject;
    // Only the identity of the instance is compared.
    TBO_InstanceData *spInstanceData;
};
class BGSTextureSet;
struct BIPOBJECT {
    BGSObjectInstance Parent;
    void *pModExtra, *pArmorAddon;
    class TESModel *pPart;
    BGSTextureSet* pSkinTexture;
    NiPointer<NiAVObject> spPartClone;
    char graphAndEffects[0x20];
};
class BipedAnim : public BSIntrusiveRefCounted {
public:
    class NiNode *pRoot;
    BIPOBJECT object[44], bufferedObjects[44];
    ObjectRefHandle hActorRef;
    ~BipedAnim();
    void SetBipedTorch(TESObjectLIGH *, BGSEquipIndex);
    void AttachBipedTorch(TESObjectLIGH *, BGSEquipIndex);
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
// The local biped owns one reference across both attachment paths.
struct BipedPointer : BipedPtr {
    explicit BipedPointer(BipedAnim *p) {
        pPtr = p;
        if (p) _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
    }
    ~BipedPointer() {
        BipedAnim *p = pPtr;
        if (p && !p->DecRef()) {
            p->~BipedAnim();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
};
// The primary virtual calls use slots 139 and 162, beyond the listed form methods.
struct ActorMethods {
    void *formAndReference[139];
    NiAVObject *(*Get3D)(PlayerCharacter *, bool);
    void *actorMethods[22];
    BipedPtr &(*GetBiped)(Actor *);
};
static inline ActorMethods *Methods(Actor *actor) {
    return *reinterpret_cast<ActorMethods **>(actor);
}
class ShadowSceneNode;
class BSCullingProcess;
// Slot and process enums use signed integer results. The invalid slot is -1.
extern int TESObjectREFR_GetShieldObject(TESObjectREFR *self);
extern bool PlayerCharacter_Is1stPersonBiped(PlayerCharacter *self, const BipedPtr &aspBiped);
// The attachment slot is passed as the same signed index that was tested against -1.
extern class NiAVObject * BipedAnim_LoadAndAttachAddOn(class TESModel * apModel, int aeAttachmentType, class TESObjectREFR * apRequester, BipedPtr &apBiped, class NiAVObject * apObj3D);
extern void ShadowSceneNode_ProcessQueuedLights(ShadowSceneNode *self, class BSCullingProcess * apCullingProcess);
extern bool ExtraDataList_GetLight(ExtraDataList const *self, struct REFR_LIGHT & aLightOut);
extern class BSLight * ShadowSceneNode_GetLight_NiLight(ShadowSceneNode *self, class NiLight * apLight);
extern void PlayerCharacter_SetLightPointer(PlayerCharacter *self, class BSLight * apLight, bool abFirstPerson);
extern void PlayerCharacter_EnableTorchLight(PlayerCharacter *self);
extern void TESObjectREFR_SetTorchTimer(TESObjectREFR const *self, float afTime);
// The process level is tested as a 32-bit result.
extern int Actor_GetProcessLevel(Actor const *self);
// The default action is passed as a 32-bit enum value.
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESBoundObject * apObject, class TESObjectREFR * apRef);
extern int BSsprintf_char_uint64(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);
// The handle copy is passed by address in a parameter home.
extern void ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(ProcessLists *, const ObjectRefHandle &);
extern const char str_Torch_s_08X[];  // Torch name format
extern int weaponToBipedObject[];
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern ShadowSceneNode *BSShaderManager_St;
struct GameState {
    char state[0x360];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
extern GameState *pSaveLoadGame;
// src: PC_PDB_2019 0x1401c0e60
void BipedAnim::AttachBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex) {
    if (!apTorch || apTorch->cFormType != 34)
        return;
    NiPointer<TESObjectREFR> spactorRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hActorRef, spactorRef);
    BipedPointer spthis(this);
    if (!spactorRef)
        return;

    int slot;
    if (apTorch->cFormType != 43)
        slot = aEquipIndex.uiIndex > 0 ? TESObjectREFR_GetShieldObject(spactorRef) : 32;
    else
        slot = aEquipIndex.uiIndex > 0 ? TESObjectREFR_GetShieldObject(spactorRef) :
            weaponToBipedObject[static_cast<TESObjectWEAP *>(static_cast<TESForm *>(apTorch))->WeaponData.eType];
    if (slot == -1)
        return;
    if (object[slot].pPart && bufferedObjects[slot].spPartClone &&
        object[slot].pPart == bufferedObjects[slot].pPart &&
        bufferedObjects[slot].Parent.pObject == object[slot].Parent.pObject &&
        bufferedObjects[slot].Parent.spInstanceData == object[slot].Parent.spInstanceData)
        return;
    SetBipedTorch(apTorch, aEquipIndex);
    if (!object[slot].pPart)
        return;

    ObjectRefHandle handle = hActorRef;
    ProcessLists_SuspendReferenceTempEffects_BSPointerHandle(BSTSingletonSDMBase_pinstanceS_ProcessLists, handle);
    if (spactorRef == TESObjectREFR_pPlayerRefr) {
        PlayerCharacter *player = pPlayer_2;
        object[slot].spPartClone = BipedAnim_LoadAndAttachAddOn(object[slot].pPart, slot, spactorRef, spthis,
            Methods(player)->Get3D(player, PlayerCharacter_Is1stPersonBiped(player, spthis)));
        ShadowSceneNode_ProcessQueuedLights(BSShaderManager_St, 0);
        REFR_LIGHT lightData;
        PlayerCharacter *playerRef = pPlayer_2;
        BSLight *light = 0;
        if (ExtraDataList_GetLight(playerRef->GetExtraList(), lightData))
            light = ShadowSceneNode_GetLight_NiLight(BSShaderManager_St, lightData.spLight);
        player = pPlayer_2;
        PlayerCharacter_SetLightPointer(player, light, PlayerCharacter_Is1stPersonBiped(player, spthis));
        PlayerCharacter_EnableTorchLight(pPlayer_2);
        TESObjectREFR_SetTorchTimer(pPlayer_2, static_cast<float>(apTorch->data.time));
    } else {
        object[slot].spPartClone = BipedAnim_LoadAndAttachAddOn(object[slot].pPart, slot, spactorRef, spthis, 0);
    }

    TESObjectREFR *reference = spactorRef;
    Actor *actor = reference->cFormType == 65 ? static_cast<Actor *>(reference) : nullptr;
    if (actor && static_cast<WEAPON_STATE>(actor->nWeaponState) < 3) {
        AIProcess *process = actor->pCurrentProcess;
        if (process && Actor_GetProcessLevel(actor) == 0 && Methods(actor)->GetBiped(actor).pPtr == this &&
            (!pSaveLoadGame || !pSaveLoadGame->HasFlag(1)))
            AIProcess_FindSpecialIdletoPlay(process, *actor, DO_ACTION_ACTIVATE, apTorch, 0);
    }

    if (object[slot].Parent.pObject && object[slot].spPartClone) {
        char torchName[1024];
        // Q14: Capture the numeric ID before the virtual editor name lookup.
        struct FormID { unsigned value; };
        const FormID formID = { object[slot].Parent.pObject->GetFormID() };
        BSsprintf_char_uint64(torchName, sizeof(torchName), str_Torch_s_08X,
                      object[slot].Parent.pObject->GetFormEditorID(), formID.value);
        NiAVObject *partClone = object[slot].spPartClone;
        partClone->SetName(BSFixedString(torchName));
    }
}
