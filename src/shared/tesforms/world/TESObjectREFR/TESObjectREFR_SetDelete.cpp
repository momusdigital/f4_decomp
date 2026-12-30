#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "shared/TESDataHandler.h"
#include "types/TESContainer.h"
#include "types/ExtraDataList.h"
#include "types/BGSSaveLoadGame.h"

class TESBoundObject;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;



// src: PC_PDB_2019 layouts of the inventory item, its stacks and the stack functors
class BGSInventoryItem
{
public:
	class Stack
	{
	public:
		unsigned char pad_0000[0x10];
		Stack* pNext;
		ExtraDataList* pExtra;
		const ExtraDataList* QExtra() const { return pExtra; }
	};
	class StackDataCompareFunctor
	{
	public:
		virtual bool CompareData(const Stack& arStack) = 0;
		virtual bool UseDefaultStackIfNoMatch() const;
	};
	class StackDataWriteFunctor
	{
	public:
		StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
		virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
		bool bShouldSplitStacks;
		bool bTransferEquippedToSplitStack;
	};
	class CheckStackIDFunctor : public StackDataCompareFunctor
	{
	public:
		CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
		virtual bool CompareData(const Stack& arStack);
		unsigned int uiTargetIndex;
	};

	template <class F>
	void ForEachStack(F& arFunc) const
	{
		Stack* pStack = spStackData;
		bool bContinue;
		do
		{
			if (!pStack)
				break;
			bContinue = arFunc(*pStack);
			pStack = pStack->pNext;
		} while (bContinue);
	}

	TESBoundObject* pObject;
	Stack* spStackData;
};

// src: PC_PDB_2019 layout of the inventory list (items at 0x58, lock at 0x78)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
	BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
	float fCachedWeight;
	unsigned int hOwner;
	BSReadWriteLock RWLock;
};

namespace
{
	class ClearOriginalReferenceFunctor : public BGSInventoryItem::StackDataWriteFunctor
	{
	public:
		virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);
	};
}

// BSReadWriteLock::LockForRead / UnlockRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock) throw();

template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { BSReadWriteLock_LockForRead(&arLock); }
	static void Unlock(T& arLock) { BSReadWriteLock_UnlockRead(&arLock); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

// the intrusive smart pointer over the reference (handle reference count)
template <class T>
class RefPointer
{
public:
	RefPointer() : pObject(0) {}
	~RefPointer()
	{
		if (pObject)
			pObject->DecRefCount();
	}
	operator T*() const { return pObject; }
	T* operator->() const { return pObject; }

	T* pObject;
};

bool TESDataHandler_IsFormIDCreated(TESDataHandler* apDataHandler, unsigned int aiFormID) throw();
void BGSSaveLoadGame_RemoveChanges(BGSSaveLoadGame* apSaveLoadGame, TESForm* apForm) throw();
RefHandle* ExtraDataList_GetContainerReferenceHandle(const ExtraDataList* apExtraList, RefHandle* ahHandle) throw();
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& ahHandle, RefPointer<TESObjectREFR>& arSmartPointer) throw();
RefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle* ahHandle, TESObjectREFR* apRef) throw();
RefHandle* ExtraDataList_GetOriginalReferenceHandle(const ExtraDataList* apExtraList, RefHandle* ahHandle) throw();
TESContainer* TESForm_GetFormComponent_2(TESForm* apForm, unsigned int aiType) throw();
BGSInventoryItem& BGSInventoryItem_GetScratchItem() throw();
void BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject(BGSInventoryList* apInventoryList, TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompare,
                   BGSInventoryItem::StackDataWriteFunctor& arWrite, bool (*apCompareCallback)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue) throw();
bool BGSInventoryList_StandardObjectCompareCallbackFn(TESBoundObject* apLhs, TESBoundObject* apRhs) throw();

// TESContainer::ForEachContainerObject<lambda>: the lambda by address
void TESContainer_ForEachContainerObject_lambda_d70e6a83(TESContainer* apContainer, void* apFunc) throw();

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;

inline bool TestBoolFlag(unsigned int auiFlags, unsigned int auiBit)
{
	return ((auiFlags >> auiBit) & 1) != 0;
}

inline RefHandle GetCurrentHandle(TESObjectREFR* apRef)
{
	RefHandle hHandle;
	if ((apRef->m_uiRefCount & 0x3FF) == 0)
		hHandle = BSUntypedPointerHandle_21_5_hNull;
	else
		BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hHandle, apRef);
	return hHandle;
}

