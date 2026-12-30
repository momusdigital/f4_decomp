#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "shared/BSTArrayIterator.h"

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class Actor;
class BGSArtObject;

// src: PC_PDB_2019 (ScrapHeap::Allocate 0x141b13f70)
class ScrapHeap
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;   // 0x0
};

// src: PC_PDB_2019 (BSTempEffect; only the effect type is read here)
class BSTempEffect
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void Get3D();
    virtual void GetManagerHandlesSaveLoad();
    virtual void GetClearWhenCellIsUnloaded();
    virtual int GetType() const;   // slot 47 (+0x178) src: reasoned name (the effect kind; 9 = a model reference effect)
};

// src: PC_PDB_2019 (ReferenceEffect : BSTempEffect)
class ReferenceEffect : public BSTempEffect
{
public:
    Actor* GetTargetActor();   // 0x140c7c130
};

// src: PC_PDB_2019 (ModelReferenceEffect : ReferenceEffect; only the art object is read here)
class ModelReferenceEffect : public ReferenceEffect
{
public:
    void* unk08[22];             // 0x08-0xb7, not read here
    BGSArtObject* pArtObject;    // 0xb8
};

// src: PC_PDB_2019 (BSTListNode<T>: next, previous, item)
template <class T>
struct BSTListNode
{
    BSTListNode* pNext;   // 0x00
    BSTListNode* pPrev;   // 0x08
    T kItem;              // 0x10
};

class BSTListScrapAllocator;

// src: PC_PDB_2019 (BSTList<T, Allocator>: a ring with a head node, made on first use)
template <class T, class Allocator>
class BSTList
{
public:
    // src: PC_PDB_2019 0x14055e540 (kept copy of AddFront for this list)
    bool AddFront(const T& aItem)
    {
        if (!pHead && !CreateList())
            return false;
        BSTListNode<T>* pNode = CreateNode(aItem);
        if (!pNode)
            return false;
        pNode->pPrev = pHead;
        pNode->pNext = pHead->pNext;
        pHead->pNext->pPrev = pNode;
        pHead->pNext = pNode;
        return true;
    }

private:
    bool CreateList();
    // src: PC_PDB_2019 0x1407a40c0 (kept copy of CreateNode for another list)
    BSTListNode<T>* CreateNode(const T& aItem)
    {
        BSTListNode<T>* pNode = static_cast<BSTListNode<T>*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(sizeof(BSTListNode<T>), __alignof(BSTListNode<T>)));
        if (pNode)
            new (&pNode->kItem) T(aItem);
        return pNode;
    }

    BSTListNode<T>* pHead;   // 0x0
};

// src: PC_PDB_2019 (BGSBodyPart; only the art object compared here is read)
class BGSBodyPart
{
public:
    void* unk000[33];            // 0x000-0x107, not read here
    BGSArtObject* pArtObject;    // 0x108 src: reasoned name (compared with the effect's art object)
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (<lambda_7b2d1e90f687dd7bbe7a895c7cb2640f>, BGSBodyPart.cpp: collects the actor's model reference effects
// that show this art object)
struct lambda_7b2d1e90f687dd7bbe7a895c7cb2640f
{
    Actor*& rpActor;                                                        // 0x00
    const BGSBodyPart& rBodyPart;                                           // 0x08
    BSTList<ModelReferenceEffect*, BSTListScrapAllocator>& rEffects;        // 0x10

    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& aspEffect) const
    {
        BSTempEffect* pTempEffect = aspEffect.get();   // Q14: the pointer read once (through aspEffect twice it is re-read after the virtual call)
        if (pTempEffect->GetType() == 9)
        {
            ModelReferenceEffect* pEffect = static_cast<ModelReferenceEffect*>(pTempEffect);
            if (pEffect->GetTargetActor() == rpActor && pEffect->pArtObject == rBodyPart.pArtObject)
                rEffects.AddFront(pEffect);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14055dcc0
template BSContainer::ForEachResult BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ForEach<lambda_7b2d1e90f687dd7bbe7a895c7cb2640f>(
    const lambda_7b2d1e90f687dd7bbe7a895c7cb2640f& functor) const;
