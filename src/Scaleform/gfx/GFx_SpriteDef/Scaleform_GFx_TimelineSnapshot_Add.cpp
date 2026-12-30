// src: Scaleform GFx 4.3.28, Src/GFx/GFx_SpriteDef.cpp, TimelineSnapshot::Add;
//      Src/GFx/GFx_SpriteDef.h (TimelineSnapshot), Kernel/SF_ListAlloc.h, Kernel/SF_List.h, Kernel/SF_Array.h
// src: PC_PDB_2019 0x142314a20
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned char UByte;
typedef unsigned char UInt8;

typedef unsigned __int64 size_t;
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}
extern "C" void* memmove(void* d, const void* s, UPInt n);

namespace Scaleform {

namespace Alg {

template<class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(val, arr[middle]))
        {
            len = half;
        }
        else
        {
            first = middle + 1;
            len   = len - half - 1;
        }
    }
    return (UPInt)first;
}

template<class Array, class Value, class Less>
UPInt UpperBound(const Array& arr, const Value& val, Less less)
{
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

}

template<class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class O = T>
struct List
{
    ListNode<T> Root;
    void PushBack(T* pnode)
    {
        pnode->pPrev = Root.pPrev;
        pnode->pNext = (T*)&Root;
        Root.pPrev->pNext = pnode;
        Root.pPrev = pnode;
    }
};

struct ArrayDefaultPolicy { UPInt Capacity; };
template<class T, int SID> struct AllocatorDH_POD { };
template<class T, int SID> struct AllocatorDH
{
    static void Construct(void* p) { ::new(p) T; }
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
    void Resize(UPInt newSize);
};

template<class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    ArrayData Data;
    UPInt GetSize() const { return Data.Size; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
            memmove(Data.Data + index + 1, Data.Data + index, (Data.Size - 1 - index) * sizeof(ValueType));
        Data.Data[index] = val;
    }
};

template<class T, int SID>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, ArrayDefaultPolicy> >
{
};

template<class T, int PageSize, class Allocator> class ListAllocBase
{
public:
    T* Alloc()
    {
        T* ret = allocate();
        Allocator::Construct(ret);
        return ret;
    }
    void* FirstPage;
    void* LastPage;
    unsigned NumElementsInPage;
    void* FirstEmptySlot;
    void* pHeapOrPtr;
private:
    T* allocate();
};

template<class T, int PageSize, int SID>
class ListAllocDH : public ListAllocBase<T, PageSize, AllocatorDH<T, SID> >
{
};

namespace GFx {

class GFxPlaceObjectBase;

class TimelineSnapshot {
public:
    struct SourceTags
    {
        GFxPlaceObjectBase*         pMainTag;
        GFxPlaceObjectBase*         pMatrixTag;
        GFxPlaceObjectBase*         pCxFormTag;
        GFxPlaceObjectBase*         pFiltersTag;
        GFxPlaceObjectBase*         pBlendModeTag;
        GFxPlaceObjectBase*         pDepthTag;
        GFxPlaceObjectBase*         pClipDepthTag;
        GFxPlaceObjectBase*         pRatioTag;
        GFxPlaceObjectBase*         pCharIdTag;
        GFxPlaceObjectBase*         pClassNameTag;
        SourceTags()
            : pMainTag(0), pMatrixTag(0), pCxFormTag(0), pFiltersTag(0),
            pBlendModeTag(0), pDepthTag(0), pClipDepthTag(0),
            pRatioTag(0), pCharIdTag(0), pClassNameTag(0) {}
    };
    struct SnapshotElement : public ListNode<SnapshotElement>
    {
        unsigned                    CreateFrame;
        int                         Depth;
        SourceTags                  Tags;
        UInt8                       PlaceType;
        UInt8                       Flags;

        SnapshotElement()
            :CreateFrame(~0u), PlaceType(255), Flags(0) {}
    };

    ListAllocDH<SnapshotElement, 50, 2>        SnapshotHeap;
    ArrayDH_POD<SnapshotElement*, 2>           SnapshotSortedArray;
    List<SnapshotElement>                      SnapshotList;

    SnapshotElement* Add(int depth);
private:
    static int DepthLess(int depth, const SnapshotElement* pse)
    {
        return (depth < pse->Depth);
    }
};

TimelineSnapshot::SnapshotElement* TimelineSnapshot::Add(int depth)
{
    SnapshotElement* pe = SnapshotHeap.Alloc();
    if (pe)
    {
        SnapshotList.PushBack(pe);
        pe->Depth = depth;

        UPInt i = Alg::UpperBound(SnapshotSortedArray, depth, DepthLess);
        SnapshotSortedArray.InsertAt((UPInt)i, pe);
        return pe;
    }
    return 0;
}

}}
