// Functions of game/ai/Actor_Combat in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "shared/ActorStance.h"
#include "shared/BGSEquipIndex.h"

// @f4 0x140dfd890  game/ai/Actor_Combat.cpp:2712
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_UseAmmo {
#define BSTARRAY_SPECIAL_MEMBERS

class Actor;
class BGSAction;
class BGSInventoryList;
class BGSEquipSlot;
class BipedAnim;
class BSTSmartPointerIntrusiveRefCountDummy;
class ExtraDataList;
class HandleManager;
class NiPoint3;
class TESBoundObject;
class TESObjectCELL;
class TESObjectWEAP;
class TESAmmo;
class TBO_InstanceData;
struct LOADED_REF_DATA;

// src: PDB 1.10.155 (enum names)
enum BIPED_OBJECT
{
};

enum ATTACK_STATE_ENUM
{
};

enum ITEM_REMOVE_REASON
{
};

struct BSContainer
{
    enum ForEachResult
    {
    };
};

// src: PDB 1.10.155 (NiPointer member)
// src: PDB 1.10.155 (BSUntypedPointerHandle<21,5> layout)
template<int Bits, int AgeBits> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    static const BSUntypedPointerHandle<21, 5> hNull;

    unsigned int iBits;   // 0x0
};

// src: PDB 1.10.155 (BSPointerHandle member)
template<class TObject, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() : THandle()
    {
    }

    BSPointerHandle(const THandle& handle) : THandle(handle)
    {
    }

    BSPointerHandle(const BSPointerHandle& rhs) : THandle(rhs)
    {
    }

    BSPointerHandle& operator=(const BSPointerHandle& rhs)
    {
        this->iBits = rhs.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (BSPointerHandleManagerInterface member)
template<class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef TObject PointerObject;
    typedef BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > HandleObject;

    static bool GetSmartPointer(const HandleObject& handle, NiPointer<TObject>& smartPointer);
};

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template<class THandle> class BSPointerHandleManager;
template<> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Q14: stand-in body of the out-of-line handle look-up (the template's body as its Actor instantiation reads; it only reads the handle and writes the pointer)
template<class TObject, class TManager>
bool BSPointerHandleManagerInterface<TObject, TManager>::GetSmartPointer(const HandleObject& aHandle, NiPointer<TObject>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
        const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
        const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
        spSmartPointerOut = static_cast<TObject*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (BSPointerHandleSmartPointer member)
template<class TPointerManager>
class BSPointerHandleSmartPointer : public NiPointer<typename TPointerManager::PointerObject>
{
public:
    typedef typename TPointerManager::HandleObject HandleObject;

    BSPointerHandleSmartPointer(HandleObject handle)
    {
        TPointerManager::GetSmartPointer(handle, *this);
    }
};

// src: PDB 1.10.155 (BSTSmartPointerIntrusiveRefCount member)
template<class TRefCountedObject>
struct BSTSmartPointerIntrusiveRefCount
{
    static TRefCountedObject* Acquire(TRefCountedObject* object)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        return object;
    }

    static void DecRef(TRefCountedObject* object)
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
        {
            object->~TRefCountedObject();
            MemoryManager::Instance().Deallocate(object, false);
        }
    }
};

// src: PDB 1.10.155 (BSTSmartPointer member)
template<class TObject, template<class TRefCountedObject> class TRefCountTrait>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0)
    {
    }

    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(TRefCountTrait<TObject>::Acquire(rhs.pPtr))
    {
    }

    ~BSTSmartPointer()
    {
        TRefCountTrait<TObject>::DecRef(pPtr);
    }

    TObject* operator->() const
    {
        return pPtr;
    }

    bool operator!=(const BSTSmartPointer& rhs) const
    {
        return pPtr != rhs.pPtr;
    }

    TObject* pPtr;   // 0x0
};

// src: PDB 1.10.155 (BipedAnim members used here)
class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();

    bool SetBipObjectGraphVar(BIPED_OBJECT object, const BSFixedString& name, int value);
    bool SetBipObjectGraphVar(BIPED_OBJECT object, const BSFixedString& name, float value);

private:
    uint8_t unknown008[0x1e50];
};

// src: PDB 1.10.155 (TESBoundObject layout, cut to this function)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];   // 0x20..0x68
};

// src: PDB 1.10.155 (TESObjectWEAP layout, cut to this function)
class TESObjectWEAP : public TESBoundObject
{
public:
    uint8_t unknown068[0x240];   // 0x68..0x2a8
    uint32_t WeaponData_uiFlags;   // 0x2a8
    uint8_t unknown2ac[0x1c];   // 0x2ac..0x2c8
    uint16_t WeaponData_usAmmoCapacity;   // 0x2c8
    uint8_t unknown2ca[5];   // 0x2ca..0x2cf
    uint8_t WeaponData_eType;   // 0x2cf
    uint8_t unknown2d0[0x30];   // 0x2d0..0x300
};

// src: PDB 1.10.155 (TESAmmo layout, cut to this function)
class TESAmmo : public TESBoundObject
{
public:
    uint8_t unknown068[0x100];   // 0x68..0x168
    unsigned int data_uiHealth;   // 0x168
    uint8_t unknown16c[0x44];   // 0x16c..0x1b0
};

// src: PDB 1.10.155 (TBO_InstanceData layout, cut to this function)
class TBO_InstanceData : public NiRefObject
{
public:
    uint8_t unknown010[0x100];   // 0x10..0x110
    uint32_t unknown110;   // 0x110
    uint8_t unknown114[0x1c];   // 0x114..0x130
    uint16_t unknown130;   // 0x130
    uint8_t unknown132[6];   // 0x132..0x138
};

