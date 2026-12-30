// Functions of shared/formcomponents/BGSMod_Template in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/BGSKeyword.h"
#include "shared/BGSLocalizedString.h"
#include "types/ExtraDataList.h"
#include "types/INSTANCE_FILTER.h"
#include "types/TBO_InstanceData.h"
#include "types/BaseExtraList.h"

// @f4 0x140050720  shared/formcomponents/BGSMod_Template.cpp:428
namespace ns_BGSMod_Template_Item_ctor_Data {
// src: PC_PDB_2019 0x140050720
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context an item copy runs in.
const uint32_t kContextItemCopy = 0x62;

class Items;



class TESFullName
{
public:
    TESFullName() {}
    virtual ~TESFullName();
    virtual bool GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BGSLocalizedString cName; // 0x08
};

namespace BGSMod
{
    class Container
    {
    public:
        struct Data
        {
            uint64_t unk00;  // 0x00
            uint64_t unk08;  // 0x08
            uint32_t unk10;  // 0x10
            uint32_t unk14;  // 0x14
        };

        Container(const Container& arCopy, const Data& arData);
        void GetData(Data& arData) const;
        void Set(const Data& arData);

        uint64_t unk00; // 0x00
        uint32_t unk08; // 0x08
        uint32_t unk0C; // 0x0C
    };

    class Template
    {
    public:
        class Item : public TESFullName, public Container
        {
        public:
            struct Data : Container::Data
            {
                BGSKeyword** pNameKeywordA;      // 0x18
                unsigned short usLevelMin;       // 0x20
                unsigned short usLevelMax;       // 0x22
                unsigned short usParent;         // 0x24
                unsigned char cTierStartLevel;   // 0x26
                unsigned char cAltLevelsPerTier; // 0x27
                unsigned char cKeywords;         // 0x28
                bool bDefault;                   // 0x29
                bool bFullNameEditorOnly;        // 0x2A
            };

            Item(const Item& arItem, Data& arData);
            void SetName(Data& arData);

            Items* pParentTemplate;          // 0x20
            BGSKeyword** pNameKeywordA;      // 0x28
            unsigned short usParent;         // 0x30
            unsigned char cLevelMin;         // 0x32
            unsigned char cLevelMax;         // 0x33
            unsigned char cKeywords;         // 0x34
            unsigned char cTierStartLevel;   // 0x35
            unsigned char cAltLevelsPerTier; // 0x36
            bool bDefault : 1;               // 0x37
            bool bFullNameEditorOnly : 1;
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

BGSMod::Template::Item::Item(const Item& arItem, Data& arData)
    : TESFullName(), Container(arItem, arData)
{
    pParentTemplate = arItem.pParentTemplate;
    usParent = arItem.usParent;
    cLevelMin = arItem.cLevelMin;
    cLevelMax = arItem.cLevelMax;
    bDefault = false;
    cKeywords = 0;
    pNameKeywordA = 0;

    SetName(arData);

    const char* pFullName = arItem.GetFullName();

    BSMemoryContext context(kContextItemCopy);
    cName.SetString(pFullName);
}
}   // namespace ns_BGSMod_Template_Item_ctor_Data

// @f4 0x140051400  shared/formcomponents/BGSMod_Template.cpp:275
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// The plugin file being read.
class Unknown_File {
public:
    uint32_t TESFile_GetTESChunk();
    bool TESFile_NextChunk();
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);
};

static const uint32_t kUnknown_ObjectCount = 0x4554424f;
static const uint32_t kUnknown_Stop = 0x504f5453;

class Unknown;

// TESFullName and BGSMod::Template::Item vtables.  src: f4decomp_symbols.json
extern const void* TESFullName_vftable[];
extern const void* BGSMod_Template_Item_vftable[];

void BGSLocalizedString_ctor(void* name) throw();

// The name component.  src: RTTI (TESFullName)
struct Unknown_FullName {
    Unknown_FullName()
    {
        vtable = TESFullName_vftable;
        BGSLocalizedString_ctor(&name);
    }

