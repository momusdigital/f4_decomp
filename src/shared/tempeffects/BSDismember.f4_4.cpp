// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <windows.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableEntry.h"
#include "NiPointer.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x1402b14b0  shared/tempeffects/BSDismember.cpp:2192
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSDismembermentManager_PostprocessCut {
// BGSDismembermentManager::PostprocessCut: builds the limb node of a finished cut. It collects the hit bone and the cut
// shapes under the renderer lock, maps the bones, clones the bone tree below the cut root, creates the limb root node
// when the state has none, runs the per-shape limb pass and the root collision fix, updates the decals of the high
// actors, and hands the cloned root back through the output pointer.
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
};

class NiNode;

class NiAVObject : public NiObjectNET
{
public:
    static void* operator new(size_t aSize);
    static void operator delete(void* apMem);
    virtual void GetRTTI();
    virtual void Vfunc18();
    virtual void Vfunc20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiNumChildren);
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
};


template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCur) : pCur(apCur) {}
    T& operator*() const { return *pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    T* pCur;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();
    void Deallocate();
    void* QBuffer() { return pBuffer; }
protected:
    ~BSTAlignedHeapArrayAllocatorBase();
public:
    void* pBuffer;
    unsigned int iAllocSize;
    unsigned int unk0C;
};

template <int ALIGN>
struct BSTAlignedHeapArrayAllocator
{
    class AlignedAllocator : public BSTAlignedHeapArrayAllocatorBase
    {
    };

    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
    public:
        AllocatorFunctor(AlignedAllocator* apAllocator) : pAllocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        AlignedAllocator* pAllocator;
    };
};

void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: the base's out-of-line constructor and destructor called by address (the shared header keeps them opt-in)
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
    }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(Allocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTAlignedArray : public BSTArray<T, BSTAlignedHeapArrayAllocator<16>::AlignedAllocator>
{
public:
    explicit BSTAlignedArray(uint32_t auiReserve)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
        InitialReserve(functor, auiReserve, sizeof(T));
    }
};

template <class T, class A>
BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<T*>(arArray.QBuffer());
    return BSTArrayIterator<T>(pFirst);
}

template <class T, class A>
BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()) + arArray.size);
}

// Q14: the aligned array's begin as one conditional (the buffer is loaded before the count test)
template <class T>
BSTArrayIterator<T> begin(BSTAlignedArray<T>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()));
}

template <class T>
BSTArrayIterator<T> end(BSTAlignedArray<T>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.QBuffer()) + arArray.size);
}

// Q14: the end pointer set as zero-then-assign
template <class T, class A>
T* QEnd(BSTArray<T, A>& arArray)
{
    T* pLast = 0;
    if (arArray.size)
        pLast = static_cast<T*>(arArray.QBuffer()) + arArray.size;
    return pLast;
}

struct DISMEMBERMENT_CREATION_DATA
{
    __m128 Rotate0;
    __m128 Rotate1;
    __m128 Rotate2;
    __m128 Translate;
    uint64_t unk40;
    NiNode* pRoot;
    NiNode* pLimbNode;
    uint64_t spDismemberTexSet_m_pObject;
    uint64_t spMeatCollarTexSet_m_pObject;
    uint64_t DismemberObject_pObject;
    uint64_t DismemberObject_spInstanceData_pPtr;
    uint64_t pDismemberLocation;
    float fCutOffset;
    uint32_t fCutRadius;
    uint64_t unk88;
    uint32_t eDismemberCause;
    uint32_t uiSegment;
    uint32_t unk98;
    uint8_t bBloodyMess;
    uint8_t bModelSwapDismemberment;
    uint8_t bNoBodyStump;
    bool bUseNodes;
};

namespace BSDismember
{
    struct DismemberCSData;
    struct BoneMapEntry;
}



