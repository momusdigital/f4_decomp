// Functions of shared/events/BGSStoryEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSTSingletonImplicit.h"

// @f4 0x1407ec560  shared/events/BGSStoryEvent.cpp:82
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// One value an event of a type carries.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSStoryEventMember {
public:
    // The value's type (0 and 3 are 4 bytes, the others 8).  src: reasoned
    uint32_t eType;
    char unk04[0x14];
};

// The story manager's event types.  src: PC_PDB_2019 (class name)
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
public:
    // src: PC_PDB_2019 (bound name)
    const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* GetEventMemberArray(unsigned int auiIndex) const;
};

// An event sent to the story manager, with the values it carries.  src: PC_PDB_2019 (class name, field names)
class BGSStoryEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryEvent(unsigned int auiIndex, const void* apEventData);
    uint32_t uiID;
    uint32_t uiIndex;
    uint64_t MemberArray[6];
};

BGSStoryEvent::BGSStoryEvent(unsigned int auiIndex, const void* apEventData) : uiID(0xffffffff), uiIndex(auiIndex)
{
    MemoryContextScope context(0x6c);
    memset(MemberArray, 0, sizeof(MemberArray));
    uint32_t uiEventIndex = uiIndex;
    if (uiEventIndex != 0xffffffff && apEventData) {
        const BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMembers =
            BGSStoryEventManager::QInstance().GetEventMemberArray(uiEventIndex);
        if (pMembers) {
            const char* pCurrent = static_cast<const char*>(apEventData);
            for (uint32_t i = 0; i < pMembers->size; ++i) {
                uint32_t eType = (*pMembers)[i].eType;
                if (eType != 0 && eType != 3) {
                    MemberArray[i] = *reinterpret_cast<const uint64_t*>(pCurrent);
                    pCurrent += 8;
                } else {
                    MemberArray[i] = *reinterpret_cast<const uint32_t*>(pCurrent);
                    pCurrent += 4;
                    if (i + 1 < pMembers->size) {
                        uint32_t eNext = (*pMembers)[i + 1].eType;
                        if (eNext != 0 && eNext != 3 && (reinterpret_cast<uintptr_t>(pCurrent) & 7))
                            pCurrent += 4;
                    }
                }
            }
        }
    }
}
