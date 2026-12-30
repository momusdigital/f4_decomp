// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <cstdint>
#include <cstddef>
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkObj.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpSimulation.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "hkAabb16.h"
#include "shared/HkReferencedObject.h"
#include "shared/hkFixedArray.h"
#include "shared/hkSignal.h"
#include "hkcdRay.h"
#include "fields/hknpPhysicsSystemData.h"
#include "types/hkbEventPayload.h"
#include "types/hkpConstraintData.h"
#include "types/hkLocalFrame.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpSurfaceVelocity.h"
#include "types/hkpConstraintAtom.h"

// @f4 0x1414dc4b0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:168
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t key;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Item* items;
    int32_t count;
    int32_t unk4c;
};

int hkString_strCmp(uint64_t key, void* context);

int32_t* hknpPhysicsSystemData_findBodyByName(Container* container, int32_t* result, void* context)
{
    int index = 0;
    if (container->count > 0)
    {
        do
        {
            uint64_t key = container->items[index].key & ~1ull;
            int compare;
            if (key != 0)
            {
                if (context != 0)
                    compare = hkString_strCmp(key, context);
                else
                    compare = 1;
            }
            else
                compare = context ? -1 : 0;
            if (compare == 0)
            {
                *result = index;
                return result;
            }
            ++index;
        } while (index < container->count);
    }
    *result = 0x7fffffff;
    return result;
}

