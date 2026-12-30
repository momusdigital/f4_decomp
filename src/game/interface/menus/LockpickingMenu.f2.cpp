// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSSoundHandle.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSInputEventUser.h"
#include "BSTSingletonImplicit.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/NiNode.h"
#include "types/NiControllerManager.h"
#include "types/NiCamera.h"
#include "types/ExtraDataList.h"
#include "types/NiControllerSequence.h"

// @f4 0x14129c770  game/interface/menus/LockpickingMenu.cpp:430
namespace ns_LockpickingMenu_AdvanceMovie {
// LockpickingMenu::AdvanceMovie  // src: PDB 1.10.155

extern const float real_447a0000;
extern const float real_c0000000;
extern unsigned LockpickingMenu_uiRotateLockRumbleID_S;
extern unsigned LockpickingMenu_uiPickDamageRumbleID_S;
extern float fLockRotationSpeed_uValue_str;
extern float fUnlockDoorDelay_uValue_str;
extern unsigned __int64 appMain;
extern unsigned __int64 uiUnlockDoorDelayTimer;
extern float appTimer_fRealTimeDelta;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

extern "C" void IMenu_AdvanceMovie(void* self, float afTimeDelta, unsigned __int64 auiTime);
extern "C" bool IMenu_IsMenuDisplayEnabled(void* self);
extern "C" void LockpickingMenu_Init3DElements(void* self);
extern "C" void LockpickingMenu_SendLockInfoToMenu(void* self);
extern "C" void LockpickingMenu_PlayAnimation(void* self, void* manager, void* sequence);
extern "C" void LockpickingMenu_PlayPickIntroAnimation(void* self);
extern "C" void LockpickingMenu_RotateLockpickModel(void* self, float angle);
extern "C" void LockpickingMenu_UpdateAnimations(void* self);
extern "C" void LockpickingMenu_RotateLock(void* self, float radians);
extern "C" void BSSoundHandle_Stop(void* sound);
extern "C" void Rumble_ModifyContinuous(unsigned rumbleId, float amount);
extern "C" void LockpickingMenu_OnLockOpen(void* self);

// src: PDB 1.10.155
struct LockpickingMenu
{
    char pad0[0x58];
    unsigned int uiMenuFlags;
    char pad1[0xC4];
    NiControllerManager* pLockAnimManager;
    NiControllerSequence* pLockIntroAnim;
    char pad2[0x58];
    float fPickAngle;
    float fLockAngle;
    char pad3[8];
    unsigned __int64 hPickTensionSound;
    char pad4[0x10];
    bool bModelsInit;
    bool bAnimating;
    bool bTurningLock;
    bool bMenuCleanedUp;
    bool bTutorialMenuOpening;
};

void LockpickingMenu_AdvanceMovie(LockpickingMenu* self, float afTimeDelta, unsigned __int64 auiTime)
{
    IMenu_AdvanceMovie(self, afTimeDelta, auiTime);

    if (!self->bModelsInit)
    {
        unsigned int threadId = GetCurrentThreadId();
        unsigned int mainThreadId = *(unsigned int*)(appMain + 0x40);
        if (threadId == mainThreadId)
        {
            LockpickingMenu_Init3DElements(self);
            LockpickingMenu_SendLockInfoToMenu(self);
            LockpickingMenu_PlayAnimation(self, self->pLockAnimManager, self->pLockIntroAnim);
            LockpickingMenu_PlayPickIntroAnimation(self);
            LockpickingMenu_RotateLockpickModel(self, self->fPickAngle);
        }
    }

    if (self->bTutorialMenuOpening)
        self->bTutorialMenuOpening = false;

    LockpickingMenu_UpdateAnimations(self);

    if (!self->bTurningLock && self->fLockAngle != 0.0f && uiUnlockDoorDelayTimer == 0)
    {
        float radians = real_c0000000 * fLockRotationSpeed_uValue_str * appTimer_fRealTimeDelta;
        LockpickingMenu_RotateLock(self, radians);
    }

    if ((self->uiMenuFlags & 0x80000u) > 0 && IMenu_IsMenuDisplayEnabled(self))
    {
        if (uiUnlockDoorDelayTimer != 0)
        {
            float elapsed = (float)(GetTickCount64() - uiUnlockDoorDelayTimer);
            float delay = real_447a0000 * fUnlockDoorDelay_uValue_str;
            if (elapsed > delay)
            {
                LockpickingMenu_OnLockOpen(self);
                return;
            }
        }
    }
    else if (self->bTurningLock)
    {
        BSSoundHandle_Stop(&self->hPickTensionSound);
        self->bTurningLock = false;
        Rumble_ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
        Rumble_ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
    }
}
}   // namespace ns_LockpickingMenu_AdvanceMovie