// src: PDB 1.10.155 (BGSObjectInstance layout)
class BGSObjectInstance
{
public:
    struct InstanceDataPointer
    {
        ~InstanceDataPointer()
        {
            TBO_InstanceData* pObject = pPtr;
            if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->m_uiRefCount)) == 0)
                delete pObject;
        }

        TBO_InstanceData* pPtr;   // 0x0
    };

    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);

    TESForm* pObject;   // 0x0
    InstanceDataPointer spInstanceData;   // 0x8
};

// src: PDB 1.10.155 (BGSObjectInstanceT layout)
template<class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155 (BSTSmallArrayHeapAllocatorCore layout)
class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() : uiAllocSize(0), uiUsingInternalBuffer(1)
    {
    }

    void Deallocate();

    unsigned int uiAllocSize : 31;   // bit 0
    unsigned int uiUsingInternalBuffer : 1;   // bit 31
    uint8_t unknown004[4];
    union
    {
        unsigned int InternalA[2];
        void* pExternal;   // 0x8
    };
};

// src: PDB 1.10.155 (BSTSmallArrayHeapAllocator<16> layout)
template<int ArrayCapacity> class BSTSmallArrayHeapAllocator;
template<> class BSTSmallArrayHeapAllocator<16> : public BSTSmallArrayHeapAllocatorCore
{
public:
    uint8_t unknown010[8];   // 0x10..0x18
};

// src: PDB 1.10.155 (BSTSmallArray member)
template<class TArrayItem, int ArrayCapacity>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<ArrayCapacity>, public BSTArrayBase
{
public:
    BSTSmallArray()
    {
    }

    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->pExternal)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PDB 1.10.155 (BGSInventoryItem members used here)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraData;   // 0x18
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& stack) const;
    };

    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        FindEquippedStackFunctor()
        {
        }
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor()
        {
            unknown008 = 1;
            unknown009 = 1;
        }

        virtual void operator()(Stack& stack) const;

        uint8_t unknown008;   // 0x8
        uint8_t unknown009;   // 0x9
    };

    class SetHealthFunctor : public StackDataWriteFunctor
    {
    public:
        SetHealthFunctor(float newHealth) : unknown010(newHealth)
        {
        }

        float unknown010;   // 0x10
    };

    class GetEquippedStackFunctor
    {
    public:
        GetEquippedStackFunctor(TESBoundObject* object) : pFoundStack(0), uiStackCount(0), pObject(object), unknown018(0)
        {
        }

        Stack* pFoundStack;   // 0x0
        unsigned short uiStackCount;   // 0x8
        TESBoundObject* pObject;   // 0x10
        void* unknown018;   // 0x18
    };

    template<class TFunctor> BSContainer::ForEachResult ForEachStack(TFunctor& functor) const;

    TESBoundObject* pObject;   // 0x0
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x8
};

// src: PDB 1.10.155 (TESObjectREFR members used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    class RemoveItemData
    {
    public:
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, unsigned int instance, TESObjectREFR* remover, const NiPoint3* location, const NiPoint3* direction)
        {
            pObject = object;
            unknown030 = remover;
            unknown038 = location;
            unknown028 = count;
            unknown02c = reason;
            unknown040 = direction;
            if (instance != 0xffffffffu)
            {
                BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&items);
                uint32_t index = items.AddUninitialized(functor, items.uiAllocSize, sizeof(unsigned int));
                if (index != 0xffffffffu)
                {
                    unsigned int* buffer = items.uiUsingInternalBuffer ? items.InternalA : reinterpret_cast<unsigned int*>(items.pExternal);
                    unsigned int* pItem = &buffer[index];
                    if (pItem)
                        *pItem = instance;
                }
            }
        }

        BSTSmallArray<unsigned int, 16> items;   // 0x0
        TESBoundObject* pObject;   // 0x20
        int unknown028;   // 0x28
        ITEM_REMOVE_REASON unknown02c;   // 0x2c
        TESObjectREFR* unknown030;   // 0x30
        const NiPoint3* unknown038;   // 0x38
        const NiPoint3* unknown040;   // 0x40
    };

    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool useCurrent) const;

    unsigned int GetInventoryObjectCount(const TESBoundObject* object) const;
    const class BGSInventoryItem* GetInventoryItem(const TESBoundObject* object) const;
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* object, class BGSInventoryItem::StackDataCompareFunctor& compareFunc, class BGSInventoryItem::StackDataWriteFunctor& writeFunc, bool (*compare)(TESBoundObject*, TESBoundObject*), bool write);

private:
    static TESObjectREFR* pPlayerRefr;
    friend class Actor;

public:

    uint8_t unknown030[0x88];   // 0x30..0xb8
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    uint8_t pad010c[4];
};

// src: PDB 1.10.155 (Actor members used here)
class Actor : public TESObjectREFR
{
public:
    using TESObjectREFR::GetBiped;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& data);
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual unsigned int UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex, unsigned int shotCount);

    TESAmmo* GetCurrentAmmo(BGSEquipIndex equipIndex) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex equipIndex) const;
    bool ShouldUseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex equipIndex) const;
    bool PerformAction(BGSAction* action, TESObjectREFR* target);

    uint8_t unknown110[0x1f0];   // 0x110..0x300
    class AIProcess* pCurrentProcess;   // 0x300
    uint8_t unknown308[0x188];   // 0x308..0x490
};

