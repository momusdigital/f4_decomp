// src/f4staging/f4blk_140250000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include "havok_base.h"
#include "TESObjectREFR.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "TESForm.h"
#include <type_traits>
#include "MemoryManager.h"
#include <vector>

// @f4 0x140251030
namespace f4m_140251030 {
// 32-byte vector pair (two 16-byte SIMD values).
struct VectorPair
{
    __m128 first;
    __m128 second;  // 0x10
};

struct Heap;

// Growable array whose capacity word keeps two flag bits at the top.
struct VectorPairArray
{
    VectorPair* data;
    int size;            // 0x08
    uint32_t capacity;   // 0x0c

    void FUN_140251030(Heap* heap, const VectorPair& value);
};

void FUN_1414d7200(Heap* heap, VectorPairArray* array, uint32_t itemSize);

// Appends a copy of the value, growing the array first when it is full.
void VectorPairArray::FUN_140251030(Heap* heap, const VectorPair& value)
{
    if (size == (capacity & 0x3fffffff))
        FUN_1414d7200(heap, this, sizeof(VectorPair));
    new (&data[size]) VectorPair(value);
    ++size;
}
}   // namespace f4m_140251030

// @f4 0x140251290
namespace f4m_140251290 {
extern "C" void* FUN_14063baf0(void* self, uint32_t id);
extern "C" bool FUN_1403f4070(void* self);
extern "C" void FUN_1414ae7e0(void* self, void* arg);

extern "C" void FUN_140251290(void* self, void* arg)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x40);
    void* obj = FUN_14063baf0(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90), id);
    if (obj != nullptr && FUN_1403f4070(obj)) {
        return;
    }
    FUN_1414ae7e0(self, arg);
}
}   // namespace f4m_140251290

// @f4 0x1402512e0
namespace f4m_1402512e0 {
struct hknpCollisionResult
{
    char pad00[0x40];
    uint32_t m_hitBodyId;               // 0x40
    char pad44[0x1c];
};

class hknpBSWorld;
class TESObjectREFR;

struct ObjectHandle
{
    uint32_t value;
};

struct ScenePlacement
{
    char pad00[0x60];
    ObjectHandle handle;                // 0x60
    char pad64[0xc];
};

extern ScenePlacement* DAT_1458e07b0;
extern uint32_t DAT_1458e07c0;
extern TESObjectREFR* DAT_1459d6fd0;

TESObjectREFR* FUN_14063baf0(const hknpBSWorld& arWorld, uint32_t aBodyId) throw();
ObjectHandle* FUN_140411410(TESObjectREFR* self, ObjectHandle* out) throw();

class hknpAnyHitCollector
{
public:
    virtual ~hknpAnyHitCollector();
    virtual void Slot1();
    virtual void Slot2();
    virtual void addHit(const hknpCollisionResult& arHit);
    void FUN_14165d110(const hknpCollisionResult& arHit);

    char pad08[0x88];
};

namespace Workshop
{
    class GroundIntersectCollector : public hknpAnyHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        const hknpBSWorld* pPhysicsWorld;       // 0x90
        const TESObjectREFR* pIgnore;           // 0x98
    };
}

// src: PC_PDB_2019 0x1402512e0
void Workshop::GroundIntersectCollector::addHit(const hknpCollisionResult& arHit)
{
    TESObjectREFR* ref = FUN_14063baf0(*pPhysicsWorld, arHit.m_hitBodyId);
    ObjectHandle handle;
    const ObjectHandle& refHandle = *FUN_140411410(ref, &handle);
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < DAT_1458e07c0 && found == (uint32_t)-1; ++i)
    {
        if (DAT_1458e07b0[i].handle.value == refHandle.value)
            found = i;
    }
    if (!ref || (ref != pIgnore && ref != DAT_1459d6fd0 && found >= 0xffffffffu))
        hknpAnyHitCollector::FUN_14165d110(arHit);
}
}   // namespace f4m_1402512e0

