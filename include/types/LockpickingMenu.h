// LockpickingMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/GameMenuBase.h"
#include "types/NiNode.h"

class BSFixedString;
class ButtonEvent;
class InputEvent;
class MouseMoveEvent;
class NiControllerManager;
class NiControllerSequence;
class NiPoint3;
class TESObjectREFR;
class ThumbstickEvent;
class UIMessage;

class LockpickingMenu : public GameMenuBase
{
public:
    virtual ~LockpickingMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    virtual void HandleEvent(const MouseMoveEvent *);
    virtual void HandleEvent(const ThumbstickEvent *);
    virtual bool OnButtonEventRelease(const BSFixedString &);
    static void OpenLockpickingMenu(TESObjectREFR *);
    void Init3DElements();
    void CleanupMenu();
    NiPoint3 GetLockCenterOffset();
    void SendLockInfoToMenu();
    void CreateSweetSpot();
    void ResetLock();
    void PlayPickIntroAnimation();
    void OnLockOpen();
    void PlayAnimation(NiControllerManager *, NiControllerSequence *);
    void UpdateAnimations();
    void OnAnimationFinished(NiControllerSequence *);
    void CalculateDamagePickAngle();
    void DamageLockpick();
    void RotateLockpick(float);
    void RotateLockpickModel(float);
    void RotateLock(float);
    void RotateLockModel(float);
    void RotateLockInputHelper(float);
    bool CheckForLockpickingCrime();

    NiMatrix3 OrigPickRotate;   // 0xe0
    NiPoint3 OrigPickTranslate;   // 0x110
    NiControllerManager *pLockAnimManager;   // 0x120
    NiControllerSequence *pLockIntroAnim;   // 0x128
    NiControllerSequence *pLockRotateAnim;   // 0x130
    NiControllerManager *pPickAnimManager;   // 0x138
    NiControllerSequence *pPickIntroAnim;   // 0x140
    NiControllerSequence *pPickBendAnim;   // 0x148
    NiControllerSequence *pPickBreakAnim;   // 0x150
    NiControllerSequence *pCurrPickAnim;   // 0x158
    NiControllerSequence *pCurrLockAnim;   // 0x160
    __declspec(align(8)) uint8_t hLockModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x168
    __declspec(align(8)) uint8_t hPickModel[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x170
    NiPointer<NiNode> spLockRoot;   // 0x178
    float fCurrPickAnimElapsedSecs;   // 0x180
    float fCurrLockAnimElapsedSecs;   // 0x184
    float fPickAngle;   // 0x188
    float fLockAngle;   // 0x18c
    float fLockDamagePickAngle;   // 0x190
    float fPickBreakSecs;   // 0x194
    BSSoundHandle hPickTensionSound;   // 0x198
    float fSweetSpotCenter;   // 0x1a0
    float fSweetSpotLength;   // 0x1a4
    float fPartialPickLength;   // 0x1a8
    unsigned int uiPicksBroken;   // 0x1ac
    bool bModelsInit;   // 0x1b0
    bool bAnimating;   // 0x1b1
    bool bTurningLock;   // 0x1b2
    bool bMenuCleanedUp;   // 0x1b3
    bool bTutorialMenuOpening;   // 0x1b4
    bool bCrimeDetected;   // 0x1b5
    bool VATSWasEnabled;   // 0x1b6
    bool VATSDepthTestMask;   // 0x1b7
};   // 0x1c0