// src: PDB 1.10.155 (AIProcess members used here)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOccupiedFurniture() const;   // AIProcess::GetOccupiedFurniture
    void SetCurrentAmmoCount(BGSEquipIndex equipIndex, unsigned int count);
};

// src: PDB 1.10.155 (TESFurniture member used here)
class TESFurniture
{
public:
    static bool CanUseForCombat(const TESObjectREFR& furniture);
};

// src: PDB 1.10.155 (ExtraDataList member used here)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    float GetHealthPerc() const;

    uint8_t unknown008[0x20];
};

// src: PDB 1.10.155 (BGSEntryPoint member used here)
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
    };

    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

// src: PDB 1.10.155 (BGSDefaultObjectManager member used here)
class BGSDefaultObjectManager
{
public:
    uint8_t unknown000[0x388];
    BGSAction* unknown388;   // 0x388
};

// src: PDB 1.10.155 (BGSInventoryList member used here)
class BGSInventoryList
{
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* object1, TESBoundObject* object2);
};

namespace ActorSounds
{
    void RefreshWeaponIdleSound(const Actor& actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex);
}

namespace PowerArmor
{
    bool IsPowerArmorBattery(const TESBoundObject* object);
}

namespace FusionCoreConsumed
{
    void NotifyOfFusionCoreConsumed();
}

// src: PC_PDB_2019 0x140e08900
void StopActorAttack(Actor* actor, BGSEquipIndex equipIndex, ATTACK_STATE_ENUM attackState);

extern unsigned char bCombatFurnitureShouldReload_uValue_str;
extern BSFixedString FixedStrings_strWeaponCharge;

// Q14: the lambda passed to ForEachAttackState, written out as its closure (it captures the actor).
struct lambda_193bef10fb170070f3c9e94fa8f835ae
{
    lambda_193bef10fb170070f3c9e94fa8f835ae(Actor* actor) : capturedActor(actor)
    {
    }

    Actor* capturedActor;   // 0x0
};

int Actor_ForEachAttackState_lambda_193bef10(Actor* actor, lambda_193bef10fb170070f3c9e94fa8f835ae* functor);   // Actor::ForEachAttackState with a lambda capture

// Q14: stand-in flag accessor of the weapon's instance data (the instance's own data, else the weapon form's)
inline bool GetWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& weapon, unsigned int bitNumber)
{
    return weapon.spInstanceData.pPtr ? ((weapon.spInstanceData.pPtr->unknown110 >> bitNumber) & 1) != 0 : ((static_cast<TESObjectWEAP*>(weapon.pObject)->WeaponData_uiFlags >> bitNumber) & 1) != 0;
}

