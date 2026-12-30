#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ActorValueOwner.h"
#include "BSTEventSource.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeyword.h"

// src: PDB 1.10.155 0x1410d2310 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and parameter names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSMaterialSwap;
class BGSKeywordForm;
class CombatController;
class EnchantmentItem;
class NiAVObject;
class BSTArrayHeapAllocator;
class CombatPath;
class TESBoundObject;
class TESObjectCELL;
class TBO_InstanceData;
template <class TScrapItem> class BSScrapArray;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class TRefCountedObject>
struct BSTSmartPointerIntrusiveRefCount
{
    static TRefCountedObject* Acquire(TRefCountedObject* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(TRefCountedObject* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, from its instance BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> (the parameter names are ours), the constructors, the destructor, members at their offsets, the size, 0x8)
template <class TSmartPointerObject, template <class> class TSmartPointerPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(TSmartPointerObject* apPtr);
    BSTSmartPointer(const BSTSmartPointer& arPtr);
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TSmartPointerPolicy<TSmartPointerObject>::Release(pPtr); }

    TSmartPointerObject* pPtr;
};

// src: PDB 1.10.155 (base, virtual slots 0 to 18, the destructor, the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual BGSBlockBashData* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
    virtual float GetWeight() const;
    virtual int GetValue() const;
    virtual unsigned int GetHealth() const;
    virtual float GetColorRemappingIndex() const;
    virtual void PostAttach3D(NiAVObject*, TESObjectREFR*) const;
    virtual void PostApplyMods(const TESBoundObject*);
};

// src: PC_PDB_2019 0x1402f7b50 (the constructor and its parameters); src: PDB 1.10.155 (members, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arCopy);
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

// src: PDB 1.10.155 (the destructor, virtual slots 1 to 2, the size, 0x8)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
    virtual void CollectAllKeywords(BSScrapArray<BGSKeyword const*>& arOutKeywordA, const TBO_InstanceData* apData) const = 0;
};

// src: PDB 1.10.155 (bases, members at their offsets, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;               // c0
    unsigned char unknown0f0[0x20];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0x300)
class TESObjectWEAP : public TESBoundObject
{
public:
    unsigned char unknown068[0x298];
};

// src: PDB 1.10.155 (base, the size, 0x10)
template <class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TObject* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PC_PDB_2019 0x140315370 (CanUseForCombat); src: PDB 1.10.155 (base, QAssociatedForm, member, the size, 0x1a0)
class TESFurniture : public TESBoundObject
{
public:
    static bool CanUseForCombat(const TESObjectREFR& arRefrC);

    TESForm* QAssociatedForm() const { return pAssociatedForm; }

    unsigned char unknown068[0x118];
    TESForm* pAssociatedForm;  // 180
    unsigned char unknown188[0x18];
};

// src: PC_PDB_2019 0x1410b6a90 (CalculateDistanceSquared)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// src: PDB 1.10.155 (members, the size, 0x8)
class CombatRange
{
public:
    float fMinRange;
    float fMaxRange;
};

// src: PDB 1.10.155 (class, protected members)
class CombatBehaviorFindObject
{
public:
    // src: PDB 1.10.155 (members, the size, 0x60)
    class SearchData
    {
    public:
        CombatController* pCombatController;  // 00
        Actor* pAttacker;                     // 08
        float fAttackerRadius;                // 10
        float fAttackerSpeed;                 // 14
        unsigned char unknown018[0x30];
        float fCurrentOffensiveScore;         // 48
        float fCurrentDefensiveScore;         // 4c
        CombatRange AcquireRange;             // 50
        bool bTargetUnreachable;              // 58
        unsigned char unknown059[0x7];
    };

    class ObjectData;

    // The lambda of FindFurniture reaches these protected members from inside that member function; as the closure written out at namespace scope it is a friend instead.
    friend class lambda_0a74d5cb126e21c10c0e452131c2dd8d;

protected:
    void EvaluateTurret(TESObjectREFR* apTurret, float afDistanceSquared, const SearchData& arSearchData);
    void EvaluateArmor(TESObjectREFR* apArmorRef, float afDistanceSquared, const SearchData& arSearchData);

public:
    unsigned char unknown000[0x20];
};

namespace PowerArmor
{
    // PowerArmor::GetFurnitureKeyword (src: PDB 1.10.155): the shared map has no name at this address.
    BGSKeyword* GetFurnitureKeyword();
}

// The lambda of CombatBehaviorFindObject::FindFurniture, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures of <lambda_0a74d5cb126e21c10c0e452131c2dd8d>, constructor, call operator; the size, 0x20)
class lambda_0a74d5cb126e21c10c0e452131c2dd8d
{
public:
    lambda_0a74d5cb126e21c10c0e452131c2dd8d(const CombatBehaviorFindObject::SearchData& _ArSearchData, bool& _BfindPowerArmor,
                                            CombatBehaviorFindObject* _This, bool& _BtargetSeenRecently)
        : arSearchData(_ArSearchData), bfindPowerArmor(_BfindPowerArmor), __this(_This), btargetSeenRecently(_BtargetSeenRecently)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectREFR& arRef) const;

    const CombatBehaviorFindObject::SearchData& arSearchData;
    bool& bfindPowerArmor;
    CombatBehaviorFindObject* __this;
    bool& btargetSeenRecently;
};


// src: PDB 1.10.155 0x1410d22b0
static BGSObjectInstanceT<TESObjectWEAP> GetTurretWeapon(const TESObjectREFR* apTurret)
{
    TESForm* pAssociatedForm = static_cast<TESFurniture*>(apTurret->data.pObjectReference)->QAssociatedForm();
    return BGSObjectInstanceT<TESObjectWEAP>(pAssociatedForm && pAssociatedForm->cFormType == 0x2b ? static_cast<TESObjectWEAP*>(pAssociatedForm) : (TESObjectWEAP*)0, 0);
}

// src: PDB 1.10.155 0x1410d2310 (the lambda's call operator)
BSContainer::ForEachResult lambda_0a74d5cb126e21c10c0e452131c2dd8d::operator()(TESObjectREFR& arRef) const
{
    if (((unsigned char)(arRef.iFormFlags >> 11) & 1) != 0)
        return BSContainer::Continue;
    if (((unsigned char)(arRef.iFormFlags >> 5) & 1) != 0)
        return BSContainer::Continue;
    if (((unsigned char)(arRef.iFormFlags >> 23) & 1) != 0)
        return BSContainer::Continue;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(arSearchData.pAttacker, &arRef); // the squared distance to the attacker, used by the range test and by both evaluations (the PDB lists no such local)
    if (fDistanceSquared > arSearchData.AcquireRange.fMaxRange * arSearchData.AcquireRange.fMaxRange)
        return BSContainer::Continue;

    if (bfindPowerArmor)
    {
        BGSKeyword* pKeyword = PowerArmor::GetFurnitureKeyword(); // Q14: holds the furniture keyword for the test, kept for the bytes (the PDB lists no such local); without it the function no longer matches (the turret weapon helper is then not inlined)
        if (arRef.HasKeyword(pKeyword, 0))
        {
            __this->EvaluateArmor(&arRef, fDistanceSquared, arSearchData);
            return BSContainer::Continue;
        }
    }

    if (btargetSeenRecently && GetTurretWeapon(&arRef).pObject && TESFurniture::CanUseForCombat(arRef))
        __this->EvaluateTurret(&arRef, fDistanceSquared, arSearchData);

    return BSContainer::Continue;
}
