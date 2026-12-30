// TESQuest::LoadGame
// src: PC_PDB_2019 0x1405d8480
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <new>
#include <string.h>
#include "shared/HandleManager.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/QUEST_DATA.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"

// The engine routes every heap allocation through its memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

class TESQuest;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// Q14: the null handle and the player's handle, bound by address in the symbol map.
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;
extern RefHandle hPlayer_2;

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

void SaveGameWarning(const char* apFormat, ...);

// Stand-in: the save-game read buffer.
class BGSLoadGameBuffer
{
public:
	bool LoadFormID(unsigned int& auiFormID);
	unsigned int LoadVariableSizedValue();
	void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);

	// Q14: the typed read wrapper the game inlines at each call site.
	template <class T>
	void LoadData(T& arData) { LoadDataEndian(&arData, sizeof(T), sizeof(T)); }

	uint64_t unk00;
	uint64_t Buffer_pBuffer;
	uint64_t Buffer_pScrapHeap;
	uint64_t unk18;
	uint64_t unk20;
};

// Stand-in: the per-form part of the load buffer.
class BGSLoadFormData
{
public:
	// Q14: stand-in change-flag test.
	bool TestChangeFlag(unsigned int auiBit) const { return ((uiChangeFlags >> auiBit) & 1) != 0; }

	uint64_t unk00;
	uint64_t unk08;
	uint64_t pForm;
	unsigned int uiChangeFlags;   // 0x18
	unsigned int iOldChangeFlags_iFlags;
	uint64_t unk20;
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
};

void TESForm_SetTemporary(TESForm* apForm);   // TESForm::SetTemporary
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);   // TESForm::GetFormByNumericID

class TESBoundObject : public TESForm {};
class BGSLocation : public TESForm {};

class ExtraDataList
{
public:
	void SetLocation(BGSLocation* apLocation);
	void AddLocationRefType(BGSLocationRefType* apLocRefType);
};

// Stand-in: TESObjectREFR with the vtable slots and fields used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
	TESObjectREFR();
	virtual void VirtualSlot074(); virtual void VirtualSlot075(); virtual void VirtualSlot076(); virtual void VirtualSlot077(); virtual void VirtualSlot078();
	virtual void SetEditorLocation(BGSLocation* apLocation);   // 0x278
	virtual void VirtualSlot080(); virtual void VirtualSlot081(); virtual void VirtualSlot082(); virtual void VirtualSlot083(); virtual void VirtualSlot084();
	virtual void VirtualSlot085(); virtual void VirtualSlot086(); virtual void VirtualSlot087(); virtual void VirtualSlot088(); virtual void VirtualSlot089();
	virtual void VirtualSlot090(); virtual void VirtualSlot091(); virtual void VirtualSlot092(); virtual void VirtualSlot093(); virtual void VirtualSlot094();
	virtual void VirtualSlot095(); virtual void VirtualSlot096(); virtual void VirtualSlot097(); virtual void VirtualSlot098(); virtual void VirtualSlot099();
	virtual void VirtualSlot100(); virtual void VirtualSlot101(); virtual void VirtualSlot102(); virtual void VirtualSlot103(); virtual void VirtualSlot104();
	virtual void VirtualSlot105(); virtual void VirtualSlot106(); virtual void VirtualSlot107(); virtual void VirtualSlot108(); virtual void VirtualSlot109();
	virtual void VirtualSlot110(); virtual void VirtualSlot111(); virtual void VirtualSlot112(); virtual void VirtualSlot113(); virtual void VirtualSlot114();
	virtual void VirtualSlot115(); virtual void VirtualSlot116(); virtual void VirtualSlot117(); virtual void VirtualSlot118(); virtual void VirtualSlot119();
	virtual void VirtualSlot120(); virtual void VirtualSlot121(); virtual void VirtualSlot122(); virtual void VirtualSlot123(); virtual void VirtualSlot124();
	virtual void VirtualSlot125(); virtual void VirtualSlot126(); virtual void VirtualSlot127(); virtual void VirtualSlot128(); virtual void VirtualSlot129();
	virtual void VirtualSlot130(); virtual void VirtualSlot131(); virtual void VirtualSlot132(); virtual void VirtualSlot133(); virtual void VirtualSlot134();
	virtual void VirtualSlot135(); virtual void VirtualSlot136(); virtual void VirtualSlot137(); virtual void VirtualSlot138(); virtual void VirtualSlot139();
	virtual void VirtualSlot140(); virtual void VirtualSlot141(); virtual void VirtualSlot142(); virtual void VirtualSlot143(); virtual void VirtualSlot144();
	virtual void VirtualSlot145(); virtual void VirtualSlot146(); virtual void VirtualSlot147(); virtual void VirtualSlot148(); virtual void VirtualSlot149();
	virtual void VirtualSlot150(); virtual void VirtualSlot151(); virtual void VirtualSlot152(); virtual void VirtualSlot153(); virtual void VirtualSlot154();
	virtual void VirtualSlot155(); virtual void VirtualSlot156(); virtual void VirtualSlot157(); virtual void VirtualSlot158(); virtual void VirtualSlot159();
	virtual void VirtualSlot160(); virtual void VirtualSlot161(); virtual void VirtualSlot162(); virtual void VirtualSlot163(); virtual void VirtualSlot164();
	virtual void VirtualSlot165(); virtual void VirtualSlot166(); virtual void VirtualSlot167(); virtual void VirtualSlot168(); virtual void VirtualSlot169();
	virtual void SetObjectReference(TESBoundObject* apObject);   // 0x550

	RefHandle GetHandle();
	void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);

	uint64_t unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
	uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8;
	uint64_t unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
	ExtraDataList* spExtraList;   // 0x100
	uint64_t unk108;
};

