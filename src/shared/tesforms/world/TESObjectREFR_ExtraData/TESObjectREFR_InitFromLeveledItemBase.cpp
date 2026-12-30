#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSScrapArray.h"

// TESObjectREFR::InitFromLeveledItemBase: resolves a reference placed from a leveled item into one concrete item.

class TESForm
{
public:
    virtual void FormSlot000();
    virtual void FormSlot001();
    virtual void FormSlot002();
    virtual void FormSlot003();
    virtual void FormSlot004();
    virtual void FormSlot005();
    virtual void FormSlot006();
    virtual void FormSlot007();
    virtual void FormSlot008();
    virtual void FormSlot009();
    virtual void FormSlot010();
    virtual void FormSlot011();
    virtual void FormSlot012();
    virtual void AddChange(uint32_t changeFlags);
    virtual void FormSlot014();
    virtual void FormSlot015();
    virtual void FormSlot016();
    virtual void FormSlot017();
    virtual void FormSlot018();
    virtual void FormSlot019();
    virtual void FormSlot020();
    virtual void FormSlot021();
    virtual void FormSlot022();
    virtual void FormSlot023();
    virtual void FormSlot024();
    virtual void FormSlot025();
    virtual void FormSlot026();
    virtual void FormSlot027();
    virtual void FormSlot028();
    virtual void FormSlot029();
    virtual void FormSlot030();
    virtual void FormSlot031();
    virtual void FormSlot032();
    virtual void FormSlot033();
    virtual void FormSlot034();
    virtual void FormSlot035();
    virtual void FormSlot036();
    virtual void FormSlot037();
    virtual void FormSlot038();
    virtual void FormSlot039();
    virtual void FormSlot040();
    virtual void FormSlot041();
    virtual void FormSlot042();
    virtual void FormSlot043();
    virtual void FormSlot044();
    virtual void FormSlot045();
    virtual void FormSlot046();
    virtual void FormSlot047();
    virtual void FormSlot048();
    virtual void FormSlot049();
    virtual void FormSlot050();
    virtual void FormSlot051();
    virtual void FormSlot052();
    virtual void FormSlot053();
    virtual void FormSlot054();
    virtual void FormSlot055();
    virtual void FormSlot056();
    virtual void FormSlot057();
    virtual void FormSlot058();
    virtual void FormSlot059();
    virtual void FormSlot060();
    virtual void FormSlot061();
    virtual void FormSlot062();
    virtual void FormSlot063();
    virtual void FormSlot064();
    virtual void FormSlot065();
    virtual void FormSlot066();
    virtual void FormSlot067();
    virtual void FormSlot068();
    virtual void FormSlot069();
    virtual void FormSlot070();
    virtual void FormSlot071();
    virtual void FormSlot072();
    virtual void FormSlot073();
    virtual void FormSlot074();
    virtual void FormSlot075();
    virtual void FormSlot076();
    virtual void FormSlot077();
    virtual void FormSlot078();
    virtual void FormSlot079();
    virtual void FormSlot080();
    virtual void FormSlot081();
    virtual void FormSlot082();
    virtual void FormSlot083();
    virtual void FormSlot084();
    virtual void FormSlot085();
    virtual void FormSlot086();
    virtual void FormSlot087();
    virtual void FormSlot088();
    virtual void FormSlot089();
    virtual void FormSlot090();
    virtual void FormSlot091();
    virtual void FormSlot092();
    virtual void FormSlot093();
    virtual void FormSlot094();
    virtual void FormSlot095();
    virtual void FormSlot096();
    virtual void FormSlot097();
    virtual void FormSlot098();
    virtual void FormSlot099();
    virtual void FormSlot100();
    virtual void FormSlot101();
    virtual void FormSlot102();
    virtual void FormSlot103();
    virtual void FormSlot104();
    virtual void FormSlot105();
    virtual void FormSlot106();
    virtual void FormSlot107();
    virtual void FormSlot108();
    virtual void FormSlot109();
    virtual void FormSlot110();
    virtual void FormSlot111();
    virtual void FormSlot112();
    virtual void FormSlot113();
    virtual void FormSlot114();
    virtual void FormSlot115();
    virtual void FormSlot116();
    virtual void FormSlot117();
    virtual void FormSlot118();
    virtual void FormSlot119();
    virtual void FormSlot120();
    virtual void FormSlot121();
    virtual void FormSlot122();
    virtual void FormSlot123();
    virtual void FormSlot124();
    virtual void FormSlot125();
    virtual void FormSlot126();
    virtual void FormSlot127();
    virtual void FormSlot128();
    virtual void FormSlot129();
    virtual void FormSlot130();
    virtual void FormSlot131();
    virtual void FormSlot132();
    virtual void FormSlot133();
    virtual void FormSlot134();
    virtual void FormSlot135();
    virtual void FormSlot136();
    virtual void FormSlot137();
    virtual void FormSlot138();
    virtual void FormSlot139();
    virtual void FormSlot140();
    virtual void FormSlot141();
    virtual void FormSlot142();
    virtual void FormSlot143();
    virtual void FormSlot144();
    virtual void FormSlot145();
    virtual void FormSlot146();
    virtual void FormSlot147();
    virtual void FormSlot148();
    virtual void FormSlot149();
    virtual void FormSlot150();
    virtual void FormSlot151();
    virtual void FormSlot152();
    virtual void FormSlot153();
    virtual void FormSlot154();
    virtual void FormSlot155();
    virtual void FormSlot156();
    virtual void FormSlot157();
    virtual void FormSlot158();
    virtual void FormSlot159();
    virtual void FormSlot160();
    virtual void FormSlot161();
    virtual void FormSlot162();
    virtual void FormSlot163();
    virtual void FormSlot164();
    virtual void FormSlot165();
    virtual void FormSlot166();
    virtual void FormSlot167();
    virtual void FormSlot168();
    virtual void FormSlot169();
    virtual void SetObjectReference(TESForm* object);

