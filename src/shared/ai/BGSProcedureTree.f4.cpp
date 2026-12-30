// Functions of shared/ai/BGSProcedureTree in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140705ef0  shared/ai/BGSProcedureTree.cpp:363
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem() {}
};

class TESCondition {
public:
    ~TESCondition();
    struct TESConditionItem* head;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem {
public:
    virtual ~BGSProcedureTreeConditionalItem() {}
    TESCondition Condition;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Q14: Keep the null-initialized first pointer and the empty-end early return.
    T* begin() {
        T* first = 0;
        if (size) first = static_cast<T*>(this->data);
        return first;
    }
    T* end() {
        if (!size) return 0;
        return static_cast<T*>(this->data) + size;
    }

    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem {
public:
    virtual ~BGSProcedureTreeBranch();
    BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator> ChildrenA;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x140705ef0
BGSProcedureTreeBranch::~BGSProcedureTreeBranch() {
    for (IProcedureTreeItem*& child : ChildrenA) {
        delete child;
        child = 0;
    }
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140706730  shared/ai/BGSProcedureTree.cpp:669
namespace ns_BGSProcedureTreeOneChildExecState_LoadGame {
class CustomActorPackageData;
class BGSLoadGameBuffer;
class IProcedureTreeExecState;

void BSFixedString_ctor(void* apString) throw();

void BSFixedString_dtor(void* apString) throw();

void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* apBuffer, void* apString) throw();

void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    BSFixedString key;
    IBSTCreator* value;
    FactoryEntry* next;
};

class BSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry* m_pSentinel;
    char m_Entries[0x1800];
    FactoryEntry* m_pTable;
};

BSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

struct BGSProcedureTreeOneChildExecState
{
    unsigned int iIndex;
    uint8_t pad4[0x4];
    IProcedureTreeExecState* pChildState;

    void BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

void BGSProcedureTreeOneChildExecState::BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    BSFixedString string;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(string);
    if (pEntry)
    {
        IBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    pChildState = pState;
    if (pState)
        pState->LoadGame(apLoadGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_LoadGame

// @f4 0x140707660  shared/ai/BGSProcedureTree.cpp:1306
namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame {
class CustomActorPackageData;
// addr: 0x140707660
// src: public symbol name, PC_PDB_2019 0x140707660
// BGSProcedureTreeSimultaneousExecState::ChildInfo::LoadGame

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

struct ChildInfo
{
    unsigned int iIndex;                            // +0x00
    IProcedureTreeExecState* pExecState;  // +0x08

    void BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);
};

// Restores the child index, then recreates the child state from its saved factory name and loads it.
void ChildInfo::BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iIndex, 4, 4);
    LocalBSFixedString string;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(string);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    pExecState = pState;
    if (pState)
        pState->LoadGame(apLoadGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame
