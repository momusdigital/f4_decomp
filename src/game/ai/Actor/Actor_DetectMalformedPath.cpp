#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BSPathingStreamRead.h"

// src: PC_PDB_2019 0x140d98f10

template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingSpace;
class BSPathingStreamWrite;
class BSPathingNumericIDVisitor;
class bhkWorld;

struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        if (arspOther.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    bool operator!=(const BSTSmartPointer& arspOther) const { return pPtr != arspOther.pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x140003110
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& arStream) const = 0;
    virtual void Read(BSPathingStreamRead& arStream) = 0;
    virtual void FixupNumericID(BSPathingNumericIDVisitor& arVisitor) = 0;
    virtual bool IsEqual(const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& arspCell) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace, BSTSmartPointerIntrusiveRefCount>& arspSpace) const = 0;
    virtual bhkWorld* GetBhkWorld() const = 0;
    virtual bool QValid() const = 0;
    virtual bool QAttached() const = 0;
};

class BSPathingLocation
{
public:
    const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& GetCell() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t spActionAtNode_pPtr;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();

    uint8_t unk08[0x88];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
};

class ActorMover
{
public:
    bool IsPathing() const;
    bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution) const;
};

class Actor
{
public:
    ActorMover* GetCurrentActorMover() const;
    bool DetectMalformedPath(NiPoint3& arFirstValidNodePos);
};

// src: PC_PDB_2019 0x140d98f10
bool Actor::DetectMalformedPath(NiPoint3& arFirstValidNodePos)
{
    bool bMalformedPath = false;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> sppathingsolution;
    if (GetCurrentActorMover()->IsPathing() &&
        GetCurrentActorMover()->GetCurrentSolution(sppathingsolution) &&
        sppathingsolution->CurrentPathingNodes.QSize() > 1)
    {
        bool bFoundAttachedCell = false;
        BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spPreviousCell;
        for (unsigned int uiIndex = 0; uiIndex < sppathingsolution->CurrentPathingNodes.QSize(); ++uiIndex)
        {
            BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell = sppathingsolution->CurrentPathingNodes[uiIndex].Location.GetCell();
            if (spCell != spPreviousCell)
            {
                spPreviousCell = spCell;
                if (!bFoundAttachedCell && spCell->QAttached())
                {
                    bFoundAttachedCell = true;
                }
                else if (spCell->QAttached())
                {
                    bMalformedPath = true;
                    bFoundAttachedCell = false;
                    // Q14: copy through a local NiPoint3 so the compiler transfers x, y, z via XMM registers
                    NiPoint3 kNodePos = sppathingsolution->CurrentPathingNodes[uiIndex].Location.Location;
                    arFirstValidNodePos = kNodePos;
                }
            }
        }
    }
    return bMalformedPath;
}