// @f4 0x14129dc00  game/interface/menus/LockpickingMenu.cpp:508
namespace ns_LockpickingMenu_UpdateAnimations {

class NiControllerSequence {
public:
    virtual ~NiControllerSequence();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);  // +0x140
    uint64_t unk8;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkInterpArray;
    uint64_t m_pkIDTagArray;
    uint64_t unk30;
    uint64_t m_spTextKeys_m_pObject;
    uint64_t unk40;
    float fBeginKeyTime;  // +0x48
    float fEndKeyTime;    // +0x4c
};


struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    uint32_t uiFlags;
    uint32_t uiFlags2;
    uint32_t uiCount;

    NiUpdateData(float afTime) : fTime(afTime), pCamera(0), uiFlags(1), uiFlags2(0), uiCount(0) {}
};

void ProcessForwardableRequest(void* apObject, void* apData);


namespace BSResource {
    template <class T, class A> class Entry {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        T data;  // +0x20
    };
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, int> ModelEntry;

extern float appTimer_fRealTimeDelta;

class GameMenuBase {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
};

class LockpickingMenu : public GameMenuBase {
public:
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    NiControllerManager* pLockAnimManager;  // +0x120
    NiControllerSequence* pLockIntroAnim;   // +0x128
    NiControllerSequence* pLockRotateAnim;  // +0x130
    NiControllerManager* pPickAnimManager;  // +0x138
    NiControllerSequence* pPickIntroAnim;   // +0x140
    NiControllerSequence* pPickBendAnim;    // +0x148
    NiControllerSequence* pPickBreakAnim;   // +0x150
    NiControllerSequence* pCurrPickAnim;    // +0x158
    NiControllerSequence* pCurrLockAnim;    // +0x160
    BSResource::RHandleType<ModelEntry, int> hLockModel;  // +0x168
    BSResource::RHandleType<ModelEntry, int> hPickModel;  // +0x170
    NiPointer<NiNode> spLockRoot;           // +0x178
    float fCurrPickAnimElapsedSecs;  // +0x180
    float fCurrLockAnimElapsedSecs;  // +0x184
    float fPickAngle;  // +0x188
    float fLockAngle;  // +0x18c
    float fLockDamagePickAngle;  // +0x190
    float fPickBreakSecs;  // +0x194
    uint64_t hPickTensionSound;  // +0x198
    float fSweetSpotCenter;  // +0x1a0
    float fSweetSpotLength;  // +0x1a4
    float fPartialPickLength;  // +0x1a8
    uint32_t uiPicksBroken;  // +0x1ac
    bool bModelsInit;  // +0x1b0
    bool bAnimating;  // +0x1b1
    bool bTurningLock;  // +0x1b2
    bool bMenuCleanedUp;  // +0x1b3

protected:
    void UpdateAnimations();
    void OnAnimationFinished(NiControllerSequence* apSequence);
};

// src: PC_PDB_2019 0x14129dc00
void LockpickingMenu::UpdateAnimations() {
    if (pCurrPickAnim) {
        NiUpdateData PickUpdateData(fCurrPickAnimElapsedSecs);
        NiControllerSequence* pSeq = pCurrPickAnim;
        if (fCurrPickAnimElapsedSecs >= pSeq->fEndKeyTime) {
            pCurrPickAnim = 0;
            pSeq->Deactivate(0.0f, false);
            OnAnimationFinished(pSeq);
        } else {
            ProcessForwardableRequest(hPickModel.pEntry->data, &PickUpdateData);
            fCurrPickAnimElapsedSecs += appTimer_fRealTimeDelta;
            float fEnd = pCurrPickAnim->fEndKeyTime;
            float fBegin = pCurrPickAnim->fBeginKeyTime;
            if (fCurrPickAnimElapsedSecs > fEnd) {
                fCurrPickAnimElapsedSecs = fEnd;
            } else if (fCurrPickAnimElapsedSecs < fBegin) {
                fCurrPickAnimElapsedSecs = fBegin;
            }
        }
    }
    if (pCurrLockAnim) {
        NiUpdateData LockUpdateData(fCurrLockAnimElapsedSecs);
        ProcessForwardableRequest(hLockModel.pEntry->data, &LockUpdateData);
        NiControllerSequence* pSeq = pCurrLockAnim;
        if (fCurrLockAnimElapsedSecs >= pSeq->fEndKeyTime) {
            pCurrLockAnim = 0;
            pSeq->Deactivate(0.0f, false);
            OnAnimationFinished(pSeq);
        } else {
            fCurrLockAnimElapsedSecs += appTimer_fRealTimeDelta;
            float fEnd = pSeq->fEndKeyTime;
            float fBegin = pSeq->fBeginKeyTime;
            if (fCurrLockAnimElapsedSecs > fEnd) {
                fCurrLockAnimElapsedSecs = fEnd;
            } else if (fCurrLockAnimElapsedSecs < fBegin) {
                fCurrLockAnimElapsedSecs = fBegin;
            }
        }
    }
    bAnimating = pCurrPickAnim || pCurrLockAnim;
}
}   // namespace ns_LockpickingMenu_UpdateAnimations

