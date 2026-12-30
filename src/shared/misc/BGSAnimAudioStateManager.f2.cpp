// Functions of shared/misc/BGSAnimAudioStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "shared/BSISoundDescriptor.h"
#include "BSSoundHandle.h"
#include "types/BSAudioManager.h"

// @f4 0x14016d240  shared/misc/BGSAnimAudioStateManager.cpp:131
// src: PC_PDB_2019 0x14016d240
// Per-entry update functor from BGSAnimAudioStateManager (anonymous lambda in
// the original source, written as a named functor here).


class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryDescendants, bool abTryCaseInsensitive);
};



// unbound helpers: BSAudioManager::QPlatformInstance, BSSoundHandle::Stop, BSSoundHandle::GetSoundType
BSAudioManager* BSAudioManager_QInstance();
bool BSSoundHandle_Stop(BSSoundHandle* apHandle);
bool BSSoundHandle_IsValid(BSSoundHandle* apHandle);

struct SoundForm {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSISoundDescriptor Descriptor;
};

struct AnimAudioEntry {
    unsigned int uiRefCount;
    BSSoundHandle Handle;
    BSFixedString NodeName;
    SoundForm* pSound;
    float fMaxDistanceSq;
    bool bPlaying;
    bool bActive;
};

class TESObjectREFR {
public:
    virtual void Unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown028();
    virtual void Unknown030();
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
    virtual void Unknown190();
    virtual void Unknown198();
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
    virtual void Unknown260();
    virtual void Unknown268();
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
    virtual void Unknown380();
    virtual void Unknown388();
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
    virtual void Unknown458();
    virtual NiAVObject* Get3D() const;  // slot 0x460
    void* SourceFiles;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* pUnknown70;
    void* pUnknown78;
    void* pPendingRegistersA_pBuffer;
    void* pUnknown88;
    void* pUnknown90;
    void* pPendingUnregistersA_pBuffer;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pParentCell;
    void* pUnknownC0;
    void* pUnknownC8;
    NiPoint3 Location;  // +0xD0
};

struct NiAVObjectData {
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    NiPoint3 WorldTranslate;  // +0xA0
};

// player singleton (runtime-initialized)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

enum ForEachResult { kStop = 0, kContinue = 1 };

struct BGSAnimAudioStateManager_lambda_0d39bfce_operator_call {
    TESObjectREFR*& rpRef;
    ForEachResult operator()(void* __formal, AnimAudioEntry* const& arspEntry, bool& arRemoveEntry) const;
};

ForEachResult BGSAnimAudioStateManager_lambda_0d39bfce_operator_call::operator()(void*, AnimAudioEntry* const& arspEntry, bool& arRemoveEntry) const
{
    if (arspEntry->bActive) {
    bool bHasName = arspEntry->NodeName.QLength() != 0;
    NiAVObject* p3D = rpRef->Get3D();
    NiAVObject* pNode = bHasName ? BSUtilities::GetObjectByName(p3D, arspEntry->NodeName, true, true) : 0;
    float fDistSq = 0.0f;
    if (rpRef != TESObjectREFR_pPlayerRefr) {
        const NiPoint3& rPos = pNode ? ((NiAVObjectData*)pNode)->WorldTranslate : rpRef->Location;
        fDistSq = BSAudioManager_QInstance()->GetListenerDistanceSq(rPos);
    }
    if (arspEntry->bPlaying && fDistSq > arspEntry->fMaxDistanceSq) {
        BSSoundHandle_Stop(&arspEntry->Handle);
        arspEntry->bPlaying = false;
    } else if (!arspEntry->bPlaying && !(fDistSq > arspEntry->fMaxDistanceSq)) {
        NiAVObject* pFollow = bHasName ? pNode : p3D;
        if (pFollow) {
            BSISoundDescriptor* pDesc = arspEntry->pSound ? &arspEntry->pSound->Descriptor : 0;
            BSAudioManager_QInstance()->GetSoundHandle(arspEntry->Handle, *pDesc, sqrtf(fDistSq), 0x10, 0);
            arspEntry->Handle.SetObjectToFollow(pFollow);
            arspEntry->Handle.Play();
        }
        arspEntry->bPlaying = true;
    }
    } else if (!BSSoundHandle_IsValid(&arspEntry->Handle)) {
        arRemoveEntry = true;
    }
    return kContinue;
}
