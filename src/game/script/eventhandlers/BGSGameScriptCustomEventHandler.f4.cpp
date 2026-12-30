// Functions of game/script/eventhandlers/BGSGameScriptCustomEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "shared/BSTScatterTableDefaultKVStorage.h"

// @f4 0x141312bb0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:500
namespace ns_GameScript_CustomEventHandler_PreSave {
// src: PDB 1.10.155
extern "C" unsigned tls_index;
extern __declspec(thread) int etMemContextS;

namespace BSScript {
    class IVMSaveLoadInterface;
    class Object;
    class IVirtualMachine;
}

namespace GameScript {
    namespace Internal {
        class CustomEventRelay {
        public:
            void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;
        };
    }
}

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct ScatterEntry {
    BSTSmartPointer<BSScript::Object> Key;
    BSTSmartPointer<GameScript::Internal::CustomEventRelay> Value;
    ScatterEntry* pNext;
};

struct ScatterTable {
    char pad0[0x0c];
    unsigned int uiSize;
    char pad8[0x18];
    ScatterEntry* pTable;
};

struct MarkerScope {
    int saved;
    MarkerScope() : saved(etMemContextS) { etMemContextS = 18; }
    ~MarkerScope() { etMemContextS = saved; }
};

namespace GameScript {
    class CustomEventHandler {
    public:
        virtual ~CustomEventHandler();

        // src: PC_PDB_2019 0x141312bb0
        void PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const;

        char pad08[8];
        void* pVM;
        mutable BSSpinLock CustomEventLock;
        ScatterTable CustomEventRelays;
    };
}

void GameScript::CustomEventHandler::PreSave(BSScript::IVMSaveLoadInterface& arSaveLoadInterface) const
{
    MarkerScope guard;
    BSAutoLock<BSSpinLock> autoLock(CustomEventLock);

    ScatterEntry* pEntry = nullptr;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pTable = this->CustomEventRelays.pTable;
    if (pTable != nullptr) {
        pEntry = this->CustomEventRelays.pTable;
        pEnd = &pTable[this->CustomEventRelays.uiSize];
        while (pEntry < pEnd ? pEntry->pNext == nullptr : false)
            ++pEntry;
    }
    ScatterEntry* pLast;
    if (this->CustomEventRelays.pTable != nullptr)
        pLast = &pTable[this->CustomEventRelays.uiSize];
    else
        pLast = nullptr;

    while (pEntry != pLast) {
        pEntry->Value.pPtr->PreSave(arSaveLoadInterface);
        do
            ++pEntry;
        while (pEntry < pEnd && pEntry->pNext == nullptr);
    }
}
}   // namespace ns_GameScript_CustomEventHandler_PreSave

// @f4 0x141312cc0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:537
namespace ns_GameScript_CustomEventHandler_SaveGame {
// GameScript::CustomEventHandler::SaveGame: under CustomEventLock in the script memory context, saves the relay count
// (capacity - free), then walks the relay map with the out-of-line SaveGame lambda (0x141315ae0) until it stops.
// No exception frame in the game: builds without /EHsc. Same BSStorage::SaveData shape as LOSEventHandler::SaveGame.

enum MEM_CONTEXT { kScriptContext = 0x12 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
// src: PC_PDB_2019 (AutoMemContext)
class AutoMemContext {
    MEM_CONTEXT previous;
public:
    AutoMemContext(MEM_CONTEXT value) {
        previous = etMemContextS;
        etMemContextS = value;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
    char* pBuffer;
    unsigned __int64 uiSize;
    char* pCurrent;
};
}

// src: PC_PDB_2019 (class BSStorage, 0x20: BSIntrusiveRefCounted base at +8, upStreamBuffer +0x10, UseStreamBuffer +0x18)
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes) = 0;

    template <class T>
    BSStorageDefs::ErrorCode SaveData(const T& aData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && pStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = pStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pCurrent) = aData;
                pBuffer->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const char*>(&aData));
        }
        return eResult;
    }

    volatile unsigned int uiRefCount;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
};

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }
    unsigned int size() const { return uiCapacity - uiFree; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
class Object;
}

namespace GameScript {
namespace Internal {
class CustomEventRelay;
}

class CustomEventHandler {
public:
    typedef BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay> > RelayMap;
    virtual ~CustomEventHandler();
    bool SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const;
private:
    uint64_t singleton;
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
    mutable BSSpinLock CustomEventLock;
    RelayMap CustomEventRelays;
};

// the SaveGame lambda's closure: [&bResult, &arStorage, &aSaveLoadInterface]; its operator() is out of line (0x141315ae0)
struct SaveGameClosure {
    bool& rbResult;
    BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
    BSContainer::ForEachResult BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const;
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object>& aspObject, const BSTSmartPointer<Internal::CustomEventRelay>& aspRelay) const {
        return BGSGameScriptCustomEventHandler_lambda_a4d89a26_operator_call(aspObject, aspRelay);
    }
};
}

