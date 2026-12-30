#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x140003110
inline void operator delete(void* apPtr)
{
	MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142735af0 (function and parameter names)
// src: PDB 1.10.155 (class, member and method names; layouts of the stand-in types)

namespace BSCRC32
{
void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

enum MEM_CONTEXT
{
	MC_SCRIPT_VM = 0x12
};

// src: PDB 1.10.155 (class AutoMemContext: the constructor, the destructor, Enter, Leave and iOldMemContext; the PDB leaves Enter's last three parameters unnamed)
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

private:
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

// src: PDB 1.10.155 (BSTSmartPointerIntrusiveRefCount<T>: Acquire and Release)
template <class TMapType>
struct BSTSmartPointerIntrusiveRefCount
{
	static TMapType* Acquire(TMapType* apPtr)
	{
		if (apPtr)
			_InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
		return apPtr;
	}
	static void Release(TMapType* apPtr)
	{
		if (apPtr && _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
			delete apPtr;
	}
};

// src: PDB 1.10.155 (class template BSTSmartPointer<T, RefCountPolicy>, member pPtr, constructors, destructor, GetPtr)
template <class TMapType, template <class> class TMapRefCountPolicy>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	BSTSmartPointer(TMapType* apPtr) : pPtr(TMapRefCountPolicy<TMapType>::Acquire(apPtr)) {}
	BSTSmartPointer(const BSTSmartPointer& arPtr) : pPtr(TMapRefCountPolicy<TMapType>::Acquire(arPtr.pPtr)) {}
	~BSTSmartPointer() { TMapRefCountPolicy<TMapType>::Release(pPtr); }

	const BSTSmartPointer& operator=(TMapType* apPtr);
	const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
	{
		if (arPtr.pPtr != pPtr)
		{
			TMapType* pOldPtr = pPtr;
			pPtr = TMapRefCountPolicy<TMapType>::Acquire(arPtr.pPtr);
			TMapRefCountPolicy<TMapType>::Release(pOldPtr);
		}
		return *this;
	}
	TMapType* GetPtr() const { return pPtr; }
	TMapType* operator->() const { return pPtr; }
	operator bool() const { return pPtr != 0; }

	TMapType* pPtr;
};


// src: PDB 1.10.155 (BSTScatterTableDefaultHashPolicy<TKey>: Hash)
template <class TMapKey>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int Hash(const TMapKey& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, arKey, 0);
		return uiHash;
	}
};

// src: PDB 1.10.155 (BSTScatterTableEntry<TKey, TValue, TStorage>, size 0x18 for this instantiation)
template <class TMapKey, class TMapValue, class TMapStorage>
struct BSTScatterTableEntry
{
	TMapKey first;
	TMapValue second;
	BSTScatterTableEntry* next;
};


// src: PDB 1.10.155 (BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy, TAllocator, 8>)
template <class TMapKey, class TMapValue, class TMapStorage, class TMapHashPolicy, class TMapAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
	typedef TMapKey Key;
	typedef TMapValue Value;
	typedef BSTScatterTableEntry<TMapKey, TMapValue, TMapStorage> Entry;
	typedef TMapHashPolicy HashPolicy;
	typedef TMapAllocator AllocatorType;
	enum { MinSize = uiMinSize };
};

