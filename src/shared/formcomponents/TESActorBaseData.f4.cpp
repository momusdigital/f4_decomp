// Functions of shared/formcomponents/TESActorBaseData in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"
#include <type_traits>
#include <intrin.h>
#include "Setting.h"
#include "shared/FACTION_RANK.h"
#include "types/TESFaction.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/ACTOR_BASE_DATA.h"

// @f4 0x140148280  shared/formcomponents/TESActorBaseData.cpp:703
namespace ns_TESActorBaseData_CopyComponent {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kActorBaseDataContext = 0x62 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};


class TESFile;
class TESForm : public BaseFormComponent {
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* file);
    virtual bool LoadPartial(TESFile* file);
    virtual bool LoadEdit(TESFile* file);
    virtual TESForm* CreateDuplicateForm(bool copyEditorID, void* formMap);
    virtual bool AddChange(int flags);
};

class TESBoundAnimObject : public TESForm {
    char boundObjectFields[0x60];
};

class TESLevItem;
class BGSVoiceType;
class TESActorBase;


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& destination) const;

    void Clear()
    {
        if (this->data)
            this->size = 0;
    }
};

class TESActorBaseData : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* component);

private:
    enum { kActorBaseChange = 2, kTemplateCount = 13 };

    void MarkActorBaseChanged();

    struct ACTOR_BASE_DATA {
        int flags;
        short xpValueOffset;
        short level;
        unsigned short calcLevelMin;
        unsigned short calcLevelMax;
        unsigned short dispositionBase;
        unsigned short templateUseFlags;
        unsigned short bleedoutOverride;
    } actorData;
    unsigned int changeFlags;
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    TESForm* baseTemplateForm;
    TESForm** templateForms;
    TESForm* originalBaseTemplateForm;
    TESForm* legendaryTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> factions;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

inline void TESActorBaseData::MarkActorBaseChanged()
{
    TESActorBase* actor = static_cast<TESActorBase*>(this);
    if (actor)
        actor->AddChange(kActorBaseChange);
}

// src: PC_PDB_2019 0x140148280
void TESActorBaseData::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESActorBaseData* source = dynamic_cast<TESActorBaseData*>(apCopyFC);
    if (!source)
        return;

    actorData.flags = source->actorData.flags;
    MarkActorBaseChanged();
    actorData.xpValueOffset = source->actorData.xpValueOffset;
    MarkActorBaseChanged();
    actorData.level = source->actorData.level;
    MarkActorBaseChanged();
    actorData.calcLevelMin = source->actorData.calcLevelMin;
    MarkActorBaseChanged();
    actorData.calcLevelMax = source->actorData.calcLevelMax;
    MarkActorBaseChanged();
    actorData.dispositionBase = source->actorData.dispositionBase;
    MarkActorBaseChanged();

    {
        AutoMemContext context(kActorBaseDataContext);
        factions.Clear();
        etMemContextS = kActorBaseDataContext;
        source->factions.CopyTo(factions);
    }

    deathItem = source->deathItem;
    voiceType = source->voiceType;
    baseTemplateForm = source->baseTemplateForm;
    actorData.templateUseFlags = source->actorData.templateUseFlags;
    if (source->templateForms) {
        if (!templateForms) {
            templateForms = static_cast<TESForm**>(
                MemoryManager::GetSingleton().Allocate(kTemplateCount * sizeof(TESForm*), 0, false));
        }
        for (unsigned int index = 0; index < kTemplateCount; ++index)
            templateForms[index] = source->templateForms[index];
    } else {
        ::operator delete[](templateForms);
        templateForms = 0;
    }
    originalBaseTemplateForm = source->originalBaseTemplateForm;
    legendaryTemplate = source->legendaryTemplate;
    actorData.bleedoutOverride = source->actorData.bleedoutOverride;
}
}   // namespace ns_TESActorBaseData_CopyComponent

// @f4 0x140149340  shared/formcomponents/TESActorBaseData.cpp:576
namespace ns_TESActorBaseData_CreateTemplateActorBase {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEMPLATE_ACTOR_BASE = 0x64
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// A per-thread flag word. Bit 0 is set while a template actor base is being built. What it switches off is not
// known and the published symbols do not name the two accessors, so they are named after the bit. They are written
// in the sense the game uses them: true means the bit is clear.
extern __declspec(thread) uint32_t BGSSaveLoadGame_iThreadSpecificFlags;

inline bool IsTemplateBuildFlagClear() { return !(BGSSaveLoadGame_iThreadSpecificFlags & 1); }

inline void SetTemplateBuildFlagClear(bool abClear)
{
    if (!abClear)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
}

class TESDataHandler
{
public:
    static TESForm* CreateFormOfType(ENUM_FORM_ID aeType);
};

class TESActorBase;

// Actor base data (field names from the modding community; layout from the 2019 PC symbols).
struct ACTOR_BASE_DATA
{
    unsigned int   uiActorBaseFlags;    // 0x0
    short          sXPValueOffset;      // 0x4
    short          sLevel;              // 0x6
    short          sCalcLevelMin;       // 0x8
    short          sCalcLevelMax;       // 0xA
    short          sBaseDisposition;    // 0xC
    unsigned short usTemplateUseFlags;  // 0xE: bit 15 marks a base whose template data has been copied in
};

class TESActorBaseData : public BaseFormComponent
{
public:
    // src: shared symbol map ?CopyFromTemplateForms@TESNPC@@UEAAXPEAPEAVTESActorBase@@@Z (the override of this slot)
    virtual void CopyFromTemplateForms(TESActorBase** appTemplateBaseA);   // 0x38

