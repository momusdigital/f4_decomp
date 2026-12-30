// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiAVObject.h"

// @f4 0x141d8bbd0  bshavok/bhkUtilFunctions.cpp:451

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;

    BSScrapArrayAllocator()
        : pScrapHeap(0)
        , pData(0)
        , uiCapacity(0)
    {
    }

    void Deallocate();
};

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T>
class BSScrapArray {
public:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    explicit BSScrapArray(uint32_t initialCapacity)
        : allocator()
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, initialCapacity, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (allocator.pData) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

class bhkPhysicsSystem {
public:
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual bhkPhysicsSystem* CreateUniqueCopy(BSScrapArray<uint32_t>& bodyIndices);
};

class bhkNPCollisionObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_pkSceneObject;
    uint64_t unk18;
    bhkPhysicsSystem* pPhysicsSystem;
};

struct FindFirstCollisionVisitor {
    bhkNPCollisionObject** ppFound;
    explicit FindFirstCollisionVisitor(bhkNPCollisionObject** p) : ppFound(p) {}
};

struct CollectBodiesVisitor {
    BSScrapArray<uint32_t>* pBodyIndices;
    explicit CollectBodiesVisitor(BSScrapArray<uint32_t>* p) : pBodyIndices(p) {}
};

struct AssignBodiesVisitor {
    uint32_t* pCurrentBodyIdx;
    bhkPhysicsSystem* pUniqueSystem;
    AssignBodiesVisitor(uint32_t* idx, bhkPhysicsSystem* sys)
        : pCurrentBodyIdx(idx)
        , pUniqueSystem(sys)
    {
    }
};

void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject& ar3d, const FindFirstCollisionVisitor& visitor);
void BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(NiAVObject& ar3d, const CollectBodiesVisitor& visitor);
void BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(NiAVObject& ar3d, const AssignBodiesVisitor& visitor);

inline bhkNPCollisionObject* FindFirstCollision(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(ar3d, FindFirstCollisionVisitor(&pFound));
    return pFound;
}

namespace bhkUtilFunctions {

// src: PC_PDB_2019 0x141d8bbd0
bool CreateUniquePhysicsSystem(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = FindFirstCollision(ar3d);

    if (pFound && pFound->pPhysicsSystem) {
        bhkPhysicsSystem* pSystem = pFound->pPhysicsSystem;
        BSScrapArray<uint32_t> bodyIdxA(32);
        BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(ar3d, CollectBodiesVisitor(&bodyIdxA));

        if (bodyIdxA.base.size != 0) {
            bhkPhysicsSystem* pUniqueSystem = pSystem->CreateUniqueCopy(bodyIdxA);
            if (pUniqueSystem) {
                uint32_t uicurrentBodyIdx = 0;
                BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(ar3d, AssignBodiesVisitor(&uicurrentBodyIdx, pUniqueSystem));
            }
        }
    }
    return false;
}

} // namespace bhkUtilFunctions