template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
	// Q14: stand-in handle table entry.
	class Entry
	{
	public:
		bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
		unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
		unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

		unsigned int iHandleEntryBits;
		NiPointer<BSHandleRefObject> spPointer;
	};
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class ManagerClass>
class BSPointerHandleManagerInterface
{
public:
	// Q14: stand-in body of the handle look-up (the const-handle form: a stale handle is not cleared).
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointer)
	{
		if (ahHandle.iBits)
		{
			const unsigned int uiEntryIndex = ahHandle.iBits & 0x1fffff;
			const unsigned int uiEntryAge = ahHandle.iBits & 0x3e00000;
			const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
			aspSmartPointer = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
			if (!rEntry.IsValid(uiEntryAge) || (aspSmartPointer->m_uiRefCount >> 11) != uiEntryIndex)
				aspSmartPointer = 0;
		}
		else
		{
			aspSmartPointer = 0;
		}
		return aspSmartPointer != 0;
	}
};

// Q14: stand-in typed form read: a form id from the buffer resolved to a form of the wanted type.
template <class T>
inline T* LoadFormT(BGSLoadGameBuffer* apBuffer)
{
	unsigned int uiID = 0;
	apBuffer->LoadFormID(uiID);
	return dynamic_cast<T*>(TESForm_GetFormByNumericID(uiID));
}

namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}


template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
	BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
	T& operator*() const { return *pCurrent; }
	BSTArrayIterator& operator++() { ++pCurrent; return *this; }
	bool operator!=(const T* apEnd) const { return pCurrent != apEnd; }

	T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;
	T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
	// Q14: stand-in begin: the first element, or null for an empty array.
	iterator begin()
	{
		T* pBegin = 0;
		if (size)
			pBegin = static_cast<T*>(this->data);
		return iterator(pBegin);
	}
	T* end()
	{
		if (!size)
			return 0;
		return static_cast<T*>(this->data) + size;
	}

	void Clear()
	{
		if (this->data)
			size = 0;
	}

	// Q14: stand-in resize for an array of pointers.
	void SetSize(unsigned int auiSize)
	{
		if (!auiSize)
			Clear();
		else if (auiSize != size && auiSize > this->capacity)
		{
			bool bOk = !this->capacity ? this->Allocate(auiSize, sizeof(T)) : this->Reallocate(auiSize, size, 0, 0, sizeof(T));
			if (!bOk)
				return;
		}
		size = auiSize;
	}

	unsigned int GetItemIndex(const T& arItem)
	{
		unsigned int uiIndex = (unsigned int)-1;
		for (unsigned int i = 0; i < size && uiIndex == (unsigned int)-1; ++i)
		{
			if ((*this)[i] == arItem)
				uiIndex = i;
		}
		return uiIndex;
	}

	void Add(const T& arItem)
	{
		unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
		if (uiIndex != (unsigned int)-1)
			new (&static_cast<T*>(this->data)[uiIndex]) T(arItem);
	}
};