// src: PC_PDB_2019 0x141312cc0
bool GameScript::CustomEventHandler::SaveGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, BSStorage& arStorage) const {
    AutoMemContext kContext(kScriptContext);
    BSAutoLock<BSSpinLock> kLocker(CustomEventLock);
    bool bretVal = arStorage.SaveData(CustomEventRelays.size()) == BSStorageDefs::kSuccess;
    if (bretVal) {
        SaveGameClosure saveFunctor = { bretVal, arStorage, aSaveLoadInterface };
        CustomEventRelays.ForEach(saveFunctor);
    }
    return bretVal;
}
}   // namespace ns_GameScript_CustomEventHandler_SaveGame

// @f4 0x1413131a0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:634
namespace ns_GameScript_CustomEventHandler_CanReceiveCustomEvent {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* pData;   // BSStringPool::Entry*
};

// Keeps the string in a buffer inside the object.
template <class T, int N>
class FixedLengthMemoryManagementPol
{
public:
    T cBuffer[N];   // name guessed
};

template <class T, int N, template <class, int> class MemoryPolicy>
class BSStringT : public MemoryPolicy<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

    int SPrintF(const char* apFormat, ...);

    operator const T*() const { return pString ? pString : ""; }

    T* pString;
    uint16_t sLen;      // name guessed
    uint16_t sMaxLen;   // name guessed
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->iRefCount);
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr)
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pold = pPtr;
        if (pold)
            RefManager::Release(pold);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pold = pPtr;
            pPtr = arPointer.pPtr;
            if (pPtr)
                RefManager::Acquire(pPtr);
            if (pold)
                RefManager::Release(pold);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

class IFunction
{
public:
    virtual ~IFunction();

    volatile long iRefCount;
};

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abVirtualOnly) const;

    volatile long iRefCount;
    BSFixedString sName;                                // name guessed
    BSTSmartPointer<ObjectTypeInfo> spParentTypeInfo;   // name guessed
};

class Object
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;   // name guessed
};

}

extern BSFixedString sEmptyStateNameC_BGSGameScriptCustomEventHandler;   // sEmptyStateNameC

namespace GameScript {

class CustomEventHandler
{
public:
    bool CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                               const BSFixedString& asEventName) const;
};

// src: PC_PDB_2019 0x1413131a0
// An object can receive a custom event when its script, or a parent script, has a "::remote_<event>"
// function in the empty state.
bool CustomEventHandler::CanReceiveCustomEvent(const BSTSmartPointer<BSScript::Object>& apObject,
                                               const BSFixedString& asEventName) const
{
    BSFixedString sfunctionName;
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sbuffer;
    sbuffer.SPrintF("::remote_%s", asEventName.QString());
    sfunctionName = sbuffer;

    BSTSmartPointer<BSScript::ObjectTypeInfo> ptypeInfo;
    ptypeInfo = apObject->spTypeInfo;
    bool bfound = false;
    BSTSmartPointer<BSScript::IFunction> pfunction;
    while (ptypeInfo && !bfound)
    {
        bfound = ptypeInfo->GetStateFunction(sEmptyStateNameC_BGSGameScriptCustomEventHandler, sfunctionName, pfunction, true) && pfunction;
        ptypeInfo = ptypeInfo->spParentTypeInfo;
    }
    return bfound;
}

}
}   // namespace ns_GameScript_CustomEventHandler_CanReceiveCustomEvent

// @f4 0x141313570  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:677
namespace ns_GameScript_CustomEventHandler_UnregisterForCustomEvent {
// GameScript::CustomEventHandler::UnregisterForCustomEvent. Builds on another contributor's best_2 (2026-11-30): same
// types, with the kit's MemoryManager.h, the combined `GetAt(..) && prelay` condition (puts the relay register's
// restore before the unlock) and a BSTSmartPointer::operator= that loads and increments the new pointer before it
// reads the old one (gives rbx to the lock and rdi to the relay). No exception frame in the game: builds without /EHsc.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arPointer)
    {
        if (arPointer.pPtr != pPtr)
        {
            T* pNew = arPointer.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            T* pOld = pPtr;
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// Entry field names are the real ones; table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pPtr == arKey.pPtr)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;       // meaning unknown (allocator state)
    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::mapped_type V;

    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;                // meaning unknown
    BSTScatterTableBase<K, V> kTable;    // name guessed
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > >
{
};

namespace BSScript
{
    class Object;
    class IVirtualMachine;
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    };
}

// The entry function the event map passes to KillTable (its real name is not in the symbol map).
void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets(const BSFixedString& asEventName, const BSTSmartPointer<CustomEventTargets>& apTargets);
void BSTScatterTableBase_KillTable_CustomEventTargets(BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >* apTable,
                   void (*apFunction)(const BSFixedString&, const BSTSmartPointer<CustomEventTargets>&), bool abFree);

template <>
inline BSTScatterTableBase<BSFixedString, BSTSmartPointer<CustomEventTargets> >::~BSTScatterTableBase()
{
    BSTScatterTableBase_KillTable_CustomEventTargets(this, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true);
}

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apEventTarget);

            BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets>, BSTDefaultScatterTable> EventsMap;
        };
    }

    // src: PC_PDB_2019 (class GameScript::CustomEventHandler, 80 bytes)
    class CustomEventHandler
    {
    public:
        virtual ~CustomEventHandler();

        void UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                      const BSFixedString& asEventName,
                                      const BSTSmartPointer<BSScript::Object>& apEventTarget);

        uint64_t uiUnknown08;   // meaning unknown (singleton base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;
        BSSpinLock CustomEventLock;
        BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<Internal::CustomEventRelay>, BSTDefaultScatterTable>
            CustomEventRelays;
    };

    // src: PC_PDB_2019 0x141313570
    void CustomEventHandler::UnregisterForCustomEvent(const BSTSmartPointer<BSScript::Object>& apEventSource,
                                                      const BSFixedString& asEventName,
                                                      const BSTSmartPointer<BSScript::Object>& apEventTarget)
    {
        if (apEventSource.pPtr && apEventTarget.pPtr && asEventName.pData != BSFixedString::QEmptyString().pData)
        {
            BSAutoLock<BSSpinLock> kLock(CustomEventLock);
            BSTSmartPointer<Internal::CustomEventRelay> prelay;
            if (CustomEventRelays.GetAt(apEventSource, prelay) && prelay.pPtr)
            {
            prelay->RemoveRelay(asEventName, apEventTarget);
            if (prelay->EventsMap.QSize() == 0)
                CustomEventRelays.Remove(apEventSource);
            }
        }
    }
}
}   // namespace ns_GameScript_CustomEventHandler_UnregisterForCustomEvent

// @f4 0x141313be0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:103
namespace ns_GameScript_Internal_CustomEventRelay_AddRelay {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);

	// BSFixedString keys hash by their pool entry pointer.
	inline void GenerateCRC(unsigned int& aruiCRC, const BSFixedString& akString, unsigned int auiSeed)
	{
		GenerateCRC(aruiCRC, *(const unsigned __int64*)&akString, auiSeed);
	}
}

// The scatter tables' end-of-chain marker (pack data_names: deadbeef).
extern char BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: one volatile 32-bit count)
class BSIntrusiveRefCounted
{
public:
	BSIntrusiveRefCounted() : uiRefCount(0) {}
	unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

	unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apPtr) { apPtr->IncRef(); }
	template <class T>
	static __forceinline void Release(T* apPtr)
	{
		if (apPtr->DecRef() == 0)
			delete apPtr;
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
	{
		if (pPtr)
			RefManager::Acquire(pPtr);
	}
	~BSTSmartPointer()
	{
		if (pPtr)
			RefManager::Release(pPtr);
	}
	BSTSmartPointer& operator=(T* apRHS)
	{
		T* pOld = pPtr;
		if (pOld != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			pPtr = apRHS;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
	{
		if (pPtr != arRHS.pPtr)
		{
			T* pNew = arRHS.pPtr;
			if (pNew)
				RefManager::Acquire(pNew);
			T* pOld = pPtr;
			pPtr = pNew;
			if (pOld)
				RefManager::Release(pOld);
		}
		return *this;
	}
	T* operator->() const { return pPtr; }
	T& operator*() const { return *pPtr; }
	bool operator!() const { return pPtr == 0; }

	T* pPtr;
};

namespace BSScript
{
	class Object;
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

inline bool operator==(const BSFixedString& akLHS, const BSFixedString& akRHS)
{
	return akLHS.pData == akRHS.pData;
}

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	BSTScatterTableHeapAllocator() : pEntries(0) {}
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value&) {}
	};

	BSTScatterTableKernel() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((const Entry*)&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy) {}

	// @f4-second-body 0x141317c50
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, NoOpPreviousValueFunctor& arFunctor)
	{
		if (!apEntries)
			return false;
		Entry* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
		if (!pEntry->pNext)
		{
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
			--uiFree;
			return true;
		}
		Entry* pCurrent = pEntry;
		do
		{
			if (pCurrent->key == akKey)
			{
				arFunctor(pCurrent->value);
				pCurrent->value = akValue;
				return true;
			}
			pCurrent = pCurrent->pNext;
		} while (pCurrent != pSentinel);

		Entry* pNew = GetNewEntry(apEntries);
		if (!pNew)
			return false;
		Entry* pHome = &apEntries[this->GetHash(pEntry->key) & (uiCapacity - 1)];
		if (pEntry == pHome)
		{
			new (pNew) Entry(akKey, akValue, pEntry->pNext);
			pEntry->pNext = pNew;
		}
		else
		{
			Entry* pPrev = pHome;
			while (pPrev->pNext != pEntry)
				pPrev = pPrev->pNext;
			memcpy_s(pNew, sizeof(Entry), pEntry, sizeof(Entry));
			pPrev->pNext = pNew;
			new (pEntry) Entry(akKey, akValue, const_cast<Entry*>(pSentinel));
		}
		return true;
	}

	Entry* GetNewEntry(Entry* apEntries);

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int QSize() const { return uiCapacity - uiFree; }

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;

	__forceinline bool Insert(const Key& akKey, const Value& akValue)
	{
		return SetAt(akKey, akValue);
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue)
	{
		return SetAtImpl(akKey, akValue);
	}

