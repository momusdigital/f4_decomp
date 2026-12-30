// Functions of shared/tesforms/gameplay/BGSImpactDataSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FormFactoryBase.h"
#include "BSFixedString.h"
#include "shared/QueuedFile.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "shared/BGSPreloadable.h"
#include "types/BGSMaterialType.h"
#include "types/BGSImpactData.h"
#include "types/TBO_InstanceData.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x1404ac860  shared/tesforms/gameplay/BGSImpactDataSet.cpp:57
namespace ns_BGSImpactDataSet_CreateDefaultImpactDataSet {
// src: PC_PDB_2019 0x1404ac860

struct TlsScopeGuard {
    uint32_t saved;
    TlsScopeGuard(uint32_t val) : saved(etMemContextS) { etMemContextS = val; }
    ~TlsScopeGuard() { etMemContextS = saved; }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitState);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int aFormID);

    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void SetFormEditorID(const char* apEditorID); // +0x1D8 (slot 59)
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void SetFormID(unsigned int aFormID, bool abUpdateFile); // +0x208 (slot 65)
};

class BGSImpactDataSet : public TESForm {
public:
    BGSImpactDataSet();
    static void CreateDefaultImpactDataSet();

    uint8_t unk08[0x58 - 0x08];
};

extern BGSImpactDataSet* BGSImpactDataSet_pDefaultImpactDataSet;

class TESDataHandler {
public:
    bool AddFormToDataHandler(TESForm* apForm);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 0x1404ac860
void BGSImpactDataSet::CreateDefaultImpactDataSet()
{
    TlsScopeGuard guard(0x62);
    BGSImpactDataSet_pDefaultImpactDataSet = dynamic_cast<BGSImpactDataSet*>(TESForm::GetFormByNumericID(0x276));
    if (!BGSImpactDataSet_pDefaultImpactDataSet) {
        void* pMem = MemoryManager::GetSingleton()->Allocate(sizeof(BGSImpactDataSet), 0, false);
        BGSImpactDataSet_pDefaultImpactDataSet = pMem ? new (pMem) BGSImpactDataSet() : 0;
        BGSImpactDataSet_pDefaultImpactDataSet->SetFormID(0x276, true);
        BGSImpactDataSet_pDefaultImpactDataSet->SetFormEditorID("DefaultImpactDataSet");
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->AddFormToDataHandler(BGSImpactDataSet_pDefaultImpactDataSet);
    }
}
}   // namespace ns_BGSImpactDataSet_CreateDefaultImpactDataSet

// @f4 0x1404ac980  shared/tesforms/gameplay/BGSImpactDataSet.cpp:75
// src: PC_PDB_2019 0x1404ac980
// BGSImpactDataSet::ClearData -- virtual function slot 8.
// Original source file: Shared/TESForms/Gameplay/BGSImpactDataSet.cpp


extern __declspec(thread) uint32_t etMemContextS;

struct AllocationTagScope
{
    explicit AllocationTagScope(uint32_t tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS = previous;
    }

    uint32_t previous;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class T, class Storage>
struct BSTScatterTableEntry
{
    Key key;       // 0x00
    T value;       // 0x08
    void* state;   // 0x10
};

template <class Key, class T, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    static void NoOpFunctor(const typename Traits::key_type& key, const typename Traits::mapped_type& value);
};

typedef BSTScatterTableEntry<const BGSMaterialType*, BGSImpactData*, BSTScatterTableDefaultKVStorage> ImpactDataEntry;
typedef BSTScatterTableHeapAllocator<ImpactDataEntry> ImpactDataAllocator;
typedef BSTScatterTableDefaultHashPolicy<const BGSMaterialType*> ImpactDataHashPolicy;
typedef BSTScatterTableTraits<const BGSMaterialType*, BGSImpactData*, BSTScatterTableDefaultKVStorage,
                              ImpactDataHashPolicy, ImpactDataAllocator, 8>
    ImpactDataTraits;
typedef BSTScatterTableKernel<ImpactDataTraits> ImpactDataKernel;

struct BSTScatterTable
{
    uint32_t field30;         // 0x00
    uint32_t capacity;        // 0x04
    uint32_t freeCount;       // 0x08
    uint32_t size;            // 0x0C
    uint32_t field40;         // 0x10
    uint32_t field44;         // 0x14
    uint32_t field48;         // 0x18
    uint32_t field4c;         // 0x1C
    ImpactDataEntry* entries; // 0x20
};