// @f4 0x1414dc7b0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:433
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_removeMotion {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMotion@hknpPhysicsSystemData@@QEAAXUhknpMotionId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpBodyCinfo;
struct hknpMotionCinfo;
class hknpPhysicsSystemData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMotion(hknpMotionId motionId);
	void removeMotionProperty(hknpMotionPropertiesId propertyId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
void hknpPhysicsSystemData::removeMotion(hknpMotionId motionId)
{
    if (motionId.value() == 0x7fffffff)
    {
        return;
    }
    hknpMotionCinfo deletedMotion = m_motionCinfos[(int)motionId.value()];
    hknpMotionId lastId(m_motionCinfos.getSize() - 1);
    for (int i = m_bodyCinfos.getSize() - 1; i >= 0; i--)
    {
        hknpBodyCinfo& bodyCinfo = m_bodyCinfos[i];
        if (bodyCinfo.m_motionId == lastId)
        {
            bodyCinfo.m_motionId = motionId;
        }
    }
    m_motionCinfos.removeAt((int)motionId.value());
    int j = m_motionCinfos.getSize() - 1;
    for (; j >= 0; j--)
    {
        if (m_motionCinfos[j].m_motionPropertiesId == deletedMotion.m_motionPropertiesId)
        {
            break;
        }
    }
    if (j < 0)
    {
        removeMotionProperty(deletedMotion.m_motionPropertiesId);
    }
}
}   // namespace ns_hknpPhysicsSystemData_removeMotion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc8f0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:384
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_removeMotionProperty {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMotionProperty@hknpPhysicsSystemData@@QEAAXUhknpMotionPropertiesId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpBodyCinfo;
struct hknpMotionCinfo;
class hknpPhysicsSystemData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMotionProperty(hknpMotionPropertiesId propertyId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
void hknpPhysicsSystemData::removeMotionProperty(hknpMotionPropertiesId propertyId)
{
    if (propertyId.value() == 0xffff)
    {
        return;
    }
    int id = (int)propertyId.value();
    hknpMotionPropertiesId lastId((int)(unsigned short)(m_motionProperties.getSize() - 1));
    for (int i = m_motionCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_motionCinfos[i].m_motionPropertiesId == lastId)
        {
            m_motionCinfos[i].m_motionPropertiesId = propertyId;
        }
    }
    m_motionProperties.popBack();
    if (m_motionProperties.getSize() != id)
    {
        hkMemUtil::memCpyOneAligned<64, 8>(&m_motionProperties[id], &m_motionProperties[m_motionProperties.getSize()]);
    }
}
}   // namespace ns_hknpPhysicsSystemData_removeMotionProperty
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc990  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:406
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystemData_removeMaterial {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeMaterial@hknpPhysicsSystemData@@QEAAXUhknpMaterialId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSystem.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpBodyCinfo;
struct hknpMotionCinfo;
class hknpPhysicsSystemData;
struct hkpConstraintRuntime;
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	void removeMaterial(hknpMaterialId materialId);
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
void hknpPhysicsSystemData::removeMaterial(hknpMaterialId materialId)
{
    if (materialId.value() == 0xffff)
    {
        return;
    }
    int id = (int)materialId.value();
    hknpMaterialId lastId((int)(unsigned short)(m_materials.getSize() - 1));
    for (int i = m_bodyCinfos.getSize() - 1; i >= 0; i--)
    {
        if (m_bodyCinfos[i].m_materialId == lastId)
        {
            m_bodyCinfos[i].m_materialId = materialId;
        }
    }
    m_materials.removeAt(id);
}
}   // namespace ns_hknpPhysicsSystemData_removeMaterial
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dca70  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:428

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

static __forceinline void Help_1(uint64_t*& dst, uint64_t*& src, int64_t& count)
{
    *dst = *src;
    dst = dst + 1;
    src = src + 1;
    count = count - 1;
}

static inline void Help_2(uint64_t*& dst, uint64_t* arr2, uint64_t r14, uint64_t* src)
{
    dst = (uint64_t*)((uint8_t*)arr2 + r14);
    int64_t count = 3;
    do
    {
        Help_1(dst, src, count);
    } while (count != 0);
}

void hknpPhysicsSystemData_removeConstraint(void* self, int constraintIdx)
{
    uint64_t* rsi = *(uint64_t**)(0x50 + (uint8_t*)self);

    uint64_t idx3;
    int rdi = constraintIdx;
    idx3 = (uint64_t)rdi + (uint64_t)rdi * 2;
    uint64_t r14 = 8 * idx3;
    {
      uint64_t ref = rsi[idx3];
      if (ref != 0)
      {
          HkRemoveReference((void*)ref);
      }
    }
    *(uint64_t*)((uint8_t*)rsi + r14) = 0;
    ((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_size = *(int*)(0x58 + (uint8_t*)self) - 1;
    int newSize = ((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_size;
    if (newSize != rdi)
    {

        uint64_t* arr2 = *(uint64_t* *)&((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_data;
        uint64_t* r8 = arr2 + ((int64_t)newSize + (int64_t)newSize * 2);
        uint64_t* src = r8;
        uint64_t* dst;
        Help_2(dst, arr2, r14, src);
    }
}

// @f4 0x1414de050  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:370
extern void updateConstraintBodiesCollisionFilters(uint64_t, uint64_t, uint32_t, uint64_t);

void hknpPhysicsSystemData_disableCollisionsBetweenConstraintBodies(int64_t self,uint32_t groupFilterSystemGroup)
{
  int index;
  int64_t index2;
  uint32_t buffer8 [2];

  index = 0;
  buffer8[0] = 0;
  if (0 < ((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_size) {
    index2 = 0;
    do {
      updateConstraintBodiesCollisionFilters((uint64_t)((int64_t)*(int *)(*(int64_t *)&((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_data + 8 + index2) * 0x60 +
                    *(int64_t *)&((fields::hknpPhysicsSystemData *)self)->m_bodyCinfos_m_data + 0x14), (uint64_t)(*(int64_t *)&((fields::hknpPhysicsSystemData *)self)->m_bodyCinfos_m_data + 0x14 +
                    (int64_t)*(int *)(*(int64_t *)&((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_data + 0xc + index2) * 0x60), (uint32_t)(groupFilterSystemGroup), (uint64_t)(buffer8));
      index = index + 1;
      index2 = index2 + 0x18;
    } while (index < ((fields::hknpPhysicsSystemData *)self)->m_constraintCinfos_m_size);
  }
  return;
}

// @f4 0x1414de140  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:488
namespace ns_hknpPhysicsSystemData_addMotion {
extern unsigned char hkContainerHeapAllocator_s_alloc[];



struct hknpMotionCinfo
{
    __m128 m_data[7];
};

template <class T, class Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpPhysicsSystemData
{
public:
    hknpMotionId addMotion(const hknpMotionCinfo& newMotion);

private:
    unsigned char pad00[0x30];
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    unsigned char pad40[0x40];
};

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);

// src: PC_PDB_2019 0x1414de140
hknpMotionId hknpPhysicsSystemData::addMotion(const hknpMotionCinfo& newMotion)
{
    hknpMotionId id;
    id.m_value = (unsigned int)m_motionCinfos.m_size;

    hkArray<hknpMotionCinfo, hkContainerHeapAllocator>* motions = &m_motionCinfos;

    if (motions->m_size == (motions->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, motions, 0x70);
    }

    hknpMotionCinfo* slot = &motions->m_data[motions->m_size];
    if (slot != 0)
    {
        *slot = newMotion;
    }
    ++motions->m_size;

    return id;
}
}   // namespace ns_hknpPhysicsSystemData_addMotion

// @f4 0x1414de1e0  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:181
namespace ns_hknpPhysicsSystemData_checkConsistency {
class hknpPhysicsSystemData
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x1414de1e0
void hknpPhysicsSystemData::checkConsistency() const
{
}
}   // namespace ns_hknpPhysicsSystemData_checkConsistency

// @f4 0x1414def60  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:825
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSystem_disableCollisionsBetweenConstraintBodies {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class LinkedRange;
}
namespace hkBlockStreamBase {
    class Range;
}
namespace hkBlockStreamBase {
    class Stream;
}
namespace hkBlockStreamBase {
    class Writer;
}
class hkBlockStreamCommandWriter;
class hkCommand;
class hkCriticalSection;
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpAction;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
struct hknpClosestPointsQuery;
struct hknpCollisionCache;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
struct hknpCollisionCacheType;
class hknpCollisionDetector;
struct hknpCollisionDispatchType;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionPair;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
struct hknpEvent;
class hknpEventDispatcher;
struct hknpEventHandlerInput;
struct hknpEventSignal;
struct hknpEventType;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
class hknpShapeManager;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void disableCollisionsBetweenConstraintBodies(int groupFilterSystemGroup) throw();
    hkRefPtr<hknpPhysicsSystemData const > m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
    hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
    hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
    hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
    hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
    hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
    hkStringPtr m_name;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
class hknpMaterial
{
public:
    struct FreeListArrayOperations;
    enum CombinePolicy {};
    enum MassChangerCategory {};
    enum TriggerType {};
    struct FreeListArrayOperations
    {
    };
    hkStringPtr m_name;
    unsigned int m_isExclusive;
    hknpCollisionFlags m_flags;
    hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    hkHalf m_dynamicFriction;
    hkHalf m_staticFriction;
    hkHalf m_restitution;
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;
    hkHalf m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;
    hkHalf m_massChangerHeavyObjectFactor;
    hkHalf m_softContactForceFactor;
    hkHalf m_softContactDampFactor;
    hkUFloat8 m_softContactSeperationVelocity;
    hknpSurfaceVelocity* m_surfaceVelocity;
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    unsigned __int64 m_userData;
    hkBool m_isShared;
};
class hknpMotionProperties
{
public:
    struct FreeListArrayOperations;
    enum FlagsEnum {};
    struct FreeListArrayOperations
    {
    };
    unsigned int m_isExclusive;
    hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
    float m_maxDistSqrd;
    float m_maxRotSqrd;
    float m_invBlockSize;
    short m_pathingUpperThreshold;
    short m_pathingLowerThreshold;
    unsigned char m_numDeactivationFrequencyPasses;
    unsigned char m_deactivationVelocityScaleSquare;
    unsigned char m_minimumPathingVelocityScaleSquare;
    unsigned char m_spikingVelocityScaleThresholdSquared;
    unsigned char m_minimumSpikingVelocityScaleSquared;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
    hknpMotionPropertiesId() {}
    explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
    hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
struct hknpMotionCinfo
{
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType {};
    unsigned __int64 m_userData;
};
class hknpConstraint
{
public:
    enum FlagsEnum {};
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkRefPtr<hkpConstraintData> m_data;
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
    hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
    hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
    hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned __int64 m_userData;
};
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        hkBlockStreamBase::Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
    };
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    enum ScheduledBodyFlagsEnum {};
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };
    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;
        hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short> m_scheduledBodyFlags;
        unsigned int m_pendingAddIndex;
    };
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
    enum Enum {};
};
class hknpMotionManager
{
public:
    struct CellData;
    struct CellData
    {
        hkArray<hknpMotionId,hkContainerHeapAllocator> m_solverIdToMotionId;
    };
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};
struct hkSignal0 : public hkSignal
{
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    enum MutationFlagsEnum {};
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    struct MutableShapeInfo
    {
        hknpShapeManager* m_shapeManager;
        const hknpShape* m_shape;
        hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
        hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char> m_mutations;
    };
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
    struct State;
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    void acquireReadAccess();
    void releaseReadAccess();
    hknpThreadSafetyCheck::State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;
};
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};
    enum SimulationType {};
    int m_bodyBufferCapacity;
    hknpBody* m_userBodyBuffer;
    int m_motionBufferCapacity;
    hknpMotion* m_userMotionBuffer;
    int m_constraintBufferCapacity;
    hknpConstraint* m_userConstraintBuffer;
    hkBlockStreamAllocator* m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
    hkAabb m_broadPhaseAabb;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    float m_collisionTolerance;
    float m_relativeCollisionAccuracy;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_defaultSolverTimestep;
    float m_maxApproachSpeedForHighQualitySolver;
    hkBool m_enableDeactivation;
    hkBool m_deleteCachesOnDeactivation;
    int m_largeIslandSize;
    hkBool m_enableSolverDynamicScheduling;
    hknpContactSolverType::Enum m_contactSolverType;
    float m_unitScale;
    hkBool m_applyUnitScaleToStaticConstants;
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
};
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
{
};
struct hknpWorldSignals
{
    struct BodyAddedSignal;
    struct BodyAttachToCompoundSignal;
    struct BodyBufferChangedSignal;
    struct BodyBufferFullSignal;
    struct BodyChangedSignal;
    struct BodyCreatedSignal;
    struct BodyDestroyedSignal;
    struct BodyDetachToCompoundSignal;
    struct BodyRemovedSignal;
    struct BodyShapeSetSignal;
    struct BodySwitchStaticDynamicSignal;
    struct ConstraintBufferChangedSignal;
    struct ConstraintBufferFullSignal;
    struct ConstraintCreatedSignal;
    struct ConstraintDestroyedSignal;
    struct ConstraintDisabledSignal;
    struct ConstraintEnabledSignal;
    struct ImmediateConstraintAddedSignal;
    struct MotionBufferChangedSignal;
    struct MotionBufferFullSignal;
    struct MotionCreatedSignal;
    struct MotionDestroyedSignal;
    struct PostCollideSignal;
    struct PostSolveSignal;
    struct PreCollideSignal;
    struct PreSolveSignal;
    struct StaticBodyMovedSignal;
    struct WorldDestroyedSignal;
    struct WorldShiftedSignal;
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    hknpWorldSignals::PreCollideSignal m_preCollide;
    hknpWorldSignals::PostCollideSignal m_postCollide;
    hknpWorldSignals::PreSolveSignal m_preSolve;
    hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
    enum RebuildCachesMode {};
    enum SimulationStage {};
    void setBodyCollisionFilterInfo(hknpBodyId bodyId, unsigned int collisionFilterInfo, hknpWorld::RebuildCachesMode cacheBehavior);
    struct ReadCheck { hknpThreadSafetyCheck* m_check; ReadCheck(hknpThreadSafetyCheck* c) : m_check(c) { m_check->acquireReadAccess(); } ~ReadCheck() throw() { m_check->releaseReadAccess(); } };
    const hknpConstraint& getConstraint(hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> id);

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpBodyIdBaseDiscriminant
{
};
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hknpModifierManager
{
public:
    struct ModifierEntries;
    struct ModifierEntry;
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;
        hknpModifier* m_modifier;
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        hknpModifierManager::ModifierEntry m_entries[8];
    };
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier* m_neighborWeldingModifier;
    hknpWeldingModifier* m_motionWeldingModifier;
    hknpWeldingModifier* m_triangleWeldingModifier;
    hknpConstraintSolver* m_constraintSolvers[8];
    hknpCollisionDetector* m_collisionDetectors[8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hknpCollisionFlags m_globalBodyFlags;
    unsigned char m_globalBodyFlagCounts[32];
};
class hkBlockStreamAllocator : public hkReferencedObject
{
public:
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link;
    struct Link
    {
        unsigned char m_cellA;
        unsigned char m_cellB;
    };
    hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
    hkPadSpu<int> m_numGridCells;
    hkPadSpu<int> m_numLinks;
};
namespace hkBlockStreamBase {
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
}
template<> class hkBlockStream<hknpCollisionCache> : public hkBlockStreamBase::Stream
{
public:
};
class hknpBodyQuality
{
public:
    enum FlagsEnum {};
    int m_priority;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
    enum Enum {};
};
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
    unsigned char m_sizeDiv16;
    unsigned char m_scratch[0x2];
    unsigned short m_linearTim;
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
};
class hknpCollisionCacheStream : public hkBlockStream<hknpCollisionCache>
{
public:
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;
};
class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};
class hknpCollisionDispatcher
{
public:
    hknpCollisionFlags m_keyframeCacheCreationMask;
    void* m_dispatchTable[5][5];
};
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;
};
namespace hkBlockStreamBase {
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        hkBlockStreamBase::Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        hkBlockStreamBase::Stream* m_blockStream;
        unsigned char m_data[4064];
    };
}
class hknpConstraintSolver : public hkReferencedObject
{
public:
};
class hknpContactConstraintSolver : public hknpConstraintSolver
{
public:
};
class hknpConstraintAtomSolver : public hknpConstraintSolver
{
public:
};
class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};
class hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;
};
class hknpDeactivationManager
{
public:
    hknpWorld* m_world;
    hkArray<hknpDeactivationState,hkContainerHeapAllocator> m_deactivationStates;
    hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_deactivatedIslands;
    hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_freeIslandIds;
    hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator> m_bodyLinks;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;
    hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_islandsMarkedForActivation;
    hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator> m_newlyDeactivatedIslands;
    hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator> m_inactiveIslands;
    int m_totalGarbage;
    int m_garbageIterator;
    int m_garbageIteratorEnd;
    int m_largeIslandSize;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_newActivatedBodyIds;
    hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_activatedBodyPairsWithoutCache;
    hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator> m_newActivatedCacheRanges;
};
struct hknpCollisionDispatchType
{
    enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
struct hknpStepInput
{
    float m_deltaTime;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    int m_numCpuThreads;
    int m_numSpuThreads;
};
namespace hkBlockStreamBase {
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;
        hkBlockStreamBase::Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;
    };
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
template<> class hkBlockStream<hknpCollisionPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpCollisionPair
{
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_id[2];
    unsigned char m_cell[2];
};
class hknpCdPairStream : public hkBlockStream<hknpCollisionPair>
{
public:
};
namespace hkBlockStreamBase {
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;
        unsigned char pad_0018[0x8];
    };
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
    unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempsRange;
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
    struct SolveStateInfo;
    struct SolveStateInfo
    {
        int totalBytes;
        int maxNumPoints;
    };
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
    unsigned char pad_0048[0x8];
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
    struct ThreadData;
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<unsigned char> m_jacMovingStream;
        hkBlockStream<unsigned char> m_jacFixedStream;
        hkBlockStream<unsigned char> m_jacConstraintsStream;
        hkBlockStream<unsigned char> m_solverTempsStream;
    };
    unsigned char pad_0008[0x8];
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<unsigned char> m_contactSolverTempsStream;
    hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;
    hknpSimulationContext* m_simulationContext;
    unsigned char pad_0158[0x8];
};
class hkPrimaryCommandDispatcher
{
public:
    hkRefPtr<hkSecondaryCommandDispatcher> m_commandDispatcher[7];
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};
class hknpMaterialLibrary : public hkReferencedObject
{
public:
    struct MaterialAddedSignal;
    struct MaterialModifiedSignal;
    struct MaterialRemovedSignal;
    struct MaterialAddedSignal : public hkSignal1<hknpMaterialId>
    {
    };
    struct MaterialModifiedSignal : public hkSignal1<hknpMaterialId>
    {
    };
    struct MaterialRemovedSignal : public hkSignal1<hknpMaterialId>
    {
    };
    hknpMaterialLibrary::MaterialAddedSignal m_materialAddedSignal;
    hknpMaterialLibrary::MaterialModifiedSignal m_materialModifiedSignal;
    hknpMaterialLibrary::MaterialRemovedSignal m_materialRemovedSignal;
    hkFreeListArray<hknpMaterial,hknpMaterialId,8,hknpMaterial::FreeListArrayOperations> m_entries;
};
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
public:
    struct MotionPropertiesAddedSignal;
    struct MotionPropertiesModifiedSignal;
    struct MotionPropertiesRemovedSignal;
    struct MotionPropertiesAddedSignal : public hkSignal1<hknpMotionPropertiesId>
    {
    };
    struct MotionPropertiesModifiedSignal : public hkSignal1<hknpMotionPropertiesId>
    {
    };
    struct MotionPropertiesRemovedSignal : public hkSignal1<hknpMotionPropertiesId>
    {
    };
    hknpMotionPropertiesLibrary::MotionPropertiesAddedSignal m_entryAddedSignal;
    hknpMotionPropertiesLibrary::MotionPropertiesModifiedSignal m_entryModifiedSignal;
    hknpMotionPropertiesLibrary::MotionPropertiesRemovedSignal m_entryRemovedSignal;
    hkFreeListArray<hknpMotionProperties,hknpMotionPropertiesId,8,hknpMotionProperties::FreeListArrayOperations> m_entries;
};
class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    struct QualityModifiedSignal;
    struct QualityModifiedSignal : public hkSignal1<hknpBodyQualityId>
    {
    };
    hknpBodyQualityLibrary::QualityModifiedSignal m_qualityModifiedSignal;
    unsigned char pad_0018[0x8];
    hknpBodyQuality m_qualities[32];
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;
};
class hknpNullShapeTagCodec : public hknpShapeTagCodec
{
public:
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
struct hknpEventSignal : public hkSignal2<hknpEventHandlerInput const &,hknpEvent const &>
{
};
struct hknpEventType
{
    enum Enum {};
};
class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    struct Entry;
    struct Entry
    {
        unsigned short m_nextEntry;
        hkEnum<hknpEventType::Enum,unsigned short> m_eventType;
        hknpEventSignal m_signal;
    };
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hkBlockStream<hkCommand>::Writer* m_commandWriter;
    hknpSimulationThreadContext* m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short,hkContainerHeapAllocator> m_bodyToEntryMap;
};
class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    hknpWorld* m_world;
    hknpSolverData* m_solverData;
    hknpSimulationThreadContext* m_simulationThreadContext;
};
class hkTask : public hkReferencedObject
{
public:
};
class hknpPostCollideTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};
class hknpPostSolveTask : public hkTask
{
public:
    const hknpWorld* m_world;
    hknpSolverData* m_solverData;
};
class hkCommand
{
public:
    enum PrimaryType {};
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<hkCommand::PrimaryType,unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;
    hkPadSpu<hknpBodyQuality const *> m_qualities;
    hkPadSpu<unsigned int> m_numQualities;
    hkPadSpu<hknpMaterial const *> m_materials;
    hkPadSpu<unsigned int> m_numMaterials;
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;
    hknpContactSolverType::Enum m_contactSolverType;
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkBlockStream<hkCommand> m_commandBlockStream;
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
    unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
    hkTaskGraph* m_taskGraph;
    int m_numCpuThreads;
    int m_numSpuThreads;
    hknpSimulationThreadContext m_threadContexts[12];
    hknpCommandGrid m_commandGrid;
    hkBlockStream<hkCommand> m_deferredCommandStream;
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;
    unsigned char pad_2fa8[0x8];
};
class hknpActionManager : public hkReferencedObject
{
public:
    struct ActionAddedSignal;
    struct ActionRemovedSignal;
    struct Signals;
    struct ActionAddedSignal : public hkSignal1<hknpAction *>
    {
    };
    struct ActionRemovedSignal : public hkSignal1<hknpAction *>
    {
    };
    struct Signals
    {
        hknpActionManager::ActionAddedSignal m_actionAdded;
        hknpActionManager::ActionRemovedSignal m_actionRemoved;
    };
    hknpWorld* m_world;
    hkArray<hkRefPtr<hknpAction>,hkContainerHeapAllocator> m_actions;
    hkBitField m_bodies;
    hknpActionManager::Signals m_signals;
};
class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct _LIST_ENTRY
{
    _LIST_ENTRY* Flink;
    _LIST_ENTRY* Blink;
};
struct _RTL_CRITICAL_SECTION_DEBUG
{
    unsigned short Type;
    unsigned short CreatorBackTraceIndex;
    _RTL_CRITICAL_SECTION* CriticalSection;
    _LIST_ENTRY ProcessLocksList;
    unsigned long EntryCount;
    unsigned long ContentionCount;
    unsigned long Flags;
    unsigned short CreatorBackTraceIndexHigh;
    unsigned short SpareWORD;
};
class hknpSurfaceVelocity : public hkReferencedObject
{
public:
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hkLocalFrame : public hkReferencedObject
{
public:
};
struct hknpImmediateConstraintIdDiscriminant
{
};
struct hkpConstraintAtom
{
    enum AtomType {};
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hknpSolverIdDiscriminant
{
};
class hknpModifier
{
public:
    virtual ~hknpModifier();
};
class hknpWeldingModifier
{
public:
    virtual ~hknpWeldingModifier();
};
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    unsigned int m_useChildCaches;
};
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<hknpBody const *> m_body;
};
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;
};
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;
    hkPadSpu<hknpShape const *> m_rootShape;
    hkPadSpu<hknpShape const *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<hkTransformf const *> m_shapeToWorld;
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<hknpBody const *> m_body;
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
public:
};
class hknpDeactivatedIsland
{
public:
    struct ActivationInfo;
    hknpCollisionCacheRange m_inactiveCaches;
    hknpCollisionCacheRange m_inactiveChildCaches;
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
    hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator> m_activationListeners;
    hkArray<hknpBodyIdPair,hkContainerHeapAllocator> m_bodyPairsWithoutCache;
    hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_islandId;
    hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_nextConnectedIslandId;
    hkHandle<unsigned short,65535,hknpIslandIdDiscriminant> m_headConnectedIslandId;
    unsigned short m_garbageIndex;
    hkBool m_useExclusiveCacheRanges;
    hkBool m_isMarkedForActivation;
};
struct hknpIslandIdDiscriminant
{
};
class hkRefCountedProperties
{
public:
    struct Entry;
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;
};
struct hkTaskGraph
{
    struct Dependency;
    struct TaskInfo;
    hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator> m_tasks;
    hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator> m_dependencies;
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    struct Face
    {
        unsigned short m_firstIndex;
        unsigned char m_numIndices;
        unsigned char m_minHalfAngle;
    };
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
    hkRelArray<unsigned char> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
    hkPadSpu<hknpBody *> m_bodies;
    hkPadSpu<hknpMotion *> m_motions;
    hkPadSpu<hknpBodyQuality const *> m_qualities;
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
    hkPadSpu<hknpConstraint const *> m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;
    hkPadSpu<unsigned int> m_numMotionProperties;
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;
    hkPadSpu<unsigned int> m_numDynamicBodyIds;
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;
    unsigned int m_numBodyChunksUpdatedVar;
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;
    hkFixedArray<int>* m_buffer;
    hknpDeactivationThreadData m_data[12];
    int m_numBodies;
    int m_numThreads;
    bool m_canAddEdges;
};
struct hknpIdxRange
{
    int m_start;
    int m_numElements;
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    class Int64Vector4
    {
    public:
        __int64 m_values[4];
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];
};
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;
    hkPadSpu<int> m_numFreeBlocks;
    hkBlockStreamBase::Block* m_freeBlocks[8];
};
class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    hkBlockStream<hkCommand>::Writer m_writer;
};
class hknpAction : public hkReferencedObject
{
public:
    unsigned __int64 m_userData;
};
extern "C" void updateConstraintBodiesCollisionFilters();

