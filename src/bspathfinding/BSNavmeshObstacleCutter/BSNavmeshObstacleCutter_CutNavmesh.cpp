// src: PC_PDB_2019 0x14255b1a0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <float.h>
#include <math.h>
#include <string.h>
#include <new>
#define NDEBUG   // the release build leaves out the library's argument checks
#include <DirectXMath.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"

using namespace DirectX;

// Private stand-ins until include/ has these types; layouts from PC_PDB_2019 and the offsets this function reads.

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(T* p = 0) { pCur = p; }
    ~BSTArrayConstIterator() {}
    const T& operator*() const { return *pCur; }
    BSTArrayConstIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCur != arOther.pCur; }

protected:
    T* pCur;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* p = 0) : BSTArrayConstIterator<T>(p) {}
    T& operator*() const { return *this->pCur; }
    BSTArrayIterator& operator++() { ++this->pCur; return *this; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    BSTArrayIterator<T> end()
    {
        const unsigned int uiSize = size;
        return BSTArrayIterator<T>(uiSize == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiSize);
    }
    void Clear()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
    void Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(Allocator::QBuffer())[uiIndex]) T(aItem);
    }
};

// The hash map's scatter table. Q14: the names of the inline members and of the fields are ours where the game keeps no copy
inline int BSmemcpy(void* apDest, size_t auiDestSize, const void* apSource, size_t auiCount)
{
    return memcpy_s(apDest, auiDestSize, apSource, auiCount);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);

    template <class T> inline unsigned int CRC(const T& arData, unsigned int auiSeed)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, arData, auiSeed);
        return uiCRC;
    }
}


template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int Hash(const Key& arKey) { return BSCRC32::CRC(arKey, 0); }
};

template <class Key, class Value> struct BSTScatterTableKVStorageImpl
{
    BSTScatterTableKVStorageImpl(const Key& arKey, const Value& arValue) : key(arKey), value(arValue) {}
    const Key& QKey() const { return key; }
    const Value& QValue() const { return value; }
    void SetValue(const Value& arValue) { value = arValue; }

    Key key;       // 0x0
    Value value;   // 0x8
};

template <class Key, class Value, class Storage> struct BSTScatterTableEntry : public BSTScatterTableKVStorageImpl<Key, Value>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& arKey, const Value& arValue)
        : BSTScatterTableKVStorageImpl<Key, Value>(arKey, arValue), pNext(apNext) {}
    BSTScatterTableEntry* QNext() const { return pNext; }
    void SetNext(BSTScatterTableEntry* apNext) { pNext = apNext; }
    bool QEmpty() const { return pNext == 0; }
    void SetEmpty() { pNext = 0; }

    BSTScatterTableEntry* pNext;   // 0x10
};


