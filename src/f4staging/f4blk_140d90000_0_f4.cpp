// src/f4staging/f4blk_140d90000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140d904b0
namespace f4m_140d904b0 {
class Actor;
class AIProcess;
class TESPackage;
class HandleManager;

// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>: the read-lock policy of the scoped guard).
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PC_PDB_2019 (class BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count).
class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PC_PDB_2019 (class NiPointer<T>: the intrusive smart pointer).
template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

// src: PC_PDB_2019 (class BSUntypedPointerHandle<21,5>, 4 bytes)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

// src: PC_PDB_2019 (class BSPointerHandle<T,BSUntypedPointerHandle<21,5> >, 4 bytes)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	Handle hUntyped;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer, const handle form)
typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

// the handle manager's entry table (not bound in the shared map yet)
extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// src: PC_PDB_2019 (class BSTArray<T,BSTArrayHeapAllocator>, 0x18 bytes)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t QSize() const { return size; }
	T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (class ExtraFollower: the actors following this reference)
class ExtraFollower : public BSExtraData
{
public:
	struct FollowerInfo
	{
		BSPointerHandle<Actor> hActor;
		float fFollowDistance;
	};

	BSTArray<FollowerInfo> FollowerArray;
};

// src: PC_PDB_2019 (class BSIntrusiveRefCounted, 4 bytes: the reference count)
class BSIntrusiveRefCounted
{
public:
	volatile uint32_t uiRefCount;
};

// src: PC_PDB_2019 (class BaseExtraList, 0x18 bytes)
class BaseExtraList
{
public:
	BSExtraData* pHead;
	BSExtraData** ppTail;
	uint8_t* pPresence;
};

// src: PC_PDB_2019 (class ExtraDataList, 0x28 bytes: ExtraData at 8, ExtraRWLock at 0x20)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
	BaseExtraList ExtraData;
	mutable BSReadWriteLock ExtraRWLock;
};

BSExtraData* GetFollowerExtraData(const ExtraDataList* apList);

// src: PC_PDB_2019 (struct PACKAGE_DATA: the package flags, then its type)
struct PACKAGE_DATA
{
	uint32_t iPackFlags;
	int8_t cPackType;
};

enum
{
	PACKAGE_TYPE_ACCOMPANY = 7
};

// src: PC_PDB_2019 (class TESPackage: Data at 0x20)
class TESPackage : public TESForm
{
public:
	PACKAGE_DATA Data;
};

// src: PC_PDB_2019 (class AIProcess)
class AIProcess
{
public:
	void SetProcedureIndexRunning(int aiIndex);
};

// AIProcess::GetPackageThatIsRunning (PC_PDB_2019 name; not bound in the shared map yet)
TESPackage* FUN_140e2a710(AIProcess* apProcess);

// src: PC_PDB_2019 (class TESObjectREFR, 0x110 bytes: base BSHandleRefObject at 0x20, pExtraList at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	uint8_t pad_0030[0xD0];
	ExtraDataList* pExtraList;
	uint8_t pad_0108[0x8];
};

// src: PC_PDB_2019 (class Actor, 0x490 bytes; the fields this function uses)
class Actor : public TESObjectREFR
{
public:
	void AlertAccompanyToPackageChange();

	uint8_t pad_0110[0x1C0];
	uint32_t m_uFlags;
	float fUpdateTargetTimer;
	NiPoint3 EditorLocCoord;
	NiPoint3 EditorLocRot;
	TESForm* pEditorLocForm;
	void* pEditorLocation;
	AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d904b0
void Actor::AlertAccompanyToPackageChange()
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pExtraList->ExtraRWLock);
	ExtraFollower* pFollowers = static_cast<ExtraFollower*>(GetFollowerExtraData(pExtraList));
	if (pFollowers)
	{
		for (uint32_t i = 0; i < pFollowers->FollowerArray.QSize(); ++i)
		{
			NiPointer<Actor> spact;
			BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pFollowers->FollowerArray[i].hActor, spact);
			if (spact && spact->pCurrentProcess)
			{
				TESPackage* pPackage = FUN_140e2a710(spact->pCurrentProcess);
				if (pPackage && pPackage->Data.cPackType == PACKAGE_TYPE_ACCOMPANY)
					spact->pCurrentProcess->SetProcedureIndexRunning(0);
			}
		}
	}
}
}   // namespace f4m_140d904b0
