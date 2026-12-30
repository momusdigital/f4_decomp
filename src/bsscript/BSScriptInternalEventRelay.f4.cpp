// Functions of bsscript/BSScriptInternalEventRelay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/FixedLengthMemoryManagementPol.h"

// @f4 0x142795030  bsscript/BSScriptInternalEventRelay.cpp:192
namespace ns_BSScript_Internal_EventRelay_AddRelay {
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
		if (pPtr != apRHS)
		{
			if (apRHS)
				RefManager::Acquire(apRHS);
			T* pOld = pPtr;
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

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor)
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

namespace BSScript
{
	namespace Internal
	{
		// src: PC_PDB_2019 (the event relay of the script virtual machine)
		class EventRelay : public BSIntrusiveRefCounted
		{
		public:
			class TargetList;

			void AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj);

			BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>, BSTDefaultScatterTable> kEvents;   // 0x08
		};

		// The objects a relayed event is sent to.
		// src: PC_PDB_2019
		class EventRelay::TargetList : public BSIntrusiveRefCounted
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

// src: PC_PDB_2019 0x142795030
void BSScript::Internal::EventRelay::AddRelay(const BSFixedString& asEventName, const ObjectPtr& apDestObj)
{
	BSTSmartPointer<TargetList> plist;
	if (!kEvents.kTable.GetAt(asEventName, plist) || !plist)
	{
		plist = new TargetList;
		kEvents.kTable.Insert(asEventName, plist);
	}
	plist->AddTarget(apDestObj);
}
}   // namespace ns_BSScript_Internal_EventRelay_AddRelay

// @f4 0x142795220  bsscript/BSScriptInternalEventRelay.cpp:207
namespace ns_BSScript_Internal_EventRelay_RemoveRelay {
// BSScript::Internal::EventRelay::RemoveRelay: stand-in layouts of the scatter table, the object set and the
// smart pointer it uses, then the function itself.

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

// One event's destinations, and the relay that keeps them per event name.
namespace BSScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay, 56 bytes)
        class EventRelay : public BSIntrusiveRefCounted
        {
        public:
            void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj);

            class TargetList;
            BSTHashMapBase<BSFixedString, BSTSmartPointer<TargetList> > kEvents;   // 0x8
        };

        // src: PC_PDB_2019 (class BSScript::Internal::EventRelay::TargetList, 56 bytes)
        class EventRelay::TargetList : public BSIntrusiveRefCounted
        {
        public:
            static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

            ObjectSet kTargets;   // 0x8
        };
    }
}

typedef BSTSmartPointer<BSScript::Internal::EventRelay::TargetList> TargetListPtr;
typedef BSTHashMapBase<BSFixedString, TargetListPtr> EventMap;
bool BSTHashMapBase_Remove_TargetList(EventMap* apThis, const BSFixedString& arKey);   // the map's own Remove
template <>
inline bool EventMap::Remove(const BSFixedString& arKey) { return BSTHashMapBase_Remove_TargetList(this, arKey); }