class BGSImpactDataSet
{
public:
    virtual void ClearData();

private:
    uint8_t unknownBase[0x28];
    BSTScatterTable impactData;
};

void BGSImpactDataSet::ClearData()
{
    AllocationTagScope tag(0x62);

    ImpactDataEntry* entry = impactData.entries;
    if (entry)
    {
        uint32_t remaining = impactData.capacity;
        while (remaining != 0)
        {
            --remaining;
            if (entry->state)
            {
                ImpactDataKernel::NoOpFunctor(entry->key, entry->value);
                entry->state = 0;
            }
            ++entry;
        }
    }
    else
    {
        impactData.capacity = 0;
    }

    impactData.freeCount = impactData.capacity;
    impactData.size = impactData.capacity;
}

// @f4 0x1404acf70  shared/tesforms/gameplay/BGSImpactDataSet.cpp:295
namespace ns_BGSImpactDataSet_QueueModelsImpl {
extern __declspec(thread) uint32_t etMemContextS;
extern __declspec(thread) uint32_t ModelLoader_uiTextureLoadLevel;

class ScrapHeapContextScope
{
public:
    ScrapHeapContextScope(uint32_t context) : uiPrevious(etMemContextS) { etMemContextS = context; }
    ~ScrapHeapContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


enum IO_TASK_PRIORITY
{
};

class TESModel
{
public:
    virtual ~TESModel();

    void QueueChildData(QueuedFile* apQueuedFile, uint32_t auiFlags) const;

    BSFixedString strModel;  // 08
    char pad10[0x30 - 0x10];
};

class BGSTextureSet
{
public:
    void QueueTextureSet(IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile, bool abNow) const;
};


class BGSImpactData : public TESForm, public TESModel
{
public:
    char pad50[0x68 - 0x50];
    BGSTextureSet* pDecalTextureSet;  // 68
};



template <class Key, class Value, class Entry, class Allocator, uint32_t NODE_SIZE, uint32_t FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        Entry entries[6];     // 00
        Node* children[7];    // 30
        uint32_t uiCount;     // 68
    };

    BSTBTreePolicy() : uiSize(0), uiMaxEntries(6), pRoot(0), pFreeNode(0)
    {
        Node* node = static_cast<Node*>(this->Allocate(NODE_SIZE));
        node->uiCount = 0;
        node->children[0] = 0;
        pRoot = node;
    }
    ~BSTBTreePolicy();

    bool SetAtIfNotPresentImpl(const Key& akKey, const Value& akValue);

    uint32_t uiSize;        // 08
    uint32_t uiMaxEntries;  // 0C
    Node* pRoot;            // 10
    Node* pFreeNode;        // 18
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T value;
    };

    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Tree;
};

template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;      // 00
        Value value;  // 08
        Entry* next;  // 10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd)
        {
            while (pEntry < pEnd && !pEntry->next) {
                ++pEntry;
            }
        }

        iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->next);
            return *this;
        }

        bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin()
    {
        iterator it;
        if (pEntries) {
            it.pEntry = pEntries;
            it.pEnd = pEntries + uiCapacity;
            while (it.pEntry < it.pEnd ? !it.pEntry->next : false) {
                ++it.pEntry;
            }
        }
        return it;
    }

    iterator end()
    {
        iterator it;
        if (pEntries) {
            it.pEntry = pEntries + uiCapacity;
            it.pEnd = it.pEntry;
        }
        return it;
    }

    uint64_t pad00;      // 00
    uint32_t pad08;      // 08
    uint32_t uiCapacity; // 0C
    uint32_t uiFree;     // 10
    uint32_t uiGood;     // 14
    Entry* pSentinel;    // 18
    uint64_t pad20;      // 20
    Entry* pEntries;     // 28
};

namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType()
                : uiLODFadeMult(1), uiLoadLevel(0), bBlockLoad(true), bPostProcess(false), bLowPriority(true), bLoadTextures(true),
                  bFacegen(true), bOutsideMainThread(true)
            {
            }

            uint32_t uiLODFadeMult;      // 00
            uint32_t uiLoadLevel;        // 04
            bool bBlockLoad : 1;         // 08
            bool bPostProcess : 1;
            bool bLowPriority : 1;
            bool bLoadTextures : 1;
            bool bFacegen : 1;
            bool bOutsideMainThread : 1;
        };
    };
}

namespace TESModelDB
{
    class TESQueuedHandles
    {
    public:
        void AddRequest(TESModel* apModel, const BSModelDB::DBTraits::ArgsType& arArgs);
    };
}

