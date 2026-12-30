#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>
#include "NiExtraData.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BSXFlags.h"
#include "types/BaseExtraList.h"
#include "types/BSTObjectArenaScrapAlloc.h"

extern SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap;
extern __declspec(thread) void* BSMeshCombinerUtility_pBuilder;
extern char BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;
extern float fHk2BSScaleSC_TESObjectCELL;
extern const char* pHavokOCSuffix;
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
// Q14: aligned extern float[4] masks match the game's aligned movaps loads (kit HK_MASKTOCMP_F emits movups).
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_TESObjectCELL[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_TESObjectCELL[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_TESObjectCELL[4];

class bhkWorld;
class TESWorldSpace;
class TESObjectCELL;
class NiNode;
class NiAVObject;
class NiObjectNET;
class NiCollisionObject;
class ExtraCombinedRefs;
class bhkPhysicsSystem;
class bhkNPCollisionObject;
struct bhkIAddToWorld;
class hknpShape;
class hknpCompressedMeshShape;

extern bhkWorld** BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

extern void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern void* BSTObjectArenaScrapAlloc_Allocate(const void* self, unsigned int auiSize);
extern void BSTObjectArenaScrapAlloc_Deallocate(const void* self, void* apBlock);
extern void BSTObjectArenaScrapAllocBase_dtor(void* self);



template <unsigned int Align>
struct BSTObjectArenaScrapAlignAlloc : BSTObjectArenaScrapAllocBase {
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    struct Page {
        T entries[N];
        Page* next;
    };
    struct Iterator {
        T* entry;
        Page* block;
        Iterator(T* p, Page* b) : entry(p), block(b) {}
        Iterator(const Iterator& other) : entry(other.entry), block(other.block) {}
        bool operator!=(const Iterator& rhs) const { return entry != rhs.entry; }
        T& operator*() const { return *entry; }
        void operator++() {
            ++entry;
            if (entry >= block->entries + N) {
                block = block->next;
                if (block)
                    entry = block->entries;
            }
        }
    };
    // Q14: hold pScrapHeap directly instead of inheriting BSTObjectArenaScrapAllocBase so the inlined ctor/out-of-line dtor do not emit an extra base destructor call.
    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;

    __forceinline BSTObjectArena() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        pHead = 0;
        ppTail = &pHead;
        pCurr = 0;
        pAvail = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        Size = 0;
    }
    ~BSTObjectArena();

    Iterator end() const {
        T* limit = pCurrAddPos;
        if (pCurr && limit >= pCurr->entries + N && pCurr->next)
            limit = pCurr->next->entries;
        return Iterator(limit, 0);
    }
    Iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
};

class ScrapHeap {
public:
    void* Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef A Allocator;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage> Entry;
    unsigned int uiReserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    typename Traits::Allocator allocator;
    Entry* pTable;

    // Q14: __forceinline matches the game's inlined scatter-table constructor and reloads uiSize for Allocate/init loop.
    explicit __forceinline BSTScatterTableBase(unsigned int auiMinSize) {
        unsigned int size = 1;
        int maxShifts = 31;
        if (size < auiMinSize) {
            do {
                if (!maxShifts--)
                    break;
                size *= 2;
            } while (size < auiMinSize);
        }
        uiSize = size;
        uiFree = size;
        uiLastFree = size;
        pTerminator = &BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;
        allocator.pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        Entry* entries = static_cast<Entry*>(allocator.pScrapHeap->Allocate(uiSize * sizeof(Entry), 16));
        pTable = entries;
        if (entries) {
            unsigned int count = uiSize;
            while (count--) {
                entries->next = 0;
                ++entries;
            }
        }
    }
    ~BSTScatterTableBase();
};

typedef BSTScatterTableBase<BSTScatterTableTraits<
    NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiNode*>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<
        NiNode*, TESObjectREFR*, BSTScatterTableDefaultKVStorage> >,
    8> >
    PortalGraphRefTable;
template <>
inline PortalGraphRefTable::~BSTScatterTableBase();

struct PortalGraphRefMap {
    void* policy;
    PortalGraphRefTable table;
    explicit __forceinline PortalGraphRefMap(unsigned int auiMinSize) : table(auiMinSize) {}
};

struct CollectedObjectData {
    unsigned char raw[0x40];
};

struct CollectedBTreeNode {
    unsigned char entries[0xa0];
    CollectedBTreeNode* children[11];
    unsigned int size;
};

struct NoOpFunctor {};

extern void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, CollectedBTreeNode** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);

