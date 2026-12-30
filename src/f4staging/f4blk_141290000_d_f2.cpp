// src/f4staging/f4blk_141290000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14129dc00
namespace f4m_14129dc00 {
class NiNode;

class NiControllerSequence {
public:
    virtual ~NiControllerSequence();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual bool Deactivate(float afEaseOutTime, bool abTransition);  // +0x140
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float fBeginKeyTime;  // +0x48
    float fEndKeyTime;    // +0x4c
};

class NiControllerManager;

struct NiUpdateData {
    float fTime;
    void* pCamera;
    uint32_t uiFlags;
    uint32_t uiFlags2;
    uint32_t uiCount;

    NiUpdateData(float afTime) : fTime(afTime), pCamera(0), uiFlags(1), uiFlags2(0), uiCount(0) {}
};

void ProcessForwardableRequest(void* apObject, void* apData);

template <class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};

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

extern float DAT_145b5b6d4;

class GameMenuBase {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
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
            fCurrPickAnimElapsedSecs += DAT_145b5b6d4;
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
            fCurrLockAnimElapsedSecs += DAT_145b5b6d4;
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
}   // namespace f4m_14129dc00

// @f4 0x14129dea0
namespace f4m_14129dea0 {
extern float DAT_1438087d8;     // 90.0f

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
        fLockDamagePickAngle = DAT_1438087d8;
    else if (!(diff > halfSweet + fPartialPickLength))
        fLockDamagePickAngle = DAT_1438087d8 + (0.0f - DAT_1438087d8) * ((diff - halfSweet) / fPartialPickLength);
    else
        fLockDamagePickAngle = 0.0f;
}
}   // namespace f4m_14129dea0

// @f4 0x14129df30
namespace f4m_14129df30 {
class Actor;
class ActorValueInfo;
class BSGFxShaderFXTarget;
class BSFixedString;
class ExtraDataList;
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

class BSInputEventUser {
protected:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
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

class NiMatrix3 {
    float rows[3][4];
};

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

void FUN_141ac8110(BSSoundHandle*);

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

void FUN_141b10d00(BSTArrayBase*);
void FUN_141b10fc0(BSTArrayBase*);

// src: reasoned name for the inline storage used by the removed stacks
class RemovedItemStacks : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    RemovedItemStacks() {
        capacity = 0;
        local = 1;
        FUN_141b10d00(this);
    }

    void Release() {
        if (local || heapData) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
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

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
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

void FUN_140ec2130(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
void FUN_140ec2180(PlayerCharacter::ScopedInventoryChangeMessageContext*);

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

extern PlayerCharacter* DAT_145aa4388;
extern TESObjectREFR* DAT_145adbeb8;
extern TESBoundObject* DAT_1459d6f60;
extern UIMessageQueue* DAT_1458d0ac8;
extern float DAT_143808724;
extern uint32_t DAT_143808728;
extern uint32_t DAT_14380872c;
extern float DAT_145b5b6d4;
extern const float DAT_142c4b1b4;
extern const float DAT_142c49180;
extern const float DAT_142c66a60;
extern const float DAT_142c4b1a0;
extern const float DAT_142c89538;
extern const float DAT_142c4b198;
extern const float DAT_142c69644;

// src: PC_PDB_2019 0x14129df30
void LockpickingMenu::DamageLockpick() {
    float funbreakable = 0.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kUnbreakableLockpicks, DAT_145aa4388,
        &funbreakable);

    if (funbreakable == 0.0f && fPickBreakSecs == 0.0f) {
        DAT_143808724 = 0.0f;
    } else {
        if (funbreakable == 0.0f) {
            DAT_143808724 -= (100.0f / fPickBreakSecs) * DAT_145b5b6d4;
        }

        if (DAT_143808724 > 100.0f) {
            DAT_143808724 = 100.0f;
        } else if (!(DAT_143808724 >= 0.0f)) {
            DAT_143808724 = 0.0f;
        }
    }

    Scaleform::GFx::Value param(DAT_143808724);
    menuObj.Invoke("UpdatePickHealth", 0, &param, 1);

    if (DAT_143808724 == 0.0f) {
        FUN_141ac8110(&hPickTensionSound);
        UIUtils::PlayMenuSound("UILockpickingPickBreak");
        pPickBendAnim->Update(0.0f, false);
        PlayAnimation(pPickAnimManager, pPickBreakAnim);
        Rumble::ModifyContinuous(DAT_143808728, 0.0f);
        Rumble::ModifyContinuous(DAT_14380872c, 0.0f);
        fPickAngle = 0.0f;

        if (DAT_145adbeb8) {
            PlayerCharacter* player = DAT_145aa4388;
            ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().Lockpicking();
            typedef void (*UseSkillFunction)(PlayerCharacter*, ActorValueInfo*, float, TESObjectREFR*);
            const uintptr_t* virtualFunctions = player->virtualFunctions;
            float usage = GamePlayFormulas::GetLockPickBrokenSkillUsage();
            reinterpret_cast<UseSkillFunction>(virtualFunctions[PlayerCharacter::kUseSkill])(
                player, skill, usage, DAT_145adbeb8);

            TESObjectREFR::RemoveItemData data(DAT_1459d6f60, 1);
            {
                PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
                FUN_140ec2130(&scopedMessageContext, true, false);
                DAT_145aa4388->RemoveItem(data);
                FUN_140ec2180(&scopedMessageContext);
            }
            ++uiPicksBroken;
            DAT_143808724 = 100.0f;
            if (CheckForLockpickingCrime()) {
                UIMessageQueue* queue = DAT_1458d0ac8;
                const BSFixedString& menuName = InterfaceStrings::QLockpickingMenu();
                queue->AddMessage(menuName, kHide);
            }
            data.stacks.Release();
        }
    } else {
        RotateLockpickModel(BSRandom::Float0To1() * DAT_142c4b1b4 - DAT_142c49180 + fPickAngle);
        float lockAngle;
        if (0.0f == fLockAngle) {
            lockAngle = BSRandom::Float0To1() * DAT_142c66a60 + fLockAngle;
        } else {
            lockAngle = BSRandom::Float0To1() + (fLockAngle - DAT_142c4b1a0);
        }
        RotateLockModel(lockAngle);
        float pickHealthRumble = DAT_143808724;
        pickHealthRumble *= 0.01f;
        pickHealthRumble *= DAT_142c69644;
        Rumble::ModifyContinuous(DAT_14380872c, DAT_142c89538 - pickHealthRumble);
    }
    param.ReleaseManagedValue();
}
}   // namespace f4m_14129df30