// @f4 0x14129dea0  game/interface/menus/LockpickingMenu.cpp:896
namespace ns_LockpickingMenu_CalculateDamagePickAngle {
extern float fLockMaxAngle_uValue_str;     // 90.0f

class LockpickingMenu
{
public:
    void CalculateDamagePickAngle();

    char pad00[0x188];
    float fPickAngle;               // 0x188
    float fLockAngle;               // 0x18c
    float fLockDamagePickAngle;     // 0x190
    char pad194[0x1a0 - 0x194];
    float fSweetSpotCenter;         // 0x1a0
    float fSweetSpotLength;         // 0x1a4
    float fPartialPickLength;       // 0x1a8
};

// src: PC_PDB_2019 0x14129dea0
void LockpickingMenu::CalculateDamagePickAngle()
{
    float diff = fPickAngle - fSweetSpotCenter;
    diff = diff < 0.0f ? -diff : diff;
    float halfSweet = fSweetSpotLength * 0.5f;
    if (!(diff > halfSweet))
        fLockDamagePickAngle = fLockMaxAngle_uValue_str;
    else if (!(diff > halfSweet + fPartialPickLength))
        fLockDamagePickAngle = fLockMaxAngle_uValue_str + (0.0f - fLockMaxAngle_uValue_str) * ((diff - halfSweet) / fPartialPickLength);
    else
        fLockDamagePickAngle = 0.0f;
}
}   // namespace ns_LockpickingMenu_CalculateDamagePickAngle

// @f4 0x14129df30  game/interface/menus/LockpickingMenu.cpp:816
namespace ns_LockpickingMenu_DamageLockpick {
class Actor;
class ActorValueInfo;
class NiControllerManager;
class NiNode;
class TESBoundObject;
class TESObjectREFR;

namespace Scaleform {
namespace GFx {

class Movie;

// src: modding community
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };

    explicit Value(double number) {
        value.number = number;
        objectInterface = 0;
        type = kNumber;
    }

    void ReleaseManagedValue() {
        if (static_cast<uint8_t>(type >> 6) & 1) {
            objectInterface->ObjectRelease(this, value.object);
        }
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count) const {
        return objectInterface->Invoke(value.object, result, name, args, count,
            (type & kTypeMask) == kDisplayObject);
    }

private:
    enum {
        kNumber = 5,
        kDisplayObject = 10,
        kTypeMask = 0x8f
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        void* object;
        double number;
    } value;
    size_t auxiliaryData;
};

}
}

// src: modding community
class SWFToCodeFunctionHandler {
protected:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;
    const char* customRendererName;
    const char* menuName;
    uint32_t menuFlags;
    uint32_t advanceWithoutRenderCount;
    uint32_t depthPriority;
    uint32_t inputContext;
    bool passesMenuRenderCondition;
};

class GameMenuBase : public IMenu {
    struct ShaderFXArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSGFxShaderFXTarget* menuDisplay;
    ShaderFXArray shaderFXObjects;
    ShaderFXArray shaderFXQuads;
    ShaderFXArray cachedShaderFXQuads;
    BSSpinLock shaderFXLock;
    const char* menuHUDMode;
    BSGFxShaderFXTarget* buttonBar;
    uint32_t menuDisplayState;
};