protected:
	__forceinline bool SetAtImpl(const Key& akKey, const Value& akValue)
	{
		unsigned int uiHash = this->GetHash(akKey);
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel<Traits>::SetAt(this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			Rehash();
		return true;
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
	typedef typename Table<Key, Value>::Table TableType;

	unsigned __int64 uiPad;
	TableType kTable;
};

// The event relay's target list: script objects as both key and value.
struct ObjectSetTable
{
	ObjectSetTable() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy), pEntries(0) {}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const void* pSentinel;
	unsigned __int64 uiPad18;
	void* pEntries;
};

struct ObjectSetMap
{
	unsigned __int64 uiPad;
	ObjectSetTable kTable;
};

// BSTScatterTableBase<object set>::SetAtImpl(const K&, const V&)
bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(ObjectSetTable* apTable, const ObjectPtr& akKey, const ObjectPtr& akValue);
// BSTScatterTableBase<object set>::KillTable<void (const K&, const V&)> and its do-nothing callback
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const ObjectPtr& akKey, const ObjectPtr& akValue);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ObjectSetTable* apTable, void (*apfnDestroy)(const ObjectPtr&, const ObjectPtr&), bool abFree);

namespace GameScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 0x141313be0
		class CustomEventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class CustomEventRelay::TargetList : public BSIntrusiveRefCounted
		{
		public:
			TargetList() {}
			~TargetList() { BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&kTargets.kTable, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); }
			void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
			void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

			void AddTarget(const ObjectPtr& apObject) { BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(&kTargets.kTable, apObject, apObject); }

			ObjectSetMap kTargets;   // 0x08
		};
	}
}

// src: PC_PDB_2019 0x141313be0
void GameScript::Internal::CustomEventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_AddRelay

// @f4 0x141313dd0  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:118
namespace ns_GameScript_Internal_CustomEventRelay_RemoveRelay {
// GameScript::Internal::CustomEventRelay::RemoveRelay: looks up the target set for an event name,
// removes the destination object from it, and removes the event entry when the set becomes empty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
    inline void GenerateCRC(unsigned int& auiCRC, const BSFixedString& arKey, unsigned int auiSeed) { GenerateCRC(auiCRC, *(const unsigned __int64*)&arKey, auiSeed); }
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            delete pPtr;
    }
    BSTSmartPointer& operator=(T* apRHS)
    {
        T* pOld = pPtr;
        if (pOld != apRHS)
        {
            if (apRHS)
                RefManager::Acquire(apRHS);
            pPtr = apRHS;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        return operator=(arRHS.pPtr);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

namespace BSScript
{
    class Object;
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Scatter table kernel and storage layout.
template <class K, class V>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    ~BSTScatterTableBase();

    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const Entry* pFound = 0;
        if (pTable)
        {
            const Entry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;
    Entry* pTable;
};

template <class K, class V>
class BSTHashMapBase
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return kTable.GetAtImpl(arKey, arValue); }
    bool Remove(const K& arKey);

    uint64_t uiUnknown00;
    BSTScatterTableBase<K, V> kTable;
};

// The target set of one event: BSTSet<BSTSmartPointer<BSScript::Object>> (table body at +8 of the set).
typedef BSTSmartPointer<BSScript::Object> ObjectPtr;
struct ObjectSetEntry
{
    ObjectPtr Key;
    ObjectPtr Value;
    ObjectSetEntry* pNext;
};
class ObjectSetTable
{
public:
    struct AlwaysMatchFunctor
    {
    };

    ~ObjectSetTable();
    bool ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey, AlwaysMatchFunctor& arFunctor);
    bool RemoveAt(const ObjectPtr& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey.pPtr, 0);
        AlwaysMatchFunctor kFunctor;
        return ConditionalRemoveAt(pTable, uiHash, arKey, kFunctor);
    }
    unsigned int QSize() const { return uiSize - uiFree; }

    unsigned int uiUnknown00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ObjectSetEntry* pTerminator;
    uint64_t uiAllocator;
    ObjectSetEntry* pTable;
};
class ObjectSet
{
public:
    bool Remove(const ObjectPtr& arObject) { return kTable.RemoveAt(arObject); }
    unsigned int QSize() const { return kTable.QSize(); }

    uint64_t uiUnknown00;
    ObjectSetTable kTable;
};

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(const ObjectPtr& arKey, const ObjectPtr& arValue);                                    // set entry killer
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(ObjectSetTable* apTable, void (*apFunction)(const ObjectPtr&, const ObjectPtr&), bool abFree);  // KillTable
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(ObjectSetTable* apThis, ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                   ObjectSetTable::AlwaysMatchFunctor& arFunctor);                                         // kernel ConditionalRemoveAt

