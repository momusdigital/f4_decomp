#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "ActorValue.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "enums/MagicSystem.h"

class BSFixedStringCS {
public:
    BSFixedStringCS();
    ~BSFixedStringCS();
    BSStringPool::Entry *pData;
};

struct TESFullName {
    struct Methods {
        void *baseMethods[8];
        const char *(*getFullName)(const TESFullName *);
    };
    const Methods *methods;
    void *strFullName;
    const char *GetFullName() const { return methods->getFullName(this); }
};
class MagicItem {
public:
    char formData[0x68];
    TESFullName fullName;
};
class EffectItem;
class EffectSetting {
public:
    char formData[0x20];
    TESFullName fullName;
    char components[0x70 - 0x20 - sizeof(TESFullName)];
    struct EffectSettingData {
        unsigned iFlags;
        char parameters[0x60 - 4];
        int eArchetype;
        ActorValueInfo *pPrimaryAV;
    } data;
    bool IsPersistent() const { return (data.iFlags >> 9) & 1; }
};
class ActiveEffect {
public:
    char controllerAndSource[0x48];
    MagicItem *pSpell;
    EffectItem *pEffect;
    char targetAndTiming[0x84 - 0x58];
    unsigned uiFlags;
    bool IsInactive() const { return (uiFlags >> 15) & 1; }
    bool IsActive() const { return !IsInactive(); }
    int eConditionStatus;
    unsigned short usUniqueID;
    int eCastingSource;
    EffectSetting *QEffectSetting() const;
};
typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPointer;

class PipboyValue {
public:
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame();
    virtual void Serialize(void *);
    virtual void SerializeChanges(void *, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned uiId;
    bool IsDirtyToGame, IsDirtyToCompanion;
    PipboyValue *pParentValue;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
        : PipboyValue((unsigned __int64)owner), Value(initial) {}
    T Value;
};
class PipboyObject : public PipboyValue {
    friend class PipboyStatsData;
    void AddMember(const BSFixedString &arName, PipboyValue *apMember);

public:
    template <class T> PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue);
};
class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue *owner);
    template <class T> T &CreateElement();
    char elementsAndChanges[0x80 - sizeof(PipboyValue)];
};

static inline void *AllocateValue(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}
static inline void FreeBlock(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
}

template <class T, int Limit, class Policy> class BSStringT {
public:
    T *pString;
    unsigned short sLen, sMaxLen;
    bool Set(const char *text, size_t maxLen);
    void Init() {
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
    }
    void Init(const char *text) {
        Init();
        Set(text, 0);
    }
    void Free() {
        if (pString) {
            FreeBlock(pString);
            pString = 0;
        }
    }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}

// The string is passed in caller storage and consumed by the constructor.
extern PipboyValue *PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor(void *mem, BSString &value, PipboyValue *parent);

namespace nsStatsMenuUtils {
void GetEffectDisplayInfo(MagicItem *apEffectSource, EffectItem *apEffectInfo, float &arMagnitude,
                          float &arDuration);
}
class PipboyInventoryData {
public:
    enum ITEM_ICON_ID : int;
    static void GetAbbrev(const EffectItem *apEffect, BSString &arOutAbbrev);
};
namespace nsPipboyStatsData {
PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const ActiveEffectPointer &);
}

class EffectItem {
public:
    void GetDescription(BSString &arBuffer, char const *apBeginTagFormat, char const *apEndTagFormat,
                        float aCalcedMagnitude, float aCalcedDuration);
};

struct Entry {
    const void *key;
    PipboyObject *value;
    Entry *next;
};
// Each map passes its kernel as the receiver, followed by the entries and hash.
struct Kernel;
struct EffectKernel;
extern bool BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(Kernel *self, Entry *apTable, unsigned auiHashValue, MagicItem *const &aKey,
                          PipboyObject *const &aValue, NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_MagicItem_PipboyObject(Kernel *self);
extern bool BSTScatterTableKernel_SetAt_PipboyStatsData(EffectKernel *self, Entry *apTable, unsigned auiHashValue,
                          const ActiveEffectPointer &aKey, PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_ActiveEffect(EffectKernel *self);

struct Kernel {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline Entry *Find(const MagicItem *key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key, 0);
        Entry *match = 0;
        if (entries) {
            Entry *e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    __forceinline void SetAt(MagicItem *hashKey, MagicItem *const &key, PipboyObject *const &value) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)hashKey, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, handler))
            BSTScatterTableBase_Rehash_MagicItem_PipboyObject(this);
    }
};
struct EffectKernel {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline void SetAt(const ActiveEffectPointer &key, PipboyObject *const &value) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pPtr, 0);
        unsigned hashValue = hash;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_PipboyStatsData(this, entries, hashValue, key, value, handler))
            BSTScatterTableBase_Rehash_ActiveEffect(this);
    }
};

// The member lookup returns the array stored under the supplied key.
extern PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject *self, const BSFixedString &arName);

extern BSFixedString PipboyStatsData_ActiveEffectSourceNameKeySC, PipboyStatsData_ActiveEffectTypeKeySC, PipboyStatsData_ActiveEffectsArrayKeySC, PipboyStatsData_ActiveEffectEntryNameKeySC, PipboyStatsData_ActiveEffectEntryValueKeySC, PipboyStatsData_ActiveEffectEntryDurationKeySC,
    PipboyStatsData_ActiveEffectEntryActiveKeySC, PipboyStatsData_ActiveEffectEntryCustomDescKeySC, PipboyStatsData_ActiveEffectEntryShowPercentKeySC;

