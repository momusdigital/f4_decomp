// Functions of Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include "types/hclStandardLinkConstraintSet.h"
#include "types/hclStandardLinkConstraintSetMx.h"

// @f4 0x141ebcdc0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:40
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hclOperator_vftable[];
extern unsigned char hclSimulateOperator_vftable[];
void hkStringPtr_ctor_char(void*, int);
void hkStringPtr_operator_assign_char(void*, const char*);

void* hclSimulateOperator_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hclOperator_vftable;
    hkStringPtr_ctor_char(&apArg1->m10, 0);
    apArg1->m18 = 1;
    apArg1->m24 = 1;
    (&apArg1->m28)[0] = 2;
    apArg1->m0 = hclSimulateOperator_vftable;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    hkStringPtr_operator_assign_char(&apArg1->m10, "Simulate");
    return apArg1;
}

// @f4 0x141ebd500  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:677
class hclSimulateOperator;

unsigned int hclSimulateOperator_spuElfsSupported(const hclSimulateOperator*)
{
    return 1u;
}

// @f4 0x141ebd510  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:683
namespace ns_hclSimulateOperator_spuSupported {
extern "C" uint8_t HK_flyingcolors_cloth_hclSimulateOperatorCpu;

extern "C" void hclProcessFlyingColors(uint8_t* flag);

struct hclSimClothInstance;

struct BoolResult {
    ~BoolResult() {}
    uint8_t value;
};

struct Info {
    uint8_t unk00[0x10];
    int32_t type;
    uint8_t unk14[4];
    uint16_t size;
};

struct hclCollidable {
    uint8_t unk00[0x88];
    Info* m_shape;
};

static inline bool isOverLimit(const Info* info)
{
    return info->type == 5 && info->size > 0x20;
}

struct hclConstraintSet {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createInstanceData();
    virtual BoolResult spuSupported(const hclSimClothInstance* item);
};

struct hclSimClothData {
    uint8_t unk00[0xb8];
    hclConstraintSet** m_staticConstraintSets_m_data;
    int32_t m_staticConstraintSets_m_size;
};

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* m_simClothData;
    uint8_t deleteThisReferencedObject[8];
    int32_t m_particlePositions_m_size;
    uint8_t unk24[0xac];
    hclCollidable** m_instanceCollidables_m_data;
    int32_t m_instanceCollidables_m_size;
    hclCollidable** m_worldCollidables_m_data;
    int32_t m_worldCollidables_m_size;
};

struct hclClothInstance {
    uint8_t unk00[0x20];
    hclSimClothInstance** m_simClothInstances_m_data;
};

struct hclSimulateOperator {
    BoolResult hclSimulateOperator_spuSupported(const hclClothInstance* cloth) const;

    uint8_t unk00[0x20];
    int32_t m_simClothIndex;
    uint8_t unk24[0xc];
    const int32_t* m_constraintExecution_m_data;
    int32_t m_constraintExecution_m_size;
};