    const void* const* vtable;
    const char* name;
};

// The keyword container of an item (BGSMod::Container).
// src: PC_PDB_2019 0x140050d00
struct Unknown_Container {
    Unknown_Container() : data(0), size(0) {}

    void* data;
    uint32_t size;
};

// One item of the template (BGSMod::Template::Item).  src: RTTI
// src: PC_PDB_2019 0x1400523f0
struct Unknown_Item : Unknown_FullName, Unknown_Container {
    Unknown_Item()
    {
        bDefault = false;
        bFullNameEditorOnly = false;
        vtable = BGSMod_Template_Item_vftable;
        pParentTemplate = 0;
        pNameKeywordA = 0;
        usParent = 0xffff;
        cLevelMin = 0;
        cLevelMax = 0;
        cKeywords = 0;
        cTierStartLevel = 0;
        cAltLevelsPerTier = 0;
    }
    void BGSMod_Template_Item_Load(Unknown_File* apFile);

    Unknown* pParentTemplate;
    void** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray of template items.
struct Unknown_Items {
    Unknown_Item** Data() const { return static_cast<Unknown_Item**>(allocator.data); }

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, count, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    void Push(Unknown_Item* item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Item*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

inline bool Unknown_IsStop(Unknown_File* file)
{
    return file->TESFile_GetTESChunk() == kUnknown_Stop;
}

// A template: its items.  src: RTTI (BGSMod::Template)
class Unknown {
public:
    void BGSMod_Template_Items_Load(Unknown_File* file);

    uint64_t unk00;
    Unknown_Items items;
};

// Reads the items of the template from the file, up to the STOP chunk.
void Unknown::BGSMod_Template_Items_Load(Unknown_File* file)
{
    bool done = false;
    do {
        uint32_t type = file->TESFile_GetTESChunk();
        if (!type) {
            return;
        }
        switch (type) {
        case kUnknown_ObjectCount: {
            uint32_t count;
            file->TESFile_GetChunkData_uint(&count, 4);
            file->TESFile_NextChunk();
            if (!count) {
                return;
            }
            Unknown_Items* list = &items;
            list->Reserve(count);
            for (uint32_t i = 0; i < count; ++i) {
                Unknown_Item* item = new (Unknown_Allocate(MemoryManager_Instance_cbuffer, sizeof(Unknown_Item))) Unknown_Item;
                if (item) {
                    item->pParentTemplate = this;
                    item->BGSMod_Template_Item_Load(file);
                    list->Push(item);
                }
            }
            done = Unknown_IsStop(file);
            break;
        }
        case kUnknown_Stop:
            return;
        }
    } while (!done && file->TESFile_NextChunk());
}

// @f4 0x140051700  shared/formcomponents/BGSMod_Template.cpp:558
namespace ns_BGSMod_Template_Items_CreateInstanceDataForReference {
// src: PC_PDB_2019 0x140051700
// Shared/FormComponents/BGSMod_Template.cpp

// The memory context instance-data creation runs in.
const uint32_t kContextInstanceData = 0x57;

class TESBoundObject;


struct OBJ_REFR
{
    uint64_t unk00;          // 0x00
    uint64_t unk08;          // 0x08
    uint64_t unk10;          // 0x10
    uint64_t unk18;          // 0x18
    TESBoundObject* pObject; // 0x20
    uint64_t unk28;          // 0x28
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual bool AddChange(int aiChange);

    uint64_t SourceFiles_pArray;             // 0x08
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t unk40;             // 0x40
    uint64_t unk48;             // 0x48
    uint64_t unk50;             // 0x50
    uint64_t unk58;             // 0x58
    uint64_t unk60;             // 0x60
    uint64_t pSinksA_pBuffer;             // 0x68
    uint64_t unk70;             // 0x70
    uint64_t unk78;             // 0x78
    uint64_t pPendingRegistersA_pBuffer;             // 0x80
    uint64_t unk88;             // 0x88
    uint64_t unk90;             // 0x90
    uint64_t pPendingUnregistersA_pBuffer;             // 0x98
    uint64_t unkA0;             // 0xA0
    uint64_t unkA8;             // 0xA8
    uint64_t unkB0;             // 0xB0
    uint64_t pParentCell;             // 0xB8
    OBJ_REFR data;              // 0xC0
    uint64_t pLoadedData;             // 0xF0
    uint64_t pInventoryList;             // 0xF8
    ExtraDataList* spExtraList; // 0x100
};

namespace BGSMod
{
    class Template
    {
    public:
        class Items
        {
        public:
            static bool CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
            static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtraList, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault);
        };
    };
}

// Runs the enclosed code in a memory context and restores the thread's previous
// context on the way out.
class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

bool BGSMod::Template::Items::CreateInstanceDataForReference(TESObjectREFR* apRef, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault)
{
    bool bCreated = false;
    {
        BSMemoryContext context(kContextInstanceData);

        if (apRef)
        {
            TESBoundObject* pObject = apRef->data.pObject;
            if (pObject)
            {
                bCreated = CreateInstanceDataForObjectAndExtra(*pObject, *apRef->spExtraList, apInstanceFilter, abUseDefault);
                if (bCreated)
                    apRef->AddChange((int)0x80000000);
            }
        }
    }
    return bCreated;
}
}   // namespace ns_BGSMod_Template_Items_CreateInstanceDataForReference

// @f4 0x1400517b0  shared/formcomponents/BGSMod_Template.cpp:762
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMod_Template_Items_CreateInstanceDataForObjectAndExtra {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
struct INSTANCE_FILTER;

namespace BGSMod
{
namespace Template
{
class Item;
class Items;
}
}

// src: PDB 1.10.155 (the pair of members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};




// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator used here)
enum MEM_CONTEXT
{
    MC_GAME_MISC = 0x57
};

// src: PDB 1.10.155 (the member and the four methods)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext()
    {
        Leave();
    }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = static_cast<uint32_t>(memContext);
    }
    void Leave()
    {
        etMemContextS = static_cast<uint32_t>(iOldMemContext);
    }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the scrap array over the kit's allocator and base: the counting constructor, Add, element access and the destructor)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase::InitialReserve(functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    unsigned int QSize() const { return this->size; }
    bool QEmpty() const { return this->size == 0; }
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return this->data[index]; }