template <class Key, class Index, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy : public Allocator
{
public:
    struct Node
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        Node* pFirstChild;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint32_t uiCount;
        uint32_t unk6C;
        uint64_t unk70;
        uint64_t unk78;
    };

    BSTBTreePolicy() : uiSize(0), uiOrder(6), pRoot(0), unk18(0)
    {
        Node* pNode = static_cast<Node*>(Allocator::Allocate(NODE_SIZE));
        pNode->uiCount = 0;
        pNode->pFirstChild = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    uint32_t uiSize;
    uint32_t uiOrder;
    Node* pRoot;
    uint64_t unk18;
};

typedef BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0> BoneMap;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int SIZE>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
public:
    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(0), pEntries(0) {}
protected:
    ~BSTScatterTableBase();
public:
    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t unk18;
    void* pEntries;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const uint32_t BSTScatterTableKernel_deadbeef_NiObject_bool_256;

template <class Value>
class NiObjectMap : public BSTScatterTableBase<BSTScatterTableTraits<NiObject*, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, Value, BSTScatterTableDefaultKVStorage> >, 256> >
{
public:
    NiObjectMap(const uint32_t* apSentinel) { this->pSentinel = apSentinel; }
};

struct ObjectMapHolder
{
    uint64_t unk00;
};

struct CloneObjectMap : public ObjectMapHolder, public NiObjectMap<NiObject*>
{
    CloneObjectMap() : NiObjectMap<NiObject*>(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256) {}
};

struct ProcessedMap : public ObjectMapHolder, public NiObjectMap<bool>
{
    ProcessedMap() : NiObjectMap<bool>(&BSTScatterTableKernel_deadbeef_NiObject_bool_256) {}
};

extern const bool NiObjectNET_ms_cAppendCharacter;

namespace BSDismember
{
    struct CloneDimensions
    {
        CloneDimensions() : bFlag(NiObjectNET_ms_cAppendCharacter)
        {
            // Q14: the depth assigned in the body, after the flag (store order)
            uiDepth = 1;
            Scale.x = Scale.y = Scale.z = 1.0f;
        }
        CloneObjectMap ClonedObjects;
        ProcessedMap ProcessedObjects;
        uint32_t uiDepth;
        bool bFlag;
        NiPoint3 Scale;
    };

    class FindRootFunctor
    {
    public:
        FindRootFunctor(BoneMap& arMap) : pBoneMap(&arMap), pRoot(0), uiCount(0) {}
        void operator()(NiNode* apNode)
        {
            if (apNode)
                DoFind(apNode);
        }
    private:
        bool DoFind(NiNode* apNode);
    public:
        BoneMap* pBoneMap;
        NiNode* pRoot;
        uint32_t uiCount;
    };

    class CloneBoneFunctor
    {
    public:
        CloneBoneFunctor(BoneMap& arMap, void* apInput, CloneDimensions& arDimensions, NiNode* apRoot)
            : pBoneMap(&arMap), pInput(apInput), pDimensions(&arDimensions), pRoot(apRoot), pHitBone(0), bA(false), bB(false)
        {
        }
        NiNode* CloneRoot();
    private:
        NiNode* DoClone(NiNode* apNode, bool abA, bool abB);
    public:
        BoneMap* pBoneMap;
        void* pInput;
        CloneDimensions* pDimensions;
        NiNode* pRoot;
        NiNode* pHitBone;
        bool bA;
        bool bB;
    };
}

struct LimbEntry
{
    NiPointer<NiAVObject> spObject;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

struct HighActorEntry;

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t HighActorHandleArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t LowActorHandleArray_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t MiddleHighActorHandleArray_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t MiddleLowActorHandleArray_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BSTArray<HighActorEntry*> HighActors;
    BSSpinLock ListLock;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

namespace BSGraphics
{
    class Renderer
    {
    };
    extern Renderer gRenderer;
}

// Q14: the renderer's lock pair and the name setter, called by address (the symbol map has no usable names for them)
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* apRenderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* apRenderer);
void NiObjectNET_SetName(NiObjectNET* apObject, const BSFixedString& arName);