static_assert(sizeof(GameMenuBase) == 0xe0, "Game menu layout");


// src: reasoned name for the sequence update slot
class NiControllerSequence {
public:
    void Update(float time, bool updateInterpolators) {
        typedef void (*UpdateFunction)(NiControllerSequence*, float, bool);
        reinterpret_cast<UpdateFunction>(virtualFunctions[kUpdate])(this, time, updateInterpolators);
    }

private:
    enum { kUpdate = 40 };
    const uintptr_t* virtualFunctions;
};


void BSSoundHandle_Stop(BSSoundHandle*);

// src: PC_PDB_2019 0x14129df30
class LockpickingMenu : public GameMenuBase {
protected:
    void DamageLockpick();
    void PlayAnimation(NiControllerManager*, NiControllerSequence*);
    void RotateLockpickModel(float);
    void RotateLockModel(float);
    bool CheckForLockpickingCrime();

    NiMatrix3 OrigPickRotate;
    NiPoint3 OrigPickTranslate;
    NiControllerManager* pLockAnimManager;
    NiControllerSequence* pLockIntroAnim;
    NiControllerSequence* pLockRotateAnim;
    NiControllerManager* pPickAnimManager;
    NiControllerSequence* pPickIntroAnim;
    NiControllerSequence* pPickBendAnim;
    NiControllerSequence* pPickBreakAnim;
    NiControllerSequence* pCurrPickAnim;
    NiControllerSequence* pCurrLockAnim;
    void* hLockModel;
    void* hPickModel;
    NiNode* spLockRoot;
    float fCurrPickAnimElapsedSecs;
    float fCurrLockAnimElapsedSecs;
    float fPickAngle;
    float fLockAngle;
    float fLockDamagePickAngle;
    float fPickBreakSecs;
    BSSoundHandle hPickTensionSound;
    float fSweetSpotCenter;
    float fSweetSpotLength;
    float fPartialPickLength;
    uint32_t uiPicksBroken;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        kUnbreakableLockpicks = 0x41
    };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x141b11be0
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

protected:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        ExtraDataList** heapData;
        ExtraDataList* inlineData[2];
    };
};

void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);

// src: reasoned name for the inline storage used by the removed stacks
class RemovedItemStacks : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    RemovedItemStacks() {
        capacity = 0;
        local = 1;
        BSTArrayBase_ctor(this);
    }

    void Release() {
        if (local || heapData) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

};

// src: PC_PDB_2019 0x140236510
class TESObjectREFR {
public:
    enum ITEM_REMOVE_REASON {
        kRemove
    };

    struct RemoveItemData {
        RemoveItemData(TESBoundObject* item, int count)
            : object(item), count(count), reason(kRemove), moveTo(0), dropLocation(0),
              dropRotation(0) {}

        RemovedItemStacks stacks;
        TESBoundObject* object;
        int count;
        ITEM_REMOVE_REASON reason;
        TESObjectREFR* moveTo;
        const NiPoint3* dropLocation;
        const NiPoint3* dropRotation;
    };
};

// src: reasoned names for the actor-value lookup and player dispatch
class ActorValue {
public:
    ActorValueInfo* Lockpicking() const {
        return values[kLockpicking];
    }

private:
    enum { kLockpicking = 39 };
    ActorValueInfo* values[kLockpicking + 1];
};


class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        void Begin(bool, bool);
        void End();

    private:
        bool previousShowMessage;
        bool previousShowTutorial;
    };

    const uintptr_t* virtualFunctions;
    enum { kRemoveItem = 109, kUseSkill = 264 };

    void RemoveItem(RemoveItemData& data) {
        struct ObjectRefHandle {
            uint32_t value;
        } handle;

        typedef void (*RemoveItemFunction)(PlayerCharacter*, ObjectRefHandle*, RemoveItemData*);
        reinterpret_cast<RemoveItemFunction>(virtualFunctions[kRemoveItem])(this, &handle, &data);
    }
};

void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(PlayerCharacter::ScopedInventoryChangeMessageContext*);

namespace GamePlayFormulas {
float GetLockPickBrokenSkillUsage();
}

namespace UIUtils {
void PlayMenuSound(const char*);
}

namespace Rumble {
void ModifyContinuous(uint32_t, float);
}

namespace BSRandom {
float Float0To1();
}

namespace InterfaceStrings {
const BSFixedString& QLockpickingMenu();
}