namespace BSScript
{
    namespace Internal
    {
        // Looks up the destination list of an event, takes the destination object out of it, and drops the event
        // again once its list is empty.
        // src: PC_PDB_2019 0x142795220
        void EventRelay::RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<BSScript::Object>& apDestObj)
        {
            TargetListPtr pTargets;
            if (kEvents.GetAt(asEventName, pTargets) && pTargets)
            {
                pTargets->kTargets.Remove(apDestObj);

                if (pTargets->kTargets.QSize() == 0)
                    kEvents.Remove(asEventName);
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_EventRelay_RemoveRelay

// @f4 0x142795800  bsscript/BSScriptInternalEventRelay.cpp:389
namespace ns_BSScript_Internal_EventRelay_Load {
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

extern "C" const char str_Object_save_handle_0x_016I64X_doesn_t_ex_2[];
extern "C" const char str_Failed_to_load_event_target_list_for_eve[];
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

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
extern char BSTScatterTableKernel_deadbeef_TargetList[];
void BSTScatterTableKernel_NoOpFunctor_TargetList(void* entry);

struct TypeMap_BSTScatterTableBase_ctor_EventRelay {
    __declspec(noalias) TypeMap_BSTScatterTableBase_ctor_EventRelay(uint32_t count);
    TypeMap_BSTScatterTableBase_ctor_EventRelay() : capacity(0), free(0), good(0), sentinel((MapEntry*)BSTScatterTableKernel_deadbeef_TargetList), entries(0) {}
    ~TypeMap_BSTScatterTableBase_ctor_EventRelay();
    void Swap(TypeMap_BSTScatterTableBase_ctor_EventRelay& other)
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

__declspec(noalias) void BSTScatterTableBase_KillTable_TargetList(TypeMap_BSTScatterTableBase_ctor_EventRelay* map, void (*release)(void*), bool freeMemory);
struct MapEntry {
    BSFixedString key;
    TypeSetPtr value;
    MapEntry* next;
};
bool BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(TypeMap_BSTScatterTableBase_ctor_EventRelay* map, MapEntry* entries, uint32_t hash, const CachedString_BSFixedString_ctor* key, const TypeSetPtr* value, bool* inserted)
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
__declspec(noalias) void BSTScatterTableBase_Rehash_TargetList(TypeMap_BSTScatterTableBase_ctor_EventRelay* map);

inline TypeMap_BSTScatterTableBase_ctor_EventRelay::~TypeMap_BSTScatterTableBase_ctor_EventRelay()
{
    BSTScatterTableBase_KillTable_TargetList(this, BSTScatterTableKernel_NoOpFunctor_TargetList, true);
}

struct TypeMap {
    TypeMap(uint32_t count) : base(count) {}
    TypeMap() {}
    uint64_t header;
    TypeMap_BSTScatterTableBase_ctor_EventRelay base;
};

struct EventRelay {
    EventRelay() : refCount(0) {}
    long refCount;
    uint32_t pad04;
    TypeMap kEvents;                            // +0x08 (base at +0x10)
};

struct TypeMapPtr {
    void Assign(EventRelay* p)
    {
        if (p)
            _InterlockedIncrement(&p->refCount);
        EventRelay* old = ptr;
        if (old != p) {
            ptr = p;
            p = old;
        }
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->kEvents.base.~TypeMap_BSTScatterTableBase_ctor_EventRelay();
            HeapFree(p);
        }
    }
    EventRelay* ptr;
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
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual void V2c(); virtual void V2d(); virtual void V2e(); virtual void V2f();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33();
    virtual void V34(); virtual void V35(); virtual void V36(); virtual void V37();
    virtual void V38(); virtual void V39(); virtual void V3a(); virtual void V3b();
    virtual void V3c();
    virtual void PostError(const ErrorMessage_BSScript_ICachedErrorMessage_dtor& error, int severity);
};

bool BSScript_Internal_EventRelay_Load(BSStorage* akStorage, IVMSaveLoadInterface* akSaveLoadInterface, IVirtualMachine* arkVM, bool* arbDataValid, TypeMapPtr* arkNewRelay)
{
    uint32_t count = 0;
    bool ok = ReadValue(akStorage, count);
    TypeMap kevents(count);
    for (uint32_t i = 0; i < count; ++i) {
        if (!ok)
            break;
        CachedString_BSFixedString_ctor seventName;
        uint32_t typeCount = 0;
        ok = BSScript_Internal_ReadableStringTable_ReadString(akSaveLoadInterface->GetStrings(), akStorage, &seventName) && ReadValue(akStorage, typeCount);
        TypeSet ktargetSet(typeCount);
        uint32_t j = 0; uint32_t* apJ[1] = { &j }; for (; *apJ[0] < typeCount; ++(*apJ[0])) {
            if (!ok)
                break;
            uint64_t typeID = 0;
            ok = ReadValue(akStorage, typeID);
            if (ok) {
                TypePtr ptarget;
                if (akSaveLoadInterface->GetTypeInfo(typeID, &ptarget)) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_uint64(&hash, ptarget.ptr, 0);
                    for (;;) {
                        TypeEntry* entries = ktargetSet.base.entries;
                        if (entries) {
                            uint32_t mask = ktargetSet.base.capacity - 1;
                            TypeEntry* e = &entries[hash & mask];
                            if (!e->next) {
                                new (&e->key) TypePtr(ptarget);
                                e->next = ktargetSet.base.sentinel;
                                --ktargetSet.base.free;
                                break;
                            }
                            TypeEntry* p = e;
                            do {
                                if (p->key.ptr == ptarget.ptr)
                                    goto found;
                                p = p->next;
                            } while (p != ktargetSet.base.sentinel);
                            TypeEntry* slot = 0;
                            if (ktargetSet.base.free) {
                                do {
                                    ktargetSet.base.good = (ktargetSet.base.good - 1) & mask;
                                    TypeEntry* c = &entries[ktargetSet.base.good];
                                    if (!c->next)
                                        slot = c;
                                } while (!slot);
                                --ktargetSet.base.free;
                                uint32_t homeHash;
                                BSCRC32_GenerateCRC_uint64(&homeHash, e->key.ptr, 0);
                                TypeEntry* home = &entries[homeHash & (ktargetSet.base.capacity - 1)];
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
                                    e->next = ktargetSet.base.sentinel;
                                }
                                break;
                            }
                        }
                        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(&ktargetSet.base);
                    }
                found:;
                } else {
                    char sbuffer[0x400];
                    BSsprintf_char_uint64(sbuffer, 0x400, str_Object_save_handle_0x_016I64X_doesn_t_ex_2, typeID);
                    arkVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(sbuffer), 2);
                    *arbDataValid = false;
                }
            }
        }
        if (ok) {
            if (ktargetSet.base.capacity != ktargetSet.base.free) {
                void* memory = HeapAllocate(sizeof(TypeSetHolder));
                TypeSetHolder* holder = memory ? new (memory) TypeSetHolder : 0;
                TypeSetPtr knewTargetList(holder);
                ktargetSet.base.Swap(knewTargetList->set.base);
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, seventName.str.data, 0);
                bool inserted;
                while (!BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(&kevents.base, kevents.base.entries, hash, &seventName, &knewTargetList, &inserted))
                    BSTScatterTableBase_Rehash_TargetList(&kevents.base);
            }
        } else {
            arkVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Failed_to_load_event_target_list_for_eve), 2);
        }
    }
    if (ok && (kevents.base.capacity - kevents.base.free) != 0) {
        void* memory = HeapAllocate(sizeof(EventRelay));
        EventRelay* holder = memory ? new (memory) EventRelay : 0;
        arkNewRelay->Assign(holder);
        kevents.base.Swap(arkNewRelay->ptr->kEvents.base);
    }
    return ok;
}
}   // namespace ns_BSScript_Internal_EventRelay_Load

