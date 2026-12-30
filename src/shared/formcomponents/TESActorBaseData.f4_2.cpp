// Functions of shared/formcomponents/TESActorBaseData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "shared/FACTION_RANK.h"
#include "types/ACTOR_BASE_DATA.h"
#include "types/BGSKeyword.h"
#include "types/ScrapHeap.h"

// @f4 0x140148170  shared/formcomponents/TESActorBaseData.cpp:130
namespace ns_TESActorBaseData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESLevItem;
class BGSVoiceType;
class TESGlobal;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};


class TESActorBaseData : public BaseFormComponent
{
public:
    virtual ~TESActorBaseData();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();

    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK> FactionsA;
};

// src: PC_PDB_2019 0x140148170
TESActorBaseData::~TESActorBaseData()
{
    TESActorBaseData::ClearDataComponent();
}
}   // namespace ns_TESActorBaseData_dtor

// @f4 0x14014b8a0
namespace ns_CALCED_OBJECT_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14014b8a0
// Shared/FormComponents/TESActorBaseData.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class TESBoundObject;
class TESGlobal;

struct ContainerItemExtra
{
    ~ContainerItemExtra();

    // Reasoned from its constructor, Compare and Copy (0x14007e920, 0x14007ea90, 0x14007eac0); names after the Skyrim struct.
    TESForm* pOwner;
    union
    {
        TESGlobal* pGlobal;
        int iRank;
    } Conditional;
    float fHealthPercent;
};

struct INSTANCE_FILTER
{
    unsigned int uiLevelOverride;
    unsigned char cTierStartLevel;
    unsigned char cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<BSTTuple<BGSKeyword*, unsigned int> > KeywordChanceA;
};

struct CALCED_OBJECT
{
    TESBoundObject* pObject;
    const char* pOverrideName;
    int iCount;
    ContainerItemExtra ItemExtra;
    INSTANCE_FILTER InstanceFilter;
};

// CALCED_OBJECT::`scalar deleting destructor'
void* CALCED_OBJECT_scalar_deleting_dtor(CALCED_OBJECT* p, unsigned int uiFlags)
{
    p->CALCED_OBJECT::~CALCED_OBJECT();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_CALCED_OBJECT_scalar_deleting_dtor