// @f4 0x140251390
namespace f4m_140251390 {
// src: PC_PDB_2019 0x140251390

struct hkVector4f { float m_x; float m_y; float m_z; float m_w; };

struct hknpBodyId
{
    unsigned int m_value;
    operator unsigned int() const { return m_value; }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};

struct BSTObjectArenaScrapAlloc { unsigned int m_unk00; unsigned int m_unk04; };

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
    bool SetAtImpl(Key const& arKey, Value const& arValue);
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline bool GetIsElement(T const& aKey) const
    {
        const typename Policy::Node* pNode = m_tree.m_pRoot;
        while (pNode)
        {
            unsigned int uiBegin = 0;
            unsigned int uiEnd = pNode->m_count;
            if (pNode->m_count != 0)
            {
                while (uiBegin < uiEnd)
                {
                    unsigned int uiMid = (uiBegin + uiEnd) >> 1;
                    if (aKey <= pNode->m_keys[uiMid])
                        uiEnd = uiMid;
                    else
                        uiBegin = uiMid + 1;
                }
                if (uiEnd < pNode->m_count && pNode->m_keys[uiEnd] == aKey)
                    return true;
            }
            pNode = pNode->m_children[uiEnd];
        }
        return false;
    }

    __forceinline bool SetAt(T arKey)
    {
        return m_tree.SetAtImpl(arKey, arKey);
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    unsigned int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

void Workshop::hknpCheckShelterHitsCollector::addHit(hknpCollisionResult const& arHit)
{
    BSTScrapSet<unsigned int>& rKeys = VisitedKeys;
    hknpBodyId idKey = arHit.m_queryBodyInfo.m_unk08;
    if (rKeys.GetIsElement(idKey))
        return;
    rKeys.SetAt(idKey);
    hknpAllHitsCollector::addHit(arHit);
}
}   // namespace f4m_140251390

// @f4 0x140251440
namespace f4m_140251440 {
class NiMatrix3 {
public:
    float entries[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

// src: PC_PDB_2019 (collision result layout)
struct hknpBodyId {
    hkUint32 m_value;
};

namespace hknpCollisionQueryType {
enum Enum { Unknown };
}

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkUint32 m_filterInfo;
        hkUint16 m_materialId;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// src: RTTI (collector hierarchy), reasoned from the hit accessor and inline hit storage
class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(hknpCollisionResult const& hit);
    virtual hknpCollisionResult const* getHits() const;
    virtual int getNumHits() const;

protected:
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
protected:
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    virtual void addHit(hknpCollisionResult const& hit);

private:
    void* m_bodyRemovedSlot;
    void* m_bodyAddedSlot;
};

// src: RTTI and reasoned layout from the world passed to FindBodyIdRef
class hknpBSWorld;
class bhkWorld {
public:
    virtual ~bhkWorld();