inline ObjectSetTable::~ObjectSetTable() { BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(this, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); }
inline bool ObjectSetTable::ConditionalRemoveAt(ObjectSetEntry* apTable, unsigned int auiHash, const ObjectPtr& arKey,
                                                AlwaysMatchFunctor& arFunctor)
{
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(this, apTable, auiHash, arKey, arFunctor);
}

namespace
{
    class CustomEventTargets : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        ObjectSet Targets;   // 0x8
    };
}

typedef BSTHashMapBase<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventMap;
bool BSTHashMapBase_Remove_CustomEventTargets(EventMap* apThis, const BSFixedString& arKey);   // BSTHashMapBase::Remove

template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return BSTHashMapBase_Remove_CustomEventTargets(this, arKey); }

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class GameScript::Internal::CustomEventRelay, 56 bytes)
        class CustomEventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            EventMap EventsMap;
        };

        // src: PC_PDB_2019 0x141313dd0
        void CustomEventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            BSTSmartPointer<CustomEventTargets> pTargets;
            if (EventsMap.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->Targets.Remove(apDestObj);

                if (pTargets->Targets.QSize() == 0)
                    EventsMap.Remove(asEventName);
            }
        }
    }
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_RemoveRelay

// @f4 0x141314390  game/script/eventhandlers/BGSGameScriptCustomEventHandler.cpp:333
namespace ns_GameScript_Internal_CustomEventRelay_Load {
// Papyrus save game: reads a list of script names, each with the object type IDs
// that were bound to it, rebuilds a name -> type-set map and hands it to the caller.

class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct CachedString_BSFixedString_ctor {
    CachedString_BSFixedString_ctor();
    BSFixedString str;
};

class ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ErrorMessageCore_BSScript_ICachedErrorMessage_ctor();
    virtual void Unk00();
};

class ErrorMessage_BSScript_ICachedErrorMessage_dtor : public ErrorMessageCore_BSScript_ICachedErrorMessage_ctor {
public:
    ~ErrorMessage_BSScript_ICachedErrorMessage_dtor();
};

namespace BSScript {
namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ErrorMessage_BSScript_ICachedErrorMessage_dtor {
public:
    CachedErrorMessageImpl(T m) : message(m) {}
    virtual void Unk00();
    T message;                              // +0x08
    CachedString_BSFixedString_ctor cached;      // +0x10
};
}
}

extern "C" const char str_Failed_to_load_event_target_list_for_eve[];
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable[];

void BSScript_ICachedErrorMessage_ctor(void* self);
void BSScript_ICachedErrorMessage_dtor(void* self);

struct LambdaCapture {
    const uint64_t& objHandle;
    LambdaCapture(const uint64_t& h) : objHandle(h) {}
};

struct LambdaErrorBase {
    void* vtable;
    __forceinline LambdaErrorBase() { BSScript_ICachedErrorMessage_ctor(this); }
    __forceinline ~LambdaErrorBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct LambdaErrorHead : public LambdaErrorBase {
    const LambdaCapture* lambda;
    __forceinline LambdaErrorHead(const LambdaCapture& l)
    {
        vtable = (void*)BSScript_Internal_CachedErrorMessageImpl_lambda_a57a479d_vftable;
        lambda = &l;
    }
};

struct LambdaErrorMessage : public LambdaErrorHead {
    CachedString_BSFixedString_ctor cached;
    __forceinline LambdaErrorMessage(const LambdaCapture& l)
        : LambdaErrorHead(l)
    {}
};

class BSStorage {
public:
    virtual void V00();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual int Read(uint32_t size, void* out);
};

template <class T>
static inline bool ReadValue(BSStorage* stream, T& out)
{
    __declspec(align(8)) T value;
    int result = stream->Read(sizeof(T), &value);
    if (result == 0)
        out = value;
    return result == 0;
}

static inline void* HeapAllocate(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

static inline void HeapFree(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

__declspec(noalias) void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct ObjectTypeInfo;
void BSScript_Object_IncRef(ObjectTypeInfo* type);
int BSScript_Object_DecRef(ObjectTypeInfo* type);
void BSScript_Object_dtor(ObjectTypeInfo* type);

struct TypePtr {
    TypePtr() : ptr(0) {}
    TypePtr(const TypePtr& other) : ptr(other.ptr)
    {
        if (other.ptr)
            BSScript_Object_IncRef(other.ptr);
    }
    ~TypePtr()
    {
        ObjectTypeInfo* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            HeapFree(p);
        }
    }
    ObjectTypeInfo* ptr;
};

struct TypeEntry {
    TypePtr key;
    TypeEntry* next;                        // +0x08
};

extern char BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy[];
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* entry);

struct TypeSet_BSTScatterTableBase_ctor_Object {
    __declspec(noalias) TypeSet_BSTScatterTableBase_ctor_Object(uint32_t count);
    TypeSet_BSTScatterTableBase_ctor_Object() : capacity(0), free(0), good(0), sentinel((TypeEntry*)BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy), entries(0) {}
    ~TypeSet_BSTScatterTableBase_ctor_Object();
    void Swap(TypeSet_BSTScatterTableBase_ctor_Object& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        TypeEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        TypeEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    TypeEntry* sentinel;                    // +0x10
    uint64_t allocator;                     // +0x18
    TypeEntry* entries;                     // +0x20
};

__declspec(noalias) void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(TypeSet_BSTScatterTableBase_ctor_Object* set, void (*release)(void*), bool freeMemory);
void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(TypeSet_BSTScatterTableBase_ctor_Object* set)
#if defined(__clang__) && defined(_WIN32)
// Use the shared implementation so collision paths preserve ownership.
;
#else
{
    uint32_t oldCap = set->capacity;
    uint32_t newCap = oldCap ? (oldCap * 2) : 8;
    TypeEntry* oldEntries = set->entries;
    TypeEntry* newEntries = (TypeEntry*)HeapAllocate(sizeof(TypeEntry) * newCap);
    for (uint32_t i = 0; i < newCap; ++i)
        newEntries[i].next = 0;
    set->capacity = newCap;
    set->free = newCap;
    set->good = newCap;
    set->entries = newEntries;
    if (oldEntries) {
        for (uint32_t i = 0; i < oldCap; ++i) {
            if (oldEntries[i].next) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, oldEntries[i].key.ptr, 0);
                TypeEntry* e = &newEntries[h & (newCap - 1)];
                e->key.ptr = oldEntries[i].key.ptr;
                e->next = set->sentinel;
                --set->free;
            }
        }
        HeapFree(oldEntries);
    }
}
#endif