template <class K, class V, class Storage, class HashPolicyT, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef HashPolicyT HashPolicy;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) const {}
    };
    struct AlwaysMatchFunctor
    {
        bool operator()(const Value&) const { return true; }
    };

    template <class Functor> bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
    Entry* GetNewEntry(Entry* apEntries);
    template <class Functor> bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& arKey, Functor& arFunctor);

    Entry* HashToEntry(Entry* apEntries, unsigned int auiHash) const { return &apEntries[auiHash & (uiCapacity - 1)]; }
    const Entry* HashToEntry(const Entry* apEntries, unsigned int auiHash) const { return &apEntries[auiHash & (uiCapacity - 1)]; }

    const Entry* GetAt(const Entry* apEntries, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apEntries)
        {
            const Entry* pEntry = HashToEntry(apEntries, auiHash);
            if (pEntry && !pEntry->QEmpty())
            {
                do
                {
                    if (pEntry->QKey() == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->QNext();
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class T> bool GetAt(const Entry* apEntries, unsigned int auiHash, const Key& arKey, T& arValue) const
    {
        const Entry* pEntry = GetAt(apEntries, auiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->QValue();
        return bFound;
    }

protected:
    static void DestructEntry(Entry* apEntry)
    {
        apEntry->SetEmpty();
        apEntry->~BSTScatterTableEntry();
    }

    unsigned int unk00;       // 0x0
    unsigned int uiCapacity;  // 0x4
    unsigned int uiFree;      // 0x8
    unsigned int uiLastFree;  // 0xc
    Entry* pSentinel;         // 0x10
};

// @f4-second-body 0x140744980
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apEntries, unsigned int auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
{
    bool bSet = false;
    if (apEntries)
    {
        Entry* pBucket = HashToEntry(apEntries, auiHash);
        if (pBucket->QEmpty())
        {
            new (pBucket) Entry(pSentinel, arKey, arValue);
            --uiFree;
            bSet = true;
        }
        else
        {
            Entry* pEntry = pBucket;
            do
            {
                if (pEntry->QKey() == arKey)
                {
                    arFunctor(pEntry->QValue());
                    pEntry->SetValue(arValue);
                    bSet = true;
                }
                else
                {
                    pEntry = pEntry->QNext();
                }
            } while (!bSet && pEntry != pSentinel);
            if (!bSet)
            {
                Entry* pNew = GetNewEntry(apEntries);
                if (pNew)
                {
                    Entry* pHome = HashToEntry(apEntries, HashPolicy::Hash(pBucket->QKey()));
                    if (pBucket == pHome)
                    {
                        new (pNew) Entry(pBucket->QNext(), arKey, arValue);
                        pBucket->SetNext(pNew);
                    }
                    else
                    {
                        Entry* pPrevious = pHome;
                        while (pPrevious->QNext() != pBucket)
                            pPrevious = pPrevious->QNext();
                        BSmemcpy(pNew, sizeof(Entry), pBucket, sizeof(Entry));
                        pPrevious->SetNext(pNew);
                        new (pBucket) Entry(pSentinel, arKey, arValue);
                    }
                    bSet = true;
                }
            }
        }
    }
    return bSet;
}

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const Key& arKey, Functor& arFunctor)
{
    bool bRemoved = false;
    if (apEntries)
    {
        Entry* pEntry = HashToEntry(apEntries, auiHash);
        if (!pEntry->QEmpty())
        {
            Entry* pPrevious = 0;
            do
            {
                if (pEntry->QKey() == arKey)
                {
                    if (!arFunctor(pEntry->QValue()))
                        break;
                    bRemoved = true;
                    Entry* pNext = pEntry->QNext();
                    if (pNext == pSentinel)
                    {
                        if (pPrevious)
                            pPrevious->SetNext(pSentinel);
                        DestructEntry(pEntry);
                    }
                    else
                    {
                        DestructEntry(pEntry);
                        BSmemcpy(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                        pNext->SetEmpty();
                    }
                    ++uiFree;
                }
                else
                {
                    pPrevious = pEntry;
                    pEntry = pEntry->QNext();
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;
    typedef typename Traits::HashPolicy HashPolicy;

    bool GetAt(const Key& arKey, Value& arValue) const { return Kernel::GetAt(pEntries, HashPolicy::Hash(arKey), arKey, arValue); }

    bool SetAt(const Key& arKey, const Value& arValue)
    {
        const unsigned int uiHash = HashPolicy::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(pEntries, uiHash, arKey, arValue, kFunctor))
            Rehash();
        return true;
    }

    bool RemoveAt(const Key& arKey)
    {
        typename Kernel::AlwaysMatchFunctor kFunctor;
        return Kernel::ConditionalRemoveAt(pEntries, HashPolicy::Hash(arKey), arKey, kFunctor);
    }

private:
    void Rehash();

    void* pAllocatorUnused;   // 0x18
    Entry* pEntries;          // 0x20
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned short, NiPointer<class BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<unsigned short>,
                                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>, BSTScatterTableDefaultKVStorage> >, 8> >
    ObstacleTable;

// Q14: stand-in for the hash map's empty traits base, which puts the table at 0x8
struct ObstacleMapTraits
{
    uint64_t unk00;   // 0x0
};

class ObstacleMap : public ObstacleMapTraits, public ObstacleTable
{
};

struct BSNavmeshVertex
{
    BSNavmeshVertex(const NiPoint3& arLocation) : Location(arLocation) {}   // Q14: stand-in constructor

    NiPoint3 Location;   // 0x0
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];   // 0x00
    unsigned short Triangles[3];  // 0x06
    unsigned int uiExtraInfo;     // 0x0c
    unsigned int uiFlags;         // 0x10
    unsigned int uiCover;         // 0x14

    bool IsDisabled() const { return ((uiFlags >> 5) & 1) != 0; }
    bool IsPortal(int aiEdge) const { return (uiFlags & (1 << aiEdge)) != 0; }
    unsigned short GetNeighbor(int aiEdge) const { return IsPortal(aiEdge) ? 0xFFFF : Triangles[aiEdge]; }
    int GetEdgeTo(unsigned short ausTriangle) const
    {
        for (int i = 0; i < 3; ++i)
        {
            if (!IsPortal(i) && Triangles[i] == ausTriangle)
                return i;
        }
        return -1;
    }
    void IncrementObstacleCount()
    {
        unsigned short usCount = static_cast<unsigned short>(((uiFlags >> 13) & 7) + 1);
        if (usCount > 7)
            usCount = 7;
        uiFlags = (uiFlags & 0xFFFF1FFF) | (usCount << 13);
    }
};

// Q14: aligned stand-in for the engine's point type: the game moves these points with aligned 16-byte moves, the kit
// NiPoint3A declares no alignment
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    AlignedPoint3A(const __m128& aV) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&x), aV); }
    AlignedPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    AlignedPoint3A& operator=(const AlignedPoint3A& pt) { XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&x), XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&pt.x))); return *this; }
    operator __m128() const { return XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&x)); }
    AlignedPoint3A operator*(float afScale) const { return AlignedPoint3A(XMVectorMultiply(XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A*>(&x)), XMVectorReplicate(afScale))); }
    AlignedPoint3A operator+(const AlignedPoint3A& pt) const { return AlignedPoint3A(XMVectorAdd(*this, pt)); }
    AlignedPoint3A operator-(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
    AlignedPoint3A operator-() const { return AlignedPoint3A(XMVectorSubtract(XMVectorZero(), *this)); }
};

