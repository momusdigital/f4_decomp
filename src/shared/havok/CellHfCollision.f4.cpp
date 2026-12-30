// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "NiPointer.h"
#include "shared/CFilter.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hknpBSMaterialProperties.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hkLocalFrame.h"
#include "types/hkbEventPayload.h"

// @f4 0x14005b7e0  shared/havok/CellHfCollision.cpp:108
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("g_vectorfConstants")
namespace ns_CellHfCollision_Create {
#define g_vectorfConstants g_vectorfConstants_2
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;   // thread memory context

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

class hkRefCountedProperties {
public:
    void* operator new(hk_size_t) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkRefCountedProperties)); }
    enum ReferenceCountHandling { REFERENCE_COUNT_INCREMENT, REFERENCE_COUNT_IGNORE };
    hkRefCountedProperties();
    void addProperty(hkUint16 propertyKey, hkReferencedObject* propertyObject) { addPropertyInternal(propertyKey, propertyObject, REFERENCE_COUNT_INCREMENT); }

protected:
    void addPropertyInternal(hkUint16 propertyKey, hkReferencedObject* propertyObject, ReferenceCountHandling referenceHandling);

    hkArray<char> m_entries;
};

template <class T>
class hknpSparseCompactMap {
public:
    ~hknpSparseCompactMap();
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpMinMaxQuadTree {
public:
    ~hknpMinMaxQuadTree();
    hkArray<char> m_coarseTreeData;
    hkVector4f m_offset;
    hkReal m_multiplier;
    hkReal m_invMultiplier;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    virtual ~hknpShape();
    virtual void ShapeVirtual4();
    virtual void ShapeVirtual5();
    virtual void ShapeVirtual6();
    virtual void ShapeVirtual7();
    virtual void ShapeVirtual8();
    virtual void ShapeVirtual9();
    virtual void ShapeVirtual10();
    virtual void ShapeVirtual11();
    virtual void ShapeVirtual12();
    virtual void ShapeVirtual13();
    virtual void ShapeVirtual14();
    virtual void ShapeVirtual15();
    virtual void ShapeVirtual16();
    virtual void ShapeVirtual17();
    virtual void ShapeVirtual18();
    virtual void ShapeVirtual19();
    virtual void ShapeVirtual20();
    virtual void ShapeVirtual21();
    virtual void ShapeVirtual22();
    virtual void ShapeVirtual23();
    virtual void ShapeVirtual24();
    virtual void ShapeVirtual25();
    virtual void ShapeVirtual26();
    virtual void ShapeVirtual27();
    virtual void ShapeVirtual28();
    virtual void ShapeVirtual29();
    virtual void ShapeVirtual30();

    void setProperty(hkUint16 propertyKey, hkReferencedObject* propertyObject)
    {
        if (!m_properties)
            m_properties = new hkRefCountedProperties();
        m_properties->addProperty(propertyKey, propertyObject);
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUlong m_alignmentPadding;
};

class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShapeCinfo {
public:
    hknpHeightFieldShapeCinfo();

    int m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    hkReal m_minHeight;
    hkReal m_maxHeight;
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;
    void buildMinMaxTree();

    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpCompressedHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo, const hknpHeightFieldShape* source);
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;

    hkArray<hkUint16> m_storage;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    hkReal m_offset;
    hkReal m_scale;
};

namespace {
class hknpBSHeightFieldShape : public hknpHeightFieldShape {
public:
    hknpBSHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo, const float* apfHeightData,
                           const unsigned short* apShapeTags, float afOffset)
        : hknpHeightFieldShape(cinfo), pfHeightData(apfHeightData), pShapeTags(apShapeTags), fOffset(afOffset)
    {
        m_xRes = cinfo.m_xRes;
        invZRes = cinfo.m_zRes - 1;
        buildMinMaxTree();
    }
    virtual ~hknpBSHeightFieldShape() {}
    virtual int calcSize() const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const;

    const float* pfHeightData;
    const unsigned short* pShapeTags;
    int invZRes;
    float fOffset;
    int m_xRes;
};
}

struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpBodyCinfo {
public:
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
    hknpMaterial(const hknpMaterial& other);

    void setStaticFriction(hkReal friction) { m_staticFriction.setReal<false>(friction); }

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUint8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    char materialState[0x3a];
};


