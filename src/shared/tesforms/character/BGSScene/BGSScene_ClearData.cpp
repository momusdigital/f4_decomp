#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"

extern char MemoryManager_Instance_cbuffer[];       // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;     // MemoryManager uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned* pFence);
};

inline void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }

    void Remove(unsigned int auiIndex, unsigned int auiCount)
    {
        if (auiCount == size)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pCurrent = GetData();
        if (pCurrent)
        {
            if (size)
            {
                size_t uiRemaining = size;
                do
                {
                    pCurrent->~T();
                    ++pCurrent;
                } while (--uiRemaining);
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

struct BSTDefaultScatterTable;

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Same model as the furniture map of TESFurniture::ClearContainer; the table fields named uiUnknown are guesses.
template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};


template <class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
};

struct TESConditionItem;
class TESCondition
{
public:
    void ClearAllConditionItems();
    TESConditionItem* pHead; // name is a guess
};

class BGSScenePhase
{
public:
    ~BGSScenePhase();
    void ClearData();

    TESCondition StartConditions;
    TESCondition CompletionConditions;
    unsigned short iPhaseFlags;
    bool bActive;
    bool bScriptEndRun;
    bool bRunEnd;
};

class BGSScene;

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void UnknownVirtual18(); // placeholder: not used here
    virtual void UnknownVirtual20(); // resets the action's flags (and the timer's quest stage)
};

class TESQuest;

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual void ClearData();
    void SetQuestStages(unsigned short ausBeginStage, unsigned short ausEndStage);

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
};


template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BGSHotloadCompletedEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class TESObjectList;

// src: PC_PDB_2019 (class TESDataHandler; members up to the form arrays, at their real offsets)
class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;      // TESDataHandler::pinstanceS
extern const unsigned short TESQuestStage_usInvalidStageIndexC; // the "no quest stage" value (name is a guess)

class BGSKeywordForm // name is a guess: the value type of the scene map
{
public:
    virtual ~BGSKeywordForm();
};

// A map from scene to an owned object, in BGSScene.cpp (its real symbol name is unknown).
extern BSTHashMap<BGSScene*, BGSKeywordForm*, BSTDefaultScatterTable> BGSScene_AllKeywordDataMap;


// src: PC_PDB_2019 0x14058c080
void BGSScene::ClearData()
{
    bool bClearItems = ((iFormFlags >> 14) & 1) == 0;

    for (BSTArray<BGSScenePhase*>::iterator it = PhasesA.begin(), itEnd = PhasesA.end(); it != itEnd; ++it)
    {
        BGSScenePhase* pPhase = *it;
        if (pTemplateScene && (!pPhase || static_cast<bool>((pPhase->iPhaseFlags >> 2) & 1)))
            continue;
        if (bClearItems && pPhase)
            pPhase->ClearData();

        // Scenes built from this one share its phases: take this phase out of them.
        BSTArray<TESForm*>& scenes = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA[126]; // 126: the scene form type
        for (BSTArray<TESForm*>::iterator itScene = scenes.begin(), itSceneEnd = scenes.end(); itScene != itSceneEnd;
             ++itScene)
        {
            BGSScene* pScene = static_cast<BGSScene*>(*itScene);
            if (pScene && pScene->pTemplateScene == this)
            {
                BSTArray<BGSScenePhase*>& phases = pScene->PhasesA;
                unsigned int uiIndex = (unsigned int)-1;
                const unsigned int uiCount = phases.size;
                for (unsigned int i = 0; i < uiCount && uiIndex == (unsigned int)-1; ++i)
                {
                    if (phases[i] == pPhase)
                        uiIndex = i;
                }
                if (uiIndex != (unsigned int)-1)
                    phases.Remove(uiIndex, 1);
            }
        }
        delete pPhase;
    }
    PhasesA.Clear(true);

    for (unsigned int i = 0; i < ActionsA.size; ++i)
    {
        if (bClearItems && ActionsA[i])
            ActionsA[i]->UnknownVirtual20();
        delete ActionsA[i];
    }
    ActionsA.Clear(true);
    ActorsA.Clear(true);
    ActorFlagsA.Clear(true);
    ActorProgressionFlagsA.Clear(true);
    RepeatConditions.ClearAllConditionItems();
    if (bClearItems)
        SetQuestStages(TESQuestStage_usInvalidStageIndexC, TESQuestStage_usInvalidStageIndexC);

    BGSKeywordForm* pValue = 0;
    if (BGSScene_AllKeywordDataMap.GetAtImpl(this, pValue))
    {
        delete pValue;
        BGSScene_AllKeywordDataMap.RemoveImpl(this);
    }
    pTemplateScene = 0;
}
