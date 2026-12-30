// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSFaceGenAnimationData.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include "TESObjectREFR.h"

// @f4 0x14083c460  game/ai/camera/DialogueCameraState.cpp:1415
class BGSCameraPath;
class BGSCameraShot;
class ImageSpaceModifierInstanceForm;
class NiNode;
class TESQuest;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &arPointer) {
        if (arPointer.m_pObject)
            arPointer.m_pObject->IncRefCount();
        m_pObject = arPointer.m_pObject;
    }
    NiPointer(const ObjectRefHandle &aHandle);
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    __forceinline NiPointer &operator=(const NiPointer &arPointer) {
        if (m_pObject != arPointer.m_pObject) {
            T *pold = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRefCount();
            m_pObject = arPointer.m_pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    __forceinline NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pold = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes just the handle and output reference.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> inline NiPointer<T>::NiPointer(const ObjectRefHandle &aHandle) : m_pObject(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, *this);
}

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class TESQuest {
  public:
    ObjectRefHandle GetAliasedRef(unsigned int aiAliasID) const;
};

class BGSScene {
  public:
    ObjectRefHandle GetLastSpeaker();
    ObjectRefHandle GetLastTarget();
    const BSTArray<unsigned int, BSTArrayHeapAllocator> &GetActors() const;
    char sceneData[0xa8];
    TESQuest *pParentQuest;
};

// GetFaceAnimationData takes the process as its receiver and the actor by reference.
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self, Actor &arActor);

class MenuTopicManager {
  public:
    ObjectRefHandle GetSpeaker() const { return hSpeaker; }
    char eventInterfaces[0x14];
    ObjectRefHandle hSpeaker;
    char topicState[0x34];
    bool bMenuOpen, bShutMenu, bCanSkip, bShuttingDown, bMenuSlow, bDoneFOV, bLeaveMenuOpen, bShowhelpbutton;
    bool bNeedEnterDialogueAction, bAllowInput;
};
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class PlayerCharacter : public Actor {
  public:
    void StartDialogueRotation(TESObjectREFR *apRef, bool abForce);
};
extern PlayerCharacter *pPlayer_2;
extern ObjectRefHandle hPlayer_2;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;

extern Setting bDialogueCameraSkipNPCtoNPCCamera;
extern Setting fDialogueCameraPlayerForceResponseDelay;
extern Setting bDialgoueCameraPlayShootCameras;
extern float fPlayerForceResponseDelayTimer;
extern float appTimer_fRealTimeDelta;

static inline bool ArrayEmpty(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return arArray.size == 0;
}
static __forceinline const unsigned int *
ArrayBegin(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return ArrayEmpty(arArray) ? 0 : static_cast<const unsigned int *>(arArray.data);
}
static __forceinline const unsigned int *ArrayEnd(const BSTArray<unsigned int, BSTArrayHeapAllocator> &arArray) {
    return ArrayEmpty(arArray) ? 0 : static_cast<const unsigned int *>(arArray.data) + arArray.size;
}

class ThirdPersonState {
  public:
    virtual ~ThirdPersonState();
    char thirdPersonData[0x130];
};

class DialogueCameraState : public ThirdPersonState {
  protected:
    void UpdateActorsAndAction(BGSScene *apScene);

  public:
    float fCameraTimer;
    float fCameraMinTimer;
    void *pCameraList;
    BGSCameraShot *pCamera;
    BGSCameraShot *pLastCameraA[4];
    ImageSpaceModifierInstanceForm *pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiNode *spDialogueMidLookAt;
    NiNode *spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath *pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath *pForceCameraPath;
    int eCameraZoom;
    unsigned int uiShootActionsAvailable;
    unsigned int uiShootActionsPlayed;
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

// src: PC_PDB_2019 0x14083c460
void DialogueCameraState::UpdateActorsAndAction(BGSScene *apScene) {
    NiPointer<TESObjectREFR> spspeaker = ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    NiPointer<TESObjectREFR> splistener = ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    bool bspeakerChanged = false;
    bool blistenerChanged = false;

    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bAllowInput)
        spspeaker = NiPointer<TESObjectREFR>(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetSpeaker());
    else
        spspeaker = NiPointer<TESObjectREFR>(apScene->GetLastSpeaker());

    if (!spspeaker)
        return;

    if (spspeaker != spDialogueSpeaker) {
        bspeakerChanged = true;
        spDialogueSpeaker = spspeaker;
    }

    splistener = NiPointer<TESObjectREFR>(apScene->GetLastTarget());

    if (splistener == spspeaker) {
        if (spspeaker == TESObjectREFR_pPlayerRefr)
            splistener = spDialogueTarget.m_pObject;
        else
            splistener = pPlayer_2;
    }

