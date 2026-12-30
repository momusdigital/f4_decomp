// Functions of gamebryo/corelibs/nicollision/NiCollisionTraversals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "types/NiRTTI.h"
#include "NiAVObject.h"

// @f4 0x141bdc680  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:296
// src: saved recursive attachment reference; target virtual dispatch, allocation and child count/layout decoded independently.
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
struct Node;struct Ctor_NiCollisionData_ctor_NiAVObject{void* f0;void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;Ctor_NiCollisionData_ctor_NiAVObject(Node*);void NiCollisionData_CreateWorldNormals();};
struct Node{virtual void v0();virtual void DeleteThis();virtual void GetRTTI();virtual void v3();virtual Node* AsNode();virtual void IsSwitchNode();virtual void IsFadeNode();virtual void IsMultiBoundNode();virtual void* AsGeometry();void* f8;void* f10;void* f18;void* f20;void* f28;void* f30;void* f38;void* f40;void* f48;void* f50;void* f58;void* f60;void* f68;void* f70;void* f78;void* f80;void* f88;void* f90;void* f98;void* fa0;void* fa8;void* fb0;void* fb8;void* fc0;void* fc8;void* fd0;void* fd8;void* fe0;void* fe8;void* ff0;void* ff8;Ctor_NiCollisionData_ctor_NiAVObject* attachment;void* f108;void* f110;void* f118;void* f120;Node** children;unsigned short capacity,count;};
void NiCollisionTraversals_CreateWorldNormals(Node* pkObj){if(!pkObj)return;if(!pkObj->attachment){if(pkObj->AsGeometry()){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(Ctor_NiCollisionData_ctor_NiAVObject),0,false);Ctor_NiCollisionData_ctor_NiAVObject* value=memory?new(memory)Ctor_NiCollisionData_ctor_NiAVObject(pkObj):0;value->NiCollisionData_CreateWorldNormals();}}else pkObj->attachment->NiCollisionData_CreateWorldNormals();if(pkObj->AsNode()){for(unsigned i=0;i<pkObj->count;++i)if(pkObj->children[i])NiCollisionTraversals_CreateWorldNormals(pkObj->children[i]);}}

// @f4 0x141bddb20  gamebryo/corelibs/nicollision/NiCollisionTraversals.cpp:1378
class NiNode;
class NiPick;


// A counted reference to a scene object; the object keeps its count at +0x8.  src: PDB 1.10.155
struct NiPointerAVObject
{
    class NiAVObject* m_pObject;   // 0x00
};

// The element array behind the scene graph and the pick results.  src: PDB 1.10.155
template <class T>
class NiTArray
{
public:
    virtual void dtr_NiTArray();   // slot 0 (+0x0)
    T* m_pBase;                    // 0x08
    unsigned short m_usMaxSize;    // 0x10
    unsigned short m_usSize;       // 0x12
    unsigned short m_usESize;      // 0x14
    unsigned short m_usGrowBy;     // 0x16
};


// A scene graph node; the traversal walks its children and nothing else.  src: PDB 1.10.155
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointerAVObject> m_kChildren;   // 0x120
    unsigned int m_uDirtyState;                // 0x138
    float m_fMeshLODFadeAmount;                // 0x13c
};

namespace NiCollisionTraversals
{
bool FindIntersectionsNode(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiNode* pkNode);

// One intersection test of the chain installed for the whole game.  src: PDB 1.10.155
class IFindIntersections : public BSIntrusiveRefCounted
{
public:
    virtual void dtr_IFindIntersections(unsigned int uiFlags) = 0;                                        // +0x0
    virtual bool TestApplies(NiNode* pkNode) = 0;                                                         // +0x8
    virtual bool FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick,
        NiNode* pkNode) = 0;                                                                              // +0x10

    unsigned int DecRef()
    {
        return (unsigned int)_InterlockedExchangeAdd((long*)&uiRefCount, -1) - 1;
    }
};


// A counted pointer to an intersection test.  src: PDB 1.10.155
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& r)
    {
        if (r.pPtr)
            _InterlockedIncrement((long*)&r.pPtr->uiRefCount);
        pPtr = r.pPtr;
    }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRef() == 0)
            pPtr->dtr_IFindIntersections(1);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& r)
    {
        T* pOld = pPtr;
        if (r.pPtr)
            _InterlockedIncrement((long*)&r.pPtr->uiRefCount);
        pPtr = r.pPtr;
        if (pOld && pOld->DecRef() == 0)
            pOld->dtr_IFindIntersections(1);
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;   // 0x00
};


// Picks the first installed test that accepts the node it is handed.  src: PDB 1.10.155
struct FindApplicableTest
{
    FindApplicableTest(NiNode* apNode) : pNode(apNode) {}
    NiNode* pNode;                                      // 0x00
    BSTSmartPointer<IFindIntersections> pApplicableTest;   // 0x08
};
}

// What a pick collects and how it reports a hit.  src: PDB 1.10.155
class NiPick
{
public:
    enum PickType
    {
        FIND_ALL = 0,
        FIND_FIRST = 1,
    };
    enum SortType
    {
        SORT = 0,
        NO_SORT = 1,
    };
    enum IntersectType
    {
        BOUND_INTERSECT = 0,
        TRI_INTERSECT = 1,
        ALT_TRI_INTERSECT = 2,
    };
    enum CoordinateType
    {
        WORLD = 0,
        LOCAL = 1,
    };