// src: rebuilt from the listing and PDB layouts (no SDK body for hknp in the 2014 tree)
extern void updateConstraintBodiesCollisionFilters(unsigned int* childInfo, unsigned int* parentInfo, int groupFilterSystemGroup, int* subSystemId);
struct hkl_ReadCheck
{
    hknpThreadSafetyCheck* m_check;
    hkl_ReadCheck(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    ~hkl_ReadCheck() throw() { m_check->releaseReadAccess(); }
};
const hknpConstraint& hknpWorld::getConstraint(hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> id)
{
    hknpWorld::ReadCheck outer(&m_threadSafetyCheck);
    {
        hknpWorld::ReadCheck inner(&m_threadSafetyCheck);
    }
    return m_constraintManager.m_constraintBuffer[id.value()];
}
static inline const hknpBody& hkl_getBody(hknpWorld* w, hknpBodyId id)
{
    hkl_ReadCheck scope(&w->m_threadSafetyCheck);
    return w->m_bodyManager.m_bodies[(int)id.value()];
}
void hknpPhysicsSystem::disableCollisionsBetweenConstraintBodies(int groupFilterSystemGroup) throw()
{
    int subSystemId = 0;
    for (int i = 0; i < m_constraintIds.getSize(); i++)
    {
        const hknpConstraint& constraint = m_world->getConstraint(m_constraintIds[i]);
        hknpBodyId bodyA = constraint.m_bodyIdA;
        hknpBodyId bodyB = constraint.m_bodyIdB;
        unsigned int childCollisionFilterInfo = hkl_getBody(m_world, bodyA).m_collisionFilterInfo;
        unsigned int parentCollisionFilterInfo = hkl_getBody(m_world, bodyB).m_collisionFilterInfo;
        updateConstraintBodiesCollisionFilters(&childCollisionFilterInfo, &parentCollisionFilterInfo, groupFilterSystemGroup, &subSystemId);
        m_world->setBodyCollisionFilterInfo(bodyA, childCollisionFilterInfo, (hknpWorld::RebuildCachesMode)0);
        m_world->setBodyCollisionFilterInfo(bodyB, parentCollisionFilterInfo, (hknpWorld::RebuildCachesMode)0);
    }
}

}   // namespace ns_hknpPhysicsSystem_disableCollisionsBetweenConstraintBodies
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414df400  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.cpp:23
static inline uint32_t getLayer(uint32_t info) { return info & 0x1f; }
static inline uint32_t getSubSystemId(uint32_t info) { return (info >> 5) & 0x1f; }
static inline uint32_t getSubSystemDontCollideWith(uint32_t info) { return (info >> 10) & 0x1f; }

