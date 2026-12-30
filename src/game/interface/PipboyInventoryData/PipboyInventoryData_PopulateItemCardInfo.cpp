#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "Actor.h"
#include "Scaleform_GFx_Value.h"
#include <new>
#include <string.h>
#include "shared/BSTArrayIteratorBase.h"
#include "types/BGSKeyword.h"
#include "TESObjectREFR.h"

// The engine routes every heap allocation through its memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

// The case-sensitive interned string handle (stand-in: the shared headers only declare it).
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* apString);
    BSFixedStringCS(const BSFixedStringCS& arString);
    ~BSFixedStringCS();
    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace detail
{
    template <class T, bool CS> class BSFixedString
    {
    public:
        BSStringPool::Entry* pData;
    };
}
const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& arString);

template <class T1, class T2> struct BSTTuple
{
    T1 first;
    T2 second;
};

// Q14: the array's clear-and-free, which the game's BSTArray destructor runs before its bases' destructors
template <class T, class TAllocator> inline void FreeArray(BSTArray<T, TAllocator>& arArray)
{
    if (arArray.data)
    {
        arArray.Deallocate();
        arArray.size = 0;
    }
}


template <class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    BSTArrayIterator& operator--()
    {
        --pCurrent;
        return *this;
    }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

template <class T> class BSTArrayHomedIterator : public BSTArrayIteratorBase
{
public:
    BSTArrayHomedIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayHomedIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayHomedIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    BSTArrayHomedIterator& operator--()
    {
        --pCurrent;
        return *this;
    }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

// Stand-in: the heap array's iteration members over the shared base types.
template <class T> class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayHomedIterator<T> reverse_iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    reverse_iterator rbegin() { return reverse_iterator(!size ? 0 : static_cast<T*>(data) + (size - 1)); }
    reverse_iterator rend() { return reverse_iterator(!size ? 0 : static_cast<T*>(data) - 1); }
};
template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    typedef BSTArrayHomedIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }
};

class TBO_InstanceData;
class EnchantmentItem;
class EffectItem;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
    virtual void VirtualSlot1(); virtual void VirtualSlot2(); virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5(); virtual void VirtualSlot6();
    virtual BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* GetEnchantmentArray();
};

template <> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    ~BSTSmartPointer()
    {
        TBO_InstanceData* pdata = pPtr;
        if (pdata && pdata->DecRef() == 0)
            delete pdata;
    }
    TBO_InstanceData* pPtr;
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    float GetHealthPerc() const;
    EnchantmentItem* GetEnchantment() const;
};

void* FindEntryInType35Collection(void* apExtraList);
float GetScaledCount(void* apExtraList, void* apObject);

// The keyword component of a form (stand-in).
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
    uint64_t SourceFiles_pArray;
    uint64_t pKeywordsA;
};

class TESBoundObject : public TESForm
{
public:
    virtual void VirtualSlot74();
    virtual TESForm* GetMagicItemOwner();
    virtual void VirtualSlot76(); virtual void VirtualSlot77(); virtual void VirtualSlot78(); virtual void VirtualSlot79(); virtual void VirtualSlot80(); virtual void VirtualSlot81(); virtual void VirtualSlot82(); virtual void VirtualSlot83(); virtual void VirtualSlot84(); virtual void VirtualSlot85(); virtual void VirtualSlot86();
    virtual TBO_InstanceData* GetBaseInstanceData();
};

class ActorValueInfo
{
public:
    const char* QAbbreviation() const;
};

class EffectSetting
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t Elements_pBuffer; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0;
    ActorValueInfo* pPrimaryAV;
};

class EffectItem
{
public:
    float GetMagnitude() const;
    uint64_t unk00;
    uint64_t unk08;
    EffectSetting* pEffectSetting;
};

class MagicItem : public TESBoundObject
{
public:
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    BGSKeywordForm keywords;
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;
};
class AlchemyItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};

class MagicItemOwner : public TESForm
{
public:
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    MagicItem* pMagicItem;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
};