// src: PC_PDB_2019 0x14204cb90
enum UI_MESSAGE_TYPE {
    kHide = 3
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString&, UI_MESSAGE_TYPE);
};

extern PlayerCharacter* pPlayer_2;
extern TESObjectREFR* LockpickingMenu_pLockTarget_S;
extern TESBoundObject* pLockpick;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float LockpickingMenu_fPickHealth_S;
extern uint32_t LockpickingMenu_uiRotateLockRumbleID_S;
extern uint32_t LockpickingMenu_uiPickDamageRumbleID_S;
extern float appTimer_fRealTimeDelta;
extern const float real_40800000;
extern const float real_40000000;
extern const float real_41000000;
extern const float real_3f000000;
extern const float real_3f4ccccd;
extern const float real_3f333333;

// src: PC_PDB_2019 0x14129df30
void LockpickingMenu::DamageLockpick() {
    float funbreakable = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kUnbreakableLockpicks, pPlayer_2,
        &funbreakable);

    if (funbreakable == 0.0f && fPickBreakSecs == 0.0f) {
        LockpickingMenu_fPickHealth_S = 0.0f;
    } else {
        if (funbreakable == 0.0f) {
            LockpickingMenu_fPickHealth_S -= (100.0f / fPickBreakSecs) * appTimer_fRealTimeDelta;
        }

        if (LockpickingMenu_fPickHealth_S > 100.0f) {
            LockpickingMenu_fPickHealth_S = 100.0f;
        } else if (!(LockpickingMenu_fPickHealth_S >= 0.0f)) {
            LockpickingMenu_fPickHealth_S = 0.0f;
        }
    }

    Scaleform::GFx::Value param(LockpickingMenu_fPickHealth_S);
    menuObj.Invoke("UpdatePickHealth", 0, &param, 1);

    if (LockpickingMenu_fPickHealth_S == 0.0f) {
        BSSoundHandle_Stop(&hPickTensionSound);
        UIUtils::PlayMenuSound("UILockpickingPickBreak");
        pPickBendAnim->Update(0.0f, false);
        PlayAnimation(pPickAnimManager, pPickBreakAnim);
        Rumble::ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
        Rumble::ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
        fPickAngle = 0.0f;

        if (LockpickingMenu_pLockTarget_S) {
            PlayerCharacter* player = pPlayer_2;
            ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().Lockpicking();
            typedef void (*UseSkillFunction)(PlayerCharacter*, ActorValueInfo*, float, TESObjectREFR*);
            const uintptr_t* virtualFunctions = player->virtualFunctions;
            float usage = GamePlayFormulas::GetLockPickBrokenSkillUsage();
            reinterpret_cast<UseSkillFunction>(virtualFunctions[PlayerCharacter::kUseSkill])(
                player, skill, usage, LockpickingMenu_pLockTarget_S);

            TESObjectREFR::RemoveItemData data(pLockpick, 1);
            {
                PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
                PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
                pPlayer_2->RemoveItem(data);
                PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
            }
            ++uiPicksBroken;
            LockpickingMenu_fPickHealth_S = 100.0f;
            if (CheckForLockpickingCrime()) {
                UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                const BSFixedString& menuName = InterfaceStrings::QLockpickingMenu();
                queue->AddMessage(menuName, kHide);
            }
            data.stacks.Release();
        }
    } else {
        RotateLockpickModel(BSRandom::Float0To1() * real_40800000 - real_40000000 + fPickAngle);
        float lockAngle;
        if (0.0f == fLockAngle) {
            lockAngle = BSRandom::Float0To1() * real_41000000 + fLockAngle;
        } else {
            lockAngle = BSRandom::Float0To1() + (fLockAngle - real_3f000000);
        }
        RotateLockModel(lockAngle);
        float pickHealthRumble = LockpickingMenu_fPickHealth_S;
        pickHealthRumble *= 0.01f;
        pickHealthRumble *= real_3f333333;
        Rumble::ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, real_3f4ccccd - pickHealthRumble);
    }
    param.ReleaseManagedValue();
}
}   // namespace ns_LockpickingMenu_DamageLockpick

// @f4 0x14129e2c0  game/interface/menus/LockpickingMenu.cpp:581
namespace ns_LockpickingMenu_RotateLockpick {

extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj) throw();
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void *val, void *pobj) throw();

