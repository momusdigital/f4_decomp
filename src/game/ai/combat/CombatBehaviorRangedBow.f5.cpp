// Functions of game/ai/combat/CombatBehaviorRangedBow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/CombatBehaviorContext.h"

// @f4 0x141188850  game/ai/combat/CombatBehaviorRangedBow.cpp:95
namespace ns_CombatBehaviorContextBow_BowDrawn {
class HandleManager;

template <int Bits, int GenBits>
class BSUntypedPointerHandle { public: uint32_t handle; };

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle { public: Handle handle; };




template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer() {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject) pObject->IncRefCount();
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = pObject;
        }
        return *this;
    }
    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class HandleManager
{
public:
    static bool Lookup(uint32_t handle, BSHandleRefObject*& outObj);
    static void Lock();
    static void Unlock();
    static bool Validate(uint32_t handle);
    static void LogError(uint32_t handle);
    static BSHandleRefObject* GetEntry(uint32_t index);
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr)
    {
        if (arHandle.handle.handle == 0) { arSmartPtr = 0; return false; }
        Manager::Lock();
        BSHandleRefObject* obj = 0;
        bool ok = false;
        if (Manager::Validate(arHandle.handle.handle)) {
            ok = Manager::Lookup(arHandle.handle.handle, obj);
            if (!ok) {
                Manager::LogError(arHandle.handle.handle);
                obj = Manager::GetEntry(arHandle.handle.handle & 0x1fffff);
            }
        }
        if (ok && obj) arSmartPtr = static_cast<T*>(obj);
        else { arSmartPtr = 0; ok = false; }
        Manager::Unlock();
        return ok;
    }
};

struct CombatController
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060;
    BSPointerHandle<Actor> hAttacker;
    uint32_t hTarget_iBits;
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8;
    uint64_t unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;
    uint64_t unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128;
    uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
    uint64_t unk170;
    Actor* pAttacker;
};

struct CombatBehaviorController
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, uiOwnerID, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    CombatController* pCombatController;
};

struct CombatBehaviorThread
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
extern const BSFixedString FixedStrings_strArrowRelease;

struct BGSEquipIndex { int32_t iIndex; };

class ActionInput
{
public:
    struct Data
    {
        BGSEquipIndex EquipIndex;
        Data(BGSEquipIndex aIdx) { EquipIndex.iIndex = aIdx.iIndex; }
    };
};

class CombatAnimation
{
public:
    enum ANIM { ANIM_BOW_RELEASE = 10 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, uiOwnerID, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88;
    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
    ~CombatAnimation();
    bool Check();
    bool GetEventData(const BSFixedString& arEventName, float& arValue);
};

class CombatProjectileAimController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t uiOwnerID;
    uint32_t uiFlags;
    uint64_t unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70;
    uint64_t unk78, unk80, unk88, unk90, unk98, unkA0;
    float fReleaseTime;
    uint32_t Range_fMinRange;
    void SetBowDrawn() { uiFlags |= 0x100; }
    float GetReleaseTime() const { return fReleaseTime; }
    void SetReleaseTime(float f) { fReleaseTime = f; }
};


class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow>
{
public:
    NiPointer<CombatProjectileAimController> spAimController;
    BGSEquipIndex EquipIndex;
    void BowDrawn();
};


struct CombatActorReference { Actor* pActor; BSPointerHandle<Actor> hActor; };
struct CombatHandlePtr
{
    NiPointer<Actor> spObject;
    Actor* pObject;
    CombatActorReference ref;
    CombatHandlePtr(Actor* apActor, const BSPointerHandle<Actor>& arHandle)
    {
        ref.hActor = arHandle;
        ref.pActor = apActor;
        if (ref.hActor.handle.handle != 0)
        {
            spObject.m_pObject = 0;
            const BSPointerHandle<Actor>& ch = ref.hActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ch, spObject);
            pObject = spObject.get();
        }
        else
        {
            spObject.m_pObject = 0;
            pObject = ref.pActor;
        }
    }
    operator Actor*() const { return pObject; }
};
// src: PC_PDB_2019 0x141188850
void CombatBehaviorContextBow::BowDrawn()
{
    if (spAimController)
    {
        spAimController->SetBowDrawn();
        if (spAimController->GetReleaseTime() == 0.0f)
        {
            CombatController* pCtrl = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            BSPointerHandle<Actor> hAttacker = pCtrl->hAttacker;
            Actor* pAttacker = pCtrl->pAttacker;
            CombatHandlePtr spattacker(pAttacker, pAttacker ? BSUntypedPointerHandle_21_5_hNull : hAttacker);
            CombatAnimation releaseAnim(spattacker, CombatAnimation::ANIM_BOW_RELEASE, ActionInput::Data(EquipIndex));
            float ftime = 0.0f;
            if (releaseAnim.Check() && releaseAnim.GetEventData(FixedStrings_strArrowRelease, ftime))
                spAimController->SetReleaseTime(ftime);
        }
    }
}
}   // namespace ns_CombatBehaviorContextBow_BowDrawn