class TESAmmo : public TESBoundObject
{
public:
    static bool GetReloadsWithAmmoRef(const TESAmmo* apAmmo);
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130;
    BGSKeywordForm keywords;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint32_t unk168;
    uint8_t cFlags;
    bool IsPlayable() const { return !((cFlags >> 1) & 1); }
    uint8_t unk16d; uint16_t unk16e; uint64_t unk170;
    detail::BSFixedString<char, true> sShortName;
};

enum MELEE_ATTACK_SPEED {};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        uint64_t unk10; uint64_t Elements_pBuffer; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
        TESAmmo* pAmmo;
    };
    MELEE_ATTACK_SPEED GetMeleeAttackSpeed() const;
    static const char* GetMeleeAttackSpeedLabel(MELEE_ATTACK_SPEED aeSpeed);

    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    TESAmmo* pAmmo;
    uint64_t WeaponData_pEquipSlot; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8; uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint32_t unk2c8; uint16_t unk2cc; uint8_t unk2ce;
    int8_t cWeaponType;
};

class TESObjectARMO : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        uint64_t unk10; uint64_t Elements_pBuffer; uint64_t unk20; uint64_t unk28; uint64_t unk30;
        void* pResistances;
    };
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t WeaponData_pEquipSlot;
    BGSKeywordForm keywords;
};

class TESObjectMISC : public TESBoundObject
{
public:
    typedef BSTArray<BSTTuple<TESForm*, unsigned int>, BSTArrayHeapAllocator> ComponentArray;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; uint64_t unkd8; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150;
    ComponentArray* pComponents;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apData) : BGSObjectInstance(apObject, apData) {}
};

class PlayerCharacter : public Actor
{
public:
    virtual void VirtualSlot74(); virtual void VirtualSlot75(); virtual void VirtualSlot76(); virtual void VirtualSlot77(); virtual void VirtualSlot78(); virtual void VirtualSlot79(); virtual void VirtualSlot80(); virtual void VirtualSlot81(); virtual void VirtualSlot82(); virtual void VirtualSlot83(); virtual void VirtualSlot84(); virtual void VirtualSlot85(); virtual void VirtualSlot86(); virtual void VirtualSlot87(); virtual void VirtualSlot88(); virtual void VirtualSlot89(); virtual void VirtualSlot90(); virtual void VirtualSlot91(); virtual void VirtualSlot92(); virtual void VirtualSlot93(); virtual void VirtualSlot94(); virtual void VirtualSlot95(); virtual void VirtualSlot96(); virtual void VirtualSlot97(); virtual void VirtualSlot98(); virtual void VirtualSlot99(); virtual void VirtualSlot100(); virtual void VirtualSlot101(); virtual void VirtualSlot102(); virtual void VirtualSlot103(); virtual void VirtualSlot104(); virtual void VirtualSlot105(); virtual void VirtualSlot106(); virtual void VirtualSlot107(); virtual void VirtualSlot108(); virtual void VirtualSlot109(); virtual void VirtualSlot110(); virtual void VirtualSlot111(); virtual void VirtualSlot112(); virtual void VirtualSlot113(); virtual void VirtualSlot114(); virtual void VirtualSlot115(); virtual void VirtualSlot116(); virtual void VirtualSlot117(); virtual void VirtualSlot118(); virtual void VirtualSlot119(); virtual void VirtualSlot120();
    virtual float GetInventoryWeight(TESBoundObject* apObject, const void* apStack, float afWeight, void* apExtra);
    uint64_t unk490; uint64_t unk498; uint64_t unk4a0; uint64_t unk4a8; uint64_t unk4b0; uint64_t unk4b8; uint64_t unk4c0; uint64_t unk4c8; uint64_t unk4d0; uint64_t unk4d8; uint64_t unk4e0; uint64_t unk4e8; uint64_t unk4f0; uint64_t unk4f8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5a0; uint64_t unk5a8; uint64_t unk5b0; uint64_t unk5b8; uint64_t unk5c0; uint64_t unk5c8; uint64_t unk5d0; uint64_t unk5d8; uint64_t unk5e0; uint64_t unk5e8; uint64_t unk5f0; uint64_t unk5f8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6a0; uint64_t unk6a8; uint64_t unk6b0; uint64_t unk6b8; uint64_t unk6c0; uint64_t unk6c8; uint64_t unk6d0; uint64_t unk6d8; uint64_t unk6e0; uint64_t unk6e8; uint64_t unk6f0; uint64_t unk6f8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7a0; uint64_t unk7a8; uint64_t unk7b0; uint64_t unk7b8; uint64_t unk7c0; uint64_t unk7c8; uint64_t unk7d0; uint64_t unk7d8; uint64_t unk7e0; uint64_t unk7e8; uint64_t unk7f0; uint64_t unk7f8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8a0; uint64_t unk8a8; uint64_t unk8b0; uint64_t unk8b8; uint64_t unk8c0; uint64_t unk8c8; uint64_t unk8d0; uint64_t unk8d8; uint64_t unk8e0; uint64_t unk8e8; uint64_t unk8f0; uint64_t unk8f8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958; uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988; uint64_t unk990; uint64_t unk998; uint64_t unk9a0; uint64_t unk9a8; uint64_t unk9b0; uint64_t unk9b8; uint64_t unk9c0; uint64_t unk9c8; uint64_t unk9d0; uint64_t unk9d8; uint64_t unk9e0; uint64_t unk9e8; uint64_t unk9f0; uint64_t unk9f8; uint64_t unka00; uint64_t unka08; uint64_t unka10; uint64_t unka18; uint64_t unka20; uint64_t unka28; uint64_t unka30; uint64_t unka38; uint64_t unka40; uint64_t unka48; uint64_t unka50; uint64_t unka58; uint64_t unka60; uint64_t unka68; uint64_t unka70; uint64_t unka78; uint64_t unka80; uint64_t unka88; uint64_t unka90; uint64_t unka98; uint64_t unkaa0; uint64_t unkaa8; uint64_t unkab0; uint64_t unkab8; uint64_t unkac0; uint64_t unkac8; uint64_t unkad0; uint64_t unkad8; uint64_t unkae0; uint64_t unkae8; uint64_t unkaf0; uint64_t unkaf8; uint64_t unkb00; uint64_t unkb08; uint64_t unkb10; uint64_t unkb18; uint64_t unkb20; uint64_t unkb28; uint64_t unkb30; uint64_t unkb38; uint64_t unkb40; uint64_t unkb48; uint64_t unkb50; uint64_t unkb58; uint64_t unkb60; uint64_t unkb68; uint64_t unkb70; uint64_t unkb78; uint64_t unkb80; uint64_t unkb88; uint64_t unkb90; uint64_t unkb98; uint64_t unkba0; uint64_t unkba8; uint64_t unkbb0; uint64_t unkbb8; uint64_t unkbc0; uint64_t unkbc8; uint64_t unkbd0; uint64_t unkbd8; uint64_t unkbe0; uint64_t unkbe8; uint64_t unkbf0; uint64_t unkbf8; uint64_t unkc00; uint64_t unkc08; uint64_t unkc10; uint64_t unkc18; uint64_t unkc20; uint64_t unkc28; uint64_t unkc30; uint64_t unkc38; uint64_t unkc40; uint64_t unkc48; uint64_t unkc50; uint64_t unkc58; uint64_t unkc60; uint64_t unkc68; uint64_t unkc70; uint64_t unkc78; uint64_t unkc80; uint64_t unkc88; uint64_t unkc90; uint64_t unkc98; uint64_t unkca0; uint64_t unkca8; uint64_t unkcb0; uint64_t unkcb8; uint64_t unkcc0; uint64_t unkcc8; uint64_t unkcd0; uint64_t unkcd8; uint64_t unkce0; uint64_t unkce8; uint64_t unkcf0; uint64_t unkcf8; uint64_t unkd00; uint64_t unkd08; uint64_t unkd10; uint64_t unkd18; uint64_t unkd20; uint64_t unkd28; uint64_t unkd30; uint64_t unkd38; uint64_t unkd40; uint64_t unkd48; uint64_t unkd50; uint64_t unkd58; uint64_t unkd60; uint64_t unkd68; uint64_t unkd70; uint64_t unkd78;
    TESObjectREFR* pAmmoRefData;
};
extern NiPointer<PlayerCharacter> pPlayer;