class NiControllerSequence {
public:
  void SetPhase(float afPhase, bool abUpdateControllers) throw();
  char pad00[0x48];
  float m_fEndKeyTime;
  float m_fBeginKeyTime;
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA) throw();
}

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *object;
    double number;
  };
  unsigned __int64 dataAux;
  Value(double v) : pObjectInterface(0), Type(5) { number = v; }
  bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
  ~Value() {
    if (IsManagedValue()) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, object);
      pObjectInterface = 0;
    }
    Type = 0;
  }
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
class ShaderTargets : public BSTArrayHeapAllocator, public BSTArrayBase {};
class GameMenuBase : public IMenu {
protected:
  ShaderTargets shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};

extern float fPickMaxAngle_uValue_str, LockpickingMenu_fPickHealth_S;
extern float fprevAngleDelta;

class LockpickingMenu : public GameMenuBase {
public:
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim,
      *pCurrPickAnim, *pCurrLockAnim;
  void *hLockModel, *hPickModel;
  NiNode* spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle,
      fLockAngle, fLockDamagePickAngle, fPickBreakSecs;
  BSSoundHandle hPickTensionSound;
  float fSweetSpotCenter, fSweetSpotLength, fPartialPickLength;
  unsigned uiPicksBroken;
  bool bModelsInit, bAnimating, bTurningLock, bMenuCleanedUp,
      bTutorialMenuOpening, bCrimeDetected, VATSWasEnabled, VATSDepthTestMask;

protected:
  void RotateLockpick(float afAngleDelta);
  void RotateLockpickModel(float afAngle) throw();
};

// src: PC_PDB_2019 0x14129e2c0
void LockpickingMenu::RotateLockpick(float afAngleDelta) {
  float fStep = fPickMaxAngle_uValue_str * 0.2f;
  float fOldStep = fmodf(fPickAngle, fStep);
  fPickAngle -= afAngleDelta;
  float fMax = fPickMaxAngle_uValue_str;
  float fMin = -fMax;
  if (fPickAngle > fMax)
    fPickAngle = fMax;
  else if (fPickAngle < fMin)
    fPickAngle = fMin;
  if (pPickBendAnim)
    pPickBendAnim->SetPhase(
        (pPickBendAnim->m_fEndKeyTime - pPickBendAnim->m_fBeginKeyTime) *
                (LockpickingMenu_fPickHealth_S * 0.01f) +
            pPickBendAnim->m_fBeginKeyTime,
        false);
  RotateLockpickModel(fPickAngle);
  float fNewStep = fmodf(fPickAngle, fStep);
  if ((((afAngleDelta > 0.0f && fOldStep > fNewStep) ||
        (afAngleDelta < 0.0f && fNewStep > fOldStep)) &&
       BSRandom::UnsignedInt(10) == 0) ||
      (afAngleDelta != 0.0f && fprevAngleDelta == 0.0f))
    UIUtils::PlayMenuSound("UILockpickingPickMovement");
  Value param(fPickAngle);
  menuObj.Invoke("UpdatePickAngle", &param, 1);
  fprevAngleDelta = afAngleDelta;
}
}   // namespace ns_LockpickingMenu_RotateLockpick

