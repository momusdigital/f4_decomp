#include "f4_common.h"

namespace Scaleform {

class MemoryHeap {
    virtual ~MemoryHeap();
    virtual void HeapSlot01() = 0;
    virtual void HeapSlot02() = 0;
    virtual void HeapSlot03() = 0;
    virtual void HeapSlot04() = 0;
    virtual void HeapSlot05() = 0;
    virtual void HeapSlot06() = 0;
    virtual void HeapSlot07() = 0;
    virtual void HeapSlot08() = 0;
    virtual void HeapSlot09() = 0;

public:
    struct AllocInfo;
    virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* memory, size_t size) = 0;
    virtual void Free(void* memory) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountVImpl {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorLH_POD;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    Policy SizePolicy;

    void Reserve(const void* heapAddress, size_t capacity);

    void ResizeNoConstruct(const void* heapAddress, size_t newSize) {
        if (newSize < Size) {
            if (newSize < (SizePolicy.Capacity >> 1))
                Reserve(heapAddress, newSize);
        } else if (newSize > SizePolicy.Capacity) {
            Reserve(heapAddress, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayData : ArrayDataBase<T, Allocator, Policy> {
    void PushBack(const T& value) {
        const size_t newSize = this->Size + 1;
        this->ResizeNoConstruct(this, newSize);
        this->Data[newSize - 1] = value;
    }
};

template <class DataType>
class ArrayBase {
protected:
    DataType Data;

public:
    size_t GetSize() const { return Data.Size; }
};

template <class T, int Stat, class Policy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Stat>, Policy> > {
public:
    void PushBack(const T& value) { this->Data.PushBack(value); }
};

template <class T, int StaticCount, int Stat>
class ArrayStaticBuffPOD {
    MemoryHeap* pHeap;
    size_t Size;
    size_t Capacity;
    T StaticBuffer[StaticCount];
    T* Data;

public:
    const T& operator[](size_t index) const { return Data[index]; }
};

namespace Render {

struct ComplexFill : RefCountVImpl {};

struct FillStyleType {
    unsigned Color;
    Ptr<ComplexFill> pFill;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void GetFillStyle(unsigned style, FillStyleType* fill) const = 0;
};

class BitSet {
    unsigned Size;
    unsigned StaticWord;
    unsigned* Data;
    MemoryHeap* pHeap;

    void resize(unsigned size) {
        const unsigned oldWords = (Size + 31) >> 5;
        unsigned newWords = (size + 31) >> 5;
        if (newWords < oldWords * 2)
            newWords = oldWords * 2;
        if (newWords > oldWords) {
            if (Data == &StaticWord) {
                Data = static_cast<unsigned*>(pHeap->Alloc(newWords * sizeof(*Data)));
                Data[0] = StaticWord;
            } else {
                Data = static_cast<unsigned*>(pHeap->Realloc(Data, newWords * sizeof(*Data)));
            }
            memset(Data + oldWords, 0, (newWords - oldWords) * sizeof(*Data));
            Size = newWords << 5;
        }
    }

public:
    BitSet() : Size(32), StaticWord(0), Data(&StaticWord), pHeap(Scaleform_Memory_pGlobalHeap) {}
    ~BitSet() {
        if (Data != &StaticWord)
            pHeap->Free(Data);
    }
    unsigned Get(unsigned bit) const {
        return bit < Size ? (1u << (bit & 31)) & Data[bit >> 5] : 0u;
    }
    void Set(unsigned bit) {
        if (bit >= Size)
            resize(bit + 1);
        Data[bit >> 5] |= 1u << (bit & 31);
    }
};

class ShapeMeshProvider {
    struct TmpPathInfoType {
        unsigned PathType;
        unsigned Pos;
        unsigned Styles[3];
        unsigned EdgeCount;
    };
    struct DrawLayerType {
        unsigned StartPos;
        unsigned FillOffset;
        unsigned FillCount;
        unsigned StrokeStyle;
        unsigned Scale9GridType;
    };

    unsigned char MeshProviderState[0x28];
    ArrayLH_POD<DrawLayerType, 2> DrawLayers;
    ArrayLH_POD<unsigned, 2> FillToStyle;
    ShapeDataInterface* pShapeData;

    void countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths, size_t start,
                           size_t end, DrawLayerType* layer);
};

// src: PC_PDB_2019 0x1421dcd70
void ShapeMeshProvider::countComplexFills(const ArrayStaticBuffPOD<TmpPathInfoType, 32, 2>& paths,
                                          size_t i1, size_t i2, DrawLayerType* dl) {
    BitSet fills;
    const unsigned fillOffset = static_cast<unsigned>(FillToStyle.GetSize());
    dl->FillCount = 0;
    dl->FillOffset = fillOffset;

    for (size_t i = i1; i < i2; ++i) {
        unsigned style = paths[i].Styles[0];
        if (style == paths[i].Styles[1])
            continue;

        FillStyleType fill;
        if (style) {
            pShapeData->GetFillStyle(style, &fill);
            const unsigned fillIndex = fill.pFill.GetPtr() ? style : 0;
            if (!fills.Get(fillIndex)) {
                FillToStyle.PushBack(fillIndex);
                ++dl->FillCount;
                fills.Set(fillIndex);
            }
        }

        style = paths[i].Styles[1];
        if (style) {
            pShapeData->GetFillStyle(style, &fill);
            const unsigned fillIndex = fill.pFill.GetPtr() ? style : 0;
            if (!fills.Get(fillIndex)) {
                FillToStyle.PushBack(fillIndex);
                ++dl->FillCount;
                fills.Set(fillIndex);
            }
        }
    }
}

}  // namespace Render
}  // namespace Scaleform