class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};


class NiAVObject;
class NiCollisionObject : public NiRefObject {
public:
    virtual void ObjectVirtual2();
    virtual void ObjectVirtual3();
    virtual void ObjectVirtual4();
    virtual void ObjectVirtual5();
    virtual void ObjectVirtual6();
    virtual void ObjectVirtual7();
    virtual void ObjectVirtual8();
    virtual void ObjectVirtual9();
    virtual void ObjectVirtual10();
    virtual void ObjectVirtual11();
    virtual void ObjectVirtual12();
    virtual void ObjectVirtual13();
    virtual void ObjectVirtual14();
    virtual void ObjectVirtual15();
    virtual void ObjectVirtual16();
    virtual void ObjectVirtual17();
    virtual void ObjectVirtual18();
    virtual void ObjectVirtual19();
    virtual void ObjectVirtual20();
    virtual void ObjectVirtual21();
    virtual void ObjectVirtual22();
    virtual void ObjectVirtual23();
    virtual void ObjectVirtual24();
    virtual void ObjectVirtual25();
    virtual void ObjectVirtual26();
    virtual void ObjectVirtual27();
    virtual void ObjectVirtual28();
    virtual void ObjectVirtual29();
    virtual void ObjectVirtual30();
    virtual void ObjectVirtual31();
    virtual void ObjectVirtual32();
    virtual void ObjectVirtual33();
    virtual void ObjectVirtual34();
    virtual void ObjectVirtual35();
    virtual void ObjectVirtual36();
    virtual void ObjectVirtual37();
    virtual void ObjectVirtual38();
    virtual void ObjectVirtual39();
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);

    NiAVObject* m_pkSceneObject;
};

class bhkNPCollisionObject : public NiCollisionObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);

    char objectState[0x18];
};

class NiAVObject {
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->m_pkSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char objectState[0x100];
    NiPointer<NiCollisionObject> spCollisionObject;
};
class BSGeometry : public NiAVObject {
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct HeapArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
class BSTArray {
public:
    T* Data() const { return static_cast<T*>(allocator.data); }
    unsigned Size() const { return base.size; }