// @f4 0x14129e490  game/interface/menus/LockpickingMenu.cpp:618
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_LockpickingMenu_RotateLockpickModel {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

namespace DirectX {
// src: PC_PDB_2019 0x14018a1b0
// @f4-second-body 0x14018a1b0
void XMScalarSinCos(float* pSin, float* pCos, float Value) {
    const float pi = 3.141592654f;
    float turns = Value * 0.159154943f;
    int wholeTurns = static_cast<int>(Value >= 0.0f ? turns + 0.5f : turns - 0.5f);
    float y = Value - 6.283185307f * static_cast<float>(wholeTurns);
    float sign;
    if (y > 1.570796327f) {
        y = pi - y;
        sign = -1.0f;
    } else if (y < -1.570796327f) {
        y = -pi - y;
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    float y2 = y * y;
    *pSin = (((((-2.3889859e-8f * y2 + 2.7525562e-6f) * y2 - 0.00019840874f)
            * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;
    *pCos = (((((-2.6051615e-7f * y2 + 2.4760495e-5f) * y2 - 0.0013888378f)
            * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f) * sign;
}
}
extern const __m128 DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern float DEG_TO_RAD_LockpickingMenu, fLockMaxAngle_uValue_str, fLockCenterOffset_uValue_str, fLockRotCenterOffsetX_uValue_str, fLockRotCenterOffsetZ_uValue_str;

class NiUpdateData {
public:
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData() : fTime(0.f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
// The handle points to the resource entry. Only its node at offset 0x20 is read.
struct PickModel {
  char resourceData[0x20];
  NiPointer<NiNode> node;
};

static inline NiMatrix3 RotationY(float angle) {
  float sine, cosine;
  DirectX::XMScalarSinCos(&sine, &cosine, angle);
  __m128 forward = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), _MM_SHUFFLE(3,0,3,0));
  __m128 right = _mm_mul_ps(_mm_shuffle_ps(forward, forward, _MM_SHUFFLE(3,0,1,2)), DirectX_g_XMNegateZ);
  NiMatrix3 rotation;
  _mm_store_ps(rotation.m_pEntry[0].m_pt, right);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, DirectX_g_XMIdentityR1);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, forward);
  return rotation;
}

static __forceinline NiMatrix3 Product(const NiMatrix3 &orig, const NiMatrix3 &rotation) {
  NiMatrix3 product;
  __m128 axisX = _mm_load_ps(rotation.m_pEntry[0].m_pt);
  __m128 axisY = _mm_load_ps(rotation.m_pEntry[1].m_pt);
  __m128 axisZ = _mm_load_ps(rotation.m_pEntry[2].m_pt);
  __m128 row0 = _mm_load_ps(orig.m_pEntry[0].m_pt);
  __m128 row1 = _mm_load_ps(orig.m_pEntry[1].m_pt);
  // Q14: Keep the first weighted axis in a matrix row before accumulating.
  NiPoint4 x0;
  _mm_store_ps(x0.m_pt, _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0), axisX));
  __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axisY);
  __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axisZ);
  __m128 xy0 = _mm_add_ps(_mm_load_ps(x0.m_pt), y0);
  __m128 result0 = _mm_add_ps(xy0, z0);
  _mm_store_ps(product.m_pEntry[0].m_pt, result0);
  __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0), axisX);
  __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axisY);
  __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axisZ);
  __m128 xy1 = _mm_add_ps(x1, y1);
  __m128 result1 = _mm_add_ps(xy1, z1);
  _mm_store_ps(product.m_pEntry[1].m_pt, result1);
  __m128 row2 = _mm_load_ps(orig.m_pEntry[2].m_pt);
  __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0), axisX);
  __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axisY);
  __m128 xy2 = _mm_add_ps(x2, y2);
  __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axisZ);
  __m128 result2 = _mm_add_ps(xy2, z2);
  _mm_store_ps(product.m_pEntry[2].m_pt, result2);
  return product;
}


class LockpickingMenu {
protected:
  char menuBase[0xe0];
  NiMatrix3 OrigPickRotate;
  NiPoint3 OrigPickTranslate;
  NiControllerManager *pLockAnimManager;
  NiControllerSequence *pLockIntroAnim, *pLockRotateAnim;
  NiControllerManager *pPickAnimManager;
  NiControllerSequence *pPickIntroAnim, *pPickBendAnim, *pPickBreakAnim;
  NiControllerSequence *pCurrPickAnim, *pCurrLockAnim;
  // Both resource handles occupy one pointer slot.
  PickModel *hLockModel, *hPickModel;
  NiPointer<NiNode> spLockRoot;
  float fCurrPickAnimElapsedSecs, fCurrLockAnimElapsedSecs, fPickAngle, fLockAngle;
  void RotateLockpickModel(float afAngle);
};