template <int N> class BSTSmallArrayHeapAllocator;

// Stand-in: the small-buffer allocator block (capacity with the local-buffer flag, then the buffer or heap pointer).
struct SmallArrayAllocBlock
{
	unsigned int uiCapacityFlags;
	unsigned int unk04;
	void* pBuffer;
};

template <class T, unsigned int N>
class BSTSmallArray : public SmallArrayAllocBlock, public BSTArrayBase
{
public:
	T* QData() { return (uiCapacityFlags & 0x80000000) ? reinterpret_cast<T*>(&pBuffer) : static_cast<T*>(pBuffer); }
	const T& operator[](unsigned int auiIndex)
	{
		if (auiIndex < size)
			return QData()[auiIndex];
		return BSUntypedPointerHandle_21_5_hNull;
	}

	void Add(const T& arItem)
	{
		unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)> >(reinterpret_cast<BSTSmallArrayHeapAllocator<N * sizeof(T)>*>(this)), uiCapacityFlags & 0x7fffffff, sizeof(T));
		if (uiIndex != (unsigned int)-1)
			new (&QData()[uiIndex]) T(arItem);
	}
};

template <class Key> struct BSTScatterTableDefaultHashPolicy
{
	unsigned int operator()(const Key& arKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, arKey, 0);
		return uiHash;
	}
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
	// Q14: stand-in member-wise set of an entry.
	void Set(const Key& arKey, const Value& arValue, BSTScatterTableEntry* apNext)
	{
		key = arKey;
		value = arValue;
		pNext = apNext;
	}

	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int N> struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value value_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::key_type key_type;
	typedef typename Traits::value_type value_type;
	typedef typename Traits::entry_type entry_type;

	struct NoOpPreviousValueFunctor {};

	// Q14: stand-in body of the table's insert, as the game expands it.
	template <class Functor>
	bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const value_type& arValue, Functor&)
	{
		if (!apEntries)
			return false;
		entry_type* pEntry = GetEntryAt(apEntries, auiHash);
		const unsigned int uiMask = uiSize - 1;   // Q14: the index mask as a local
		if (!pEntry->pNext)
		{
			pEntry->Set(arKey, arValue, pSentinel);
			--uiFree;
			return true;
		}
		entry_type* pIter = pEntry;
		do
		{
			if (pIter->key == arKey)
			{
				pIter->value = arValue;
				return true;
			}
			pIter = pIter->pNext;
		} while (pIter != pSentinel);
		return InsertAtFree(apEntries, uiMask, pEntry, arKey, arValue);
	}

	// Q14: stand-in helper of the table's insert: a new key whose home slot is taken goes to the next free entry.
	bool InsertAtFree(entry_type* apEntries, unsigned int auiMask, entry_type* apEntry, const key_type& arKey, const value_type& arValue)
	{
		entry_type* pFree = 0;
		if (!uiFree)
			return false;
		do
		{
			uiLastFree = (uiLastFree - 1) & auiMask;
			if (!apEntries[uiLastFree].pNext)
				pFree = &apEntries[uiLastFree];
		} while (!pFree);
		--uiFree;
		InsertDisplaced(apEntries, apEntry, pFree, arKey, arValue);
		return true;
	}

	// Q14: stand-in helper of the table's insert: the home entry of a hash.
	entry_type* GetEntryAt(entry_type* apEntries, unsigned int auiHash) const { return &apEntries[auiHash & (uiSize - 1)]; }

	// Q14: stand-in helper of the table's insert: the occupied home slot's entry moves to the free slot when it is not at its own home.
	void InsertDisplaced(entry_type* apEntries, entry_type* apEntry, entry_type* apFree, const key_type& arKey, const value_type& arValue)
	{
		entry_type* pHome = &apEntries[BSTScatterTableDefaultHashPolicy<key_type>()(apEntry->key) & (uiSize - 1)];
		if (apEntry == pHome)
		{
			apFree->Set(arKey, arValue, apEntry->pNext);
			apEntry->pNext = apFree;
		}
		else
		{
			while (pHome->pNext != apEntry)
				pHome = pHome->pNext;
			memcpy_s(apFree, sizeof(entry_type), apEntry, sizeof(entry_type));
			pHome->pNext = apFree;
			apEntry->Set(arKey, arValue, pSentinel);
		}
	}

	unsigned int unk00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	entry_type* pSentinel;
	uint64_t unk18;
	entry_type* pEntries;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	void SetAt(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue)
	{
		SetAt(BSTScatterTableDefaultHashPolicy<typename Traits::key_type>()(arKey), arKey, arValue);
	}

	// Q14: stand-in helper of the table's insert: the insert of a hashed key, growing the table until it fits.
	void SetAt(unsigned int auiHash, const typename Traits::key_type& arKey, const typename Traits::value_type& arValue)
	{
		typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor kFunctor;
		while (!this->BSTScatterTableKernel<Traits>::SetAt(this->pEntries, auiHash, arKey, arValue, kFunctor))
			Rehash();
	}

