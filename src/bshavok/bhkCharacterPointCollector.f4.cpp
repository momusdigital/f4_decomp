// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "Setting.h"
#include "NiPointer.h"
#include "shared/CFilter.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"

// @f4 0x141e1af90  bshavok/bhkCharacterPointCollector.cpp:32
namespace ns_bhkCharacterPointCollector_dtor {
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
extern __declspec(thread) unsigned int etMemContextS;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyID;
        unsigned short materialID;
        unsigned shapeKey, filterInfo;
        unsigned __int64 userData;
    };
    hkVector4f position, normal;
    float fraction;
    BodyInfo queryBody, hitBody;
    unsigned queryType, hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
protected:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
public:
    virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
public:
    virtual ~hknpAllHitsCollector() { reset(); }
    virtual void reset() {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
};
class BSTAlignedHeapArrayAllocatorBase {
public:
    void* data;
    unsigned int capacity;
};
extern void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* self);
template<int Alignment> struct BSTAlignedHeapArrayAllocator { class Allocator; };
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};
class bhkWorld;
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct CollisionData {
        hknpCollisionResult hit;
        hkVector4f contact;
        NiPointer<NiRefObject> object;
        char result[8];
    };
    unsigned CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
    virtual ~bhkCharacterPointCollector();
};

// src: PC_PDB_2019 0x141e1af90
bhkCharacterPointCollector::~bhkCharacterPointCollector()
{
    MemoryContextScope context(0x39);
    auto& collisions = CollisionA;
    CollisionData* items = static_cast<CollisionData*>(collisions.data);
    if (items) {
        const unsigned count = collisions.size;
        if (count) {
            const size_t elementCount = count;
            for (size_t i = 0; i < elementCount; ++i)
                items[i].~CollisionData();
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&collisions);
        collisions.size = 0;
    }
}
}   // namespace ns_bhkCharacterPointCollector_dtor

