// Functions of shared/water/BGSAutoWater in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <cfloat>
#include "shared/FACTION_RANK.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/RefBase.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"

// @f4 0x1407d1020  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSAutoWater_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407d1040  bsmain/BSModelDB.h:365
extern char BSTSmartPointerPrivate_IfHelperDummy;
typedef char* BoolType;

struct Handle_BGSAutoWater_lambda_3763db3e_operator_call
{
    void* ptr;
    operator BoolType() const { return ptr == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy; }
};

struct Finder_BGSAutoWater_lambda_3763db3e_operator_call
{
    Handle_BGSAutoWater_lambda_3763db3e_operator_call* target;
    Handle_BGSAutoWater_lambda_3763db3e_operator_call** found;
};

bool BGSAutoWater_lambda_3763db3e_operator_call(Finder_BGSAutoWater_lambda_3763db3e_operator_call* f, Handle_BGSAutoWater_lambda_3763db3e_operator_call* h)
{
    if ((BoolType)*h == (BoolType)*f->target)
        *f->found = h;
    return *f->found == 0;
}

// @f4 0x1407d1250  shared/water/BGSAutoWater.cpp:215
namespace ns_BGSAutoWater_dtor {
struct BGSAutoWater;
struct NiAVObject;
struct NiRefObject;

struct BGSAutoWater
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x17];
    NiAVObject* spDefaultCellWaterObject; // +0x20
    NiRefObject* spDefaultCellWaterRipplesObject; // +0x28
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern void* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor(void*);