class bhkNPCollisionObject;
class BSNavmeshObstacleCoverData;
class BSNavmeshObstacleData : public NiRefObject
{
public:
    bhkNPCollisionObject* pColObj;                    // 0x10
    BSNavmeshObstacleCoverData* spCoverData;                // 0x18
    AlignedPoint3A Center;                 // 0x20
    AlignedPoint3A hkRot;                  // 0x30
    NiMatrix3 OriginalOrientation;    // 0x40
    NiMatrix3 Orientation;            // 0x70
    AlignedPoint3A OriginalMin;            // 0xa0
    AlignedPoint3A OriginalMax;            // 0xb0
    AlignedPoint3A BoxMin;                 // 0xc0
    AlignedPoint3A BoxMax;                 // 0xd0
};

class BSNavmeshObstacleUndoData : public NiRefObject
{
public:
    BSNavmeshObstacleUndoData();
    virtual ~BSNavmeshObstacleUndoData();
    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    int iState;                                                      // 0x10
    NiPointer<BSNavmeshObstacleData> spObstacle;                     // 0x18
    unsigned int uiVertexCountBefore;                                // 0x20
    unsigned int uiVertexCountAdded;                                 // 0x24
    int iTriangleCountBefore;                                        // 0x28
    unsigned int uiTriangleCountAdded;                               // 0x2c
    unsigned int uiCoverEdgeCountBefore;                             // 0x30
    unsigned int uiCoverEdgeCountAdded;                              // 0x34
    BSTArray<unsigned short, BSTArrayHeapAllocator> DisabledTriangles;   // 0x38
    BSTArray<unsigned short, BSTArrayHeapAllocator> BoundingTriangles;   // 0x50
    ObstacleMap PreviousObstacles;                                   // 0x68
    uint64_t unk98;                                                  // 0x98
    uint64_t unka0;
    uint64_t unka8;
    uint64_t PreviousEdgeMap_pTerminator;
    uint64_t unkb8;
    uint64_t PreviousEdgeMap_pTable;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t PreviousCoverEdgeMap_pTerminator;
    uint64_t unke8;
    uint64_t PreviousCoverEdgeMap_pTable;
    uint64_t PortalSwapsA_pBuffer;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t BrokenPortalsA_pBuffer;
    uint64_t unk118;
    uint64_t unk120;
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();

    unsigned short AddVertex(const BSNavmeshVertex& arVertex);
    unsigned short QCoverEdgeCount() const;
    bool AddTrianglesToGrid(unsigned short ausFirst, unsigned short ausLast);
    bool IsTriangleOverlapped(unsigned short ausTriangle, const NiPointer<BSNavmeshObstacleData>& arBox, const NiPoint3& arExtents);
    void GetOverlappedTriangleList(const NiPointer<BSNavmeshObstacleData>& arBox, const NiPoint3& arExtents, BSTArray<unsigned short, BSTArrayHeapAllocator>& arTriangles);
    unsigned int AddObstacleUndoData(BSNavmeshObstacleUndoData* apUndoData);
    void DisablePortal(unsigned short ausTriangle, int aiEdge);

    BSNavmeshTriangle* GetTriangle(unsigned short ausTriangle) { return ausTriangle < Triangles.GetSize() ? &Triangles[ausTriangle] : 0; }   // Q14: the triangle or null

    unsigned int uiRefCount;                                           // 0x8
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;         // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;      // 0x28
    uint64_t ExtraEdgeInfo_pBuffer;   // 0x40
    uint64_t unk48;
    uint64_t unk50;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ClosedDoors_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t CoverArray_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t CoverMap_pTerminator;
    uint64_t unkc0;
    uint64_t CoverMap_pTable;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t MeshGrid_GridData;
    uint64_t Obstacles_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    ObstacleMap* pTriangleToObstacleMap;                               // 0x118
};

class BSNavmeshMath
{
public:
    static bool IsPointInsideTriangle(const NiPoint3& arP0, const NiPoint3& arP1, const NiPoint3& arP2, const NiPoint3& arPoint, float& arDiff, float afMaxDiff, float afMinDiff);
};

class BSNavmeshObstacleCutter
{
public:
    struct Segment;

    struct Plane   // src: reasoned
    {
        NiPoint3 Normal;   // 0x0
        float fDist;       // 0xc

        bool GetIntersection(const Segment& arSegment, NiPoint3& arPoint) const;
    };

    struct Segment
    {
        void Set(const NiPoint3& arStart, const NiPoint3& arEnd) { Start = arStart; End = arEnd; }

        NiPoint3 Start;   // 0x0
        NiPoint3 End;     // 0xc
    };

    bool CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, bool abRemoveOverlapped, bool abAddUndoData);

private:
    bool ClipTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle, const Plane& arPlane);
    void BreakTriangleWithInteriorVert(BSNavmesh& arNavmesh, unsigned short ausTriangle, unsigned short ausVertex);
    void SplitEdge(BSNavmesh& arNavmesh, unsigned short ausTriangle, int aiEdge, unsigned short ausVertex);
    // Q14: our setter for the obstacle being cut
    void SetObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle) { spObstacle = arObstacle; }
    void SetEdge(BSNavmesh& arNavmesh, unsigned short ausTriangle, int aiEdge, unsigned short ausNeighbor);
    void EnumerateBoundingTriangles(BSNavmesh& arNavmesh, const BSTArray<unsigned short, BSTArrayHeapAllocator>& arDisabled, BSTArray<unsigned short, BSTArrayHeapAllocator>& arBounding);
    void CreateCoverEdges(BSNavmesh& arNavmesh);

    NiPointer<BSNavmeshObstacleData> spObstacle;                           // 0x0
    BSNavmeshObstacleUndoData* pUndoData;                                  // 0x8
    BSTArray<unsigned short, BSTArrayHeapAllocator> OverlappedTriangles;   // 0x10
};

// Q14: our helpers, one row of a matrix as a point, and the dot product of two points
inline void GetRow(const NiMatrix3& arMatrix, int aiRow, AlignedPoint3A& arRow) { arRow = *reinterpret_cast<const AlignedPoint3A*>(&arMatrix.m_pEntry[aiRow]); }
inline float Dot(const AlignedPoint3A& arA, const AlignedPoint3A& arB) { return XMVectorGetX(XMVector3Dot(arA, arB)); }

// Q14: our helper, a point turned by a matrix whose entries are its columns
inline AlignedPoint3A Rotate(const NiMatrix3& arMatrix, const NiPoint3& pt)
{
    return AlignedPoint3A(pt.x * arMatrix.m_pEntry[0].v.x + pt.y * arMatrix.m_pEntry[1].v.x + pt.z * arMatrix.m_pEntry[2].v.x,
                          pt.x * arMatrix.m_pEntry[0].v.y + pt.y * arMatrix.m_pEntry[1].v.y + pt.z * arMatrix.m_pEntry[2].v.y,
                          pt.x * arMatrix.m_pEntry[0].v.z + pt.y * arMatrix.m_pEntry[1].v.z + pt.z * arMatrix.m_pEntry[2].v.z);
}