inline TypeSet_BSTScatterTableBase_ctor_Object::~TypeSet_BSTScatterTableBase_ctor_Object()
{
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(this, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
}

struct TypeSet {
    TypeSet(uint32_t count) : base(count) {}
    TypeSet() {}
    uint64_t header;
    TypeSet_BSTScatterTableBase_ctor_Object base;
};

struct TypeSetHolder {
    TypeSetHolder() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeSet set;                            // +0x08 (base at +0x10)
};

struct TypeSetPtr {
    TypeSetPtr(TypeSetHolder* p) : ptr(p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
    }
    ~TypeSetPtr()
    {
        TypeSetHolder* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->set.base.~TypeSet_BSTScatterTableBase_ctor_Object();
            HeapFree(p);
        }
    }
    TypeSetHolder* operator->() const { return ptr; }
    TypeSetHolder* ptr;
};

struct MapEntry;
extern char BSTScatterTableKernel_deadbeef_CustomEventTargets[];
void BSTScatterTableKernel_NoOpFunctor_CustomEventTargets(void* entry);

struct TypeMap_BSTScatterTableBase_ctor_CustomEventTargets {
    __declspec(noalias) TypeMap_BSTScatterTableBase_ctor_CustomEventTargets(uint32_t count);
    TypeMap_BSTScatterTableBase_ctor_CustomEventTargets() : capacity(0), free(0), good(0), sentinel((MapEntry*)BSTScatterTableKernel_deadbeef_CustomEventTargets), entries(0) {}
    ~TypeMap_BSTScatterTableBase_ctor_CustomEventTargets();
    void Swap(TypeMap_BSTScatterTableBase_ctor_CustomEventTargets& other)
    {
        uint32_t c = capacity; capacity = other.capacity; other.capacity = c;
        uint32_t f = free; free = other.free; other.free = f;
        uint32_t g = good; good = other.good; other.good = g;
        MapEntry* s = sentinel; sentinel = other.sentinel; other.sentinel = s;
        MapEntry* e = entries; entries = other.entries; other.entries = e;
    }
    uint32_t unk00;
    uint32_t capacity;                      // +0x04
    uint32_t free;                          // +0x08
    uint32_t good;                          // +0x0c
    MapEntry* sentinel;                     // +0x10
    uint64_t allocator;                     // +0x18
    MapEntry* entries;                      // +0x20
};

__declspec(noalias) void BSTScatterTableBase_KillTable_CustomEventTargets(TypeMap_BSTScatterTableBase_ctor_CustomEventTargets* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(TypeMap_BSTScatterTableBase_ctor_CustomEventTargets* map, MapEntry* entries, uint32_t hash, const CachedString_BSFixedString_ctor* key, const TypeSetPtr* value, bool* inserted)
#if defined(__clang__) && defined(_WIN32)
// Use the shared implementation so collision paths preserve ownership.
;
#else
{
    if (!entries)
        return false;
    uint32_t mask = map->capacity - 1;
    MapEntry* e = &entries[hash & mask];
    if (!e->next) {
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        if (value->ptr) _InterlockedIncrement(&value->ptr->refCount);
        e->next = map->sentinel;
        --map->free;
        return true;
    }
    MapEntry* p = e;
    do {
        if (p->key.data == key->str.data) {
            p->value.ptr = value->ptr;
            return true;
        }
        p = p->next;
    } while (p != map->sentinel);
    if (!map->free)
        return false;
    MapEntry* slot = 0;
    do {
        map->good = (map->good - 1) & mask;
        if (!entries[map->good].next)
            slot = &entries[map->good];
    } while (!slot);
    --map->free;
    uint32_t homeHash;
    BSCRC32_GenerateCRC_uint64(&homeHash, e->key.data, 0);
    MapEntry* home = &entries[homeHash & (map->capacity - 1)];
    if (e == home) {
        slot->key.data = key->str.data;
        slot->value.ptr = value->ptr;
        slot->next = e->next;
        e->next = slot;
    } else {
        MapEntry* prev = home;
        while (prev->next != e) prev = prev->next;
        memcpy_s(slot, sizeof(MapEntry), e, sizeof(MapEntry));
        prev->next = slot;
        e->key.data = key->str.data;
        e->value.ptr = value->ptr;
        e->next = map->sentinel;
    }
    return true;
}
#endif
__declspec(noalias) void BSTScatterTableBase_Rehash_CustomEventTargets(TypeMap_BSTScatterTableBase_ctor_CustomEventTargets* map);

inline TypeMap_BSTScatterTableBase_ctor_CustomEventTargets::~TypeMap_BSTScatterTableBase_ctor_CustomEventTargets()
{
    BSTScatterTableBase_KillTable_CustomEventTargets(this, BSTScatterTableKernel_NoOpFunctor_CustomEventTargets, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_BSTScatterTableBase_ctor_CustomEventTargets base;
};

struct CustomEventRelay {
    CustomEventRelay() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeMap EventsMap;                            // +0x08 (base at +0x10)
};

struct TypeMapPtr {
    void Assign(CustomEventRelay* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        CustomEventRelay* old = ptr;
        if (old != p) {
            ptr = p;
            p = old;
        }
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->EventsMap.base.~TypeMap_BSTScatterTableBase_ctor_CustomEventTargets();
            HeapFree(p);
        }
    }
    CustomEventRelay* ptr;
};

class StringTable;
bool BSScript_Internal_ReadableStringTable_ReadString(StringTable* strings, BSStorage* stream, CachedString_BSFixedString_ctor* name);

class IVMSaveLoadInterface {
public:
    virtual void V00(); virtual void SaveGame(); virtual void LoadGame(); virtual void MarkSaveInvalid();
    virtual void GetSaveGameVersion(); virtual void CleanupSave(); virtual void CleanupLoad(); virtual void DropAllRunningData();
    virtual void GetSaveHandleForObject(); virtual void SetSaveHandleForObject(); virtual void V0a();
    virtual bool GetTypeInfo(uint64_t typeID, TypePtr* out);
    virtual void GetSaveHandleForStruct(); virtual void SetSaveHandleForStruct(); virtual void GetStructBySaveHandle(); virtual void GetSaveHandleForArray();
    virtual void SetSaveHandleForArray(); virtual void GetArrayBySaveHandle(); virtual void GetStackByID(); virtual void V13();
    virtual void V14();
    virtual StringTable* GetStrings();
};

class IVirtualMachine {
public:
    virtual void V00(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid();
    virtual void ReloadType(); virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes(); virtual void V16(); virtual void V17();
    virtual void CreateStruct(); virtual void V19(); virtual void V1a(); virtual void BindNativeMethod();
    virtual void V1c(); virtual void V1d(); virtual void ForEachBoundObject(); virtual void FindBoundObject();
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void V25(); virtual void V26(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void V2d(); virtual void V2e(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent(); virtual void UnregisterForLogEvent(); virtual void RegisterForStatsEvent(); virtual void UnregisterForStatsEvent();
    virtual void V3c();
    virtual void PostError(const ErrorMessage_BSScript_ICachedErrorMessage_dtor& error, int severity);
};

bool GameScript_Internal_CustomEventRelay_Load(BSStorage* aStorage, IVMSaveLoadInterface* aSaveLoadInterface, IVirtualMachine* arVM, bool* arbDataValid, TypeMapPtr* arpNewRelay)
{
    uint32_t count = 0;
    bool ok = ReadValue(aStorage, count);
    TypeMap eventsMap(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (!ok)
            break;
        CachedString_BSFixedString_ctor seventName;
        uint32_t typeCount = 0;
        ok = BSScript_Internal_ReadableStringTable_ReadString(aSaveLoadInterface->GetStrings(), aStorage, &seventName) && ReadValue(aStorage, typeCount);
        TypeSet targetSet(typeCount);
        for (uint32_t j = 0; j < typeCount; ++j) {
            if (!ok)
                break;
            uint64_t uiobjHandle = 0;
            ok = ReadValue(aStorage, uiobjHandle);
            if (ok) {
                TypePtr ptarget;
                if (aSaveLoadInterface->GetTypeInfo(uiobjHandle, &ptarget)) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_uint64(&hash, ptarget.ptr, 0);
                    for (;;) {
                        TypeEntry* entries = targetSet.base.entries;
                        if (entries) {
                            uint32_t mask = targetSet.base.capacity - 1;
                            TypeEntry* e = &entries[hash & mask];
                            if (!e->next) {
                                new (&e->key) TypePtr(ptarget);
                                e->next = targetSet.base.sentinel;
                                --targetSet.base.free;
                                break;
                            }
                            TypeEntry* p = e;
                            do {
                                if (p->key.ptr == ptarget.ptr)
                                    goto found;
                                p = p->next;
                            } while (p != targetSet.base.sentinel);
                            TypeEntry* slot = 0;
                            if (targetSet.base.free) {
                                do {
                                    targetSet.base.good = (targetSet.base.good - 1) & mask;
                                    TypeEntry* c = &entries[targetSet.base.good];
                                    if (!c->next)
                                        slot = c;
                                } while (!slot);
                                --targetSet.base.free;
                                uint32_t homeHash;
                                BSCRC32_GenerateCRC_uint64(&homeHash, e->key.ptr, 0);
                                TypeEntry* home = &entries[homeHash & (targetSet.base.capacity - 1)];
                                if (e == home) {
                                    TypeEntry* next = e->next;
                                    new (&slot->key) TypePtr(ptarget);
                                    slot->next = next;
                                    e->next = slot;
                                } else {
                                    TypeEntry* prev = home;
                                    while (prev->next != e)
                                        prev = prev->next;
                                    memcpy_s(slot, sizeof(TypeEntry), e, sizeof(TypeEntry));
                                    prev->next = slot;
                                    new (&e->key) TypePtr(ptarget);
                                    e->next = targetSet.base.sentinel;
                                }
                                break;
                            }
                        }
                        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(&targetSet.base);
                    }
                found:;
                } else {
                    LambdaCapture cap(uiobjHandle);
                    { LambdaErrorMessage msg(cap); arVM->PostError(*reinterpret_cast<const ErrorMessage_BSScript_ICachedErrorMessage_dtor*>(&msg), 2); }
                    *arbDataValid = false;
                }
            }
        }
        if (ok) {
            if (targetSet.base.capacity != targetSet.base.free) {
                void* memory = HeapAllocate(sizeof(TypeSetHolder));
                TypeSetHolder* holder = memory ? new (memory) TypeSetHolder : 0;
                TypeSetPtr pnewTargetList(holder);
                targetSet.base.Swap(pnewTargetList->set.base);
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, seventName.str.data, 0);
                bool inserted;
                while (!BSTScatterTableKernel_SetAt_BGSGameScriptCustomEventHandler(&eventsMap.base, eventsMap.base.entries, hash, &seventName, &pnewTargetList, &inserted))
                    BSTScatterTableBase_Rehash_CustomEventTargets(&eventsMap.base);
            }
        } else {
            arVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Failed_to_load_event_target_list_for_eve), 2);
        }
    }
    if (ok && (eventsMap.base.capacity - eventsMap.base.free) != 0) {
        void* memory = HeapAllocate(sizeof(CustomEventRelay));
        CustomEventRelay* holder = memory ? new (memory) CustomEventRelay : 0;
        arpNewRelay->Assign(holder);
        eventsMap.base.Swap(arpNewRelay->ptr->EventsMap.base);
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_CustomEventRelay_Load

// @f4 0x141319d70  bsscript/bsscripttypetraits.h:182
namespace ns_BSScript_TypeTraits_BSScript_Variable_CreateVarFromValue {
template <class T> inline void Swap_(T& a, T& b) { T t = a; a = b; b = t; }

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        enum RawType { kNone = 0, kVar = 6 };
        TypeInfo() { qwValue = 0; eRawType = kNone; }
        TypeInfo(RawType t) { qwValue = 0; eRawType = t; }
        RawType GetRawType() const;
        union {
            RawType eRawType;
            unsigned __int64 qwValue;
        };
    };

    class Variable
    {
    public:
        Variable() : VarType(), uiValue(0) {}
        Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
        Variable(Variable&& r) : VarType(), uiValue(0) { Swap_(r.VarType, VarType); Swap_(r.uiValue, uiValue); }
        ~Variable() { Cleanup(); }
        void FromVar(const Variable& r);
        const TypeInfo& GetType() const { return VarType; }
    private:
        void Cleanup();
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    template <class T> struct TypeTraits
    {
        static Variable CreateVarFromValue(Variable aValue, IVirtualMachine& arVM);
    };
}


// src: PC_PDB_2019 0x141319d70
BSScript::Variable BSScript::TypeTraits<BSScript::Variable>::CreateVarFromValue(BSScript::Variable aValue, BSScript::IVirtualMachine& arVM)
{
    if (aValue.GetType().GetRawType() == TypeInfo::kVar)
        return aValue;
    Variable kretVal((TypeInfo(TypeInfo::kVar)));
    kretVal.FromVar(aValue);
    return kretVal;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Variable_CreateVarFromValue