// src: PC_PDB_2019 0x140dfd890
unsigned int Actor::UseAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, unsigned int auiShotCount)
{
    unsigned int uiAmmoCount = 0;
    if (arWeapon.pObject)
    {
    TESBoundObject* pAmmo = static_cast<TESBoundObject*>(arWeapon.pObject);
    if ((unsigned char)(static_cast<TESObjectWEAP*>(pAmmo)->WeaponData_eType - 10) > 1)
        pAmmo = GetCurrentAmmo(aEquipIndex);
    if (pAmmo)
    {

    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> FurnitureManager;
    BSPointerHandleSmartPointer<FurnitureManager> spfurniture(pCurrentProcess ? pCurrentProcess->GetOccupiedFurniture() : BSUntypedPointerHandle<21, 5>::hNull);

    bool bCantUseFurniture = (arWeapon.spInstanceData.pPtr ? arWeapon.spInstanceData.pPtr->unknown130 : static_cast<TESObjectWEAP*>(arWeapon.pObject)->WeaponData_usAmmoCapacity) != 0 && (!spfurniture || bCombatFurnitureShouldReload_uValue_str != 0 || !TESFurniture::CanUseForCombat(*spfurniture));

    bool bShouldUseAmmo = ShouldUseAmmo(arWeapon);

    uiAmmoCount = GetInventoryObjectCount(pAmmo);
    unsigned int uiCurrentCount = GetCurrentAmmoCount(aEquipIndex);
    unsigned int uiSelectedCount = bCantUseFurniture ? uiCurrentCount : uiAmmoCount;

    bool bFlag3 = GetWeaponFlag(arWeapon, 3);
    if (bFlag3)
    {
        uiAmmoCount = 0;
    }
    else if (bCantUseFurniture || bShouldUseAmmo)
    {
        uiAmmoCount = (int)uiSelectedCount - (int)auiShotCount;
        if ((int)uiAmmoCount < 0)
            uiAmmoCount = 0;
    }

    if (pAmmo != arWeapon.pObject)
        pCurrentProcess->SetCurrentAmmoCount(aEquipIndex, uiCurrentCount < uiAmmoCount ? uiCurrentCount : uiAmmoCount);

    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBipedFalse = GetBiped(false);
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> spBipedTrue = GetBiped(true);

    if (spBipedFalse.pPtr)
        spBipedFalse->SetBipObjectGraphVar(static_cast<BIPED_OBJECT>(0x29), FixedStrings_strWeaponCharge, (int)uiAmmoCount);
    if (spBipedTrue.pPtr && spBipedTrue != spBipedFalse)
        spBipedTrue->SetBipObjectGraphVar(static_cast<BIPED_OBJECT>(0x29), FixedStrings_strWeaponCharge, (int)uiAmmoCount);

    if (bFlag3)
        ActorSounds::RefreshWeaponIdleSound(*this, arWeapon, aEquipIndex);

    if (uiAmmoCount == 0)
    {
        BGSEquipIndex equipIndex = aEquipIndex;   // Q14: the equip index read once for the test and both calls
        if (equipIndex.uiIndex != 0xffffffffu)
        {
            StopActorAttack(this, equipIndex, GetAttackState(equipIndex));
        }
        else
        {
            lambda_193bef10fb170070f3c9e94fa8f835ae lambda(this);
            Actor_ForEachAttackState_lambda_193bef10(this, &lambda);
        }    }
    else
    {
        bool bPerformAction = GetWeaponFlag(arWeapon, 22);   // Q14: the action flag bit kept as a value
        if (bPerformAction)
            PerformAction(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().unknown388, 0);
    }

    unsigned int uiUsedCount = uiSelectedCount - uiAmmoCount;
    if (bShouldUseAmmo && (int)uiUsedCount > 0)
    {
        float fAmmoHealth = pAmmo->cFormType == 0x2c ? (float)static_cast<TESAmmo*>(pAmmo)->data_uiHealth : 0.0f;   // kFormType
        if (fAmmoHealth > 0.0f)
        {
            const BGSInventoryItem* pInventoryItem = GetInventoryItem(pAmmo);
            if (pInventoryItem)
            {
                BGSInventoryItem::GetEquippedStackFunctor equippedStackFunc(pAmmo);
                pInventoryItem->ForEachStack(equippedStackFunc);
                BGSInventoryItem::Stack* pEquippedStack = equippedStackFunc.pFoundStack;
                if (pEquippedStack)
                {
                    float fammoHealthMult = 1.0f;
                    BGSObjectInstance ammoInstance(pAmmo, 0);
                    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x7d), this, &ammoInstance, &fammoHealthMult);
                    float fHealth = pEquippedStack->spExtraData->GetHealthPerc();
                    if (fHealth < 0.0f)
                        fHealth = 1.0f;
                    float fHealthPerAmmo = 1.0f / (fammoHealthMult * fAmmoHealth);
                    float fNewHealth = fHealth - (float)(uiCurrentCount - uiAmmoCount) * fHealthPerAmmo;
                    if (fNewHealth > fHealthPerAmmo)
                    {
                        BGSInventoryItem::FindEquippedStackFunctor equippedFunc;
                        BGSInventoryItem::SetHealthFunctor setHealthFunc(fNewHealth);
                        FindAndWriteStackDataForInventoryItem(pAmmo, equippedFunc, setHealthFunc, &BGSInventoryList::StandardObjectCompareCallbackFn, false);
                    }
                    else
                    {
                        TESObjectREFR::RemoveItemData data(pAmmo, 1, static_cast<ITEM_REMOVE_REASON>(0), equippedStackFunc.uiStackCount, 0, 0, 0);
                        RemoveItem(data);
                        if (this == pPlayerRefr && PowerArmor::IsPowerArmorBattery(pAmmo))
                            FusionCoreConsumed::NotifyOfFusionCoreConsumed();
                    }
                }
            }
        }
        else
        {
            TESObjectREFR::RemoveItemData data(pAmmo, (int)uiUsedCount, static_cast<ITEM_REMOVE_REASON>(0), 0xffffffffu, 0, 0, 0);
            RemoveItem(data);
        }
    }
    }
    }

    return uiAmmoCount;
}
}   // namespace ns_Actor_UseAmmo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e045e0  game/ai/Actor_Combat.cpp:4457
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_GetFireLocationOffset {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESForm;
class TBO_InstanceData;
class Actor;

enum ACTOR_STANCE { ACTOR_STANCE_DEFAULT };
enum ACTOR_STANCE_MODIFIER { ACTOR_STANCE_MODIFIER_DEFAULT };
enum ACTOR_STANCE_LOCATION { ACTOR_STANCE_LOCATION_DEFAULT };

class TBO_InstanceData { public: virtual void DeleteThis(unsigned int); volatile long uiRefCount; };
class EquippedItemData { public: virtual ~EquippedItemData(); virtual void DeleteThis(); volatile long uiRefCount; };

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T> class AnimationStanceFireLocationData {
public:
    T kDefault;
    char cCountX;
    char cCountY;
    float fMinX;
    float fMinY;
    float fStepX;
    float fStepY;
    T* pGrid;
};

class EquippedWeaponData : public EquippedItemData {
public:
    const AnimationStanceFireLocationData<NiPoint3>* GetFireLocationData(unsigned int auiStanceKey) const;
};

class BGSEquipSlot;
class EquippedWeapon {
public:
    EquippedWeapon() : kInstance(0, 0), pEquipSlot(0), spData(0) { kEquipIndex.uiIndex = 0xffffffff; }
    ~EquippedWeapon() {
        EquippedItemData* pData = spData;
        if (pData) {
            long lOld = _InterlockedExchangeAdd(&pData->uiRefCount, -1) - 1;
            if (lOld == 0) pData->DeleteThis();
        }
        TBO_InstanceData* pInstance = kInstance.spInstanceData;
        if (pInstance && _InterlockedDecrement(&pInstance->uiRefCount) == 0) pInstance->DeleteThis(1);
    }
    BGSObjectInstance kInstance;
    BGSEquipSlot* pEquipSlot;
    BGSEquipIndex kEquipIndex;
    EquippedWeaponData* spData;
};

class AIProcess {
public:
    bool GetEquippedWeapon(BGSEquipIndex aeIndex, EquippedWeapon& arWeapon) const;
};

class Actor {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual float GetFireHeightOffset() const;
    bool GetFireLocationOffset(BGSEquipIndex aEquipIndex, ActorStance const& arStance, NiPoint2 const& arAimAngles, NiPoint3& arFireLocationOffset) const;
    ActorStance GetFullStance() const;
    float GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeLocation, const ActorStance& arStance) const;
    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120;
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180;
    uint64_t unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0;
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240;
    uint64_t unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0;
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    AIProcess* pCurrentProcess;
};

