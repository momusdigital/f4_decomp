#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"

#include <new>
#include <type_traits>
#include "TESObjectREFR.h"


// src: PC_PDB_2019 0x14008c8d0
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle; // src: reasoned from the stored handle value
};

template <class T, class UntypedHandle>
class BSPointerHandle : public UntypedHandle {
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle& other) : UntypedHandle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSSimpleList<ObjectRefHandle> AttachChildList;

// src: reasoned from the attachment distance and embedded list layout
#pragma pack(push, 4)
struct AttachmentState {
    AttachmentState()
    {
        // Q14: Store the initial distance and empty handle together.
        const uint64_t unitDistanceAndEmptyHandle = 0x3f800000;
        memcpy(this, &unitDistanceAndEmptyHandle, sizeof(unitDistanceAndEmptyHandle));
        children.m_pkNext = 0;
    }

    float distance;
    AttachChildList children;
};
#pragma pack(pop)

enum AttachRefAllocation { kAttachRefAllocation };

inline void* operator new(size_t size, AttachRefAllocation) throw()
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory, AttachRefAllocation) throw()
{
    MemoryManager::Instance().Deallocate(memory, false);
}

inline AttachChildList* ConstructChildListNode(void* memory, const ObjectRefHandle& child)
{
    AttachChildList* node = static_cast<AttachChildList*>(memory);
    new (&node->m_item) ObjectRefHandle(child);
    node->m_pkNext = 0;
    return node;
}

// src: RTTI
class BSExtraData {
public:
    explicit BSExtraData(uint8_t type) : next(0), flags(0), type(type) {}
    virtual ~BSExtraData();

    // src: reasoned from the extra data initialization
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

// src: reasoned from the extra data type and allocation layout
class ExtraAttachRefChildren : public BSExtraData {
public:
    enum { kType = 0xad };

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory) throw()
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    ExtraAttachRefChildren() : BSExtraData(kType)
    {
        attachment.distance = -1.0f;
    }
    virtual ~ExtraAttachRefChildren();

    std::aligned_storage<0x44, 4>::type unmodeledState;
    AttachmentState attachment;
};

// src: PC_PDB_2019 0x140042fa0, 0x1400436a0
class ExtraDataList {
public:
    void AddAttachRefChild(ObjectRefHandle ahChild);
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* AddExtra(BSExtraData* extra);
};

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    kAttachRefChildrenContext = 0x5e // src: reasoned from the allocation scope
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;
#define activeMemContext etMemContextS // src: reasoned from the thread-local context access

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(activeMemContext)
    {
        activeMemContext = context;
    }

    void Restore() const { activeMemContext = previous; }

private:
    MEM_CONTEXT previous;
};

// src: PC_PDB_2019 0x14008c8d0
void ExtraDataList::AddAttachRefChild(ObjectRefHandle ahChild)
{
    AutoMemContext context(kAttachRefChildrenContext);
    if (ahChild.handle) {

        ExtraAttachRefChildren* extra = static_cast<ExtraAttachRefChildren*>(GetExtraData(ExtraAttachRefChildren::kType));
        if (!extra) {
            extra = new ExtraAttachRefChildren;
            AddExtra(extra);
        }

        AttachChildList* head = &extra->attachment.children;
        AttachChildList* child = head;
        if (child) {
            do {
                if (child->m_item.handle == ahChild.handle)
                    goto restoreContext;
                child = child->m_pkNext;
            } while (child);
        }

        const uint32_t childHandle = ahChild.handle;
        if (!childHandle)
            goto restoreContext;

        if (head->m_item.handle) {
            void* storage = ::operator new(sizeof(AttachChildList), kAttachRefAllocation);
            AttachChildList* oldHead = storage ? ConstructChildListNode(storage, head->m_item) : 0;
            oldHead->m_pkNext = head->m_pkNext;
            head->m_pkNext = oldHead;
            head->m_item = ahChild;
        } else {
            head->m_item.handle = childHandle;
        }
    }

restoreContext:
    context.Restore();
}