    template <class Arg>
    void Add(const Arg& arg)
    {
        HeapArrayFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        unsigned index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(arg);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern __declspec(align(16)) const __m128 vBS2HkScaleSC_CellHfCollision;    // world to physics scale, all lanes
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;    // xyz mask
extern float fBS2HkScaleSC_CellHfCollision;                                 // world to physics scale
extern float DEG_90_CellHfCollision;

struct __declspec(align(16)) PhysicsPoint {
    PhysicsPoint(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    PhysicsPoint(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    hkVector4f ToHavok() const
    {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_CellHfCollision), DirectX_g_XMMask3);
        return result;
    }
    float x, y, z;
};



class CellHfCollision : public NiRefObject {
public:
    struct CreateData {
        NiPoint3 Scale;
        NiPoint3 Translation;
        NiPoint2 Width;
        const float* pfHeightData;
        const unsigned short* pShapeTagData;
        BSGeometry** ppGeometry;
        unsigned int iGeometryCount;
        float fOffset;
        int iBlockSize;
        float fFriction;
        CFilter CollisionFilter;
    };

    bool Create(const CreateData& arData, hknpBSMaterialProperties* apMaterialProperties);

    BSTArray<NiPointer<bhkNPCollisionObject> > CollisionA;
};

typedef unsigned Index;
// src: PC_PDB_2019 0x14005b7e0
bool CellHfCollision::Create(const CreateData& arData, hknpBSMaterialProperties* apMaterialProperties)
{
    MemoryContextScope memoryContext(0x37);

    if (CollisionA.Size() == 0) { if (arData.ppGeometry) {

    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);

    hknpBodyCinfo bodyCInfo;
    bodyCInfo.m_collisionFilterInfo = arData.CollisionFilter.uiFilter;
    bodyCInfo.m_motionId = hknpMotionId::invalid();

    hknpMaterial mat;
    mat.setStaticFriction(arData.fFriction);
    data->m_materials.pushBack(mat);

    int blockCount = arData.iBlockSize * arData.iBlockSize;
    for (unsigned int i = 0; i < arData.iGeometryCount; ++i) {
        BSGeometry* geometry = arData.ppGeometry[i];
        hknpBodyCinfo geomCInfo(bodyCInfo);
        if (geometry) {
            hknpHeightFieldShapeCinfo hfCinfo;
            hfCinfo.m_zRes = arData.iBlockSize;
            hfCinfo.m_xRes = arData.iBlockSize;
            hfCinfo.m_dispatchType = hknpCollisionDispatchType::COMPOSITE;
            hfCinfo.m_scale.set(arData.Scale.x * fBS2HkScaleSC_CellHfCollision, arData.Scale.y * fBS2HkScaleSC_CellHfCollision,
                                arData.Scale.z * fBS2HkScaleSC_CellHfCollision, 0.0f);
            hfCinfo.m_minMaxTreeCoarseness = 1;

            unsigned int offset = i * blockCount;
            const float* heights = arData.pfHeightData + offset;
            const unsigned short* shapeTags = arData.pShapeTagData ? arData.pShapeTagData + offset : 0;
            hknpBSHeightFieldShape npCustomHF(hfCinfo, heights, shapeTags, arData.fOffset);

            hknpCompressedHeightFieldShape* shape = new hknpCompressedHeightFieldShape(hfCinfo, &npCustomHF);
            shape->buildMinMaxTree();
            shape->setProperty(0xf601, apMaterialProperties);

            geomCInfo.m_shape = shape;
            data->m_bodyCinfos.pushBack(geomCInfo);
            data->m_referencedObjects.pushBack(shape);
            shape->removeReference();

            bhkNPCollisionObject* collisionObject = new bhkNPCollisionObject(i, *system);
            CollisionA.Add(collisionObject);
            geometry->SetCollisionObject(collisionObject);
        } else {
            geomCInfo.m_shape = 0;
            data->m_bodyCinfos.pushBack(geomCInfo);
        }
    }

    float halfAngle = DEG_90_CellHfCollision * 0.5f;
    float s = sinf(halfAngle);
    float c = cosf(halfAngle);
    float y = 0.0f;
    Index index = 0;
    for (Index row = 0; row < 2; ++row) {
        float x = -arData.Width.x;
        for (Index column = 0; column < 2; ++column) {
            hknpBodyCinfo& body = data->m_bodyCinfos[index++];
            if (body.m_shape) {
                PhysicsPoint pos(arData.Translation);
                pos.x += x;
                pos.y += y;
                body.m_position = pos.ToHavok();
                body.m_orientation.m_quad.m128_f32[0] = s;
                body.m_orientation.m_quad.m128_f32[1] = 0.0f;
                body.m_orientation.m_quad.m128_f32[2] = 0.0f;
                body.m_orientation.m_quad.m128_f32[3] = c;
            }
            x += arData.Width.x;
        }
        y += arData.Width.y;
    }
    data->removeReference();
    } return true; } return false;
}
}   // namespace ns_CellHfCollision_Create
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14005c1d0  shared/havok/CellHfCollision.cpp:78
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_CellHfCollision_Kill {
class bhkWorld;


#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();



extern __declspec(thread) int etMemContextS;

struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = (T*)this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

struct RemoveFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        arspObject->RemoveFromWorld();
        return BSContainer::kContinue;
    }
};

// the second per-element lambda (detaches the scene object); its ForEach instance is out of line
struct DetachFunctor
{
};

BSContainer::ForEachResult BSTArray_ForEach_lambda_99ec5571(CollisionArray& arArray, DetachFunctor& arFunctor);

class CellHfCollision : public NiRefObject
{
public:
    void Kill();

    CollisionArray CollisionA;   // 10
};

// src: PC_PDB_2019 0x14005c1d0
void CellHfCollision::Kill()
{
    RemoveFunctor kRemove;
    BSContainer::ForEach(CollisionA, kRemove);
    AutoMemContext kMemContext(0x36);
    DetachFunctor kDetach;
    BSTArray_ForEach_lambda_99ec5571(CollisionA, kDetach);
    CollisionA.clear();
}
}   // namespace ns_CellHfCollision_Kill
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005c490  shared/havok/CellHfCollision.cpp:260
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CellHfCollision_AddCollisionObjForShape {
#define BSTARRAY_SPECIAL_MEMBERS

// The engine heap allocation of the classes' operator new.
static inline void* AllocateFromManager(unsigned __int64 size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}


struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };
enum hknpBodySpuFlags { HKNP_BODY_SPU_FLAG_NONE = 0 };