class PlayerCharacter {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual bool IsInThirdPersonView() const;
};

unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier);
namespace ActorUtils { void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint); }

extern const float RAD_TO_DEG_Actor_Combat;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern Actor* TESObjectREFR_pPlayerRefr;
template <class T> class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

extern NiPointer<PlayerCharacter> pPlayer_2;

template <class T> inline T Clamp(T aValue, T aMin, T aMax)
{
    if (aValue > aMax) return aMax;
    if (aValue < aMin) return aMin;
    return aValue;
}

template <class T> inline T Min(T aA, T aB) { return aA < aB ? aA : aB; }

template <class T> inline T Lerp(const T& aStart, const T& aEnd, float afT) { return aStart * (1.0f - afT) + aEnd * afT; }

// src: PC_PDB_2019 0x140e045e0
bool Actor::GetFireLocationOffset(BGSEquipIndex aEquipIndex, ActorStance const& arStance, NiPoint2 const& arAimAngles, NiPoint3& arFireLocationOffset) const
{
    arFireLocationOffset.x = NiPoint3::ZERO.x;
    arFireLocationOffset.y = NiPoint3_ZERO_y;
    arFireLocationOffset.z = NiPoint3_ZERO_z;
    bool bResult = false;
    EquippedWeapon equippedWeapon;
    if (pCurrentProcess && pCurrentProcess->GetEquippedWeapon(aEquipIndex, equippedWeapon)) {
        unsigned int uiStanceKey = GetStanceKey((ACTOR_STANCE)arStance.ucStance, (ACTOR_STANCE_MODIFIER)arStance.ucStanceModifier);
        const AnimationStanceFireLocationData<NiPoint3>* pData = equippedWeapon.spData->GetFireLocationData(uiStanceKey);
        if (pData) {
            float fMirror = arStance.bMirrored ? -1.0f : 1.0f;
            if (pData->cCountX > 0 && pData->cCountY > 0) {
                float fX = (fMirror * arAimAngles.x * RAD_TO_DEG_Actor_Combat - pData->fMinX) / pData->fStepX;
                float fY = (-(RAD_TO_DEG_Actor_Combat * arAimAngles.y) - pData->fMinY) / pData->fStepY;
                int iMaxY = pData->cCountY - 1;
                int iY = (int)fY;
                if (iY > iMaxY) iY = iMaxY; else if (iY < 0) iY = 0;
                int iMaxX = pData->cCountX - 1;
                int iX = (int)fX;
                if (iX > iMaxX) iX = iMaxX; else if (iX < 0) iX = 0;
                char cY = (char)iY;
                int cX = (char)iX;
                int iNextY = cY + 1;
                int iNextX = cX + 1;
                char cX1 = (char)Min(iNextX, iMaxX);
                char cY1 = (char)Min(iNextY, iMaxY);
                float fFracY = Clamp(fY - cY, 0.0f, 1.0f);
                float fFracX = Clamp(fX - cX, 0.0f, 1.0f);
                const NiPoint3* pGrid = pData->pGrid;
                const NiPoint3& kP00 = pGrid[(unsigned int)(cX * pData->cCountY + cY)];
                const NiPoint3& kP01 = pGrid[(unsigned int)(cX * pData->cCountY + cY1)];
                int iRow1 = cX1 * pData->cCountY;
                const NiPoint3& kP10 = pGrid[(unsigned int)(iRow1 + cY)];
                const NiPoint3& kP11 = pGrid[(unsigned int)(iRow1 + cY1)];
                NiPoint3 kLow = Lerp(kP00, kP10, fFracX);
                NiPoint3 kHigh = Lerp(kP01, kP11, fFracX);
                arFireLocationOffset = Lerp(kLow, kHigh, fFracY);
            } else if (this == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsInThirdPersonView()) {
                float fHeight = GetStanceLocationHeight(ACTOR_STANCE_LOCATION_DEFAULT, GetFullStance());
                arFireLocationOffset = NiPoint3(pData->kDefault.x, pData->kDefault.y, pData->kDefault.z - fHeight);
                ActorUtils::ApplyActorRotation(NiPoint3(arAimAngles.y, 0.0f, arAimAngles.x), arFireLocationOffset);
                arFireLocationOffset.z += GetFireHeightOffset();
            } else {
                arFireLocationOffset = pData->kDefault;
            }
            arFireLocationOffset.x *= fMirror;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_Actor_GetFireLocationOffset
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140e05a30  game/ai/Actor_Combat.cpp:1089
#pragma push_macro("SLOT")
#pragma push_macro("SLOTS10")
namespace ns_Actor_CombatHit {
class Actor;
class PlayerCharacter;
class Projectile;
class EnchantmentItem;
class AlchemyItem;

#define SLOT(n) virtual void unresolved_vfunc_##n();
#define SLOTS10(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7) SLOT(n##8) SLOT(n##9)

class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class AlchemyItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T *begin() { if (!size) return 0; else return static_cast<T *>(this->data); }
    T *end() { return size ? static_cast<T *>(this->data) + size : 0; }
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long iRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T *apPtr);
};
template <class T, template <class> class R> class BSTSmartPointer;

template <> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer()
    {
        TBO_InstanceData *p = pPtr;
        if (p && !_InterlockedDecrement(&p->iRefCount))
            delete p;
    }
    TBO_InstanceData *pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    BGSObjectInstance &operator=(const BGSObjectInstance &arCopy);
    TESForm *pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        virtual void GetKeywordData();
        virtual void DeleteKeywordData();
        virtual void CreateKeywordData();
        virtual void GetBlockBashData();
        virtual void DeleteBlockBashData();
        virtual void CreateBlockBashData();
        virtual BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *GetEnchantmentArray() const;
    };
    char pad020[0x2cf - 0x20];
    char eType;
};

