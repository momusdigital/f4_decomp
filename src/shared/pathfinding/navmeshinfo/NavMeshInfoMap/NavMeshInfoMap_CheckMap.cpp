#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/TESChildCell.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/HandleManager.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSPathingCell.h"

class TESWorldSpace;
class DoorTeleportData;
class NavMeshInfo;
class BSNavmeshInfo;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* p) { if (p) _InterlockedIncrement(reinterpret_cast<long*>(const_cast<unsigned int*>(&p->uiRefCount))); }
    static void Release(T* p) { if (p && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(p))->DecRef() == 0) delete p; }
};

template <class T>
class NavMeshSmartPointer
{
public:
    NavMeshSmartPointer() : pPtr(0) {}
    NavMeshSmartPointer(T* pointer) : pPtr(pointer)
    {
        if (pointer)
            BSTSmartPointerIntrusiveRefCount<T>::Acquire(pointer);
    }
    NavMeshSmartPointer(const NavMeshSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            BSTSmartPointerIntrusiveRefCount<T>::Acquire(pPtr);
    }
    template <class U>
    NavMeshSmartPointer(const NavMeshSmartPointer<U>& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            BSTSmartPointerIntrusiveRefCount<T>::Acquire(pPtr);
    }
    ~NavMeshSmartPointer() { BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr); }
    NavMeshSmartPointer& operator=(T* pointer)
    {
        if (pPtr != pointer)
        {
            if (pointer)
                BSTSmartPointerIntrusiveRefCount<T>::Acquire(pointer);
            BSTSmartPointerIntrusiveRefCount<T>::Release(pPtr);
            pPtr = pointer;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual void GetThisSideHeading();
    virtual void GetOtherSideHeading();
    virtual void GetApproachDistance();
    virtual void GetAdditionalPathingCost();
    virtual void GetOtherSideDoor();
    virtual bool IsEqual(const NavMeshSmartPointer<const BSPathingDoor>& door) const;
    virtual void PrintDebugText(char* text, int length) const;
};

class PathingDoor : public BSPathingDoor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
};


class PathingCellInfo
{
public:
    uint32_t WorldSpaceID;
    uint32_t cellCoords;
};

class PathingCell : public BSPathingCell
{
public:
    PathingCellInfo Info;
    TESForm* GetParentSpace() const;
    TESWorldSpace* GetWorldSpace() const;
};

class DoorTeleportData
{
public:
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t hLinkedDoor_iBits;
};

extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);

struct BSNavmeshTriangleEdgePortal
{
    uint32_t OtherMeshID;
    uint16_t sTriangle;
    uint8_t EdgeIndex;
    uint8_t unknown007;

    bool IsValid() const;
};

struct BSNavmeshEdgeExtraInfo
{
    uint32_t eType;
    BSNavmeshTriangleEdgePortal portal;
};

template <>
class BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSNavmeshEdgeExtraInfo& operator[](unsigned int index) { return static_cast<BSNavmeshEdgeExtraInfo*>(data)[index]; }
};

struct BSNavmeshTriangleDoorPortal
{
    NavMeshSmartPointer<BSPathingDoor> spDoor;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const;
    uint32_t unk0c;
    uint64_t Vertices_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Triangles_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator> DoorPortals;

    bool HasPortalTriangles(const BSNavmeshInfo& info);
    void DeleteExtraEdgeInfo(unsigned short index);
    BSNavmeshTriangleDoorPortal* GetDoorPortalFromArray(unsigned short index);
    unsigned int GetDoorPortalCount() const { return DoorPortals.size; }
};