static inline uint32_t calcFilterInfo(uint32_t layer, uint32_t systemGroup, uint32_t subSystemId, uint32_t subSystemDontCollideWith)
{
    return layer | (subSystemId << 5) | (subSystemDontCollideWith << 10) | (systemGroup << 15);
}

// src: PC_PDB_2019 0x1414df400
void updateConstraintBodiesCollisionFilters(uint32_t& childCollisionFilterInfo, uint32_t& parentCollisionFilterInfoB, uint32_t groupFilterSystemGroup, uint32_t& subSystemId)
{
    uint32_t child = childCollisionFilterInfo;
    uint32_t parent = parentCollisionFilterInfoB;
    uint32_t childSubSystemId = getSubSystemId(child);
    uint32_t parentSubSystemId = getSubSystemId(parent);
    uint32_t childDontCollide = getSubSystemDontCollideWith(child);
    uint32_t parentDontCollide = getSubSystemDontCollideWith(parent);
    uint32_t childLayer = getLayer(child);
    uint32_t parentLayer = getLayer(parent);

    if (childSubSystemId == 0)
        childSubSystemId = subSystemId++;
    if (parentSubSystemId == 0)
        parentSubSystemId = subSystemId++;
    if (childDontCollide == 0)
        childDontCollide = parentSubSystemId;
    else
        parentDontCollide = childSubSystemId;

    childCollisionFilterInfo = calcFilterInfo(childLayer, groupFilterSystemGroup, childSubSystemId, childDontCollide);
    parentCollisionFilterInfoB = calcFilterInfo(parentLayer, groupFilterSystemGroup, parentSubSystemId, parentDontCollide);
}

