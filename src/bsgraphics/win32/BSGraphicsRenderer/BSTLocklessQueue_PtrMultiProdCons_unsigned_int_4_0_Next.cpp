#include "f4_common.h"
#include <intrin.h>

namespace BSTLocklessQueue
{

template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons
{
public:
	unsigned int* Next();

private:
	T* QueueA[4];
	unsigned char pad80[0x80 - 0x20];
	volatile long uiQueueStart;
	unsigned char pad180[0x80 - 4];
	volatile long uiQueueFetched;
	unsigned char pad280[0x80 - 4];
	volatile long uiQueueEnd;
	unsigned char pad380[0x80 - 4];
	volatile long uiQueueAlloced;
};

}

// src: PC_PDB_2019 0x141d20100
unsigned int* BSTLocklessQueue::PtrMultiProdCons<unsigned int, 4, 0>::Next()
{
	unsigned int* result;
	unsigned int start = (unsigned int)uiQueueStart;
	unsigned int end = (unsigned int)uiQueueEnd;

	for (;;)
	{
		if (start == end)
			return 0;

		if (_InterlockedCompareExchange(&uiQueueStart, (long)start + 1, (long)start) == (long)start)
			break;

		start = (unsigned int)uiQueueStart;
		end = (unsigned int)uiQueueEnd;
	}

	result = QueueA[start & 3];
	QueueA[start & 3] = 0;

	unsigned int fetched = (unsigned int)uiQueueFetched;
	while (QueueA[(unsigned int)uiQueueFetched & 3] == 0)
	{
		unsigned int current = (unsigned int)uiQueueFetched;
		if (current == (unsigned int)uiQueueStart)
			break;

		if (_InterlockedCompareExchange(&uiQueueFetched, (long)fetched + 1, (long)fetched) != (long)fetched)
			break;

		fetched = (unsigned int)uiQueueFetched;
	}

	return result;
}