// Q14: aligned stand-in for the engine's scaled transform
struct BoxTransform
{
    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c

    AlignedPoint3A operator*(const NiPoint3& arPoint) const
    {
        AlignedPoint3A kResult;
        kResult = Rotate(m_Rotate, arPoint) * m_fScale + AlignedPoint3A(m_Translate);
        return kResult;
    }
};

// Q14: stand-in for BSNavmeshMath::OrientedBoundingBox, a box in the space of its transform
class OrientedBoundingBox
{
public:
    OrientedBoundingBox() { Transform.m_fScale = 1.0f; }
    bool Contains2D(const NiPoint3& arPoint) const;

    BoxTransform Transform;   // 0x0
    NiPoint3 Min;             // 0x40
    NiPoint3 Max;             // 0x4c
};

// @f4-second-body 0x14255ced0
bool BSNavmeshObstacleCutter::Plane::GetIntersection(const Segment& arSegment, NiPoint3& arPoint) const
{
    const NiPoint3 kDirection = arSegment.End - arSegment.Start;
    const float fStart = Normal * arSegment.Start;
    const float fEnd = Normal * arSegment.End;
    if ((fStart < fDist && fEnd > fDist) || (fEnd < fDist && fStart > fDist))
    {
        const float fDirection = Normal.x * kDirection.x + Normal.y * kDirection.y + Normal.z * kDirection.z;
        if (fabsf(fDirection) > 0.01f)
        {
            const float fRatio = (fDist - fStart) / fDirection;
            if (fRatio >= 0.0f && fRatio <= 1.0f)
            {
                arPoint.x = arSegment.Start.x + kDirection.x * fRatio;
                arPoint.y = arSegment.Start.y + kDirection.y * fRatio;
                arPoint.z = arSegment.Start.z + kDirection.z * fRatio;
                return true;
            }
        }
    }
    return false;
}

