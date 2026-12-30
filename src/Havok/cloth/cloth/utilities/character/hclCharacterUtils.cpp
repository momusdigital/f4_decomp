// Functions of Havok/cloth/cloth/utilities/character/hclCharacterUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/hclCollidable.h"
#include "havok_base.h"
#include "types/hclCharacterUtils.h"

// @f4 0x141dddfa0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:23
namespace ns_hclCharacterUtils_constructInstanceToDataCollidableMap {
// hclCharacterUtils_constructInstanceToDataCollidableMap: 199 bytes.
// Real name (PC_PDB_2019): hclCharacterUtils::constructInstanceToDataCollidableMap
// Declaration: static void hclCharacterUtils::constructInstanceToDataCollidableMap(hclClothInstance const* clothInstance, hkPointerMap<hclCollidable const*,hclCollidable const*,hkContainerHeapAllocator>& mapOut)
// Decorated: ?constructInstanceToDataCollidableMap@hclCharacterUtils@@SAXPEBVhclClothInstance@@AEAV?$hkPointerMap@PEBVhclCollidable@@PEBV1@UhkContainerHeapAllocator@@@@@Z
// Original source file: Havok/Cloth/Cloth/Utilities/Character/hclCharacterUtils.cpp
// Tag it: // src: PC_PDB_2019 0x141dddfa0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141dddfa0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
unsigned hkMapBase_insert_uint64(void* map, void* allocator, unsigned __int64 key, unsigned __int64 value);   // hkMapBase<uint64,uint64>::insert


template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclSimClothData
{
    char pad00[0xa8];
    hkArray<const hclCollidable*> m_collidables;    // 0xa8
};

struct hclSimClothInstance
{
    char pad00[0xd0];
    const hclCollidable** m_collidables;            // 0xd0
};

struct hclClothData
{
    char pad00[0x18];
    hkArray<hclSimClothData*> m_simClothDatas;      // 0x18
};

struct hclClothInstance
{
    char pad00[0x10];
    const hclClothData* m_clothData;                // 0x10
    char pad18[0x8];
    hkArray<hclSimClothInstance*> m_simClothInstances;  // 0x20
};


class hclCharacterUtils
{
public:
    static void constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut);
};

// src: PC_PDB_2019 0x141dddfa0
void hclCharacterUtils::constructInstanceToDataCollidableMap(const hclClothInstance* clothInstance, hkPointerMap<const hclCollidable*, const hclCollidable*, hkContainerHeapAllocator>& mapOut)
{
    const hclClothData* clothData = clothInstance->m_clothData;
    for (int i = 0; i < clothData->m_simClothDatas.m_size; ++i)
    {
        const hclSimClothData* simData = clothData->m_simClothDatas.m_data[i];
        const hclSimClothInstance* simInstance = clothInstance->m_simClothInstances.m_data[i];
        for (int j = 0; j < simData->m_collidables.m_size; ++j)
        {
            hkMapBase_insert_uint64(&mapOut, hkContainerHeapAllocator_s_alloc, (unsigned __int64)simInstance->m_collidables[j], (unsigned __int64)simData->m_collidables.m_data[j]);
        }
    }
}
}   // namespace ns_hclCharacterUtils_constructInstanceToDataCollidableMap

// @f4 0x141dde070  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:44
namespace ns_hclCharacterUtils_repositionPerInstanceCollidables {

template <typename T, typename A>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclSimClothData;
struct hclSimClothInstance {
    uint8_t pad00[0x10];
    const hclSimClothData* m_field10;
    uint8_t pad18[0x68];
    int32_t m_field80;
};

class hclClothData;
struct hclClothInstance {
    uint8_t pad00[0x10];
    const hclClothData* m_clothData;
    uint32_t m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    uint8_t pad30[0x30];
};

class hclCharacterUtils {
public:
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance);
};

extern "C" void hclCharacterUtils_repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);

// src: PC_PDB_2019 0x141dde070
void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance* clothInstance)
{
    int index = 0;
    if (clothInstance->m_simClothInstances.m_size > index) {
        do {
            hclSimClothInstance* simClothInstance = clothInstance->m_simClothInstances.m_data[index];
            if (((hclSimClothInstance*)simClothInstance->m_field10)->m_field80 >= 0) {
                hclCharacterUtils_repositionPerInstanceCollidables(clothInstance, simClothInstance);
            }
            ++index;
        } while (index < clothInstance->m_simClothInstances.m_size);
    }
}
}   // namespace ns_hclCharacterUtils_repositionPerInstanceCollidables

