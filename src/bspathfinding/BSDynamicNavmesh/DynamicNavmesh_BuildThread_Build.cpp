#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "shared/NavMeshInfo.h"
#include "shared/TESChildCell.h"
#include "shared/BSEventFlag.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshClosedDoorInfo.h"

// src: PC_PDB_2019 0x1400030d0 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (base, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment operators, the dereference and the
// arrow): the count is the object's reference-counted base
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(const BSTSmartPointer& arspOther);
    BSTSmartPointer(BSTSmartPointer&& arspOther);
    BSTSmartPointer(T* apPtr);
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* apOldPtr = pPtr;
        if (apRhs != apOldPtr)
        {
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(apOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
    const BSTSmartPointer& operator=(BSTSmartPointer&& aRhs);

    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* GetPtr() const;

    T* pPtr;
};




// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin and
// end, operator[], AddUninitialized, Add and Clear with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray();
    ~BSTArray();

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    BSTArrayConstIterator<T> begin() const;
    BSTArrayConstIterator<T> end() const;

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const;

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            T* pItem = &(*this)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
        return uiIndex;
    }

    void Clear(bool abFreeMemory = true)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(QBuffer()) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItem[i].~T();
    }
};

// src: PDB 1.10.155 (class BSScrapArray: base BSTArray over the scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BSNavmeshInfo;
class BSNavmeshObstacleData;
class BSNavmeshObstacleUndoData;
struct BSNavmeshTriangleDoorPortal;
struct BSNavmeshWaypoint;
class TESObjectCELL;

// src: PDB 1.10.155 (base, the destructor, virtual slot 1, the size, 0x10)
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
};

// src: PDB 1.10.155 (the constructor, members at their offsets, the size, 0x30)
struct BSNavmeshGrid
{
    BSNavmeshGrid();

    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;
};

// src: PDB 1.10.155 (member at its offset, the size, 0xc)
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155 (static member, members at their offsets, GetFlag with its parameter, the size, 0x18)
struct BSNavmeshTriangle
{
    bool GetFlag(unsigned int aFlag) const { return (TriangleFlags >> aFlag) & 1; }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// BSNavmeshTriangle::fMinHeightS (PDB name; the shared symbol map does not bind it yet)
extern float BSNavmeshTriangle_fMinHeightS;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, GetTriangleCount, the members at
// their offsets and the size, 0x208; the maps are gaps named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    struct DisabledLink;

    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned int GetTriangleCount() const { return Triangles.size; }
    BSNavmeshVertex* GetVertex(unsigned short asVertexIndex);
    BSNavmeshTriangle* GetTriangle_Safe(unsigned short asTriangleIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    unsigned char unknown0a0[0x30];
    BSNavmeshGrid MeshGrid;
    BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator> Obstacles;
    unsigned char unknown118[0x8];
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    unsigned char unknown138[0x90];
    BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    BSNavmeshInfo* pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
};


// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides declared, the size, 0x230)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    NavMesh();

    virtual ~NavMesh();
    virtual void Save();
    virtual bool SavesBefore(TESForm* apForm);
    virtual bool SavesBefore(FORM* apGroupFORM);
    virtual void ProcessBeforeSave();
    virtual TESObjectCELL* GetSaveParentCell() const;
    virtual unsigned int QNavmeshID() const;

    void MakeCopy(BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;
};

// src: PC_PDB_2019 0x14255b100, 0x14255b140, 0x14255b1a0; src: PDB 1.10.155 (the destructor, the constructor,
// CutNavmesh with its parameters, members at their offsets, the size, 0x28)
class BSNavmeshObstacleCutter
{
public:
    BSNavmeshObstacleCutter();
    ~BSNavmeshObstacleCutter();

    bool CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, const bool abRemoveOverlapped,
                    const bool abAddUndoData);

    NiPointer<BSNavmeshObstacleData> spObstacle;
    BSNavmeshObstacleUndoData* pUndoData;
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;
};

// src: PDB 1.10.155 (the base, virtual slot 1, the size, 0x50; the members are one gap named by their offset)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};


// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_NM_PATH = 0x4a
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace DynamicNavmesh
{
    class BuildTask;

    // src: PDB 1.10.155 (base, the constructor, members at their offsets, the size, 0xb8; the nested records)
    class BuildThread : public BSThread
    {
    public:
        struct InjectedNavmeshRecord;
        struct NavmeshReplacementRecord;

        BuildThread();

        void Build();

    private:
        void InjectNewNavmeshes();
        void ConnectExternalPortals();
        void CutInjectedNavmeshes();

    public:
        BSTArray<NavmeshReplacementRecord, BSTArrayHeapAllocator> CurrentNavmeshReplacementsA;      // 50
        BSTArray<InjectedNavmeshRecord, BSTArrayHeapAllocator> InjectedNavmeshesA;                  // 68
        BSTArray<NavMeshInfo*, BSTArrayHeapAllocator> PreviousInjectedNavmeshesA;                   // 80
        BSEventFlag HasWork;                                                                        // 98
        BSEventFlag WorkComplete;                                                                   // a0
        BSTSmartPointer<BuildTask, BSTSmartPointerIntrusiveRefCount> spBuildTask;                 // a8
        bool Exiting;                                                                               // b0
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x20)
    struct BuildThread::InjectedNavmeshRecord
    {
        unsigned int uiNavmeshID;
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x30)
    struct BuildThread::NavmeshReplacementRecord
    {
        NavMeshInfo* pInfo;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spOriginalNavmesh;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
    };

    // src: PC_PDB_2019 0x1424d95a0
    void BuildThread::Build()
    {
        AutoMemContext memContext(MC_NM_PATH, false, __FILE__, __LINE__);

        for (InjectedNavmeshRecord& record : InjectedNavmeshesA)
        {
            if (record.pInfo)
                PreviousInjectedNavmeshesA.Add(record.pInfo);
        }

        InjectedNavmeshesA.Clear(true);

        for (NavmeshReplacementRecord& record : CurrentNavmeshReplacementsA)
        {
            if (record.spObstaclesA.size > 0)
            {
                record.spNewNavmesh = new NavMesh;

                record.spOriginalNavmesh->MakeCopy(record.spNewNavmesh);

                unsigned short usTriangleCount = static_cast<unsigned short>(record.spNewNavmesh->GetTriangleCount());
                // Q14: the game counts with a signed 16-bit index (movsx for the compare) and indexes the triangles with
                // it as an unsigned 16-bit triangle index (movzx)
                for (short sTriangleIndex = 0; sTriangleIndex < usTriangleCount; ++sTriangleIndex)
                    record.spNewNavmesh->Triangles[(unsigned short)sTriangleIndex].fHeight = BSNavmeshTriangle_fMinHeightS;
            }
        }

        BSNavmeshObstacleCutter cutter;
        for (NavmeshReplacementRecord& record : CurrentNavmeshReplacementsA)
        {
            if (record.spNewNavmesh.pPtr && record.spNewNavmesh->GetTriangleCount() > 0)
            {
                for (NiPointer<BSNavmeshObstacleData>& spObstacle : record.spObstaclesA)
                    cutter.CutNavmesh(*record.spNewNavmesh, spObstacle, true, false);
            }
        }

        InjectNewNavmeshes();
        ConnectExternalPortals();
        CutInjectedNavmeshes();
    }
}