unsigned int TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR* apRef, const TESBoundObject* apObject);

class CombatFormulas
{
public:
    static float GetWeaponDisplayRateOfFire(const TESObjectWEAP& arWeapon, const TESObjectWEAP::InstanceData* apData);
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP>& arInstance);
    static float GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP>& arInstance, Actor* apActor);
};

class TESHealthForm
{
public:
    static unsigned int GetFormHealth(const TESForm* apForm, const TBO_InstanceData* apData);
};

class TESWeightForm
{
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apData);
};

class BSString
{
public:
    BSString() : pString(0), usLength(0), usMaxLength(0) {}
    ~BSString()
    {
        char* pstring = pString;
        if (pstring)
            MemoryManager::Instance().Deallocate(pstring, false);
    }
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t usLength;
    uint16_t usMaxLength;
};

class TESDescription
{
public:
    void Get(BSString* apOut, TESForm* apOwner);
};

// The legendary mod an item stack carries (stand-in).
struct LegendaryModEntry
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t Elements_pBuffer; uint64_t unk20; uint64_t unk28;
    TESDescription description;
};

class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    Stack* spStackData;
};

class BGSInventoryItem::Stack : public BSIntrusiveRefCounted
{
public:
    virtual ~Stack();
    Stack* spNextStack;
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
};

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arInfo);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arInfo, float afScale);
}

class PipboyInventoryData;

class PipboyValue
{
public:
    PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();

    uint64_t unk08;
    uint64_t pParentValue;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue
{
public:
    // Q14: the parent is passed as the integer the base constructor takes
    PipboyPrimitiveValue(const T& aValue, PipboyValue* apParent) : PipboyValue(reinterpret_cast<uint64_t>(apParent)), Value(aValue) {}

    T Value;
};

class PipboyArray : public PipboyValue
{
public:
    PipboyArray(PipboyValue* apParent);

    uint64_t Elements_pBuffer; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
};

class PipboyObject : public PipboyValue
{
    friend class PipboyInventoryData;
public:
    template <class T> T& CreateMember(const BSFixedString& arName);
    template <class T> PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

namespace Scaleform { namespace GFx {
    class Value::ObjectInterface
    {
    public:
        void ObjectRelease(Value* apValue, void* apData);
    };
}}

// Q14: the SDK's inline default constructor and destructor of a Scaleform value (the shared header is layout only)
class DisplayValue : public Scaleform::GFx::Value
{
public:
    DisplayValue()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }
    ~DisplayValue()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }
    bool IsManagedValue() const
    {
        return (static_cast<unsigned int>(Type) >> 6) & 1;
    }
};

class PipboyInventoryData
{
private:
    void PopulateItemCardInfo(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, PipboyObject* apData);
    PipboyObject& AddItemCardInfoEntry(const BSFixedStringCS& arText, BSFixedStringCS aValue, PipboyArray& arArray);
    PipboyObject& AddItemCardInfoEntry(const BSFixedStringCS& arText, int aiValue, PipboyArray& arArray);
    PipboyObject& AddItemCardInfoEntry(const BSFixedStringCS& arText, float afValue, PipboyArray& arArray);
    void PopulatePaperDollSection(const BGSInventoryItem* apInventoryItem, PipboyObject* apData);
};

// Q14: stand-in for the aid item's effect lambda (captures by reference: the syringer flag, the item, the HP total; this; the array)
struct AidEffectLambda
{
    int PipboyInventoryData_lambda_5333a19a_operator_call(EffectItem* apEffect) const;

    bool& isSyringerAmmo;
    AlchemyItem*& pitem;
    float& totalHPGain;
    PipboyInventoryData* pthis;
    PipboyArray& rarray;
};