// @f4 0x141e1b920  bshavok/bhkCharacterPointCollector.cpp:283
namespace ns_bhkCharacterPointCollector_handleCollisions {
extern __declspec(thread) int etMemContextS;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class AutoMemContext {
public:
    AutoMemContext(int eContext) {
        eOldContext = etMemContextS;
        etMemContextS = eContext;
    }
    ~AutoMemContext() {
        etMemContextS = eOldContext;
    }

private:
    int eOldContext;
};


template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* p) : pCurrent(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

extern void BSTArray_Remove_bhkCharacterPointCollector(void* pArray, uint32_t uiIndex, uint32_t uiCount);

template <class T, class Alloc>
class CollisionBSTArray : public Alloc, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer) + size);
    }

    iterator RemoveAt(iterator it) {
        uint32_t uiIndex = static_cast<uint32_t>(it.pCurrent - static_cast<T*>(pBuffer));
        BSTArray_Remove_bhkCharacterPointCollector(this, uiIndex, 1);
        if (size == 0) {
            return iterator();
        }
        return iterator(static_cast<T*>(pBuffer) + uiIndex);
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& func) {
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it) {
            if (func(*it) == BSContainer::kAbort) {
                return BSContainer::kAbort;
            }
        }
        return BSContainer::kContinue;
    }

    template <class Pred>
    void ConditionalRemove(const Pred& pred) {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(); it != end() && eResult == BSContainer::kContinue; ) {
            bool bRemove = false;
            eResult = pred(*it, bRemove);
            if (bRemove) {
                it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
};

struct hknpCollisionResult {
    struct BodyInfo {
        uint32_t m_bodyId;
        uint32_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<size_t> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

class bhkTrapListener {
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& result) = 0;
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& result) = 0;
};

class bhkWorld {
public:
    uint8_t unk00[0x160];
    bhkTrapListener* pTrapListener;

    bhkTrapListener* GetTrapListener() const { return pTrapListener; }
};

class hknpBSWorld {
public:
    uint8_t unk00[0x6d0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

extern const hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* pColObj);

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void reset() {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct __declspec(align(16)) CollisionData {
        uint32_t eColState;
        uint32_t unk04[3];
        hknpCollisionResult Point;
        bhkNPCollisionObject* spColObj;
        uint64_t unk78;
    };

    struct CollisionHandlerFunc {
        BSContainer::ForEachResult operator()(CollisionData& data) {
            const hknpBSWorld* pWorld = bhkNPCollisionObject_GetWorld(data.spColObj);
            bhkWorld* pBhkWorld = pWorld ? pWorld->GetBhkWorld() : 0;
            if (pBhkWorld) {
                CFilter filter = data.spColObj->GetCollisionFilterInfo();
                uint32_t uiLayer = filter.uiFilter & 0x7f;
                bool isTrap = (uiLayer == 14 || uiLayer == 16);
                bhkTrapListener* pListener = isTrap ? pBhkWorld->GetTrapListener() : 0;
                if (pListener) {
                    if (data.eColState == 0) {
                        pListener->contactPointAddedCallback(data.Point);
                    } else if (data.eColState == 1) {
                        pListener->contactPointRemovedCallback(data.Point);
                    }
                }
            } else if (pWorld) {
                data.eColState = 1;
            }
            return BSContainer::kContinue;
        }
    };

    void handleCollisions();

private:
    uint32_t CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    CollisionBSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CollisionA;
};

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(bhkCharacterPointCollector::CollisionData& data, bool& bRemove) const {
        bRemove = (data.eColState == 1);
        if (!bRemove) {
            data.eColState = 1;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x141e1b920
void bhkCharacterPointCollector::handleCollisions() {
    AutoMemContext context(0x39);
    hknpAllHitsCollector::reset();

    CollisionHandlerFunc handler;
    CollisionA.ForEach(handler);

    CollisionRemovalPredicate predicate;
    CollisionA.ConditionalRemove(predicate);
}
}   // namespace ns_bhkCharacterPointCollector_handleCollisions

// @f4 0x141e1bb90  bshavok/bhkCharacterPointCollector.cpp:196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCharacterPointCollector_filterOutEdgeHits {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern __declspec(thread) unsigned int etMemContextS;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyID;
        unsigned short materialID;
        unsigned shapeKey, filterInfo;
        unsigned __int64 userData;
    };
    hkVector4f position, normal;
    float fraction;
    BodyInfo queryBody, hitBody;
    unsigned queryType, hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject {
protected:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
protected:
    hkInplaceArray<hknpCollisionResult,10> m_hits;
};
class bhkWorld;
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    unsigned CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    void filterOutEdgeHits();
};

// src: PC_PDB_2019 0x141e1bb90
void bhkCharacterPointCollector::filterOutEdgeHits() {
    MemoryContextScope context(0x39);
    if (!m_hits.getSize()) return;
    for (int hit = m_hits.getSize() - 1; hit > 0; --hit) {
        for (int face = hit - 1; face--;) {
            const hknpCollisionResult& edge = m_hits[hit];
            const hknpCollisionResult& faceHit = m_hits[face];
            bool occluded = false;
            if (faceHit.queryBody.userData == 1 && edge.queryBody.userData != 1) {
                hkVector4f delta;
                delta.setSub(faceHit.position, edge.position);
                occluded = delta.dot<3>(faceHit.normal).getReal() > 0.0f;
            }
            if (occluded) {
                m_hits.removeAt(hit);
                break;
            }
        }
    }
    if (pStartCollector) {
        for (int face = pStartCollector->getNumHits(); face--;) {
            for (int hit = m_hits.getSize(); hit--;) {
                const hknpCollisionResult& edge = m_hits[hit];
                const hknpCollisionResult& faceHit = pStartCollector->getHits()[face];
                bool occluded = false;
                if (faceHit.queryBody.userData == 1 && edge.queryBody.userData != 1) {
                    hkVector4f delta;
                    delta.setSub(faceHit.position, edge.position);
                    occluded = delta.dot<3>(faceHit.normal).getReal() > 0.0f;
                }
                if (occluded)
                    m_hits.removeAt(hit);
            }
        }
    }
}
}   // namespace ns_bhkCharacterPointCollector_filterOutEdgeHits
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e1c030  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_bhkCharacterPointCollector {
// src: PC_PDB_2019 0x141e1c030
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned int m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

class bhkCharacterPointCollector {
public:
    enum bhkCollisionObjectState {
        COLLISION_OBJECT_NEW, COLLISION_OBJECT_REMOVED, COLLISION_OBJECT_UNTOUCHED
    };

    struct CollisionData {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiRefObject* spColObj;

        ~CollisionData() {
            if (spColObj)
                spColObj->DecRefCount();
        }
    };
};

typedef bhkCharacterPointCollector::CollisionData CollisionData;
static_assert(sizeof(CollisionData) == 128, "collision record size");


template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T> class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* item) : pCurrent(item) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
protected:
    const T* pCurrent;
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(CollisionData& item, bool& removed) const {
        removed = item.eColState == bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        if (!removed)
            item.eColState = bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        return BSContainer::Continue;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* buffer() { return static_cast<T*>(pBuffer); }
    Iterator begin() { if (!size) return Iterator(0);
        return Iterator(buffer()); }
    Iterator end() { return Iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned int index, unsigned int count);

    Iterator RemoveAt(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        Remove(index, 1);
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    Iterator RemoveFast(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        unsigned int tail = size - index - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(buffer(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    template<class Predicate>
    void ConditionalRemove(const Predicate& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x141e1c030
template<> template<>
void BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConditionalRemove(
    const CollisionRemovalPredicate& aFunctor, bool abRemoveFast)
{
    Iterator curr = begin();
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
}   // namespace ns_BSTArray_ConditionalRemove_bhkCharacterPointCollector