class hknpBodyCinfo {
public:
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
    hknpMaterial(const hknpMaterial& other);

    void setDynamicFriction(hkReal friction) { m_dynamicFriction.setReal<false>(friction); }

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUint8 m_triggerManifoldTolerance;
    hkUint16 m_pad12;
    hkHalf m_dynamicFriction;
    char materialState[0x38];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

// src: PC_PDB_2019 (bhkPhysicsSystem, 0x28 bytes)
class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

// src: PC_PDB_2019 (bhkNPCollisionObject, 0x30 bytes): a reference-counted Gamebryo object
class bhkNPCollisionObject : public NiRefObject {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);

    char objectState[0x20];
};


// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members used here, as in the verified AppendTo 0x14021f2b0)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) const { return static_cast<T*>(this->data)[index]; }
    unsigned Size() const { return this->size; }

    // Adds an item built from arg (the array converts it after making room).
    template <class Arg>
    unsigned int Add(const Arg& arg)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->data) + uiIndex) T(arg);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

extern __declspec(align(16)) const __m128 vBS2HkScaleSC_CellHfCollision;    // the game-to-Havok scale, in every lane
extern __declspec(align(16)) const __m128 DirectX_g_XMMask3;    // the x, y, z lane mask
extern float DEG_90_CellHfCollision;                                 // the heightfield rotation angle
// src: PC_PDB_2019 (NiPoint3A, the 16-byte aligned point; the private copy is aligned as the game's temporaries are)
__declspec(align(16)) class NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    // The point in Havok units, w cleared.  src: reasoned name
    hkVector4f ToHavok() const
    {
        hkVector4f result;
        result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&x), vBS2HkScaleSC_CellHfCollision), DirectX_g_XMMask3);
        return result;
    }
    float x, y, z;
};

// src: PC_PDB_2019 (CellHfCollision; CreateData: the members this function reads)
class CellHfCollision : public NiRefObject {
public:
    struct CreateData {
        char unk00[0xc];
        NiPoint3 origin;
        float fSizeX;
        float fSizeY;
        char unk20[0x24];
        float fFriction;
        unsigned uiFilterInfo;
    };

    void AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape> >& arspShapeA, const CreateData& arData);

    BSTArray<NiPointer<bhkNPCollisionObject> > CollisionA;
};

// src: PC_PDB_2019 0x14005c490
void CellHfCollision::AddCollisionObjForShape(BSTArray<hkRefPtr<const hknpShape> >& arspShapeA, const CreateData& arData)
{
    hknpPhysicsSystemData* data = new hknpPhysicsSystemData();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);

    hknpBodyCinfo bodyCInfo;
    bodyCInfo.m_collisionFilterInfo = arData.uiFilterInfo;
    bodyCInfo.m_motionId = hknpMotionId::invalid();

    hknpMaterial mat;
    mat.setDynamicFriction(arData.fFriction);
    data->m_materials.pushBack(mat);

    for (unsigned i = 0; i < arspShapeA.Size(); ++i) {
        hknpBodyCinfo geomCInfo(bodyCInfo);
        if (arspShapeA[i]) {
            geomCInfo.m_collisionFilterInfo = 0x10011;
            geomCInfo.m_motionId = hknpMotionId::invalid();
            geomCInfo.m_shape = arspShapeA[i];
            data->m_materials.expandOne();
            data->m_referencedObjects.pushBack(arspShapeA[i].val());
            data->m_bodyCinfos.pushBack(geomCInfo);
            CollisionA.Add(new bhkNPCollisionObject(i, *system));
        }
    }

    float halfAngle = DEG_90_CellHfCollision * 0.5f;
    float s = sinf(halfAngle);
    float c = cosf(halfAngle);
    float y = 0.0f;
    unsigned index = 0;
    for (unsigned row = 0; row < 2; ++row) {
        float x = -arData.fSizeX;
        for (unsigned column = 0; column < 2; ++column) {
            hknpBodyCinfo& body = data->m_bodyCinfos[index++];
            if (body.m_shape) {
                NiPoint3A pos(arData.origin);
                pos.x += x;
                pos.y += y;
                body.m_position = pos.ToHavok();
                body.m_orientation(0) = s;
                body.m_orientation(1) = 0.0f;
                body.m_orientation(2) = 0.0f;
                body.m_orientation(3) = c;
            }
            x += arData.fSizeX;
        }
        y += arData.fSizeY;
    }
    data->removeReference();
}
}   // namespace ns_CellHfCollision_AddCollisionObjForShape
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14005d190  bscore/BSTArray.h:700
#pragma push_macro("NIOBJ_VSLOT")
namespace ns_BSTArray_ForEach_lambda_99ec5571 {
class bhkWorld;


#define NIOBJ_VSLOT(n) virtual void VirtualSlot##n();

// NiObject: slots 2..39 (0x10..0x138) are not modelled by name here.
class NiAVObject;
class NiCollisionObject : public NiObject
{
public:
    virtual void SetSceneGraphObject(NiAVObject* apSceneObject);   // slot 40 (+0x140)
    NIOBJ_VSLOT(41) NIOBJ_VSLOT(42) NIOBJ_VSLOT(43) NIOBJ_VSLOT(44) NIOBJ_VSLOT(45)