void BGSAutoWater_dtor(BGSAutoWater* apArg1)
{
    if (apArg1->spDefaultCellWaterObject != 0)
    {
        NiAVObject* value = apArg1->spDefaultCellWaterObject;
        apArg1->spDefaultCellWaterObject = 0;
        long count0 = _InterlockedDecrement((long*)&value->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apArg1->spDefaultCellWaterRipplesObject != 0)
    {
        NiRefObject* value2 = apArg1->spDefaultCellWaterRipplesObject;
        apArg1->spDefaultCellWaterRipplesObject = 0;
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->spDefaultCellWaterRipplesObject != 0)
    {
        NiRefObject* value3 = apArg1->spDefaultCellWaterRipplesObject;
        if (_InterlockedDecrement((long*)&apArg1->spDefaultCellWaterRipplesObject->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->spDefaultCellWaterObject != 0)
    {
        NiAVObject* value4 = apArg1->spDefaultCellWaterObject;
        if (_InterlockedDecrement((long*)&apArg1->spDefaultCellWaterObject->m_uiRefCount) == 0)
        {
            value4->DeleteThis();
        }
    }
    BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_BGSAutoWater = 0;
}
}   // namespace ns_BGSAutoWater_dtor

// @f4 0x1407d1400  shared/water/BGSAutoWater.cpp:418
struct MeshPoint {
    float x, y, z;
    void set(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};
struct MeshUV {
    float u, v;
    MeshUV() {}
    MeshUV(float u, float v) : u(u), v(v) {}
};
struct MeshColor {
    float r, g, b, a;
    MeshColor() : r(0), g(0), b(0), a(0) {}
    MeshColor(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};
struct WaterMesh;
extern WaterMesh *BSGraphics_Utility_CreateTriShape(unsigned triangleCount, const unsigned short *indices, unsigned vertexCount,
                                const MeshPoint *positions, const MeshUV *uvs, const MeshUV *secondaryUVs,
                                const MeshPoint *normals, const MeshPoint *tangents,
                                const MeshPoint *bitangents, const MeshColor *colors, const void *weights,
                                const void *boneIndices, const void *extraData, const void *customData,
                                const void *skinData, bool dynamic);
extern MeshPoint waterNormal;
extern unsigned S22_BGSAutoWater;
extern __declspec(thread) unsigned etMemContextS;
struct MeshMemoryScope {
    unsigned previous;
    explicit MeshMemoryScope(unsigned mode) : previous(etMemContextS) { etMemContextS = mode; }
    void restore() const { etMemContextS = previous; }
};
// src: reasoned from the water mesh fallback in the caller
WaterMesh *CreateWaterQuad(float width, float height, unsigned repeats, bool useNormals, bool useColors) {
    MeshMemoryScope scope(0x22);
    MeshPoint positions[4];
    positions[0].set(width * 0.5f, height * 0.5f, 0);
    positions[1].set(width * -0.5f, height * 0.5f, 0);
    positions[2].set(width * -0.5f, height * -0.5f, 0);
    positions[3].set(width * 0.5f, height * -0.5f, 0);
    unsigned short indices[6] = {0, 1, 2, 0, 2, 3};
    if (!(S22_BGSAutoWater & 1)) {
        S22_BGSAutoWater |= 1;
        waterNormal.set(0, 0, 1);
    }
    MeshPoint normals[4];
    if (useNormals) {
        for (unsigned i = 0; i < 4; ++i)
            normals[i] = waterNormal;
    }
    MeshColor colors[4];
    if (useColors) {
        for (unsigned i = 0; i < 4; ++i)
            colors[i] = MeshColor(1, 1, 1, 1);
    }
    float scale = static_cast<float>(repeats);
    MeshUV uvs[4];
    uvs[0] = MeshUV(scale, 0);
    uvs[1] = MeshUV(0, 0);
    uvs[2] = MeshUV(0, scale);
    uvs[3] = MeshUV(scale, scale);
    WaterMesh *mesh = BSGraphics_Utility_CreateTriShape(2, indices, 4, positions, uvs, 0, useNormals ? normals : 0, 0, 0,
                                    useColors ? colors : 0, 0, 0, 0, 0, 0, false);
    scope.restore();
    return mesh;
}

// @f4 0x1407d16f0  shared/water/BGSAutoWater.cpp:464
struct Part;
#ifdef __clang__
typedef Part* CloneResult;
CloneResult NiObject_Clone(Part*)
    __asm__("?NiObject_Clone@ns_BGSAutoWater_CloneWaterRipples@@YAHPEAUPart@1@@Z");
#else
typedef int CloneResult;
int NiObject_Clone(Part* part);
#endif

// An object with an optional part at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x28];
    Part* part;

#ifdef __clang__
    CloneResult BGSAutoWater_CloneWaterRipples()
        __asm__("?BGSAutoWater_CloneWaterRipples@Owner@@QEAAHXZ");
#else
    CloneResult BGSAutoWater_CloneWaterRipples();
#endif
};

// Hands the part on when there is one.
CloneResult Owner::BGSAutoWater_CloneWaterRipples()
{
    if (part)
        return NiObject_Clone(part);
    return 0;
}

// @f4 0x1407d1de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAutoWater_lambda_4f536c80_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAutoWater_lambda_4f536c80_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAutoWater_lambda_4f536c80_operator_call

// @f4 0x1407d1e60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAutoWater_lambda_6cce5e85_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSAutoWater_lambda_6cce5e85_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSAutoWater_lambda_6cce5e85_operator_call

// @f4 0x1407d1ef0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAutoWater_lambda_be002b9e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAutoWater_lambda_be002b9e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAutoWater_lambda_be002b9e_operator_call

// @f4 0x1407d1f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAutoWater_lambda_be002b9e_helper_func_cdecl {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* owner, RefTarget* target);

bool BGSAutoWater_lambda_be002b9e_helper_func_cdecl(RefTarget** aHandle)
{
    char* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    RefTarget* target = *aHandle;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace ns_BGSAutoWater_lambda_be002b9e_helper_func_cdecl

// @f4 0x1407d1fc0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAutoWater_lambda_dc76ac0c_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1407d1fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAutoWater_lambda_dc76ac0c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSAutoWater_lambda_dc76ac0c_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAutoWater_lambda_dc76ac0c_helper_func_cdecl

// @f4 0x1407d2050  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSMultiBoundAABB {
struct BSMultiBoundAABB {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(BSMultiBoundAABB* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSMultiBoundAABB* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSMultiBoundAABB(RefArray* array, BSMultiBoundAABB* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSMultiBoundAABB

// @f4 0x1407d20f0  bscore/bstarrayalg.inl:454
// A 0x10-byte container element.  src: reasoned name
struct Element
{
    uint8_t m_auData[0x10];
};

// The cursor/source container.  src: reasoned name
struct Cursor
{
    Element* m_pAt0;      // 0x00
};

// The array container.  src: reasoned name
struct ElementArray
{
    Element* m_pAt0;      // 0x00
    uint8_t m_auUnk008[8];// 0x08
    uint32_t m_uiAt10;    // 0x10
};

// Moves the cursor to the erased element.  src: reasoned name
extern "C" void BSTArray_SubBound_BSTArrayHeapAllocator_RemoveAt(ElementArray* pArray, Cursor* pCursor, Element** ppElement);

// Removes one element and fixes the cursor.  src: reasoned name
Cursor* ReverseRemoveAt_SubBound_BSTArrayHeapAllocator(Cursor* pCursor, ElementArray* pArray, Element** ppElement)
{
    Element* pElement = *ppElement;
    BSTArray_SubBound_BSTArrayHeapAllocator_RemoveAt(pArray, pCursor, &pElement);

    Element* pLast;
    if (pArray->m_uiAt10 == 0)
        pLast = NULL;
    else
        pLast = pArray->m_pAt0 - 1;

    if (pCursor->m_pAt0 != pLast)
        pCursor->m_pAt0 = pCursor->m_pAt0 - 1;

    return pCursor;
}

// @f4 0x1407d2160  bscore/BSTArray.inl:72
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_ctor {
void BSTArray_SubBound_BSTArrayHeapAllocator_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_SubBound_BSTArrayHeapAllocator_ctor(void* apArg1, int aiReserveSize, int aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_SubBound_BSTArrayHeapAllocator_InitialSetup(apArg1, aiReserveSize, aiInitialSize);
    return apArg1;
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_ctor

// @f4 0x1407d21b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_ctor

// @f4 0x1407d2260  shared/water/BGSAutoWater.cpp:140
namespace ns_BoundBuilder_ctor {
uint64_t BSTArrayHeapAllocator_ctor();
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BoundBuilder_ctor(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    BSTArrayHeapAllocator_ctor();
    BSTArrayBase_ctor(self + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    localState1.value2 = self;
    BSTArrayBase_InitialReserve(self + 0x10, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(16) - 0x8), 16);
    return self;
}
}   // namespace ns_BoundBuilder_ctor

// @f4 0x1407d2320  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SubBound_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_SubBoundArray::BSTArray_SubBound_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_dtor

// @f4 0x1407d2360  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_dtor

// @f4 0x1407d2440
namespace ns_BoundBuilder_dtor {
struct BoundBuilder : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BoundBuilder* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BoundBuilder_dtor(BoundBuilder* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BoundBuilder_dtor

// @f4 0x1407d2500
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSMultiBoundAABB_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1407d2580  bscore/BSTArray.inl:602
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_Add {
struct SubBound {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Item16Array : BSTArrayHeapAllocator, BSTArrayBase {
};

uint32_t BSTArray_SubBound_BSTArrayHeapAllocator_Add(Item16Array* array, const SubBound* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(SubBound));
    SubBound* slot = &static_cast<SubBound*>(array->data)[index];
    if (slot)
        *slot = *amValue;
    return index;
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_Add

// @f4 0x1407d25f0  shared/water/BGSAutoWater.cpp:159
namespace ns_BoundBuilder_AddPoint {
// An area rectangle (16 bytes).
struct AreaRect {
    float minX;   // 00
    float minY;   // 04
    float maxX;   // 08
    float maxY;   // 0C

    AreaRect(float x0, float y0, float x1, float y1) : minX(x0), minY(y0), maxX(x1), maxY(y1) {}
};

// A list of area rectangles.
struct BoundBuilder {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
    void AddPoint(const float* point);
};

extern float fInclusiveSpanC;  // the margin around a point

void BoundBuilder_Coalesce(BoundBuilder* list, AreaRect** grown);  // merges the rectangles overlapping a grown one

// src: reasoned name (adds a point to a set of areas; the real name is not known yet).
// When a rectangle contains the point, grows it to keep the margin around the point and, if it grew and there are
// others, merges the ones it now overlaps. Otherwise adds a new rectangle of the margin around the point.
void BoundBuilder::AddPoint(const float* arWaterPoint)
{
    AreaRect* it = !base.size ? NULL : static_cast<AreaRect*>(allocator.data);
    for (; it != (!base.size ? NULL : static_cast<AreaRect*>(allocator.data) + base.size); ++it) {
        if (arWaterPoint[0] > it->maxX || !(arWaterPoint[0] >= it->minX) || arWaterPoint[1] > it->maxY || !(arWaterPoint[1] >= it->minY)) {
            continue;
        }
        const float margin = fInclusiveSpanC;
        const float x = arWaterPoint[0];
        const float y = arWaterPoint[1];
        const float maxX = x + margin;
        const float minX = x - margin;
        const float maxY = y + margin;
        const float minY = y - margin;
        AreaRect* found = it;
        bool grown = false;
        if (maxX > found->maxX) {
            found->maxX = maxX;
            grown = true;
        } else if (!(minX >= found->minX)) {
            found->minX = minX;
            grown = true;
        }
        if (maxY > found->maxY) {
            found->maxY = maxY;
            grown = true;
        } else if (!(minY >= found->minY)) {
            found->minY = minY;
            grown = true;
        }
        if (grown && base.size > 1) {
            BoundBuilder_Coalesce(this, &it);
        }
        return;
    }
    const AreaRect around(arWaterPoint[0] - fInclusiveSpanC, arWaterPoint[1] - fInclusiveSpanC, arWaterPoint[0] + fInclusiveSpanC,
                          arWaterPoint[1] + fInclusiveSpanC);
    const uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator),
                                                       allocator.capacity, sizeof(AreaRect));
    new (&static_cast<AreaRect*>(allocator.data)[index]) AreaRect(around);
}
}   // namespace ns_BoundBuilder_AddPoint

// @f4 0x1407d27e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_SubBound_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_SubBound_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407d2820  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMultiBoundAABB {
struct NiPointerBSMultiBoundAABB;  // NiPointer<BSMultiBoundAABB>

// BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundAABBArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSMultiBoundAABBArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSMultiBoundAABB>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMultiBoundAABB

// @f4 0x1407d2860  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_SubBoundArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_Clear

// @f4 0x1407d2890  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_Clear

// @f4 0x1407d2910  shared/water/BGSAutoWater.cpp:144
namespace ns_BoundBuilder_Coalesce {


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Entries() { return static_cast<T*>(this->data); }
    T* ReverseEnd() { return !size ? 0 : Entries() - 1; }
    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace {
inline float Min(float a, float b) { return !(a >= b) ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }

struct SubBound {
    float minX, minY, maxX, maxY; // inferred from the overlap test
    bool Overlaps(const SubBound& other) const
    {
        return maxX >= other.minX && !(minX > other.maxX)
                && maxY >= other.minY && !(minY > other.maxY);
    }

    void Expand(const SubBound& other)
    {
        minX = Min(minX, other.minX);
        minY = Min(minY, other.minY);
        maxX = Max(maxX, other.maxX);
        maxY = Max(maxY, other.maxY);
    }
};

class BoundBuilder {
public:
    void Coalesce(BSTArrayIterator<SubBound>& arItChanged);
    BSTArray<SubBound> bounds;
};

// src: PC_PDB_2019 0x1407d2910
void BoundBuilder::Coalesce(BSTArrayIterator<SubBound>& arItChanged)
{
    SubBound* it = !bounds.size ? 0 : bounds.Entries() + (bounds.size - 1);
    while (it != bounds.ReverseEnd()) {
        if (it != &*arItChanged && it->Overlaps(*arItChanged)) {
            (*arItChanged).Expand(*it);
            uint32_t index = static_cast<uint32_t>(it - bounds.Entries());
            bounds.Remove(index);
            it = !bounds.size ? 0 : bounds.Entries() + index;
            if (it == bounds.ReverseEnd())
                continue;
        }
        --it;
    }
}
}
}   // namespace ns_BoundBuilder_Coalesce

// @f4 0x1407d2c30  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSMultiBoundAABB_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x1407d2c90  shared/water/BGSAutoWater.cpp:181
namespace ns_BoundBuilder_GetMultiBounds {
struct SubBound
{
    float centerX;
    float centerY;
    float centerZ;
    float radius;
};

struct BSMultiBoundAABB
{
    const void* vtable;
    long m_uiRefCount;
};

template <class Entry>
struct Array
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    Entry* GetIterator(uint32_t index) const
    {
        Entry* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct AllocatorDispatch;
extern const AllocatorDispatch BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern const AllocatorDispatch BSTArrayBase_IAllocatorFunctor_vftable;

struct ShapeAllocation
{
    const AllocatorDispatch* dispatch;
    Array<BSMultiBoundAABB*>* array;
};

BSMultiBoundAABB* SubBound_CreateMultiBound(const SubBound* parameters, float scale);
uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ShapeAllocation* allocator, uint32_t capacity, uint32_t entrySize);

void BoundBuilder_GetMultiBounds(const Array<SubBound>* source, Array<BSMultiBoundAABB*>* arMultiBoundsA, float afWaterHeight)
{
    const SubBound* current = source->GetIterator(0);
    const SubBound* end = source->GetIterator(source->count);
    for (; current != end; ++current)
    {
        BSMultiBoundAABB* shape = SubBound_CreateMultiBound(current, afWaterHeight);
        const uint32_t capacity = arMultiBoundsA->capacity;
        ShapeAllocation allocator = {&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arMultiBoundsA};
        const uint32_t index = BSTArrayBase_AddUninitialized(&arMultiBoundsA->count, &allocator, capacity, sizeof(BSMultiBoundAABB*));
        allocator.dispatch = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != uint32_t(-1))
        {
            BSMultiBoundAABB** slot = arMultiBoundsA->entries + index;
            if (slot)
            {
                *slot = shape;
                if (shape)
                {
                    _InterlockedIncrement(&shape->m_uiRefCount);
                }
            }
        }
    }
}
}   // namespace ns_BoundBuilder_GetMultiBounds

// @f4 0x1407d2d70  bscore/BSTArray.inl:1486
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_SubBound_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_SubBound_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407d2db0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_InitialSetup {
// src: PC_PDB_2019 0x1407d2db0

namespace {

class SubBound {
public:
    float fMinX;
    float fMinY;
    float fMaxX;
    float fMaxY;
};

}  // namespace

class SubBoundArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t count, uint32_t itemSize);

bool BSTArray_SubBound_BSTArrayHeapAllocator_InitialSetup(SubBoundArray* pArray, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    pArray->size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(pArray);
    uint32_t uiCapacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool bReserved = BSTArrayBase_InitialReserve(pArray, &allocator, uiCapacity, sizeof(SubBound));
    if (bReserved)
    {
        if (aiInitialSize)
        {
            SubBound* pSubBound = static_cast<SubBound*>(pArray->data);
            size_t uiCount = aiInitialSize;
            do
            {
                if (pSubBound)
                {
                    pSubBound->fMinX = FLT_MAX;
                    pSubBound->fMinY = FLT_MAX;
                    pSubBound->fMaxX = FLT_MIN;
                    pSubBound->fMaxY = FLT_MAX;
                }
                ++pSubBound;
            } while (--uiCount);
            pArray->size = aiInitialSize;
        }
    }
    return bReserved;
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_InitialSetup

// @f4 0x1407d2ed0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_SubBound;  // `anonymous_namespace'::SubBound

// BSTArray<`anonymous_namespace'::SubBound, BSTArrayHeapAllocator>
struct Anonymous_namespace_SubBoundArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_SubBoundArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(`anonymous_namespace'::SubBound) */);
}
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407d2f70  bscore/BSTArray.inl:1040
void BSTArray_SubBound_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x1407d2fd0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_RemoveAt {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d2fd0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<FACTION_RANK> BSTArray<FACTION_RANK, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<FACTION_RANK>);
}   // namespace ns_BSTArray_SubBound_BSTArrayHeapAllocator_RemoveAt

// @f4 0x142a67e40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater

// @f4 0x142a67e50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater

// @f4 0x142a67e60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater

// @f4 0x142a67e70  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater);
}

// @f4 0x142a67e80  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAutoWater[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAutoWater()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAutoWater, 0);
}

// @f4 0x142a67e90  shared/water/BGSAutoWater.cpp:40
namespace ns_init_fInclusiveSpanC {
extern float fVertSpanC;
extern float fInclusiveSpanC;

// Derives one global setting from another at startup.
void init_fInclusiveSpanC()
{
    fInclusiveSpanC = fVertSpanC * 1.5f;
}
}   // namespace ns_init_fInclusiveSpanC

// @f4 0x142a67eb0  shared/water/BGSAutoWater.cpp:37
namespace ns_init_fVertSpanC {
extern float CELL_WIDTH_FLOAT;
extern float real_3d000000;
extern float fVertSpanC;

void init_fVertSpanC()
{
	fVertSpanC = real_3d000000 * CELL_WIDTH_FLOAT;
}
}   // namespace ns_init_fVertSpanC

// @f4 0x142bbf2a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAutoWater()
{
}

// @f4 0x142bbf2b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAutoWater

// @f4 0x142bbf2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAutoWater

// @f4 0x142bbf2d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAutoWater
