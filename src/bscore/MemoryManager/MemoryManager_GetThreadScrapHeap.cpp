#include "MemoryManager.h"
#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class ScrapHeap
{
public:
	static unsigned int QMaxMemory();
	ScrapHeap(uint64_t auiReserveSize, uint64_t auiMinCommit);

	void* pVtable;
	uint64_t q08, q10, q18, q20, q28, q30, q38;
	uint64_t q40, q48, q50, q58, q60, q68, q70, q78;
	uint64_t q80, q88;
};

struct ThreadScrapHeap
{
	ScrapHeap Heap;
	ThreadScrapHeap* pNext;
	uint32_t uiOwningThread;
	uint32_t uiPad9C;

	ThreadScrapHeap()
		: Heap(ScrapHeap::QMaxMemory(), 0x20000)
		, pNext(0)
		, uiOwningThread(GetCurrentThreadId())
	{
	}
};

struct Block64 { uint64_t q0, q1, q2, q3, q4, q5, q6, q7; };
struct Block512 { Block64 b0, b1, b2, b3, b4, b5, b6, b7; };

struct MemoryManagerFields
{
	Block512 b0;
	Block512 b1;
	uint64_t q400, q408;
	void* pThreadScrapHeap;
};

extern __declspec(thread) ThreadScrapHeap* pthreadScrapHeap;
extern __declspec(thread) uint8_t threadScrapHeapBuff[sizeof(ThreadScrapHeap)];
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
	int32_t iPreviousContext;

	void Enter(int32_t aiContext)
	{
		iPreviousContext = etMemContextS;
		etMemContextS = aiContext;
	}

	void Leave()
	{
		etMemContextS = iPreviousContext;
	}
};

// src: PC_PDB_2019 0x141b0e470
ScrapHeap* MemoryManager::GetThreadScrapHeap()
{
	ScrapHeap* pResult = 0;
	if (!pthreadScrapHeap)
	{
		AllocationContextScope scope;
		scope.Enter(0);

		ThreadScrapHeap* pNewHeap = ::new (threadScrapHeapBuff) ThreadScrapHeap();

		MemoryManagerFields* pSelf = reinterpret_cast<MemoryManagerFields*>(this);
		void* pHead = pSelf->pThreadScrapHeap;
		pthreadScrapHeap = pNewHeap;
		void* pOld;
		do
		{
			pOld = pHead;
			pthreadScrapHeap->pNext = static_cast<ThreadScrapHeap*>(pHead);
			pHead = _InterlockedCompareExchangePointer(&pSelf->pThreadScrapHeap, pthreadScrapHeap, pOld);
		} while (pHead != pOld);

		scope.Leave();
	}

	if (pthreadScrapHeap)
	{
		pResult = &pthreadScrapHeap->Heap;
	}
	return pResult;
}