private:
	void Rehash();
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
	typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > type;
};

// Stand-in: the leading member block of a hash map.
struct BSTHashMapHeader
{
	uint64_t unk00;
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapHeader, public Table<Key, Value>::type
{
};

// Q14: stand-in scope object for the write lock, released at scope exit.
class BSAutoWriteLock
{
public:
	explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
	~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
	BSReadWriteLock* pLock;
};

class BGSBaseAlias
{
public:
	virtual ~BGSBaseAlias();
	virtual bool Load(TESFile* apFile);
	virtual void InitItem(TESForm* apForm);
	virtual const BSFixedString& QType() const = 0;

	BSFixedString AliasName;
	TESQuest* pOwningQuest;
	unsigned int uiAliasID;
	unsigned int uiFlags;
	unsigned short eFillType;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
	// Q14: stand-in accessor for the alias the created reference is placed at.
	unsigned int GetCreateAtAliasID() const { return uiCreateAtAlias & 0x7fffffff; }

	unsigned int unk028;
	unsigned int unk02c;
	unsigned int uiCreateAtAlias;   // 0x30
};

class TESQuestStage
{
public:
	bool IsDone() const { return (ucFlags & 1) != 0; }
	void SetDone(bool abDone)
	{
		if (abDone)
			ucFlags |= 1;
		else
			ucFlags &= ~1;
	}

	uint64_t ListStageItemsA_pBuffer;
	uint64_t unk08;
	uint64_t unk10;
	unsigned short usIndex;   // 0x18
	unsigned char ucFlags;    // 0x1a
};

class BGSQuestObjective
{
public:
	uint64_t strDisplayText_StringData_pData;
	uint64_t pOwnerQuest;
	uint64_t pTargetsA;
	unsigned int uiNumTargets;
	unsigned short usIndex;
	unsigned char bInitialized;
	unsigned char eState;   // 0x1f
};

class BGSStoryEvent
{
public:
	BGSStoryEvent();
	void LoadGame(BGSLoadGameBuffer* apBuffer);

	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
};

class BGSQuestInstanceText
{
public:
	BGSQuestInstanceText();
	void LoadGame(BGSLoadFormBuffer* apBuffer);

	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};


// Stand-in: TESQuest with the PDB's field offsets for the members used here.
class TESQuest : public TESForm
{
public:
	virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

	TESQuestStage* GetStage(unsigned short ausIndex) const;
	BGSQuestObjective* GetObjective(unsigned int auiIndex);
	void StartUp();