// @f4 0x1414df520  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hknpMotionProperties {
namespace hkTrait { template <int B> struct TraitBool {}; }

struct hknpMotionPropertiesId { enum Preset { PRESET_DEFAULT = 0, PRESET_CUSTOM = 1 }; };


struct hkArrayUtil
{
    template <typename T> static void construct(T* t, int n, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1414df520
template <typename T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<0> formal)
{
    (void)formal;
    intptr_t count = n;
    if (n > 0)
    {
        do
        {
            if (t)
            {
                t->m_isExclusive = 0;
                t->setPreset(hknpMotionPropertiesId::PRESET_CUSTOM, 9.81f, 1.0f);
            }
            ++t;
        } while (--count != 0);
    }
}

template void hkArrayUtil::construct<hknpMotionProperties>(hknpMotionProperties*, int, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_construct_hknpMotionProperties

// @f4 0x1414df610  Havok/common/base/container/array/hkArrayUtil.inl:52
void hknpMaterial_ctor_2(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray_hknpMaterial(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hknpMaterial_ctor_2(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x50;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}

// @f4 0x1414df830  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x1414df830
template<typename T>
T* hkAllocateStack(int n, const char* what);

template<>
int* hkAllocateStack<int>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(int) + 127) & 0xffffff80;
    return (int*)allocator->blockAlloc(numBytes);
}
}   // namespace ns_hkAllocateStack_int

// @f4 0x1414df880  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpConstraintIdDiscriminant {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};



typedef hkHandle<uint32_t, 2147483647u, hknpConstraintIdDiscriminant> ConstraintId;

// src: PC_PDB_2019 0x1414df880
template <typename T>
T* hkAllocateStack(int n, const char* what);

template <>
ConstraintId* hkAllocateStack<ConstraintId>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(ConstraintId) + 127) & 0xffffff80;
    return (ConstraintId*)allocator->blockAlloc(numBytes);
}
}   // namespace ns_hkAllocateStack_hknpConstraintIdDiscriminant