    NiAVObject* pSceneObject;   // 10
};

class NiAVObject : public NiObject
{
public:
    void SetCollisionObject(NiCollisionObject* apCollisionObject)
    {
        spCollisionObject = apCollisionObject;
        if (spCollisionObject && spCollisionObject->pSceneObject != this)
            spCollisionObject->SetSceneGraphObject(this);
    }

    char pad010[0x100 - 0x10];
    NiPointer<NiCollisionObject> spCollisionObject;   // 100
};

class bhkNPCollisionObject : public NiCollisionObject
{
public:
    virtual void AddToWorld(bhkWorld& arWorld);   // slot 46 (+0x170)
    virtual void RemoveFromWorld();               // slot 47 (+0x178)
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class Container, class Functor>
    ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
    {
        ForEachResult eResult = kContinue;
        typename Container::iterator itBegin = arContainer.begin();
        typename Container::iterator& it = itBegin;
        for (typename Container::iterator itEnd = arContainer.end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
}


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
    void clear()
    {
        if (this->data)
        {
            T* p = this->data;
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++p)
                p->~T();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> CollisionArray;

// <lambda_99ec5571844cefe39206f0680e2ecd46> (CellHfCollision::Kill's second pass): unlink each scene object from its
// collision object
struct Lambda
{
    BSContainer::ForEachResult operator()(NiPointer<bhkNPCollisionObject>& arspObject) const
    {
        NiAVObject* pSceneObject = arspObject->pSceneObject;
        if (pSceneObject)
            pSceneObject->SetCollisionObject(0);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x14005d190
// BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator>::ForEach<<lambda_99ec5571844cefe39206f0680e2ecd46> >
BSContainer::ForEachResult BSTArray_ForEach_lambda_99ec5571(CollisionArray& arArray, const Lambda& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    CollisionArray::iterator itBegin = arArray.begin();
    CollisionArray::iterator& it = itBegin;
    for (CollisionArray::iterator itEnd = arArray.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_lambda_99ec5571
#pragma pop_macro("NIOBJ_VSLOT")

// @f4 0x14005d5b0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpBodyCinfo {




namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14005d5b0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	RefHolder m_ref;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpBodyCinfo

// @f4 0x14005e140  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14005e140
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14005e140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_dtor

// @f4 0x14005f100
namespace ns_hknpBodyCinfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)








// src: PC_PDB_2019 (hknpBodyCinfo, Shared/Havok/CellHfCollision.cpp)
struct hknpBodyCinfo
{
    static void operator delete(void* p, size_t numBytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes);
    }

    void* ScalarDeletingDestructor(unsigned int flags);

    const hknpShape* m_shape;                      // 00
    unsigned int m_reservedBodyId;                 // 08 hknpBodyId
    unsigned int m_motionId;                       // 0c hknpMotionId
    unsigned short m_qualityId;                    // 10 hknpBodyQualityId
    unsigned short m_materialId;                   // 12 hknpMaterialId
    unsigned int m_collisionFilterInfo;            // 14
    unsigned int m_flags;                          // 18 hknpCollisionFlags
    float m_collisionLookAheadDistance;            // 1c
    hkStringPtr m_name;                            // 20
    unsigned __int64 m_userData;                   // 28
    float m_position[4];                           // 30 hkVector4f
    float m_orientation[4];                        // 40 hkQuaternionf
    unsigned char m_spuFlags;                      // 50
    hkRefPtr<hkLocalFrame> m_localFrame;           // 58
};

// src: PC_PDB_2019 0x14005f100 (hknpBodyCinfo scalar deleting destructor)
void* hknpBodyCinfo::ScalarDeletingDestructor(unsigned int flags)
{
    this->~hknpBodyCinfo();
    if (flags & 1)
        operator delete(this, sizeof(hknpBodyCinfo));
    return this;
}
}   // namespace ns_hknpBodyCinfo_scalar_deleting_dtor

// @f4 0x14005f7f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBodyCinfo_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14005f7f0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};








class hkLocalFrame : public hkReferencedObject
{
};





struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpBodyCinfo_clearAndDeallocate

// @f4 0x14005fe90  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpBodyCinfo_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x14005fe90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};








class hkLocalFrame : public hkReferencedObject
{
};





struct hknpBodyCinfo
{
    const hknpShape*       m_shape;
    hknpBodyId             m_reservedBodyId;
    hknpMotionId           m_motionId;
    hknpBodyQualityId      m_qualityId;
    hknpMaterialId         m_materialId;
    unsigned int           m_collisionFilterInfo;
    int                    m_flags;
    float                  m_collisionLookAheadDistance;
    hkStringPtr            m_name;
    unsigned __int64       m_userData;
    hkVector4f             m_position;
    hkQuaternionf          m_orientation;
    unsigned char          m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

template void hkArrayBase<hknpBodyCinfo>::clear();
}   // namespace ns_hkArrayBase_hknpBodyCinfo_clear

// @f4 0x1400602c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400602c0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



struct Elem
{
	char m_head[0x20];
	hkStringPtr m_str;
	char m_mid[0x30];
	hkReferencedObject* m_ref;

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1400602c0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400606f0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x1400606f0
// Grows a Havok array of physics materials by one default-constructed element
// and returns a reference to the new element.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





struct hknpSurfaceVelocity;




template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T& expandOne();
};

template <>
hknpMaterial& hkArray<hknpMaterial, hkContainerHeapAllocator>::expandOne()
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpMaterial>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpMaterial));
    }
    new (&this->m_data[this->m_size]) hknpMaterial();
    return this->m_data[this->m_size++];
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_expandOne

// @f4 0x140060b00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_pushBack {
// src: PC_PDB_2019 0x140060b00
// Appends a body descriptor to a Havok array, growing the storage first when
// the array is full, and copy-constructs the new element in place.

class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int numElems);
};

