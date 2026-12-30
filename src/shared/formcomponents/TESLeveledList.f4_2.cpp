// Functions of shared/formcomponents/TESLeveledList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "Actor.h"
#include "types/BGSKeyword.h"

// @f4 0x14015bdb0  shared/formcomponents/TESLeveledList.cpp:796
namespace ns_TESLeveledList_CalculateCurrentFormList {
class TESGlobal;
class TESBoundObject;
class TESLeveledList;
struct INSTANCE_FILTER;
enum LeveledListAllBelowForce {};

extern unsigned short Actor_GetLevel(const Actor *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);

extern void RunEpicAdjustment(unsigned short aPlayerLevel, int &arTargetLevel, INSTANCE_FILTER &arOutInstanceFilter);

template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

typedef BSTArray<BSTTuple<BGSKeyword *, unsigned>, BSScrapArrayAllocator> KeywordArray;
extern bool BSTArray_CopyTo_BGSKeyword_uint(const KeywordArray *self, KeywordArray &dest);
extern void BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(KeywordArray *self, const KeywordArray &other);

struct KeywordChances : KeywordArray {
    KeywordChances() {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    KeywordChances(const KeywordChances &other) { BSTArray_BSTTuple_BGSKeyword_unsigned_int_BSScrapArrayAllocator_ctor_TESLeveledList(this, other); }
    KeywordChances &operator=(const KeywordChances &other) {
        BSTArray_CopyTo_BGSKeyword_uint(&other, *this);
        return *this;
    }
    ~KeywordChances() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned auiReserve) {
        this->heap = 0;
        this->data = 0;
        this->capacity = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (this->data) {
            T *pItem = static_cast<T *>(this->data);
            const unsigned count = this->size;
            for (unsigned i = 0; i < count; ++i, ++pItem)
                pItem->~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T &operator[](unsigned index) { return static_cast<T *>(this->data)[index]; }
    void PopBack() {
        (*this)[this->size - 1].~T();
        --this->size;
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm *pOwnerForm;
    void *pOwnerGlobal;
    float fHealthMult;
};

struct INSTANCE_FILTER {
    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
    INSTANCE_FILTER &operator=(const INSTANCE_FILTER &arOther) {
        levelOverride = arOther.levelOverride;
        tierStartLevel = arOther.tierStartLevel;
        altLevelsPerTier = arOther.altLevelsPerTier;
        keywordChances = arOther.keywordChances;
        epic = arOther.epic;
        return *this;
    }

    unsigned levelOverride;
    unsigned char tierStartLevel;
    unsigned char altLevelsPerTier;
    bool epic;
    KeywordChances keywordChances;
};

struct CALCED_OBJECT {
    TESBoundObject *object;
    const char *overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

struct LEVELED_OBJECT {
    TESForm *pForm;
    ContainerItemExtra *pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

class TESGlobal : public TESForm {
public:
    char globalData[0x10];
    float value;
};

namespace BSRandom {
unsigned UnsignedInt(unsigned aMin, unsigned aMax);
unsigned UnsignedInt(unsigned aMax);
}

struct KeywordChanceApplier {
    INSTANCE_FILTER *pFilter;
};
extern void BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(KeywordChanceApplier *self, void *apKeywordChances);

class TESBoundObject : public TESForm {
public:
    char boundObjectData[0x48];
};

class TESLeveledList : public BaseFormComponent {
public:
    virtual unsigned char GetChanceNone();
    virtual bool GetMultCalc();
    virtual int GetMaxLevelDifference();
    virtual const char *GetOverrideName();

    void CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount, BSScrapArray<CALCED_OBJECT> &arOutCont,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                  INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName);
    static TESLeveledList *AddCalcedObject(BSScrapArray<CALCED_OBJECT> &arCont, TESBoundObject *apObject, int aiCount,
                                           const ContainerItemExtra *apExtra, const INSTANCE_FILTER *apInstanceFilter,
                                           const char *apOverrideName);
    TESGlobal *GetSpecialGlobal() const;

protected:
    void CalculateCurrentForm(unsigned short asLevel, TESForm *&apOutForm, unsigned short &asOutCount,
                              ContainerItemExtra *&apOutExtra, INSTANCE_FILTER &arOutInstanceFilter, bool abRecurse,
                              LeveledListAllBelowForce aeAllBelowForce, bool abEpicLoot, bool abClampToPlayer);

    TESGlobal *pChanceGlobal;
    void *pKeywordChanceA;
    LEVELED_OBJECT *pLeveledListA;
    LEVELED_OBJECT **pScriptAddedListA;
    unsigned char ucScriptListCount;
    unsigned char ucBaseListCount;
    unsigned char cChanceNone;
    unsigned char cLLFlags;
    unsigned char cMaxUseAllCount;
};

class TESLevItem : public TESBoundObject, public TESLeveledList {
};

class TESLevCharacter : public TESBoundObject, public TESLeveledList {
};
class TESLevSpell : public TESBoundObject, public TESLeveledList {
};
static inline TESLeveledList *GetLeveledList(TESForm *apForm) {
    int eType = apForm->cFormType;
    if (eType == 0x2e)
        return &static_cast<TESLevCharacter &>(*apForm);
    else if (eType == 0x38)
        return &static_cast<TESLevItem &>(*apForm);
    else if (eType == 0x55)
        return &static_cast<TESLevSpell &>(*apForm);
    return 0;
}

extern Actor *pPlayer_2;

// src: PC_PDB_2019 0x14015bdb0
void TESLeveledList::CalculateCurrentFormList(unsigned short asLevel, unsigned short asCount,
                                              BSScrapArray<CALCED_OBJECT> &arOutCont,
                                              LeveledListAllBelowForce aeAllBelowForce, bool abClampToPlayer,
                                              INSTANCE_FILTER *apInstanceFilter, const char *apOverrideName) {
    if (asLevel < 1)
        asLevel = 1;
    if (asCount == 0)
        return;

    INSTANCE_FILTER localfilter;
    INSTANCE_FILTER *instancefilter = apInstanceFilter ? apInstanceFilter : &localfilter;
    BSScrapArray<CALCED_OBJECT> tempcalcA(16);
    if (!apOverrideName || !*apOverrideName)
        apOverrideName = GetOverrideName();

    if (GetMultCalc()) {
        for (int i = 0; i < asCount; ++i) {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            INSTANCE_FILTER localfilter2;
            localfilter2 = *instancefilter;
            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, localfilter2, false, aeAllBelowForce, false,
                                 abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    &localfilter2, apOverrideName);
                } else if (form->IsBoundObject()) {
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, &localfilter2, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, &localfilter2, 0);
                }
            }
        }
    } else {
        {
            TESForm *pcalcform = 0;
            unsigned short uscalccount = 0;
            ContainerItemExtra *pcalcextra = 0;
            // The flag test follows initialization. The other path reuses all three output slots.
            if (cLLFlags & 4)
                goto useAll;

            CalculateCurrentForm(asLevel, pcalcform, uscalccount, pcalcextra, *instancefilter, false, aeAllBelowForce,
                                 false, abClampToPlayer);
            if (pcalcform && uscalccount) {
                unsigned short count = uscalccount;
                TESForm *form = pcalcform;
                TESLeveledList *pList = GetLeveledList(form);
                if (pList) {
                    pList->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce, abClampToPlayer,
                                                    instancefilter, apOverrideName);
                } else if (form->IsBoundObject()) {
                    // The single draw checks the virtual predicate again before adding the form.
                    form->IsBoundObject();
                    TESLeveledList *pAdded = AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(form),
                                                             count, pcalcextra, instancefilter, apOverrideName);
                    if (pAdded)
                        pAdded->CalculateCurrentFormList(asLevel, count, tempcalcA, aeAllBelowForce,
                                                         abClampToPlayer, instancefilter, 0);
                }
            }
        }
        // Both paths join at the count loop, skipping the chance roll after a single draw.
        goto scaleCounts;