	uint64_t unk020, unk028, unk030;
	BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;   // 0x38
	unsigned int uiCurrentInstanceID;   // 0x50
	uint64_t unk058, unk060, unk068;
	BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;   // 0x70
	BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;   // 0x88
	BSTArray<BSTSmallArray<RefHandle, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xb8
	BSReadWriteLock AliasAccessLock;   // 0xd0
	uint64_t unk0d8, unk0e0, unk0e8;
	QUEST_DATA data;   // 0xf0
	unsigned int uiEventID;   // 0xf8
	BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;   // 0x100
	BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 0x118
	uint64_t unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
	uint64_t unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8;
	uint64_t unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248;
	uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8;
	unsigned int uiTotalRefsAliased;   // 0x2b0
	unsigned short usCurrentStage;     // 0x2b4
	bool bAlreadyRun;                  // 0x2b6
	uint64_t unk2b8, unk2c0;
	const BGSStoryEvent* pStartEventData;   // 0x2c8
	uint64_t spPromoteTask;   // 0x2d0
	BSTArray<RefHandle, BSTArrayHeapAllocator> PromotedRefsArray;   // 0x2d8

private:
	unsigned int GetAliasIndex(unsigned int auiAliasID) const;
};

void TESQuest::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
	TESForm::LoadGame(apLoadGameBuffer);

	if (apLoadGameBuffer->TestChangeFlag(1))
	{
		unsigned short usflags = 0;
		apLoadGameBuffer->LoadData(usflags);
		data.usFlags &= 0x970c;
		data.usFlags |= usflags & 0x68f3;
	}

	if (apLoadGameBuffer->TestChangeFlag(2))
		apLoadGameBuffer->LoadData(data.fQuestDelayTime);

	if ((apLoadGameBuffer->uiChangeFlags & 0x80000000))
	{
		unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
		for (unsigned int i = 0; i < uicount; ++i)
		{
			unsigned short usindex = 0;
			bool bdone = false;
			apLoadGameBuffer->LoadData(usindex);
			apLoadGameBuffer->LoadData(bdone);
			TESQuestStage* pStage = GetStage(usindex);
			if (pStage)
				pStage->SetDone(bdone);
			else
				SaveGameWarning("Could not find stage %u in quest %s during load.", usindex, GetFormEditorID());
		}

		usCurrentStage = 0;
		unsigned short usHighest = 0;
		BSTArray<TESQuestStage*, BSTArrayHeapAllocator>::iterator it = m_listStages.begin();
		TESQuestStage** ppEnd = m_listStages.end();
		for (; it != ppEnd; ++it)
		{
			TESQuestStage* pStage = *it;
			if (pStage->IsDone() && pStage->usIndex > usHighest)
				usHighest = pStage->usIndex;
		}
		if (usHighest)
			usCurrentStage = usHighest;
	}

	if (apLoadGameBuffer->TestChangeFlag(29))
	{
		unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
		for (unsigned int i = 0; i < uicount; ++i)
		{
			unsigned int iindex = 0;
			int estate = QOS_DORMANT;
			apLoadGameBuffer->LoadData(iindex);
			apLoadGameBuffer->LoadData(estate);
			BGSQuestObjective* pObjective = GetObjective(iindex);
			if (pObjective)
				pObjective->eState = static_cast<unsigned char>(estate);
		}
	}

