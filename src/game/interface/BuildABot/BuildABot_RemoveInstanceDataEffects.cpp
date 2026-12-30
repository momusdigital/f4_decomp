#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTArray.h"
#include "NiAVObject.h"
#include "types/ActiveEffect.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/TESObject.h"

// src: PC_PDB_2019 0x1409ea9d0 (function name and parameter)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and parameter names and the layouts of
// the stand-in types; untouched ranges are gaps named by their offset; template parameter names are ours)

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class Actor;
class EnchantmentItem;
class MagicItem;
template <class TFirst, class TSecond> struct BSTTuple;
namespace BGSTypedFormValuePair
{
    union SharedVal;
}
enum STAGGER_MAGNITUDE
{
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T0, template <class> class T1> class BSTSmartPointer;

// src: PDB 1.10.155 (class template BSTArray: the heap block and the element count at their offsets, the size,
// 0x18; the const iteration over the block)
template <class T, class TAllocator>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    T* data;                              // 0x00
    unsigned int capacity;                // 0x08
    unsigned char unknown00c[0x4];        // 0x0c
    unsigned int size;                    // 0x10
};

// src: PDB 1.10.155 (class TBO_InstanceData: base, the destructor and virtual slots 1 to 18, the size, 0x10)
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
    virtual void PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const;
    virtual void PostApplyMods(const TESBoundObject*);
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // 30
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pActorValuesA;   // 38
        float fWeight;                                                      // 40
        float fColorRemappingIndex;                                         // 44
        unsigned int uiValue;                                               // 48
        unsigned int uiHealth;                                              // 4c
        STAGGER_MAGNITUDE eStaggerRating;                                   // 50
        unsigned short usRating;                                            // 54
        unsigned short usIndex;                                             // 56
    };
};

// src: PDB 1.10.155 (class ExtraDataList: base, the destructor, the constructor, GetInstanceData, the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList();
    ~ExtraDataList();

    // src: PC_PDB_2019 0x14008a430
    TBO_InstanceData* GetInstanceData() const;

    unsigned char unknown004[0x24];
};


// src: PDB 1.10.155 (class TESBoundObject: base TESObject, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class MagicItem: base TESBoundObject)
class MagicItem : public TESBoundObject
{
};

// src: PDB 1.10.155 (class EnchantmentItem: base MagicItem; the size, 0x100)
class EnchantmentItem : public MagicItem
{
public:
    uint8_t unknown068[0x98];
};

// src: PDB 1.10.155 (class TESObjectREFR: base TESForm, spExtraList at its offset, the size, 0x110); a private
// stand-in of the flag-only shared header, which declares no virtuals past TESForm's
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xe0];
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 100
    unsigned short usRefScale;                                                        // 108
    unsigned char eModelState;                                                        // 10a
    bool bPredestroyed;                                                               // 10b
    unsigned char unknown010c[0x4];
};

// src: PDB 1.10.155 (class MagicTarget: the destructor, Dispel with its parameters, the members at their offsets,
// the size, 0x18); a private stand-in of the flag-only shared header, which declares no Dispel
class MagicTarget
{
public:
    virtual ~MagicTarget();

    // src: PC_PDB_2019 0x140c6b4c0
    bool Dispel(const MagicItem* apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, ActiveEffect* apActiveEffect);

    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (class Actor: bases TESObjectREFR and MagicTarget; the size, 0x490); a private stand-in of
// the flag-only shared header
class Actor : public TESObjectREFR, public MagicTarget
{
public:
    unsigned char unknown128[0x368];
};

// The null handle (BSUntypedPointerHandle<21, 5>::hNull, src: PDB 1.10.155), read at its use through its
// placeholder because the shared map does not name it.
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// The removal callback captures the robot by reference.
struct BuildABotRemoval
{
    TESObjectREFR& arRobot;
};

// src: PC_PDB_2019 0x1409ed970
int RemoveBuildABotItem(const BuildABotRemoval* apRemoval, TESForm* apForm);

namespace BuildABot
{
    // src: PC_PDB_2019 0x1409ea9d0
    void RemoveInstanceDataEffects(TESObjectREFR& arRobot)
    {
        ExtraDataList* pExtraList = arRobot.spExtraList.pPtr;
        TESObjectARMO::InstanceData* pInstanceData = static_cast<TESObjectARMO::InstanceData*>(pExtraList->GetInstanceData());
        if (!pInstanceData)
            return;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments = pInstanceData->GetEnchantmentArray();
        Actor* pActor = (arRobot.cFormType == 0x41) ? static_cast<Actor*>(&arRobot) : 0;   // ACHR_ID
        if (pEnchantments && pActor)
        {
            for (EnchantmentItem* pEnchantment : *pEnchantments)
            {
                pActor->Dispel(pEnchantment, BSUntypedPointerHandle_21_5_hNull, 0);
            }
        }

        if (auto effects = pInstanceData->pEnchantments)
        {
            const unsigned int count = effects->size;
            BuildABotRemoval removal = { arRobot };
            auto it = effects->begin().pItem;
            auto end = count ? effects->data + count : nullptr;
            for (; it != end; ++it)
            {
                if (RemoveBuildABotItem(&removal, *it) != BSContainer::Continue)
                    break;
            }
        }
    }
}