class TESEnchantableForm {
public:
    virtual ~TESEnchantableForm();
    EnchantmentItem *pFormEnchanting;
};

class TESRace : public TESForm {
public:
    char pad020[0x5f8 - 0x20];
    TESObjectWEAP *pUnarmedWeapon;
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    void Set(T *apObject)
    {
        T *pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T *pObject;
};

template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle &arCopy) { this->iBits = arCopy.iBits; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
    unsigned int uiState;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &arHandle,
                                NiPointer<T> &arSmartPointerOut)
    {
        if (arHandle.iBits) {
            unsigned int uiindex = arHandle.iBits & 0x1fffff;
            unsigned int uiage = arHandle.iBits & 0x3e00000;
            HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiindex];
            arSmartPointerOut.Set(static_cast<T *>(entry.pObject));
            if (!(entry.uiState & 0x4000000) || (entry.uiState & 0x3e00000) != uiage ||
                (arSmartPointerOut.pObject->m_uiRefCount >> 11) != uiindex) {
                arSmartPointerOut.Set(0);
                arHandle.iBits = 0;
            }
        } else
            arSmartPointerOut.Set(0);
        return arSmartPointerOut.pObject != 0;
    }
};

class BGSInventoryList {
public:
    void ProcessWeaponStrikeMagic(TESBoundObject *apWeapon, EnchantmentItem *&arpEnchantmentOUT,
                                  AlchemyItem *&arpPoisonOUT);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    SLOTS10(8) SLOTS10(9) SLOTS10(10) SLOTS10(11)
    SLOT(74) SLOT(75) SLOT(76) SLOT(77) SLOT(78) SLOT(79)
    SLOT(120) SLOT(121) SLOT(122) SLOT(123) SLOT(124) SLOT(125)
    virtual bool IsChild() const;
    SLOT(127) SLOT(128) SLOT(129) SLOTS10(13) SLOT(140) SLOT(141) SLOT(142) SLOT(143) SLOT(144)
    virtual TESRace *GetVisualsRace() const;

    void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource);
    ObjectRefHandle GetHandle();
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char pad030[0xf8 - 0x30];
    BGSInventoryList *pInventoryList;
    char pad100[0x10];
};

class CombatGroup {
public:
    bool IsTarget(Actor *apActor) const;
};

class CombatController {
public:
    bool IsActoraCombatTarget(Actor *apActor) const;
};

class AIProcess;

class Actor : public TESObjectREFR {
public:
    SLOT(146) SLOT(147) SLOT(148) SLOT(149) SLOTS10(15) SLOTS10(16) SLOTS10(17) SLOTS10(18)
    SLOTS10(19) SLOTS10(20) SLOTS10(21) SLOTS10(22) SLOTS10(23) SLOT(240) SLOT(241)
    virtual CombatGroup *GetCombatGroup() const;

    bool GetGhost() const;
    bool IsInActiveCombat() const;
    bool QIgnoresHitEvents() const { return ((uiFlags >> 14) & 1) != 0; }
    bool DoDamage(float afHealthDamage, Actor *apSource);
    template <class T, int TYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    __forceinline bool IsTargetOfCombatGroup(Actor *apActor) const
    {
        CombatGroup *pGroup = GetCombatGroup();
        return pGroup && pGroup->IsTarget(apActor);
    }

protected:
    void CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile);

public:
    char magicTarget[0x20];
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    char pad134[0x300 - 0x134];
    AIProcess *pCurrentProcess;
    char pad308[0x20];
    CombatController *pCombatController;
    char pad330[0x43c - 0x330];
    unsigned int uiFlags;
};

template <class T> inline T Max(T aA, T aB) { return aA > aB ? aA : aB; }

class PlayerCharacter : public Actor {
public:
    void SetVATSCriticalCharge(float afCharge);
    void AddActorToPlayerCombatList(Actor *apActor);
    char pad440[0xd48 - 0x440];
    float fVATSCriticalCharge;
};

class Projectile : public TESObjectREFR {
public:
    char pad110[0x260 - 0x110];
    unsigned __int64 uiFlags;
    bool QNoDamage() const { return ((uiFlags >> 17) & 1) != 0; }
    bool QOnlyDamagesInCombat() const { return ((uiFlags >> 33) & 1) != 0; }
};

class VATSCommand {
public:
    char pad000[0x60];
    ActorHandle hAggressor;
    ActorHandle hTarget;
};

template <> class BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(pPtr); }
    VATSCommand *operator->() const { return pPtr; }
    VATSCommand *pPtr;
};

class VATS {
public:
    bool GetCurrentAction(BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspCommand) const;
    char pad000[0x40];
    int eMode;
};

