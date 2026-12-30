// src/f4staging/f4blk_140180000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140184280
namespace f4m_140184280 {
class BSTempEffect;
template <class T> class NiPointer;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void DetachChild(NiAVObject* apChild);

    char pad10[0x18];
    NiNode* pParent;
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
    bool UpdateGeomArray(unsigned int auiFlags);

    char pad30[0xd8];
    unsigned long long uiFlags;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSDecalNode : public NiNode
{
public:
    void FUN_14018a920(bool abForce);   // BGSDecalNode::RemoveFromDecalList (no decorated name in the shared map)

    char pad30[0x110];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
};

namespace
{
// Detaches a temporary decal node that has no decals left (src: PC_PDB_2019 functor name; body from the game's code).
struct RemoveTempDecalNodeFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<BGSDecalNode>& arspNode, bool& abShouldDelete) const
    {
        if (arspNode)
        {
            if (arspNode->pParent)
            {
                arspNode->FUN_14018a920(false);
                if (arspNode->DecalA.size == 0)
                {
                    NiPointer<BSFadeNode> spFadeNode(BSFadeNode::FindParentFadeNode(arspNode));
                    arspNode->pParent->DetachChild(arspNode);
                    if (spFadeNode)
                    {
                        spFadeNode->uiFlags &= ~0x40000000ull;
                        spFadeNode->UpdateGeomArray(0xFFFFFFFF);
                    }
                    abShouldDelete = true;
                }
            }
            else
            {
                abShouldDelete = true;
            }
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140184280
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::ConditionalRemove<const RemoveTempDecalNodeFunctor>(
    const RemoveTempDecalNodeFunctor& aFunctor, bool abRemoveFast);
}   // namespace f4m_140184280

// @f4 0x140184460
namespace f4m_140184460 {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiAVObject;
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};

class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char DAT_1458d45f0[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(DAT_1458d45f0) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void FUN_140184460(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_1a4c5243953402da975abf251f5e1129> (same body as 0x140184bd0)
// src: PC_PDB_2019 0x140184460
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::FUN_140184460(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140184460

// @f4 0x1401845f0
namespace f4m_1401845f0 {
// BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ConditionalRemove over the cell test of
// BGSDecalManager::RemoveAllDecalsFromCell: every emitter whose particle effect belongs to the cell
// being unloaded loses its back pointer, is deleted, and is dropped from the array.
// src: PC_PDB_2019 0x1401845f0


class TESObjectCELL;
class BGSImpactData;
class BGSDecalEmitter;
class BGSParticleObjectCloneTask;

// Gamebryo's reference-counted base (after CommonLibF4 NiRefObject.h).  src: RTTI (vtable)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
};

class NiAVObject : public NiObject {
};

class NiNode : public NiAVObject {
};

// src: PC_PDB_2019 NiMatrix3 / NiPoint3 / NiTransform
class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 Rotate;
    NiPoint3 Translate;
    float fScale;
};

// src: PC_PDB_2019 BSTempEffect
class BSTempEffect : public NiObject {
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    uint32_t uiEffectID;
};

// src: PC_PDB_2019 BSTempEffectParticle
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    uint32_t uiFlags;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    BSSoundHandle Sound1;
    BSSoundHandle Sound2;
};

// src: PC_PDB_2019 BGSDecalEmitter
class BGSDecalEmitter {
public:
    ~BGSDecalEmitter() { spParticleData = 0; }

    int iDecalsToEmit;
    bool bFinished;
    BGSImpactData* pDecalImpactData;
    NiPointer<BSTempEffectParticle> spParticleData;
};

// The game's allocator singleton: its buffer and the fence its initialisation state is read from.
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
    friend struct DecalEmitterCellTest;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// The predicate of BGSDecalManager::RemoveAllDecalsFromCell over its emitter array: the cell is held by
// reference, as the captured parameter.  src: FUN_140183e80 (the predicate's own out-of-line body)
struct DecalEmitterCellTest {
    BSContainer::ForEachResult operator()(BGSDecalEmitter* apEmitter, bool& abRemove) const
    {
        if (apEmitter != 0) {
            BSTempEffectParticle* pParticle = apEmitter->spParticleData.m_pObject;
            if (pParticle != 0 && pParticle->pCell == pCell) {
                pParticle->pDecalEmitter = 0;
                apEmitter->~BGSDecalEmitter();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                DAT_1438cc980.Deallocate(apEmitter, false);
                abRemove = true;
            }
        }
        return BSContainer::kContinue;
    }

    TESObjectCELL*& pCell;
};

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : m_pItem(apItem) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& aOther) const { return m_pItem != aOther.m_pItem; }
    T& operator*() const { return *m_pItem; }
    BSTArrayIterator& operator++()
    {
        ++m_pItem;
        return *this;
    }

    T* m_pItem;
};

// The engine's dynamic array over the shared base types.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    Iterator QItemPtr(uint32_t auiIndex)
    {
        if (size == 0)
            return Iterator(0);
        return Iterator(static_cast<T*>(this->data) + auiIndex);
    }
    Iterator QBegin() { return QItemPtr(0); }
    Iterator QEnd() { return QItemPtr(size); }