class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    static void FixPortalsFromNavMeshDeletion(NavMeshInfo* info);
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BSNavmeshInfo
{
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    NavMeshSmartPointer<BSPathingDoor>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;

    void RemoveAdjacentMeshByIndex(unsigned short index);
    unsigned short QAdjacentMeshCount() const { return usAdjacentMeshCount + (unsigned short)AdjacentDynamicMeshesA.size; }
    unsigned int QAdjacentMesh(unsigned short index) const
    {
        unsigned int result = 0;
        if (index < usAdjacentMeshCount)
        {
            if (pAdjacentMeshesA)
                result = pAdjacentMeshesA[index];
        }
        else
        {
            unsigned short dynamicIndex = index - usAdjacentMeshCount;
            if ((unsigned int)dynamicIndex < AdjacentDynamicMeshesA.size)
                result = static_cast<const unsigned int*>(AdjacentDynamicMeshesA.data)[dynamicIndex];
        }
        return result;
    }
    unsigned short QConnectedDoorCount() const { return usConnectedDoorCount; }
    const NavMeshSmartPointer<BSPathingDoor>& QConnectedDoor(unsigned short index) const { return pConnectedDoorsA[index]; }
};

class NavMeshInfo : public BSNavmeshInfo
{
public:
    ~NavMeshInfo();

    void CreateFromNavMesh(const NavMesh& navMesh);
    bool GetNavMesh(NavMeshSmartPointer<NavMesh>& spNavMesh) const
    {
        spNavMesh = static_cast<NavMesh*>(pNavMesh);
        return pNavMesh != 0;
    }
    PathingCell* QCell() { return static_cast<PathingCell*>(spCell.pPtr); }
    const PathingCell* QCell() const { return static_cast<const PathingCell*>(spCell.pPtr); }
};

template <class T>
class NavMeshScratchArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    NavMeshScratchArray(unsigned int reserveCount)
    {
        size = 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase::InitialReserve(functor, reserveCount, static_cast<unsigned int>(sizeof(T)));
    }
    ~NavMeshScratchArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    unsigned int Add(const T& item)
    {
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, capacity, static_cast<unsigned int>(sizeof(T)));
        }
        if (index != 0xffffffff)
        {
            T* destination = &static_cast<T*>(data)[index];
            if (destination)
                *destination = item;
        }
        return index;
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
    uint32_t Find(const T& item) const
    {
        unsigned int i = 0;
        uint32_t index = -1;
        unsigned int count = size;
        if (count == 0)
            return index;
        const T* cur = static_cast<const T*>(data);
        for (; i < count && index == -1; ++i, ++cur)
        {
            if (*cur == item)
                index = (int)i;
        }
        return index;
    }
};

template <class T0, class T1>
struct BSTDefaultScatterTable;

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class E>
class BSTScatterTableIterator
{
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do
        {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries)
        {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, V& aValue) const
    {
        if (aIter.entry)
            aValue = aIter.entry->second;
    }

    void GetAt(const iterator& iter, K& key, V& value) const
    {
        if (iter.entry)
        {
            key = iter.entry->first;
            value = iter.entry->second;
        }
    }

    uint64_t AllPaths_pBuffer;
    uint32_t unk08;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

class BSNavmeshInfoMap
{
public:
    virtual ~BSNavmeshInfoMap();
    virtual unsigned int GetNavMeshInfoFixID(unsigned int id);
    virtual BSNavmeshInfo* GetNavmeshInfo(unsigned int id);
    virtual void GetAllNavMeshInfo(void* infos);
    virtual void BuildListOfConnectedInfos();
    virtual void ForEach();
    uint64_t unk08;
};

class PrecomputedNavmeshInfoPathMap
{
public:
    uint64_t AllPaths_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t InfoToIndexMap_pTerminator;
    uint64_t unk38;
    uint64_t InfoToIndexMap_pTable;
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap
{
public:
    bool bUpdateAll;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> StaleNavmeshInfos;
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable> InfoMap;
    BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;

    void CheckMap();
    void RemoveNavMeshInfo(unsigned int id);
    BSNavmeshInfo* GetNavmeshInfo(unsigned int id);
    const BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* FindNavMeshInfoForCellKey(TESWorldSpace* worldSpace, int cellKey);
};

extern __declspec(thread) uint32_t etMemContextS;
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

inline BSNavmeshInfoMap* QNavmeshInfoMap() { return BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS; }

class NavMeshMemoryContext
{
public:
    explicit NavMeshMemoryContext(unsigned int context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~NavMeshMemoryContext()
    {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};


struct ObjectHandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};
extern ObjectHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut);
};

// @f4-second-body 0x14000ac90
template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
{
    uint32_t bits = arHandle.iBits;
    if (bits)
    {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        ObjectHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        arspSmartPointerOut = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || ((static_cast<T*>(arspSmartPointerOut))->m_uiRefCount >> 11) != index)
            arspSmartPointerOut = 0;
    }
    else
    {
        arspSmartPointerOut = 0;
    }
    return arspSmartPointerOut != 0;
}

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    return spref;
}