// src: PDB 1.10.155 (BSTScatterTableKernel<TTraits>: uiSize, pTerminator and pTable at their offsets)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicy
{
public:
	typedef typename TTraits::Key Key;
	typedef typename TTraits::Value Value;
	typedef typename TTraits::Entry Entry;

	struct AlwaysMatchFunctor
	{
		bool operator()(const Entry& arEntry) const { return true; }
	};
	struct NoOpPreviousValueFunctor
	{
		void operator()(const Value& arValue) const {}
	};
	static void NoOpFunctor(const Key& arKey, const Value& arValue);

	bool GetAt(Entry* apTable, unsigned int auiHashValue, const Key& arKey, Value& arValue) const
	{
		Entry* pFound = 0;
		if (apTable)
		{
			Entry* pEntry = apTable + (auiHashValue & (uiSize - 1));
			if (pEntry && pEntry->next)
			{
				do
				{
					if (pEntry->first == arKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->next;
				} while (pEntry && pEntry != pTerminator);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->second;
		return bFound;
	}
	unsigned int GetSize() const { return uiSize - uiFreeCount; }

	template <class TMapFunctor>
	bool ConditionalRemoveAt(Entry* apTable, unsigned int auiHashValue, const Key& arKey, TMapFunctor& arFunctor);

	unsigned int uiSize;
	unsigned int uiFreeCount;
	unsigned int unknown00c;
	Entry* pTerminator;
	void* unknown018;
	Entry* pTable;
};

// src: PDB 1.10.155 (BSTScatterTableBase<TTraits>: GetAtImpl, RemoveImpl and the destructor's KillTable)
template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
	typedef typename TTraits::Key Key;
	typedef typename TTraits::Value Value;
	typedef typename TTraits::Entry Entry;
	typedef typename TTraits::HashPolicy HashPolicy;

	~BSTScatterTableBase()
	{
		KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, true);
	}
	bool GetAtImpl(const Key& arKey, Value& arValue) const
	{
		return BSTScatterTableKernel<TTraits>::GetAt(this->pTable, this->Hash(arKey), arKey, arValue);
	}
	void RemoveImpl(const Key& arKey)
	{
		typename BSTScatterTableKernel<TTraits>::AlwaysMatchFunctor functor;
		BSTScatterTableKernel<TTraits>::ConditionalRemoveAt(this->pTable, HashPolicy::Hash(arKey), arKey, functor);
	}

private:
	template <class TMapFunctor>
	void KillTable(TMapFunctor& arFunctor, bool abFree);
};

// src: PDB 1.10.155 (BSTDefaultScatterTable<TKey, TValue>)
template <class TMapKey, class TMapValue>
class BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TMapKey>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

// src: PDB 1.10.155 (BSTHashMap<TKey, TValue, BSTDefaultScatterTable>, size 0x30)
template <class TMapKey, class TMapValue, template <class, class> class TMapTable>
class BSTHashMap
{
public:
	bool GetAt(const TMapKey& arKey, TMapValue& arValue) const
	{
		return table.GetAtImpl(arKey, arValue);
	}
	void Remove(const TMapKey& arKey)
	{
		table.RemoveImpl(arKey);
	}
	unsigned int GetSize() const
	{
		return table.GetSize();
	}

	uint64_t unknown000;
	TMapTable<TMapKey, TMapValue> table;
};

// src: PDB 1.10.155 (BSTSet<TKey, THashPolicy>, size 0x30)
template <class TSetKey, class TSetHashPolicy>
class BSTSet
{
public:
	uint8_t unknown000[0x30];
};

namespace BSScript
{
class Object;

namespace Internal
{
// src: PDB 1.10.155 (class EventRelay::TargetList, size 0x38)
class EventRelay : public BSIntrusiveRefCounted
{
public:
	class TargetList : public BSIntrusiveRefCounted
	{
	public:
		BSTSet<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> > > kTargets;
	};

	void RemoveRelay(const BSFixedString& asEventName, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);
	bool QHasRelays() const { return kEvents.GetSize() != 0; }

	BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEvents;
};

// src: PDB 1.10.155 (class VirtualMachine, size 0xc080; kEventRelayLock at 0xbfb0, kEventRelays at 0xbfb8)
class VirtualMachine
{
public:
	virtual void RemoveEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apDestObj);

	uint8_t unknown008[0xbfb0 - 8];
	BSSpinLock kEventRelayLock;
	BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;
	uint8_t unknownBFE8[0xc080 - 0xbfe8];
};
}
}

// src: PC_PDB_2019 0x142735af0
void BSScript::Internal::VirtualMachine::RemoveEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apDestObj)
{
	unsigned __int64 hSourceObject = ahSourceObject; // Q14: a copy of the source object handle, kept for the bytes (the PDB lists no such local); 430 B with it, 442 B without
	AutoMemContext context(MC_SCRIPT_VM, true, __FILE__, __LINE__);
	BSAutoLock<BSSpinLock> guard(kEventRelayLock);
	BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> spRelay;
	if (kEventRelays.GetAt(hSourceObject, spRelay) && spRelay)
	{
		spRelay->RemoveRelay(asEventName, apDestObj);
		if (!spRelay->QHasRelays())
			kEventRelays.Remove(ahSourceObject);
	}
}