struct ItemIt { BGSInventoryItem* p; };
class ItemIter
{
public:
	explicit ItemIter(BGSInventoryItem* ap) : p(ap) {}
	BGSInventoryItem& operator*() const { return *p; }
	ItemIter& operator++() { ++p; return *this; }
	bool operator!=(const ItemIter& o) const { return p != o.p; }
	BGSInventoryItem* p;
};
inline ItemIter ItemBegin(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& a) { return ItemIter(!a.size ? 0 : (BGSInventoryItem*)a.QBuffer()); }
inline ItemIter ItemEnd(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& a) { return ItemIter(!a.size ? 0 : (BGSInventoryItem*)a.QBuffer() + a.size); }
template <class T> inline T GetArg(const T& r) { return r; }

template <class F>
__forceinline void ForEachInventoryItem(TESObjectREFR* apContainerRef, F& arFunc)
{
	BGSInventoryList* pInventoryList = apContainerRef->pInventoryList;
	if (pInventoryList)
	{
		BSAutoReadLock kLock(pInventoryList->RWLock);
		ItemIter kIt = ItemBegin(pInventoryList->DataA);
		ItemIter kEnd = ItemEnd(pInventoryList->DataA);
		for (; kIt != kEnd; ++kIt)
		{
			if (!arFunc(*kIt))
				break;
		}
	}
	else if (apContainerRef->data.pObjectReference)
	{
		TESContainer* pContainer = TESForm_GetFormComponent_2((TESForm*)apContainerRef->data.pObjectReference, 0x544E4343);
		if (pContainer)
		{
			BGSInventoryItem& rScratch = BGSInventoryItem_GetScratchItem();
			auto kContainerFunc = [&rScratch, &arFunc](void* apEntry) -> bool { return arFunc(rScratch); };
			TESContainer_ForEachContainerObject_lambda_d70e6a83(pContainer, &kContainerFunc);
		}
	}
}

// src: PC_PDB_2019 0x1403f3cf0
void TESObjectREFR_SetDelete(TESObjectREFR* apThis, bool abDeleted)
{
	if (abDeleted)
	{
		TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
		if (pDataHandler && !TestBoolFlag(apThis->iFormFlags, 10) && !pDataHandler->bClearingData && TESDataHandler_IsFormIDCreated(pDataHandler, apThis->iFormID) &&
		    !TestBoolFlag(apThis->iFormFlags, 14) && !TestBoolFlag(pSaveLoadGame->iGlobalFlags, 1))
		{
			BGSSaveLoadGame_RemoveChanges(pSaveLoadGame, apThis);

			RefHandle hContainer;
			const RefHandle& rhContainer = *ExtraDataList_GetContainerReferenceHandle(apThis->spExtraList.pPtr, &hContainer);
			RefPointer<TESObjectREFR> spcontref;
			BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(rhContainer, spcontref);
			if (spcontref && spcontref->pInventoryList)
			{
				RefHandle hthis = GetCurrentHandle(apThis);
				unsigned int foundstack = 0xFFFFFFFF;
				auto kFinder = [apThis, &hthis, &foundstack](BGSInventoryItem& arItem) -> bool {
					if (arItem.pObject == apThis->data.pObjectReference)
					{
						unsigned int stackindex = 0;
						auto kStackFunc = [&](BGSInventoryItem::Stack& arStack) -> bool {
							RefHandle hOriginal;
							if (*ExtraDataList_GetOriginalReferenceHandle(arStack.QExtra(), &hOriginal) == hthis)
								foundstack = stackindex;
							else
								++stackindex;
							return foundstack == 0xFFFFFFFF;
						};
						arItem.ForEachStack(kStackFunc);
					}
					return foundstack == 0xFFFFFFFF;
				};
				ForEachInventoryItem(spcontref, kFinder);
				if (foundstack != 0xFFFFFFFF)
				{
					BGSInventoryItem::CheckStackIDFunctor comparefunc(foundstack);
					ClearOriginalReferenceFunctor writefunc;
					BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject(spcontref->pInventoryList, apThis->data.pObjectReference, comparefunc, writefunc, &BGSInventoryList_StandardObjectCompareCallbackFn, false);
				}
			}
		}
	}
	apThis->TESForm::SetDelete(abDeleted);
}