class CollectedGeomMap {
public:
    // Q14: direct pScrapHeap field + explicit BSTObjectArenaScrapAllocBase_ctor/890 calls avoid a duplicate base destructor.
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    CollectedBTreeNode* pRoot;
    CollectedBTreeNode* pAvailNodes;

    __forceinline CollectedGeomMap() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 10;
        pRoot = 0;
        pAvailNodes = 0;
        CollectedBTreeNode* root = static_cast<CollectedBTreeNode*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x100));
        root->size = 0;
        root->children[0] = 0;
        pRoot = root;
    }
    __forceinline ~CollectedGeomMap() {
        CollectedBTreeNode* root = pRoot;
        if (root) {
            NoOpFunctor noop;
            unsigned int count = root->size;
            if (count) {
                CollectedBTreeNode** child = root->children;
                do {
                    BSTBTreePolicy_ClearNode_CollectedObjectData(this, child, noop, true);
                    ++child;
                } while (--count);
                BSTBTreePolicy_ClearNode_CollectedObjectData(this, child, noop, true);
            }
            BSTObjectArenaScrapAlloc_Deallocate(this, root);
            uiAllocatedSize -= 10;
        }
        pRoot = 0;
        CollectedBTreeNode* avail = pAvailNodes;
        while (avail) {
            CollectedBTreeNode* cur = avail;
            avail = avail->children[0];
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        }
        uiActiveEntry = 0;
        BSTObjectArenaScrapAllocBase_dtor(this);
    }
};

struct AddedSetNode {
    unsigned char keys[0x20];
    AddedSetNode* children[9];
    unsigned int size;
};

extern void BSTBTreePolicy_dtor_uint_BSTScrapSet(void* self);

class AddedScrapSet {
public:
    // Q14: direct pScrapHeap field + out-of-line BSTBTreePolicy_dtor_uint_BSTScrapSet destructor matches the game's call without an extra base destructor.
    void* pScrapHeap;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    AddedSetNode* pRoot;
    AddedSetNode* pAvailNodes;

    __forceinline AddedScrapSet() {
        BSTObjectArenaScrapAllocBase_ctor(this);
        uiActiveEntry = 0;
        uiAllocatedSize = 8;
        pRoot = 0;
        pAvailNodes = 0;
        AddedSetNode* root = static_cast<AddedSetNode*>(BSTObjectArenaScrapAlloc_Allocate(this, 0x80));
        root->size = 0;
        root->children[0] = 0;
        pRoot = root;
    }
    __forceinline ~AddedScrapSet() {
        BSTBTreePolicy_dtor_uint_BSTScrapSet(this);
    }
};

struct hknpMotionId {
    unsigned int m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
enum hknpBodyFlags { HKNP_BODY_FLAG_NONE = 0 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpShape : public hkReferencedObject {};
class hknpCompressedMeshShape : public hknpShape {};

struct hknpBodyCinfo {
    hknpBodyCinfo();
    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkFlags<hknpBodySpuFlags, hkUint8> m_spuFlags;
    hkRefPtr<hkReferencedObject> m_localFrame;
};

class hknpMaterial {
public:
    hknpMaterial();
    hknpMaterial& operator=(const hknpMaterial& other);
    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkHalf m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    unsigned char materialRest[0x36];
};

// Q14: explicit pushBackRef matches the inlined hkArray<hkRefPtr>::pushBack refcount sequence without hkRefPtr's extra null check.
struct RefObjectArray : hkArray<const hkReferencedObject*> {
    __forceinline void pushBackRef(const hkReferencedObject* obj) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, this, sizeof(const hkReferencedObject*));
        }
        const hkReferencedObject** slot = m_data + m_size;
        if (slot) {
            obj->addReference();
            *slot = obj;
        }
        ++m_size;
    }
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();
    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    RefObjectArray m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    unsigned char data[0x28];
};

class NiCollisionObject : public NiRefObject {
public:
    unsigned char collisionData[0x18];
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    unsigned char npData[0x8];
};

class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiRefObject {
public:
    BSFixedString name;
    NiTimeController* pExtra;
    NiExtraDataContainer* pControllers;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* pParent;
    unsigned char rotMat[0x30];
    NiPoint3 m_translate;
    float m_scale;
    unsigned char rest[0x120 - 0x70];
};

class NiNode : public NiAVObject {
public:
    unsigned char nodeData[0x20];
};