// @f4 0x1427962a0  bsscript/BSScriptInternalEventRelay.cpp:108
namespace ns_BSScript_Internal_FindTypeForFunctionDefinition {
// The reference count shared by the engine's intrusively counted classes.
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) { return *this = rhs.pPtr; }
    BSTSmartPointer& operator=(T* object)
    {
        T* old = pPtr;
        if (object != old) {
            if (object)
                RefManager::Acquire(object);
            pPtr = object;
            if (old)
                RefManager::Release(old);
        }
        return *this;
    }
    void Reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefManager::Release(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript {

// src: PC_PDB_2019 (vtable, then BSIntrusiveRefCounted at 8)
class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

// src: PC_PDB_2019 (vtable, BSIntrusiveRefCounted at 8, name, parent type)
class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();

    ObjectTypeInfo* GetParent() const { return pParentTypeInfo; }
    bool GetStateFunction(const BSFixedString& asStateName, const BSFixedString& asFunctionName,
                          BSTSmartPointer<IFunction>& arFunction, bool abAllowParentStates) const;

    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
};

}  // namespace BSScript

extern const BSFixedString sEmptyStateNameC_BSScriptInternalEventRelay;   // the empty state's name

namespace BSScript {
namespace Internal {
namespace {

// Finds the type in apSourceType's ancestry, topmost first, that defines asFunctionName.
// src: PC_PDB_2019 0x1427962a0
bool FindTypeForFunctionDefinition(const BSTSmartPointer<ObjectTypeInfo>& apSourceType, const BSFixedString& asFunctionName,
                                   BSTSmartPointer<ObjectTypeInfo>& arOutType)
{
    bool found = false;
    arOutType.Reset();
    if (apSourceType) {
        BSTSmartPointer<ObjectTypeInfo> pparentType;
        pparentType = apSourceType->GetParent();
        if (pparentType && FindTypeForFunctionDefinition(pparentType, asFunctionName, arOutType)) {
            found = true;
        } else {
            BSTSmartPointer<IFunction> pdummy;
            found = apSourceType->GetStateFunction(sEmptyStateNameC_BSScriptInternalEventRelay, asFunctionName, pdummy, true);
            if (found)
                arOutType = apSourceType;
        }
    }
    return found;
}

}  // namespace
}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_FindTypeForFunctionDefinition

// @f4 0x142796b60  bsscript/BSScriptInternalEventRelay.cpp:469
namespace ns_BSScriptInternalEventRelay_lambda_3a5d9d4f_operator_call {
// src: modding community (the engine's pooled string handle)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* QString() const;

    void* pData;
};

// A string in a fixed buffer of N characters.  src: PC_PDB_2019 (BSStringT<char,1024,FixedLengthMemoryManagementPol>)
template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }

    int SPrintF(const char* format, ...);
    const T* QString() const { return pString ? pString : ""; }

private:
    T fixedBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T> class BSTSmartPointer;