    // src: shared symbol map ?SetCopiedTemplate@TESActorBaseData@@QEAAX_N@Z (inlined in this function)
    void SetCopiedTemplate(bool abCopied)
    {
        if (abCopied)
            actorData.usTemplateUseFlags |= 0x8000;
        else
            actorData.usTemplateUseFlags &= 0x7FFF;
    }

    static TESActorBase* CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA);

    ACTOR_BASE_DATA actorData;   // 0x08
};

// The bound-object part of an actor base (0x68 bytes with TESForm); not modelled here.
class TESBoundAnimObject : public TESForm
{
public:
    std::aligned_storage<0x48, 8>::type unk020;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData   // TESActorBaseData at 0x68
{
};

// src: PC_PDB_2019 0x140149340
TESActorBase* TESActorBaseData::CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBaseA)
{
    AutoMemContext memContext(MEM_CONTEXT_TEMPLATE_ACTOR_BASE);
    const bool bWasClear = IsTemplateBuildFlagClear();
    SetTemplateBuildFlagClear(false);
    TESActorBase* pNewBase = static_cast<TESActorBase*>(
        TESDataHandler::CreateFormOfType(static_cast<ENUM_FORM_ID>(apOriginalBase->cFormType)));
    pNewBase->Copy(apOriginalBase);
    pNewBase->SetCopiedTemplate(false);
    pNewBase->CopyFromTemplateForms(appTemplateBaseA);
    SetTemplateBuildFlagClear(bWasClear);
    return pNewBase;
}
}   // namespace ns_TESActorBaseData_CreateTemplateActorBase

// @f4 0x140149ad0  shared/formcomponents/TESActorBaseData.cpp:900
namespace ns_TESActorBaseData_SetFactionRank {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class TESFile;
template<class K, class V> class BSTHashMap;
class TESBoundAnimObject : public TESForm {
public:
    char boundState[0x48];
};
class TESFaction;
struct FACTION_RANK {
    TESFaction* pFaction;
    char cRank;
    FACTION_RANK(const FACTION_RANK& other) : pFaction(other.pFaction), cRank(other.cRank) {}
    FACTION_RANK(TESFaction* faction, char rank) : pFaction(faction), cRank(rank) {}
};
template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator {
        T* current;
        iterator(T* value) : current(value) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };
    iterator begin() const { return !size ? 0 : static_cast<T*>(data); }
    iterator end() const { return !size ? 0 : static_cast<T*>(data) + size; }
    void Add(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != unsigned(-1))
            new (static_cast<T*>(data) + index) T(value);
    }
    void RemoveAt(unsigned index) {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};
class TESActorBaseData : public BaseFormComponent {
public:
    char actorFields[0x48];
    BSTArray<FACTION_RANK> FactionsA;
    void SetFactionRank(TESFaction* apFaction, char acRank);
};
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {};

// src: PC_PDB_2019 0x140149ad0
void TESActorBaseData::SetFactionRank(TESFaction* apFaction, char acRank)
{
    MemoryContextScope context(0x62);
    if (!apFaction)
        return;
    unsigned index = 0;
    bool found = false;
    for (FACTION_RANK& entry : FactionsA) {
        found = (entry.pFaction == apFaction);
        if (found) {
            if (acRank == -1)
                FactionsA.RemoveAt(index);
            else
                entry.cRank = acRank;
            break;
        }
        ++index;
    }
    if (!found)
        FactionsA.Add(FACTION_RANK(apFaction, acRank));
    TESActorBase* owner = static_cast<TESActorBase*>(this);
    if (owner)
        owner->AddChange(0x40);
}
}   // namespace ns_TESActorBaseData_SetFactionRank

// @f4 0x140149dc0  shared/formcomponents/TESActorBaseData.cpp:2850
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESActorBaseData_LoadGame {
// TESActorBaseData::LoadGame (0x140149dc0): reads the actor base data and the faction list from a save.
#define BSTARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class BGSLoadFormData
{
public:
    uint8_t unk00[0x18];
    uint32_t iChangeFlags;   // +0x18 (+0x40 in the buffer)
    uint8_t unk1c[0x0c];
};


class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
public:
    bool GetChanged(uint32_t uiFlag) const { return ((iChangeFlags >> uiFlag) & 1) != 0; }
};

