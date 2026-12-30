// Functions of Havok/physics/physics/dynamics/material/hknpMaterialLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpSurfaceVelocity.h"

// @f4 0x1414b17d0  Havok/physics/physics/dynamics/material/hknpMaterialLibrary.cpp:149
namespace ns_hknpMaterialLibrary_findEntryByName {
typedef uint8_t hkUint8;
typedef uint16_t hkUint16;
typedef int32_t hkInt32;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;



namespace hkString
{
    int strCmp(const char* a, const char* b);
}

class hkStringPtr
{
public:
    enum StringFlag
    {
        OWNED_FLAG = 0x1
    };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<hkUint64>(m_stringAndFlag) & ~hkUint64(OWNED_FLAG));
    }

    // Like strCmp, but a null string sorts before any other.
    static int compare(const char* a, const char* b)
    {
        if (a)
        {
            if (b)
                return hkString::strCmp(a, b);
            return 1;
        }
        return b ? -1 : 0;
    }

    const char* m_stringAndFlag;
};







class hknpMaterial
{
public:
    struct FreeListArrayOperations
    {
        static bool isEmpty(const hknpMaterial& material) { return material.m_maxContactImpulse < 0.0f; }
    };

    hkStringPtr m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkUint8 m_frictionCombinePolicy;
    hkUint8 m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkUint8 m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    hkUint64 m_userData;
    bool m_isShared;
};



template<typename T, typename ID, int GROWTH, typename OPS>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_elements.getSize(); }
    bool isAllocated(ID id) const { return !OPS::isEmpty(m_elements[id.m_value]); }
    const T& operator[](ID id) const { return m_elements[id.m_value]; }

    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

class hknpMaterialLibrary : public hkReferencedObject
{
public:
    struct MaterialAddedSignal { void* m_slots; };
    struct MaterialModifiedSignal { void* m_slots; };
    struct MaterialRemovedSignal { void* m_slots; };

    hknpMaterialId findEntryByName(const char* name) const;

    MaterialAddedSignal m_materialAddedSignal;
    MaterialModifiedSignal m_materialModifiedSignal;
    MaterialRemovedSignal m_materialRemovedSignal;
    hkFreeListArray<hknpMaterial, hknpMaterialId, 8, hknpMaterial::FreeListArrayOperations> m_entries;
};

// Id of the first material in use with the given name (invalid when there is none).
// src: PC_PDB_2019 0x1414b17d0
hknpMaterialId hknpMaterialLibrary::findEntryByName(const char* name) const
{
    for (int i = 0; i < m_entries.getCapacity(); i++)
    {
        const hknpMaterialId id = hknpMaterialId(hkUint16(i));
        if (m_entries.isAllocated(id) && hkStringPtr::compare(m_entries[id].m_name.cString(), name) == 0)
            return id;
    }
    return hknpMaterialId(0xffff);
}
}   // namespace ns_hknpMaterialLibrary_findEntryByName