// @f4 0x141dde0d0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:58
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclCharacterUtils_repositionPerInstanceCollidables_hclSimClothInstance {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Partial Havok cloth types (only the members this function reads; layouts from the PDB / disassembly).
class hclSimClothData
{
public:
    struct CollidableTransformMap
    {
        int m_transformSetIndex;                                    // 0x80
        hkArray<hkInt32, hkContainerHeapAllocator> m_transformIndices;  // 0x88
        hkArray<hkMatrix4f, hkContainerHeapAllocator> m_offsets;        // 0x98
    };

    char pad00[0x80];
    CollidableTransformMap m_collidableTransformMap;                // 0x80
};

class hclTransformSet
{
public:
    char pad00[0x10];
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;     // 0x10
};

class hclCollidable
{
public:
    char pad00[0x20];
    hkTransformf m_transform;                                       // 0x20
    hkVector4f m_linearVelocity;                                    // 0x60
    hkVector4f m_angularVelocity;                                   // 0x70
};

class hclSimClothInstance
{
public:
    char pad00[0x10];
    const hclSimClothData* m_simClothData;                          // 0x10
    char pad18[0xd0 - 0x18];
    hkArray<hclCollidable*, hkContainerHeapAllocator> m_instanceCollidables;    // 0xd0
};

class hclClothInstance
{
public:
    char pad00[0x40];
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;        // 0x40
};

class hclCharacterUtils
{
public:
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);
};

// src: PC_PDB_2019 0x141dde0d0
void hclCharacterUtils::repositionPerInstanceCollidables(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance)
{
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;
    const hclTransformSet* transformSet = clothInstance->m_transformSets[simClothData->m_collidableTransformMap.m_transformSetIndex];

    for (int i = 0; i < simClothInstance->m_instanceCollidables.getSize(); i++)
    {
        hclCollidable* collidable = simClothInstance->m_instanceCollidables[i];
        const hkMatrix4f& boneTransform = transformSet->m_transforms[simClothData->m_collidableTransformMap.m_transformIndices[i]];

        hkMatrix4f worldFromCollidable;
        worldFromCollidable.setMulAffine(boneTransform, simClothData->m_collidableTransformMap.m_offsets[i]);
        worldFromCollidable.get(collidable->m_transform);
        collidable->m_linearVelocity.setZero();
        collidable->m_angularVelocity.setZero();
    }
}
}   // namespace ns_hclCharacterUtils_repositionPerInstanceCollidables_hclSimClothInstance
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dde270  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:146
namespace ns_hclCharacterUtils_transferMotion_hclClothInstance {
struct ElementPair;

struct hclClothInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_clothData;
    uint64_t unk18;
    void** m_simClothInstances_m_data;
    int m_simClothInstances_m_size;
};

struct LocalObject {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

void hclCharacterUtils_calculateWorldDelta(void* first, void* second, float value, float factor, LocalObject* out);
void hclCharacterUtils_transferMotion_hclSimClothInstance(ElementPair*, void*);

void hclCharacterUtils_transferMotion_hclClothInstance(hclClothInstance* clothInstance, void* previousLocation, void* newLocation, float blendAmountTranslation, float blendAmountRotation)
{
    LocalObject worldDelta;
    hclCharacterUtils_calculateWorldDelta(previousLocation, newLocation, blendAmountTranslation, blendAmountRotation, &worldDelta);
    for (int i = 0; i < clothInstance->m_simClothInstances_m_size; ++i) {
        hclCharacterUtils_transferMotion_hclSimClothInstance(reinterpret_cast<ElementPair*>(clothInstance->m_simClothInstances_m_data[i]), &worldDelta);
    }
}
}   // namespace ns_hclCharacterUtils_transferMotion_hclClothInstance

// @f4 0x141dde2f0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:161
extern void hclCharacterUtils_calculateWorldDelta(void*, void*, float, float, void*);
extern void hclCharacterUtils_transferMotion_hclSimClothInstance(void*, void*);