// Q14: stand-in for the component lambda (captures the components array by reference)
struct ComponentLambda
{
    int PipboyInventoryData_lambda_4ce1469b_operator_call(TESForm* apComponent, unsigned int auiCount) const;

    PipboyArray& rarray;
};

// Q14: stand-in for the effect gathering lambda (captures the effect list by reference)
struct GatherEffectsLambda
{
    BSTArray<EffectItem*, BSTArrayHeapAllocator>& effects;
};
void BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398(const BSTArray<EffectItem*, BSTArrayHeapAllocator>* apList, const GatherEffectsLambda& arFunctor);

// Q14: stand-in for the armour value-pair lambda (captures this and the array)
struct ArmorValueLambda
{
    PipboyInventoryData* pthis;
    PipboyArray& rarray;
};
void BGSTypedFormValuePair_ForEachPair_lambda_7dfd42c3(const ArmorValueLambda& arFunctor, void* apPairs);

// Q14: stand-in for the enchantment effect lambda (captures this and the array)
struct EnchantEffectLambda
{
    PipboyInventoryData* pthis;
    PipboyArray& rarray;
};
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd(const BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* apList, const EnchantEffectLambda& arFunctor);

// Q14: stand-in for the per-effect lambda of an enchantment (captures the array and the enclosing lambda)
struct EnchantmentEffectLambda
{
    int PipboyInventoryData_lambda_2be16369_operator_call(EffectItem* apEffect) const;

    PipboyArray& rarray;
    const EnchantEffectLambda& effectItemLambda;
};

BGSKeyword* PowerArmor_GetBatteryKeyword();
BGSKeyword* PowerArmor_GetArmorKeyword();

extern BGSKeyword* ObjectTypeSyringerAmmo_DO_pForm;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern unsigned int uAmmoWeightPrecision_uValue_str;

extern BSFixedString PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedString PipboyInventoryData_PrecisionKeySC;
extern BSFixedString PipboyInventoryData_HPGainKeySC;
extern BSFixedString PipboyInventoryData_DamageTypeKeySC;
extern BSFixedString PipboyInventoryData_ComponentsKeySC;
extern BSFixedString PipboyInventoryData_ShowAsDescriptionKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardWeightKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardValueKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardAccuracyKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardRangeKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardAttackSpeedKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardRoFKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardDamageKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardRatioFormatSC;
extern BSFixedStringCS PipboyInventoryData_ItemCardHealthKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardDefenseRatingKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardChargeKeySC;

// Q14: the display rounding of an effect magnitude (round half up)
inline int RoundMagnitude(float afValue)
{
    int iValue = static_cast<int>(afValue);
    afValue -= static_cast<float>(iValue);
    return iValue + (afValue >= 0.5f);
}

