#include "f4_common.h"
#include "BSScrapArray.h"
#include "types/MovementMessage.h"

extern "C" uint32_t MovementMessageWarpToLocation_GetClassType();


template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    T* get() const { return pPtr; }
};

class BSPathingLocation {
public:
    ~BSPathingLocation();

    uint8_t data[0x3c];
};

struct OptWarpToMessage {
    BSPathingLocation Location;
    uint32_t uiIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t size() const { return BSTArrayBase::size; }
    T* data() { return static_cast<T*>(Allocator::data); }
    T& operator[](uint32_t index) { return data()[index]; }

    void Remove(uint32_t index, uint32_t count);

    void Clear() {
        T* pItems = data();
        if (pItems) {
            uint32_t count = BSTArrayBase::size;
            for (uint32_t i = 0; i < count; ++i) {
                pItems[i].~T();
            }
            BSTArrayBase::size = 0;
        }
    }
};

template <class Allocator>
bool RemoveMessagesOfType(
    BSTArray<BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>, Allocator>& aspMessagesA,
    unsigned int auiMessageType,
    BSTArray<OptWarpToMessage, Allocator>& arWarpMessages);

// src: PC_PDB_2019 0x140f2c800
template <>
bool RemoveMessagesOfType<BSScrapArrayAllocator>(
    BSTArray<BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>& aspMessagesA,
    unsigned int auiMessageType,
    BSTArray<OptWarpToMessage, BSScrapArrayAllocator>& arWarpMessages) {
    bool bRemoved = false;
    for (uint32_t i = 0; i < aspMessagesA.size(); ++i) {
        MovementMessage* pMessage = aspMessagesA[i].get();
        if (pMessage && pMessage->GetType() == auiMessageType) {
            aspMessagesA.Remove(i, 1);
            for (uint32_t j = 0; j < arWarpMessages.size(); ++j) {
                if (arWarpMessages[j].uiIndex > i) {
                    --arWarpMessages[j].uiIndex;
                }
            }
            --i;
            bRemoved = true;
        }
    }

    if (auiMessageType == MovementMessageWarpToLocation_GetClassType()) {
        arWarpMessages.Clear();
        return true;
    }

    return bRemoved;
}
