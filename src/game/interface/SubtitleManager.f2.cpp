// Functions of game/interface/SubtitleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "BSTSingletonSDM.h"
#include "types/TESTopicInfo.h"

// @f4 0x1412b34c0  game/interface/SubtitleManager.cpp:289
namespace ns_SubtitleManager_operator_call {
extern "C" const float real_38d1b717;

struct SubtitleInfo {
    uint32_t hSpeaker;
    uint8_t pad04[4];
    uint8_t strSubtitleText[8];
    TESTopicInfo* pTopicInfo;
    int32_t ePriority;
    float fDistFromPlayer;
};

struct SubtitleManager {
    uint8_t pad00[0x20];
    uint32_t hCurrentSpeaker;
};

// src: PC_PDB_2019 0x1412b34c0
int SubtitleManager_operator_call(SubtitleManager const* obj, SubtitleInfo const& arInfo1, SubtitleInfo const& arInfo2)
{
    int result = 0;
    int32_t priority1 = arInfo1.ePriority;
    int32_t priority2 = arInfo2.ePriority;

    if (priority1 > priority2) {
        result = -1;
    }
    else if (priority1 < priority2) {
        result = 1;
    }
    else {
        float dist1 = arInfo1.fDistFromPlayer;
        float dist2 = arInfo2.fDistFromPlayer;
        float diff = dist1 - dist2;
        diff = diff < 0.0f ? -diff : diff;

        if (diff > real_38d1b717) {
            if (dist1 < dist2) {
                result = -1;
            }
            else if (dist1 > dist2) {
                result = 1;
            }
        }
        else {
            uint32_t speaker = obj->hCurrentSpeaker;
            if (arInfo1.hSpeaker == speaker) {
                result = -1;
            }
            else if (arInfo2.hSpeaker == speaker) {
                result = 1;
            }
        }
    }

    return result;
}
}   // namespace ns_SubtitleManager_operator_call

// @f4 0x1412b3e20  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_SubtitleInfo {
extern const float real_38d1b717;

struct SubtitleInfo {
    unsigned speaker;
    const char* subtitle;
    unsigned displayData[2];
    int priority;
    float distance;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray;
    unsigned hCurrentSpeaker;
public:
    int operator()(const SubtitleInfo& value, const SubtitleInfo& pivot) const {
        if (value.priority > pivot.priority)
            return -1;
        if (value.priority < pivot.priority)
            return 1;
        if (fabsf(value.distance - pivot.distance) > real_38d1b717) {
            if (value.distance < pivot.distance)
                return -1;
            if (value.distance > pivot.distance)
                return 1;
            return 0;
        }
        if (value.speaker != hCurrentSpeaker && pivot.speaker == hCurrentSpeaker)
            return 1;
        if (value.speaker == hCurrentSpeaker && pivot.speaker != hCurrentSpeaker)
            return -1;
        return 0;
    }
};

extern void BSTArrayInternal_SwapElements(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1412b3e20
unsigned ArrayPartitionRecursive(BSTArray<SubtitleInfo, BSTArrayHeapAllocator>& arArray,
                                 const SubtitleManager& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef SubtitleInfo Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  unsigned char temporary[sizeof(Item)];
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot) > 0)
      --last;
    while (left < last && arFunctor(arArray[left], pivot) <= 0)
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary,
                sizeof(temporary));
  return last;
}
}   // namespace ns_ArrayPartitionRecursive_SubtitleInfo