struct BGSChangeFlags
{
    BGSChangeFlags(uint32_t f) : iFlags(f) {}
    uint32_t iFlags;
};

class BGSSaveLoadGame
{
public:
    bool GetChange(TESForm* apForm, BGSChangeFlags aFlags);
};
extern BGSSaveLoadGame* pSaveLoadGame;

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID

class TESLevItem;
class BGSVoiceType;
class TESGlobal;

struct FACTION_RANK
{
    TESFaction* pFaction;
    int8_t cRank;
};


template <class T>
class FactionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* p) : pCur(p) {}
        ~iterator() {}
        bool operator!=(const iterator& r) const { return pCur != r.pCur; }
        T* operator->() const { return pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T* pCur;
    };
    T* QData() const { return (T*)data; }
    iterator begin() { T* p = 0; if (size) p = QData(); return iterator(p); }
    iterator end() { return iterator(!size ? 0 : QData() + size); }
    __forceinline void RemoveNull()
    {
        iterator it = begin();
        while (it != end() && true)
        {
            if (!it->pFaction)
                it = erase(it);
            else
                ++it;
        }
    }
    void clear() { if (data) size = 0; }
    void SetAllocSize(uint32_t n)
    {
        BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, n, sizeof(T));
    }
    void Add(const T& item)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (uiIndex != 0xFFFFFFFF)
        {
            T* p = QData() + uiIndex;
            if (p) *p = item;
        }
    }
    iterator erase(iterator it)
    {
        uint32_t uiIndex = (uint32_t)(it.pCur - QData());
        if (size == 1)
            clear();
        else
        {
            MoveItems(data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        return iterator(!size ? 0 : QData() + uiIndex);
    }
};

class TESActorBaseData : public BaseFormComponent
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    FactionArray<FACTION_RANK> FactionsA;
};

class TESBoundAnimObject : public TESForm
{
public:
    uint8_t unk20[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData
{
};

void TESActorBaseData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    MemoryContextScope kScope(0x62);
    if (apLoadGameBuffer->GetChanged(1))
    {
        bool bFlag = (bool)(actorData.iActorBaseFlags & 1);
        apLoadGameBuffer->LoadDataEndian(&actorData, sizeof(ACTOR_BASE_DATA), 1);
        if ((bool)(actorData.iActorBaseFlags & 1) != bFlag)
        {
            TESForm* pForm = dynamic_cast<TESForm*>(this);
            if (pForm)
            {
                bool bChanged = pSaveLoadGame->GetChange(pForm, 0x1000000);
                TESActorBase* pBase = static_cast<TESActorBase*>(this);
                if (!bChanged)
                {
                    if (pBase) pBase->AddChange(0x1000000);
                }
                else
                {
                    if (pBase) pBase->RemoveChange(0x1000000);
                }
            }
        }
        if (bFlag)
            actorData.iActorBaseFlags |= 1;
        else
            actorData.iActorBaseFlags &= ~1u;
    }
    if (apLoadGameBuffer->GetChanged(6))
    {
        uint32_t uiCount = apLoadGameBuffer->LoadVariableSizedValue();
        FactionsA.clear();
        FactionsA.SetAllocSize(uiCount);
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            FACTION_RANK factionRank;
            factionRank.pFaction = 0;
            factionRank.cRank = 0;
            unsigned int uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            factionRank.pFaction = dynamic_cast<TESFaction*>(TESForm_GetFormByNumericID(uiFormID));
            apLoadGameBuffer->LoadDataEndian(&factionRank.cRank, 1, 1);
            FactionsA.Add(factionRank);
        }
        FactionsA.RemoveNull();
    }
}
}   // namespace ns_TESActorBaseData_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14014a7c0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_58c5dc61 {
struct Elem { void* ptr; uint64_t pad; };
struct Ctx {
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.ptr == 0); return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x14014a7c0
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_58c5dc61

// @f4 0x1429ab590  shared/formcomponents/TESActorBaseData.cpp:98
namespace ns_init_fAlignMaxKarma {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace ns_init_fAlignMaxKarma

// @f4 0x1429ab600  shared/formcomponents/TESActorBaseData.cpp:97
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);

// @f4 0x1429ab6f0  shared/formcomponents/TESActorBaseData.cpp:95
namespace ns_init_uLegendaryRarity {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace ns_init_uLegendaryRarity

// @f4 0x142b577d0
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);

// @f4 0x142b57810
namespace ns_atexit_fAlignMinKarma {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace ns_atexit_fAlignMinKarma

// @f4 0x142b57850
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