class __declspec(align(16)) HitData {
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor *apAggressor, Actor *apTarget, Projectile *apProjectile);
    void InitializeHitData(Actor *apAggressor, Actor *apTarget,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, BGSEquipIndex aEquipIndex,
                           bool abMeleeAttack);
    void SetAllDamageToZero();
    bool QRicochet() const { return ((uiFlags >> 19) & 1) != 0; }
    char pad000[0x90];
    float fHealthDamage;
    char pad094[0x28];
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    char pad0c8[0x18];

protected:
    void SetVATSCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> &arspVATSCommand);
    friend class Actor;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        APPLY_COMBAT_HIT_SPELL = 0x33,
        APPLY_BASHING_SPELL = 0x34,
        MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET = 0x59
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apActor, ...);
};

struct HitImpactEvent {
    HitData *pHitData;
};
struct ImpactManagerBase {
    virtual ~ImpactManagerBase();
};
struct HitImpactEventSink {
    virtual ~HitImpactEventSink();
    virtual int ProcessEvent(const HitImpactEvent &arEvent, void *apSource);
};
class BGSImpactManager : public ImpactManagerBase, public HitImpactEventSink {};

class TaskQueueInterface {
public:
    void QueueActorHitMe(Actor *__restrict apTarget, const HitData &arHitData);
};

namespace RicochetHit {
void NotifyOfRicochetHit();
}

class BGSSynchronizedAnimationManager {
public:
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};

class TESImageSpaceModifier;
class NiAVObject;
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm *Trigger(TESImageSpaceModifier *apMod, float afStrength,
                                                   NiAVObject *apTarget);
    char pad000[0x24];
    unsigned int uiFlags;
};

struct CastEnchantmentClosure {
    Actor *pThis;
    BGSEquipIndex &rEquipIndex;
    Actor *&rpTarget;
    BGSObjectInstanceT<TESObjectWEAP> &rCurrentWeapon;
};
extern int Actor_Combat_lambda_bfc5a609_operator_call(CastEnchantmentClosure *apClosure, EnchantmentItem *apEnch);

extern TESObjectWEAP *pDefaultUnarmedWeapon;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern BGSImpactManager *BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern TESImageSpaceModifier *CombatGunButtImageSpaceModifier_DO_pForm;
extern float fVATSCriticalChargeLimit_uValue_str;
extern float real_3f800000;

// src: PC_PDB_2019 0x140e05a30
void Actor::CombatHit(Actor *apTarget, BGSEquipIndex aEquipIndex, Projectile *apProjectile)
{
    if (!apTarget || apTarget->GetGhost() || apTarget->IsDisabled() || apTarget->IsDeleted() || !pCurrentProcess)
        return;

    BGSObjectInstanceT<TESObjectWEAP> currentWeapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
    if (!currentWeapon.pObject) {
        TESRace *pRace = GetVisualsRace();
        TESObjectWEAP *pUnarmed = pRace->pUnarmedWeapon ? pRace->pUnarmedWeapon : pDefaultUnarmedWeapon;
        BGSObjectInstance unarmedInstance(pUnarmed, 0);
        static_cast<BGSObjectInstance &>(currentWeapon) = unarmedInstance;
    }

    HitData hitData;
    {
        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spcommand;
        if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1 && BSTSingletonSDMBase_pinstanceS_VATS->GetCurrentAction(spcommand)) {
            NiPointer<Actor> spvatsAggressor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hAggressor,
                                                                                  spvatsAggressor);
            NiPointer<Actor> spvatsTarget;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(spcommand->hTarget,
                                                                                  spvatsTarget);
            if (spvatsAggressor.pObject && spvatsTarget.pObject && spvatsAggressor.pObject == this &&
                spvatsTarget.pObject == apTarget)
                hitData.SetVATSCommand(spcommand);
        }
    }

    if (apProjectile) {
        hitData.InitializeHitData(this, apTarget, apProjectile);
        if (apProjectile->QNoDamage() || (apProjectile->QOnlyDamagesInCombat() && !IsInActiveCombat()))
            hitData.SetAllDamageToZero();
    } else {
        hitData.InitializeHitData(this, apTarget, currentWeapon, aEquipIndex, true);
    }

    if (this == TESObjectREFR_pPlayerRefr && hitData.QRicochet() && !apTarget->IsChild() &&
        hitData.fHealthDamage > 0.0f) {
        float mult = 0.0f;
        BGSObjectInstance targetInstance(apTarget, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_VATS_CRITICAL_CHARGE_ON_RICOCHET, pPlayer_2,
                                        &targetInstance, &mult);
        if (mult != 0.0f) {
            PlayerCharacter *pPlayer = pPlayer_2;
            pPlayer->SetVATSCriticalCharge(Max(mult * fVATSCriticalChargeLimit_uValue_str, pPlayer->fVATSCriticalCharge));
        }
        RicochetHit::NotifyOfRicochetHit();
    }

    if (!QIgnoresHitEvents()) {
        HitImpactEvent impactEvent = {&hitData};
        BSTSingletonSDMBase_pinstanceS_BGSImpactManager->ProcessEvent(impactEvent, 0);
    }

    if (this == TESObjectREFR_pPlayerRefr || !IsInActiveCombat() ||
        (pCombatController && pCombatController->IsActoraCombatTarget(apTarget))) {
        TaskQueueInterface_pInstance->QueueActorHitMe(apTarget, hitData);
        if (hitData.fReflectedDamage > 0.0f)
            DoDamage(hitData.fReflectedDamage, apTarget);
        if (this == TESObjectREFR_pPlayerRefr && apTarget->IsTargetOfCombatGroup(pPlayer_2))
            pPlayer_2->AddActorToPlayerCombatList(apTarget);

        {
            MagicItem *pspell = 0;
            BGSObjectInstance targetInstance(apTarget, 0);
            if (nMeleeAttackState == 6)
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_BASHING_SPELL, this, &targetInstance, &pspell);
            else
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::APPLY_COMBAT_HIT_SPELL, this, &currentWeapon,
                                                &targetInstance, &pspell);
            if (pspell)
                QuickRelease(pspell, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
        }

        if (currentWeapon.pObject && !apProjectile) {
            if (static_cast<TESObjectWEAP *>(currentWeapon.pObject)->eType != 9) {
                CastEnchantmentClosure castenchfunc = {this, aEquipIndex, apTarget, currentWeapon};
                if (pInventoryList) {
                    EnchantmentItem *penchantment = 0;
                    AlchemyItem *ppoison = 0;
                    pInventoryList->ProcessWeaponStrikeMagic(
                        static_cast<TESBoundObject *>(currentWeapon.pObject), penchantment, ppoison);
                    if (penchantment)
                        Actor_Combat_lambda_bfc5a609_operator_call(&castenchfunc, penchantment);
                    if (ppoison)
                        QuickRelease(ppoison, apTarget, static_cast<TESBoundObject *>(currentWeapon.pObject));
                }
                TESObjectWEAP::InstanceData *pInstanceData =
                    static_cast<TESObjectWEAP::InstanceData *>(currentWeapon.spInstanceData.pPtr);
                TESEnchantableForm *pEnchantable = dynamic_cast<TESEnchantableForm *>(currentWeapon.pObject);
                if (pEnchantable) {
                    if (pInstanceData) {
                        BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *pArray =
                            pInstanceData->GetEnchantmentArray();
                        if (pArray) {
                            for (EnchantmentItem **it = pArray->begin(), **itEnd = pArray->end(); it != itEnd; ++it) {
                                if (Actor_Combat_lambda_bfc5a609_operator_call(&castenchfunc, *it) != 1)
                                    break;
                            }
                        }
                    }
                    Actor_Combat_lambda_bfc5a609_operator_call(&castenchfunc, pEnchantable->pFormEnchanting);
                }
            } else if (this == TESObjectREFR_pPlayerRefr) {
                BGSSynchronizedAnimationManager *pSyncManager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
                if (!pSyncManager->IsReferenceInSynchronizedScene(pPlayer_2->GetHandle())) {
                    ImageSpaceModifierInstanceForm *pInstance =
                        ImageSpaceModifierInstanceForm::Trigger(CombatGunButtImageSpaceModifier_DO_pForm, real_3f800000, 0);
                    if (pInstance)
                        pInstance->uiFlags |= 8;
                }
            }
        }
    }
}
}   // namespace ns_Actor_CombatHit
#pragma pop_macro("SLOT")
#pragma pop_macro("SLOTS10")