extern const BSFixedString FixedStrings_strLimbNodeName;

class BGSDismembermentManager
{
public:
    class DismemberState
    {
    public:
        DISMEMBERMENT_CREATION_DATA CreationData;
        BSTArray<BSDismember::DismemberCSData*> PostProcessShapeDataArray;
        BSTArray<NiPointer<BSSubIndexTriShape> > PostProcessDecalArray;
        NiPointer<NiNode> spPrevLimb;
        NiNode* pLimbRoot;
    };

    void PostprocessCut(NiPointer<NiNode>& aOutput, DismemberState& arInput);
};

// Q14: the root read through the functor's own state pointer
inline NiNode* BSDismember::CloneBoneFunctor::CloneRoot()
{
    return DoClone(static_cast<BGSDismembermentManager::DismemberState*>(pInput)->CreationData.pRoot, false, false);
}

enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};

struct HitBoneFunctor
{
    int* pIntersectedSubSegment;
    BGSDismembermentManager::DismemberState* pInput;
};

struct CollectBonesFunctor
{
    NiPoint3A* pStumpCenter;
    BGSDismembermentManager::DismemberState* pInput;
    NiPoint3A* pLimbCenter;
    BoneMap* pBoneMap;
    BGSDismembermentManager* pManager;
    char* pLimbGeomName;
    BSTAlignedArray<LimbEntry>* pLimbA;
};

struct LimbFunctor
{
    NiPoint3A* pStumpCenter;
    BGSDismembermentManager* pManager;
    NiPoint3A* pLimbCenter;
    BGSDismembermentManager::DismemberState* pInput;
    NiNode** ppHitBone;
    NiPointer<NiNode>* pspRoot;
};

struct DecalFunctor
{
    NiPointer<BSSubIndexTriShape>* pDecal;
    BGSDismembermentManager::DismemberState* pInput;
    int* pIntersectedSubSegment;
};

ForEachResult BSDismember_lambda_18a1f8d4_operator_call(HitBoneFunctor* apFunctor, BSDismember::DismemberCSData* apData);
ForEachResult BSDismember_lambda_e4217d57_operator_call(CollectBonesFunctor* apFunctor, BSDismember::DismemberCSData* apData);
ForEachResult BSDismember_lambda_ee2718ad_operator_call(LimbFunctor* apFunctor, LimbEntry& arEntry);
ForEachResult BSDismember_lambda_5a24c1c7_operator_call(DecalFunctor* apFunctor, HighActorEntry*& arEntry);
void FixRootBoneCollision(NiPointer<NiNode>& arspRoot);