static inline bool IsExperienceEffect(const ActiveEffect *effect) {
    const ActorValueInfo *av = effect->QEffectSetting()->data.pPrimaryAV;
    return ActorValue::QInstance().pEXPERIENCE == av;
}
class PipboyStatsData {
    char dataGroupAndEventSinks[0xc8];
    PipboyObject &rPlayerStatsObject;
    PipboyArray *pActiveEffectsArray;
    struct {
        void *base;
        Kernel kernel;
    } ActiveEffectsMap;
    struct {
        void *base;
        EffectKernel kernel;
    } ActiveEffectEntriesMap;

private:
    PipboyStatsData();
    void AddEffect(const ActiveEffectPointer &arspEffect);
};

// src: PC_PDB_2019 0x140c41520
void PipboyStatsData::AddEffect(const ActiveEffectPointer &arspEffect) {
    MagicItem *peffectSource = arspEffect.pPtr->pSpell;
    PipboyArray *effects;
    BSString abbrev;
    BSString effectDescription;
    {
        MagicItem *key = peffectSource;
        Entry *found = ActiveEffectsMap.kernel.Find(key);
        PipboyObject *sourceEntry = found ? found->value : 0;
        if (sourceEntry) {
            effects = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(sourceEntry, PipboyStatsData_ActiveEffectsArrayKeySC);
        } else {
            PipboyObject &created = pActiveEffectsArray->CreateElement<PipboyObject>();
            PipboyObject *newSourceEntry = &created;
            {
                BSString name;
                name.Init(peffectSource->fullName.GetFullName());
                created.CreateMember(PipboyStatsData_ActiveEffectSourceNameKeySC, name);
                name.Free();
            }
            {
                int icon = nsPipboyStatsData::GetEffectIconID(arspEffect);
                void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<unsigned>));
                PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<unsigned>(&created, icon) : 0;
                created.AddMember(PipboyStatsData_ActiveEffectTypeKeySC, member);
            }
            {
                void *mem = AllocateValue(sizeof(PipboyArray));
                effects = mem ? new (mem) PipboyArray(&created) : 0;
                created.AddMember(PipboyStatsData_ActiveEffectsArrayKeySC, effects);
            }
            ActiveEffectsMap.kernel.SetAt(peffectSource, key, newSourceEntry);
        }
    }
    PipboyObject &reffectEntry = effects->CreateElement<PipboyObject>();
    ActiveEffect *pactiveEffect = arspEffect.pPtr;
    float magnitude = 0.0f;
    float duration = 0.0f;
    {
        PipboyObject *effectEntry = &reffectEntry;
        bool showDuration = true;
        bool isPercent = false;
        nsStatsMenuUtils::GetEffectDisplayInfo(peffectSource, pactiveEffect->pEffect, magnitude, duration);
        abbrev.Init();
        effectDescription.Init();
        PipboyInventoryData::GetAbbrev(arspEffect.pPtr->pEffect, abbrev);
        if (arspEffect.pPtr->QEffectSetting()->data.eArchetype == 0x1f) {
            showDuration = false;
            isPercent = true;
        } else if (IsExperienceEffect(arspEffect.pPtr)) {
            isPercent = true;
        } else if (abbrev.sLen == 0) {
            BSFixedStringCS descriptionTag;
            arspEffect.pPtr->pEffect->GetDescription(effectDescription, "", "", FLT_MAX, FLT_MAX);
            const char *text = effectDescription.pString;
            if (text) {
                char prefix = *text;
                if (static_cast<unsigned char>(prefix) == '$' || prefix == '%') {
                    isPercent = prefix == '%';
                    abbrev.Set(text + 1, 0);
                }
            }
        }
        if (abbrev.sLen == 0) {
            abbrev.Set(arspEffect.pPtr->QEffectSetting()->fullName.GetFullName(), 0);
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<bool>));
            PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<bool>(&reffectEntry, true) : 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryCustomDescKeySC, member);
        }
        {
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<BSString>));
            PipboyValue *member;
            if (mem) {
                BSString entryText = {0, 0, 0};
                entryText.Set(abbrev.pString ? abbrev.pString : "", 0);
                member = PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor(mem, entryText, &reffectEntry);
            } else
                member = 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryNameKeySC, member);
        }
        {
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<float>));
            PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<float>(&reffectEntry, magnitude) : 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryValueKeySC, member);
        }
        if (showDuration) {
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<float>));
            PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<float>(&reffectEntry, duration) : 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryDurationKeySC, member);
        }
        {
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<bool>));
            PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<bool>(&reffectEntry, isPercent) : 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryShowPercentKeySC, member);
        }
        {
            bool persistent =
                arspEffect.pPtr->IsActive() && (arspEffect.pPtr->eCastingSource != MagicSystem::INSTANT || duration > 0.0f ||
                                                arspEffect.pPtr->QEffectSetting()->IsPersistent());
            void *mem = AllocateValue(sizeof(PipboyPrimitiveValue<bool>));
            PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<bool>(&reffectEntry, persistent) : 0;
            reffectEntry.AddMember(PipboyStatsData_ActiveEffectEntryActiveKeySC, member);
        }
        ActiveEffectEntriesMap.kernel.SetAt(arspEffect, effectEntry);
    }
    effectDescription.Free();
    abbrev.Free();
}
