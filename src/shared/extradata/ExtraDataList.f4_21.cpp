// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSTArrayConstIterator.h"

// @f4 0x1400a3d70  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class ExtraFollower {
public:
    struct FollowerInfo {
        uint32_t refHandle;
        float followDistance;
        FollowerInfo(const FollowerInfo& other) : refHandle(other.refHandle), followDistance(other.followDistance) {}
    };
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (!size) return nullptr;
        return static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        // Q14: Select the end pointer before constructing the iterator.
        return size ? static_cast<const T*>(this->data) + size : nullptr;
    }
    bool SetAllocSize(uint32_t count) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::SetAllocSize(allocator, this->capacity, count, sizeof(T));
    }
    uint32_t Add(const T& item) {
        uint32_t index = AddUninitialized();
        if (index != UINT32_MAX)
            ConstructItems(index, 1, item);
        return index;
    }
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

private:
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
    }
    void ConstructItems(uint32_t index, uint32_t count, const T& item) {
        T* slot = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i, ++slot)
            new (slot) T(item);
    }
};

// src: PC_PDB_2019 0x1400a3d70
template <>
template <>
bool BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>::AppendTo<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>(
    BSTArray<ExtraFollower::FollowerInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    const uint32_t needed = size + arDestArray.size;
    // Q14: Carry the reserve result through the copy loop.
    const bool reserved = arDestArray.capacity >= needed || arDestArray.SetAllocSize(needed);
    if (reserved) {
        for (const auto& item : *this)
            arDestArray.Add(item);
    }
    return reserved;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
