#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include "NiPointer.h"
#include "types/NiRTTI.h"


namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiAVObject : public NiObject
{
};

// Only the child array is modelled (names from Gamebryo's NiTObjectArray).
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_usSize; }

    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        unsigned int i = 0;
        while (eResult == BSContainer::kContinue && i < GetArrayCount())
        {
            NiAVObject* pChild = GetAt(i);
            if (pChild)
                eResult = aFunctor(pChild);
            ++i;
        }
        return eResult;
    }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    uint8_t pad_0010[0x118];
    NiAVObject** m_pBase;      // 0x128
    uint16_t m_usMaxSize;      // 0x130
    uint16_t m_usSize;         // 0x132
};

// The collision filter word; its low seven bits are the collision layer.  src: PC_PDB_2019 (CFilter)
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

class bhkNPCollisionObject : public NiObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    CFilter GetCollisionFilterInfo() const;
};

// Only the flag read here is modelled (accessor and field names inferred).
class BGSCollisionLayer
{
public:
    static const BGSCollisionLayer* GetCollisionLayerFromIndex(unsigned int auiIndex);
    bool QNavmeshObstacle() const { return ((uiFlags >> 2) & 1) != 0; }

    uint8_t pad_0000[0x40];
    unsigned int uiFlags;   // 0x40
};

// src: PC_PDB_2019 (BSNavmeshObstacleData, 0x150 bytes, 16-byte aligned)
class BSNavmeshObstacleData : public NiRefObject
{
public:
    BSNavmeshObstacleData();
    ~BSNavmeshObstacleData();

    // Allocated 16-byte aligned from the memory manager.
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 0x10
    uint8_t pad_0018[0x138];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        const uint32_t uiIndex = AddUninitialized(kAllocator, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

class NavMeshObstacleManager
{
private:
    // The closure of the per-child lambda (captures the flag and the output array by reference).
    template <class Allocator>
    struct GatherChildFunctor
    {
        bool& rbForceObstacleCreation;
        BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& rOUTspObstaclesA;

        BSContainer::ForEachResult operator()(NiAVObject* apChild) const
        {
            GatherObstaclesFor3DRecursive(apChild, rbForceObstacleCreation, rOUTspObstaclesA);
            return BSContainer::kContinue;
        }
    };

    template <class Allocator>
    static void GatherObstaclesFor3DRecursive(NiAVObject* ap3D, bool abForceObstacleCreation,
                                              BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arOUTspObstaclesA);
};

// Collects an obstacle for every collision object in the scene graph that is on a navmesh-obstacle layer (or all of
// them when asked to).
template <class Allocator>
void NavMeshObstacleManager::GatherObstaclesFor3DRecursive(NiAVObject* ap3D, bool abForceObstacleCreation,
                                                           BSTArray<NiPointer<BSNavmeshObstacleData>, Allocator>& arOUTspObstaclesA)
{
    if (!ap3D)
        return;

    bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
    if (pCollisionObject)
    {
        const BGSCollisionLayer* pLayer =
            BGSCollisionLayer::GetCollisionLayerFromIndex(pCollisionObject->GetCollisionFilterInfo().GetLayer());
        if ((pLayer && pLayer->QNavmeshObstacle()) || abForceObstacleCreation)
        {
            NiPointer<BSNavmeshObstacleData> spObstacle = new BSNavmeshObstacleData;
            spObstacle->spCollisionObject = pCollisionObject;
            arOUTspObstaclesA.Add(spObstacle);
        }
    }

    NiNode* pNode = ap3D->IsNode();
    if (pNode)
    {
        GatherChildFunctor<Allocator> kFunctor = { abForceObstacleCreation, arOUTspObstaclesA };
        pNode->ForEachChild(kFunctor);
    }
}

// src: PC_PDB_2019 0x14075fae0
template void NavMeshObstacleManager::GatherObstaclesFor3DRecursive<BSScrapArrayAllocator>(
    NiAVObject* ap3D, bool abForceObstacleCreation, BSTArray<NiPointer<BSNavmeshObstacleData>, BSScrapArrayAllocator>& arOUTspObstaclesA);