    void* formFields[2];
    uint8_t formFlags[2];
    uint8_t formType;
};

class TESBoundObject;
class TESObjectREFR;
class TBO_InstanceData;
class TESLevItem;
class TESLeveledList;

class ExtraDataList
{
public:
    TESLevItem* GetLeveledItemBase() const;
    void SetOverrideName(const char* name);
    void SetCount(int16_t count);
    bool RemoveExtra(uint8_t type);
    TBO_InstanceData* CreateInstanceData(TESBoundObject* object, bool generateName);
    void DeleteThis();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->refCount);
    }
    ~BSTSmartPointer()
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            pointer->DeleteThis();
    }

    T* pointer;
};

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();
    bool IsDefault() const;
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList> extraList, TESBoundObject* object) const;

    TESForm* owner;
    void* extraFields[2];
};

class ScrapHeap;


void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);

// A BSTArray whose block comes from the thread's scrap heap.
template <class T>
class BSScrapArray
{
public:
    BSScrapArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            if (base.size)
            {
                T* element = static_cast<T*>(allocator.data);
                size_t count = base.size;
                do
                {
                    element->~T();
                    ++element;
                } while (--count);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    bool InitialReserve(uint32_t count)
    {
        return BSTArrayBase_InitialReserve(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), count, sizeof(T));
    }
    uint32_t size() const { return base.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class BGSKeyword;

struct INSTANCE_FILTER
{
    bool IsEmpty() const { return level == 0 && !modsOnly && !noTemplate && keywords.size() == 0; }

    uint32_t level;
    bool modsOnly;
    bool noTemplate;
    BSScrapArray<BGSKeyword*> keywords;
};

namespace BGSMod {
namespace Template {
class Items
{
public:
    static bool CreateInstanceDataForReference(::TESObjectREFR* reference, const ::INSTANCE_FILTER* filter,
                                               bool useDefault);
};
}  // namespace Template
}  // namespace BGSMod

struct CALCED_OBJECT
{
    TESForm* form;
    const char* overrideName;
    uint16_t count;
    ContainerItemExtra itemExtra;
    INSTANCE_FILTER instanceFilter;
};

class TESLeveledList
{
public:
    void CalculateCurrentFormListForRef(TESObjectREFR* reference, BSScrapArray<CALCED_OBJECT>& list,
                                        bool useCount);
};

class TESLevItem
{
public:
    void* boundObjectFields[13];
    TESLeveledList leveledList;
};

class TESObjectREFR : public TESForm
{
public:
    void InitFromLeveledItemBase();
    void InitScripts();
    void CalcLooseModRank();

    void* referenceFields[24];
    TESBoundObject* objectReference;
    void* moreReferenceFields[3];
    ExtraDataList* extraList;
};

// src: PC_PDB_2019 0x140480260
void TESObjectREFR::InitFromLeveledItemBase()
{
    TESLevItem* leveledItem = extraList->GetLeveledItemBase();
    if (leveledItem)
    {
        BSScrapArray<CALCED_OBJECT> calcobjA;
        calcobjA.InitialReserve(16);
        leveledItem->leveledList.CalculateCurrentFormListForRef(this, calcobjA, false);
        if (calcobjA.size() && calcobjA[0].form)
        {
            SetObjectReference(calcobjA[0].form);
            AddChange(0x80);
            if (!calcobjA[0].itemExtra.IsDefault())
            {
                TESBoundObject* object = objectReference;
                calcobjA[0].itemExtra.AddToExtraDataList(extraList, object);
            }
            const char* name = calcobjA[0].overrideName;
            if (name && *name)
                extraList->SetOverrideName(name);
            if (calcobjA[0].form->formType == 0x2c)
            {
                extraList->SetCount(calcobjA[0].count);
                AddChange(0x400);
            }
            else
            {
                extraList->SetCount(1);
            }
            extraList->RemoveExtra(0x35);
            extraList->RemoveExtra(0xba);
            const INSTANCE_FILTER& filter = calcobjA[0].instanceFilter;
            BGSMod::Template::Items::CreateInstanceDataForReference(this, &filter, filter.IsEmpty());
            extraList->CreateInstanceData(objectReference, true);
            InitScripts();
        }
    }
    CalcLooseModRank();
}