class NiCamera;
struct NiUpdateData {
    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class ExtraCombinedRefs : public BSExtraData {
public:
    unsigned char extraData[0x90 - sizeof(BSExtraData)];
};

extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* self, unsigned char acType);
extern BSExtraData* BaseExtraList_AddExtra(BaseExtraList* self, BSExtraData* apExtra);

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    explicit __forceinline BSAutoReadLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForRead(); }
    __forceinline ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    explicit __forceinline BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock) { pLock->LockForWrite(); }
    __forceinline ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

class ExtraDataList {
public:
    void* vtable;
    unsigned char baseExtraList[0x18];
    BSReadWriteLock rwLock;

    __forceinline BSExtraData* GetByType(unsigned char acType) {
        BSAutoReadLock lock(rwLock);
        return BaseExtraList_GetExtraData(reinterpret_cast<const BaseExtraList*>(baseExtraList), acType);
    }
    __forceinline BSExtraData* Add(BSExtraData* apExtra) {
        BSAutoWriteLock lock(rwLock);
        return BaseExtraList_AddExtra(reinterpret_cast<BaseExtraList*>(baseExtraList), apExtra);
    }
};

struct EXTERIOR_DATA {
    int iCellX;
    int iCellY;
};

struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* self, const HeapArrayFunctor& functor, unsigned int allocSize, unsigned int elemSize);

// Q14: compose allocator and base as members instead of multiple inheritance to avoid a null check on base pointer adjustment in Add; 64-bit counter in Clear matches dec rdi.
struct CombinedNodeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Clear() {
        NiPointer<NiNode>* items = static_cast<NiPointer<NiNode>*>(allocator.data);
        if (items) {
            unsigned int count = base.size;
            if (count) {
                size_t n = count;
                do {
                    items->~NiPointer<NiNode>();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }
    __forceinline void Add(const NiPointer<NiNode>& node) {
        HeapArrayFunctor functor = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &allocator };
        unsigned int index = BSTArrayBase_AddUninitialized(&base, functor, allocator.capacity, sizeof(NiPointer<NiNode>));
        if (index != 0xffffffffu) {
            NiPointer<NiNode>* slot = static_cast<NiPointer<NiNode>*>(allocator.data) + index;
            if (slot)
                new (slot) NiPointer<NiNode>(node);
        }
    }
};

struct LOADED_CELL_DATA {
    unsigned char beforeCombined[0xc0];
    CombinedNodeArray PreCombinedA;
};

struct CellRefArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESObjectREFR* operator[](int i) const { return static_cast<TESObjectREFR**>(data)[i]; }
};

class TESObjectCELL : public TESForm {
public:
    unsigned char cellBeforeFlags[0x40 - sizeof(TESForm)];
    // Q14: low byte of PDB unsigned short sCellFlags gives movzx eax, byte ptr [rsi+0x40] in GetGridX/GetGridY.
    unsigned char ucCellFlags;
    unsigned char cellFlagsRest[7];
    ExtraDataList* pExtraList;
    EXTERIOR_DATA* pExteriorData;
    unsigned char cellBeforeRefs[0x70 - 0x58];
    CellRefArray ReferencesA;
    unsigned char cellBeforeLock[0xc0 - 0x88];
    BSSpinLock SpinLock;
    TESWorldSpace* pWorldSpace;
    LOADED_CELL_DATA* pLoadedData;

    __forceinline int GetGridX() const { return (!(ucCellFlags & 1) && pExteriorData) ? pExteriorData->iCellX : 0; }
    __forceinline int GetGridY() const { return (!(ucCellFlags & 1) && pExteriorData) ? pExteriorData->iCellY : 0; }
    void BuildCollectedObjectsForRefs();
};

typedef BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64> CollectedObjectArena;
typedef BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32> CombinedBodiesArena;

struct Lambda1 {
    TESObjectCELL* self;
    PortalGraphRefMap* portalgraphrefmap;
    Lambda1(TESObjectCELL* a, PortalGraphRefMap* b) : self(a), portalgraphrefmap(b) {}
};

struct CollectRefsFunc {
    TESObjectCELL* self;
    PortalGraphRefMap* portalgraphrefmap;
    ExtraCombinedRefs** pextra;
    CollectedGeomMap* collectedgeommap;
    CollectedObjectArena* collectedObjectArena;
};

struct ProcessArrayFunc {
    TESObjectCELL* self;
    void** pThreadLocal;
    hknpMaterial* defaultPhysicsStaticMaterial;
    CombinedBodiesArena* combinedStaticBodies;
    ExtraCombinedRefs** pextra;
};