    if (bDialogueCameraSkipNPCtoNPCCamera.uValue.b && spspeaker != TESObjectREFR_pPlayerRefr && splistener && splistener != TESObjectREFR_pPlayerRefr)
        splistener = pPlayer_2;

    if (splistener) {
        if (splistener != spDialogueListener && splistener != spspeaker) {
            blistenerChanged = true;
            spDialogueListener = splistener;
        }
    } else {
        TESObjectREFR *plistener = spDialogueListener;
        if (plistener && plistener != spspeaker) {
            splistener = plistener;
        } else {
            splistener = pPlayer_2;
            spDialogueListener = splistener;
        }
    }

    bool bswapped = false;
    bool bwait = false;
    if (splistener && spspeaker != TESObjectREFR_pPlayerRefr && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen) {
        Actor *pactor = spspeaker->cFormType == 0x41 ? static_cast<Actor *>(spspeaker.m_pObject) : 0;
        if (pactor && pactor->pCurrentProcess) {
            BSFaceGenAnimationData *pfaceData = AIProcess_GetFaceAnimationData(pactor->pCurrentProcess, *pactor);
            if (pfaceData) {
                if (pfaceData->ucLipSynchState != BSFaceGenAnimationData::LIP_SYNC_STATE_PLAYING)
                    bwait = true;
            } else if (pactor->fVoiceTimer == -1.0f) {
                bwait = true;
            }
        }
    }

    if (bwait) {
        if (fPlayerForceResponseDelayTimer != -1.0f) {
            if (fPlayerForceResponseDelayTimer > 0.0f)
                fPlayerForceResponseDelayTimer -= appTimer_fRealTimeDelta;
            if (fPlayerForceResponseDelayTimer <= 0.0f) {
                if (splistener != pPlayer_2) {
                    splistener = pPlayer_2;
                    if (spDialoguePrimary != pPlayer_2) {
                        spDialoguePrimary = splistener.m_pObject;
                        bChangedSpeakerAndListener = true;
                    }
                }
                NiPointer<TESObjectREFR> sptemp(spspeaker);
                spspeaker = splistener;
                splistener = sptemp;
                spDialogueSpeaker = spspeaker;
                spDialogueListener = splistener;
                bspeakerChanged = true;
                blistenerChanged = true;
                fPlayerForceResponseDelayTimer = 0.0f;
                bswapped = true;
            }
        } else {
            fPlayerForceResponseDelayTimer = fDialogueCameraPlayerForceResponseDelay.uValue.f;
            pPlayer_2->StartDialogueRotation(spspeaker, false);
        }
    } else {
        fPlayerForceResponseDelayTimer = -1.0f;
    }

    if (bspeakerChanged || blistenerChanged) {
        bool bboth;
        if (splistener && splistener != TESObjectREFR_pPlayerRefr && spspeaker && spspeaker != TESObjectREFR_pPlayerRefr) {
            bboth = true;
            const BSTArray<unsigned int, BSTArrayHeapAllocator> &rActors = apScene->GetActors();
            const unsigned int *pit = ArrayBegin(rActors);
            for (const unsigned int *pend = ArrayEnd(rActors); pit != pend; ++pit) {
                NiPointer<TESObjectREFR> spref(apScene->pParentQuest->GetAliasedRef(*pit));
                if (spref && (spref == spspeaker || spref == splistener)) {
                    if (spDialoguePrimary != spref) {
                        if (spref == spDialogueTarget) {
                            if (spref == splistener)
                                spDialogueTarget = spspeaker;
                            else
                                spDialogueTarget = splistener;
                        }
                        spDialoguePrimary = spref;
                    }
                    break;
                }
            }
            if (bDialgoueCameraPlayShootCameras.uValue.b)
                bPlayOpening = false;
        } else {
            bboth = false;
            if (spDialoguePrimary != pPlayer_2)
                spDialoguePrimary = NiPointer<TESObjectREFR>(ObjectRefHandle(hPlayer_2));
        }

        if (spspeaker != TESObjectREFR_pPlayerRefr) {
            if ((bspeakerChanged || blistenerChanged) && !bPlayOpening) {
                if (bboth)
                    eDialogueNewCameraAction = (spDialoguePrimary != spspeaker) ? 2 : 1;
                else
                    eDialogueNewCameraAction = 2;
            }
        } else {
            eDialogueNewCameraAction = 1;
        }

        if (!bswapped && (bspeakerChanged || blistenerChanged) &&
            eDialogueCameraAction == eDialogueNewCameraAction && !bPlayOpening)
            bChangedSpeakerAndListener = true;
    }
}