// src: PC_PDB_2019 0x14129e490
void LockpickingMenu::RotateLockpickModel(float afAngle) {
  PickModel *model = hPickModel;
  if (!model || !model->node)
    return;
  NiUpdateData UpdateData;
  NiPoint3 delta = -OrigPickTranslate + NiPoint3(fLockRotCenterOffsetX_uValue_str, 0.f, fLockRotCenterOffsetZ_uValue_str);
  NiMatrix3 rotation = RotationY(-(afAngle * DEG_TO_RAD_LockpickingMenu));
  float lockAngle = (fLockMaxAngle_uValue_str - fLockAngle) * DEG_TO_RAD_LockpickingMenu;
  NiPoint3 direction;
  direction.x = cosf(lockAngle);
  direction.y = 0.f;
  direction.z = sinf(lockAngle);
  NiPoint3 scaled = fLockCenterOffset_uValue_str * direction;
  __declspec(align(16)) NiPoint3A center;
  center.x = scaled.x;
  center.y = scaled.y;
  center.z = scaled.z;
  __declspec(align(16)) NiPoint3A translation(OrigPickTranslate + delta - rotation * delta);
  __m128 sum = _mm_add_ps(center, translation);
  model->node->m_kLocal.m_Translate = NiPoint3(sum.m128_f32[0], sum.m128_f32[1], sum.m128_f32[2]);
  NiMatrix3 product = Product(OrigPickRotate, rotation);
  __m128 row1 = _mm_load_ps(product.m_pEntry[1].m_pt);
  __m128 row2 = _mm_load_ps(product.m_pEntry[2].m_pt);
  NiMatrix3 &result = hPickModel->node->m_kLocal.m_Rotate;
  // Q14: Start the second row before finishing the first.
  result.m_pEntry[0].v.x = product.m_pEntry[0].v.x;
  _mm_store_ss(&result.m_pEntry[1].v.x, row1);
  result.m_pEntry[0].v.y = product.m_pEntry[0].v.y;
  result.m_pEntry[0].v.z = product.m_pEntry[0].v.z;
  result.m_pEntry[0].v.w = product.m_pEntry[0].v.w;
  _mm_store_ss(&result.m_pEntry[1].v.y, _mm_shuffle_ps(row1, row1, 0x55));
  _mm_store_ss(&result.m_pEntry[1].v.z, _mm_shuffle_ps(row1, row1, 0xaa));
  result.m_pEntry[1].v.w = row1.m128_f32[3];
  _mm_store_ss(&result.m_pEntry[2].v.x, row2);
  _mm_store_ss(&result.m_pEntry[2].v.y, _mm_shuffle_ps(row2, row2, 0x55));
  _mm_store_ss(&result.m_pEntry[2].v.z, _mm_shuffle_ps(row2, row2, 0xaa));
  result.m_pEntry[2].v.w = row2.m128_f32[3];
  NiAVObject_Update(hPickModel->node, UpdateData);
}
}   // namespace ns_LockpickingMenu_RotateLockpickModel
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x14129eae0  game/interface/menus/LockpickingMenu.cpp:1030
// src: PC_PDB_2019 0x14129eae0
// LockpickingMenu::RotateLockInputHelper: while the turn input is held, turns the lock (playing the cylinder sound on
// the first frame); on release, stops the pick tension sound and the rumble.

extern SettingT<INISettingCollection> fLockRotationSpeed;   // "fLockRotationSpeed:Interface"
extern float appTimer_fRealTimeDelta;          // frame time in seconds
extern unsigned int LockpickingMenu_uiPickDamageRumbleID_S;   // the lockpicking rumble handle


// BSSoundHandle::Stop
bool BSSoundHandle_Stop(BSSoundHandle* apHandle);

namespace UIUtils
{
    void PlayMenuSound(const char* apSoundName);
}

namespace Rumble
{
    void ModifyContinuous(unsigned int auiHandle, float afIntensity);
}

// src: PC_PDB_2019 (LockpickingMenu, reduced to the members this function uses)
class LockpickingMenu
{
protected:
    void CalculateDamagePickAngle();
    void RotateLock(float afAngle);
    void RotateLockInputHelper(float afInputVal);

    char          unk000[0x198];
    BSSoundHandle hPickTensionSound;   // 198
    float         fSweetSpotCenter;    // 1A0
    float         fSweetSpotLength;    // 1A4
    float         fPartialPickLength;  // 1A8
    unsigned int  uiPicksBroken;       // 1AC
    bool          bModelsInit;         // 1B0
    bool          bAnimating;          // 1B1
    bool          bTurningLock;        // 1B2
};

void LockpickingMenu::RotateLockInputHelper(float afInputVal)
{
    if (afInputVal != 0.0f)
    {
        if (!bTurningLock)
        {
            CalculateDamagePickAngle();
            UIUtils::PlayMenuSound("UILockpickingCylinderTurn");
        }
        RotateLock(fabsf(afInputVal) * fLockRotationSpeed.uValue.f * appTimer_fRealTimeDelta);
        bTurningLock = true;
    }
    else
    {
        BSSoundHandle_Stop(&hPickTensionSound);
        Rumble::ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
        bTurningLock = false;
    }
}