    // The records collected so far.  src: PDB 1.10.155
    class Record;

    class Results
    {
    public:
        NiTArray<NiPointerAVObject> m_kRecords;   // 0x00
        unsigned int m_uiValidResults;            // 0x18
        unsigned char m_aucUnreadData[4];         // 0x1c
    };

    PickType m_ePickType;                 // 0x00
    SortType m_eSortType;                 // 0x04
    IntersectType m_eIntersectType;       // 0x08
    CoordinateType m_eCoordinateType;     // 0x0c
    bool m_bFrontOnly;                    // 0x10
    bool m_bObserveAppCullFlag;           // 0x11
    unsigned char m_aucUnreadData[6];     // 0x12
    NiPointerAVObject m_spRoot;           // 0x18
    Results m_pickResults;                // 0x20
    Record* m_pLastAddedRecord;           // 0x40
    bool m_bReturnTexture;                // 0x48
    bool m_bReturnNormal;                 // 0x49
    bool m_bReturnSmoothNormal;           // 0x4a
    bool m_bReturnColor;                  // 0x4b
};

// The installed-test array; the shared bases give it its layout.  src: PDB 1.10.155
struct IntersectionTestArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Holds the intersection tests installed for the whole game.  src: PDB 1.10.155
struct InstalledIntersectionTests
{
    IntersectionTestArray m_kTests;   // 0x00
};

extern const NiRTTI NiSwitchNode_ms_RTTI;               // NiSwitchNode::ms_RTTI
extern InstalledIntersectionTests NiCollisionTraversals_gInstalledIntersectionTests;  // the installed tests

// NiPick::Results::AddNew
extern void NiPick_Results_AddNew(NiPick::Results* pkResults, NiNode* pkNode);
// NiCollisionTraversals::FindIntersections
extern bool NiCollisionTraversals_FindIntersections(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiAVObject* pkObject);
// NiCollisionTraversals::FindIntersectionsSwitchNode
extern bool NiCollisionTraversals_FindIntersectionsSwitchNode(const NiPoint3& kOrigin, const NiPoint3& kDir, NiPick& kPick, NiNode* pkNode);
// the array's ForEach, run with the finder functor
extern void BSTArray_ForEach_NiCollisionTraversals(IntersectionTestArray* pkTests, NiCollisionTraversals::FindApplicableTest* pkFunctor);

// True when the object's type is the given type or derives from it.
static bool NiIsKindOf(const NiRTTI* pkObjectRTTI, const NiRTTI* pkRTTI)
{
    while (pkObjectRTTI != nullptr)
    {
        if (pkObjectRTTI == pkRTTI)
            return true;
        pkObjectRTTI = pkObjectRTTI->m_pkBaseRTTI;
    }
    return false;
}

inline bool GetApplicableTest(NiNode* pkNode, NiCollisionTraversals::BSTSmartPointer<NiCollisionTraversals::IFindIntersections>& rspTest)
{
    NiCollisionTraversals::FindApplicableTest kFunctor(pkNode);
    BSTArray_ForEach_NiCollisionTraversals(&NiCollisionTraversals_gInstalledIntersectionTests.m_kTests, &kFunctor);
    if (kFunctor.pApplicableTest.pPtr != nullptr)
        rspTest = kFunctor.pApplicableTest;
    return kFunctor.pApplicableTest.pPtr != nullptr;
}

// src: PC_PDB_2019 0x141bddb20
bool NiCollisionTraversals::FindIntersectionsNode(const NiPoint3& kOrigin, const NiPoint3& kDir,
    NiPick& kPick, NiNode* pkNode)
{
    bool bIntersects = false;
    bool bDone = false;
    if (kPick.m_eIntersectType == NiPick::BOUND_INTERSECT && kPick.m_ePickType == NiPick::FIND_FIRST)
    {
        NiPick_Results_AddNew(&kPick.m_pickResults, pkNode);
        return true;
    }

    unsigned int uiChild = 0;
    if (pkNode != nullptr && NiIsKindOf(pkNode->GetRTTI(), &NiSwitchNode_ms_RTTI))
    {
        bIntersects = NiCollisionTraversals_FindIntersectionsSwitchNode(kOrigin, kDir, kPick, pkNode);
    }
    else
    {
        BSTSmartPointer<IFindIntersections> spTest;
        if (GetApplicableTest(pkNode, spTest))
        {
            bDone = true;
            bIntersects = spTest->FindIntersections(kOrigin, kDir, kPick, pkNode);
        }
    }
    if (bDone || bIntersects)
        return bIntersects;
    {
        bool bStop = false;
        do
        {
            if (uiChild >= pkNode->m_kChildren.m_usSize)
                break;
            if (kPick.m_ePickType == NiPick::FIND_FIRST && kPick.m_eSortType == NiPick::NO_SORT
                && kPick.m_pickResults.m_uiValidResults != 0)
            {
                bIntersects = true;
                bStop = bIntersects;
            }
            else
            {
                NiAVObject* pChild = pkNode->m_kChildren.m_pBase[uiChild].m_pObject;
                if (pChild != nullptr)
                    bIntersects = NiCollisionTraversals_FindIntersections(kOrigin, kDir, kPick, pChild) || bIntersects;
            }
            ++uiChild;
        }
        while (!bStop);
    }
    return bIntersects;
}
