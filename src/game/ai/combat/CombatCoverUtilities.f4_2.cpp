// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "shared/ActorStance.h"
#include "shared/HandleManager.h"
#include "shared/CombatRange.h"
#include "TESForm.h"
#include "NiPointer.h"

// @f4 0x14100a0f0  game/ai/combat/CombatCoverUtilities.cpp:821
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverSearchData_CheckAim {
#define NIPOINT3_SPECIAL_MEMBERS


// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() {}      // src: reasoned (a user constructor: the index is returned through a hidden pointer)

    // src: reasoned name (two equip indexes are the same slot)
    bool operator!=(const BGSEquipIndex& arIndex) const { return uiIndex != arIndex.uiIndex; }

    unsigned int uiIndex;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (ACTOR_STANCE_LOCATION; only the first value is used here)
enum ACTOR_STANCE_LOCATION
{
    ACTOR_STANCE_LOCATION_0 = 0     // src: reasoned name (the first stance location; its PDB name is not known)
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (hCurrentCombatTarget at 380)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dfff60
    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    // src: PC_PDB_2019 0x140e04c40
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance, const NiPoint3& arLocation,
        const NiPoint3& arAngle, NiPoint3& arStanceLocation) const;

    uint8_t pad30[0x380 - 0x30];
    BSPointerHandle<Actor> hCurrentCombatTarget;    // 380
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer holds one reference)
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (numbered stand-ins in front of the exact aim check in virtual slot 0b)
class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arAttackLocation,
        const NiPoint3& arAngle, const NiPoint3& arTargetLocation) const;   // 58
};

// src: PC_PDB_2019 (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    // src: reasoned name (one flag bit, by its mask)
    bool IsSet(T aiMask) const { return (Flags & aiMask) != 0; }

    T Flags;
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    // src: PC_PDB_2019 0x140ff2e80
    static bool CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
        const NiPoint3& arAttackLocation, const NiPoint3& arAngle, const NiPoint3& arTargetLocation,
        NiPoint3& arFireLocation);
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b1af0
    static bool CalculateExactLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFireLocation,
        const NiPoint3& arTargetLocation, int aiCollisionLayer);
};

// src: reasoned name (the empty equip index)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (CombatCoverSearchData, 0x78 bytes)
class CombatCoverSearchData
{
public:
    bool CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& arAttackLocation) const;

    BSPointerHandle<Actor> hActor;                  // 00
    CombatFlagsT<int> Flags;                        // 04
    CombatRange OptimalRange;                       // 08
    CombatRange MaximumRange;                       // 10
    float fActorRadius;                             // 18
    float fActorHighAttackOffset;                   // 1c
    float fActorLowAttackOffset;                    // 20
    float fActorSpeed;                              // 24
    unsigned char ucActorMinCoverHeight;            // 28
    unsigned char ucActorVeryLowCoverHeight;        // 29
    unsigned char ucActorLowCoverHeight;            // 2a
    unsigned char ucActorLowNarrowCoverHeight;      // 2b
    unsigned char ucActorMidCoverHeight;            // 2c
    unsigned char ucActorHighCoverHeight;           // 2d
    unsigned char ucActorStandCoverHeight;          // 2e
    unsigned char ucActorCrouchCoverHeight;         // 2f
    NiPoint3 ActorLocation;                         // 30
    NiPoint3 ThreatLocation;                        // 3c
    NiPoint3 ThreatAimLocation;                     // 48
    uint8_t SecondaryThreatArray[0x18];             // 54
    NiPointer<CombatAimController> spAimController; // 70
};