    useAll:
        {
            unsigned char ucChanceNone = GetChanceNone();
            if (BSRandom::UnsignedInt(0, 100) >= ucChanceNone) {
                {
                    KeywordChanceApplier applier;
                    applier.pFilter = instancefilter;
                    BGSTypedFormValuePair_ForEachPair_lambda_41c785e8(&applier, pKeywordChanceA);
                }
                TESGlobal *pSpecial = GetSpecialGlobal();
                if (pSpecial) {
                    int itargetlevel = asLevel;
                    unsigned uiRoll = BSRandom::UnsignedInt(100);
                    unsigned short usPlayerLevel = Actor_GetLevel(pPlayer_2);
                    if (uiRoll < static_cast<unsigned>(pSpecial->value)) {
                        RunEpicAdjustment(usPlayerLevel, itargetlevel, *instancefilter);
                        instancefilter->epic = true;
                        asLevel = static_cast<unsigned short>(itargetlevel);
                    }
                }
                LEVELED_OBJECT *pList = pLeveledListA;
                if (pList) {
                    unsigned uiAdded = 0;
                    for (unsigned char i = 0; i < ucBaseListCount; ++i) {
                        if (asLevel < pList[i].sLevel)
                            continue;
                        if (pList[i].cChanceNone && BSRandom::UnsignedInt(0, 100) <= pList[i].cChanceNone)
                            continue;
                        TESForm *pForm = pList[i].pForm;
                        unsigned short usCount = pList[i].sCount;
                        ContainerItemExtra *pExtra = pList[i].pItemExtra;
                        if (pForm && usCount) {
                            TESLeveledList *pSubList = 0;
                            int type = pForm->cFormType;
                            if (type == 0x2e)
                                pSubList = &static_cast<TESLevCharacter &>(*pForm);
                            else if (type == 0x38)
                                pSubList = &static_cast<TESLevItem &>(*pForm);
                            else if (type == 0x55)
                                pSubList = &static_cast<TESLevSpell &>(*pForm);
                            unsigned uiOldSize = tempcalcA.size;
                            if (pSubList) {
                                INSTANCE_FILTER localfilter2(*instancefilter);
                                pSubList->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                   abClampToPlayer, &localfilter2, apOverrideName);
                            } else if (pForm->IsBoundObject()) {
                                instancefilter->levelOverride = asLevel;
                                TESLeveledList *pAdded =
                                    AddCalcedObject(tempcalcA, static_cast<TESBoundObject *>(pForm), usCount, pExtra,
                                                    instancefilter, apOverrideName);
                                if (pAdded) {
                                    INSTANCE_FILTER localfilter2(*instancefilter);
                                    pAdded->CalculateCurrentFormList(asLevel, usCount, tempcalcA, aeAllBelowForce,
                                                                     abClampToPlayer, &localfilter2, 0);
                                }
                            }
                            if (uiOldSize < tempcalcA.size) {
                                uiAdded += tempcalcA.size - uiOldSize;
                                if (cMaxUseAllCount && uiAdded >= cMaxUseAllCount) {
                                    while (tempcalcA.size > cMaxUseAllCount)
                                        tempcalcA.PopBack();
                                    i = ucBaseListCount;
                                }
                            }
                        }
                    }
                }
            }
        }

    scaleCounts:
        for (unsigned i = 0; i < tempcalcA.size; ++i)
            tempcalcA[i].count *= asCount;
    }
    for (unsigned i = 0; i < tempcalcA.size; ++i)
        AddCalcedObject(arOutCont, tempcalcA[i].object, tempcalcA[i].count, &tempcalcA[i].itemExtra,
                        &tempcalcA[i].instanceFilter, tempcalcA[i].overrideName);
}
}   // namespace ns_TESLeveledList_CalculateCurrentFormList