BoolResult hclSimulateOperator::hclSimulateOperator_spuSupported(const hclClothInstance* clothInstance) const
{
    BoolResult result;

    if (HK_flyingcolors_cloth_hclSimulateOperatorCpu == 0)
    {
        hclProcessFlyingColors(&HK_flyingcolors_cloth_hclSimulateOperatorCpu);
        if (HK_flyingcolors_cloth_hclSimulateOperatorCpu == 0)
        {
            result.value = 0;
            return result;
        }
    }

    hclSimClothInstance* item = clothInstance->m_simClothInstances_m_data[m_simClothIndex];
    if (item->m_particlePositions_m_size > 0x400)
    {
        result.value = 0;
        return result;
    }

    for (int32_t i = 0; i < item->m_instanceCollidables_m_size; ++i)
    {
        if (isOverLimit(item->m_instanceCollidables_m_data[i]->m_shape))
        {
            result.value = 0;
            return result;
        }
    }

    for (int32_t i = 0; i < item->m_worldCollidables_m_size; ++i)
    {
        if (isOverLimit(item->m_worldCollidables_m_data[i]->m_shape))
        {
            result.value = 0;
            return result;
        }
    }

    if (m_constraintExecution_m_size > 0)
    {
        for (int32_t i = 0; i < m_constraintExecution_m_size; ++i)
        {
            int32_t index = m_constraintExecution_m_data[i];
            if (index < 0)
                continue;
            hclConstraintSet* element = item->m_simClothData->m_staticConstraintSets_m_data[index];
            if (element->spuSupported(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }
    else
    {
        for (int32_t i = 0; i < item->m_simClothData->m_staticConstraintSets_m_size; ++i)
        {
            hclConstraintSet* element = item->m_simClothData->m_staticConstraintSets_m_data[i];
            if (element->spuSupported(item).value == 0)
            {
                result.value = 0;
                return result;
            }
        }
    }

    result.value = 1;
    return result;
}
}   // namespace ns_hclSimulateOperator_spuSupported

// @f4 0x141ebd6c0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:764
namespace ns_hclSimulateOperator_getBufferUsage {
class hclBufferUsageTracker;

class hclConstraintSet
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void createInstanceData();
	virtual void spuSupported();
	virtual void spuElfsSupported();
	virtual void updateBufferUsage(hclBufferUsageTracker& a_tracker);  // 38
};

template <class T>
struct hkArray
{
	T*      m_data;      // 00
	int32_t m_size;      // 08
	int32_t m_capacity;  // 0C
};

class hclSimClothData  // src: RTTI
{
public:
	uint8_t                       unk00[0xB8];
	hkArray<hclConstraintSet*> m_operators;  // B8
};

class hclClothData  // src: RTTI
{
public:
	uint8_t                   unk00[0x18];
	hkArray<hclSimClothData*> m_simClothDatas;  // 18
};

class hclBufferUsageTracker  // src: RTTI
{
public:
	const hclClothData* getClothData() const;
};

class hclSimulateOperator
{
public:
	void hclSimulateOperator_getBufferUsage(hclBufferUsageTracker& a_tracker);

	uint8_t          unk00[0x20];
	int32_t          m_simClothIndex;     // 20
	uint8_t          unk24[0xC];
	hkArray<int32_t> m_operatorIndices;   // 30
};

void hclSimulateOperator::hclSimulateOperator_getBufferUsage(hclBufferUsageTracker& tracker)
{
	int32_t simIndex = m_simClothIndex;
	const hclSimClothData* simCloth = tracker.getClothData()->m_simClothDatas.m_data[simIndex];
	if (m_operatorIndices.m_size > 0) {
		for (int32_t i = 0; i < m_operatorIndices.m_size; ++i) {
			int32_t index = m_operatorIndices.m_data[i];
			if (index >= 0)
				simCloth->m_operators.m_data[index]->updateBufferUsage(tracker);
		}
	} else {
		for (int32_t i = 0; i < simCloth->m_operators.m_size; ++i)
			simCloth->m_operators.m_data[i]->updateBufferUsage(tracker);
	}
}
}   // namespace ns_hclSimulateOperator_getBufferUsage

// @f4 0x141ebd790  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:793
namespace ns_hclSimulateOperator_getTransformSetUsage {
class hclConstraintSet
{
public:
    virtual ~hclConstraintSet();
    virtual void Func01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createInstanceData();
    virtual void spuSupported();
    virtual void spuElfsSupported();
    virtual void getBufferUsage();
    virtual void Apply(void* target);
};

struct hclSimClothData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t m_simulationInfo_m_subSteps;
    uint16_t unk2C;
    bool m_simulationInfo_m_transferMotionEnabled;
    uint8_t unk2F;
    uint64_t m_name;
    uint64_t m_particleDatas_m_data;
    uint64_t unk40;
    uint64_t m_fixedParticles_m_data;
    uint64_t unk50;
    uint64_t m_triangleIndices_m_data;
    uint64_t unk60;
    uint64_t m_triangleFlips_m_data;
    uint64_t unk70;
    uint64_t unk78;
    int32_t m_collidableTransformMap_m_transformSetIndex;
    uint32_t unk84;
    int32_t* m_collidableTransformMap_m_transformIndices_m_data;
    int32_t m_collidableTransformMap_m_transformIndices_m_size;
    uint32_t m_collidableTransformMap_m_transformIndices_m_capacityAndFlags;
    uint64_t m_collidableTransformMap_m_offsets_m_data;
    uint64_t unkA0;
    uint64_t m_perInstanceCollidables_m_data;
    uint64_t unkB0;
    hclConstraintSet** m_staticConstraintSets_m_data;
    int32_t m_staticConstraintSets_m_size;
    uint32_t m_staticConstraintSets_m_capacityAndFlags;
    uint64_t m_antiPinchConstraintSets_m_data;
    uint64_t unkD0;
    uint64_t m_simClothPoses_m_data;
    uint64_t unkE0;
    uint64_t m_actions_m_data;
    uint64_t unkF0;
    uint64_t m_staticCollisionMasks_m_data;
    uint64_t unk100;
    uint64_t m_perParticlePinchDetectionEnabledFlags_m_data;
    uint64_t unk110;
    uint64_t m_collidablePinchingDatas_m_data;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    int32_t m_transferMotionData_m_transformSetIndex;
    int32_t m_transferMotionData_m_transformIndex;
};

struct hclClothData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name;
    hclSimClothData** m_simClothDatas_m_data;
};

struct hclSimulateOperator
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name;
    uint64_t unk18;
    int32_t m_simClothIndex;
    uint32_t m_subSteps;
    uint64_t unk28;
    int32_t* m_constraintExecution_m_data;
    int32_t m_constraintExecution_m_size;
};

hclClothData* hclTransformSetUsageTracker_getClothData(void* target);
void hclTransformSetUsageTracker_flagTransformRead(void* target, int32_t key, int32_t value, int32_t flags);