// src: PC_PDB_2019 0x14100a0f0
bool CombatCoverSearchData::CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& arAttackLocation) const
{
    bool bResult = true;
    if (spAimController)
        bResult = spAimController->CheckExactAim(arStance, arAttackLocation, NiPoint3(0.0f, 0.0f, afHeading), ThreatAimLocation);
    else if (Flags.IsSet(1)) {
        CombatHandlePtr<Actor> spactor(hActor);
        Actor* pActor = spactor;
        if (pActor) {
            BGSEquipIndex equipIndex = pActor->GetRangedWeaponEquipIndex();
            NiPoint3 aimLocation;
            if ((equipIndex != BGSEquipIndex_INVALID &&
                 CombatProjectileAimController::CalculateFireLocation(pActor, equipIndex, arStance, arAttackLocation,
                     NiPoint3(0.0f, 0.0f, afHeading), ThreatAimLocation, aimLocation)) ||
                (Flags.IsSet(4) &&
                 pActor->GetStanceLocation(ACTOR_STANCE_LOCATION_0, arStance, arAttackLocation, NiPoint3(0.0f, 0.0f, afHeading), aimLocation))) {
                bResult = CombatUtilities::CalculateExactLOS(pActor, CombatHandlePtr<Actor>(pActor->hCurrentCombatTarget),
                    aimLocation, ThreatAimLocation, -1);
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatCoverSearchData_CheckAim
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410116e0  game/ai/combat/CombatCoverUtilities.cpp:2811
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverActorUtilities_CheckCoverAim {
#define NIPOINT3_SPECIAL_MEMBERS

class CombatAimController;

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    BGSEquipIndex() {}      // src: reasoned (a user constructor: the index is returned through a hidden pointer)

    // src: reasoned name (two equip indexes are the same slot)
    bool operator!=(const BGSEquipIndex& arIndex) const { return uiIndex != arIndex.uiIndex; }

    unsigned int uiIndex;
};


// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (ACTOR_STANCE_LOCATION; only the first value is used here)
enum ACTOR_STANCE_LOCATION
{
    ACTOR_STANCE_LOCATION_0 = 0     // src: reasoned name (the first stance location; its PDB name is not known)
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (only the active aim controller at b0 is used here)
class CombatController
{
public:
    uint8_t pad00[0xb0];
    CombatAimController* pActiveAimController;     // b0

    // src: reasoned name (the aim controller in use)
    CombatAimController* GetActiveAimController() const { return pActiveAimController; }
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (pCombatController at 328, hCurrentCombatTarget at 380)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140dfff60
    BGSEquipIndex GetRangedWeaponEquipIndex() const;
    // src: PC_PDB_2019 0x140e04c40
    bool GetStanceLocation(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance, const NiPoint3& arLocation,
        const NiPoint3& arAngle, NiPoint3& arStanceLocation) const;

    uint8_t pad30[0x328 - 0x30];
    // src: reasoned name (the actor's combat controller; null out of combat)
    CombatController* GetCombatController() const { return pCombatController; }

    CombatController* pCombatController;            // 328
    uint8_t pad330[0x380 - 0x330];
    BSPointerHandle<Actor> hCurrentCombatTarget;    // 380
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    // src: reasoned name (looks the object up by a copy of its handle; the pointer holds one reference)
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (numbered stand-ins in front of the exact aim check in virtual slot 0b)
class CombatAimController
{
public:
    virtual ~CombatAimController();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arAttackLocation,
        const NiPoint3& arAngle, const NiPoint3& arTargetLocation) const;   // 58
};

// src: PC_PDB_2019 (CombatFlagsT<int>)
template <class T>
class CombatFlagsT
{
public:
    // src: reasoned name (one flag bit, by its mask)
    bool IsSet(T aiMask) const { return (Flags & aiMask) != 0; }

    T Flags;
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController
{
public:
    // src: PC_PDB_2019 0x140ff2e80
    static bool CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
        const NiPoint3& arAttackLocation, const NiPoint3& arAngle, const NiPoint3& arTargetLocation,
        NiPoint3& arFireLocation);
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b1af0
    static bool CalculateExactLOS(Actor* apActor, TESObjectREFR* apTarget, const NiPoint3& arFireLocation,
        const NiPoint3& arTargetLocation, int aiCollisionLayer);
};

// src: reasoned name (the empty equip index)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 0x141b8f780 (NiPoint3::GetZAngleFromVector; not in NiPoint3.h yet, so called by its address)
float NiPoint3_GetZAngleFromVector(const NiPoint3* apVector);

// src: reasoned name (calls NiPoint3::GetZAngleFromVector on a vector)
inline float GetZAngle(const NiPoint3& arVector)
{
    return NiPoint3_GetZAngleFromVector(&arVector);
}

// src: PC_PDB_2019 (CombatCoverEdge)
// src: reasoned layout (the edge's normal at 30)
class CombatCoverEdge
{
public:
    // src: reasoned name (the heading that faces into the cover: the angle of the reversed normal)
    float GetHeading() const
    {
        return GetZAngle(NiPoint3(-Normal.x, -Normal.y, -Normal.z));
    }

    uint8_t pad00[0x30];
    NiPoint3 Normal;                                // 30
    uint8_t pad3c[0x58 - 0x3c];
};

// src: PC_PDB_2019 (CombatCoverLocation, 0xc0 bytes)
class CombatCoverLocation
{
public:
    uint8_t pad00[0x10];                            // CombatObject base
    CombatCoverEdge CoverEdge;                      // 10
    uint8_t CoverEdgeSegment[0x18];                 // 68
    NiPoint3 CoverLocation;                         // 80
    NiPoint3 AttackLocation;                        // 8c
    NiPoint3 ThreatLocation;                        // 98
    BSPointerHandle<Actor> hActor;                  // a4
    int eActorStance;                               // a8  ACTOR_STANCE
    CombatFlagsT<int> Flags;                        // ac
    float fCoverOffset;                             // b0
    float fAttackOffset;                            // b4
    unsigned char ucMinHeight;                      // b8
    unsigned char ucMaxHeight;                      // b9
};

namespace CombatCoverActorUtilities
{
    bool CheckCoverAim(Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arThreatAimLocation);
}

// src: PC_PDB_2019 0x1410116e0
bool CombatCoverActorUtilities::CheckCoverAim(Actor* apActor, const CombatCoverLocation* apCoverLocation,
    const NiPoint3& arThreatAimLocation)
{
    ActorStance stance = { (unsigned char)apCoverLocation->eActorStance, 1, apCoverLocation->Flags.IsSet(8) };
    CombatController* pController = apActor->GetCombatController();
    CombatAimController* pAimController = pController ? pController->GetActiveAimController() : 0;
    if (pAimController)
        return pAimController->CheckExactAim(stance, apCoverLocation->AttackLocation,
            NiPoint3(0.0f, 0.0f, apCoverLocation->CoverEdge.GetHeading()), arThreatAimLocation);

    BGSEquipIndex equipIndex = apActor->GetRangedWeaponEquipIndex();
    NiPoint3 aimLocation;
    if ((equipIndex != BGSEquipIndex_INVALID &&
         CombatProjectileAimController::CalculateFireLocation(apActor, equipIndex, stance, apCoverLocation->AttackLocation,
             NiPoint3(0.0f, 0.0f, apCoverLocation->CoverEdge.GetHeading()), arThreatAimLocation, aimLocation)) ||
        apActor->GetStanceLocation(ACTOR_STANCE_LOCATION_0, stance, apCoverLocation->AttackLocation,
            NiPoint3(0.0f, 0.0f, apCoverLocation->CoverEdge.GetHeading()), aimLocation))
        return CombatUtilities::CalculateExactLOS(apActor, CombatHandlePtr<Actor>(apActor->hCurrentCombatTarget),
            aimLocation, arThreatAimLocation, -1);
    return false;
}
}   // namespace ns_CombatCoverActorUtilities_CheckCoverAim
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