struct ForEachLambda {
    CollectedGeomMap* collectedgeommap;
    void** pobjdata;
    AddedScrapSet* addedset;
    ProcessArrayFunc* processarrayfunc;
    ForEachLambda(CollectedGeomMap* a, void** b, AddedScrapSet* c, ProcessArrayFunc* d)
        : collectedgeommap(a), pobjdata(b), addedset(c), processarrayfunc(d) {}
};

struct IterateInteriorLambda {
    AddedScrapSet* addedset;
    ProcessArrayFunc* processarrayfunc;
    TESObjectCELL* self;
    IterateInteriorLambda(AddedScrapSet* a, ProcessArrayFunc* b, TESObjectCELL* c) : addedset(a), processarrayfunc(b), self(c) {}
};

struct IterateExteriorLambda {
    ProcessArrayFunc* processarrayfunc;
    TESObjectCELL* self;
    IterateExteriorLambda(ProcessArrayFunc* a, TESObjectCELL* b) : processarrayfunc(a), self(b) {}
};

extern void SettingHandlerMap_SettingUpdated(const Setting& arSetting);
extern int TESObjectCELL_lambda_e34f493e_operator_call(const Lambda1* self, TESObjectREFR* ref);
extern void TESObjectCELL_UnregisterCombinedObjectVisibility(TESObjectCELL* self);
extern void TESObjectCELL_ReAddCombinedObjectRefs(TESObjectCELL* self);
extern ExtraCombinedRefs* ExtraCombinedRefs_ctor(void* self, unsigned int a, unsigned int b);
extern void ExtraCombinedRefs_Clear(ExtraCombinedRefs* self);
extern int TESObjectCELL_lambda_40eac6fc_operator_call(const CollectRefsFunc* self, TESObjectREFR* ref);
extern TESObjectCELL* TESWorldSpace_GetSkyCell(TESWorldSpace* self);
extern void BSTScatterTableBase_ForEachImpl_lambda_dd194855(const PortalGraphRefTable* self, const ForEachLambda& fn);
extern int BSTBTreePolicy_IterateNode_lambda_cf5dae61(const CollectedBTreeNode* pNode, const IterateInteriorLambda& fn);
extern int BSTBTreePolicy_IterateNode_lambda_e4265967(const CollectedBTreeNode* pNode, const IterateExteriorLambda& fn);
extern hknpCompressedMeshShape* bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena(const CombinedBodiesArena& arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);
extern hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_CellHfCollision(void* mem);
extern bhkPhysicsSystem* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(void* mem, hknpPhysicsSystemData& data);
extern bhkNPCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned int idx, bhkPhysicsSystem& sys);
extern NiNode* NiNode_ctor(void* mem, unsigned int childCount);
extern void NiAVObject_SetCollisionObject(NiAVObject* self, NiCollisionObject* pkCollisionObject);
extern BSXFlags* BSXFlags_ctor_int(void* mem, int flags);
extern bool NiObjectNET_AddExtraData(NiObjectNET* self, NiExtraData* pkExtra);
extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, const char* apFormat, ...);
extern void NiObjectNET_SetName_2(NiObjectNET* self, BSFixedString&& amName);
extern void bhkNPCollisionObject_ResetSim(NiAVObject* apObject, bool abFlag);
extern bhkWorld* ExtraDataList_GetbhkWorld(const ExtraDataList* self);
extern bool bhkWorld_AddObjects(bhkWorld* self, NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce, const bhkIAddToWorld* apAddToWorld);
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData);
extern void TESObjectCELL_RegisterCombinedObjectVisibility(TESObjectCELL* self);

extern void BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor(CombinedBodiesArena* self);
extern void BSTScatterTableBase_dtor_NiNode_TESObjectREFR(PortalGraphRefTable* self);
extern void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor(CollectedObjectArena* self);

template <>
inline BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena() {
    BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor(this);
}

template <>
inline BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena() {
    BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor(this);
}

template <>
inline PortalGraphRefTable::~BSTScatterTableBase() {
    BSTScatterTableBase_dtor_NiNode_TESObjectREFR(this);
}

static __forceinline float GetMaskedComponent(const hkVector4f& v, const float* mask) {
    __m128 selected = _mm_and_ps(_mm_load_ps(mask), v.m_quad);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
    return _mm_cvtss_f32(selected);
}