    void Clear(bool abFreeMemory)
    {
        if (this->data != 0) {
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void Remove(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        if (size == auiCount) {
            Clear(false);
        } else {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    void RemoveFast(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        uint32_t uiMove = auiCount;
        if (size - auiIndex - auiCount < uiMove)
            uiMove = size - auiIndex - auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    struct Cur {
        Cur(const Iterator& aStart) : it(aStart) {}
        Iterator it;
    };

    struct Next {
        Iterator fast;
        Iterator ordered;
    };

    void FUN_1401845f0(const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::FUN_1401845f0(const DecalEmitterCellTest& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    typename BSTArray<T, Allocator>::Cur kCur(QBegin());
    typename BSTArray<T, Allocator>::Next kNext;
    bool bRemove = false;
    while (kCur.it != QEnd() && eResult == BSContainer::kContinue) {
        bRemove = false;
        eResult = aFunctor(*kCur.it, bRemove);
        if (bRemove) {
            if (abRemoveFast) {
                RemoveFast(kCur.it, 1, kNext.fast);
                kCur.it = kNext.fast;
            } else {
                Remove(kCur.it, 1, kNext.ordered);
                kCur.it = kNext.ordered;
            }
        } else {
            ++kCur.it;
        }
    }
}

template void BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>::FUN_1401845f0(
    const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
}   // namespace f4m_1401845f0

// @f4 0x140184a00
namespace f4m_140184a00 {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove, Remove and
// the lambda's operator() are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Reference count at +0x08; slot 1 of the vtable frees the object when the count reaches zero.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSTempEffect : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }

    T* pObject;
};

// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { if (size == 0) return iterator(0); return iterator(GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the decal manager's lambda (its type has no source name); its operator() is not inlined here.
struct DecalRemoveTest;
BSContainer::ForEachResult FUN_140183be0(const DecalRemoveTest* apThis, BSTempEffect* apEffect, bool& abRemove);

struct DecalRemoveTest
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect, bool& abRemove) const { return FUN_140183be0(this, apEffect, abRemove); }
};

// src: PC_PDB_2019 0x140184a00
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        // Guess: the raw pointer is read into a local before the flag is cleared; the original line is not known.
        BSTempEffect* pItem = *curr;
        bool bshouldDelete = false;
        eResult = aFunctor(pItem, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove<DecalRemoveTest>(const DecalRemoveTest& aFunctor, bool abRemoveFast);
}   // namespace f4m_140184a00

// @f4 0x140184bd0
namespace f4m_140184bd0 {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class NiAVObject;
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};

class NiAVObject : public NiObject {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void unresolved_vfunc_44();
    virtual void SetAppCulled(bool);
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char DAT_1458d45f0[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(DAT_1458d45f0) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void FUN_140184bd0(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_c8617226e8860518f994fb814b4b556e>
// src: PC_PDB_2019 0x140184bd0
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::FUN_140184bd0(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace f4m_140184bd0

// @f4 0x140184dc0
namespace f4m_140184dc0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*,unsigned int*);
public:
    static MemoryManager& GetSingleton(){if(DAT_1438cce00!=2)UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980),&DAT_1438cce00);return DAT_1438cc980;}
    void Deallocate(void*,bool);
};
class NiRefObject {public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;void IncRefCount(){_InterlockedIncrement(&m_uiRefCount);}void DecRefCount(){const unsigned int count=_InterlockedDecrement(&m_uiRefCount);if(count==0)DeleteThis();}};
template<class T> class NiPointer {
    T* m_pObject;
public:
    ~NiPointer(){if(m_pObject)m_pObject->DecRefCount();}
    NiPointer& operator=(T* next){T* old=m_pObject;if(old!=next){if(next)next->IncRefCount();m_pObject=next;if(old)old->DecRefCount();}return *this;}
};
class BGSImpactData;
class BSTempEffectParticle : public NiRefObject {};
class BGSDecalEmitter {
public:
    int iDecalsToEmit;bool bFinished;BGSImpactData* pDecalImpactData;NiPointer<BSTempEffectParticle> spParticleData;
    ~BGSDecalEmitter(){spParticleData=0;}
    static void operator delete(void* memory){MemoryManager::GetSingleton().Deallocate(memory,false);}
};
namespace BSContainer {
    enum ForEachResult { Stop,Continue };
    template<class T> struct ArrayElementDeleter {ForEachResult operator()(T*& element){delete element;return Continue;}};
}
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const T* last)const{return pCurrent!=last;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
namespace BSContainer {
template<class Iterator,class End,class Functor> ForEachResult ForEach(Iterator& current,const End& end,Functor& functor) {
    for(;current!=end;++current) if(functor(*current)==Stop)return Stop;
    return Continue;
}
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(size==0?0:static_cast<T*>(data));}
    T* EndPointer(){if(size==0)return 0;return static_cast<T*>(data)+size;}
    template<class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};
// src: PC_PDB_2019 0x140184dc0
template<> template<> BSContainer::ForEachResult BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSDecalEmitter> >(BSContainer::ArrayElementDeleter<BGSDecalEmitter>& functor) {
    auto current=begin();
    const auto last=EndPointer();
    return BSContainer::ForEach(current,last,functor);
}
}   // namespace f4m_140184dc0