    hknpBSWorld const& GetWorld() const { return *world; }

private:
    NiTransform origin;
    NiPoint3 worldOrigin;
    void* physicsStepListeners;
    hknpBSWorld* world;
};

// src: PC_PDB_2019 (scene graph accessor declarations), reasoned partial layout for Parents
namespace BSConnectPoint {
class Parent;
class Parents : public NiExtraData {
public:
    BSTArrayHeapAllocator parentPoints;
};
}

class NiObjectNET {
public:
    NiExtraData* GetExtraData(BSFixedString const& name) const;
};

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
    // Unmapped virtual slots preceding the scene graph accessor.
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
public:
    virtual NiAVObject* Get3D() const;
    void GetTransform(NiTransform& transform) const;
};

// src: PC_PDB_2019 0x14063baf0
namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(hknpBSWorld const& world, hknpBodyId bodyId);
}

// src: PC_PDB_2019 (array type of the collector's candidate list)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

namespace Workshop {
// src: PC_PDB_2019 (collector fields), reasoned candidate data layout
struct __declspec(align(16)) MatchingConnectPoint {
    NiTransform transform;
    NiPoint3 location;
    NiPoint3 rotation;
    TESObjectREFR const* reference;
    BSConnectPoint::Parent* parent;
    float distanceSquared;
    float zRotation;
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
public:
    virtual void addHit(hknpCollisionResult const& arHit);

private:
    NiTransform const& DetectTransfWS;
    NiPoint3 kParentConnectPointLocation;
    bhkWorld const& rWorld;
    BSTArray<MatchingConnectPoint*, BSTArrayHeapAllocator> CandidatesA;
    MatchingConnectPoint ClosestConnectPoint;
    MatchingConnectPoint SmallestZRotationConnectPoint;
    NiTransform ClosestSnapPointTransf;
    BSConnectPoint::Parent* spParentConnectPoint;
    TESObjectREFR const* pWorkshopItem;
    unsigned int uiRejectedReferences;
    unsigned int uiMatchingReferences;
    float fRadiusSquared;
    float fWorkshopItemZRotate;
};

// src: reasoned from the connect-point visitor captures
struct MatchConnectPoints {
    NiTransform& transform;
    hknpClosestConnectPointCollector* collector;
    unsigned int& matchingSnapPoints;
    TESObjectREFR*& reference;
    unsigned int& rejectedSnapPoints;
};

struct VisitConnectPoints {
    BSConnectPoint::Parent const*& parent;
    MatchConnectPoints const& match;
};
}

// src: reasoned from the parent connect-point extra data lookup
extern BSFixedString DAT_146542bc0;
// src: PC_PDB_2019 (parentNameStr), with its initialization state and cleanup
extern unsigned int DAT_1458e0da8;
extern BSFixedString DAT_1458e0da0;
extern "C" void DAT_142b602f0();
extern "C" void FUN_141b41d40(BSFixedString* string, char const* text);
extern "C" void FUN_140221d30(BSTArrayHeapAllocator& parents,
                             Workshop::VisitConnectPoints const& visitor);

// src: PC_PDB_2019 0x140251440
void Workshop::hknpClosestConnectPointCollector::addHit(hknpCollisionResult const& arHit)
{
    int hitCount = getNumHits();
    hknpUniqueBodyIdHitCollector::addHit(arHit);
    if (getNumHits() <= hitCount)
        return;

    hknpBodyId hitBodyId = arHit.m_hitBodyInfo.m_bodyId;
    TESObjectREFR* prefr = TESHavokUtilities::FindBodyIdRef(rWorld.GetWorld(), hitBodyId);
    if (!prefr)
        return;

    NiTransform hitTransf;
    prefr->GetTransform(hitTransf);
    unsigned int uimatchingSnapPoints = 0;
    unsigned int uirejectedSnapPoints = 0;
    MatchConnectPoints match = {hitTransf, this, uimatchingSnapPoints, prefr, uirejectedSnapPoints};
    BSConnectPoint::Parent const* parent = 0;
    if (!prefr)
        return;

    NiAVObject* root = prefr->Get3D();
    if (root) {
        BSConnectPoint::Parents* parents = static_cast<BSConnectPoint::Parents*>(root->GetExtraData(DAT_146542bc0));
        if (parents) {
            if (!(DAT_1458e0da8 & 1)) {
                DAT_1458e0da8 |= 1;
                FUN_141b41d40(&DAT_1458e0da0, "WorkshopConnectPoints");
                atexit(DAT_142b602f0);
            }
            VisitConnectPoints visitor = {parent, match};
            FUN_140221d30(parents->parentPoints, visitor);
        }
    }

    if (uimatchingSnapPoints) {
        ++uiMatchingReferences;
        if (uirejectedSnapPoints == uimatchingSnapPoints)
            ++uiRejectedReferences;
    }
}
}   // namespace f4m_140251440

// @f4 0x1402515c0
namespace f4m_1402515c0 {
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPointPtr;

static inline const TESObjectREFR *AsActor(const TESObjectREFR *apReference) {
  return apReference->cFormType == 65 ? apReference : 0;
}

struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId, m_shapeMaterialId, m_shapeKey;
    union {
      unsigned m_shapeCollisionFilterInfo;
      struct {
        unsigned short flags, group;
      } filter;
    };
    hkUint64 m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
};
class hknpBSWorld;
struct bhkWorld {
  char state[0x60];
  hknpBSWorld *world;
  const hknpBSWorld & GetWorld() const { return *world; }
};
class hknpUniqueBodyIdHitCollector : public hkBaseObject {
public:
  virtual ~hknpUniqueBodyIdHitCollector();
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &arHit);
  virtual bool hasHit() const;
  virtual int getNumHits() const;
  char hitStorage[0x3f8];
};

struct BSTObjectArenaScrapAlloc;
template<class T, class Allocator, unsigned PageSize> class BSTObjectArena;
typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> ItemArena;