static __forceinline bool IsEdgePortalValid(NavMesh& mesh, unsigned short index)
{
    const BSNavmeshEdgeExtraInfo* extra = static_cast<const BSNavmeshEdgeExtraInfo*>(mesh.ExtraEdgeInfo.data);
    return extra[index].portal.IsValid();
}

// src: PC_PDB_2019 0x14074fd80
void NavMeshInfoMap::CheckMap()
{
    NavMeshMemoryContext memContext(0x49);
    NavMeshScratchArray<NavMeshInfo*> infosToRemove(32);

    NavMeshInfo* pinfo;
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable>::iterator it = InfoMap.begin();
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable>::iterator& iter = it;
    while (iter != InfoMap.end())
    {
        InfoMap.GetAt(iter, pinfo);
        ++iter;

        if (!pinfo->QCell()->GetParentSpace())
        {
            infosToRemove.Add(pinfo);
        }
        else if (!pinfo->pNavMesh)
        {
            NavMesh::FixPortalsFromNavMeshDeletion(pinfo);
            infosToRemove.Add(pinfo);
        }
        else
        {
            NavMeshSmartPointer<NavMesh> spNavMesh;
            if (!pinfo->GetNavMesh(spNavMesh))
            {
                infosToRemove.Add(pinfo);
                continue;
            }

            if (spNavMesh->IsDeleted())
                infosToRemove.Add(pinfo);

            for (unsigned short i = 0; i < pinfo->QAdjacentMeshCount(); )
            {
                if (!pinfo->QAdjacentMesh(i) || !GetNavmeshInfo(pinfo->QAdjacentMesh(i)))
                    pinfo->RemoveAdjacentMeshByIndex(i);
                else
                    ++i;
            }

            NavMeshScratchArray<BSNavmeshInfo*> potentialAdjacentInfos(64);

            if (pinfo->QCell()->GetWorldSpace())
            {
                uint32_t cellCoords = pinfo->QCell()->Info.cellCoords;
                int centerY = (short)(cellCoords >> 16);
                int centerX = (short)cellCoords;

                for (int y = centerY - 1; y <= centerY + 1; ++y)
                {
                    for (int x = centerX - 1; x <= centerX + 1; ++x)
                    {
                        if (y == centerY && x == centerX)
                            continue;
                        const BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* infos = FindNavMeshInfoForCellKey(pinfo->QCell()->GetWorldSpace(), ((short)y * 65536) | (unsigned short)x);
                        if (infos)
                        {
                            for (unsigned int i = 0; i < infos->size; ++i)
                            {
                                BSNavmeshInfo* const* pdata = static_cast<BSNavmeshInfo* const*>(infos->data);
                                potentialAdjacentInfos.Add(pdata[i]);
                            }
                        }
                    }
                }
            }

            NavMeshSmartPointer<NavMesh> spPortalNavMesh;
            if (pinfo->GetNavMesh(spPortalNavMesh))
            {
                bool bFixNavMesh = false;

                for (unsigned short i = 0; i < pinfo->QAdjacentMeshCount(); ++i)
                {
                    if (bFixNavMesh)
                        break;
                    BSNavmeshInfo* pAdjacentInfo = QNavmeshInfoMap()->GetNavmeshInfo(pinfo->QAdjacentMesh(i));
                    if (!pAdjacentInfo || !spPortalNavMesh->HasPortalTriangles(*pAdjacentInfo))
                        bFixNavMesh = true;
                }

                unsigned int extraCount = spPortalNavMesh->ExtraEdgeInfo.size;
                for (unsigned int i = 0; i < extraCount; ++i)
                {
                    if (!IsEdgePortalValid(*spPortalNavMesh, (unsigned short)i))
                        continue;
                    BSNavmeshInfo* pOtherInfo = QNavmeshInfoMap()->GetNavmeshInfo(spPortalNavMesh->ExtraEdgeInfo[(unsigned short)i].portal.OtherMeshID);
                    if (!pOtherInfo)
                    {
                        spPortalNavMesh->DeleteExtraEdgeInfo((unsigned short)i);
                        extraCount = spPortalNavMesh->ExtraEdgeInfo.size;
                        i = 0;
                        continue;
                    }
                    bool bNotFound = true;
                    for (unsigned short j = 0; j < pinfo->QAdjacentMeshCount() && bNotFound; ++j)
                    {
                        bNotFound = (pinfo->QAdjacentMesh(j) != pOtherInfo->NavMeshID);
                    }
                    if (bNotFound)
                    {
                        if (potentialAdjacentInfos.Find(pOtherInfo) != -1)
                        {
                            bFixNavMesh = true;
                            break;
                        }
                    }
                }

                for (unsigned short i = 0; i < pinfo->QConnectedDoorCount(); ++i)
                {
                    NavMeshSmartPointer<PathingDoor> spDoor(static_cast<PathingDoor*>(pinfo->QConnectedDoor(i).pPtr));
                    NiPointer<TESObjectREFR> spdoor = GetRefSmartPointer(spDoor->QDoor());
                    if (!spdoor)
                    {
                        bFixNavMesh = true;
                    }
                    else
                    {
                        DoorTeleportData* pTeleport = TESObjectREFR_GetTeleport(spdoor);
                        if (!pTeleport || pTeleport->hLinkedDoor_iBits == 0)
                        {
                            bFixNavMesh = true;
                        }
                        else
                        {
                            bool bFoundDoorPortal = false;
                            for (unsigned short j = 0; (unsigned int)j < spPortalNavMesh->GetDoorPortalCount() && !bFoundDoorPortal; ++j)
                            {
                                BSNavmeshTriangleDoorPortal* pDoorPortal = spPortalNavMesh->GetDoorPortalFromArray(j);
                                bFoundDoorPortal = pDoorPortal && pDoorPortal->spDoor && pDoorPortal->spDoor->IsEqual(spDoor);
                            }
                            if (!bFoundDoorPortal)
                            {
                                char sdoorID[260];
                                spDoor->PrintDebugText(sdoorID, 260);
                                bFixNavMesh = true;
                            }
                        }
                    }
                }

                for (unsigned short i = 0; (unsigned int)i < spPortalNavMesh->GetDoorPortalCount(); ++i)
                {
                    BSNavmeshTriangleDoorPortal* pDoorPortal = spPortalNavMesh->GetDoorPortalFromArray(i);
                    if (!pDoorPortal || !pDoorPortal->spDoor)
                        continue;
                    bool bFoundDoor = false;
                    for (unsigned short j = 0; j < pinfo->QConnectedDoorCount() && !bFoundDoor; ++j)
                    {
                        bFoundDoor = pinfo->QConnectedDoor(j) && pinfo->QConnectedDoor(j)->IsEqual(pDoorPortal->spDoor);
                    }
                    if (!bFoundDoor)
                    {
                        char sdoorID[260];
                        pDoorPortal->spDoor->PrintDebugText(sdoorID, 260);
                        bFixNavMesh = true;
                    }
                }

                if (bFixNavMesh)
                    pinfo->CreateFromNavMesh(*spPortalNavMesh);
            }
        }
    }

    for (unsigned int i = 0; i < infosToRemove.QSize(); ++i)
    {
        RemoveNavMeshInfo(infosToRemove[i]->NavMeshID);
        NavMeshInfo* pInfo = infosToRemove[i];
        if (pInfo)
        {
            pInfo->~NavMeshInfo();
            MemoryManager::Instance().Deallocate(pInfo, false);
        }
    }
}