	if (apLoadGameBuffer->TestChangeFlag(28))
	{
		BSAutoWriteLock kLock(AliasAccessLock);
		bool bhastask = false;
		apLoadGameBuffer->LoadData(bhastask);
		unsigned int uicount = 0;
		apLoadGameBuffer->LoadData(uicount);
		for (; uicount; --uicount)
		{
			unsigned int uirefaliasID = 0;
			bool btemp = false;
			unsigned int uiformID = 0;
			apLoadGameBuffer->LoadData(uirefaliasID);
			apLoadGameBuffer->LoadData(btemp);
			const size_t uiIndex = GetAliasIndex(uirefaliasID);
			BGSRefAlias* pRefAlias = 0;
			if (static_cast<unsigned int>(uiIndex) != 0xffffffffu)
			{
				BGSBaseAlias* pAlias = pAliasesA[static_cast<unsigned int>(uiIndex)];
				if (pAlias && (pAlias->QType().pData == BGSRefAlias_Type.pData || pAlias->QType().pData == BGSRefAlias_CollType.pData))
					pRefAlias = static_cast<BGSRefAlias*>(pAlias);
			}
			RefHandle href = BSUntypedPointerHandle_21_5_hNull;
			if (btemp)
			{
				bhastask = true;
				// Q14: the reference is allocated 16-byte aligned through the memory manager.
				NiPointer<TESObjectREFR> spcreateatref = new (MemoryManager::Instance().Allocate(sizeof(TESObjectREFR), 16, true)) TESObjectREFR;
				TESForm_SetTemporary(spcreateatref);
				apLoadGameBuffer->LoadFormID(uiformID);
				spcreateatref->SetFormID(uiformID, true);
				spcreateatref->SetObjectReference(LoadFormT<TESBoundObject>(apLoadGameBuffer));
				spcreateatref->spExtraList->SetLocation(LoadFormT<BGSLocation>(apLoadGameBuffer));
				spcreateatref->SetEditorLocation(LoadFormT<BGSLocation>(apLoadGameBuffer));
				spcreateatref->spExtraList->AddLocationRefType(LoadFormT<BGSLocationRefType>(apLoadGameBuffer));
				if (pRefAlias && pRefAlias->eFillType == 4)
				{
					RefHandle hcreateat = BSUntypedPointerHandle_21_5_hNull;
					unsigned int uiCreateAtID = pRefAlias->GetCreateAtAliasID();
					if (uiCreateAtID == (unsigned int)-2)
						hcreateat = hPlayer_2;
					else
					{
						unsigned int uiCreateAtIndex = GetAliasIndex(uiCreateAtID);
						if (uiCreateAtIndex != (unsigned int)-1)
							hcreateat = hAliasedHandlesA[uiCreateAtIndex][0];
					}
					NiPointer<TESObjectREFR> spcreateat;
					BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcreateat, spcreateat);
					spcreateatref->SetLinkedRef(spcreateat, 0);
				}
				href = spcreateatref->GetHandle();
			}
			else
			{
				unsigned int uirefID = 0;
				apLoadGameBuffer->LoadFormID(uirefID);
				TESForm* pForm = TESForm_GetFormByNumericID(uirefID);
				if (pForm && pForm->IsReference())
				{
					href = pForm->IsReference()->GetHandle();
					if (PromotedRefsArray.GetItemIndex(href) == (unsigned int)-1)
						PromotedRefsArray.Add(href);
				}
			}
			if (static_cast<unsigned int>(uiIndex) != 0xffffffffu && !(href == BSUntypedPointerHandle_21_5_hNull))
			{
				hAliasedHandlesA[static_cast<unsigned int>(uiIndex)].Add(href);
				++uiTotalRefsAliased;
			}
		}

		apLoadGameBuffer->LoadData(uicount);
		for (; uicount; --uicount)
		{
			unsigned int uialiasID = 0;
			apLoadGameBuffer->LoadData(uialiasID);
			BGSLocation* pLocation = LoadFormT<BGSLocation>(apLoadGameBuffer);
			if (pLocation)
				pAliasedLocMap.SetAt(uialiasID, pLocation);
		}

		bool bhasevent = false;
		apLoadGameBuffer->LoadData(bhasevent);
		if (bhasevent)
		{
			BGSStoryEvent* pEvent = new BGSStoryEvent;
			pEvent->LoadGame(apLoadGameBuffer);
			pStartEventData = pEvent;
		}
		if (bhastask)
			StartUp();
	}

	if (apLoadGameBuffer->TestChangeFlag(27))
	{
		apLoadGameBuffer->LoadData(uiCurrentInstanceID);
		unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
		InstanceDataA.SetSize(uicount);
		for (unsigned int i = 0; i < uicount; ++i)
		{
			BGSQuestInstanceText*& rpText = InstanceDataA[i];   // Q14: the element as a reference
			rpText = new BGSQuestInstanceText;
			rpText->LoadGame(apLoadGameBuffer);
		}
	}

	if (apLoadGameBuffer->TestChangeFlag(26))
		apLoadGameBuffer->LoadData(bAlreadyRun);
}
