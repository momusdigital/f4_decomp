// Functions of shared/tesforms/character/BGSSceneActionConversationBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BGSSceneAction.h"
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"

// @f4 0x1402c1420  shared/tesforms/character/BGSSceneActionConversationBase.cpp:201
class TESTopic;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor;

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e452b0
    void SetScriptHeadTrackTarget(Actor* apActor, TESObjectREFR* apTarget);
};

// src: RTTI (Actor)
// src: PC_PDB_2019 (the current process at 300, the dialogue target handle at 37c)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t pPendingUnregistersA_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t pParentCell;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t data_pObjectReference;                     // e0
    uint64_t unke8;                     // e8
    uint64_t pLoadedData;                     // f0
    uint64_t pInventoryList;                     // f8
    uint64_t spExtraList_pPtr;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t pPostUpdateDispelList;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    uint64_t pSinksA_pBuffer;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t unk198;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t unk1a8;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t unk1c8;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t unk1d8;                    // 1d8
    uint64_t unk1e0;                    // 1e0
    uint64_t pPendingRegistersA_pBuffer;                    // 1e8
    uint64_t unk1f0;                    // 1f0
    uint64_t unk1f8;                    // 1f8
    uint64_t unk200;                    // 200
    uint64_t unk208;                    // 208
    uint64_t unk210;                    // 210
    uint64_t unk218;                    // 218
    uint64_t unk220;                    // 220
    uint64_t unk228;                    // 228
    uint64_t unk230;                    // 230
    uint64_t unk238;                    // 238
    uint64_t unk240;                    // 240
    uint64_t unk248;                    // 248
    uint64_t unk250;                    // 250
    uint64_t unk258;                    // 258
    uint64_t unk260;                    // 260
    uint64_t unk268;                    // 268
    uint64_t unk270;                    // 270
    uint64_t unk278;                    // 278
    uint64_t unk280;                    // 280
    uint64_t unk288;                    // 288
    uint64_t unk290;                    // 290
    uint64_t unk298;                    // 298
    uint64_t unk2a0;                    // 2a0
    uint64_t unk2a8;                    // 2a8
    uint64_t unk2b0;                    // 2b0
    uint64_t unk2b8;                    // 2b8
    uint64_t unk2c0;                    // 2c0
    uint64_t unk2c8;                    // 2c8
    uint64_t unk2d0;                    // 2d0
    uint64_t unk2d8;                    // 2d8
    uint64_t unk2e0;                    // 2e0
    uint64_t unk2e8;                    // 2e8
    uint64_t pEditorLocForm;                    // 2f0
    uint64_t pEditorLocation;                    // 2f8
    AIProcess* pCurrentProcess;                         // 300
    uint64_t pActorMover;                    // 308
    uint64_t pSpeakingAnimArchType;                    // 310
    uint64_t spMovementController_pPtr;                    // 318
    uint64_t pInitialPackage;                    // 320
    uint64_t pCombatController;                    // 328
    uint64_t pVendorFaction;                    // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;                    // 338
    uint64_t unk340;                    // 340
    uint64_t unk348;                    // 348
    uint64_t AVStorage_ModifiersA_pBuffer;                    // 350
    uint64_t unk358;                    // 358
    uint64_t unk360;                    // 360
    uint64_t unk368;                    // 368
    uint64_t pExclusiveBranch;                    // 370
    uint32_t eCriticalStage;                            // 378
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget; // 37c
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0 (for Actor)
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90 (for TESObjectREFR)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSRandom)
namespace BSRandom
{
    int Int(int aiMin, int aiMax);      // src: PC_PDB_2019 0x141b12de0
}

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float GetRandomBetween(float afMin, float afMax);    // src: PC_PDB_2019 0x1406606a0
};

// src: PC_PDB_2019 0x14371aa58 (shortest time before the head-tracking target switches)
extern SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin;
// src: PC_PDB_2019 0x14371aa40 (longest time before the head-tracking target switches)
extern SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax;

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: PC_PDB_2019 (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    // src: PC_PDB_2019 0x1402c2610
    void SetLastTarget(TESObjectREFR* apTarget);

    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t PhasesA_pBuffer;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t ActorsA_pBuffer;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t ActorFlagsA_pBuffer;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t ActorProgressionFlagsA_pBuffer;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t ActionsA_pBuffer;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (BSTArray<unsigned int,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSSceneActionConversationBase; 0x90 bytes)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    void ComputeCurrentHeadtrackTarget(BGSScene* apParentScene, Actor* apActor);

    // src: reasoned name (bit 21 of the action flags keeps the scene's last target unchanged)
    // Q14: the flag is read through a helper that returns the negated bit; testing the bit itself, or negating a
    // getter that returns the bit, compiles to a single bit test instead of the shift and complement.
    bool GetSetsLastTarget() const { return !((iFlags >> 21) & 1); }

    TESTopic* pResponseTopicsA[4];              // 20
    BGSKeyword* pResponseSubtypeKeywordsA[4];   // 40
    BGSSoundOutput* pOutputModel;               // 60
    BSTArray<unsigned int> iHeadTrackTargetA;   // 68
    unsigned int iHeadTargetValue;              // 80
    float fHeadTrackChangeTimer;                // 84
    TESTopic* pCurrentTopic;                    // 88
};

// src: PC_PDB_2019 0x1402c1420
void BGSSceneActionConversationBase::ComputeCurrentHeadtrackTarget(BGSScene* apParentScene, Actor* apActor)
{
    // Nothing to do without head-tracking targets.
    if (iHeadTrackTargetA.size == 0)
        return;

    // Pick another head-tracking target than the current one.
    int iNewValue = BSRandom::Int(0, iHeadTrackTargetA.size);
    // Q14: the scene's quest is kept in a local read right after the first draw; read where the alias is looked
    // up, the quest is loaded after the loop and the function comes out 6 bytes shorter.
    TESQuest* pQuest = apParentScene->pParentQuest;
    while (iNewValue == iHeadTargetValue)
        iNewValue = BSRandom::Int(0, iHeadTrackTargetA.size);
    iHeadTargetValue = iNewValue;
    // Wait a random time before the next switch.
    fHeadTrackChangeTimer = CombatFormulas::GetRandomBetween(fAISwitchHeadtrackTargetTimerMin.uValue.f,
        fAISwitchHeadtrackTargetTimerMax.uValue.f);

    // Look up the reference that fills the target's alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer sets up the alias getter's arguments in another order.
    BSScopedHandleRef<TESObjectREFR> sphead(LookupRefByHandle(
        pQuest->GetAliasedRef(iHeadTrackTargetA[iHeadTargetValue])));
    if (sphead) {
        // Turn the actor's head toward the new target.
        apActor->pCurrentProcess->SetScriptHeadTrackTarget(apActor, sphead);
        // Form type 0x41 is an actor reference.
        Actor* pHeadActor = sphead->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sphead)) : 0;
        if (pHeadActor) {
            // An actor target becomes the actor's dialogue target and, unless the action says otherwise, the
            // scene's last target.
            apActor->hDialogueItemTarget.m_handle = GetActorHandle(pHeadActor).m_handle;
            if (GetSetsLastTarget())
                apParentScene->SetLastTarget(pHeadActor);
        }
    } else {
        // No reference fills the alias: try again on the next update.
        fHeadTrackChangeTimer = 0.0f;
    }
}