// Address-taken staging local (Q5 debt-free: plain array).
void hclCharacterUtils_transferMotion_hclSimClothInstance_float(void* simClothInstance, void* previousLocation, void* newLocation, float f4, float f5)
{
    uint64_t local[6];
    hclCharacterUtils_calculateWorldDelta(previousLocation, newLocation, f4, f5, local);
    hclCharacterUtils_transferMotion_hclSimClothInstance(simClothInstance, local);
}

// @f4 0x141dde340  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:173
namespace ns_hclCharacterUtils_transferMotionPrevBufferOnly {
// 16-byte vector transformed by the element pass.
struct hkVector4f {
    float v[4];
};

// 48-byte affine transform produced by the setup pass.
struct Transform {
    float rows[3][4];
};

// Layout of the object reached through the first parameter.
struct hclSimClothData {
    char pad0[0x40];
    uint32_t m_particleDatas_m_size;
};

struct hclSimClothInstance {
    char pad0[0x10];
    hclSimClothData* counts;
    char pad18[0x10];
    hkVector4f* elements;
};

// Computes a transform from the inputs and writes it to the out parameter.
void hclCharacterUtils_calculateWorldDelta(void* a, void* b, float c, float d, Transform* out);

// Applies a transform to one vector, writing the result to out.
void hkVector4f_setTransformedPos_hkQsTransformf(hkVector4f* out, const Transform* transform, const hkVector4f* in);

// hclCharacterUtils_transferMotionPrevBufferOnly: builds a transform once, then applies it to every element.
void hclCharacterUtils_transferMotionPrevBufferOnly(hclSimClothInstance* simClothInstance, void* previousLocation, void* newLocation, float blendAmountTranslation, float blendAmountRotation) {
    __declspec(align(16)) Transform worldDelta;
    hclCharacterUtils_calculateWorldDelta(previousLocation, newLocation, blendAmountTranslation, blendAmountRotation, &worldDelta);

    uint32_t count = simClothInstance->counts->m_particleDatas_m_size;
    for (int i = 0; (uint32_t)i < count; ++i) {
        hkVector4f* element = &simClothInstance->elements[i];
        hkVector4f_setTransformedPos_hkQsTransformf(element, &worldDelta, element);
    }
}
}   // namespace ns_hclCharacterUtils_transferMotionPrevBufferOnly

// @f4 0x141dde3d0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:283
namespace ns_hclCharacterUtils_resetPreviousTransferMotionTransform_hkTransformf {
struct hkTransformf {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

struct hclSimClothInstance {
    uint8_t unk00[0x120];
    hkTransformf data;
};

struct FlagResult {
    uint8_t unk00[0x1e];
    uint8_t allowed;
};

struct ErrorContext {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char message[0x200];
};

extern char str_Did_not_set_the_previous_transfer_motion[];

FlagResult* hclSimClothInstance_getSimulationInfo(hclSimClothInstance* target);
void hkErrStream_ctor(ErrorContext* context, char* message, uint32_t capacity);
void hkOstream_operator_shl_char_2(ErrorContext* context, const char* text);
void hkError_messageWarning(uint32_t id, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(ErrorContext* context);

void hclCharacterUtils_resetPreviousTransferMotionTransform_hkTransformf(hclSimClothInstance* simClothInstance, const hkTransformf* previousTransform)
{
    if (hclSimClothInstance_getSimulationInfo(simClothInstance)->allowed) {
        simClothInstance->data = *previousTransform;
        return;
    }

    ErrorContext ostr;
    hkErrStream_ctor(&ostr, ostr.message, 0x200);
    hkOstream_operator_shl_char_2(&ostr, str_Did_not_set_the_previous_transfer_motion);
    hkError_messageWarning(0x763ab3b, ostr.message, "Utilities\\Character\\hclCharacterUtils.cpp", 0x122);
    hkErrStream_dtor(&ostr);
}
}   // namespace ns_hclCharacterUtils_resetPreviousTransferMotionTransform_hkTransformf

// @f4 0x141dde490  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:295
namespace ns_hclCharacterUtils_resetPreviousTransferMotionTransform_hclClothInstance {
struct hkOstream
{
    char reserved[0x20];
};

void hkErrStream_ctor(hkOstream* stream, char* buffer, int size) throw();
hkOstream* hkOstream_operator_shl_char_2(hkOstream* stream, const char* text) throw();
void hkError_messageWarning(uint32_t id, const char* message, const char* file, int line) throw();
void hkErrStream_dtor(hkOstream* stream) throw();

extern const char str_Did_not_set_the_previous_transfer_motion[];

struct Info
{
    char pad00[0x1e];
    char flag;                      // 0x1e
};

struct hclSimClothData
{
    char pad00[0x150];
    int32_t index;                  // 0x150
    int32_t subIndex;               // 0x154
};

struct hclTransformSet
{
    char pad00[0x10];
    char* items;                    // 0x10
};

struct hclSimClothInstance
{
    char pad00[0x10];
    hclSimClothData* node;           // 0x10
    char pad18[0x120 - 0x18];
    char target[1];                 // 0x120
};

Info* hclSimClothInstance_getSimulationInfo(hclSimClothInstance* input);
void hkTransformf_set4x4ColumnMajor(void* target, void* item);

struct hclClothInstance
{
    char pad00[0x40];
    hclTransformSet** m_transformSets_m_data;      // 0x40