    unsigned int Add(const T& item)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (index != UINT32_MAX)
        {
            T* slot = static_cast<T*>(this->data) + index;
            if (slot)
                *slot = item;
        }
        return index;
    }
};

// src: PDB 1.10.155 (the members and the size, 0x28)
struct INSTANCE_FILTER
{
    INSTANCE_FILTER()
        : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false), KeywordChanceA()
    {
    }

    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};


// src: PDB 1.10.155 (the extra list at 0x8, the lock and CreateInstanceData)
class ExtraDataList
{
public:
    TBO_InstanceData* CreateInstanceData(TESBoundObject* object, bool useDefault);

    uint8_t unknown000[0x8];
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};


// src: PDB 1.10.155 (the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (the base, the constructor, the values pointer and the item index)
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    BGSObjectInstanceExtra(const BGSMod::Template::Item* item, TESForm* form, const INSTANCE_FILTER* filter);

    const void* pValues;
    unsigned short usItemIndex;
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int count);
}

BGSMod::Template::Items* TESForm_GetFormComponent_2(TESForm* form, unsigned int componentType); // TESForm::GetFormComponent

namespace BGSMod
{
namespace Template
{
// src: PDB 1.10.155 (the filter and level methods, the parent, level, tier and default members, the size, 0x38)
class Item
{
public:
    bool PassesFilter(const INSTANCE_FILTER& filter) const;
    bool CheckLevel(unsigned char level) const;
    bool QDefault() const { return bDefault; }

    uint8_t unknown000[0x30];
    unsigned short usParent;
    unsigned char cLevelMin;
    unsigned char cLevelMax;
    unsigned char cKeywords;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// src: PDB 1.10.155 (the item array at 0x8, the count and indexing, CreateInstanceDataForObjectAndExtra)
class Items
{
public:
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject& object, ExtraDataList& extra, const INSTANCE_FILTER* filter, bool useDefault);