// Q14: ternary floor form (as in 0x140497320) emits comiss xmm0, xmm7; jae and matches the gx/gy (r8d/ecx) register roles.
static __forceinline int FloorToGrid(float f) {
    float fi = static_cast<float>(static_cast<int>(f));
    return static_cast<int>(f - fi >= 0.0f ? fi : fi - 1.0f) >> 12;
}

// Our helper name: visits the cell's references under its lock until the functor stops.
static __forceinline void ForEachPortalRef(TESObjectCELL* apCell, const Lambda1& arFunctor) {
    BSAutoLock<BSSpinLock> lock(apCell->SpinLock);
    int i = static_cast<int>(apCell->ReferencesA.size) - 1;
    int res = 1;
    for (; i >= 0 && res == 1; --i) {
        res = TESObjectCELL_lambda_e34f493e_operator_call(&arFunctor, apCell->ReferencesA[i]);
    }
}

// Our helper name: walks the collected-geometry tree when it has a root.
static __forceinline void IterateNodes(const CollectedGeomMap& arMap, const IterateInteriorLambda& arFunctor) {
    if (arMap.pRoot)
        BSTBTreePolicy_IterateNode_lambda_cf5dae61(arMap.pRoot, arFunctor);
}
static __forceinline void IterateNodes(const CollectedGeomMap& arMap, const IterateExteriorLambda& arFunctor) {
    if (arMap.pRoot)
        BSTBTreePolicy_IterateNode_lambda_e4265967(arMap.pRoot, arFunctor);
}