    void hclCharacterUtils_resetPreviousTransferMotionTransform_hclClothInstance(hclSimClothInstance* input);
};

void hclClothInstance::hclCharacterUtils_resetPreviousTransferMotionTransform_hclClothInstance(hclSimClothInstance* simClothInstance)
{
    if (hclSimClothInstance_getSimulationInfo(simClothInstance)->flag)
    {
        hclSimClothData* node = simClothInstance->node;
        hkTransformf_set4x4ColumnMajor(simClothInstance->target, m_transformSets_m_data[node->index]->items + (int64_t)node->subIndex * 64);
    }
    else
    {
        char assertBuf[0x200];
        hkOstream ostr;
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        hkOstream_operator_shl_char_2(&ostr, str_Did_not_set_the_previous_transfer_motion);
        hkError_messageWarning(0x763ab3b, assertBuf, "Utilities\\Character\\hclCharacterUtils.cpp", 0x134);
        hkErrStream_dtor(&ostr);
    }
}
}   // namespace ns_hclCharacterUtils_resetPreviousTransferMotionTransform_hclClothInstance

// @f4 0x141dde560  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:205
namespace ns_hclCharacterUtils_teleport_hclClothInstance {




class hclSimClothInstance;

template <class T>
struct hkArrayT {
    T* m_data;      // +0
    int m_size;     // +8
    int m_capacity; // +12
};

class hclClothData;
class hclClothInstance {
public:
    char m_base[16];                                        // +0  hkReferencedObject
    const hclClothData* m_clothData;                                // +16
    unsigned int m_currentState;                            // +24
    float m_stateTiming;                                    // +28
    hkArrayT<hclSimClothInstance*> m_simClothInstances;     // +32
};

// src: PC_PDB_2019 0x141dde560
class hclCharacterUtils {
public:
    static void teleport(hclClothInstance* clothInstance,
                         hkQsTransformf const& previousWorldFromModel,
                         hkQsTransformf const& newWorldFromModel,
                         hkQsTransformf& worldDeltaOut,
                         hkBool repositionCollidables);
private:
    static void _calculateWorldDelta(hkQsTransformf const& previousWorldFromModel,
                                     hkQsTransformf const& newWorldFromModel,
                                     hkQsTransformf& worldDeltaOut);
    static void _teleport(hclSimClothInstance* simClothInstance,
                          hkQsTransformf& worldDelta,
                          hkBool repositionCollidables);
};

void hclCharacterUtils::teleport(hclClothInstance* clothInstance,
                                 hkQsTransformf const& previousWorldFromModel,
                                 hkQsTransformf const& newWorldFromModel,
                                 hkQsTransformf& worldDeltaOut,
                                 hkBool repositionCollidables)
{
    _calculateWorldDelta(previousWorldFromModel, newWorldFromModel, worldDeltaOut);
    for (int i = 0; i < clothInstance->m_simClothInstances.m_size; ++i)
    {
        _teleport(clothInstance->m_simClothInstances.m_data[i], worldDeltaOut, repositionCollidables);
    }
}
}   // namespace ns_hclCharacterUtils_teleport_hclClothInstance

// @f4 0x141dde5e0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:217




class hclSimClothInstance
{
public:
    unsigned char m_pad_0000[480];
};


// src: PC_PDB_2019 0x141dde5e0
void hclCharacterUtils::teleport(hclSimClothInstance* simClothInstance, hkQsTransformf const& previousWorldFromModel,
                                 hkQsTransformf const& newWorldFromModel, hkBool repositionCollidables)
{
    hkQsTransformf worldDelta;

    _calculateWorldDelta(previousWorldFromModel, newWorldFromModel, worldDelta);
    _teleport(simClothInstance, worldDelta, repositionCollidables);
}

// @f4 0x141dde630  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:314

struct Element;

struct ElementTable
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Element** elements;
};

struct Cursor
{
	void* unk00;
	void* unk08;
	ElementTable* table;
	int32_t index;
};

hkBool hclCharacterUtils_getTransformSetTransformUsage_hclClothState(Element* a_element, void* a_first, void* a_second, void* a_third, void* a_fourth);

hkBool hclCharacterUtils_getTransformSetTransformUsage_hclClothInstance(Cursor* a_cursor, void* a_first, void* a_second, void* a_third, void* a_fourth)
{
	bool result = hclCharacterUtils_getTransformSetTransformUsage_hclClothState(a_cursor->table->elements[a_cursor->index], a_first, a_second, a_third, a_fourth);
	return result;
}

// @f4 0x141dde820  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:85
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 0x141dde820
void hclCharacterUtils::_calculateWorldDelta(hkQsTransformf& worldFromOldModelTransform,
    hkQsTransformf& worldFromNewModelTransform, float blendAmountTranslation,
    float blendAmountRotation, hkQsTransformf& worldDeltaOut)
{
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    hkQsTransformf delta;
    delta.setMul(oldModelFromWorld, worldFromNewModelTransform);

    hkQsTransformf blendDelta;
    blendDelta.setIdentity();
    blendDelta.m_translation.setMul(hkSimdFloat32(blendAmountTranslation), delta.m_translation);
    if (delta.m_rotation.hasValidAxis()) {
        hkVector4f axis;
        delta.m_rotation.getAxis(axis);
        hkQuaternionf newRotation;
        newRotation.setAxisAngle(axis, blendAmountRotation * delta.m_rotation.getAngle());
        blendDelta.m_rotation = newRotation;
    }
    __declspec(align(16)) float D[16];
    blendDelta.get4x4ColumnMajor(D);
    hkQsTransformf worldFromBlendedModel;
    worldFromBlendedModel.setMul(worldFromOldModelTransform, blendDelta);
    worldDeltaOut.setMul(worldFromBlendedModel, oldModelFromWorld);
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ddecd0  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:130
namespace ns_hclCharacterUtils_transferMotion_hclSimClothInstance {
struct hkVector4f {
    uint64_t unk00;
    uint64_t unk08;
};

struct hclSimClothData {
    uint8_t pad[0x40];
    uint32_t m_particleDatas_m_size;
};

struct hclSimClothInstance {
    uint8_t unk00[0x10];
    hclSimClothData* m_simClothData;
    hkVector4f* m_particlePositions_m_data;
    uint8_t unk20[8];
    hkVector4f* m_particlePositionsPrevious_m_data;
};

void hkVector4f_setTransformedPos_hkQsTransformf(void* entry, void* context, void* entryAgain);

void hclCharacterUtils_transferMotion_hclSimClothInstance(hclSimClothInstance* simClothInstance, void* worldDelta)
{
    uint32_t count = simClothInstance->m_simClothData->m_particleDatas_m_size;
    for (uint32_t i = 0; i < count; i++)
    {
        int index = (int)i;
        hkVector4f* first = &simClothInstance->m_particlePositions_m_data[index];
        hkVector4f_setTransformedPos_hkQsTransformf(first, worldDelta, first);
        hkVector4f* second = &simClothInstance->m_particlePositionsPrevious_m_data[index];
        hkVector4f_setTransformedPos_hkQsTransformf(second, worldDelta, second);
    }
}
}   // namespace ns_hclCharacterUtils_transferMotion_hclSimClothInstance

// @f4 0x141dded60  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:187
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


// src: PC_PDB_2019 0x141dded60
void hclCharacterUtils::_calculateWorldDelta(const hkQsTransformf& worldFromOldModelTransform,
                                             const hkQsTransformf& worldFromNewModelTransform,
                                             hkQsTransformf& worldDeltaOut) {
    hkQsTransformf oldModelFromWorld;
    oldModelFromWorld.setInverse(worldFromOldModelTransform);
    worldDeltaOut.setMul(worldFromNewModelTransform, oldModelFromWorld);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ddef00  Havok/cloth/cloth/utilities/character/hclCharacterUtils.cpp:224
namespace ns_hclCharacterUtils_teleport_hclSimClothInstance_2 {
struct Collidable {
    char pad0[0x20];
    hkTransformf m_transform; // +0x20..+0x5f
    hkVector4f m_linearVel;   // +0x60
    hkVector4f m_angularVel;  // +0x70
};

struct ConstraintSet {
    char pad0[0x18];
    int m_type; // +0x18
};

struct ConstraintEntry {
    int m_index;
    struct State {
        char pad0[0x10];
        hkTransformf m_transform; // +0x10
    }* m_state;
};

struct hclSimClothData {
    char pad0[0x40];
    hkUint32 m_numParticles; // +0x40
    char pad44[0x74];
    hkArray<ConstraintSet*> m_constraintSets; // +0xb8, size +0xc0
};

class hclSimClothInstance {
public:
    char pad0[0x10];
    hclSimClothData* m_data; // +0x10
    hkArray<hkVector4f> m_positions;     // +0x18..+0x27
    hkArray<hkVector4f> m_prevPositions; // +0x28..+0x37
    char pad38[0x78];
    hkArray<ConstraintEntry> m_constraintEntries; // +0xb0, size +0xb8
    char padc0[0x10];
    hkArray<Collidable*> m_collidables; // +0xd0, size +0xd8
    char pade0[0x40];
    hkTransformf m_worldFromSimCloth; // +0x120

    ConstraintEntry::State* findState(int idx) {
        for (int i = 0; i < m_constraintEntries.getSize(); ++i) {
            if (m_constraintEntries[i].m_index == idx) {
                return m_constraintEntries[i].m_state;
            }
        }
        return 0;
    }

    void hclCharacterUtils_teleport_hclSimClothInstance(const hkQsTransformf& xform, hkBool transformCollidables);
};

void hclSimClothInstance::hclCharacterUtils_teleport_hclSimClothInstance(const hkQsTransformf& worldDelta, hkBool repositionCollidables) {
    hkUint32 numParticles = m_data->m_numParticles;
    for (hkUint32 i = 0; i < numParticles; ++i) {
        m_positions[i].setTransformedPos(worldDelta, m_positions[i]);
        m_prevPositions[i].setTransformedPos(worldDelta, m_prevPositions[i]);
    }
    m_worldFromSimCloth.setMul(worldDelta, m_worldFromSimCloth);

    for (int i = 0; i < m_data->m_constraintSets.getSize(); ++i) {
        const ConstraintSet* cs = m_data->m_constraintSets[i];
        if (cs->m_type == 6) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(worldDelta, st->m_transform);
        } else if (cs->m_type == 0x11) {
            ConstraintEntry::State* st = findState(i);
            st->m_transform.setMul(worldDelta, st->m_transform);
        }
    }

    if (repositionCollidables) {
        hkTransformf worldDeltaTransform;
        {
            hkFloat32 mat[16];
            worldDelta.get4x4ColumnMajor(mat);
            worldDeltaTransform.set4x4ColumnMajor(mat);
        }

        for (int i = 0; i < m_collidables.getSize(); ++i) {
            Collidable* c = m_collidables[i];
            hkTransformf oldT;
            oldT = c->m_transform;
            c->m_transform.setMul(worldDeltaTransform, oldT);
            c->m_linearVel.setRotatedDir(worldDelta.m_rotation, c->m_linearVel);
            c->m_angularVel.setRotatedDir(worldDelta.m_rotation, c->m_angularVel);
        }
    }
}
}   // namespace ns_hclCharacterUtils_teleport_hclSimClothInstance_2

// @f4 0x141ddf130  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hclCharacterUtils {
// src: reasoned name. Combines two int arrays element by element through a binary function, in place, last
// element first: a[i] = op(a[i], b[i]) for every index of b (Havok-style array: data pointer, then int size).

struct IntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef int (*IntBinaryOp)(int lhs, int rhs);

void CombineIntArrays(IntArray& ret, const IntArray& a, IntBinaryOp op)
{
    int* dst = ret.m_data;
    const int* src = a.m_data;
    int i = a.m_size;
    while (i != 0) {
        i--;
        dst[i] = op(dst[i], src[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hclCharacterUtils