template<> class BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> {
  void *Reserve();
public:
  void *allocator;
  typedef TESObjectREFR *Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  __forceinline unsigned GetIndex(const Value &key) const {
    unsigned index = 0;
    for (Iterator it = begin(), last = end(); it.value != last.value;
         ++index, it.advance())
      if (*it.value == key)
        return index;
    return ~0u;
  }
  __forceinline void AddUnique(Value const &key);
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

inline void ItemArena::AddUnique(Value const &key) {
  if (GetIndex(key) == ~0u) {
    Value *slot = static_cast<Value *>(Reserve());
    if (slot)
      *slot = key;
  }
}

template<class T> struct BSTScrapSet { struct Entry; };
template<class Key, class Value, class Entry, class Allocator, unsigned NodeSize,
         unsigned Flags> class BSTBTreePolicy;
typedef BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry,
                      BSTObjectArenaScrapAlloc, 128, 0> InspectedSet;

template<> class BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *,
                              BSTScrapSet<TESObjectREFR *>::Entry,
                              BSTObjectArenaScrapAlloc, 128, 0> {
public:
  struct Node {
    TESObjectREFR *entries[6];
    Node *children[7];
    unsigned count;
  };
  char allocatorState[16];
  Node *root;
  size_t size;
  __forceinline bool QContainsKeyImpl(TESObjectREFR *const &key) const {
    bool found = false;
    for (Node *n = root; n;) {
      unsigned lo = 0, hi = n->count;
      if (hi) {
        do {
          unsigned m = (lo + hi) / 2;
          if (key <= n->entries[m])
            hi = m;
          else
            lo = m + 1;
        } while (lo < hi);
        if (hi < n->count && n->entries[hi] == key) {
          found = true;
          break;
        }
      }
      n = n->children[hi];
    }
    return found;
  }
  bool SetAtImpl(TESObjectREFR *const &arKey, TESObjectREFR *const &arValue);
};

namespace {
bool WouldSnap(const TESObjectREFR &arTarget, const TESObjectREFR &arItem,
               const TESObjectREFR *apSnappedItem, const SnapPointPtr &arspSnappedToPoint);
}

namespace Workshop {
bool SkipHit(const hknpBSWorld &arWorld, const hknpCollisionResult &arHit,
             bool aHitActors, TESObjectREFR **apHitReference);

class hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector {
  unsigned IgnoreBody;
  InspectedSet InspectedRefrSet;
  ItemArena *pSkippedRefsA;
  SnapPointPtr spSnappedToPoint;
  const TESObjectREFR *pWorkshopItem;
  const TESObjectREFR *pExcludedReference;
  const bhkWorld &rWorld;
  unsigned uiCount;

public:
  virtual void addHit(const hknpCollisionResult &arHit);
};

// src: PC_PDB_2019 0x1402515c0
void hknpCountIntersectingRefsCollector::addHit(
    const hknpCollisionResult &arHit) {
  if (IgnoreBody != 0x7fffffff && arHit.m_hitBodyInfo.m_bodyId == IgnoreBody)
    return;
  int count = getNumHits();
  hknpUniqueBodyIdHitCollector::addHit(arHit);
  TESObjectREFR *prefr = 0;
  if (getNumHits() <= count)
    return;
  if (SkipHit(rWorld.GetWorld(), arHit, AsActor(pWorkshopItem) != 0, &prefr))
    return;

  if (prefr) {
    // Q14: Keep the same set reference for the lookup and insertion.
    InspectedSet &inspected = InspectedRefrSet;
    if (inspected.QContainsKeyImpl(prefr))
      return;
    if (pSkippedRefsA->GetIndex(prefr) != ~0u)
      return;
    inspected.SetAtImpl(prefr, prefr);
    if (prefr == pWorkshopItem ||
        (AsActor(prefr) && !AsActor(pWorkshopItem)) ||
        WouldSnap(*prefr, *pWorkshopItem, pExcludedReference, spSnappedToPoint)) {
      pSkippedRefsA->AddUnique(prefr);
      return;
    }
  } else if (arHit.m_hitBodyInfo.filter.group != 7)
    return;
  ++uiCount;
}
} // namespace Workshop
}   // namespace f4m_1402515c0

// @f4 0x1402518d0
namespace f4m_1402518d0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedShapeCastQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedShapeCastQueryCollector;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset();
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hkVector4f m_castDirectionWS;
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpFlippedShapeCastQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
    hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
    hknpCollisionResult hit = flippedHit;
    hit.m_position.setAddMul(flippedHit.m_position, m_castDirectionWS, fraction);
    hit.m_normal.setNeg<3>(flippedHit.m_normal);
    hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
    hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
    m_childCollector->addHit(hit);
    m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace f4m_1402518d0