// The container heap allocator instance the array template grows from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;










struct hknpBodySpuFlags
{
    unsigned char m_storage;
};



struct hknpBodyCinfo
{
    const hknpShape* m_shape;             // 0
    hknpBodyId m_reservedBodyId;          // 8
    hknpMotionId m_motionId;              // 12
    hknpBodyQualityId m_qualityId;        // 16
    hknpMaterialId m_materialId;          // 18
    unsigned int m_collisionFilterInfo;   // 20
    hknpCollisionFlags m_flags;             // 24
    float m_collisionLookAheadDistance;   // 28
    hkStringPtr m_name;                   // 32
    unsigned __int64 m_userData;          // 40
    hkVector4f m_position;                // 48
    hkQuaternionf m_orientation;          // 64
    hknpBodySpuFlags m_spuFlags;          // 80
    hkRefPtr<hkLocalFrame> m_localFrame;  // 88

    hknpBodyCinfo(const hknpBodyCinfo& other);
};



template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& e);
};

template <>
void hkArray<hknpBodyCinfo, hkContainerHeapAllocator>::pushBack(const hknpBodyCinfo& e)
{
    if (this->m_size == (this->m_capacityAndFlags & hkArrayBase<hknpBodyCinfo>::CAPACITY_MASK))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpBodyCinfo));
    }
    new (&this->m_data[this->m_size]) hknpBodyCinfo(e);
    this->m_size++;
}
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_pushBack
