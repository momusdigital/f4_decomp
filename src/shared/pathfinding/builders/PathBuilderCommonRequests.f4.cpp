// Functions of shared/pathfinding/builders/PathBuilderCommonRequests in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "types/BSVirtualPathingNode.h"
#include "types/BSPathingNode.h"
#include "types/PathingRequestStopMoving.h"

// @f4 0x140799fe0  bspathfinding/BSPathfind.h:563
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestRotate {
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
};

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
unsigned int BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>>* a_this, BSPathingLocation a_location);
unsigned int BSTArray_Add_BSPathingNode(BSTArray<BSPathingNode, BSTArrayHeapAllocator>* a_this, BSPathingLocation a_location, NiPoint3 a_point);

extern const NiPoint3 NiPoint3_ZERO;   // the point every node of a zero length path is placed at
unsigned int PathingRequestRotate_GetClassType();   // PathingRequestRotate::GetClassType

namespace
{
    // A path of zero length: the request's location twice in the solution's virtual nodes and twice in its nodes.
    bool BuildZeroLengthPath(const BSTSmartPointer<BSPathingRequest>& a_request, BSTSmartPointer<BSPathingSolution>& a_solution)
    {
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        a_solution.pPtr->SetLoadedVirtualNodeIndices(0, 1);
        NiPoint3 point = NiPoint3_ZERO;
        BSTArray_Add_BSPathingNode(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
        BSTArray_Add_BSPathingNode(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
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


// AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>: the builder's own BuildPath is inlined
class RotatePathBuilderFactory : public IPathBuilderFactoryBase, public PathBuilderRotatePath
{
public:
    virtual bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestRotate(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const;   // src: PC_PDB_2019 0x140799fe0 (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>::BuildPath)
};

bool RotatePathBuilderFactory::AutoRegisterPathBuilderFactory_BuildPath_PathingRequestRotate(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool result;
    if (aspRequest && aspRequest->GetClassType() == PathingRequestRotate_GetClassType())   // PathingRequestRotate::GetClassType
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
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestRotate
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14079a0e0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestStopMoving {
// BSPathingRequest: vtable, reference count at +8, location at +0x10 (PC_PDB_2019 layout)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;        // slot 1
    volatile long iRefCount;                     // 0x8
};


// BSPathingSolution: no vtable, reference count at +0
class BSPathingSolution
{
public:
    ~BSPathingSolution();                        // 0x14249c4f0
    void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }
    volatile long iRefCount;                     // 0x0
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* a_ptr)
    {
        if (a_ptr)
            _InterlockedIncrement(&a_ptr->iRefCount);
    }
    static void Release(T* a_ptr)
    {
        if (a_ptr && _InterlockedDecrement(&a_ptr->iRefCount) == 0)
            delete a_ptr;
    }
};

// The solution travels by value (the caller's copy, destroyed here).
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_pPtr = nullptr) : pPtr(a_pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& a_rhs) : pPtr(a_rhs.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* pPtr;                                     // 0x0
};

// A request pointer handed to a builder by const&; its holder counts the reference by hand (Q14: shaped for the bytes).
struct BSTPathingRequestRef
{
    BSPathingRequest* pPtr;                      // 0x0
};

unsigned int PathingRequestStopMoving_GetClassType();                    // PathingRequestStopMoving::GetClassType
bool BuildZeroLengthPath(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution);   // BuildZeroLengthPath

// The builder of the zero-length path (its BuildPath is inlined into the factory below)
class PathBuilderStopMovingPath
{
public:
    bool BuildPath(const BSTPathingRequestRef& arRequest, BSTSmartPointer<BSPathingSolution>& arSolution) const
    {
        BSPathingRequest* pRequest = arRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        bool bResult = BuildZeroLengthPath(spRequest, arSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
        return bResult;
    }
};

// src: PC_PDB_2019 0x14079a0e0
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestStopMoving(const void* thisPtr, const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution)
{
    bool bResult;
    if (aspRequest.pPtr && aspRequest.pPtr->GetType() == PathingRequestStopMoving_GetClassType())
    {
        BSPathingRequest* pRequest = aspRequest.pPtr;
        BSTPathingRequestRef spRequest = { pRequest };
        if (pRequest)
            _InterlockedIncrement(&pRequest->iRefCount);
        PathBuilderStopMovingPath builder;
        bResult = builder.BuildPath(spRequest, aspRetSolution);
        // Q14: the reference is released through the pointer, not reloaded from spRequest
        if (pRequest && _InterlockedDecrement(&pRequest->iRefCount) == 0)
            delete pRequest;
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestStopMoving
