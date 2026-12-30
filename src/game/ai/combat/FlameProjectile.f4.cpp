// Functions of game/ai/combat/FlameProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/CFilter.h"
#include "hknpCollisionTypes.h"
#include "NiPoint3A.h"

// @f4 0x140fb7f30  game/ai/combat/FlameProjectile.cpp:300
class TESObjectREFR;
class HandleManager;

template <int Bits, int GenBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle;
};

class TESForm
{
public:
    virtual ~TESForm();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetActor()
    {
        return (formType == 0x41) ? this : 0;
    }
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
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr)
    {
        if (arHandle.handle.handle == 0)
        {
            arSmartPtr = 0;
            return false;
        }
        Manager::Lock();
        BSHandleRefObject* obj = 0;
        bool ok = false;
        if (Manager::Validate(arHandle.handle.handle))
        {
            ok = Manager::Lookup(arHandle.handle.handle, obj);
            if (!ok)
            {
                Manager::LogError(arHandle.handle.handle);
                obj = Manager::GetEntry(arHandle.handle.handle & 0x1fffff);
            }
        }
        if (ok && obj)
        {
            arSmartPtr = static_cast<T*>(obj);
        }
        else
        {
            arHandle.handle.handle = 0;
            arSmartPtr = 0;
            ok = false;
        }
        Manager::Unlock();
        return ok;
    }

    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPtr)
    {
        if (arHandle.handle.handle == 0)
        {
            arSmartPtr = 0;
            return false;
        }
        Manager::Lock();
        BSHandleRefObject* obj = 0;
        bool ok = false;
        if (Manager::Validate(arHandle.handle.handle))
        {
            ok = Manager::Lookup(arHandle.handle.handle, obj);
            if (!ok)
            {
                Manager::LogError(arHandle.handle.handle);
                obj = Manager::GetEntry(arHandle.handle.handle & 0x1fffff);
            }
        }
        if (ok && obj)
        {
            arSmartPtr = static_cast<T*>(obj);
        }
        else
        {
            arSmartPtr = 0;
            ok = false;
        }
        Manager::Unlock();
        return ok;
    }
};


class Projectile
{
public:
    struct ImpactCreation
    {
        NiPoint3A ContactPoint;
        NiPoint3A ContactNormal;
        TESObjectREFR* pCollidee;
        CFilter CollisionFilter;
        hknpBodyId CollisionBodyId;
        unsigned int iCollisionShapeKey;
        bool bSpellCast;
        bool bBackface;
        bool bTrigger;
    };

    struct ImpactData
    {
        uint64_t unk00, SourceFiles_pArray, unk10, unk18;
        BSPointerHandle<TESObjectREFR> Collidee;
        uint32_t unk24;
        uint64_t unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    };

protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);
    static bool IsValidImpact(TESObjectREFR* apCollidee, CFilter aFilter, Projectile* apProjectile, hknpBodyId aBodyId);
    BSPointerHandle<TESObjectREFR> GetShooter() const { return Shooter; }

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108;
    ImpactData* pImpacts;
    uint32_t uiImpactCapacity;
    uint32_t uiImpactPad;
    uint32_t uiImpactCount;
    uint32_t unk124;
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0;
    BSPointerHandle<TESObjectREFR> Shooter;
};

class FlameProjectile : public Projectile
{
protected:
    virtual unsigned int AddImpact(const Projectile::ImpactCreation& arCData);
};

// src: PC_PDB_2019 0x140fb7f30
unsigned int FlameProjectile::AddImpact(const Projectile::ImpactCreation& arCData)
{
    unsigned int result = 0xffffffff;
    NiPointer<TESObjectREFR> spshooter;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(GetShooter(), spshooter);

    if ((!arCData.pCollidee || arCData.pCollidee != spshooter) &&
        Projectile::IsValidImpact(arCData.pCollidee, arCData.CollisionFilter, this, arCData.CollisionBodyId))
    {
        bool bNotFound = true;
        for (unsigned int i = 0; i < uiImpactCount && bNotFound; ++i)
        {
            NiPointer<TESObjectREFR> spcollidee;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pImpacts[i].Collidee, spcollidee);
            if (arCData.pCollidee == spcollidee)
            {
                bNotFound = false;
                if (!arCData.pCollidee || !arCData.pCollidee->GetActor())
                    result = i;
            }
        }

        if (bNotFound)
            result = Projectile::AddImpact(arCData);
    }

    return result;
}