// src: PC_PDB_2019 0x1403b6cb0
void TESObjectCELL::BuildCollectedObjectsForRefs() {
    CollectedObjectArena collectedObjectArena;
    CollectedGeomMap collectedgeommap;

    bool bInterior = (ucCellFlags & 1) != 0;
    bool warnIfCombineFailure = bRenamePropertiesOnMaterialSwap.uValue.b;
    bRenamePropertiesOnMaterialSwap.uValue.b = true;
    SettingHandlerMap_SettingUpdated(bRenamePropertiesOnMaterialSwap);

    PortalGraphRefMap portalgraphrefmap(64);
    if (bInterior) {
        ForEachPortalRef(this, Lambda1(this, &portalgraphrefmap));
    }

    TESObjectCELL_UnregisterCombinedObjectVisibility(this);
    pLoadedData->PreCombinedA.Clear();
    TESObjectCELL_ReAddCombinedObjectRefs(this);

    ExtraCombinedRefs* pextra = static_cast<ExtraCombinedRefs*>(pExtraList->GetByType(0xc5));
    if (!pextra) {
        void* mem = MemoryManager::Instance().Allocate(0x90, 0, false);
        pextra = mem ? ExtraCombinedRefs_ctor(mem, 0x80, 4) : 0;
        pExtraList->Add(pextra);
    } else {
        ExtraCombinedRefs_Clear(pextra);
    }

    CollectRefsFunc collectrefsfunc = { this, &portalgraphrefmap, &pextra, &collectedgeommap, &collectedObjectArena };
    {
        BSAutoLock<BSSpinLock> lock(SpinLock);
        int i = static_cast<int>(ReferencesA.size) - 1;
        int res = 1;
        for (; i >= 0 && res == 1; --i) {
            res = TESObjectCELL_lambda_40eac6fc_operator_call(&collectrefsfunc, ReferencesA[i]);
        }
    }

    if (!(ucCellFlags & 1)) {
        TESObjectCELL* pSkyCell = TESWorldSpace_GetSkyCell(pWorldSpace);
        BSAutoLock<BSSpinLock> lock(pSkyCell->SpinLock);
        for (int i = static_cast<int>(pSkyCell->ReferencesA.size) - 1; i >= 0; --i) {
            TESObjectREFR* ref = pSkyCell->ReferencesA[i];
            if (ref) {
                int gx = FloorToGrid(ref->data.Location.x);
                int gy = FloorToGrid(ref->data.Location.y);
                if (gx == GetGridX() && gy == GetGridY()) {
                    TESObjectCELL_lambda_40eac6fc_operator_call(&collectrefsfunc, ref);
                }
            }
        }
    }

    CombinedBodiesArena combinedStaticBodies;
    hknpMaterial defaultPhysicsStaticMaterial;
    defaultPhysicsStaticMaterial.m_staticFriction.setReal<true>(0.4f);

    void* pTlsVal = BSMeshCombinerUtility_pBuilder;
    ProcessArrayFunc processarrayfunc = { this, &pTlsVal, &defaultPhysicsStaticMaterial, &combinedStaticBodies, &pextra };

    if (bInterior) {
        AddedScrapSet addedset;
        void* pobjdata;
        BSTScatterTableBase_ForEachImpl_lambda_dd194855(&portalgraphrefmap.table,
                      ForEachLambda(&collectedgeommap, &pobjdata, &addedset, &processarrayfunc));

        IterateNodes(collectedgeommap, IterateInteriorLambda(&addedset, &processarrayfunc, this));
    } else {
        IterateNodes(collectedgeommap, IterateExteriorLambda(&processarrayfunc, this));
    }

    if (combinedStaticBodies.Size != 0) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* pShape = bhkUtilFunctions_GenerateCombinedShape_BSTObjectArena(combinedStaticBodies, combinedBodyPos);
        if (pShape) {
            void* sysDataMem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hknpPhysicsSystemData));
            hknpPhysicsSystemData* pSysData = sysDataMem ? hknpPhysicsSystemData_ctor_CellHfCollision(sysDataMem) : 0;

            hknpBodyCinfo& cinfo = pSysData->m_bodyCinfos.expandOne();
            cinfo.m_shape = pShape;
            cinfo.m_collisionFilterInfo = 1;
            pShape->addReference();
            pSysData->m_referencedObjects.pushBackRef(pShape);
            pShape->removeReference();
            pShape->removeReference();

            pSysData->m_materials.expandOne() = defaultPhysicsStaticMaterial;

            void* physSysMem = MemoryManager::Instance().Allocate(sizeof(bhkPhysicsSystem), 0, false);
            bhkPhysicsSystem* pPhysSys = physSysMem ? bhkPhysicsSystem_ctor_hknpPhysicsSystemData(physSysMem, *pSysData) : 0;
            pSysData->removeReference();

            void* colObjMem = MemoryManager::Instance().Allocate(sizeof(bhkNPCollisionObject), 0, false);
            NiPointer<NiCollisionObject> spColObj(colObjMem ? bhkNPCollisionObject_ctor(colObjMem, 0, *pPhysSys) : 0);

            void* nodeMem = MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true);
            NiPointer<NiNode> spNode(nodeMem ? NiNode_ctor(nodeMem, 0) : 0);
            NiAVObject_SetCollisionObject(spNode, spColObj);

            void* flagsMem = MemoryManager::Instance().Allocate(0x20, 0, false);
            NiObjectNET_AddExtraData(spNode, (flagsMem ? BSXFlags_ctor_int(flagsMem, 2) : 0));

            NiPoint3 pos;
            pos.x = GetMaskedComponent(combinedBodyPos, hkVector4fComparison_maskToComparison_4_TESObjectCELL) * fHk2BSScaleSC_TESObjectCELL;
            pos.y = GetMaskedComponent(combinedBodyPos, hkVector4fComparison_maskToComparison_8_TESObjectCELL) * fHk2BSScaleSC_TESObjectCELL;
            pos.z = GetMaskedComponent(combinedBodyPos, hkVector4fComparison_maskToComparison_16_TESObjectCELL) * fHk2BSScaleSC_TESObjectCELL;
            spNode->m_translate = pos;

            char pname[260];
            BSsprintf_char_uint64(pname, sizeof(pname), "%08X_%s", iFormID & 0xffffff, pHavokOCSuffix);
            NiObjectNET_SetName_2(spNode, BSFixedString(pname));
            bhkNPCollisionObject_ResetSim(spNode, true);

            pLoadedData->PreCombinedA.Add(spNode);

            bhkWorld* pWorld = (ucCellFlags & 1) ? ExtraDataList_GetbhkWorld(pExtraList) : *BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
            bhkWorld_AddObjects(pWorld, spNode, true, false, 7, false, 0);

            NiUpdateData ud;
            NiAVObject_Update(spNode, ud);
        }

        CombinedBodiesArena::Iterator it = combinedStaticBodies.begin();
        CombinedBodiesArena::Iterator end = combinedStaticBodies.end();
        for (; it != end; ++it) {
            (*it).m_shape->removeReference();
        }
    }

    TESObjectCELL_RegisterCombinedObjectVisibility(this);
    bRenamePropertiesOnMaterialSwap.uValue.b = warnIfCombineFailure;
    SettingHandlerMap_SettingUpdated(bRenamePropertiesOnMaterialSwap);
}