namespace BSScript {

class Object {
public:
    void CastToString(char* buffer, uint32_t bufferSize, bool quoteStrings) const;
};

// src: modding community (vtable order: ConvertHandleToString is slot 15)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& name) const = 0;
};

// src: modding community (vtable order: GetObjectHandlePolicy is slot 52); the earlier slots are not modelled yet
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Unknown0C();
    virtual void Unknown0D();
    virtual void Unknown0E();
    virtual void Unknown0F();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown1A();
    virtual void Unknown1B();
    virtual void Unknown1C();
    virtual void Unknown1D();
    virtual void Unknown1E();
    virtual void Unknown1F();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown2A();
    virtual void Unknown2B();
    virtual void Unknown2C();
    virtual void Unknown2D();
    virtual void Unknown2E();
    virtual void Unknown2F();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
};

}  // namespace BSScript

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
};

// The lambda in BSScript/BSScriptInternalEventRelay.cpp that describes one registration: what it captures, in order.
class lambda_3a5d9d4ffdb182da59eac70a88bd4d9a {
public:
    void operator()(BSFixedString& arMessage) const;

private:
    const char* pPrefix;
    uint64_t aEventSource;
    const BSTSmartPointer<BSScript::Object>& spobject;
    const BSFixedString& aEventName;
    BSScript::IVirtualMachine& arVM;
};

// src: PC_PDB_2019 0x142796b60
void lambda_3a5d9d4ffdb182da59eac70a88bd4d9a::operator()(BSFixedString& arMessage) const
{
    char buffer[1024];
    spobject.pPtr->CastToString(buffer, 1024, false);

    BSFixedString objectName;
    arVM.GetObjectHandlePolicy().ConvertHandleToString(aEventSource, objectName);

    BSStringT<char, 1024, FixedLengthMemoryManagementPol> sourceObjString;
    sourceObjString.SPrintF("%s%s registered for %s from %s", pPrefix, buffer, aEventName.QString(), objectName.QString());
    arMessage = sourceObjString.QString();
}
}   // namespace ns_BSScriptInternalEventRelay_lambda_3a5d9d4f_operator_call

// @f4 0x142796f30  bscore/BSTScatterTable.h:1200
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_TargetList {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 (BSFixedString: the pooled string entry; assignment bound in the symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTSetKeyValuePolicy
{
    Key key;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct AlwaysMatchFunctor
    {
    };

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    template <class Functor>
    bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& akKey, Functor& aFunctor);

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

    bool RemoveImpl(const Key& akKey)
    {
        typename Kernel::AlwaysMatchFunctor kMatch;
        return Kernel::ConditionalRemoveAt(pTable, (*this)(akKey), akKey, kMatch);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    pEntry->key = pNext->key;
                    pEntry->value = pNext->value;
                    pEntry->pNext = pNext->pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    template <class Functor>
    void ConditionalRemoveImpl(Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
class Object;
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// src: PC_PDB_2019 (a set of object pointers: BSTSetKeyValuePolicy entries)
typedef BSTScatterTableBase<BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> >, 8> > ObjectSet;

namespace BSScript
{
namespace Internal
{
namespace EventRelay
{
// src: PC_PDB_2019 (TargetList: a reference count, then the set of target objects at +0x10)
class TargetList
{
public:
    bool IsEmpty() const { return kObjects.QSize() == 0; }

    long uiRefCount;        // 0x00
    unsigned int uiPad04;   // 0x04
    void* pPad08;           // 0x08
    ObjectSet kObjects;     // 0x10
};

typedef BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> TargetListPtr;

// src: PC_PDB_2019 (RemoveObjectFunctor: pTargetObj at +0)
class RemoveObjectFunctor
{
public:
    BSContainer::ForEachResult operator()(const BSFixedString&, TargetListPtr& aspTargets, bool& abshouldDelete) const
    {
        abshouldDelete = !aspTargets;
        if (!abshouldDelete)
        {
            aspTargets->kObjects.RemoveImpl(pTargetObj);
            abshouldDelete = aspTargets->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    ObjectPtr pTargetObj;
};
}
}
}

typedef BSTScatterTableTraits<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Internal::EventRelay::TargetListPtr, BSTScatterTableDefaultKVStorage> >, 8>
    TargetTableTraits;

// src: PC_PDB_2019 0x142796f30
template void BSTScatterTableBase<TargetTableTraits>::ConditionalRemoveImpl<BSScript::Internal::EventRelay::RemoveObjectFunctor>(
    BSScript::Internal::EventRelay::RemoveObjectFunctor& aFunctor);
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_TargetList