// @f4 0x1414df8d0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x1414df8d0
void hkDeallocateStack_int(int* ptr, int n)
{
    int numBytes = (n * 4 + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && (reinterpret_cast<uint8_t*>(ptr) + alignedBytes) == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_int

// @f4 0x1414df940  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpConstraintIdDiscriminant {
extern "C" DWORD hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x1414df940
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>*, int);
}   // namespace ns_hkDeallocateStack_hknpConstraintIdDiscriminant

// @f4 0x1414e0040  Havok/common/base/container/bitfield/hkBitField.h:469
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitField_ctor_int {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufAlloc is slot 3)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    // Takes a buffer without checks.  src: reasoned
    HK_FORCE_INLINE void _setDataUnchecked(T* ptr, int size, int capacityAndFlags)
    {
        m_data = ptr;
        m_size = size;
        m_capacityAndFlags = capacityAndFlags;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    // Makes an array of n elements.  src: reasoned
    HK_FORCE_INLINE explicit hkArray(int capacity)
    {
        const int n = capacity;
        T* p = 0;
        if (n) {
            int numBytes = n * (int)sizeof(T);
            p = static_cast<T*>(Allocator::get().bufAlloc(numBytes));
            capacity = numBytes / (int)sizeof(T);
        }
        this->_setDataUnchecked(p, n, capacity ? capacity : hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
    }
    // Copies n elements.  src: reasoned
    static HK_FORCE_INLINE void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            *dst++ = *src++;
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        this->m_size = n;
    }
};

// The words of a bit field and its bit count.  src: PC_PDB_2019 (class name)
template <class ArrayType>
class hkBitFieldStorage {
public:
    static HK_FORCE_INLINE int getNumWords(int numBits) { return (numBits + 31) >> 5; }

    HK_FORCE_INLINE explicit hkBitFieldStorage(int numBits)
        : m_words(getNumWords(numBits)), m_numBits(numBits)
    {
        m_words.setSize(getNumWords(numBits));
    }

    ArrayType m_words;
    int m_numBits;
};

// The operations of a bit field over its storage.  src: PC_PDB_2019 (class name)
template <class Storage>
class hkBitFieldBase {
public:
    HK_FORCE_INLINE explicit hkBitFieldBase(int numBits) : m_storage(numBits) {}

    // Sets every bit to the value.  src: reasoned
    HK_FORCE_INLINE void assignAll(int value)
    {
        const int last = m_storage.m_words.getSize() - 1;
        if (last >= 0) {
            unsigned int* words = m_storage.m_words.m_data;
            const unsigned int fill = (unsigned int)(-value);
            for (unsigned int i = 0; i <= (unsigned int)last; i++) {
                words[i] = fill;
            }
        }
    }

    Storage m_storage;
};

// The value every bit of a new bit field starts with.  src: PC_PDB_2019 (struct name)
struct hkBitFieldValue {
    // src: reasoned
    enum Initialized { ZERO = 0, ONE = 1 };
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(int numBits, hkBitFieldValue::Initialized initialValue);
};

// Makes a field of numBits bits, all set to the value.
// src: PC_PDB_2019 0x1414e0040
hkBitField::hkBitField(int numBits, hkBitFieldValue::Initialized initialValue)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(numBits)
{
    assignAll(initialValue);
}
}   // namespace ns_hkBitField_ctor_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414e0130  Havok/physics/physics/dynamics/motion/hknpMotionProperties.inl:12
namespace ns_hknpMotionProperties_ctor_hknpMotionPropertiesId {
struct hknpMotionProperties;

struct hknpMotionProperties
{
    int m0; // +0x0
};

void hknpMotionProperties_setPreset(hknpMotionProperties*, void*, float, float);

void* hknpMotionProperties_ctor_hknpMotionPropertiesId(hknpMotionProperties* apArg1, void* preset)
{
    apArg1->m0 = 0;
    hknpMotionProperties_setPreset(apArg1, preset, 9.81f, 1.0f);
    return apArg1;
}
}   // namespace ns_hknpMotionProperties_ctor_hknpMotionPropertiesId

// @f4 0x1414e0170  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_2147483647_hknpConstraintIdDiscriminant {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hknpConstraintIdDiscriminant(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414e01d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1414e01d0
template hkArray<hknpMaterialId, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_dtor

// @f4 0x1414e0230  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e0230)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_dtor

// @f4 0x1414e0290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_dtor {

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMotionPropertiesId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e0290
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_dtor

// @f4 0x1414e04b0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor

// @f4 0x1414e0510  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpWorld_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpWorld_dtor

// @f4 0x1414e0570  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.h:125
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpPhysicsSystem_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1414e05c0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_operator_assign {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: PC_PDB_2019 hknpMotionCinfo, Mathisto layout drop edec9b8
struct hknpMotionCinfo
{
    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};
// src: reasoned entry-point name for PC_PDB_2019 0x1414e05c0, hkArray<hknpMotionCinfo>::operator=
// The shared inline assignment supplies the complete runtime operation.
hkArray<hknpMotionCinfo>& CopyMotionConfigurations(hkArray<hknpMotionCinfo>& destination, const hkArray<hknpMotionCinfo>& a)
{
    destination = a;
    return destination;
}

}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e0a90  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

class hknpMotionProperties { __m128 m_data[4]; };
typedef hkArray<hknpMotionProperties,hkContainerHeapAllocator> Arr;

// src: PC_PDB_2019 0x1414e0a90
Arr& hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign(Arr* self, Arr const& a) { *self = a; return *self; }
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_operator_assign
#pragma pop_macro("s_alloc")

// @f4 0x1414e0ba0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hknpPhysicsSystem {
// hkRefPtr<hkpConstraintData>::operator=  // src: PDB 1.10.155 0x1414e0ba0

static short AtomicIncrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue + 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}

static short AtomicDecrement16(short* value)
{
    long* pair = reinterpret_cast<long*>(value);
    long oldValue;
    long newValue;
    do
    {
        oldValue = *pair;
        newValue = (oldValue & 0xFFFF0000L) | ((oldValue - 1) & 0xFFFFL);
    } while (_InterlockedCompareExchange(pair, newValue, oldValue) != oldValue);
    return static_cast<short>(newValue);
}


struct hkpConstraintData : hkReferencedObject
{
};

void hkRefPtr_hkpConstraintData_operator_assign(hkpConstraintData** self, hkpConstraintData* const* rp)
{
    if (*rp)
    {
        (*rp)->addReference();
    }
    if (*self)
    {
        (*self)->removeReference();
    }
    *self = *rp;
}
}   // namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hknpPhysicsSystem

// @f4 0x1414e0c40  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hknpPhysicsSystem_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev



template <class T>
class hkRefPtr
{
public:
    void operator=(T* e);
    T* m_pntr;
};

// src: PC_PDB_2019 0x1414e0c40
template <>
void hkRefPtr<hkpConstraintData>::operator=(hkpConstraintData* e)
{
    if (e != 0)
    {
        e->addReference();
    }
    if (m_pntr != 0)
    {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkpConstraintData_operator_assign_hknpPhysicsSystem_2

// @f4 0x1414e0e40
namespace ns_hknpPhysicsSystem_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpPhysicsSystem_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpPhysicsSystem_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPhysicsSystem_scalar_deleting_dtor

// @f4 0x1414e0ea0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_2147483647_hknpConstraintIdDiscriminant {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hknpConstraintIdDiscriminant {};
template <class T, T INVALID, class D> struct hkHandle { T m_value; };
typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e0ea0
template <>
void hkArrayBase<hknpConstraintId>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(hknpConstraintId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414e0f00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMaterialId_clearAndDeallocate {


template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e0f00
template <>
void hkArrayBase<hknpMaterialId>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpMaterialId));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hknpMaterialId_clearAndDeallocate

// @f4 0x1414e0f60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotionId_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1414e0f60)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpMotionId_clearAndDeallocate

// @f4 0x1414e0fc0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotionPropertiesId_clearAndDeallocate {
// src: PC_PDB_2019 0x1414e0fc0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1414e0fc0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hknpMotionPropertiesId_clearAndDeallocate

// @f4 0x1414e1020  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpConstraintCinfo_expandOne {
// Grow a hkArrayBase by one element and hand back a reference to the new slot. The storage is
// widened first, through the caller's allocator, when the element count has reached the capacity
// stored in the low 30 bits of the capacity-and-flags word. The fresh slot is cleared through the
// members that carry a zero-initialisation convention; the plain integer members keep whatever the
// allocator returned. The count is published as the slot is handed out, so the caller sees the
// array as one element longer than it was.
// src: PC_PDB_2019 0x1414e1020



class hkpConstraintData;

template<class T>
class hkRefPtr {
public:
    T* m_pRef;
};

template<class TEnum, class TStorage>
class hkFlags {
public:
    TStorage m_flags;
};

template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hknpConstraintCinfo {
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkFlags<int, unsigned char> m_flags;
};

extern "C" hknpConstraintCinfo& hkArrayBase_hknpConstraintCinfo_expandOne(hkArrayBase<hknpConstraintCinfo>* pArray, hkMemoryAllocator& alloc) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(alloc, pArray, 24);
    }

    hknpConstraintCinfo* pItem = &pArray->m_data[pArray->m_size];
    if (pItem) {
        pItem->m_constraintData.m_pRef = NULL;
        pItem->m_flags.m_flags = 0;
    }

    return pArray->m_data[pArray->m_size++];
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_expandOne

// @f4 0x1414e1090  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpMotionProperties_expandOne {
struct hknpMotionPropertiesId { enum Preset { PRESET_0, PRESET_1 }; };

extern const float real_3f800000;
extern const float real_411cf5c3;

class hknpMotionProperties {
public:
    hknpMotionProperties() throw() { float t = real_3f800000; float g = real_411cf5c3; m_isExclusive = 0; setPreset(hknpMotionPropertiesId::PRESET_1, g, t); }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    void setPreset(hknpMotionPropertiesId::Preset preset, float a, float b) throw();
    unsigned int m_isExclusive;
    char pad[60];
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


template <typename T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e1090
template <>
hknpMotionProperties& hkArrayBase<hknpMotionProperties>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    new (m_data + m_size) hknpMotionProperties();
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_expandOne

// @f4 0x1414e1100  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMaterialId_pushBack {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}


// src: PC_PDB_2019 0x1414e1100
template <>
void hkArrayBase<hknpMaterialId>::_pushBack(hkMemoryAllocator& alloc, hknpMaterialId const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hknpMaterialId)));
    hkArrayUtil::constructWithCopy<hknpMaterialId>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpMaterialId_pushBack

// @f4 0x1414e1150  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMotionCinfo_pushBack {
struct QwordArray;

struct hknpMotionCinfo
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
};

struct EntryArray
{
    hknpMotionCinfo* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hknpMotionCinfo_pushBack(EntryArray* array, void* alloc, const hknpMotionCinfo* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x70);

    hknpMotionCinfo* slot = array->data + array->size;
    if (slot != 0)
        *slot = *t;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_pushBack

// @f4 0x1414e11e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMotionId_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace ns_hkArrayBase_hknpMotionId_pushBack

// @f4 0x1414e1240  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMotionPropertiesId_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)



namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace ns_hkArrayBase_hknpMotionPropertiesId_pushBack

// @f4 0x1414e12a0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hknpMotionProperties_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpMotionProperties {
public:
    hknpMotionProperties();
    unsigned m_isExclusive;
    unsigned m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    hkVector4f m_maxLinearSpeedEtc;
    hkVector4f m_linearDampingEtc;
    hkVector4f m_deactivation;
};

// src: PC_PDB_2019 0x1414e12a0
template <>
void hkArrayBase<hknpMotionProperties>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionProperties& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpMotionProperties));
    ::new (static_cast<void*>(m_data + m_size)) hknpMotionProperties(t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_pushBack

// @f4 0x1414e1310  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hknpConstraintIdDiscriminant {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_reserve_hknpConstraintIdDiscriminant(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpConstraintIdDiscriminant

// @f4 0x1414e1360  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMaterialId_reserve {
// Havok result of an array operation.
struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResultEnum m_enum;
};



// Havok array storage: data pointer, element count, and (capacity | flags).
template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Reserves raw storage through the array utility; alignment is passed on the stack.
void hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* alloc, void** data, int n, int alignment);

hkResult* hkArrayBase_hknpMaterialId_reserve(hkArrayBase<hknpMaterialId>* array, hkResult* result, hkMemoryAllocator* alloc, int n)
{
    int capacity = array->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int doubled = capacity + capacity;
        if (n < doubled)
            n = doubled;

        hkArrayUtil_reserve(result, alloc, (void**)&array->m_data, n, 2);
    }
    else
    {
        result->m_enum = hkResult::HK_SUCCESS;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hknpMaterialId_reserve

// @f4 0x1414e13b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMotionCinfo_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hknpMotionCinfo_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_reserve

// @f4 0x1414e1400  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMotionId_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hknpMotionId_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpMotionId_reserve

// @f4 0x1414e1450  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMaterial_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hknpMaterial_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x50);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpMaterial_reserve

// @f4 0x1414e14a0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMotionProperties_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14a0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_reserve

// @f4 0x1414e14f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpBodyId_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e14f0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpBodyId_setSize

// @f4 0x1414e1550  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpMaterialId_setSize {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1414e1550 (void hkArrayBase<struct hknpMaterialId>::_setSize(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)




struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

template void hkArrayBase<hknpMaterialId>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hknpMaterialId_setSize

// @f4 0x1414e15b0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpMotionId_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414e15b0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpMotionId_setSize

// @f4 0x1414e1750  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_2147483647_hknpConstraintIdDiscriminant {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PC_PDB_2019 0x1414e1750
template <>
void hkArray<hknpConstraintId, hkContainerHeapAllocator>::clearAndDeallocate()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(hknpConstraintId));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_2147483647_hknpConstraintIdDiscriminant

