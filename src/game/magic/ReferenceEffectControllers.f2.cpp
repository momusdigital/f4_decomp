// Functions of game/magic/ReferenceEffectControllers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "shared/ReferenceEffectController.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSEquipSlot.h"
#include "types/NiCamera.h"
#include "NiAVObject.h"

// @f4 0x140c7ded0  game/magic/ReferenceEffectControllers.cpp:651
class NiUpdateData;

namespace MagicSystem
{
    enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    uint32_t uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPtr; if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0) delete p;
    }
    T* pPtr;
};

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0) {}
    float fTime;
    NiCamera* pCamera;
    uint64_t uiFlags;
    uint32_t uiRenderObjects;
};




class ActorMagicCaster
{
public:
    virtual void v00(); virtual void Update(); virtual void CastSpellImmediate(); virtual void FindTouchTarget(); virtual void RequestCastImpl(); virtual void StartChargeImpl();
    virtual void StartReadyImpl(); virtual void StartCastImpl(); virtual void FinishCastImpl(); virtual void InterruptCastImpl(); virtual void SpellCast(); virtual void CheckCast();
    virtual void GetCasterStatsObject(); virtual void GetCasterAsActor(); virtual void GetCasterObjectReference(); virtual void GetMagicNode(); virtual void ClearMagicNode(); virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl(); virtual void DeselectSpellImpl(); virtual void SetSkipCheckCast(); virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
};

class TESObjectREFR
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    const BGSEquipSlot* GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

extern const float real_7f7fffff;

static inline float GetDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x; float fY = arA.y - arB.y; float fZ = arA.z - arB.z;
    return sqrtf(fX * fX + fY * fY + fZ * fZ);
}

class WeaponEnchantmentController : public ReferenceEffectController
{
public:
    virtual void HandleEvent(); virtual void GetElapsedTime(); virtual void GetScale(); virtual void SwitchAttachedRoot(); virtual void GetSourcePosition();
    virtual void GetUseSourcePosition(); virtual void GetNoInitialFlare(); virtual void GetEffectPersists(); virtual void GetGoryVisuals(); virtual void RemoveHitEffect(); virtual void GetTargetReference();
    virtual void GetHitEffectArt(); virtual void GetHitEffectShader(); virtual void GetManagerHandlesSaveLoad();
    virtual NiAVObject* GetAttachRoot();
    virtual float GetParticleAttachExtent();

    ActorMagicCaster* pCaster;
    Actor* pTarget;
};

// Built with /fp:fast (one of the pack's accepted flag sets): plain sqrtf of the scalar sum then emits sqrtps.
// src: PC_PDB_2019 0x140c7ded0
float WeaponEnchantmentController::GetParticleAttachExtent()
{
    MagicSystem::CastingSource eSource = pCaster->GetCastingSource();
    Actor* pActor = pTarget;
    if (pActor->GetCurrentWeapon(pActor->GetEquipIndex(pActor->GetMagicEquipSlot(eSource))).pObject)
    {
        NiAVObject* pRoot = GetAttachRoot();
        if (pRoot)
        {
            if (pRoot->m_kWorldBound.m_fRadius <= 0.0f)
            {
                NiUpdateData data;
                pRoot->Update(data);
            }
            return GetDistance(pRoot->m_kWorldBound.m_kCenter, pRoot->m_kWorld.m_Translate) + pRoot->m_kWorldBound.m_fRadius;
        }
    }
    return real_7f7fffff;
}