// @f4 0x14015e180  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CALCED_OBJECT {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;

    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArray_CopyTo_BGSKeyword_uint(void const* self, void* arDestArray);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
private:
    template<class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

class TESBoundObject;
class TESGlobal;
class BGSKeyword;
class ContainerItemExtra;
extern void ContainerItemExtra_ctor(ContainerItemExtra*);
extern void ContainerItemExtra_Copy(ContainerItemExtra* self, ContainerItemExtra const* apCopy);

class ContainerItemExtra {
    TESForm* pOwnerForm;
    union {
        TESGlobal* pOwnerGlobal;
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;
public:
    ContainerItemExtra() { ContainerItemExtra_ctor(this); }
};

template<class T, class U> struct BSTTuple {
    T first;
    U second;
};

struct INSTANCE_FILTER {
    unsigned levelOverride;
    unsigned char tierStartLevel, altLevelsPerTier;
    bool epic;
    BSTArray<BSTTuple<BGSKeyword*, unsigned>, BSScrapArrayAllocator> keywordChances;

    INSTANCE_FILTER() : levelOverride(0), tierStartLevel(0), altLevelsPerTier(0), epic(false) {}
};

struct CALCED_OBJECT {
    TESBoundObject* object;
    const char* overrideName;
    int count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;

    CALCED_OBJECT(const CALCED_OBJECT& other) {
        object = other.object;
        overrideName = other.overrideName;
        count = other.count;
        ContainerItemExtra_Copy(&itemExtra, &other.itemExtra);
        instanceFilter.levelOverride = other.instanceFilter.levelOverride;
        instanceFilter.tierStartLevel = other.instanceFilter.tierStartLevel;
        instanceFilter.altLevelsPerTier = other.instanceFilter.altLevelsPerTier;
        BSTArray_CopyTo_BGSKeyword_uint(&other.instanceFilter.keywordChances, &instanceFilter.keywordChances);
        instanceFilter.epic = other.instanceFilter.epic;
    }
};

template<> template<>
// src: PC_PDB_2019 0x14015e180
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::ConstructItems<const CALCED_OBJECT&>(
    unsigned aiStartIndex, unsigned aiCount, const CALCED_OBJECT& aP0)
{
    CALCED_OBJECT* next = static_cast<CALCED_OBJECT*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CALCED_OBJECT(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CALCED_OBJECT