// @f4 0x1414e17b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1414e17b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMaterialId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e17b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMaterialId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1414e1810  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1414e1810)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1414e1870  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpMotionPropertiesId {
// src: PC_PDB_2019 0x1414e1870
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class hknpMotionPropertiesId;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1414e1870
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpMotionPropertiesId

// @f4 0x1414e18d0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hknpMotionCinfo_copy {
template <typename T>
class hkArrayBase {
public:
    static void __cdecl copy(T* dst, const T* src, int32_t n);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    __forceinline hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e18d0
template <>
void __cdecl hkArrayBase<hknpMotionCinfo>::copy(hknpMotionCinfo* dst, const hknpMotionCinfo* src, int32_t n)
{
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_copy

// @f4 0x1414e1d10  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hknpMotionCinfo_copyFromArray {



namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct __declspec(align(16)) hknpMotionCinfo {
    uint16_t m_motionPropertiesId;
    uint8_t m_enableDeactivation;
    uint32_t m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    __m128 m_inverseInertiaLocal;
    __m128 m_centerOfMassWorld;
    __m128 m_orientation;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;

    hknpMotionCinfo& operator=(const hknpMotionCinfo& r)
    {
        m_motionPropertiesId = r.m_motionPropertiesId;
        m_enableDeactivation = r.m_enableDeactivation;
        m_inverseMass = r.m_inverseMass;
        m_massFactor = r.m_massFactor;
        m_maxLinearAccelerationDistancePerStep = r.m_maxLinearAccelerationDistancePerStep;
        m_maxRotationToPreventTunneling = r.m_maxRotationToPreventTunneling;
        m_inverseInertiaLocal = r.m_inverseInertiaLocal;
        m_centerOfMassWorld = r.m_centerOfMassWorld;
        m_orientation = r.m_orientation;
        m_linearVelocity = r.m_linearVelocity;
        m_angularVelocity = r.m_angularVelocity;
        return *this;
    }
};

// src: PC_PDB_2019 0x1414e1d10
template <>
hkArrayBase<hknpMotionCinfo>&
hkArrayBase<hknpMotionCinfo>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hknpMotionCinfo>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hknpMotionCinfo));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hknpMotionCinfo_copyFromArray

// @f4 0x1414e21d0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hknpMotionProperties_copyFromArray {

namespace hkTrait {
template <bool B>
struct TraitBool {
};
}

class hkVector4f {
public:
    __m128 m_quad;
};

struct hknpMotionProperties {
    hkVector4f m_data[4];
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    static void constructWithCopy(T* dst, int n, const T* src) {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<false>);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1414e21d0
template <>
hkArrayBase<hknpMotionProperties>& hkArrayBase<hknpMotionProperties>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hknpMotionProperties>& a, hkTrait::TraitBool<false>) {
    int oldSize = m_size;
    int newSize = a.m_size;
    int copiedSize = newSize > oldSize ? oldSize : newSize;
    reserve(alloc, newSize);
    copy(m_data, a.m_data, copiedSize);
    constructWithCopy(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hknpMotionProperties_copyFromArray

// @f4 0x1414e22e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkpConstraintData;


class hknpConstraintCinfo
{
public:
    hknpConstraintCinfo() : m_flags(0) {}

    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId                  m_bodyIdA;
    hknpBodyId                  m_bodyIdB;
    unsigned char               m_flags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414e22e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hknpConstraintCinfo& hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_expandOne

// @f4 0x1414e2350  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_expandOne {
struct QwordArray;

struct hknpMotionProperties
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct EntryArray
{
    hknpMotionProperties* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern float real_3f800000;
extern float real_411cf5c3;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);
void hknpMotionProperties_setPreset(hknpMotionProperties* entry, int flag, float gravity, float scale);

hknpMotionProperties* hkArray_hknpMotionProperties_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x40);

    hknpMotionProperties* entry = array->data + array->size;
    if (entry != 0)
    {
        float scale = real_3f800000;
        float gravity = real_411cf5c3;
        entry->unk00 = 0;
        hknpMotionProperties_setPreset(entry, hknpMotionPropertiesId::PRESET_DYNAMIC, gravity, scale);
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_expandOne

// @f4 0x1414e2660  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_pushBack {
// src: PC_PDB_2019 0x1414e2660
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

template<>
void hkArray<hknpMaterialId, hkContainerTempAllocator>::pushBack(const hknpMaterialId& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hknpMaterialId));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_pushBack

// @f4 0x1414e26c0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_pushBack {
struct QwordArray;

struct hknpMotionCinfo
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
};

struct EntryArray
{
    hknpMotionCinfo* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_hknpMotionCinfo_hkContainerHeapAllocator_pushBack(EntryArray* array, const hknpMotionCinfo* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x70);

    hknpMotionCinfo* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    ++array->size;
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_pushBack

// @f4 0x1414e2750  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::pushBack(const hknpMotionId& e);
}   // namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_pushBack

// @f4 0x1414e27b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::pushBack(const hknpMotionPropertiesId& e);
}   // namespace ns_hkArray_hknpMotionPropertiesId_hkContainerTempAllocator_pushBack

// @f4 0x1414e2810  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

__declspec(align(16)) class hknpMotionProperties
{
public:
    unsigned char m_data[64];
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x1414e2810
template <>
void hkArray<hknpMotionProperties, hkContainerHeapAllocator>::pushBack(const hknpMotionProperties& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hknpMotionProperties));
    }
    new (m_data + m_size) hknpMotionProperties(e);
    ++m_size;
}
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_pushBack

// @f4 0x1414e29f0  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hknpConstraintCinfo_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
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

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e29f0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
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








class hknpConstraintCinfo
{
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId                  m_bodyIdA;
    hknpBodyId                  m_bodyIdB;
    unsigned char               m_flags;
};

template void hkArrayBase<hknpConstraintCinfo>::removeAt(int index);
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_removeAt

// @f4 0x1414e2ab0  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hknpMaterial_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;






struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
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

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414e2ab0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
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

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};




class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};


template void hkArrayBase<hknpMaterial>::removeAt(int index);
}   // namespace ns_hkArrayBase_hknpMaterial_removeAt

// @f4 0x1414e2b80  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hknpConstraintIdDiscriminant {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArray_reserve_hknpConstraintIdDiscriminant(LocalHashTable* table, LocalHashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpConstraintIdDiscriminant

// @f4 0x1414e2be0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414e2be0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_setSize

// @f4 0x1414e2c40  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_setSize {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2c40 (void hkArray<struct hknpMaterialId,struct hkContainerTempAllocator>::setSize(int)); 0x1414d7140 (hkArrayUtil::_reserve)


class hkMemoryAllocator;



struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    m_size = n;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void setSize(int n);
};

template <typename T, typename Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    hkArrayBase<T>::_setSize(AllocatorType().get(this), size);
}

template void hkArray<hknpMaterialId, hkContainerTempAllocator>::setSize(int n);
}   // namespace ns_hkArray_hknpMaterialId_hkContainerTempAllocator_setSize

// @f4 0x1414e2ca0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1414e2ca0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hknpMotionId_hkContainerTempAllocator_setSize