    unsigned int QCount() const { return ItemA.size; }
    Item* operator[](unsigned int index) const { return static_cast<Item**>(ItemA.data)[index]; }

    uint8_t unknown000[0x8];
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
}
}

// src: PC_PDB_2019 0x1400517b0
bool BGSMod::Template::Items::CreateInstanceDataForObjectAndExtra(TESBoundObject& arObject, ExtraDataList& arExtra, const INSTANCE_FILTER* apInstanceFilter, bool abUseDefault)
{
    AutoMemContext autoMemContext(MC_GAME_MISC, true, __FILE__, __LINE__); // Q14: the memory-context guard, kept for the bytes (the PDB lists no such local); 1049 B with it (exact), 1021 B without it
    bool result = false;

    bool hasExtra = false;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(arExtra.ExtraRWLock);
        hasExtra = arExtra.ExtraData.HasExtra(0x35);
    }

    if (!hasExtra)
    {
        Items* pItems = TESForm_GetFormComponent_2(&arObject, 0x544a424f);
        if (pItems)
        {
            const unsigned int& uiCount = pItems->QCount(); // the item count, held by reference
            if (uiCount)
            {
                BSScrapArray<unsigned int> validItemsA(uiCount);
                BSScrapArray<unsigned int> defaultItemsA(uiCount);

                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    Item* pItem = (*pItems)[i];
                    if (pItem)
                    {
                        if (pItem->QDefault())
                        {
                            defaultItemsA.Add(i);
                        }
                        else if (!abUseDefault)
                        {
                            bool bPassesFilter = false;
                            if (apInstanceFilter)
                            {
                                bPassesFilter = pItem->PassesFilter(*apInstanceFilter);
                            }
                            else
                            {
                                INSTANCE_FILTER tempfilter;
                                bPassesFilter = pItem->PassesFilter(tempfilter);
                            }

                            if (bPassesFilter)
                            {
                                if (apInstanceFilter)
                                    bPassesFilter = pItem->CheckLevel(static_cast<unsigned char>(apInstanceFilter->uiLevelOverride));
                                if (bPassesFilter)
                                    validItemsA.Add(i);
                            }
                        }
                    }
                }

                unsigned int uiSelectedItem;
                if (abUseDefault)
                {
                    if (defaultItemsA.QEmpty())
                        uiSelectedItem = 0;
                    else
                        uiSelectedItem = defaultItemsA[BSRandom::UnsignedInt(defaultItemsA.QSize())];
                }
                else
                {
                    if (validItemsA.QEmpty())
                    {
                        if (defaultItemsA.QEmpty())
                            uiSelectedItem = 0;
                        else
                            uiSelectedItem = defaultItemsA[BSRandom::UnsignedInt(defaultItemsA.QSize())];
                    }
                    else
                        uiSelectedItem = validItemsA[BSRandom::UnsignedInt(validItemsA.QSize())];
                }

                Item* pSelectedItem = (*pItems)[uiSelectedItem];
                void* pMemory = MemoryManager::Instance().Allocate(sizeof(BGSObjectInstanceExtra), 0, false);
                if (pMemory)
                {
                    BGSObjectInstanceExtra* pExtra = new (pMemory) BGSObjectInstanceExtra(pSelectedItem, &arObject, apInstanceFilter);
                    if (pExtra)
                    {
                        result = true;
                        {
                            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> writeLock(arExtra.ExtraRWLock);
                            arExtra.ExtraData.AddExtra(pExtra);
                        }
                        arExtra.CreateInstanceData(&arObject, true);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace ns_BGSMod_Template_Items_CreateInstanceDataForObjectAndExtra
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140052af0  shared/formcomponents/TESFullName.h:66
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: RTTI (class key)
class TESFullName {
public:
    void SetFullName(char* value);

    uint8_t pad00[0x8];
    BGSLocalizedString bGSLocalizedString;
};

// Forwards to the bGSLocalizedString in memory context 98.  src: modding community (Buffout 4 PDB)
void TESFullName::SetFullName(char* value)
{
    MemoryContextScope context(98);
    bGSLocalizedString.SetString(value);
}
