// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include "shared/BSTArrayIterator.h"
#include "types/NiCollisionObject.h"
#include "types/bhkPhysicsSystem.h"
#include "enums/BSContainer.h"

// @f4 0x1402ff190  shared/tesforms/objects/BGSStaticCollection.cpp:700
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// ---------------------------------------------------------------------------------------------------------------
// Engine memory

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);

static inline void* AllocateFromManager(size_t size, unsigned alignment, bool aligned)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, alignment, aligned);
}

// ---------------------------------------------------------------------------------------------------------------
// Havok memory

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

static inline hkMemoryAllocator& ContainerAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct hkLifoAllocator : hkMemoryAllocator {
    void* allocateFromNewSlab(int numBytes);             // allocateFromNewSlab
    void slowBlockFree(void* p, int numBytes);     // slowBlockFree

    inline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextCur = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end) {
            m_cur = nextCur;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

    inline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryRouter {
    static inline hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok reference counting

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    inline void addReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
        }
    }

    inline void removeReference()
    {
        if (m_memSizeAndFlags) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_word;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_word, newValue, oldValue) != oldValue);
            if ((newValue & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        long m_word;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

// ---------------------------------------------------------------------------------------------------------------
// Havok containers

template <class T>
struct hkArrayBase {
    static const int CAPACITY_MASK = 0x3fffffff;
    static const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    T& expandOne()
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T();
        return m_data[m_size++];
    }

    template <class A>
    void pushBack(const A& a)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (m_data + m_size) T(a);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
struct hkArray : hkArrayBase<T> {
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkArray()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            ContainerAllocator().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().m_stack.fastBlockAlloc(capacity * sizeof(T)));
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        void* memory = m_localMemory;
        int numBytes = (m_initialCapacity * sizeof(T) + 127) & ~127;
        hkMemoryRouter::getInstance().m_stack.fastBlockFree(memory, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok math

extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_BGSStaticCollection[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_BGSStaticCollection[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_BGSStaticCollection[4];
extern const float fHk2BSScaleSC_BGSStaticCollection;

struct hkVector4f {
    hkVector4f() {}

    inline float getComponent(const float* mask) const
    {
        __m128 selected = _mm_and_ps(_mm_load_ps(mask), m_quad);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
        selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
        return _mm_cvtss_f32(selected);
    }

    __m128 m_quad;
};

// ---------------------------------------------------------------------------------------------------------------
// Havok physics data

class hknpShape : public hkReferencedObject {
};
class hknpCompressedMeshShape : public hknpShape {
};

struct hkStringPtr {
    void* m_stringAndFlag;
};
void hkStringPtr_dtor(hkStringPtr* self);          // ~hkStringPtr

void hknpBodyCinfo_ctor(void* self);                 // hknpBodyCinfo::hknpBodyCinfo

struct hknpBodyCinfo {
    hknpBodyCinfo() { hknpBodyCinfo_ctor(this); }
    ~hknpBodyCinfo()
    {
        hkReferencedObject* frame = m_localFrame;
        if (frame)
            frame->removeReference();
        m_localFrame = 0;
        hkStringPtr_dtor(&m_name);
    }

    hknpShape* m_shape;
    unsigned m_reservedBodyId;
    unsigned m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned long long m_userData;
    __m128 m_position;
    __m128 m_orientation;
    unsigned long long m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial;
void hknpMaterial_ctor(hknpMaterial* self);                                  // hknpMaterial::hknpMaterial
hknpMaterial& hknpMaterial_operator_assign(hknpMaterial* self, const hknpMaterial& that);   // hknpMaterial::operator=

struct hknpMaterial {
    hknpMaterial() { hknpMaterial_ctor(this); }
    hknpMaterial& operator=(const hknpMaterial& that) { return hknpMaterial_operator_assign(this, that); }

    unsigned long long m_fields[10];
};

struct hkReferencedObjectPtr {
    hkReferencedObjectPtr(hkReferencedObject* p)
    {
        if (p)
            p->addReference();
        m_pntr = p;
    }
    hkReferencedObject* m_pntr;
};

class hknpPhysicsSystemData;
hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_CellHfCollision(void* self);   // hknpPhysicsSystemData::hknpPhysicsSystemData

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hkArrayBase<hknpMaterial> m_materials;
    hkArrayBase<char> m_motionProperties;
    hkArrayBase<char> m_motionCinfos;
    hkArrayBase<hknpBodyCinfo> m_bodyCinfos;
    hkArrayBase<char> m_constraintCinfos;
    hkArrayBase<hkReferencedObjectPtr> m_referencedObjects;
    void* m_name;
};

extern hknpCompressedMeshShape* bhkUtilFunctions_GenerateCombinedShape_hkLocalArray(void* arCombinedBodies, hkVector4f& arCombinedBodyPosOUT);

// ---------------------------------------------------------------------------------------------------------------
// Scene graph



class NiObjectNET : public NiObject {
public:
    char m_reserved[0x50];
};

class NiAVObject : public NiObjectNET {
public:
    NiPoint3 m_translate;
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiArrayLength);
};


void NiAVObject_SetCollisionObject(NiAVObject* self, NiCollisionObject* pkCollisionObject);   // NiAVObject::SetCollisionObject
bool NiObjectNET_AddExtraData(NiObjectNET* self, NiExtraData* pkExtra);                   // NiObjectNET::AddExtraData
bhkPhysicsSystem* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(void* mem, hknpPhysicsSystemData* data);
NiCollisionObject* bhkNPCollisionObject_ctor(void* mem, unsigned flags, bhkPhysicsSystem* system);
NiExtraData* BSXFlags_ctor_int(void* mem, unsigned value);

template <class T>
struct NiPointer {
    NiPointer(T* p) : m_pObject(p)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& other)
    {
        m_pObject = other.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

struct NodeArena {
    NiPointer<NiNode>* BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve();   // Reserve
};

// ---------------------------------------------------------------------------------------------------------------
// The lambda and its helpers

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class Item;
class StaticCollection;

struct CollectLambda {
    unsigned* aLayer;
    BSTArray<Item*>* items;
};

struct CombineLambda {
    hkLocalArray<hknpBodyCinfo>* combinedStaticBodies;
    NodeArena* arena;
    int BGSStaticCollection_lambda_2e21cd35_operator_call(Item* item);
};

struct BuildLambda {
    StaticCollection* collection;
    NodeArena* arena;
    hknpMaterial* material;
};

void BSTObjectArena_ForEach_bhkNPCollisionObject(StaticCollection* collection, CollectLambda* functor);

// src: PC_PDB_2019 0x1402ff190
int BGSStaticCollection_lambda_e6d70c67_operator_call(BuildLambda* self, unsigned aLayer)
{
    BSTArray<Item*> items;
    CollectLambda collect = { &aLayer, &items };
    BSTObjectArena_ForEach_bhkNPCollisionObject(self->collection, &collect);

    hkLocalArray<hknpBodyCinfo> combinedStaticBodies(items.size);
    CombineLambda combine = { &combinedStaticBodies, self->arena };
    Item** it = items.size == 0 ? 0 : static_cast<Item**>(items.data);
    Item** end = items.size == 0 ? 0 : static_cast<Item**>(items.data) + items.size;
    Item*** cursor = &it;
    for (; *cursor != end; ++*cursor) {
        if (combine.BGSStaticCollection_lambda_2e21cd35_operator_call(**cursor) != 1)
            break;
    }

    if (combinedStaticBodies.m_size) {
        hkVector4f combinedBodyPos;
        hknpCompressedMeshShape* colA = bhkUtilFunctions_GenerateCombinedShape_hkLocalArray(&combinedStaticBodies, combinedBodyPos);
        if (colA) {
            NiNode* nodeMemory = static_cast<NiNode*>(AllocateFromManager(0x140, 16, true));
            NiPointer<NiNode> node(new (nodeMemory) NiNode(0));

            void* dataMemory = hkMemoryRouter::getInstance().m_heap->blockAlloc(0x78);
            hknpPhysicsSystemData* data = dataMemory ? hknpPhysicsSystemData_ctor_CellHfCollision(dataMemory) : 0;

            hknpBodyCinfo& cinfo = data->m_bodyCinfos.expandOne();
            cinfo.m_shape = colA;
            cinfo.m_collisionFilterInfo = aLayer;
            colA->addReference();
            data->m_referencedObjects.pushBack(colA);
            colA->removeReference();
            colA->removeReference();

            data->m_materials.expandOne() = *self->material;

            void* systemMemory = AllocateFromManager(0x28, 0, false);
            bhkPhysicsSystem* system = systemMemory ? bhkPhysicsSystem_ctor_hknpPhysicsSystemData(systemMemory, data) : 0;
            data->removeReference();

            void* collisionMemory = AllocateFromManager(0x30, 0, false);
            NiPointer<NiCollisionObject> collision(collisionMemory ? bhkNPCollisionObject_ctor(collisionMemory, 0, system) : 0);
            NiAVObject_SetCollisionObject(node.m_pObject, collision.m_pObject);

            void* extraMemory = AllocateFromManager(0x20, 0, false);
            NiObjectNET_AddExtraData(node.m_pObject, extraMemory ? BSXFlags_ctor_int(extraMemory, 2) : 0);

            NodeArena* arena = self->arena;
            NiPoint3 translate;
            translate.x = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_4_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            translate.y = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_8_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            translate.z = combinedBodyPos.getComponent(hkVector4fComparison_maskToComparison_16_BGSStaticCollection) * fHk2BSScaleSC_BGSStaticCollection;
            node.m_pObject->m_translate = translate;

            NiPointer<NiNode>* slot = arena->BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_Reserve();
            if (slot) {
                new (slot) NiPointer<NiNode>(node);
                slot->m_pObject = node.m_pObject;
            }
        }
    }
    return BSContainer::Continue;
}
