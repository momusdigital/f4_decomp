// Functions of bscore/BSTSmallArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141b11d20  bscore/BSTSmallArray.cpp:226
// UnitTestBSTSmallArray: self-test of the small-buffer array (three floats kept inline): pushes, inserts, removes
// (ordered and unordered), grows, writes by index and front/back, then destroys the array.

void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// The heap block of a small-buffer array: up to N bytes live inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char buffer[N];
    };
};

template <class T, class Allocator>
struct SmallArray : Allocator, BSTArrayBase {
    SmallArray()
    {
        this->capacity = 0;
        this->local = 1;
        BSTArrayBase_ctor(this);
    }
    ~SmallArray()
    {
        Clear();
        FreeMemory();
        FreeMemory();
        BSTArrayBase_dtor(this);
    }
    T* Data()
    {
        if (this->local)
            return (T*)this->buffer;
        return (T*)this->heap;
    }
    void Clear()
    {
        if (Data())
            size = 0;
    }
    void FreeMemory()
    {
        if (Data()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
    }
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        T* p = Data() + index;
        if (p)
            *p = value;
    }
    void Insert(uint32_t index, const T& value)
    {
        if (InsertSlot(this->capacity, index)) {
            T* p = Data() + index;
            if (p)
                *p = value;
        }
    }
    void Append(uint32_t count, const T& value)
    {
        if (Resize(this->capacity, size + count)) {
            T* p = Data() + size;
            for (uint32_t i = 0; i < count; ++i) {
                T* q = p + i;
                if (q)
                    *q = value;
            }
            size += count;
        }
    }
    void Remove(uint32_t index, uint32_t count)
    {
        if (count == size) {
            Clear();
        } else {
            Move(index, index + count, size - index - count);
            size -= count;
        }
    }
    void RemoveUnordered(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        Move(index, size - moved, moved);
        size -= count;
    }
    void PopBack() { --size; }
    bool Resize(uint32_t capacity, uint32_t newSize)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_SetAllocSize(this, allocator, capacity, newSize, sizeof(T));
    }
    void Move(uint32_t dest, uint32_t src, uint32_t count) { MoveItems(Data(), dest, src, count, sizeof(T)); }
    bool InsertSlot(uint32_t capacity, uint32_t index)
    {
        T* data = Data();
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase_InsertUninitialized(this, allocator, data, capacity, index, sizeof(T));
    }
    T& operator[](uint32_t index) { return Data()[index]; }
    T& Front() { return Data()[0]; }
    T& Back() { return Data()[size - 1]; }
};

void UnitTestBSTSmallArray()
{
    SmallArray<float, BSTSmallArrayHeapAllocator<12> > floatArray;
    floatArray.PushBack(1.0f);
    floatArray.PushBack(2.0f);
    floatArray.PushBack(3.0f);
    floatArray.PushBack(4.0f);
    floatArray.Remove(0, 1);
    floatArray.Insert(0, 1.0f);
    floatArray.RemoveUnordered(0, 2);
    floatArray.Append(3, 5.0f);
    floatArray[3] = 55.0f;
    floatArray[4] = 55.0f;
    floatArray[3] = 6.0f;
    floatArray[4] = 7.0f;
    floatArray.Remove(1, 3);
    floatArray.Insert(0, 2.0f);
    floatArray.Insert(0, 1.0f);
    floatArray.Insert(3, 6.0f);
    floatArray.Insert(3, 5.0f);
    floatArray.Insert(3, 4.0f);
    floatArray.PopBack();
    floatArray.RemoveUnordered(0, 1);
    floatArray.RemoveUnordered(0, 1);
    floatArray.Front() = 7.0f;
    floatArray.Back() = 2.0f;
}