// Q14: the spin lock's acquire, inlined as the game's code has it
inline void LockSpin(BSSpinLock& arLock)
{
    uint32_t uiThread = GetCurrentThreadId();
    if (arLock.owningThread == uiThread)
    {
        _InterlockedIncrement((long*)&arLock.lockCount);
    }
    else
    {
        uint32_t uiSpins = 0;
        if (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0))
        {
            do
            {
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
            } while (_InterlockedCompareExchange((long*)&arLock.lockCount, 1, 0));
        }
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

// src: PC_PDB_2019 0x1402b14b0
void BGSDismembermentManager::PostprocessCut(NiPointer<NiNode>& aOutput, DismemberState& arInput)
{
    BSTAlignedArray<LimbEntry> limbA(32);
    char limbGeomName[] = "Limb";
    // Both functors pass these through to aligned SIMD operations.
    __declspec(align(16)) NiPoint3A stumpCenter(NiPoint3::ZERO);
    __declspec(align(16)) NiPoint3A limbCenter(NiPoint3::ZERO);
    NiPointer<NiNode> spResult;
    int intersectedSubSegment = -1;

    BSGraphics_Renderer_Lock(&BSGraphics::gRenderer);
    {
        HitBoneFunctor phitbone = { &intersectedSubSegment, &arInput };
        BSTArrayIterator<BSDismember::DismemberCSData*> it = begin(arInput.PostProcessShapeDataArray);
        BSTArrayIterator<BSDismember::DismemberCSData*> itEnd = end(arInput.PostProcessShapeDataArray);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<BSDismember::DismemberCSData*>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (BSDismember_lambda_18a1f8d4_operator_call(&phitbone, **pIt) != kForEachContinue)
                break;
        }
    }
    BSGraphics_Renderer_Unlock(&BSGraphics::gRenderer);

    BoneMap boneMap;
    {
        CollectBonesFunctor cb = { &stumpCenter, &arInput, &limbCenter, &boneMap, this, limbGeomName, &limbA };
        BSTArrayIterator<BSDismember::DismemberCSData*> it = begin(arInput.PostProcessShapeDataArray);
        BSTArrayIterator<BSDismember::DismemberCSData*> itEnd = end(arInput.PostProcessShapeDataArray);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<BSDismember::DismemberCSData*>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (BSDismember_lambda_e4217d57_operator_call(&cb, **pIt) != kForEachContinue)
                break;
        }
    }

    BSDismember::CloneDimensions dimensions;
    BSDismember::FindRootFunctor fr(boneMap);
    fr(arInput.CreationData.pRoot);
    BSDismember::CloneBoneFunctor cproc(boneMap, &arInput, dimensions, fr.pRoot);
    NiPointer<NiNode> sprootBoneParent(cproc.CloneRoot());
    NiNode* pHitBone = cproc.pHitBone;

    if (limbA.size && sprootBoneParent && pHitBone)
    {
        if (!arInput.pLimbRoot)
        {
            arInput.pLimbRoot = new NiNode(0);
            NiObjectNET_SetName(arInput.pLimbRoot, FixedStrings_strLimbNodeName);
            arInput.CreationData.pRoot->AttachChild(arInput.pLimbRoot, true);
        }
        LimbFunctor limbFunctor = { &stumpCenter, this, &limbCenter, &arInput, &pHitBone, &sprootBoneParent };
        BSTArrayIterator<LimbEntry> it = begin(limbA);
        BSTArrayIterator<LimbEntry> itEnd = end(limbA);
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<LimbEntry>* pIt = &it;
        for (; *pIt != itEnd; ++*pIt)
        {
            if (BSDismember_lambda_ee2718ad_operator_call(&limbFunctor, **pIt) != kForEachContinue)
                break;
        }
        FixRootBoneCollision(sprootBoneParent);
    }
    spResult = sprootBoneParent;

    BSTArrayIterator<NiPointer<BSSubIndexTriShape> > decalIt = begin(arInput.PostProcessDecalArray);
    NiPointer<BSSubIndexTriShape>* pDecalEnd = QEnd(arInput.PostProcessDecalArray);
    // Q14: the iterator is reached through its address, which keeps it in its stack slot
    BSTArrayIterator<NiPointer<BSSubIndexTriShape> >* pDecalIt = &decalIt;
    for (; pDecalIt->pCur != pDecalEnd; ++*pDecalIt)
    {
        ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        DecalFunctor decalFunctor = { &**pDecalIt, &arInput, &intersectedSubSegment };
        LockSpin(pProcessLists->ListLock);
        for (BSTArrayIterator<HighActorEntry*> entryIt = begin(pProcessLists->HighActors),
             entryEnd = end(pProcessLists->HighActors); entryIt != entryEnd; ++entryIt)
        {
            if (BSDismember_lambda_5a24c1c7_operator_call(&decalFunctor, *entryIt) != kForEachContinue)
                break;
        }
        pProcessLists->ListLock.Unlock();
    }

    aOutput = spResult;
}
}   // namespace ns_BGSDismembermentManager_PostprocessCut
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
