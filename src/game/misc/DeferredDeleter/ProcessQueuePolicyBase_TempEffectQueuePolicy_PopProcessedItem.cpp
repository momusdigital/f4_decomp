#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "NiObject.h"
#include "types/BSTempEffect.h"





enum ProcessResult
{
    Success = 0,
    Discard = 1,
    EmptyQueue = 2,
};

template <class T, unsigned int N>
class QueueWithOverflow
{
public:
    // src: PC_PDB_2019 0x140d32060
    bool Pop(T& aItem);
};

namespace
{
    struct TempEffectQueuePolicy;

    template <class Policy>
    class ProcessQueuePolicyBase
    {
    public:
        ProcessResult PopProcessedItem(NiPointer<BSTempEffect>& aItem);

        virtual bool ProcessItemImpl(const NiPointer<BSTempEffect>&, NiPointer<BSTempEffect>&) const = 0;

        uint8_t unknown008[0x78];
        QueueWithOverflow<NiPointer<BSTempEffect>, 2048> ItemQueue;
    };

    // src: PDB 1.10.155 0x140d32610 (function name, parameter and local names)
    template <class Policy>
    ProcessResult ProcessQueuePolicyBase<Policy>::PopProcessedItem(NiPointer<BSTempEffect>& aItem)
    {
        NiPointer<BSTempEffect> topItem;
        ProcessResult result = EmptyQueue;
        if (ItemQueue.Pop(topItem))
        {
            result = ProcessItemImpl(topItem, aItem) ? Success : Discard;
        }
        return result;
    }

    template ProcessResult ProcessQueuePolicyBase<TempEffectQueuePolicy>::PopProcessedItem(NiPointer<BSTempEffect>&);
}