namespace AnimationSystemUtils
{
    class TESModelAndAnimationHandles : public TESModelDB::TESQueuedHandles
    {
    };
}

struct BSTSmartPointerGamebryoRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class BSAutoQueuedResourceCollection
{
public:
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();
};

class BGSImpactDataSet
{
public:
    virtual ~BGSImpactDataSet();

private:
    virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arCollection,
                                 IO_TASK_PRIORITY aePriority, QueuedFile* apQueuedFile, const TBO_InstanceData* apInstanceData);

    BSTHashMap<BGSMaterialType*, BGSImpactData*> impactMap;  // 08
};

// src: PC_PDB_2019 0x1404acf70
void BGSImpactDataSet::QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles>& arQueued,
                                       IO_TASK_PRIORITY aePriority, QueuedFile* apParent, const TBO_InstanceData*)
{
    ScrapHeapContextScope scope(0x5C);
    BSTScrapSet<BGSImpactData*>::Tree addeddata;
    BSTScrapSet<BGSTextureSet*>::Tree addedtexsets;
    uint32_t loadFlags = ModelLoader_uiTextureLoadLevel;
    BSTHashMap<BGSMaterialType*, BGSImpactData*>::iterator iter = impactMap.begin();
    BSTHashMap<BGSMaterialType*, BGSImpactData*>::iterator end = impactMap.end();
    while (iter != end) {
        BGSImpactData* pdata = 0;
        if (iter.pEntry) {
            pdata = iter.pEntry->value;
        }
        ++iter;
        if (pdata) {
            if (pdata->strModel.QLength() != 0 && addeddata.SetAtIfNotPresentImpl(pdata, pdata)) {
                pdata->QueueChildData(apParent, loadFlags);
                arQueued->AddRequest(pdata, BSModelDB::DBTraits::ArgsType());
            }
            BGSTextureSet* ptexset = pdata->pDecalTextureSet;
            if (ptexset && addedtexsets.SetAtIfNotPresentImpl(ptexset, ptexset)) {
                ptexset->QueueTextureSet(aePriority, apParent, false);
            }
        }
    }
}
}   // namespace ns_BGSImpactDataSet_QueueModelsImpl

// @f4 0x1404ae6d0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 104 (0x68); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSImpactDataSet;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSImpactDataSet, 104, 45, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_ctor

// @f4 0x1404aeb00
namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_dtor {
// The destructor of ConcreteFormFactory<BGSImpactDataSet, 104>: clears the factory slot of form type 104 (0x68), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSImpactDataSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSImpactDataSet, 104>::ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactDataSet_104_45_6_dtor

// @f4 0x1404af410  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*);
extern void TESForm_InitializeData(TESForm*);
class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

extern const char BSTScatterTableKernel_deadbeef_BGSImpactData;
class BGSMaterialType;
class BGSImpactData;
template<class Key, class Value> class BSTHashMap {
    struct Entry;
    void* hashPolicy;
    unsigned allocatorState;
    unsigned capacity, freeCount, freeOffset;
    const void* sentinel;
    void* allocator;
    Entry* entries;
public:
    BSTHashMap() : capacity(0), freeCount(0), freeOffset(0),
                   sentinel(&BSTScatterTableKernel_deadbeef_BGSImpactData), entries(nullptr) {}
};
class BGSImpactDataSet : public TESForm, public BGSPreloadable {
    BSTHashMap<const BGSMaterialType*, BGSImpactData*> ImpactMap;
public:
    virtual ~BGSImpactDataSet();
    virtual void QueueModels();
    BGSImpactDataSet() {
        cFormType = 104;
        TESForm_InitializeData(this);
    }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x1404af410
TESForm* ConcreteFormFactory<BGSImpactDataSet, 104>::Create() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSImpactDataSet), 0, false);
    return new (storage) BGSImpactDataSet;
}
}   // namespace ns_ConcreteFormFactory_BGSImpactDataSet_104_Create

// @f4 0x142b6bad0
namespace ns_atexit_sImpactDataSetFactory {
// Destroys the global ConcreteFormFactory<BGSImpactDataSet, 104>: clears the factory slot of form type 104 (0x68), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSImpactDataSet;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSImpactDataSet (form type 104).
extern ConcreteFormFactory<BGSImpactDataSet, 104> sImpactDataSetFactory;

// Destroys the global factory at shutdown.
void atexit_sImpactDataSetFactory()
{
    sImpactDataSetFactory.ConcreteFormFactory<BGSImpactDataSet, 104>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sImpactDataSetFactory