// @f4 0x140251c50
namespace f4m_140251c50 {
// src: reasoned partial declarations of the body lookup and collision result layouts.
struct hknpBodyId
{
    int32_t m_value;
};

struct hknpCollisionQueryType
{
    enum Enum : int;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint16_t m_materialId;
        uint32_t m_shapeKey;
        uint32_t m_collisionFilterInfo;
        uint64_t m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpShape;

class hknpBody
{
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    std::aligned_storage<0x40, 8>::type m_motionAndBroadPhaseData;
};

// src: PC_PDB_2019 member names for the world read-access check.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned scoped read access for the body lookup.
class ScopedBodyRead
{
public:
    explicit ScopedBodyRead(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~ScopedBodyRead()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpBSWorld
{
public:
    std::aligned_storage<0x20, 8>::type m_worldHeader;
    const hknpBody* m_bodies;
    std::aligned_storage<0x668, 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

};

class TESObjectREFR
{
public:
    bool IsSpline() const;

    std::aligned_storage<0xe0, 8>::type referenceState;
    TESForm* dataObject;
};

class BGSDefaultObject;

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId bodyId);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
}

// src: PC_PDB_2019 arena and equality functor names from the body ID search signature.
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaStorage;
};

template <class T, class U>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}
};

template <class T, class Equal, class Allocator, class U, unsigned int PageSize>
unsigned int Find(const BSTObjectArena<T, Allocator, PageSize>& arena, const U& value, const Equal& equal);

// src: reasoned collector base layout from the size of the stored hit and derived member offsets.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkSimdFloat32 m_earlyOutThreshold;
    unsigned int m_hints;
    bool m_earlyOut;
};

class hknpAnyHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult m_hit;
};

namespace Workshop
{
    // src: PC_PDB_2019 collector member layout and filter declarations.
    class hknpWorkshopIntersectCollector : public hknpAnyHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& hit);

    private:
        BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;
        const hknpBSWorld* pPhysicsWorld;
        bool bSinkable;
        bool IgnoreSplineIntersections;
    };

    bool IsMovingStackedItem(TESObjectREFR& reference);
    bool IsMatchingMaterial(unsigned int material, const BGSDefaultObject& defaultObject);
}

extern TESObjectREFR* DAT_1459d6fd0;
extern const __m128 DAT_142c48f30;
extern const float DAT_142c66a40;
extern const BGSDefaultObject DAT_1458e0118;
extern const BGSDefaultObject DAT_1458e0150;

void FUN_14165d110(hknpAnyHitCollector* collector, const hknpCollisionResult& hit);

// src: reasoned name for the collision layers excluded from workshop intersections.
static inline bool IsIgnoredCollisionLayer(unsigned int filterInfo)
{
    const unsigned int layer = filterInfo & 0x7f;
    // Q14: Group the adjacent pair and the pair separated by one bit.
    return layer == 8 || (layer - 32) <= 1 || ((layer - 22) & ~8u) == 0;
}

// src: PC_PDB_2019 0x140251c50
void Workshop::hknpWorkshopIntersectCollector::addHit(const hknpCollisionResult& hit)
{
    if (Find(IgnoreBodyA, hit.m_hitBodyInfo.m_bodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>()) < UINT32_MAX)
        return;

    const unsigned int queryFilter = hit.m_queryBodyInfo.m_collisionFilterInfo;
    const unsigned int hitFilter = hit.m_hitBodyInfo.m_collisionFilterInfo;
    TESObjectREFR* reference = nullptr;
    bool ignoreHit = true;

    if (!IsIgnoredCollisionLayer(queryFilter) && !IsIgnoredCollisionLayer(hitFilter))
    {
        reference = TESHavokUtilities::FindBodyIdRef(*pPhysicsWorld, hit.m_hitBodyInfo.m_bodyId);
        if (reference)
        {
            unsigned int formType = reference->dataObject->cFormType;
            if (formType != 0x27 && formType != 0x29)
                ignoreHit = IsMovingStackedItem(*reference) || reference == DAT_1459d6fd0;
        }
        else
            ignoreHit = false;
    }

    if (IgnoreSplineIntersections && reference && reference->IsSpline())
        return;
    if (ignoreHit)
        return;

    // Q14: Copy the fraction bits before loading them into the scalar SIMD lane.
    if (!bSinkable)
    {
        float fraction;
        memcpy(&fraction, &hit.m_fraction.ref(), sizeof(fraction));
        const __m128 absoluteFraction = _mm_and_ps(_mm_load_ss(&fraction), DAT_142c48f30);
        if (_mm_cvtss_f32(absoluteFraction) >= DAT_142c66a40)
        {
            FUN_14165d110(this, hit);
            return;
        }
    }

    if (!reference)
    {
        // Q14: Read the hit data before resolving the world and entering the read check.
        const hknpBodyId bodyId = hit.m_hitBodyInfo.m_bodyId;
        const unsigned int shapeKey = hit.m_hitBodyInfo.m_shapeKey;
        const hknpBSWorld* world = pPhysicsWorld;
        const hknpBody* body;
        {
            const ScopedBodyRead readAccess(world->m_threadSafetyCheck);
            body = &world->m_bodies[bodyId.m_value];
        }

        const unsigned int material = bhkUtilFunctions::GetMaterialForShape(body->m_shape, shapeKey);
        if (IsMatchingMaterial(material, DAT_1458e0118) || IsMatchingMaterial(material, DAT_1458e0150))
            return;
    }

    FUN_14165d110(this, hit);
}
}   // namespace f4m_140251c50

