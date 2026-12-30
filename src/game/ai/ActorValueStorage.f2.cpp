// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"

// @f4 0x140e25840  game/ai/ActorValueStorage.cpp:57
bool Modifiers_operator_eq(const float* first, const float* arThat)
{
    bool equal = true;
    for (uint32_t index = 0; index < 3 && equal; ++index)
        equal = (first[index] == arThat[index]);
    return equal;
}

// @f4 0x140e258a0  game/ai/ActorValueStorage.cpp:79
// Reasoned: whether all three components are zero.
struct Modifiers_GetAllZero_Vector
{
    bool Modifiers_GetAllZero() const;
    float v[3];
};

bool Modifiers_GetAllZero_Vector::Modifiers_GetAllZero() const
{
    bool zero = true;
    const float* p = v;
    for (uint32_t i = 0; i < 3; ++i, ++p)
    {
        if (!zero)
            break;
        zero = *p == 0.0f;
    }
    return zero;
}

// @f4 0x140e264c0  game/ai/ActorValueStorage.cpp:400

// Takes a read lock on a lock and drops it again when the guard goes out of scope.
class BSReadLockGuard
{
public:
	BSReadLockGuard(BSReadWriteLock* apLock) : pLock(apLock)
	{
		pLock->LockForRead();
	}

	~BSReadLockGuard()
	{
		if (pLock)
			pLock->UnlockRead();
	}

private:
	BSReadWriteLock* pLock;
};

// A key with the value the storage holds for it.
template <class T1, class T2>
struct BSTTuple
{
	bool operator==(const BSTTuple<T1, T2>& arRhs) const
	{
		return first == arRhs.first && second == arRhs.second;
	}

	T1 first;
	T2 second;
};

template <class T, class Allocator>
class BSTArray
{
public:
	T& operator[](uint32_t auiIndex) const
	{
		return static_cast<T*>(allocator.data)[auiIndex];
	}

	Allocator allocator;   // 0x00: the block and its capacity
	BSTArrayBase base;     // 0x10: the element count
};

// The three floats a timed value carries.
struct Modifiers
{
	bool operator==(const Modifiers& arRhs) const
	{
		bool bSame = true;
		for (uint32_t i = 0; i < 3 && bSame; ++i)
			bSame = fValue[i] == arRhs.fValue[i];
		return bSame;
	}

	float fValue[3];
};

// One actor's stored values, keyed by actor value.
class ActorValueStorage
{
public:
	typedef BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator> BaseValueArray;
	typedef BSTArray<BSTTuple<uint32_t, Modifiers>, BSTArrayHeapAllocator> ModifierArray;

	bool Compare(const ActorValueStorage& arSource) const;

	BaseValueArray BaseValuesA;             // 0x00
	ModifierArray ModifiersA;               // 0x18
	mutable BSReadWriteLock AVLock;         // 0x30
};

// src: PC_PDB_2019 0x140e264c0
bool ActorValueStorage::Compare(const ActorValueStorage& arSource) const
{
	// The storage keeps its arrays under the lock, so hold it for the whole walk.
	BSReadLockGuard kGuard(&AVLock);

	// bSame holds "every key and value matched so far"; the caller is told whether
	// anything differs, so the answer is its negation.
	bool bSame;
	if (arSource.BaseValuesA.base.size != BaseValuesA.base.size
		|| arSource.ModifiersA.base.size != ModifiersA.base.size)
	{
		bSame = false;
	}
	else
	{
		bSame = true;
		for (uint32_t i = 0; i < BaseValuesA.base.size && bSame; ++i)
			bSame = BaseValuesA[i] == arSource.BaseValuesA[i];

		if (bSame)
		{
			for (uint32_t j = 0; j < ModifiersA.base.size && bSame; ++j)
				bSame = ModifiersA[j] == arSource.ModifiersA[j];
		}
	}

	return !bSame;
}