// @f4 0x140e0d250  game/ai/Actor_Combat.cpp:2414
namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_Stack {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class TESForm;
class TESBoundObject;
class BGSEquipSlot;


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TBO_InstanceData: virtual destructor, then the intrusive count)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipType
{
public:
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance& arInstance, const BGSEquipSlot* apSlot);
};

class BaseExtraList
{
public:
    bool HasExtra(uint8_t aeType) const;
    uint8_t pad00[0x18];
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    float GetHealthPerc() const;
    bool HasExtraLocked(uint8_t aeType) const
    {
        BSAutoReadLock lock(&ExtraRWLock);
        return BaseList.HasExtra(aeType);
    }

    uint8_t pad00[8];
    BaseExtraList BaseList;                  // +0x08
    mutable BSReadWriteLock ExtraRWLock;     // +0x20
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
        uint32_t uiCount;             // +0x20
        uint16_t usFlags;             // +0x24
    };
};

template <class T> inline T TMax(T a, T b) { return (a < b) ? b : a; }
template <class T> inline T TMin(T a, T b) { return (a > b) ? b : a; }
inline float ClampHealth(float afValue, float afMin, float afMax)
{
    return TMax(TMin(afValue, afMax), afMin);
}

class GetCurrentWeaponHealthPctFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);

    TESBoundObject* pCurrentObject;
    const BGSEquipSlot* pEquipSlot;
    float fHealth;
    BSContainer::ForEachResult eResult;
};

// src: PC_PDB_2019 0x140e0d250
BSContainer::ForEachResult GetCurrentWeaponHealthPctFunctor::operator()(const BGSInventoryItem::Stack& arStack)
{
    if (arStack.usFlags & 7)
    {
        // Q14: the slot index is kept as a 64-bit value and narrowed at the bit test; a 32-bit local changes the
        // register the temporary's release uses for the virtual table
        const size_t uiSlot = BGSEquipType::GetEquipSlotIndex(BGSObjectInstance((TESForm*)pCurrentObject, arStack.pExtra->GetInstanceData()), pEquipSlot);
        if (arStack.usFlags & (1 << static_cast<unsigned int>(uiSlot)))
        {
            fHealth = arStack.pExtra->HasExtraLocked(0x25) ? ClampHealth(arStack.pExtra->GetHealthPerc(), 0.0f, 1.0f) : 1.0f;
            eResult = BSContainer::FER_STOP;
        }
    }
    return eResult;
}
}   // namespace ns_GetCurrentWeaponHealthPctFunctor_operator_call_Stack