// src: PC_PDB_2019 0x140c0e590
void PipboyInventoryData::PopulateItemCardInfo(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, PipboyObject* apData)
{
    PipboyArray* pitemArray = new PipboyArray(apData);
    apData->AddMember(PipboyInventoryData_ItemCardInfoKeySC, pitemArray);
    PipboyArray& itemArray = *pitemArray;

    TESBoundObject* pobject = apInventoryItem->pObject;
    BGSObjectInstance itemInstance(pobject, apStack->spExtra.pPtr->GetInstanceData());

    switch (pobject->cFormType)
    {
    case 0x30:
    {
        AlchemyItem* pitem = static_cast<AlchemyItem*>(pobject);
        float totalHPGain = 0.0f;
        bool isSyringerAmmo = pitem->keywords.HasKeyword(ObjectTypeSyringerAmmo_DO_pForm, 0);
        AidEffectLambda effectLambda = { isSyringerAmmo, pitem, totalHPGain, this, itemArray };
        for (EffectItem*& peffect : pitem->listOfEffects)
        {
            if (effectLambda.PipboyInventoryData_lambda_5333a19a_operator_call(peffect) != 1)
                break;
        }
        if (totalHPGain != 0.0f)
            apData->CreateMember<float>(PipboyInventoryData_HPGainKeySC, totalHPGain);
        break;
    }
    case 0x2c:
    {
        TESAmmo* pammo = static_cast<TESAmmo*>(pobject);
        if (pammo->keywords.HasKeyword(PowerArmor_GetBatteryKeyword(), 0))
        {
            char chargeText[0x104] = "\0";
            float fcharge = apStack->spExtra.pPtr->GetHealthPerc();
            if (!(fcharge >= 0.0f))
                fcharge = 1.0f;
            fcharge *= PowerArmor_fNewBatteryCapacity_uValue_str;
            unsigned int uiMaxCharge = static_cast<unsigned int>(PowerArmor_fNewBatteryCapacity_uValue_str);
            FormatTextBuffer(chargeText, 0x104, PipboyInventoryData_ItemCardRatioFormatSC.QString(), static_cast<unsigned int>(fcharge), uiMaxCharge);
            // Q14: the label is passed as a copy
            PipboyObject& entry = AddItemCardInfoEntry(BSFixedStringCS(PipboyInventoryData_ItemCardChargeKeySC), BSFixedStringCS(chargeText), itemArray);
            entry.CreateMember<unsigned int>(PipboyInventoryData_DamageTypeKeySC, 10);
        }
        break;
    }
    case 0x2b:
    {
        TESObjectWEAP* pweapon = static_cast<TESObjectWEAP*>(pobject);
        BGSObjectInstanceT<TESObjectWEAP> weapInstance(itemInstance.pObject, itemInstance.spInstanceData.pPtr);
        TESObjectWEAP::InstanceData* pweapData = static_cast<TESObjectWEAP::InstanceData*>(weapInstance.spInstanceData.pPtr ? weapInstance.spInstanceData.pPtr : (weapInstance.pObject ? static_cast<TESBoundObject*>(weapInstance.pObject)->GetBaseInstanceData() : 0));
        TESAmmo* pammo = pweapData ? pweapData->pAmmo : pweapon->pAmmo;
        if (pammo)
        {
            bool breloadsWithAmmoRef = TESAmmo::GetReloadsWithAmmoRef(pammo);
            PlayerCharacter* pplayer = pPlayer;
            if (breloadsWithAmmoRef && pplayer->pAmmoRefData)
            {
                const char* pammoText = GetTextAfterLocalizationId(pammo->sShortName);
                PipboyObject& entry = AddItemCardInfoEntry(BSFixedStringCS(pammoText), BSFixedStringCS("-"), itemArray);
                entry.CreateMember<unsigned int>(PipboyInventoryData_DamageTypeKeySC, 10);
            }
            else if (pammo->IsPlayable())
            {
                const char* pammoText = GetTextAfterLocalizationId(pammo->sShortName);
                unsigned int uiCount = TESObjectREFR_GetInventoryObjectCount(pplayer, pammo);
                PipboyObject& entry = AddItemCardInfoEntry(BSFixedStringCS(pammoText), static_cast<int>(uiCount), itemArray);
                entry.CreateMember<unsigned int>(PipboyInventoryData_DamageTypeKeySC, 10);
            }
        }
        if (static_cast<unsigned int>(pweapon->cWeaponType + 1) <= 7)
        {
            AddItemCardInfoEntry(PipboyInventoryData_ItemCardAttackSpeedKeySC, BSFixedStringCS(TESObjectWEAP::GetMeleeAttackSpeedLabel(pweapon->GetMeleeAttackSpeed())), itemArray);
        }
        else
        {
            AddItemCardInfoEntry(PipboyInventoryData_ItemCardRoFKeySC, CombatFormulas::GetWeaponDisplayRateOfFire(*pweapon, pweapData), itemArray);
            AddItemCardInfoEntry(PipboyInventoryData_ItemCardRangeKeySC, CombatFormulas::GetWeaponDisplayRange(weapInstance), itemArray);
            AddItemCardInfoEntry(PipboyInventoryData_ItemCardAccuracyKeySC, CombatFormulas::GetWeaponDisplayAccuracy(weapInstance, pPlayer), itemArray);
        }

        BSScrapArray<BSTTuple<unsigned int, float> > itemDamageInfo;
        PipboyInventoryUtils::FillDamageTypeInfo(*apInventoryItem, apStack, itemDamageInfo);
        for (BSTTuple<unsigned int, float>& info : itemDamageInfo)
        {
            unsigned int uiType = info.first;
            PipboyObject& entry = AddItemCardInfoEntry(PipboyInventoryData_ItemCardDamageKeySC, info.second, itemArray);
            entry.AddMember(PipboyInventoryData_DamageTypeKeySC, new PipboyPrimitiveValue<unsigned int>(uiType, &entry));
        }

        void* plegendary = FindEntryInType35Collection(apStack->spExtra.pPtr);
        if (plegendary)
        {
            BSString legendaryDesc;
            static_cast<LegendaryModEntry*>(plegendary)->description.Get(&legendaryDesc, 0);
            PipboyObject& entry = AddItemCardInfoEntry(BSFixedStringCS(legendaryDesc.QString()), 0, itemArray);
            entry.AddMember(PipboyInventoryData_ShowAsDescriptionKeySC, new PipboyPrimitiveValue<bool>(true, &entry));
        }
        FreeArray(itemDamageInfo);
        break;
    }
    case 0x23:
    {
        PipboyArray& componentArray = apData->CreateMember<PipboyArray>(PipboyInventoryData_ComponentsKeySC);
        TESObjectMISC::ComponentArray* pcomponents = static_cast<TESObjectMISC*>(pobject)->pComponents;
        ComponentLambda componentLambda = { componentArray };
        if (pcomponents)
        {
            for (BSTTuple<TESForm*, unsigned int>& component : *pcomponents)
            {
                if (componentLambda.PipboyInventoryData_lambda_4ce1469b_operator_call(component.first, component.second) == 0)
                    break;
            }
        }
        break;
    }
    case 0x1d:
    {
        TESObjectARMO* parmor = static_cast<TESObjectARMO*>(pobject);
        BSScrapArray<BSTTuple<unsigned int, float> > itemResistInfo;
        PipboyInventoryUtils::FillResistTypeInfo(*apInventoryItem, apStack, itemResistInfo, 1.0f);
        for (BSTTuple<unsigned int, float>& info : itemResistInfo)
        {
            unsigned int uiType = info.first;
            PipboyObject& entry = AddItemCardInfoEntry(PipboyInventoryData_ItemCardDefenseRatingKeySC, info.second, itemArray);
            entry.AddMember(PipboyInventoryData_DamageTypeKeySC, new PipboyPrimitiveValue<unsigned int>(uiType, &entry));
        }

        if (parmor->keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0))
        {
            float fhealth = GetScaledCount(apStack->spExtra.pPtr, parmor);
            if (fhealth >= 0.0f)
            {
                unsigned int uiMaxHealth = TESHealthForm::GetFormHealth(parmor, apStack->spExtra.pPtr->GetInstanceData());
                char parmorText[0x104] = "\0";
                FormatTextBuffer(parmorText, 0x104, "%u/%u", static_cast<unsigned int>(fhealth), uiMaxHealth);
                AddItemCardInfoEntry(PipboyInventoryData_ItemCardHealthKeySC, BSFixedStringCS(parmorText), itemArray);
            }
        }

        TBO_InstanceData* parmorData = apStack->spExtra.pPtr->GetInstanceData();
        if (!parmorData)
            parmorData = parmor->GetBaseInstanceData();
        if (parmorData)
        {
            ArmorValueLambda valueLambda = { this, itemArray };
            BGSTypedFormValuePair_ForEachPair_lambda_7dfd42c3(valueLambda, static_cast<TESObjectARMO::InstanceData*>(parmorData)->pResistances);
        }

        ExtraDataList* pextra = apStack->spExtra.pPtr;
        TBO_InstanceData* pinstanceData = itemInstance.spInstanceData.pPtr;
        EnchantEffectLambda effectItemLambda = { this, itemArray };
        TESEnchantableForm* penchantable = dynamic_cast<TESEnchantableForm*>(itemInstance.pObject);
        if (penchantable)
        {
            if (!pinstanceData && pextra)
                pinstanceData = pextra->GetInstanceData();
            if (pinstanceData)
            {
                BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* penchantments = pinstanceData->GetEnchantmentArray();
                if (penchantments)
                    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_9f7090dd(penchantments, effectItemLambda);
            }
            EnchantmentItem* penchantment = penchantable->pFormEnchanting;
            if (!penchantment && pextra)
                penchantment = pextra->GetEnchantment();
            if (penchantment)
            {
                EnchantmentEffectLambda effectLambda = { effectItemLambda.rarray, effectItemLambda };
                for (EffectItem*& peffect : penchantment->listOfEffects)
                {
                    if (effectLambda.PipboyInventoryData_lambda_2be16369_operator_call(peffect) != 1)
                        break;
                }
            }
        }

        void* plegendary = FindEntryInType35Collection(apStack->spExtra.pPtr);
        if (plegendary)
        {
            BSString legendaryDesc;
            static_cast<LegendaryModEntry*>(plegendary)->description.Get(&legendaryDesc, 0);
            PipboyObject& entry = AddItemCardInfoEntry(BSFixedStringCS(legendaryDesc.QString()), 0, itemArray);
            entry.AddMember(PipboyInventoryData_ShowAsDescriptionKeySC, new PipboyPrimitiveValue<bool>(true, &entry));
        }
        PopulatePaperDollSection(apInventoryItem, apData);
        FreeArray(itemResistInfo);
        break;
    }
    }

    // slot 49 (+0x188), named IsWater in the shared header: the game's code uses it as the magic-item test here
    if (pobject->IsWater())
    {
        MagicItem* pmagicItem = static_cast<MagicItemOwner*>(static_cast<TESBoundObject*>(pobject)->GetMagicItemOwner())->pMagicItem;
        BSTArray<EffectItem*, BSTArrayHeapAllocator> effects;
        GatherEffectsLambda gatherLambda = { effects };
        BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_21694398(&pmagicItem->listOfEffects, gatherLambda);
        for (BSTArray<EffectItem*, BSTArrayHeapAllocator>::reverse_iterator iter = effects.rbegin(); iter != effects.rend(); --iter)
        {
            DisplayValue tmpDisplayVal;
            float fmagnitude = (*iter)->GetMagnitude();
            float fdisplay = fmagnitude < 1.0f ? 1.0f : static_cast<float>(RoundMagnitude(fmagnitude));
            char pabbrev[0x104] = "\0";
            ActorValueInfo* pactorValue = (*iter)->pEffectSetting->pPrimaryAV;
            if (pactorValue)
            {
                const char* pabbrevStr = pactorValue->QAbbreviation();
                if (pabbrevStr && *pabbrevStr)
                    strcpy_s(pabbrev, 0x104, pactorValue->QAbbreviation());
            }
            AddItemCardInfoEntry(BSFixedStringCS(pabbrev), fdisplay, itemArray);
        }
        FreeArray(effects);
    }
    else
    {
        float fweight = TESWeightForm::GetFormWeight(pobject, itemInstance.spInstanceData.pPtr);
        if (!(fweight > 0.0f))
            fweight = 0.0f;
        PipboyObject& entry = AddItemCardInfoEntry(PipboyInventoryData_ItemCardWeightKeySC, pPlayer->GetInventoryWeight(pobject, apStack, fweight, 0), itemArray);
        unsigned int uiWeightCount = 1;
        if (pobject->cFormType == 0x2c)
            uiWeightCount = uAmmoWeightPrecision_uValue_str;
        entry.AddMember(PipboyInventoryData_PrecisionKeySC, new PipboyPrimitiveValue<unsigned int>(uiWeightCount, &entry));
        AddItemCardInfoEntry(PipboyInventoryData_ItemCardValueKeySC, BGSInventoryItemUtils::GetInventoryValue(apInventoryItem->pObject, *apStack->spExtra.pPtr), itemArray);
    }
}