// @f4-second-body 0x14255d060
bool BSNavmeshObstacleCutter::ClipTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle, const Plane& arPlane)
{
    bool bSplit = false;
    OrientedBoundingBox kBox;
    const BSNavmeshObstacleData* pObstacle = spObstacle;
    kBox.Transform.m_Rotate = pObstacle->Orientation;
    kBox.Transform.m_Translate = pObstacle->Center;
    kBox.Transform.m_fScale = 1.0f;
    kBox.Min = pObstacle->BoxMin - AlignedPoint3A(NiPoint3(0.1f, 0.1f, 0.1f));
    kBox.Max = pObstacle->BoxMax + AlignedPoint3A(NiPoint3(0.1f, 0.1f, 0.1f));

    const BSNavmeshTriangle& kTriangle = arNavmesh.Triangles[ausTriangle];
    unsigned short usVertex0 = kTriangle.Vertices[0];
    unsigned short usVertex1 = kTriangle.Vertices[1];
    unsigned short usVertex2 = kTriangle.Vertices[2];

    NiPoint3 kVertices[3] = { arNavmesh.Vertices[usVertex0].Location, arNavmesh.Vertices[usVertex1].Location, arNavmesh.Vertices[usVertex2].Location };

    Segment kEdges[3];
    kEdges[0].Set(kVertices[0], kVertices[1]);
    kEdges[1].Set(kVertices[1], kVertices[2]);
    kEdges[2].Set(kVertices[2], kVertices[0]);

    bool bOnPlane[3];
    float fDistances[3];
    int iInside = 0;    // corners behind the plane
    int iOnPlane = 0;   // corners that lie on the plane
    for (int i = 0; i < 3; ++i)
    {
        fDistances[i] = arPlane.Normal * kVertices[i] - arPlane.fDist;
        bOnPlane[i] = fDistances[i] >= -7.5f && fDistances[i] <= 0.1f;
        if (fDistances[i] < 0.1f)
            ++iInside;
        if (bOnPlane[i])
            ++iOnPlane;
    }

    if (iInside != 3 && iOnPlane != 2)
    {
        if (iOnPlane == 3)
            bSplit = true;
        else
        {
            for (int i = 0; i < 3 && !bSplit; ++i)
            {
                if (!bOnPlane[i])
                {
                    int iNext = (i + 1) % 3;
                    if (!bOnPlane[iNext])
                    {
                        NiPoint3 kPoint;
                        if (arPlane.GetIntersection(kEdges[i], kPoint) && kBox.Contains2D(kPoint))
                        {
                            if ((kVertices[i] - kPoint).SqrXYLength() > 7.5f * 7.5f && (kVertices[iNext] - kPoint).SqrXYLength() > 7.5f * 7.5f)
                            {
                                unsigned short usNewVertex = arNavmesh.AddVertex(BSNavmeshVertex(kPoint));
                                if (usNewVertex != usVertex0 && usNewVertex != usVertex1 && usNewVertex != usVertex2)
                                {
                                    SplitEdge(arNavmesh, ausTriangle, i, usNewVertex);
                                    bSplit = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bSplit;
}


// Q14: stand-in for the scope that files the thread's allocations under one memory context
class AutoMemContext
{
public:
    explicit AutoMemContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// Q14: squared distance, in the plane, below which a corner counts as lying on a vertex
static const float fMinDistSqr = 0.1f;

// src: PC_PDB_2019 0x14255b1a0
bool BSNavmeshObstacleCutter::CutNavmesh(BSNavmesh& arNavmesh, const NiPointer<BSNavmeshObstacleData>& arBox, bool abRemoveOverlapped, bool abAddUndoData)
{
    AutoMemContext kMemContext(72);

    SetObstacle(arBox);
    pUndoData = new BSNavmeshObstacleUndoData;
    OverlappedTriangles.Clear();
    arNavmesh.GetOverlappedTriangleList(arBox, NiPoint3(5.0f, 5.0f, 5.0f), OverlappedTriangles);

    bool bResult = OverlappedTriangles.GetSize() != 0;
    if (bResult)
    {
        pUndoData->iState = 1;
        pUndoData->spObstacle = arBox;
        pUndoData->uiVertexCountBefore = arNavmesh.Vertices.GetSize();
        pUndoData->iTriangleCountBefore = arNavmesh.Triangles.GetSize();
        pUndoData->uiCoverEdgeCountBefore = arNavmesh.QCoverEdgeCount();

        AlignedPoint3A xdir;
        GetRow(arBox->Orientation, 0, xdir);
        AlignedPoint3A ydir;
        GetRow(arBox->Orientation, 1, ydir);
        AlignedPoint3A zdir;   // Q14: the box's up axis; the four test planes use only the two flat axes
        GetRow(arBox->Orientation, 2, zdir);
        AlignedPoint3A minXOffset = xdir * arBox->BoxMin.x;
        AlignedPoint3A boxMinX = minXOffset + arBox->Center;
        AlignedPoint3A maxXOffset = xdir * arBox->BoxMax.x;
        AlignedPoint3A boxMaxX = maxXOffset + arBox->Center;
        AlignedPoint3A minYOffset = ydir * arBox->BoxMin.y;
        AlignedPoint3A boxMinY = minYOffset + arBox->Center;
        AlignedPoint3A maxYOffset = ydir * arBox->BoxMax.y;
        AlignedPoint3A boxMaxY = maxYOffset + arBox->Center;

        Plane testPlanes[4];
        testPlanes[0].Normal = xdir;
        testPlanes[0].fDist = Dot(boxMinX, xdir);
        AlignedPoint3A negXdir = -xdir;
        testPlanes[1].Normal = negXdir;
        testPlanes[1].fDist = -Dot(boxMaxX, xdir);
        testPlanes[2].Normal = ydir;
        testPlanes[2].fDist = Dot(boxMinY, ydir);
        AlignedPoint3A negYdir = -ydir;
        testPlanes[3].Normal = negYdir;
        testPlanes[3].fDist = -Dot(boxMaxY, ydir);

        const unsigned int uiOverlappedCount = OverlappedTriangles.GetSize();
        const unsigned int uiTriangleCountBefore = pUndoData->iTriangleCountBefore;

        // Q14: split every triangle that holds a corner of the box floor, in a block of its own
        {
            BoxTransform boxTransform;
            boxTransform.m_Rotate = spObstacle->Orientation;
            boxTransform.m_Translate = spObstacle->Center;
            boxTransform.m_fScale = 1.0f;

            NiPoint3 boxWorldPos[4];
            boxWorldPos[0] = boxTransform * NiPoint3(arBox->BoxMin.x, arBox->BoxMin.y, arBox->BoxMin.z);
            boxWorldPos[1] = boxTransform * NiPoint3(arBox->BoxMax.x, arBox->BoxMin.y, arBox->BoxMin.z);
            boxWorldPos[2] = boxTransform * NiPoint3(arBox->BoxMin.x, arBox->BoxMax.y, arBox->BoxMin.z);
            boxWorldPos[3] = boxTransform * NiPoint3(arBox->BoxMax.x, arBox->BoxMax.y, arBox->BoxMin.z);

            for (unsigned int i = 0; i < uiOverlappedCount + (arNavmesh.Triangles.GetSize() - uiTriangleCountBefore); ++i)
            {
                unsigned short usTriangle = i < uiOverlappedCount ? OverlappedTriangles[i] : static_cast<unsigned short>(uiTriangleCountBefore + i - uiOverlappedCount);
                BSNavmeshTriangle& kTriangle = arNavmesh.Triangles[usTriangle];
                if (!kTriangle.IsDisabled())
                {
                    float zdiff = FLT_MAX;
                    const NiPoint3& kP0 = arNavmesh.Vertices[kTriangle.Vertices[0]].Location;
                    const NiPoint3& kP1 = arNavmesh.Vertices[kTriangle.Vertices[1]].Location;
                    const NiPoint3& kP2 = arNavmesh.Vertices[kTriangle.Vertices[2]].Location;
                    for (int j = 0; j < 4; ++j)
                    {
                        const NiPoint3& kCorner = boxWorldPos[j];
                        if ((kP0 - kCorner).SqrXYLength() > fMinDistSqr && (kP1 - kCorner).SqrXYLength() > fMinDistSqr && (kP2 - kCorner).SqrXYLength() > fMinDistSqr)
                        {
                            if (BSNavmeshMath::IsPointInsideTriangle(kP0, kP1, kP2, kCorner, zdiff, FLT_MAX, FLT_MAX))
                            {
                                BreakTriangleWithInteriorVert(arNavmesh, usTriangle, arNavmesh.AddVertex(BSNavmeshVertex(NiPoint3(kCorner.x, kCorner.y, kCorner.z - zdiff))));
                                break;
                            }
                        }
                    }
                }
            }
        }

        for (int iPlane = 0; iPlane < 4; ++iPlane)
        {
            for (unsigned int i = 0; i < uiOverlappedCount + (arNavmesh.Triangles.GetSize() - uiTriangleCountBefore); ++i)
            {
                bool bOverlapped = i < uiOverlappedCount;
                unsigned short usTriangle = bOverlapped ? OverlappedTriangles[i] : static_cast<unsigned short>(uiTriangleCountBefore + i - uiOverlappedCount);
                if (arNavmesh.Triangles[usTriangle].IsDisabled())
                    continue;
                if (bOverlapped || arNavmesh.IsTriangleOverlapped(usTriangle, arBox, NiPoint3(0.1f, 0.1f, 0.1f)))
                    ClipTriangle(arNavmesh, usTriangle, testPlanes[iPlane]);
            }
        }

        if (abRemoveOverlapped)
        {
            for (unsigned int i = 0; i < uiOverlappedCount + (arNavmesh.Triangles.GetSize() - uiTriangleCountBefore); ++i)
            {
                int ibeforePlaneCount[3] = { 0, 0, 0 };
                unsigned short usdisabledTriIndex = i < uiOverlappedCount ? OverlappedTriangles[i] : static_cast<unsigned short>(uiTriangleCountBefore + i - uiOverlappedCount);
                BSNavmeshTriangle& kTriangle = arNavmesh.Triangles[usdisabledTriIndex];
                if (kTriangle.IsDisabled())
                    continue;
                unsigned short usvertIndex[3];
                usvertIndex[0] = kTriangle.Vertices[0];
                usvertIndex[1] = kTriangle.Vertices[1];
                usvertIndex[2] = kTriangle.Vertices[2];
                for (int iPlane = 0; iPlane < 4; ++iPlane)
                {
                    for (int j = 0; j < 3; ++j)
                    {
                        if (testPlanes[iPlane].Normal * arNavmesh.Vertices[usvertIndex[j]].Location - testPlanes[iPlane].fDist >= -7.5f)
                            ++ibeforePlaneCount[j];
                    }
                }
                if (ibeforePlaneCount[0] == 4 && ibeforePlaneCount[1] == 4 && ibeforePlaneCount[2] == 4)
                {
                    for (int iEdge = 0; iEdge < 3; ++iEdge)
                    {
                        if (kTriangle.IsPortal(iEdge))
                        {
                            arNavmesh.DisablePortal(usdisabledTriIndex, iEdge);
                        }
                        else
                        {
                            unsigned short usNeighbor = arNavmesh.Triangles[usdisabledTriIndex].GetNeighbor(iEdge);
                            if (usNeighbor != 0xFFFF)
                            {
                                BSNavmeshTriangle* pNeighbor = arNavmesh.GetTriangle(usNeighbor);
                                if (pNeighbor)
                                {
                                    int iNeighborEdge = pNeighbor->GetEdgeTo(usdisabledTriIndex);
                                    if (iNeighborEdge != -1)
                                        SetEdge(arNavmesh, usNeighbor, iNeighborEdge, 0xFFFF);
                                }
                            }
                        }
                    }
                    // Q14: looked up again, SetEdge and DisablePortal may have changed the triangle
                    BSNavmeshTriangle& kDisabled = arNavmesh.Triangles[usdisabledTriIndex];
                    if (!kDisabled.IsDisabled())
                    {
                        if (pUndoData && usdisabledTriIndex < pUndoData->iTriangleCountBefore)
                            pUndoData->DisabledTriangles.Add(usdisabledTriIndex);
                        kDisabled.uiFlags |= 0x20;
                    }
                }
            }
        }

        if (abAddUndoData)
            CreateCoverEdges(arNavmesh);

        pUndoData->uiVertexCountAdded = arNavmesh.Vertices.GetSize() - pUndoData->uiVertexCountBefore;
        pUndoData->uiTriangleCountAdded = arNavmesh.Triangles.GetSize() - pUndoData->iTriangleCountBefore;
        pUndoData->uiCoverEdgeCountAdded = arNavmesh.QCoverEdgeCount() - pUndoData->uiCoverEdgeCountBefore;
        EnumerateBoundingTriangles(arNavmesh, pUndoData->DisabledTriangles, pUndoData->BoundingTriangles);

        for (unsigned short usdisabledTriIndex : pUndoData->DisabledTriangles)
        {
            NiPointer<BSNavmeshObstacleData> sppreviousObstacle;
            if (arNavmesh.pTriangleToObstacleMap->GetAt(usdisabledTriIndex, sppreviousObstacle))
            {
                pUndoData->PreviousObstacles.SetAt(usdisabledTriIndex, sppreviousObstacle);
                arNavmesh.pTriangleToObstacleMap->RemoveAt(usdisabledTriIndex);
            }
        }

        unsigned short usnewTriIndex = static_cast<unsigned short>(pUndoData->iTriangleCountBefore);
        unsigned short usNewTriEnd = static_cast<unsigned short>(usnewTriIndex + static_cast<unsigned short>(pUndoData->uiTriangleCountAdded));
        for (; usnewTriIndex < usNewTriEnd; ++usnewTriIndex)
        {
            arNavmesh.pTriangleToObstacleMap->SetAt(usnewTriIndex, spObstacle);
            arNavmesh.Triangles[usnewTriIndex].IncrementObstacleCount();
        }

        for (unsigned short usBounding : pUndoData->BoundingTriangles)
        {
            arNavmesh.Triangles[usBounding].IncrementObstacleCount();
            arNavmesh.Triangles[usBounding].uiFlags |= 0x100;
        }

        if (pUndoData->uiTriangleCountAdded)
            arNavmesh.AddTrianglesToGrid(static_cast<unsigned short>(pUndoData->iTriangleCountBefore), static_cast<unsigned short>(pUndoData->iTriangleCountBefore - 1 + pUndoData->uiTriangleCountAdded));

        if (abAddUndoData)
        {
            arNavmesh.AddObstacleUndoData(pUndoData);
            return bResult;
        }
    }

    delete pUndoData;
    return bResult;
}
