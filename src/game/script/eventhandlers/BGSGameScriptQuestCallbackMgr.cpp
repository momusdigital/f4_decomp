// Functions of game/script/eventhandlers/BGSGameScriptQuestCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/RefCountedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTArray_inst.h"
#include "enums/BSContainer.h"

// @f4 0x1413496c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptQuestCallbackMgr_lambda_41aabd0f_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1413496f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptQuestCallbackMgr_lambda_41aabd0f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x141349820  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:630
namespace ns_GameScript_QuestCallbackMgr_dtor {
uint64_t TESObjectREFR_Events_UnregisterForQuestStageItemDone();
uint64_t TESObjectREFR_Events_UnregisterForQuestStartStop(uint64_t);
uint64_t TESObjectREFR_Events_UnregisterForEventProcessed(uint64_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(uint64_t, uint64_t, uint8_t);

extern unsigned char GameScript_QuestCallbackMgr_vftable_TESQuestStageItemDoneEvent[];
extern unsigned char GameScript_QuestCallbackMgr_vftable_TESQuestStartStopEvent[];
extern unsigned char GameScript_QuestCallbackMgr_vftable_BGSEventProcessedEvent[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts[];
extern unsigned char BSTEventSink_BGSEventProcessedEvent_vftable[];
extern unsigned char BSTEventSink_TESQuestStartStopEvent_vftable[];
extern unsigned char BSTEventSink_TESQuestStageItemDoneEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

uint64_t GameScript_QuestCallbackMgr_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_TESQuestStageItemDoneEvent);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_TESQuestStartStopEvent);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_BGSEventProcessedEvent);
    TESObjectREFR_Events_UnregisterForQuestStageItemDone();
    TESObjectREFR_Events_UnregisterForQuestStartStop(self + 0x8);
    TESObjectREFR_Events_UnregisterForEventProcessed(self + 0x10);
    BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(self + 0xa0, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts), 1);
    BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(self + 0x68, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts), 1);
    BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(self + 0x30, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts), 1);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSEventProcessedEvent_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStartStopEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStageItemDoneEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStageItemDoneEvent_vftable);
}
}   // namespace ns_GameScript_QuestCallbackMgr_dtor

// @f4 0x14134b750  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:74
namespace ns_GameScript_ScriptWithStage_Load {
// src: PC_PDB_2019 0x14134b750

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM; // GameVM::pinstanceS

namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> BSStorageDefs::ErrorCode Load(T& arValue) const
    {
        T kTmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), (char*)&kTmp);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kTmp;
        return eResult;
    }
    BSStorageDefs::ErrorCode Load(bool& arValue) const
    {
        unsigned char cValue = 0;
        unsigned char cTmp;
        BSStorageDefs::ErrorCode eResult = Read(1, (char*)&cTmp);
        if (eResult == BSStorageDefs::kSuccess)
            cValue = cTmp;
        arValue = cValue != 0;
        return eResult;
    }
};

namespace GameScript {
namespace {

class ScriptWithStage
{
public:
    bool Load(const BSStorage& akStorage);
    bool bFlag;                                       // +0x00
    unsigned int uiA;                                 // +0x04
    unsigned int uiB;                                 // +0x08
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;  // +0x10
};

bool ScriptWithStage::Load(const BSStorage& akStorage)
{
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
    if (akStorage.Load(bFlag) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiA) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiB) != BSStorageDefs::kSuccess)
        return false;
    return true;
}

}
}
}   // namespace ns_GameScript_ScriptWithStage_Load