void hclSimulateOperator_getTransformSetUsage(const hclSimulateOperator* self, void* tracker)
{
    int32_t entryIndex = self->m_simClothIndex;
    hclSimClothData* entry = hclTransformSetUsageTracker_getClothData(tracker)->m_simClothDatas_m_data[entryIndex];
    int32_t i;
    if (self->m_constraintExecution_m_size > 0)
    {
        for (i = 0; i < self->m_constraintExecution_m_size; ++i)
        {
            int32_t index = self->m_constraintExecution_m_data[i];
            if (index >= 0)
                entry->m_staticConstraintSets_m_data[index]->Apply(tracker);
        }
    }
    else
    {
        for (i = 0; i < entry->m_staticConstraintSets_m_size; ++i)
            entry->m_staticConstraintSets_m_data[i]->Apply(tracker);
    }

    if (entry->m_collidableTransformMap_m_transformSetIndex > -1)
    {
        for (i = 0; i < entry->m_collidableTransformMap_m_transformIndices_m_size; ++i)
            hclTransformSetUsageTracker_flagTransformRead(tracker, entry->m_collidableTransformMap_m_transformSetIndex, entry->m_collidableTransformMap_m_transformIndices_m_data[i], 0);
    }

    if (entry->m_simulationInfo_m_transferMotionEnabled)
        hclTransformSetUsageTracker_flagTransformRead(tracker, entry->m_transferMotionData_m_transformSetIndex, entry->m_transferMotionData_m_transformIndex, 0);
}
}   // namespace ns_hclSimulateOperator_getTransformSetUsage

// @f4 0x141ebd8d0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:855
class hclSimulateOperator;

int hclSimulateOperator_getStepTempMemorySize(const hclSimulateOperator*)
{
    return 0;
}

// @f4 0x141ebd8e0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:886
class hclSimulateOperator;

int hclSimulateOperator_prepareStepTempMemory(const hclSimulateOperator*)
{
    return 0;
}

// @f4 0x141ebd8f0  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:922
namespace ns_hclSimulateOperator_getOperatorTempMemorySize {
struct hclSimClothData {
    uint8_t unk00[0x10];
    void* unk10;
};

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* m_simClothData;
};

struct hclClothInstance {
    uint8_t unk00[0x20];
    hclSimClothInstance** m_simClothInstances_m_data;
};

struct hclSimulateOperator {
    uint8_t unk00[0x20];
    int m_simClothIndex;
};

struct OverridableSimulationInfo {
    uint8_t unk00[0x1c];
    uint8_t flag;
};

struct Dims {
    uint8_t unk00[0x128];
    uint16_t a;
    uint16_t b;
};

OverridableSimulationInfo* hclSimClothInstance_getSimulationInfo(hclSimClothInstance* node);
bool hclSimClothInstance_isPinchDetectionRequired(hclSimClothInstance* node);

uint32_t hclSimulateOperator_getOperatorTempMemorySize(const hclSimulateOperator* owner, const hclClothInstance* clothInstance)
{
    hclSimClothInstance* node = clothInstance->m_simClothInstances_m_data[owner->m_simClothIndex];
    Dims* dims = (Dims*)node->m_simClothData;

    if (hclSimClothInstance_getSimulationInfo(node)->flag != 0 && hclSimClothInstance_isPinchDetectionRequired(node))
    {
        uint32_t count = (uint32_t)(uint16_t)(dims->b - dims->a) + 1;
        uint32_t a = (count * 3) << 4;
        uint32_t b = (count + 0xf) & 0xfffffff0;
        a = (a + 0x7f) & 0xffffff80;
        b = b * 3;
        return a + b;
    }
    return 0;
}
}   // namespace ns_hclSimulateOperator_getOperatorTempMemorySize

// @f4 0x141ebd970  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:946
namespace ns_hclSimulateOperator_prepareOperatorTempMemory {
class hclClothData;

struct hclSimClothData
{
    struct OverridableSimulationInfo
    {
        hkVector4f m_gravity;
        hkReal m_globalDampingPerSecond;
        hkReal m_collisionTolerance;
        hkUint32 m_subSteps;
        hkBool m_pinchDetectionEnabled;
        hkBool m_landscapeCollisionEnabled;
        hkBool m_transferMotionEnabled;
    };

    hkUint8 unk00[0x128];
    hkUint16 m_minPinchedParticleIndex;
    hkUint16 m_maxPinchedParticleIndex;
};

class hclSimClothInstance
{
public:
    const hclSimClothData::OverridableSimulationInfo& getSimulationInfo() const;
    bool isPinchDetectionRequired() const;

    hkUint8 unk00[0x10];
    const hclSimClothData* m_simClothData;
    hkUint8 unk18[0x170];
    hkVector4f* m_contactPoints;
    hkUint16* m_particleIndices;
    hkBool* m_contactEnabled;
    hkBool* m_particlePinched;
    hkInt8* m_contactPinchPriority;
};

class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    hkUint32 m_currentState;
    hkReal m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
};

class hclSimulateOperator : public hkReferencedObject
{
public:
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const;

    hkStringPtr m_name;
    hkUint32 m_operatorID;
    hkUint32 unk1C;
    hkUint32 m_simClothIndex;
    hkUint32 m_subSteps;
    int m_numberOfSolveIterations;
    hkArray<int, hkContainerHeapAllocator> m_constraintExecution;
    hkBool m_adaptConstraintStiffness;
};

