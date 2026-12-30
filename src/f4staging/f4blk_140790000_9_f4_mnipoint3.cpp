// src/f4staging/f4blk_140790000_9_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x140799fe0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140799fe0 {
#define NIPOINT3_SPECIAL_MEMBERS

// The pathing request and solution types (PC_PDB_2019 layouts, not yet in include/). Both count their references
// themselves: the request keeps its vtable in front of the count, the solution keeps two node arrays behind it.
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&m_uiRefCount); }
    volatile long m_uiRefCount;   // 0x0
    unsigned int pad_0004;   // 0x4
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    inline static void Acquire(T* a_ptr) { if (a_ptr) a_ptr->IncRef(); }
    inline static void Release(T* a_ptr) { if (a_ptr && a_ptr->DecRef() == 0) delete a_ptr; }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& a_other) : pPtr(a_other.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& a_other) : pPtr(static_cast<T*>(a_other.pPtr)) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;   // 0x0
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetClassType() const;

    BSPathingLocation location;   // 0x10
};

class PathingRequestRotate : public BSPathingRequest
{
public:
    static unsigned int GetClassType();   // 0x140798180 (the map binds no name to it: called as FUN_140798180 below)
};

class BSVirtualPathingNode;
class BSPathingNode;
template <int N> class BSTSmallArrayHeapAllocator;
template <> class BSTSmallArrayHeapAllocator<1>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x80];   // 0x0: the array's own storage for a few items
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    void SetLoadedVirtualNodeIndices(int a_first, int a_last);   // 0x14249cb80
    void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>> virtualNodes;   // 0x8
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;   // 0x90
};

// BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>>::Add(BSPathingLocation) and
// BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add(BSPathingLocation, NiPoint3): the arrays' own Add members.
unsigned int FUN_140288d40(BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>>* a_this, BSPathingLocation a_location);
unsigned int FUN_1407990d0(BSTArray<BSPathingNode, BSTArrayHeapAllocator>* a_this, BSPathingLocation a_location, NiPoint3 a_point);

extern const NiPoint3 DAT_145c08da0;   // the point every node of a zero length path is placed at
unsigned int FUN_140798180();   // PathingRequestRotate::GetClassType

namespace
{
    // A path of zero length: the request's location twice in the solution's virtual nodes and twice in its nodes.
    bool BuildZeroLengthPath(const BSTSmartPointer<BSPathingRequest>& a_request, BSTSmartPointer<BSPathingSolution>& a_solution)
    {
        FUN_140288d40(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        FUN_140288d40(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        a_solution.pPtr->SetLoadedVirtualNodeIndices(0, 1);
        NiPoint3 point = DAT_145c08da0;
        FUN_1407990d0(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
        FUN_1407990d0(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
        return true;
    }

    class PathBuilderRotatePath
    {
    public:
        virtual bool BuildPath(const BSTSmartPointer<PathingRequestRotate>& a_request, BSTSmartPointer<BSPathingSolution>& a_solution) const
        {
            return BuildZeroLengthPath(a_request, a_solution);
        }
    };
}

class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const = 0;
};

// AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>: the builder's own BuildPath is inlined
class RotatePathBuilderFactory : public IPathBuilderFactoryBase, public PathBuilderRotatePath
{
public:
    virtual bool FUN_140799fe0(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const;   // src: PC_PDB_2019 0x140799fe0 (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>::BuildPath)
};

bool RotatePathBuilderFactory::FUN_140799fe0(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool result;
    if (aspRequest && aspRequest->GetClassType() == FUN_140798180())   // PathingRequestRotate::GetClassType
    {
        BSTSmartPointer<PathingRequestRotate> spRequest(aspRequest);
        result = PathBuilderRotatePath::BuildPath(spRequest, aspRetSolution);
    }
    else
    {
        result = false;   // Q14: the result is assigned in both arms and returned once, as the game's single epilogue shows
    }
    return result;
}
}   // namespace f4m_140799fe0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