// @f4 0x14134bc40  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:204
namespace ns_GameScript_WaitingOnQuestStageItemScripts_Save {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pPos;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pPos) = arValue;
                pBuffer->pPos += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// A hash map from a key to a value: entries are 16 bytes, a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap<unsigned int,bool>, 48 bytes; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x04
        Entry* pNext;     // 0x08
    };

    class const_iterator
    {
    public:
        const_iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        const Entry* operator->() const { return pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }

    const_iterator begin() const
    {
        const_iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const_iterator it = begin();
        const const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->key, it->value);
        return eResult;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    const Entry* pSentinel;     // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript>& arArray);

    namespace
    {
        // Writes each finished item and whether it is done; remembers whether every write worked.
        struct SaveItemsDoneFunctor
        {
            SaveItemsDoneFunctor(BSStorage& arStorage) : bSuccess(true), pStorage(&arStorage) {}

            BSContainer::ForEachResult operator()(unsigned int auiItem, bool abDone);

            bool bSuccess;          // 0x00
            BSStorage* pStorage;    // 0x08
        };

        // src: PC_PDB_2019 (WaitingOnQuestStageItemScripts; layout from its use)
        class WaitingOnQuestStageItemScripts
        {
        public:
            bool Save(BSStorage& arkStorage) const;

            char cData00[8];
            BSTArray<SuspendedScript> SuspendedScripts;   // 0x08
            BSTHashMap<unsigned int, bool> ItemsDone;     // 0x20
            unsigned int uiStage;                         // 0x50 (name assumed)
        };

        // Saves the waiting scripts, which items are done, and the stage.
        // src: PC_PDB_2019 0x14134bc40
        bool WaitingOnQuestStageItemScripts::Save(BSStorage& arkStorage) const
        {
            if (SaveSuspendedScriptArray(arkStorage, SuspendedScripts))
            {
                const unsigned int uiCount = ItemsDone.size();
                if (arkStorage.WriteValue(uiCount) == BSStorageDefs::kSuccess)
                {
                    SaveItemsDoneFunctor kfunctor(arkStorage);
                    ItemsDone.ForEach(kfunctor);
                    if (!kfunctor.bSuccess || arkStorage.Write(uiStage) != BSStorageDefs::kSuccess)
                        return false;
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_Save

// @f4 0x14134bd90  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:221
namespace ns_GameScript_WaitingOnQuestStageItemScripts_Load {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    // Reads into raw storage first, so a failed read leaves the destination alone.
    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        __declspec(align(8)) uint8_t aucBuffer[sizeof(T)];
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(T), aucBuffer);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = *reinterpret_cast<T*>(aucBuffer);
        return eResult;
    }
    BSStorageDefs::ErrorCode Read(bool& arValue) const
    {
        uint8_t ucValue;
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(ucValue), &ucValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = ucValue != 0;
        return eResult;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}


// The insert and the rehash of BSTScatterTable<unsigned int, bool>.
bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(void* apTable, void* apEntries, unsigned int auiHash, const unsigned int* apKey, const bool* apValue,
                   const NoOpPreviousValueFunctor* apFunctor);
void BSTScatterTableBase_Rehash_uint_bool(void* apTable);

// Which items of which quest stage are done: BSTScatterTable<unsigned int, bool>.
struct ItemsDoneTable
{
    uint8_t unknown000[0x20];
    void* pEntries;

    // Adds or replaces an entry, growing the table until the entry fits.
    void SetAt(unsigned int auiHashKey, const unsigned int& arKey, const bool& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiHashKey, 0);
        const unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(this, pEntries, uiHash, &arKey, &arValue, &kFunctor))
            BSTScatterTableBase_Rehash_uint_bool(this);
    }
};

bool GameScript_LoadSuspendedScriptArray(const BSStorage& akStorage, void* apScripts);

namespace GameScript
{
    namespace
    {
        struct WaitingOnQuestStageItemScripts
        {
            uint8_t unknown000[8];
            uint8_t kScripts[0x20];
            ItemsDoneTable kItemsDone;
            unsigned int uiItemsLeft;

            bool Load(BSStorage const& akStorage);
        };

        // Reads back the waiting scripts, the state of each stage item and the number of items left.
        // src: PC_PDB_2019 0x14134bd90
        bool WaitingOnQuestStageItemScripts::Load(BSStorage const& akStorage)
        {
            unsigned int uiNumItems = 0;
            unsigned int uistageNum;
            bool bSuccess;
            if (GameScript_LoadSuspendedScriptArray(akStorage, kScripts) && akStorage.Read(uiNumItems) == BSStorageDefs::kSuccess)
                bSuccess = true;
            else
                bSuccess = false;

            for (unsigned int uiIndex = 0; uiIndex < uiNumItems && bSuccess; ++uiIndex)
            {
                unsigned int uiKey;
                bool bItemDone;
                bSuccess = akStorage.Read(uistageNum) == BSStorageDefs::kSuccess &&
                           (uiKey = uistageNum, akStorage.Read(bItemDone) == BSStorageDefs::kSuccess);
                if (bSuccess)
                    kItemsDone.SetAt(uistageNum, uiKey, bItemDone);
            }

            if (bSuccess && akStorage.Read(uiItemsLeft) == BSStorageDefs::kSuccess)
                return true;
            return false;
        }
    }
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_Load

// @f4 0x14134bf40  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:152
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// A hash table from a number to a flag, with its entries kept in one block.
class FlagTable {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {
    };

    bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(Entry* apEntries, unsigned int auiHash, const unsigned int& akKey, const bool& akValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_uint_bool();

    static unsigned int GetHash(const unsigned int& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& akKey, const bool& akValue)
    {
        const unsigned int uiHash = GetHash(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(m_pEntries, uiHash, akKey, akValue, kFunctor)) {
            BSTScatterTableBase_Rehash_uint_bool();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Entry* m_pEntries;
};

// The object the callback belongs to.
struct CallbackOwner {
    char unk00[0x28];
    FlagTable m_Flags;
    unsigned int m_uiCount;
};

// What is visited; only the byte used as the key is named.
struct VisitedItem {
    char unk00[0x15];
    unsigned char m_ucIndex;
};

// Stands for the unnamed function object of the game: counts the item and records its index with the flag off.
struct RecordItemFunctor {
    int operator()(const VisitedItem* apItem) const;

    CallbackOwner* m_pOwner;
};

// src: PC_PDB_2019 0x14134bf40
int RecordItemFunctor::operator()(const VisitedItem* apItem) const
{
    ++m_pOwner->m_uiCount;
    m_pOwner->m_Flags.SetAt(apItem->m_ucIndex, false);
    return 1;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call

// @f4 0x14134c1a0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:403
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage& operator*() const { return *p; }
			ScriptWithStage* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134c1a0 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save

// @f4 0x14134c840  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:513
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save {
// The growable byte buffer owned by a stream.  src: the vtable layout in the executable
struct StreamBuffer {
    uint8_t* begin;   // +0x00
    uint8_t* end;     // +0x08
    uint8_t* pos;     // +0x10
};

struct BSStorage;

struct StreamVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t (*write)(BSStorage* self, uint32_t size, void* data);  // +0x28
};

struct BSStorage {
    StreamVtbl* vtbl;     // +0x00
    uint32_t uiRefCount;
    uint32_t unk0C;
    StreamBuffer* upStreamBuffer; // +0x10
    bool UseStreamBuffer;          // +0x18
};

// The per-context record that tracks pending writes.  src: modding community
struct WriteRecord {
    uint32_t field00;   // +0x00
    uint32_t field04;   // +0x04
    uint32_t field08;   // +0x08
    uint32_t field0C;   // +0x0C
    uint32_t field10;   // +0x10
    uint32_t field14;   // +0x14
    uint32_t field18;   // +0x18
    uint32_t field1C;   // +0x1C
    void* entries;      // +0x20
};

struct WaitingOnQuestStageScripts {
    uint64_t unk00;
    uint64_t unk08;
    WriteRecord record; // +0x10
    bool Save(BSStorage* stream);
};

struct NotifyArgs {
    bool flag0;     // +0x00
    bool flag1;     // +0x01
    uint16_t unk02;
    uint32_t unk04;
    BSStorage* stream; // +0x08
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* stream, uint32_t size);
uint32_t BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts(WriteRecord* record, NotifyArgs* args);

bool WaitingOnQuestStageScripts::Save(BSStorage* arkStorage) {
    WriteRecord* rec = &record;
    uint32_t value = rec->field04 - rec->field08;
    uint32_t r;

    if (arkStorage->UseStreamBuffer && arkStorage->upStreamBuffer) {
        r = BSStorage_PrepareStreamBuffer(arkStorage, 4);
        if (r == 0) {
            StreamBuffer* buf = arkStorage->upStreamBuffer;
            *(uint32_t*)buf->pos = value;
            buf->pos += 4;
        }
    } else {
        r = arkStorage->vtbl->write(arkStorage, 4, &value);
    }

    bool ok = (r == 0);
    if (ok) {
        NotifyArgs kfunctor;
        kfunctor.flag0 = true;
        kfunctor.flag1 = false;
        kfunctor.stream = arkStorage;
        BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts(rec, &kfunctor);
        ok = kfunctor.flag0;
    }
    return ok;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save

// @f4 0x14134cc90  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:592
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage& operator*() const { return *p; }
			ScriptWithStage* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134cc90 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save

// @f4 0x14134d000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call

// @f4 0x14134d080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call {
struct Object;

// Receives the forwarded events.
struct EventSource
{
    void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(Object* object, uint32_t value);
};

struct Manager
{
    uint8_t               unk000[0x200];
    EventSource source; // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

struct Event
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call(const Event* event, Object* const* aHandle)
{
    if (*aHandle)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->source.BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(*aHandle, event->value);
    }
    return false;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call

// @f4 0x14134d110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call

// @f4 0x14134d160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl

// @f4 0x14134d1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call

// @f4 0x14134d200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl

// @f4 0x14134d230  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts

// @f4 0x14134d320  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts {
struct Bucket
{
    uint32_t key;
    void* value;
    Bucket* next;
};

void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(Bucket*);

struct HandleTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(Bucket* buckets, uint32_t hash, const uint32_t& key);
};

bool HandleTable::BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(Bucket* apTable, uint32_t auiHashValue, const uint32_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        Bucket* current = apTable + (size_t(capacity - 1) & auiHashValue);
        if (current->next)
        {
            uint32_t lookupKey = arKey;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* next = current->next;
                    removed = true;
                    Bucket* end = chainEnd;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(current);
                    }
                    else
                    {
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(current);
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts

// @f4 0x14134d410  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(entry);
                    } else {
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts

// @f4 0x14134d500  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, HandleMapEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        HandleMapEntry* entry = &apTable[auiHashValue & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts

// @f4 0x14134d640  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1 {
struct Item;
struct Context;

uint32_t BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1

// @f4 0x14134d6b0  bscore/BSTArray.h:712
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d {
struct Item;
struct Context;

uint32_t BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d

// @f4 0x14134d770  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_UnregisterAliasForEventsFunctor {
struct Entry;
struct Result;
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_GameVM;

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual Result* Create(uint32_t type, Entry* entry);
};

struct EntryArray {
    Entry** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry** At(uint32_t index) const
    {
        Entry** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

void GameVM_UnregisterForAllEvents_uint64(Manager* manager, Result* result);

// Creates a type-0xA0 object from every entry and hands it to the manager.
uint32_t BSTArray_ForEach_UnregisterAliasForEventsFunctor(EntryArray* array, IObjectHandlePolicy** functor)
{
    Entry** it = array->At(0);
    Entry** end = array->At(array->size);
    for (; it != end; ++it) {
        if (*it)
            GameVM_UnregisterForAllEvents_uint64(BSTSingletonSDMBase_pinstanceS_GameVM, (*functor)->Create(0xa0, *it));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_UnregisterAliasForEventsFunctor

// @f4 0x14134d7f0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ScriptWithStage {
struct ConditionEntry { void* object; void* data; void* context; };
struct ConditionArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct ConditionEvaluation { bool success; void* context; };
extern bool GameScript_ScriptWithStage_Save(ConditionEntry*, void*);
// src: reasoned name; visits conditions until the accumulated result fails.
int EvaluateConditionArray(ConditionArray* conditions, ConditionEvaluation* functor)
{
    ConditionEntry* entry = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data);
    ConditionEntry* end = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data) + conditions->base.size;
    if (entry != end) {
    int result;
    do {
        functor->success = functor->success && GameScript_ScriptWithStage_Save(entry, functor->context);
        result = functor->success ? 1 : 0;
        if (result != 1)
            break;
        ++entry;
    } while (entry != end);
    return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ScriptWithStage

// @f4 0x14134d8b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    BSStorage* stream;
};

struct Entry {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry* next;
};

struct Table {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry* entries;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: reasoned name
void Table::ForEachSave(Ctx* aFunctor)
{
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (aFunctor->useAlt) {
            aFunctor->ok = aFunctor->ok && GameScript_WriteFormIDToSave(aFunctor->stream, k);
        } else {
            aFunctor->ok = aFunctor->ok && aFunctor->stream->WriteU32(k);
        }
        aFunctor->ok = aFunctor->ok && cur->val != 0 && GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save(cur->val, aFunctor->stream);
        cont = aFunctor->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts

// @f4 0x14134da10  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_WaitingOnQuestStageItemScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    BSStorage* stream;
};

struct Entry {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry* next;
};

struct Table {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry* entries;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134da10
void Table::ForEachSave(Ctx* aFunctor)
{
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (aFunctor->useAlt) {
            aFunctor->ok = aFunctor->ok && GameScript_WriteFormIDToSave(aFunctor->stream, k);
        } else {
            aFunctor->ok = aFunctor->ok && aFunctor->stream->WriteU32(k);
        }
        aFunctor->ok = aFunctor->ok && cur->val != 0 && GameScript_WaitingOnQuestStageItemScripts_Save(cur->val, aFunctor->stream);
        cont = aFunctor->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts

// @f4 0x14134db70  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    BSStorage* stream;
};

struct Entry {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry* next;
};

struct Table {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry* entries;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134db70
void Table::ForEachSave(Ctx* aFunctor)
{
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (aFunctor->useAlt) {
            aFunctor->ok = aFunctor->ok && GameScript_WriteFormIDToSave(aFunctor->stream, k);
        } else {
            aFunctor->ok = aFunctor->ok && aFunctor->stream->WriteU32(k);
        }
        aFunctor->ok = aFunctor->ok && cur->val != 0 && GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save(cur->val, aFunctor->stream);
        cont = aFunctor->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts

// @f4 0x14134dcd0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != 0) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    BSStorage* stream;
};

struct Entry {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry* next;
};

struct Table {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry* entries;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134dcd0
void Table::ForEachSave(Ctx* aFunctor)
{
    Entry* cur = 0;
    Entry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (aFunctor->useAlt) {
            aFunctor->ok = aFunctor->ok && GameScript_WriteFormIDToSave(aFunctor->stream, k);
        } else {
            aFunctor->ok = aFunctor->ok && aFunctor->stream->WriteU32(k);
        }
        aFunctor->ok = aFunctor->ok && cur->val != 0 && GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save(cur->val, aFunctor->stream);
        cont = aFunctor->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts

// @f4 0x14134de30  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: ids to done flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class DoneTable {
public:
    struct Entry {
        uint32_t key;
        bool value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveItemsDoneFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each done flag.  src: modding community (Buffout 4 PDB, name)
struct SaveItemsDoneFunctor {
    // SaveItemsDoneFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_SaveItemsDoneFunctor_operator_call(uint32_t key, bool value);

    BSContainer::ForEachResult operator()(uint32_t& key, bool& value) { return GameScript_SaveItemsDoneFunctor_operator_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void DoneTable::BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor<GameScript::SaveItemsDoneFunctor>(GameScript::SaveItemsDoneFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor

// @f4 0x14134dee0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr

// @f4 0x14134df50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134dfc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134e030  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(aValue, &found->val);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134e0a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts {
extern "C" void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(Cls* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = abFreeMemory;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry* entry = reinterpret_cast<Entry*>(rdi);
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref*>(rbx)->refCount) == 0) {
                            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts

// @f4 0x14134e2d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts {
extern char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    aFunctor(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts

// @f4 0x14134e3f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts {
extern "C" void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(Cls* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    void* rdi = self->unk20;
    uint32_t r14 = 0;
    uint8_t r12 = abFreeMemory;
    if (rdi != nullptr) {
        uint32_t ebp = self->unk04;
        if (ebp != 0) {
            do {
                --ebp;
                Entry* entry = reinterpret_cast<Entry*>(rdi);
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref*>(rbx)->refCount) == 0) {
                            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                }
                rdi = reinterpret_cast<uint8_t*>(rdi) + 0x18;
            } while (ebp != 0);
        }
        if (r12 != 0) {
            void* rbx = self->unk20;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->unk04 = r14;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts

// @f4 0x14134e500  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr {
struct WaitingOnProcessEventScripts {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(uint64_t* m);
}

struct SmartPtr {
    WaitingOnProcessEventScripts* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        WaitingOnProcessEventScripts* old = ptr;
        WaitingOnProcessEventScripts* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->member08);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14134e500
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr

// @f4 0x14134e6e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134e870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3 {
struct RefCounted {
    volatile long refCount;
};

struct SmartPtr {
    RefCounted* ptr;

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(&cur->value, aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134ea00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4 {
struct WaitingOnQuestStartScripts {
    volatile long refCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(uint64_t* m);
}

struct SmartPtr {
    WaitingOnQuestStartScripts* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        WaitingOnQuestStartScripts* old = ptr;
        WaitingOnQuestStartScripts* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->member08);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint32_t key;
    SmartPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14134ea00
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134ebe0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr

// @f4 0x14134ec70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed); // CRC-32 of a 4-byte key

struct Entry;

// A hash table keyed by 4-byte values.
struct Table
{
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(Entry* entries, uint32_t hash, const uint32_t* key, uint64_t value, uint64_t extra); // tries to insert
    void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts();                                                                                          // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2(const uint32_t* key, uint64_t value, uint64_t extra);

    uint8_t          unk00[0x20];
    Entry* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2(const uint32_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_2(&crc, *aKey, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134ed00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3 {
struct TableValue;
struct InsertPolicy;


void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3(const uint32_t& aKey, const InsertPolicy& aValue, TableValue* const& arPreviousValue)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC_2(&hashResult, aKey, 0);
    const uint32_t hash = hashResult;

    bool inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(buckets, hash, aKey, aValue, arPreviousValue);
    while (!inserted)
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
        inserted = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(buckets, hash, aKey, aValue, arPreviousValue);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134ed90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134ee40  bscore/BSTArray.inl:43
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor

// @f4 0x14134ee60  bscore/BSTArray.inl:43
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor

// @f4 0x14134f5b0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:550
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker {
    uint32_t value;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : value(0)
{
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ctor

// @f4 0x14134f5f0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:116
namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_BGSGameScriptQuestCallbackMgr {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_uint_bool;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace GameScript {
namespace {
// The scripts waiting for a quest stage to start, and their items.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class WaitingOnQuestStageItemScripts {
public:
    WaitingOnQuestStageItemScripts();

    uint32_t count;
    BSTArray scripts;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_bool> items;
    uint32_t pending;
};
}

// src: modding community (Buffout 4 PDB)
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts() : count(0), pending(0)
{
}
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_BGSGameScriptQuestCallbackMgr

// @f4 0x14134f680  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:331
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker {
    uint32_t value;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : value(0)
{
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ctor

// @f4 0x14134f6d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor {
class IVirtualMachine {
public:
    virtual void Destroy(uint32_t flags);
    int32_t uiRefCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    IVirtualMachine* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class SlotArray_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
};

void SlotArray_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor::BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        uint32_t count = size;
        if (count) {
            size_t n = count;
            Slot* slot = (Slot*)data;
            do {
                IVirtualMachine* object = slot->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->uiRefCount) == 0)
                        object->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor

// @f4 0x14134f750  bscore/BSTArray.inl:155
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor {
struct IVirtualMachine {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedEntry {
    void* key;
    IVirtualMachine* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                IVirtualMachine* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor

// @f4 0x14134f9b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fa10
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fa70
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageScripts {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts();
struct SharedBlock { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder { void* owner; SharedBlock* block; void Release(); };
void SharedHolder::Release() { SharedBlock* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(b->data, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fad0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts

// @f4 0x14134fb30  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fb90  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fc00  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueList { void* entries; };
struct WaitingOnQuestStageScripts
{
    long uiRefCount;
    uint32_t uiQuestFormID;
    void* type;
    ValueList values;
};
struct ValueHandle
{
    void* type;
    WaitingOnQuestStageScripts* shared;
    void* value;
};

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* value);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(ValueList* values, void (*releaseValue)(void*), bool releaseStorage);

void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(ValueHandle* handle)
{
    WaitingOnQuestStageScripts* shared = handle->shared;
    handle->value = 0;
    if (shared && !_InterlockedDecrement(&shared->uiRefCount))
    {
        BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&shared->values, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fc70  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts

// @f4 0x14134fd80  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fde0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fe40  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageScripts {

struct WaitingOnQuestStageScripts
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    WaitingOnQuestStageScripts* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_WaitingOnQuestStageScripts(Reference* reference)
{
    WaitingOnQuestStageScripts* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fea0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStartScripts {
// A reference-counted record: the count is followed by the array payload.
struct WaitingOnQuestStartScripts {
    volatile long refCount;
    uint32_t reserved;
    char array[8]; // payload managed by the array destructor
};

// Smart-pointer-like wrapper that owns one of these records.
struct ArrayHandle {
    WaitingOnQuestStartScripts* record;
};

// Global memory manager and its one-time initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, uint32_t aligned);

// Releases the record held by the handle, destroying and freeing it when the
// last reference goes away.
void BSTSmartPointer_dtor_WaitingOnQuestStartScripts(ArrayHandle* handle)
{
    WaitingOnQuestStartScripts* record = handle->record;
    if (record == nullptr)
        return;

    if (_InterlockedDecrement(&record->refCount) != 0)
        return;

    BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&record->array);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStartScripts

// @f4 0x14134ffa0
namespace ns_GameScript_WaitingOnQuestStageItemScripts_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x28.  src: reasoned name
struct WaitingOnQuestStageItemScripts {
    char unknown000[0x8];
    First kScripts;
    char unknown009[0x1f];
    Second second;

    void GameScript_WaitingOnQuestStageItemScripts_dtor();
};

void BSTScatterTableBase_dtor_uint_bool(Second* second);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(First* first);

// Tears the members down, last first.
void WaitingOnQuestStageItemScripts::GameScript_WaitingOnQuestStageItemScripts_dtor()
{
    BSTScatterTableBase_dtor_uint_bool(&second);
    BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&kScripts);
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_dtor

// @f4 0x141350010  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(const CountedPointer& aRhs)
{
    CountedObject* ptr = aRhs._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr

// @f4 0x141350090  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor.
struct SharedValue350090
{
	void* unk00;  // 00
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValue350090* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock350090
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue350090   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr350090
{
	SharedBlock350090* m_block;  // 00

	SharedPtr350090* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2(SharedBlock350090* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr350090* SharedPtr350090::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2(SharedBlock350090* apRhs)
{
	SharedBlock350090* old = m_block;
	if (apRhs != old) {
		if (apRhs) {
			_InterlockedIncrement(&apRhs->m_refCount);
		}
		m_block = apRhs;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->m_value);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2

// @f4 0x141350120  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

struct SharedList {
    uint64_t unk00;
};

struct SharedName {
    uint64_t unk00;
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(SharedList* list);
void BSTScatterTableBase_dtor_uint_bool(SharedName* name);

// A counted block with its count at the start.
struct SharedBlock {
    volatile long refCount;
    uint32_t unk04;
    SharedList list;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    SharedName name;
};

// A counted pointer to a SharedBlock that frees the block on the last release.
struct SharedBlockPointer {
    SharedBlockPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(const SharedBlockPointer& other);

    SharedBlock* block;
};

SharedBlockPointer& SharedBlockPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(const SharedBlockPointer& aRhs) {
    SharedBlock* incoming = aRhs.block;
    SharedBlock* old = block;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        block = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BSTScatterTableBase_dtor_uint_bool(&old->name);
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&old->list);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3

// @f4 0x1413501a0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for the shared object's members; their destructors are BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor and BSTScatterTableBase_dtor_uint_bool.
class Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor
{
public:
    ~Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor() throw();

    void* data[4];
};

class Name_BSTScatterTableBase_dtor_uint_bool
{
public:
    ~Name_BSTScatterTableBase_dtor_uint_bool() throw();

    void* data;
};

class Shared
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long refCount;           // 0x00
    uint32_t pad04;
    Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor members;    // 0x08
    Name_BSTScatterTableBase_dtor_uint_bool name;          // 0x28
};

struct SharedPtr
{
    SharedPtr& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4(Shared* object);

    Shared* pointer;
};

// Smart-pointer assignment: takes a reference to the new object and releases the old one.
SharedPtr& SharedPtr::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4(Shared* apRhs)
{
    Shared* old = pointer;
    if (apRhs != old)
    {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        pointer = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4

// @f4 0x141350240  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(previous->payload, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5

// @f4 0x1413502c0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6 {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6(CountedObject* apRhs)
{
    CountedObject* old = _ptr;
    if (apRhs != old)
    {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        _ptr = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141350360  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7 {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ObjectMember* member);   // the member's destructor

struct CountedObject
{
    ~CountedObject() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(const CountedPointer& other);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(const CountedPointer& aRhs)
{
    CountedObject* ptr = aRhs._ptr;
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413503e0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor.
struct SharedValue3503e0
{
	void* unk00;  // 00
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValue3503e0* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct SharedBlock3503e0
{
	volatile long       m_refCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue3503e0   m_value;     // 08
};

// A counted pointer to a shared block.
struct SharedPtr3503e0
{
	SharedBlock3503e0* m_block;  // 00

	SharedPtr3503e0* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8(SharedBlock3503e0* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
SharedPtr3503e0* SharedPtr3503e0::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8(SharedBlock3503e0* apRhs)
{
	SharedBlock3503e0* old = m_block;
	if (apRhs != old) {
		if (apRhs) {
			_InterlockedIncrement(&apRhs->m_refCount);
		}
		m_block = apRhs;
		if (old && _InterlockedDecrement(&old->m_refCount) == 0) {
			BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->m_value);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141350a10  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:98
namespace ns_GameScript_SaveItemsDoneFunctor_operator_call {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* pStart;
    char* pEnd;
    char* pCurrent;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = aValue;
            *reinterpret_cast<T*>(pBuffer->pCurrent) = kValue;
            pBuffer->pCurrent += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

namespace GameScript
{
// Saves each completed quest stage.  src: PC_PDB_2019 (`anonymous namespace'::SaveItemsDoneFunctor)
struct SaveItemsDoneFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStageID, bool abDoneFlag);

    bool bSuccess;
    BSStorage* pStorage;
};

// src: PC_PDB_2019 0x141350a10
BSContainer::ForEachResult SaveItemsDoneFunctor::operator()(unsigned int auiStageID, bool abDoneFlag)
{
    bSuccess = bSuccess && pStorage->Write(auiStageID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && pStorage->Write(abDoneFlag != false) == BSStorageDefs::kSuccess;
    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
} // namespace GameScript
}   // namespace ns_GameScript_SaveItemsDoneFunctor_operator_call

// @f4 0x141350b10  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:309
namespace ns_GameScript_UnregisterAliasForEventsFunctor_operator_call {
void GameVM_UnregisterForAllEvents_uint64(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_UnregisterAliasForEventsFunctor_operator_call(char* arg0, char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, apAlias);
        char* value4 = BSTSingletonSDMBase_pinstanceS_GameVM;
        GameVM_UnregisterForAllEvents_uint64(value4, result3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_UnregisterAliasForEventsFunctor_operator_call

// @f4 0x141350b50  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:251
namespace ns_GameScript_WriteScriptsWithStageFunctor_operator_call {
bool GameScript_ScriptWithStage_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_WriteScriptsWithStageFunctor_operator_call(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_WriteScriptsWithStageFunctor_operator_call(void* akValue)
{
    enabled = enabled && GameScript_ScriptWithStage_Save(akValue, item);
    return enabled != false;
}
}   // namespace ns_GameScript_WriteScriptsWithStageFunctor_operator_call

// @f4 0x141350bb0
namespace ns_BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStartStopEvent;

// src: RTTI (BSTEventSink<TESQuestStartStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStartStopEvent>::BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor

// @f4 0x141350c00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl {
    volatile long referenceCount;
    SharedValueArray array;
};

struct SharedValueArrayOwner {
    void* unknown00;
    SharedValueArrayControl* control;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner* DestroySharedValueArrayOwner(SharedValueArrayOwner* owner, uint32_t flags)
{
    SharedValueArrayControl* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&control->array);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, control, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts

// @f4 0x141350cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts

// @f4 0x141350d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueHandle
{
    void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts();
    ValueHandle* BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts(uint32_t flags);
};

ValueHandle* ValueHandle::BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts(uint32_t flags)
{
    BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts

// @f4 0x141350d70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct SharedValueArrayControl {
    volatile long referenceCount;
    SharedValueArray array;
};

struct SharedValueArrayOwner {
    void* unknown00;
    SharedValueArrayControl* control;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
SharedValueArrayOwner* DestroySharedValueArrayOwner(SharedValueArrayOwner* owner, uint32_t flags)
{
    SharedValueArrayControl* control = owner->control;
    owner->value = nullptr;
    if (control && _InterlockedDecrement(&control->referenceCount) == 0) {
        BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&control->array);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, control, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts

// @f4 0x141350e20
namespace ns_GameScript_QuestCallbackMgr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_QuestCallbackMgr_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_QuestCallbackMgr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_QuestCallbackMgr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_QuestCallbackMgr_scalar_deleting_dtor

// @f4 0x141350e80
namespace ns_GameScript_ScriptWithStage_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct IVirtualMachine {
    void** vtable;
    volatile long refCount;
};

struct ScriptWithStage {
    uint8_t unk00[0x10];
    IVirtualMachine* ref;
};

extern "C" ScriptWithStage* GameScript_ScriptWithStage_scalar_deleting_dtor(ScriptWithStage* self, uint32_t flags)
{
    IVirtualMachine* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(IVirtualMachine*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_ScriptWithStage_scalar_deleting_dtor

// @f4 0x141350ef0
namespace ns_GameScript_SuspendedScript_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// Reference-counted script VM a suspended script keeps alive.  src: PDB 1.10.155
struct IVirtualMachine
{
    virtual void Release(int releaseKind) = 0;  // vtable slot 0
    volatile long refCount;                     // offset 8
};

// GameScript::SuspendedScript: stack id and the smart pointer to its VM.  src: PDB 1.10.155
struct SuspendedScript
{
    uint32_t uiStackID;      // offset 0
    IVirtualMachine* pVM;     // offset 8
};

// GameScript::SuspendedScript::`scalar deleting destructor'  // src: PDB 1.10.155
SuspendedScript* GameScript_SuspendedScript_scalar_deleting_dtor(SuspendedScript* self, int flags)
{
    IVirtualMachine* vm = self->pVM;
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        vm->Release(1);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_SuspendedScript_scalar_deleting_dtor

// @f4 0x141350f60
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Member08
{
    void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
};

struct WaitingOnProcessEventScripts
{
    uint64_t unk00;
    Member08 member;

    WaitingOnProcessEventScripts* GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x08, then frees the object when bit 0 is set.
WaitingOnProcessEventScripts* WaitingOnProcessEventScripts::GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor(uint32_t flags)
{
    member.BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor

// @f4 0x141350fc0
namespace ns_GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x20];
};

struct Member28
{
	char data[0x8];
};

struct WaitingOnQuestStageItemScripts
{
	char pad00[0x8];
	Member8 kScripts;
	Member28 k28;
};
void BSTScatterTableBase_dtor_uint_bool(void* apThis);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* apThis);

WaitingOnQuestStageItemScripts* GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor(WaitingOnQuestStageItemScripts* apThis, unsigned int auiFlags)
{
	BSTScatterTableBase_dtor_uint_bool(&apThis->k28);
	BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&apThis->kScripts);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor

// @f4 0x141351030
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor {
struct WaitingOnQuestStageScripts {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* member);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor(WaitingOnQuestStageScripts* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(object->members, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor

// @f4 0x1413510a0
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ScriptEntryArray* entries);

struct WaitingOnQuestStartScripts
{
    const void* dispatch;
    ScriptEntryArray entries;

    WaitingOnQuestStartScripts* GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor(uint32_t deleteFlags);
};

WaitingOnQuestStartScripts* WaitingOnQuestStartScripts::GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&entries);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor

// @f4 0x141351140  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr {
struct Object;
struct ScriptWithStage;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ScriptWithStage
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	IVirtualMachine* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	IVirtualMachine* p10;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr(Object* apThis, ScriptWithStage* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)r0;
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (v2)
	{
	v2->u0 = (unsigned char)amValue->u0;
	v2->u4 = amValue->u4;
	v2->u8 = amValue->u8;
	v2->p10 = amValue->p10;
	IVirtualMachine* p102 = amValue->p10;
	if (p102)
	{
	_InterlockedIncrement(&p102->u8);
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr

// @f4 0x1413511c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2 {
struct Object;
struct ScriptWithStage;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ScriptWithStage
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	IVirtualMachine* p10;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	IVirtualMachine* p10;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2(Object* apThis, ScriptWithStage* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = (unsigned char)aValue->u0;
	v2->u4 = aValue->u4;
	v2->u8 = aValue->u8;
	v2->p10 = aValue->p10;
	IVirtualMachine* p102 = aValue->p10;
	if (p102)
	{
	_InterlockedIncrement(&p102->u8);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2

// @f4 0x141351250  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr {
struct Object;
struct SuspendedScript;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct SuspendedScript
{
	unsigned int u0;
	char pad04[0x4];
	IVirtualMachine* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	IVirtualMachine* p8;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr(Object* apThis, SuspendedScript* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = amValue->u0;
	v1->p8 = amValue->p8;
	IVirtualMachine* v2 = amValue->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr

// @f4 0x1413512c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ScriptWithStage {
struct GameScript_Anonymous_namespace_ScriptWithStage;  // GameScript::`anonymous_namespace'::ScriptWithStage

// BSTArray<GameScript::`anonymous_namespace'::ScriptWithStage, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_ScriptWithStageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_ScriptWithStageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(GameScript::`anonymous_namespace'::ScriptWithStage) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ScriptWithStage

// @f4 0x141351300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SuspendedScript {
struct GameScript_SuspendedScript;  // GameScript::SuspendedScript

// BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
struct GameScript_SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_SuspendedScriptArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::SuspendedScript) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SuspendedScript

// @f4 0x141351340  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:556
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_AddWaitingScript {
// The virtual machine handle retains a reference while it is queued.  src: PDB 1.10.155
namespace BSScript
{
    struct IVirtualMachine
    {
        virtual void Release(int flags) = 0;
        long refCount;
    };
}

// One queued script: a completion flag, a stage, the stack id and the VM.  src: PDB 1.10.155
struct ScriptWithStage
{
    uint8_t flag;
    uint32_t reserved;
    uint32_t stackID;
    BSScript::IVirtualMachine* vm;
};

// The block an array grows: its allocator followed by the shared array base.  src: PDB 1.10.155
struct ArrayBlock
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// Callback value passed to AddUninitialized; points back at the array.  src: PDB 1.10.155
struct ArrayFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: RTTI
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

namespace GameScript
{
    namespace QuestMgrInternal
    {
        struct WaitingOnProcessEventScripts // src: PC_PDB_2019 0x141351340
        {
            uint64_t refCountStorage;
            ArrayBlock kScripts;

            void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM); // src: PC_PDB_2019 0x141351340
        };

        void WaitingOnProcessEventScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
        {
            if (apVM)
                _InterlockedIncrement(&apVM->refCount);

            ArrayBlock* block = &kScripts;
            uint32_t iAllocSize = block->allocator.capacity;

            ArrayFunctor functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &block->allocator;

            uint32_t index = block->array.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), iAllocSize, 0x18);

            ScriptWithStage* entry = reinterpret_cast<ScriptWithStage*>(block->allocator.data) + index;
            if (entry)
            {
                entry->flag = 0;
                entry->reserved = 0;
                entry->stackID = auiStackID;
                entry->vm = apVM;

                if (apVM)
                    _InterlockedIncrement(&apVM->refCount);
            }

            if (apVM && _InterlockedDecrement(&apVM->refCount) == 0)
                apVM->Release(1);
        }
    }
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_AddWaitingScript

// @f4 0x1413513e0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:126
namespace ns_GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript {
// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class IVirtualMachine
{
public:
    virtual void DeleteThis(uint32_t flags) throw();
    volatile long refCount; // 0x08
};

// src: Gamebryo NiPointer
struct LocalNiPointer
{
    LocalNiPointer(IVirtualMachine* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    LocalNiPointer(const LocalNiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~LocalNiPointer()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    IVirtualMachine* object;
};

// An id with the object it names (16 bytes).
struct GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry
{
    GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry(uint32_t id, const LocalNiPointer& object) throw() : id(id), object(object) {}
    uint32_t            id;     // 0x00
    LocalNiPointer object; // 0x08
};

// src: Bethesda's BSTArray of entries
class GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Add(uint32_t id, const LocalNiPointer& object) throw()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry));
        new (&static_cast<GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry*>(data)[index]) GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry(id, object);
    }
};

// Reasoned: a list of objects by id (the array at 0x08).
struct WaitingOnQuestStageItemScripts
{
    void GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t id, IVirtualMachine* object);

    uint64_t            unk00;
    GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Array entries; // 0x08
};

void WaitingOnQuestStageItemScripts::GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t auiStackID, IVirtualMachine* apVM)
{
    LocalNiPointer held(apVM);
    entries.Add(auiStackID, held);
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript

// @f4 0x141351470  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:340
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_AddWaitingScript {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtbl;              // +0
    volatile long refCount;   // +8
};
} // namespace BSScript

namespace GameScript {
namespace QuestMgrInternal {

namespace {
struct ScriptWithStage {
    bool        bSetStageOnStart;  // +0x00
    uint32_t    uiStageToSet;      // +0x04
    uint32_t    uiStackID;         // +0x08
    void*       pVM;               // +0x10
};
struct BSIntrusiveRefCounted {
    uint32_t owningThread;
    volatile uint32_t refCount;
};
}

class WaitingOnQuestStartScripts {
    BSIntrusiveRefCounted refCountBase;  // +0x00
public:
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet,
                          unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArrayHeapAllocator kScriptsAlloc;  // +0x08
    BSTArrayBase kScriptsBase;            // +0x18
};

} // namespace QuestMgrInternal
} // namespace GameScript

// src: PC_PDB_2019 0x141351470
void GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::AddWaitingScript(
    bool abSetStageOnStart, unsigned int auiStageToSet,
    unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    if (apVM) _InterlockedIncrement(&apVM->refCount);

    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)((char*)this + 8);
    BSTArrayBase* base = (BSTArrayBase*)((char*)alloc + 0x10);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
    uint32_t index = base->AddUninitialized(functor, alloc->capacity, sizeof(ScriptWithStage));
    ScriptWithStage* item = (ScriptWithStage*)alloc->data + index;
    if (item) {
        item->bSetStageOnStart = abSetStageOnStart;
        item->uiStageToSet = auiStageToSet;
        item->uiStackID = auiStackID;
        item->pVM = apVM;
        if (apVM) _InterlockedIncrement(&apVM->refCount);
    }
    if (apVM) {
        BSScript::IVirtualMachine* p = apVM;
        if (_InterlockedDecrement(&p->refCount) == 0)
            ((void (*)(BSScript::IVirtualMachine*, int))p->vtbl[0])(p, 1);
    }
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_AddWaitingScript

// @f4 0x141351530  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts

// @f4 0x141351580  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts

// @f4 0x1413515d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts

// @f4 0x141351620  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts

// @f4 0x1413517b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Clear {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases the smart pointer (+0x10) of every 24-byte
// entry, optionally frees the block, and empties the array.

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    volatile long refCount;   // 08
};

template <class T>
struct SmartPtr
{
    ~SmartPtr()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry
{
    void* unk00;                                     // 00
    void* unk08;                                     // 08
    SmartPtr<IVirtualMachine> object; // 10
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void EntryArray::Clear(bool abFreeMemory)
{
    Entry* items = (Entry*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry();
            ++items;
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Clear

// @f4 0x141351830  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear {
// A reference-counted object whose first virtual slot releases it when the count
// reaches zero.  src: reasoned name from the lock-decrement / virtual-release pattern
struct IVirtualMachine {
    virtual void release(int freeStorage) = 0;
    volatile long refCount;             // +0x08
};

// One managed element: the reference sits at offset 0x08 of a 16-byte element.
// src: reasoned name from the array stride and pointer offset
struct RefCountedElement {
    void* reserved;                     // +0x00
    IVirtualMachine* object;           // +0x08
};

// A BSTArray-like container: allocator block at 0x00 and element count at 0x10.
// src: RTTI (BSTArrayHeapAllocator) and the layout used by its allocator
struct RefCountedArray : BSTArrayHeapAllocator {
    uint32_t count;                     // +0x10
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear(RefCountedArray* self, bool abFreeMemory)
{
    char* data = (char*)self->data;
    if (!data)
        return;

    uint32_t available = self->count;
    if (available) {
        size_t n = available;
        RefCountedElement* elem = (RefCountedElement*)data;
        do {
            IVirtualMachine* object = elem->object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->release(1);
            ++elem;
        } while (--n);
    }

    if (abFreeMemory)
        self->Deallocate();
    self->count = 0;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear

// @f4 0x141351a00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts

// @f4 0x141351a40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts

// @f4 0x141351a80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts

// @f4 0x141351ac0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts

// @f4 0x141351b40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_DestructItems {
namespace GameScript {
namespace {
struct QuestScript {
    virtual ~QuestScript();
    long refCount;

};

struct ScriptWithStage {
    unsigned __int64 scriptHandle;
    unsigned stage;
    QuestScript* script;

    ~ScriptWithStage() {
        QuestScript* owned = script;
        if (owned && _InterlockedDecrement(&owned->refCount) == 0)
            delete owned;
    }
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141351b40
template <>
void BSTArray<GameScript::ScriptWithStage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GameScript::ScriptWithStage* item = static_cast<GameScript::ScriptWithStage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~ScriptWithStage();
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_DestructItems

// @f4 0x141351ba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems {
struct Entry
{
    uint64_t key;
    RefCountedObject* object;
};

struct EntryArray
{
    Entry* data;
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entries = array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCountedObject* object = entries[i].object;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems

// @f4 0x141351d20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5

// @f4 0x141351d80  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141351de0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7

// @f4 0x141351e40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141351ea0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts

// @f4 0x141351f40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts

// @f4 0x141351fe0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts {
struct RegistryObject;
struct RegistryPointer
{
    RegistryObject* object;
};

struct RegistryEntry
{
    uint32_t id;
    RegistryPointer value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t resizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFree;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t id, uint32_t seed);
RegistryPointer* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(RegistryPointer* destination, const RegistryPointer* source);

inline RegistryEntry* FindEntry(const Registry* registry, const uint32_t& id, uint32_t hash)
{
    RegistryEntry* found = 0;
    if (registry->entries)
    {
        RegistryEntry* entry = registry->entries + (size_t(registry->capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->id == id)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            }
            while (entry && entry != registry->chainEnd);
        }
    }
    return found;
}

bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts(const Registry* registry, const uint32_t& aKey, RegistryPointer* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    const RegistryEntry* entry = FindEntry(registry, aKey, hash);
    const bool found = entry != 0;
    if (found)
    {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(aValue, &entry->value);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts

// @f4 0x141352080  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(aValue, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts

// @f4 0x141352120  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnProcessEventScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts

// @f4 0x141352180  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts

// @f4 0x1413521e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts

// @f4 0x141352240  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStartScriptsBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts

// @f4 0x141352510  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}

// @f4 0x141352540  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts

// @f4 0x141352550  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts

// @f4 0x141352560  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts

// @f4 0x141352570  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts

// @f4 0x141352580  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:120
// src: reasoned - negated dword field test at 0x18
bool GameScript_WaitingOnQuestStageItemScripts_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}

// @f4 0x141352590  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:437
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter::GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const
{
	return m_first - m_second == 0;
}

// @f4 0x1413525a0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_QuestCallbackMgr {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr.
void* BSTSingletonSDM_QInstance_QuestCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDM_QInstance_QuestCallbackMgr

// @f4 0x1413525b0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_QuestCallbackMgr {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr.
void* BSTSingletonSDMBase_QInstance_QuestCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_QuestCallbackMgr

// @f4 0x1413525c0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr {
extern char BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr() const
{
    return &BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr

// @f4 0x1413525d0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnProcessEventScripts(void* value)
{
    return value;
}

// @f4 0x1413525e0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStageItemScripts(void* value)
{
    return value;
}

// @f4 0x1413525f0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStageScripts(void* value)
{
    return value;
}

// @f4 0x141352600  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStartScripts(void* value)
{
    return value;
}

// @f4 0x141352610  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnProcessEventScripts(void* value)
{
    return value;
}

// @f4 0x141352620  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStageItemScripts(void* value)
{
    return value;
}

// @f4 0x141352630  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStageScripts(void* value)
{
    return value;
}

// @f4 0x141352640  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStartScripts(void* value)
{
    return value;
}

// @f4 0x141352650  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnProcessEventScripts {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_WaitingOnProcessEventScripts(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnProcessEventScripts

// @f4 0x141352660  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts

// @f4 0x141352670  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageScripts {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_WaitingOnQuestStageScripts(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageScripts

// @f4 0x141352680  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStartScripts {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_WaitingOnQuestStartScripts(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStartScripts

// @f4 0x141352690  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_uint_bool {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_uint_bool(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_uint_bool

// @f4 0x1413526a0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts

// @f4 0x1413526b0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts

// @f4 0x1413526c0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts

// @f4 0x1413526d0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts

// @f4 0x1413526e0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_uint_bool {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_uint_bool(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_uint_bool

// @f4 0x1413526f0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnProcessEventScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352700  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStageItemScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352710  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStageScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352720  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStartScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352730  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:91
unsigned char GameScript_SaveItemsDoneFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352740  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:245
unsigned char GameScript_WriteScriptsWithStageFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352750  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts

// @f4 0x141352760  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts

// @f4 0x141352770  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts

// @f4 0x141352780  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts

// @f4 0x141352790  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts

// @f4 0x1413527a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts

// @f4 0x1413527b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts

// @f4 0x1413527c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts

// @f4 0x1413527d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts

// @f4 0x1413527e0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts

// @f4 0x1413527f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts

// @f4 0x141352800  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts

// @f4 0x141352810  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* next;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* table, Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* source);

void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* entries = (Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts

// @f4 0x141352920  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* next;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* table, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* source);

void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries = (Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts

// @f4 0x141352a30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}


struct ScatterTable;
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(ScatterTable* table, ScatterEntry* buckets, uint32_t hash, const ScatterEntry* entry);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    __forceinline void Allocate(uint32_t newCapacity)
    {
        ScatterEntry* newBuckets = static_cast<ScatterEntry*>(
            MemoryManager_Allocate(GetMemoryManager(), static_cast<size_t>(newCapacity) * sizeof(ScatterEntry), 0, false));
        capacity = newCapacity;
        freeEntries = newCapacity;
        buckets = newBuckets;
        nextFree = newCapacity;
        if (newBuckets)
        {
            for (; newCapacity; --newCapacity, ++newBuckets)
                newBuckets->next = 0;
        }
    }

    void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
};

void ScatterTable::BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldBuckets = buckets;
    Allocate(oldCapacity ? oldCapacity * 2 : 8);

    if (oldBuckets)
    {
        ScatterEntry* entry = oldBuckets;
        while (oldCapacity)
        {
            --oldCapacity;
            if (entry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(this, buckets, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(GetMemoryManager(), oldBuckets, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts

// @f4 0x141352b40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* next;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* table, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* source);

void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* entries = (Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts

// @f4 0x141352c50  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((apPtr + 0x8));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts

// @f4 0x141352ca0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts {
struct WaitingOnQuestStageItemScripts {
    volatile long refCount;
    uint8_t reserved0[4];
    uint8_t first[0x20];
    uint8_t second[1];
};

void BSTScatterTableBase_dtor_uint_bool(void* member);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* member);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Drops a reference; at zero destroys the two members and frees the object through the pool.
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts(WaitingOnQuestStageItemScripts* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->refCount) == 0) {
        BSTScatterTableBase_dtor_uint_bool(apPtr->second);
        BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(apPtr->first);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts

// @f4 0x141352d00  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address(void* item);

// A BSIntrusiveRefCounted container.
struct WaitingOnQuestStageScripts {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts(WaitingOnQuestStageScripts* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts

// @f4 0x141352d60  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((apPtr + 0x8));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts

// @f4 0x141352db0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove {
struct IVirtualMachine {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct Item {
    uint64_t unk00;
    IVirtualMachine* ptr;
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        Item* it = arr->data;
        if (it) {
            if (size) {
                IVirtualMachine** pIt = &it->ptr;
                size_t i = size;
                do {
                    IVirtualMachine* p = *pIt;
                    if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item* it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            IVirtualMachine* p = it->ptr;
            if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(Item));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove

// @f4 0x141352ea0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnProcessEventScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnProcessEventScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnProcessEventScripts

// @f4 0x141352ef0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts

// @f4 0x141352f40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageScripts

// @f4 0x141352f90  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStartScripts {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_2(uint32_t* crcOut, uint32_t key, uint32_t init);


// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct HashMapBase {
    void* base;
    ScatterTable table;
};

// BSTHashMapBase<...>::Remove  // src: PDB 1.10.155
bool BSTHashMapBase_Remove_WaitingOnQuestStartScripts(HashMapBase* self, uint32_t* aKey)
{
    ScatterTable* scatterTable = &self->table;
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(scatterTable, scatterTable->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStartScripts

// @f4 0x141352fe0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts

// @f4 0x141353000  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts

// @f4 0x141353020  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts

// @f4 0x141353040  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts

// @f4 0x141353060  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts

// @f4 0x1413530b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts

// @f4 0x141353100  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts

// @f4 0x141353150  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts

// @f4 0x1413531e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5

// @f4 0x141353330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141353480  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413535d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141353720  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5

// @f4 0x1413537b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141353840  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413538d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8

// @f4 0x142ad41c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr, 0);
}

// @f4 0x142ad41d0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:24
namespace ns_init_GameScript_OnAliasShutdownEventC {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_OnAliasShutdownEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_OnAliasShutdownEventC()
{
    BSFixedString_ctor_char(&OnAliasShutdownEventC, "OnAliasShutdown");
    atexit_atonexit(atexit_GameScript_OnAliasShutdownEventC);
}
}   // namespace ns_init_GameScript_OnAliasShutdownEventC

// @f4 0x142ad4200  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:25
namespace ns_init_GameScript_OnQuestShutdownEventC {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_OnQuestShutdownEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_OnQuestShutdownEventC()
{
    BSFixedString_ctor_char(&OnQuestShutdownEventC, "OnQuestShutdown");
    atexit_atonexit(atexit_GameScript_OnQuestShutdownEventC);
}
}   // namespace ns_init_GameScript_OnQuestShutdownEventC

// @f4 0x142ad4230  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr()
{
    fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr = 1.0f / fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4250  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptQuestCallbackMgr, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4280  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptQuestCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptQuestCallbackMgr, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad42b0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptQuestCallbackMgr, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad42e0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptQuestCallbackMgr, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4310  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4340  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptQuestCallbackMgr, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4370  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr;

// Static initializer: sets all three components of the vector to the same scale.
void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr()
{
    vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
    vBS2HkScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
    vBS2HkScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad43a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr()
{
	vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7900
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptQuestCallbackMgr()
{
}

// @f4 0x142bf7910
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptQuestCallbackMgr()
{
}

// @f4 0x142bf7920
namespace ns_atexit_GameScript_OnAliasShutdownEventC {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_OnAliasShutdownEventC destroys the static string. The paired initializer constructs the "OnAliasShutdown" fixed string.
void DestroyOnAliasShutdownString()
{
    BSFixedString_dtor(&OnAliasShutdownEventC);
}
}   // namespace ns_atexit_GameScript_OnAliasShutdownEventC

// @f4 0x142bf7930
namespace ns_atexit_GameScript_OnQuestShutdownEventC {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_OnQuestShutdownEventC destroys the static string. The paired initializer constructs the "OnQuestShutdown" fixed string.
void DestroyOnQuestShutdownString()
{
    BSFixedString_dtor(&OnQuestShutdownEventC);
}
}   // namespace ns_atexit_GameScript_OnQuestShutdownEventC

// @f4 0x142bf7940
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7950
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptQuestCallbackMgr;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7960
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7970
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7980
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7990
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr
