// Functions of Umbra/VisibilityResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x1428fe6d0
namespace ns_Umbra_VisibilityResult_ctor {
struct RenderStateBlock {
    RenderStateBlock& operator=(const RenderStateBlock&);
};

namespace Umbra
{
    template <typename T>
    inline T* alignPointer(T* pointer, uintptr_t alignment) // src: reasoned
    {
        if (!pointer)
            return nullptr;
        return reinterpret_cast<T*>((reinterpret_cast<uintptr_t>(pointer) + alignment - 1) & ~(alignment - 1));
    }

    struct QueryLimits // src: PDB 1.10.155
    {
        unsigned char pad_0000[0x40];
        int objectCount;
        unsigned char pad_0044[0x38];
        int clusterCount;
    };

    struct QueryData // src: PDB 1.10.155
    {
        QueryLimits* limits;
    };

    class StackAlloc // src: reasoned
    {
    public:
        void* allocate(unsigned __int64 size, const char* tag);
        unsigned char pad_0000[0x28];
    };

    struct QueryContext // src: PDB 1.10.155
    {
        QueryData* queryData;
        StackAlloc allocator;
        StackAlloc& stackAllocator() { return allocator; }
        int queryStatus;
        unsigned int error;
    };

    // RenderStateBlock names the assignment operator for the transform state.
    struct Transformer : public RenderStateBlock
    {
        unsigned char pad_0000[0x590];
        void* linkedState;
        uint8_t active;
        unsigned char pad_0599[3];
        unsigned int linkedCount;
        unsigned char storage[1];
    };

    struct ExcludedIndices // src: reasoned
    {
        int* items;
    };

    struct VisibilityArray // src: reasoned
    {
        void* items;
        int count;
        int reservedCount;
    };

    struct Visibility // src: PDB 1.10.155
    {
        VisibilityArray* firstArray;
        VisibilityArray* secondArray;
        Transformer* storedTransformer;
        ExcludedIndices* excludedIndices;
        Transformer* linkedTransformer;
        void* optionalMask;
        uint32_t* visibilityMask;
        void* portalMask;
    };

    struct MaskWordCount
    {
        int value;
    };

    struct MaskSize // src: reasoned count and flags pair
    {
        MaskSize(unsigned int count = 0) : count(count), flags(0) {}
        unsigned int count;
        unsigned int flags;
        MaskSize(const MaskSize& o) : count(o.count), flags(o.flags) {}
    };

    struct MaskInfo // src: reasoned pointer and size layout
    {
        MaskInfo() : data(nullptr) { size.count = 0; size.flags = 0; }
        MaskInfo(void* data, const MaskSize& size) : data(data), size(size) {}
        void* data;
        MaskSize size;
    };

    struct AllocatedBits // src: reasoned
    {
        int wordCount;
        uint32_t* words() { return reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + 0x10); }
    };

    struct VisibilityResult
    {
        QueryContext* queryContext;
        VisibilityArray* firstArray;
        VisibilityArray* secondArray;
        uint32_t* visibilityBits;
        uint32_t* visibilityMask;
        uint32_t* portalBits;
        Transformer* transformer;
        void* linkedState;
        unsigned int linkedCount;
        MaskInfo optionalMaskInfo;
        MaskInfo portalMaskInfo;
        void* extraData;

        VisibilityResult(QueryContext& queryContext, Visibility& visibility,
            Transformer& transformer, bool includeTransform, ...);
    };
}


int Umbra_UserList_int_getSize(Umbra::ExcludedIndices* userList, bool includeReserved);

static_assert(offsetof(Umbra::VisibilityResult,visibilityBits)==0x18, "visibility bits");
static_assert(offsetof(Umbra::VisibilityResult,portalBits)==0x28, "portal bits");
static_assert(offsetof(Umbra::VisibilityResult,extraData)==0x68, "last field");
static_assert(offsetof(Umbra::VisibilityResult,optionalMaskInfo)==0x48, "optional mask");
static_assert(offsetof(Umbra::VisibilityResult,portalMaskInfo)==0x58, "portal mask");
// src: reasoned from object and cluster visibility masks and stored transform state
Umbra::VisibilityResult::VisibilityResult(Umbra::QueryContext& queryContext,
    Umbra::Visibility& visibility, Umbra::Transformer& transformer,
    bool includeTransform, ...)
    : queryContext(&queryContext)
{

    const Umbra::Visibility* alignedVisibility = Umbra::alignPointer(&visibility, 8);
    this->firstArray = Umbra::alignPointer(alignedVisibility->firstArray, 8);
    this->secondArray = Umbra::alignPointer(alignedVisibility->secondArray, 8);

    this->visibilityBits = nullptr;
    this->visibilityMask = nullptr;
    this->portalBits = nullptr;
    this->transformer = nullptr;
    this->linkedState = nullptr;
    this->linkedCount = 0;
    this->extraData = nullptr;

    if (alignedVisibility->linkedTransformer != nullptr
        && alignedVisibility->linkedTransformer == alignedVisibility->storedTransformer)
    {
        queryContext.error = 3;
        return;
    }

    if (alignedVisibility->visibilityMask)
    {
        this->visibilityMask = alignedVisibility->visibilityMask;
        Umbra::MaskWordCount maskWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
        memset((this->visibilityMask), 0, __int64(maskWords.value) * 4);
    }

    if (this->firstArray != nullptr || this->visibilityMask != nullptr)
    {
        // Q14: Keep the allocation length separate from the count in the array prefix.
        Umbra::MaskWordCount wordCount = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
        const int numItems = this->queryContext->queryData->limits->objectCount;
        Umbra::AllocatedBits* allocated = static_cast<Umbra::AllocatedBits*>(
            this->queryContext->stackAllocator().allocate(
                4LL * ((numItems + 31) >> 5) + 16, nullptr));
        allocated->wordCount = wordCount.value;
        this->visibilityBits = allocated->words();

        Umbra::ExcludedIndices* excluded = alignedVisibility->excludedIndices;
        if (excluded != nullptr)
        {
            excluded = reinterpret_cast<Umbra::ExcludedIndices*>(
                (reinterpret_cast<uintptr_t>(excluded) + 7) & ~uintptr_t(7));
            Umbra::MaskWordCount excludedWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
            memset((this->visibilityBits), 255, __int64(excludedWords.value) * 4);
            int index = 0;
            if (Umbra_UserList_int_getSize(excluded, true) > 0)
            {
                do
                {
                    const long long excludedIndex = excluded->items[index];
                    ++index;
                    uint32_t* bits = this->visibilityBits;
                    const long long word = excludedIndex >> 5;
                    const unsigned int mask = ~(1u << (static_cast<int>(excludedIndex) & 31));
                    bits[word] &= mask;
                    bits[word] &= mask;
                }
                while (index < Umbra_UserList_int_getSize(excluded, true));
            }
        }
        else
        {
            Umbra::MaskWordCount clearedWords = { (this->queryContext->queryData->limits->objectCount + 31) >> 5 };
            memset((this->visibilityBits), 0, __int64(clearedWords.value) * 4);
        }

        if (this->firstArray != nullptr)
        {
            this->firstArray->reservedCount = 0;
        }

        if (alignedVisibility->optionalMask)
        {
            this->optionalMaskInfo = Umbra::MaskInfo(alignedVisibility->optionalMask,
                Umbra::MaskSize(this->queryContext->queryData->limits->objectCount));
        }

        if (alignedVisibility->portalMask)
        {
            this->portalMaskInfo = Umbra::MaskInfo(alignedVisibility->portalMask,
                Umbra::MaskSize(this->firstArray->count));
        }
    }

    if (this->secondArray != nullptr)
    {
        // Q14: Keep the allocation length separate from the count in the array prefix.
        Umbra::MaskWordCount portalWordCount = { (this->queryContext->queryData->limits->clusterCount + 31) >> 5 };
        const int numItems = this->queryContext->queryData->limits->clusterCount;
        Umbra::AllocatedBits* allocated = static_cast<Umbra::AllocatedBits*>(
            this->queryContext->stackAllocator().allocate(
                4LL * ((numItems + 31) >> 5) + 16, nullptr));
        allocated->wordCount = portalWordCount.value;
        this->portalBits = allocated->words();
        Umbra::MaskWordCount portalWords = { (this->queryContext->queryData->limits->clusterCount + 31) >> 5 };
        memset((this->portalBits), 0, __int64(portalWords.value) * 4);
        this->secondArray->reservedCount = 0;
    }

    if (alignedVisibility->storedTransformer != nullptr)
    {
        Umbra::Transformer* aligned = reinterpret_cast<Umbra::Transformer*>(
            (reinterpret_cast<uintptr_t>(alignedVisibility->storedTransformer) + 15) & ~uintptr_t(15));
        this->transformer = aligned;
        void* linkedTarget = includeTransform ? aligned->storage : nullptr;
        aligned->active = NVAPI_ACTIVE;
        static_cast<RenderStateBlock&>(*aligned) = transformer;
        aligned->linkedState = linkedTarget;
        aligned->linkedCount = 0;
    }

    if (alignedVisibility->linkedTransformer != nullptr)
    {
        Umbra::Transformer* linked = reinterpret_cast<Umbra::Transformer*>(
            (reinterpret_cast<uintptr_t>(alignedVisibility->linkedTransformer) + 15) & ~uintptr_t(15));
        if (linked->active)
        {
            this->linkedState = linked->linkedState;
            this->linkedCount = linked->linkedCount;
        }
    }
}
}   // namespace ns_Umbra_VisibilityResult_ctor

// @f4 0x1428fea60
namespace ns_Umbra_VisibilityResult_dtor {
// src: Umbra stack buffer reset; reconstructed from disassembly.

namespace Umbra {
class StackAlloc {
public:
    void deallocate(void* ptr);
};
}

struct UmbraAlloc {
    char pad0[8];
    Umbra::StackAlloc m_stack;
    char pad1[0x28];
    int m_flags;
};

struct UmbraBuffer {
    char pad0[8];
    int m_size;
    int m_capacity;
};

struct VisibilityState {
    UmbraAlloc* m_alloc;
    UmbraBuffer* m_earlier0;
    UmbraBuffer* m_earlier1;
    void* m_buf0;
    void* m_pad20;
    void* m_buf1;
    void* m_buf2;
    char pad38[0x30];
    void* m_scratch;
};

void Umbra_VisibilityResult_dtor(VisibilityState* state)
{
    if (state->m_scratch) {
        memcpy(state->m_scratch, state->m_buf2, 0x5a0);
        if (state->m_buf2) {
            state->m_alloc->m_stack.deallocate(state->m_buf2);
        }
    }
    if (state->m_buf1) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf1 - 0x10);
    }
    if (state->m_buf0) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf0 - 0x10);
    }
    if (state->m_earlier0 && state->m_earlier0->m_capacity > state->m_earlier0->m_size) {
        state->m_alloc->m_flags = 2;
    }
    if (state->m_earlier1 && state->m_earlier1->m_capacity > state->m_earlier1->m_size) {
        state->m_alloc->m_flags = 2;
    }
}
}   // namespace ns_Umbra_VisibilityResult_dtor