// @f4 0x140251e00
#pragma push_macro("MemoryManager_140251e00")
namespace f4m_140251e00 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e00 MemoryManager
class MemoryManager_140251e00
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_140251e00(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140251e00 DAT_1438cc980;

struct Elem32_140251e00 { char b[32]; };

void* MemoryManager_140251e00::Alloc_140251e00(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_140251e00::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 32, 0, false);
}

Elem32_140251e00* FUN_140251e00(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e00::Alloc_140251e00(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32_140251e00*)p;
}
}   // namespace f4m_140251e00
#pragma pop_macro("MemoryManager_140251e00")

// @f4 0x140251e70
#pragma push_macro("MemoryManager_140251e70")
namespace f4m_140251e70 {
// addr: 0x140251e70
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e70)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_140251e70 MemoryManager
class MemoryManager_140251e70
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_140251e70(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_140251e70 DAT_1438cc980;

struct FuncImpl32_140251e70 { char b[32]; };

void* MemoryManager_140251e70::Alloc_140251e70(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_140251e70::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 32, 0, false);
}

FuncImpl32_140251e70* FUN_140251e70(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0x7ffffffffffffffULL || (p = MemoryManager_140251e70::Alloc_140251e70(count)) == 0)
            std::_Xbad_alloc();
    }
    return (FuncImpl32_140251e70*)p;
}
}   // namespace f4m_140251e70
#pragma pop_macro("MemoryManager_140251e70")

// @f4 0x140251ee0
namespace f4m_140251ee0 {
// FUN_140251ee0: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140251ee0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140251ee0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140251ee0 {
    Item_140251ee0* FUN_140251ee0(size_t a_count);
};

Item_140251ee0* Allocator_140251ee0::FUN_140251ee0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140251ee0) < a_count ||
               (block = HeapAllocate_140251ee0(a_count * sizeof(Item_140251ee0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140251ee0*>(block);
}
}   // namespace f4m_140251ee0

// @f4 0x140251f50
#pragma push_macro("MemoryManager_1402522d0")
namespace f4m_140251f50 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define MemoryManager_1402522d0 MemoryManager
class MemoryManager_1402522d0
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc_1402522d0(unsigned __int64 count);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager_1402522d0 DAT_1438cc980;

struct Elem24_1402522d0 { char b[24]; };

extern unsigned int DAT_1438cce00;
void* MemoryManager_1402522d0::Alloc_1402522d0(unsigned __int64 count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_1402522d0::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(count * 24, 0, false);
}

Elem24_1402522d0* FUN_140251f50(void* self, unsigned __int64 count)
{
    void* p = 0;
    if (count != 0)
    {
        if (count > 0xaaaaaaaaaaaaaaaULL || (p = MemoryManager_1402522d0::Alloc_1402522d0(count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24_1402522d0*)p;
}
}   // namespace f4m_140251f50
#pragma pop_macro("MemoryManager_1402522d0")

// @f4 0x140251fc0
namespace f4m_140251fc0 {
// FUN_140251fc0: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void FUN_141b0f450(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140251fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140251fc0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140251fc0 {
    Item_140251fc0* FUN_140251fc0(size_t a_count);
};

Item_140251fc0* Allocator_140251fc0::FUN_140251fc0(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140251fc0) < a_count ||
               (block = HeapAllocate_140251fc0(a_count * sizeof(Item_140251fc0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140251fc0*>(block);
}
}   // namespace f4m_140251fc0