// src: PC_PDB_2019 0x141ebd970
unsigned int hclSimulateOperator::_prepareOperatorTempMemory(const hclClothInstance* clothInstance, void* operatorBuffer) const
{
    hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances[m_simClothIndex];
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    if (!simClothInstance->getSimulationInfo().m_pinchDetectionEnabled || !simClothInstance->isPinchDetectionRequired())
    {
        return 0;
    }

    const hkPadSpu<hkUint32> numParticles(
        static_cast<hkUint16>(simClothData->m_maxPinchedParticleIndex - simClothData->m_minPinchedParticleIndex) + 1);
    simClothInstance->m_contactPoints = static_cast<hkVector4f*>(operatorBuffer);

    const hkUint32 contactPointsSize = HK_NEXT_MULTIPLE_OF(128, numParticles * 3 * sizeof(hkVector4f));
    const hkUint32 contactEnabledSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 particlePinchedSize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkBool));
    const hkUint32 contactPinchPrioritySize = HK_NEXT_MULTIPLE_OF(16, numParticles * sizeof(hkInt8));

    operatorBuffer = hkAddByteOffset(operatorBuffer, contactPointsSize);
    simClothInstance->m_contactEnabled = static_cast<hkBool*>(operatorBuffer);
    operatorBuffer = hkAddByteOffset(operatorBuffer, contactEnabledSize);
    simClothInstance->m_particlePinched = static_cast<hkBool*>(operatorBuffer);
    simClothInstance->m_contactPinchPriority = static_cast<hkInt8*>(hkAddByteOffset(operatorBuffer, particlePinchedSize));

    return contactPointsSize + contactEnabledSize + particlePinchedSize + contactPinchPrioritySize;
}
}   // namespace ns_hclSimulateOperator_prepareOperatorTempMemory

// @f4 0x141ebe610  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:322
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclSimulateOperator_updateNormalsCpu {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* m_commandAndMonitor;
		hkUint32 m_time0;
		hkUint32 m_time1;
	};
	bool memoryAvailable() const { return m_end < m_capacityMinus16; }
	void timerCommand(const char* name)
	{
		if (memoryAvailable())
		{
			TimerCommand* h = m_end;
			h->m_commandAndMonitor = name;
			h->m_time0 = (hkUint32)__rdtsc();
			m_end = h + 1;
		}
	}
	TimerCommand* m_start;
	TimerCommand* m_end;
	TimerCommand* m_capacity;
	TimerCommand* m_capacityMinus16;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

struct hclSimClothDataParticleData
{
	float m_mass;
	float m_invMass;
	float m_radius;
	float m_friction;
};

class hclSimClothData : public hkReferencedObject
{
public:
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t m_name_m_stringAndFlag;
	hkArray<hclSimClothDataParticleData> m_particleDatas;
	hkArray<hkUint16> m_fixedParticles;
	hkArray<hkUint16> m_triangleIndices;
	hkArray<hkUint8> m_triangleFlips;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkArray<hkVector4f> m_particleNormals;
};

class hclSimulateOperator
{
public:
	void _updateNormalsCpu(hclSimClothInstance* simClothInstance) const;
};

// src: PC_PDB_2019 0x141ebe610
void hclSimulateOperator::_updateNormalsCpu(hclSimClothInstance* simClothInstance) const
{
	hkMonitorStream__m_instance.getData()->timerCommand("TtUpdate Sim Normals");
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	hkVector4f* particlePositions = simClothInstance->m_particlePositions.begin();
	const int numParticles = simClothData->m_particleDatas.getSize();
	hkVector4f* particleNormals = simClothInstance->m_particleNormals.begin();
	const int numTriangles = simClothData->m_triangleIndices.getSize() / 3;
	hkString::memClear16(particleNormals, numParticles);
	const hkUint8* triangleFlips = simClothData->m_triangleFlips.begin();
	const hkUint16* triangleIndices = simClothData->m_triangleIndices.begin();
	const int numBlocks = numTriangles >> 3;
	for (int b = 0; b < numBlocks; b++)
	{
		hkVector4f four;
		four.setAll(4.0f);
		const hkUint16 a0 = triangleIndices[0];
		const hkUint16 b0 = triangleIndices[1];
		const hkUint16 c0 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a1 = triangleIndices[0];
		const hkUint16 b1 = triangleIndices[1];
		const hkUint16 c1 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a2 = triangleIndices[0];
		const hkUint16 b2 = triangleIndices[1];
		const hkUint16 c2 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a3 = triangleIndices[0];
		const hkUint16 b3 = triangleIndices[1];
		const hkUint16 c3 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a4 = triangleIndices[0];
		const hkUint16 b4 = triangleIndices[1];
		const hkUint16 c4 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a5 = triangleIndices[0];
		const hkUint16 b5 = triangleIndices[1];
		const hkUint16 c5 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a6 = triangleIndices[0];
		const hkUint16 b6 = triangleIndices[1];
		const hkUint16 c6 = triangleIndices[2];
		triangleIndices += 3;
		const hkUint16 a7 = triangleIndices[0];
		const hkUint16 b7 = triangleIndices[1];
		const hkUint16 c7 = triangleIndices[2];
		triangleIndices += 3;
		const hkVector4f& pA0 = particlePositions[a0];
		const hkVector4f& pA1 = particlePositions[a1];
		const hkVector4f& pA2 = particlePositions[a2];
		const hkVector4f& pA3 = particlePositions[a3];
		const hkVector4f& pA4 = particlePositions[a4];
		const hkVector4f& pA5 = particlePositions[a5];
		const hkVector4f& pA6 = particlePositions[a6];
		const hkVector4f& pA7 = particlePositions[a7];
		hkVector4f e10; e10.setSub(particlePositions[b0], pA0);
		hkVector4f e11; e11.setSub(particlePositions[b1], pA1);
		hkVector4f e12; e12.setSub(particlePositions[b2], pA2);
		hkVector4f e13; e13.setSub(particlePositions[b3], pA3);
		hkVector4f e14; e14.setSub(particlePositions[b4], pA4);
		hkVector4f e15; e15.setSub(particlePositions[b5], pA5);
		hkVector4f e16; e16.setSub(particlePositions[b6], pA6);
		hkVector4f e17; e17.setSub(particlePositions[b7], pA7);
		hkVector4f e20; e20.setSub(particlePositions[c0], pA0);
		hkVector4f e21; e21.setSub(particlePositions[c1], pA1);
		hkVector4f e22; e22.setSub(particlePositions[c2], pA2);
		hkVector4f e23; e23.setSub(particlePositions[c3], pA3);
		hkVector4f e24; e24.setSub(particlePositions[c4], pA4);
		hkVector4f e25; e25.setSub(particlePositions[c5], pA5);
		hkVector4f e26; e26.setSub(particlePositions[c6], pA6);
		hkVector4f e27; e27.setSub(particlePositions[c7], pA7);
		hkVector4f n0; n0.setCross(e10, e20);
		hkVector4f n1; n1.setCross(e11, e21);
		hkVector4f n2; n2.setCross(e12, e22);
		hkVector4f n3; n3.setCross(e13, e23);
		hkVector4f n4; n4.setCross(e14, e24);
		hkVector4f n5; n5.setCross(e15, e25);
		hkVector4f n6; n6.setCross(e16, e26);
		hkVector4f n7; n7.setCross(e17, e27);
		const hkUint8 flips = *triangleFlips;
		const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
		hkVector4f s0; s0.setAll(hkFloat32((flips >> 7) & 1)); s0.mul(four); s0.setSub(one, s0); n0.mul(s0);
		hkVector4f s1; s1.setAll(hkFloat32((flips >> 6) & 1)); s1.mul(four); s1.setSub(one, s1); n1.mul(s1);
		hkVector4f s2; s2.setAll(hkFloat32((flips >> 5) & 1)); s2.mul(four); s2.setSub(one, s2); n2.mul(s2);
		hkVector4f s3; s3.setAll(hkFloat32((flips >> 4) & 1)); s3.mul(four); s3.setSub(one, s3); n3.mul(s3);
		hkVector4f s4; s4.setAll(hkFloat32((flips >> 3) & 1)); s4.mul(four); s4.setSub(one, s4); n4.mul(s4);
		hkVector4f s5; s5.setAll(hkFloat32((flips >> 2) & 1)); s5.mul(four); s5.setSub(one, s5); n5.mul(s5);
		hkVector4f s6; s6.setAll(hkFloat32((flips >> 1) & 1)); s6.mul(four); s6.setSub(one, s6); n6.mul(s6);
		hkVector4f s7; s7.setAll(hkFloat32(flips & 1)); s7.mul(four); s7.setSub(one, s7); n7.mul(s7);
		particleNormals[a0].add(n0);
		particleNormals[b0].add(n0);
		particleNormals[c0].add(n0);
		particleNormals[a1].add(n1);
		particleNormals[b1].add(n1);
		particleNormals[c1].add(n1);
		particleNormals[a2].add(n2);
		particleNormals[b2].add(n2);
		particleNormals[c2].add(n2);
		particleNormals[a3].add(n3);
		particleNormals[b3].add(n3);
		particleNormals[c3].add(n3);
		particleNormals[a4].add(n4);
		particleNormals[b4].add(n4);
		particleNormals[c4].add(n4);
		particleNormals[a5].add(n5);
		particleNormals[b5].add(n5);
		particleNormals[c5].add(n5);
		particleNormals[a6].add(n6);
		particleNormals[b6].add(n6);
		particleNormals[c6].add(n6);
		particleNormals[a7].add(n7);
		particleNormals[b7].add(n7);
		particleNormals[c7].add(n7);
		triangleFlips++;
	}
	const hkUint8 numLeft = hkUint8(numTriangles) % 8;
	for (hkUint8 i = 0; i < numLeft; i++)
	{
		const hkUint16 a = triangleIndices[0];
		const hkUint16 b = triangleIndices[1];
		const hkUint16 c = triangleIndices[2];
		triangleIndices += 3;
		const hkVector4f& pA = particlePositions[a];
		hkVector4f e1; e1.setSub(particlePositions[b], pA);
		hkVector4f e2; e2.setSub(particlePositions[c], pA);
		hkVector4f n; n.setCross(e1, e2);
		hkVector4f s; s.setAll(hkFloat32(hkUint8(*triangleFlips & hkUint8(1 << (7 - i))) >> (7 - i)));
		hkVector4f f4; f4.setAll(4.0f);
		s.mul(f4);
		s.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), s);
		n.mul(s);
		const hkVector4f& nr = simClothData ? n : n;
		hkVector4f& nA = particleNormals[a]; nA.setAdd(nr, nA);
		hkVector4f& nB = particleNormals[b]; nB.setAdd(nr, nB);
		particleNormals[c].add(nr);
	}
	hkVector4f* particleNormal = particleNormals;
	for (int i = 0; i < (numParticles >> 3); i++)
	{
		particleNormal[0].fastNormalize3();
		particleNormal[1].fastNormalize3();
		particleNormal[2].fastNormalize3();
		particleNormal[3].fastNormalize3();
		particleNormal[4].fastNormalize3();
		particleNormal[5].fastNormalize3();
		particleNormal[6].fastNormalize3();
		particleNormal[7].fastNormalize3();
		particleNormal += 8;
	}
	for (int i = 0; i < numParticles % 8; i++)
	{
		particleNormal->fastNormalize3();
		particleNormal++;
	}
	hkMonitorStream__m_instance.getData()->timerCommand("Et");
}
}   // namespace ns_hclSimulateOperator_updateNormalsCpu
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ebf660  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:110
namespace ns_hclSimulateOperator_releaseStuckParticlesCpu {
struct hkSimdFloat32
{
    __m128 m_quad;
};

struct hclConstraintSet
{
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const char* m_name;
    int m_type;
};

struct hclSimClothData
{
    uint64_t m_unk00[23];
    hclConstraintSet** m_constraintSets;
    int m_numConstraintSets;
    uint32_t m_unkC4[29];
    bool m_releaseStuckParticles;
    float m_stretchFactor;
};

class hclSimClothInstance
{
public:
    uint64_t m_vtable;
    uint64_t m_memSizeAndFlags;
    const hclSimClothData* m_simClothData;
};


extern void hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSet(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSet* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);
extern void hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSetMx(const hclSimClothInstance* simClothInstance, const hclStandardLinkConstraintSetMx* constraintSet, const hkSimdFloat32& stretchFactorSquared, hkVector4f* contactPlanes);

class hclSimulateOperator
{
public:
    void _releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const;
};

// src: PC_PDB_2019 0x141ebf660
void hclSimulateOperator::_releaseStuckParticlesCpu(hclSimClothInstance* simClothInstance, hkVector4f* contactPlanes) const
{
    if (simClothInstance->m_simClothData->m_releaseStuckParticles)
    {
        hkSimdFloat32 stretchFactorSquared;
        stretchFactorSquared.m_quad = _mm_set1_ps(simClothInstance->m_simClothData->m_stretchFactor);

        for (int i = 0; i < simClothInstance->m_simClothData->m_numConstraintSets; ++i)
        {
            const hclConstraintSet* constraintSet = simClothInstance->m_simClothData->m_constraintSets[i];
            switch (constraintSet->m_type)
            {
            case 1:
                hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSet(simClothInstance, (const hclStandardLinkConstraintSet*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            case 13:
                hclLandscapeUtil_releaseStuckParticles_hclStandardLinkConstraintSetMx(simClothInstance, (const hclStandardLinkConstraintSetMx*)constraintSet, stretchFactorSquared, contactPlanes);
                break;
            }
        }
    }
}
}   // namespace ns_hclSimulateOperator_releaseStuckParticlesCpu

// @f4 0x141ebf770  Havok/cloth/cloth/operator/updatevertexframes/hclnormalsflipper.inl:215
extern __declspec(align(16)) const hkInt32 xmm_40800000408000004080000040800000[4];

class hclNormalsFlipper {
public:
    static void flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                               hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7);
};

// src: PC_PDB_2019 0x141ebf770
void hclNormalsFlipper::flip_8_normals(hkUint8 byte_flip, hkVector4f& N0, hkVector4f& N1, hkVector4f& N2, hkVector4f& N3,
                                       hkVector4f& N4, hkVector4f& N5, hkVector4f& N6, hkVector4f& N7)
{
    const hkVector4f& one = hkVector4f::getConstant<HK_QUADREAL_1>();
    const hkQuadFloat32 twoQuad = *(__m128*)xmm_40800000408000004080000040800000;
    hkVector4f two; two.m_quad = twoQuad;

    hkVector4f f0; f0.setAll(hkFloat32(byte_flip >> 7));
    hkVector4f f1; f1.setAll(hkFloat32((byte_flip >> 6) & 1));
    hkVector4f f2; f2.setAll(hkFloat32((byte_flip >> 5) & 1));
    hkVector4f f3; f3.setAll(hkFloat32((byte_flip >> 4) & 1));
    hkVector4f f4; f4.setAll(hkFloat32((byte_flip >> 3) & 1));
    hkVector4f f5; f5.setAll(hkFloat32((byte_flip >> 2) & 1));
    hkVector4f f6; f6.setAll(hkFloat32((byte_flip >> 1) & 1));
    hkVector4f f7; f7.setAll(hkFloat32(byte_flip & 1));

    f0.mul(two); f0.setSub(one, f0);
    f1.mul(two); f1.setSub(one, f1);
    f2.mul(two); f2.setSub(one, f2);
    f3.mul(two); f3.setSub(one, f3);
    f4.mul(two); f4.setSub(one, f4);
    f5.mul(two); f5.setSub(one, f5);
    f6.mul(two); f6.setSub(one, f6);
    f7.mul(two); f7.setSub(one, f7);

    N0.mul(f0);
    N1.mul(f1);
    N2.mul(f2);
    N3.mul(f3);
    N4.mul(f4);
    N5.mul(f5);
    N6.mul(f6);
    N7.mul(f7);
}

// @f4 0x141ebfb20  Havok/cloth/internal/cloth/operator/simulate/hclSimulateOperatorCpu.cpp:562
namespace ns_mergeActiveActions {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

class hclAction
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void apply();
    virtual void getSpuDispatchId();
    virtual const bool* isActive(char* out);
};

template <typename T>
struct hkArray
{
    static void constructWithCopy(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        constructWithCopy(m_data + m_size, 1, &t);
        m_size++;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ebfb20
void _mergeActiveActions(hkArray<hclAction*>& actionsSource, hkArray<hclAction*>& actionsMerged)
{
    for (int i = 0; i < actionsSource.m_size; i++)
    {
        char tmp[8];
        if (*actionsSource.m_data[i]->isActive(tmp))
            actionsMerged.pushBack(actionsSource.m_data[i]);
    }
}
}   // namespace ns_mergeActiveActions

// @f4 0x141ebfbd0  Havok/common/internal/keycodecheck.cxx:176
// src: PC_PDB_2019 0x141ebfbd0

extern "C" {
    void hkErrorMessage(const char* message);
    hkLong hkGetSystemTime();
}

extern const char HK_CLOTH_KEYCODE[]; // the embedded keycode string
extern const char str_Product_hcl_Key_Code_is_invalid_or_is_fo[]; // the invalid-key message string
extern const char str_Product_hcl_Key_Code_has_expired_or_is_f[]; // the expired-key message string

// ours: reads one hexadecimal digit (inlined by the compiler at its call sites, as in the game)
static inline int hexDigit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    return -1;
}

// ours: finds a character in a string (inlined by the compiler at its call sites, as in the game)
static inline const char* findChar(const char* s, char c) {
    while (s && *s && *s != c) {
        ++s;
    }
    return s;
}

// ours: a 64-bit absolute value (inlined by the compiler at its call sites, as in the game)
static inline int64_t hkAbs64(int64_t v) {
    return v < 0 ? -v : v;
}

int hclProcessFlyingColors(hkBool& flyingColors) {
    const char* keycode = HK_CLOTH_KEYCODE;

    flyingColors = false;
    int result = 0;

    uint32_t rawVal;
    uint32_t clientHash;
    bool keyValid = false;

    if (keycode[0] == '0' && keycode[1] == 'x') {
        clientHash = 0xffffffffu;
        rawVal = 0xffffffffu;
        int digit = hexDigit(keycode[2]);
        const char* cursor = keycode + 3;
        while (digit >= 0) {
            rawVal = rawVal * 16 + digit;
            digit = hexDigit(*cursor++);
        }

        char sep = cursor[-1];
        if (sep == ':' || (sep == '-' && cursor[0] == '0' && cursor[1] == 'x')) {
            digit = hexDigit(cursor[2]);
            cursor += 3;
            while (digit >= 0) {
                clientHash = clientHash * 16 + digit;
                digit = hexDigit(*cursor++);
            }
            keyValid = (rawVal != 0 && clientHash != 0);
        }
    }

    if (!keyValid) {
        hkErrorMessage(str_Product_hcl_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    bool isEval = (static_cast<uint32_t>(rawVal) >> 31) & 1;

    const char* dot = findChar(keycode, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hcl_Key_Code_is_invalid_or_is_fo);
        return 1;
    }
    ++dot;
    dot = findChar(dot, '.');
    if (!dot) {
        hkErrorMessage(str_Product_hcl_Key_Code_is_invalid_or_is_fo);
        return 1;
    }

    const char* clientID = dot + 1;
    int expiryVal = static_cast<int>((static_cast<uint32_t>(rawVal) ^ 0x16d5ce4eu) & 0x7fffffffu);

    if (isEval) {
        int64_t currentTime = hkGetSystemTime() >> 8;
        int64_t timeRemaining = static_cast<int64_t>(expiryVal) - currentTime;
        if (currentTime < 0x50e0d5) {
            hkErrorMessage(str_Product_hcl_Key_Code_has_expired_or_is_f);
            return 2;
        }
        if (static_cast<int64_t>(expiryVal) < currentTime) {
            hkErrorMessage(str_Product_hcl_Key_Code_has_expired_or_is_f);
            return 2;
        }
        if (timeRemaining > 0 && timeRemaining < 3375) result = 3;
    }

    size_t dateOffset = 22;
    if (isEval) {
        dateOffset = 11;
    }
    int date[3] = { 0, 0, 0 };
    int64_t i = 0;
    int* cur = date;
    const char* dateStr = keycode + dateOffset;
    for (; i < 10; ++i) {
        if (dateStr[i] == '.') {
            break;
        }
        if (dateStr[i] == '-') {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + (dateStr[i] - '0');
    }

    date[0] -= 1970;

    int daysBeforeMonth[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] / 400 + date[0] * 365 - date[0] / 100 + date[0] / 4;
    int64_t totalDays = static_cast<int64_t>(days) + daysBeforeMonth[date[1] - 1] + (date[2] - 1);
    int64_t totalFromStr = (totalDays * 86400) >> 8;

    if (hkAbs64(totalFromStr - static_cast<int64_t>(expiryVal)) > 1012) {
        hkErrorMessage(str_Product_hcl_Key_Code_has_expired_or_is_f);
        return 2;
    }

    if (!isEval) {
        uint32_t total = 0;
        if (*clientID != '\0') {
            do {
                ++clientID;
                total = total * 23 + static_cast<int>(*clientID);
            } while (*clientID != '\0');
        }
        total ^= 0x16d5ce4eu;
        total &= 0x7fffffffu;
        if (static_cast<uint32_t>(clientHash) != total) {
            hkErrorMessage(str_Product_hcl_Key_Code_is_invalid_or_is_fo);
            return 1;
        }
    }

    flyingColors = true;
    return result;
}

// @f4 0x141ebffe0  Havok/common/internal/keycodecheck.cxx:365
// Does nothing (an empty override or callback).
void hclCheckKeycode()
{
}

// @f4 0x141ebfff0  Havok/common/base/math/functions/hkmathfuncs.h:89
// Returns the absolute value of a 64-bit integer.
int64_t hkMath_abs_int64(int64_t value)
{
    return value < 0 ? -value : value;
}

// @f4 0x141ec0000  Havok/common/base/memory/router/hkMemoryRouter.h:286
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread's memory router

void* hkMemoryRouter_easyAlloc(void* allocator, int size);

// Allocates `count` 0x90-byte blocks from the current thread's allocator (hkMemoryRouter_easyAlloc).
void* hkAllocate_hclCollidable(int count)
{
    char* router = static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_easyAlloc(*reinterpret_cast<void**>(router + 0x58), count * 0x90);
}

// @f4 0x141ec0030  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hclSimulateOperator_ParticleInterpolation {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct ParticleInterpolation { uint64_t d[4]; };

ParticleInterpolation* hkAllocateStack_hclSimulateOperator_ParticleInterpolation(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(ParticleInterpolation)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (ParticleInterpolation*)cur;
    }
    return (ParticleInterpolation*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hclSimulateOperator_ParticleInterpolation

// @f4 0x141ec0080  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hclSimulateOperator_ParticleInterpolation {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x20 bytes.  src: reasoned name
struct ParticleInterpolation {
    char data[0x20];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hclSimulateOperator_ParticleInterpolation(ParticleInterpolation* ptr, int n)
{
    int size = (n * (int)sizeof(ParticleInterpolation) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)ptr + aligned == heap->top && heap->base != (char*)ptr)
        heap->top = (char*)ptr;
    else
        hkLifoAllocator_slowBlockFree(heap, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hclSimulateOperator_ParticleInterpolation

// @f4 0x141ec0100  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hclSimulateOperator::ParticleInterpolation>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_ctor

// @f4 0x141ec0170  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hclSimulateOperator {
public:
    // class key unknown (no RTTI)
    struct ParticleInterpolation {
        uint8_t data[0x20];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hclSimulateOperator::ParticleInterpolation>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_hclSimulateOperator_ParticleInterpolation_dtor

// @f4 0x141ec0430  Havok/common/internal/keycodecheck.cxx:91
// Parses a "YYYY-MM-DD" date string (stopping at '.' or 10 characters) into a day count since 1970-01-01.
// src: PC_PDB_2019 0x141ec0430
__int64 getExpiryValueFromStr(const char* s)
{
    int date[3] = { 0, 0, 0 };
    int* cur = date;
    for (int64_t i = 0; i < 10; ++i)
    {
        if (s[i] == '.')
        {
            break;
        }
        if (s[i] == '-')
        {
            ++cur;
            ++i;
        }
        *cur = *cur * 10 + s[i] - '0';
    }

    date[0] -= 1970;
    int cumulative[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
    int days = date[0] * 365 + date[0] / 400 - date[0] / 100 + date[0] / 4;
    return static_cast<__int64>(days) + cumulative[date[1] - 1] + (date[2] - 1);
}
