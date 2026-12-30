// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashMap.h"
#include "shared/HkReferencedObject.h"
#include "shared/ScatterTable.h"
#include "shared/SharedObject.h"
#include "shared/BSTScatterTableEntry.h"
#include "fields/BSClothExtraData.h"
#include "types/hclClothInstance.h"
#include "types/NiRTTI.h"
#include "enums/BSContainer.h"

// @f4 0x141da6040  bshavok/BSClothExtraData.cpp:109
void NiExtraData_LinkObject();

void BSClothExtraData_LinkObject(void)
{
    NiExtraData_LinkObject();
    return;
}

// @f4 0x141da6050  bshavok/BSClothExtraData.cpp:116
void NiExtraData_RegisterStreamables();

void BSClothExtraData_RegisterStreamables(void)
{
    NiExtraData_RegisterStreamables();
    return;
}

// @f4 0x141da6230  bshavok/BSClothExtraData.cpp:123
void NiObject_IsEqual();

void BSClothExtraData_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}

// @f4 0x141da6240  bshavok/BSClothExtraData.cpp:101
namespace ns_BSClothExtraData_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSClothExtraData_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag {
    uint32_t prev;

    AutoTag(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and constructs a 0x80-byte object under TLS tag 0x32.
// src: reasoned name
void* AllocWithTag()
{
    AutoTag guard(0x32);
    void* obj = MemoryManager_Allocate(GetMemMgr(), 0x80, 0, false);
    if (obj) {
        return BSClothExtraData_ctor(obj);
    }
    return 0;
}
}   // namespace ns_BSClothExtraData_CreateObject

// @f4 0x141da6410  bshavok/BSClothExtraData.cpp:37
namespace ns_BSClothExtraData_ctor {
class BSClothExtraData;
extern unsigned char BSClothExtraData_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_hkRefPtr[];
extern unsigned char BSClothExtraData_ExtraDataStr[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void NiExtraData_ctor_BSFixedString(void*, void*);

static inline void InitArray(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint8_t*)array + 0x10);
}

void* BSClothExtraData_ctor(BSClothExtraData* self)
{
    uint64_t zero = 0;
    NiExtraData_ctor_BSFixedString(self, &BSClothExtraData_ExtraDataStr);
    ((void**)self)[0] = &BSClothExtraData_vftable;
    InitArray((uint8_t*)self + 0x18);
    *(uint64_t*)((uint8_t*)self + 0x3c) = zero;
    ((fields::BSClothExtraData *)self)->SkeletonSet_uiLastFree = (uint32_t)zero;
    *(uint64_t *)&((fields::BSClothExtraData *)self)->SkeletonSet_pTerminator = (uint64_t)&BSTScatterTableKernel_deadbeef_hkRefPtr;
    *(uint64_t *)&((fields::BSClothExtraData *)self)->SkeletonSet_pTable = zero;
    InitArray((uint8_t*)self + 0x60);
    *(uint64_t *)&((fields::BSClothExtraData *)self)->spClothWorld_m_pntr = zero;
    return self;
}
}   // namespace ns_BSClothExtraData_ctor

// @f4 0x141da6880  bshavok/BSClothExtraData.cpp:163
namespace ns_BSClothExtraData_KeepForExport {
class BSClothExtraData;

bool BSClothExtraData_KeepForExport(const BSClothExtraData*)
{
    return true;
}
}   // namespace ns_BSClothExtraData_KeepForExport

// @f4 0x141da6c00  bshavok/BSClothExtraData.cpp:458
namespace ns_BSClothExtraData_ReleaseInstances {
void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(void* member, bool flag);

// Answers whether the count at +0x70 was non-zero, after calling BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear on the member at +0x60 with the flag set.
bool BSClothExtraData_ReleaseInstances(char* object)
{
    bool had = *reinterpret_cast<uint32_t*>(object + 0x70) != 0;
    BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(object + 0x60, true);
    return had;
}
}   // namespace ns_BSClothExtraData_ReleaseInstances

// @f4 0x141da6e10  bshavok/BSClothExtraData.cpp:414
namespace ns_BSClothExtraData_HasWorld {
// BSClothExtraData_HasWorld: whether the pointer at +0x78 is set.
// src: reasoned (name unknown)
struct BSClothExtraData {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    void*    value;  // 78

    bool BSClothExtraData_HasWorld();
};

bool BSClothExtraData::BSClothExtraData_HasWorld()
{
    return value != 0;
}
}   // namespace ns_BSClothExtraData_HasWorld

// @f4 0x141da6e20  bshavok/BSClothExtraData.cpp:245
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkBitField;

namespace BSClothUtils
{
    void Teleport(hclClothInstance*, const hkQsTransformf&, const hkQsTransformf&, const hkBitField*, hkQsTransformf*);
}

extern hkQsTransformf hkQsTransformf_identityStorage_2;

class BSClothExtraData
{
public:
    void Teleport(const hkQsTransformf& transform);

    uint8_t unknown000[0x60];
    hclClothInstance** cloths;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void BSClothExtraData::Teleport(const hkQsTransformf& transform)
{
    hclClothInstance** current = count == 0 ? 0 : cloths;
    hclClothInstance** end = count == 0 ? 0 : cloths + count;
    for (; current != end; ++current)
        BSClothUtils::Teleport(*current, hkQsTransformf_identityStorage_2, transform, 0, 0);
}

// @f4 0x141da6eb0  bshavok/BSClothExtraData.cpp:254
namespace ns_BSClothExtraData_TeleportToMatchBoneTransform {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char *getEnd() { return m_end.val(); }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
};

// The body of Havok's HK_TIMER_INTERN macro.
static __forceinline void hkTimerIntern(hkMonitorStream &mStream, const char *name) {
    if (mStream.memoryAvailable()) {
        hkMonitorStream::TimerCommand *h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd());
        h->m_commandAndMonitor = name;
        h->setTime();
        mStream.setEnd(reinterpret_cast<char *>(h + 1));
    }
}

class hkBitField {
public:
    hkArray<hkUint32> m_words;
    int m_numBits;
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3 &rot);

    float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
    char objectState00[0x10];
    BSFixedString m_name;
    char objectState18[0x18];
    NiTransform m_kLocal;
};

template <class T>
static inline T *arrayBegin(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data);
}

template <class T>
static inline T *arrayEnd(BSTArray<T, BSTArrayHeapAllocator> &array) {
    if (!array.size)
        return 0;
    return static_cast<T *>(array.data) + array.size;
}

class hkaSkeleton : public hkReferencedObject {
public:
    const char *m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void *> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

namespace BSClothUtils {
class BSTransformSet;
}

class hclClothInstance {
public:
    char clothState00[0x40];
    hkArray<BSClothUtils::BSTransformSet *> m_transformSets;
};

class hclTransformSet : public hkReferencedObject {
public:
    virtual ~hclTransformSet();

    hkArray<hkMatrix4f> m_transforms;
    hkArray<hkMatrix4f> m_inverseTransposes;
};

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
    const NiTransform &GetRootTransform() const;
    void TransformUnparentedBones(const hkQsTransformf &arTransform);

    hkRefPtr<hkaSkeleton> spSkeleton;
    void *spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    NiAVObject *GetBone(unsigned index) const {
        return static_cast<NiPointer<NiAVObject> *>(BoneMap.data)[index];
    }
    char setStateA0[0x188 - 0xa0];
    unsigned uiRootIdx;
};

void Teleport(hclClothInstance *apCloth, const hkQsTransformf &arPreviousWorldFromModel, const hkQsTransformf &arNewWorldFromModel, const hkBitField *apTransformsToUpdate, hkQsTransformf *apWorldDelta);
}

// Mask off the scale lane when extracting translation.
extern const __m128 DirectX_g_XMMask3;

static __forceinline void NI2HK(const NiTransform &arNiTran, hkQsTransformf &arhkTran) {
    NiQuaternion niRotation;
    hkQuaternionf &rotation = arhkTran.m_rotation;
    niRotation.FromRotation(arNiTran.m_Rotate);
    rotation.m_vec(0) = niRotation.m_fX;
    rotation.m_vec(1) = niRotation.m_fY;
    rotation.m_vec(2) = niRotation.m_fZ;
    rotation.m_vec(3) = niRotation.m_fW;
    rotation.normalize();
    hkVector4f translate;
    translate.load<4>(&arNiTran.m_Translate.x);
    hkVector4f& translation = arhkTran.m_translation;
    translation.m_quad = _mm_and_ps(translate.m_quad, DirectX_g_XMMask3);
    arhkTran.m_scale.setAll(translate.getComponent<3>());
}

template <class T>
struct ArrayIterator {
    T* current;
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

class hclClothData;
class hclBSWorld;
class BSClothExtraData {
public:
    void TeleportToMatchBoneTransform(const BSFixedString &arBoneName);

    char extraData[24];
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator> ClothDataA;
    char SkeletonSet[48];
    BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator> ClothInstanceA;
    hkRefPtr<hclBSWorld> spClothWorld;
};

// src: PC_PDB_2019 0x141da6eb0
void BSClothExtraData::TeleportToMatchBoneTransform(const BSFixedString &arBoneName) {
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, "TtTeleportToMatchBoneTransform");
    }
    typedef ArrayIterator<hkRefPtr<hclClothInstance> > Iterator;
    Iterator it = { arrayBegin(ClothInstanceA) };
    Iterator itEnd = { arrayEnd(ClothInstanceA) };
    for (; it != itEnd; ++it) {
        hclClothInstance *pCloth = *it;
        if (pCloth->m_transformSets.getSize() == 0)
            continue;
        BSClothUtils::BSTransformSet *pTransformSet = pCloth->m_transformSets[0];
        unsigned uiBoneCount = pTransformSet->BoneMap.size;
        unsigned uiRootIdx = pTransformSet->uiRootIdx;
        hkaSkeleton *pSkeleton = pTransformSet->spSkeleton;
        unsigned uiBone = 0;
        for (; uiBone < uiBoneCount; ++uiBone) {
            NiAVObject *pBone = pTransformSet->GetBone(uiBone);
            if (pBone && pBone->m_name.pData == arBoneName.pData)
                break;
        }
        if (uiBone == uiBoneCount)
            continue;
        hkQsTransformf rootFromBoneReferencePose = pSkeleton->m_referencePose[uiBone];
        hkQsTransformf rootFromBoneCurrent;
        NI2HK(pTransformSet->GetBone(uiBone)->m_kLocal, rootFromBoneCurrent);
        hkInt16 sParent = pSkeleton->m_parentIndices[uiBone];
        bool bReachedRoot = true;
        while (sParent != (hkInt16)uiRootIdx) {
            if (sParent == -1 || !pTransformSet->GetBone(sParent)) {
                bReachedRoot = false;
                break;
            }
            rootFromBoneReferencePose.setMul(pSkeleton->m_referencePose[sParent], rootFromBoneReferencePose);
            hkQsTransformf parentFromCur;
            NI2HK(pTransformSet->GetBone(sParent)->m_kLocal, parentFromCur);
            rootFromBoneCurrent.setMul(parentFromCur, rootFromBoneCurrent);
            sParent = pSkeleton->m_parentIndices[sParent];
        }
        if (!bReachedRoot)
            continue;
        hkQsTransformf rootDelta;
        rootDelta.setMulMulInverse(rootFromBoneCurrent, rootFromBoneReferencePose);
        hkQsTransformf originalTransform;
        NI2HK(pTransformSet->GetRootTransform(), originalTransform);
        hkQsTransformf newTransform = originalTransform;
        newTransform.setMulEq(rootDelta);
        hkQsTransformf worldDelta;
        BSClothUtils::Teleport(pCloth, originalTransform, newTransform, 0, &worldDelta);
        worldDelta.setMulMulInverse(newTransform, originalTransform);
        for (int i = 0; i < pCloth->m_transformSets.getSize(); ++i)
            pCloth->m_transformSets[i]->TransformUnparentedBones(worldDelta);
    }
    {
        hkMonitorStream &mStream = hkMonitorStream::getInstance();
        hkTimerIntern(mStream, str_Et);
    }
}
}   // namespace ns_BSClothExtraData_TeleportToMatchBoneTransform

// @f4 0x141da7920  bshavok/BSClothExtraData.cpp:371
namespace ns_BSClothExtraData_ScaleSkinBones {
class Entry;
class Target;

extern "C" void BSClothUtils_ScaleSkinBones(Entry* entry, Target* target);

class BSClothExtraData
{
public:
    void BSClothExtraData_ScaleSkinBones(Target* target);

    uint8_t unknown000[0x60];
    Entry** ClothInstanceA_pBuffer;
    uint8_t unknown068[0x8];
    uint32_t ClothInstanceA_iSize;
};

void BSClothExtraData::BSClothExtraData_ScaleSkinBones(Target* arBoneScaleMap)
{
    Entry** current = ClothInstanceA_iSize == 0 ? 0 : ClothInstanceA_pBuffer;
    Entry** end = ClothInstanceA_iSize == 0 ? 0 : ClothInstanceA_pBuffer + ClothInstanceA_iSize;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        BSClothUtils_ScaleSkinBones(entry, arBoneScaleMap);
    }
}
}   // namespace ns_BSClothExtraData_ScaleSkinBones

// @f4 0x141da7980  bshavok/BSClothExtraData.cpp:381
namespace ns_BSClothExtraData_GetTimingData {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
        const T* ptr;
    public:
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };
    const T* buffer() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return size == 0 ? 0 : buffer(); }
    const_iterator end() const { return size ? buffer() + size : 0; }
};

class hclClothData;
class hclClothInstance
{
    unsigned char instanceState[0x1c];
public:
    float timing;
};
class BSClothExtraData : public NiExtraData
{
    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    struct SkeletonSetStorage { unsigned char storage[0x30]; } SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
public:
    float GetTimingData() const;
};

extern unsigned int bhkWorld_uiNumClothStepsS;

// src: PC_PDB_2019 0x141da7980
float BSClothExtraData::GetTimingData() const
{
    float total = 0.0f;
    for (const auto& instance : ClothInstanceA)
    {
        const float time = bhkWorld_uiNumClothStepsS * instance->timing;
        total += time > 0.0f ? time : 0.0f;
    }
    return total;
}
}   // namespace ns_BSClothExtraData_GetTimingData

// @f4 0x141da79f0  bshavok/BSClothExtraData.cpp:396
namespace ns_BSClothExtraData_SetTargetLODLevel {
struct SimClothInstance {
    uint8_t pad00[0x194];
    uint32_t targetLODLevel;
};

struct ClothInstance {
    uint8_t pad00[0x40];
    SimClothInstance** simCloths;
    int32_t simClothCount;
};

struct ClothInstanceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        ClothInstance** ptr;
        iterator(ClothInstance** p) : ptr(p) {}
        ClothInstance*& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data));
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data) + base.size);
    }
};

struct BSClothExtraData {
    uint8_t pad00[0x60];
    ClothInstanceArray instances;
    void SetTargetLODLevel(uint32_t targetLODLevel);
};

void BSClothExtraData::SetTargetLODLevel(uint32_t aeClothLodLevel) {
    for (ClothInstance* instance : instances) {
        if (instance->simClothCount > 0) {
            instance->simCloths[0]->targetLODLevel = aeClothLodLevel;
        }
    }
}
}   // namespace ns_BSClothExtraData_SetTargetLODLevel

// @f4 0x141da7a40  bshavok/BSClothExtraData.cpp:441
namespace ns_BSClothExtraData_SetSettleOnTransitionToSim {
template <class Entry>
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Entry* Iterator(size_t index, uint32_t length) const
    {
        Entry* iterator = 0;
        if (length)
            iterator = entries + index;
        return iterator;
    }
};

struct BehaviorNode
{
    uint8_t runtimeState[0x1b7];
    bool enabled;
};

struct NodeGroup
{
    uint8_t groupState[0x40];
    BehaviorNode** nodes;
    int32_t nodeCount;
};

struct BSClothExtraData
{
    uint8_t graphState[0x60];
    EntryArray<NodeGroup*> groups;

    void BSClothExtraData_SetSettleOnTransitionToSim(bool enabled);
};

void BSClothExtraData::BSClothExtraData_SetSettleOnTransitionToSim(bool abSettle)
{
    const uint32_t count = groups.count;
    NodeGroup** current = groups.Iterator(0, count);
    NodeGroup** end = groups.Iterator(count, count);
    while (current != end)
    {
        NodeGroup* group = *current;
        if (group->nodeCount > 0)
            group->nodes[0]->enabled = abSettle;
        ++current;
    }
}
}   // namespace ns_BSClothExtraData_SetSettleOnTransitionToSim

// @f4 0x141da7a90  bshavok/BSClothExtraData.cpp:423
struct SceneResource;
struct ResourceCollector;

struct ResourceGroup
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    SceneResource** resources;
    int32_t resourceCount;
};

struct GroupArray
{
    ResourceGroup** entries;
    uint64_t capacity;
    uint32_t count;

    ResourceGroup** IteratorAt(uint32_t index, uint32_t available) const
    {
        ResourceGroup** iterator = 0;
        if (available)
            iterator = entries + index;
        return iterator;
    }
};

struct ResourceGroups
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint64_t stateAt58;
    GroupArray groups;

    void BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const;
};

void BSClothUtils_BSTransformSet_GatherDeformationBones(SceneResource* resource, ResourceCollector* collector);

void ResourceGroups::BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const
{
    const uint32_t count = groups.count;
    ResourceGroup** current = groups.IteratorAt(0, count);
    ResourceGroup** end = groups.IteratorAt(count, count);
    for (; current != end; ++current)
    {
        ResourceGroup* group = *current;
        if (group->resourceCount > 0)
            BSClothUtils_BSTransformSet_GatherDeformationBones(group->resources[0], collector);
    }
}

// @f4 0x141da7b10  bshavok/BSClothExtraData.cpp:47
namespace ns_BSClothExtraData_lambda_85e82267_operator_call {
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Object with a 16-bit reference count in the low half of its count word.
class hkReferencedObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void getClassType();
    virtual void DeleteThis();

    bool IsCounted() const { return refFlags != 0; }
    void IncRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
    }
    uint16_t DecRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count - 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
        return static_cast<uint16_t>(newValue);
    }

    union {
        volatile long refWord;
        struct {
            uint16_t refCount;
            uint16_t refFlags;
        };
    };
};

struct ResourceInsertHint {};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, hkReferencedObject* key, uint32_t seed);

struct ResourceSet {
    uint8_t unk00[0x20];
    void* entries;

    bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void* tableEntries, uint32_t hash, hkReferencedObject* const& key, hkReferencedObject* const& value,
                       ResourceInsertHint& hint);
    void BSTScatterTableBase_Rehash_hkRefPtr();
};

struct ResourceOwner {
    uint8_t unk00[0x38];
    ResourceSet resources;
};

struct ResourceRegistrar {
    ResourceOwner* owner;

    int BSClothExtraData_lambda_85e82267_operator_call(hkReferencedObject* resource);
};

// Adds the resource to the owner's set, growing the set until the insert succeeds.
int ResourceRegistrar::BSClothExtraData_lambda_85e82267_operator_call(hkReferencedObject* resource) {
    if (resource && resource->IsCounted())
        resource->IncRef();
    hkReferencedObject* key = resource;
    ResourceSet& set = owner->resources;
    ResourceInsertHint hint;
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, resource, 0);
    uint32_t hash = crc;
    while (!set.BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(set.entries, hash, key, key, hint))
        set.BSTScatterTableBase_Rehash_hkRefPtr();
    if (resource && resource->IsCounted() && resource->DecRef() == 0)
        resource->DeleteThis();
    return BSContainer::Continue;
}
}   // namespace ns_BSClothExtraData_lambda_85e82267_operator_call

// @f4 0x141da7ec0  bshavok/BSClothExtraData.cpp:105
// Same code as 0x14019c020 (matched). Original name unknown.
void BSClothExtraData_CreateObject();

void CreateNS_BSClothExtraData_Create(void)
{
    BSClothExtraData_CreateObject();
    return;
}

// @f4 0x141da7ed0  bscore/BSTArray.inl:629
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData {
// An object whose low 16 bits at +08 hold the reference count.
class hclClothData {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(hclClothData* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    hclClothData* object;
};

struct RefCountedPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData(RefCountedPointerArray* array, hclClothData* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData

// @f4 0x141da7f60  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_hclClothInstance {
// An object whose low 16 bits at +08 hold the reference count.
class hclClothInstance {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(hclClothInstance* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    hclClothInstance* object;
};

struct RefCountedPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t BSTArray_Add_hclClothInstance(RefCountedPointerArray* array, hclClothInstance* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hclClothInstance

// @f4 0x141da7ff0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkRefPtr_hkaSkeleton_BSClothExtraData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkRefPtr_hkaSkeleton_BSClothExtraData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x141da8010  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hkRefPtr_hkaSkeleton_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_BSIntToType

// @f4 0x141da8150  bscore/bstset.h:107
namespace ns_BSTSetBase_CopyTo_hkRefPtr {
// src: PC_PDB_2019 0x141da8150
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >

extern "C" {
    void BSTScatterTableKernel_NoOpFunctor_hkRefPtr(const void* a, const void* b);
    void BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton(const void* table, const void* shim);
}

struct HkRefObj {
    void* vptr;
    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = (long)m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0)
                ((void (**)(const HkRefObj*))vptr)[3](this);
        }
    }
};

struct HkRefPtr {
    HkRefObj* ptr;
    __forceinline HkRefPtr& operator=(HkRefObj* p)
    {
        if (ptr) ptr->removeReference();
        ptr = p;
        return *this;
    }
};

struct Entry {
    HkRefPtr key;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    unsigned char pad1[0x10];
    Entry* entries;
};

struct SetBase {
    unsigned char base[8];
    Table table;
};

struct CopyValues {
    SetBase* dst;
};

struct Shim {
    const CopyValues* inner;
};

// src: PC_PDB_2019 0x141da8150
void CopyTo(const SetBase* this_, SetBase& rhs)
{
    if (this_ == &rhs)
        return;

    Entry* e = rhs.table.entries;
    unsigned int z = 0;
    if (e != (Entry*)z)
    {
        unsigned int count = rhs.table.count;
        if (count != 0)
        {
            do
            {
                --count;
                if (e->next != (Entry*)z)
                {
                    BSTScatterTableKernel_NoOpFunctor_hkRefPtr(&e->key, &e->key);
                    e->next = (Entry*)z;
                    e->key = (HkRefObj*)z;
                }
                e = e + 1;
            } while (count != 0);
        }
    }
    else
    {
        rhs.table.count = z;
    }

    unsigned int n = rhs.table.count;
    rhs.table.field8 = n;
    rhs.table.fieldC = n;
    CopyValues cv = { &rhs };
    Shim shim = { &cv };
    BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton((const char*)this_ + 8, &shim);
}
}   // namespace ns_BSTSetBase_CopyTo_hkRefPtr

// @f4 0x141da8230  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_hkRefPtr {
class hclClothData : public hkReferencedObject {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    const T* begin() const
    {
        return empty() ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return empty() ? 0 : static_cast<const T*>(data) + size;
    }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(data)[index];
    }

    bool SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::SetAllocSize(functor, capacity, newCapacity, sizeof(T));
    }

    bool SetSize(uint32_t newSize);
    uint32_t Add(const T& item);

    // src: PC_PDB_2019 0x141da8230
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const;
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, A>& arDestArray) const
{
    bool result = false;
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (const T& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.SetSize(size);
        result = true;
    } else if (arDestArray.capacity >= size || arDestArray.SetAllocSize(size)) {
        uint32_t index = 0;
        const uint32_t destSize = arDestArray.size;
        for (const T& item : *this) {
            if (index < destSize) {
                arDestArray[index++] = item;
            } else {
                arDestArray.Add(item);
            }
        }
        result = true;
    }
    return result;
}

template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::CopyTo<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>(
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_hkRefPtr

// @f4 0x141da8450  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_hkRefPtr_hkaSkeleton {
void BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton(void* self, void** value);

void BSTSetBase_ForEach_hkRefPtr_hkaSkeleton(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_hkRefPtr_hkaSkeleton

// @f4 0x141da8470  bscore/BSTArray.h:700
struct Item;
struct Context;

uint32_t BSClothExtraData_lambda_044ceb00_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_hclClothData(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSClothExtraData_lambda_044ceb00_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}

// @f4 0x141da84e0  bscore/bstscrapset.h:82
namespace ns_BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_hkRefPtr(void* object, void** value);
int BSClothExtraData_lambda_85e82267_operator_call(void* value, void* object);

void BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267(SlotOwner* owner, void* arFunctor)
{
    void* value = arFunctor;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_hkRefPtr(*slot, &value) != 1) {
                        return;
                    }
                }
                if (BSClothExtraData_lambda_85e82267_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_hkRefPtr(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267

// @f4 0x141da8570  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_aad48b3b {
extern "C" uint32_t BSClothExtraData_lambda_aad48b3b_operator_call(void* visitor, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* arFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSClothExtraData_lambda_aad48b3b_operator_call(arFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_aad48b3b

// @f4 0x141da8620  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton {
extern "C" {
    void BSCRC32_GenerateCRC_uint64(void* outHash, uint64_t key, int seed);
    bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void* tbl, void* entries, uint32_t hash, const uint64_t* keyPtr, const uint64_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_hkRefPtr(void* tbl);
}

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint64_t& k) {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_uint64(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, entries, hh, &k, &k, &created)) {
            do {
                BSTScatterTableBase_Rehash_hkRefPtr(this);
            } while (!BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(this, entries, hh, &k, &k, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct Mid {
    Outer* outer;
};

struct DstWrap {
    Mid* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;
    void CopyTo(DstWrap* dst);
};

// Copies all occupied 16-byte set entries into the destination wrapper scatter table.
// src: PC_PDB_2019 0x141da8620
void SrcTable::CopyTo(DstWrap* aFunctor) {
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        aFunctor->inner->outer->tbl.InsertOrGrow(cur->key);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_hkRefPtr_hkaSkeleton

// @f4 0x141da8740  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_aad48b3b {
extern "C" uint32_t BSClothExtraData_lambda_aad48b3b_operator_call(void* visitor, uint64_t key);

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void** aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSClothExtraData_lambda_aad48b3b_operator_call(*aFunctor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_aad48b3b

// @f4 0x141da87e0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_hkRefPtr {
int BSClothExtraData_lambda_85e82267_operator_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_hkRefPtr(Node* apNode, void** arFunctor)
{
    uint32_t count = *(uint32_t*)((uint8_t*)apNode + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)apNode + 0x30);
        void** item = (void**)apNode;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_hkRefPtr(*kid, arFunctor);
                if (r != 1)
                    return r;
            }
            r = BSClothExtraData_lambda_85e82267_operator_call(*arFunctor, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_hkRefPtr(*kid, arFunctor);
        return r;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_hkRefPtr

// @f4 0x141da8870  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hkRefPtr {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
    if (((o->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m_memSizeAndRefCount;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable_hkRefPtr(Object* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    ((void (*)(void*, void*))aFunctor)(pTable, pTable);
                    (&pTable->m8)[0] = zero;
                    void* value = pTable->m0;
                    if (value != nullptr)
                    {
                        HkRemoveReference(value);
                    }
                    pTable->m0 = zero;
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        if (abFreeMemory != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer[0], &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer[0], block, 0);
            (&apArg1->m4)[0] = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hkRefPtr

// @f4 0x141da8970  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (hkaSkeleton: a reference-counted Havok object)
class hkaSkeleton : public hkReferencedObject
{
};


// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set's entry holds the key only, 16 bytes: key, next)
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.val()), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        // a set keeps the key it already holds
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy> >, 8>
    SkeletonSetTraits_t;
typedef BSTScatterTableKernel<SkeletonSetTraits_t> SkeletonSetKernel_t;

// src: PC_PDB_2019 0x141da8970
template bool SkeletonSetKernel_t::SetAt<SkeletonSetKernel_t::NoOpPreviousValueFunctor>(
    SkeletonSetKernel_t::Entry* apTable, unsigned int auiHashValue, const SkeletonSetKernel_t::Key& aKey, const SkeletonSetKernel_t::Value& aValue,
    SkeletonSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x141da8b00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_hkRefPtr(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_hkRefPtr(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x141da8b90  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant {
// Copies one member object.  src: traced callee
extern "C" void* hkStringPtr_ctor_2(void* destination, const void* source);

// The flag word of a reference-counted object: low 16 bits are the count, high
// 16 bits are flags.  src: reasoned name
union RefWord {
    volatile long m_iWord;           // +0x08
    struct {
        unsigned short m_uCount;     // +0x08
        unsigned short m_uFlags;     // +0x0a
    };
};

// A reference-counted object referenced by one element.  src: reasoned name
struct hkReferencedObject {
    uint8_t m_pad00[0x08];
    RefWord m_uRefWord;  // +0x08
};

// One 0x18-byte element of the destination array.  src: reasoned name
struct NamedVariant {
    uint8_t m_member00[0x08];  // +0x00
    uint8_t m_member08[0x08];  // +0x08
    hkReferencedObject* m_variant;     // +0x10
};

// Atomically increments the low 16 bits of the word, preserving the high 16.
// src: reasoned name
static void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do {
        old = *word;
        next = (old & ~0xFFFF) | ((old + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// src: reasoned name — fills count elements with copies of one element.
void hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant(NamedVariant* t, int32_t n, const NamedVariant* tcopy)
{
    int64_t remaining = n;
    if (n <= 0)
        return;

    do {
        if (t != NULL) {
            hkStringPtr_ctor_2(t->m_member00, tcopy->m_member00);
            hkStringPtr_ctor_2(t->m_member08, tcopy->m_member08);

            hkReferencedObject* object = tcopy->m_variant;
            if (object != NULL && object->m_uRefWord.m_uFlags != 0)
                IncrementRef(&object->m_uRefWord.m_iWord);

            t->m_variant = tcopy->m_variant;
        }

        t = (NamedVariant*)((char*)t + 0x18);
    } while (--remaining != 0);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant

// @f4 0x141da8c30  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141da8c50  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141da9030
namespace ns_hkRootLevelContainer_NamedVariant_ctor_BSClothExtraData {
struct NamedVariant;
struct Object2;

struct NamedVariant
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m_variant_m_pntr; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void hkStringPtr_ctor_2(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkRootLevelContainer_NamedVariant_ctor_BSClothExtraData(Object2* apArg1, NamedVariant* apArg2)
{
    hkStringPtr_ctor_2(apArg1, apArg2);
    hkStringPtr_ctor_2(&apArg1->m8, &apArg2->m8);
    if (apArg2->m_variant_m_pntr != 0)
    {
        HkAddReference(apArg2->m_variant_m_pntr);
    }
    apArg1->m10 = apArg2->m_variant_m_pntr;
    return apArg1;
}
}   // namespace ns_hkRootLevelContainer_NamedVariant_ctor_BSClothExtraData

// @f4 0x141da90d0
namespace ns_BSScrapArray_BSDynamicTriShape_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSDynamicTriShape_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSDynamicTriShape_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSDynamicTriShape_dtor

// @f4 0x141da9100  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_dtor

// @f4 0x141da9130  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor {
void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_dtor

// @f4 0x141da9160  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_dtor {
// A BSTArray of Havok reference-counted pointers (hkRefPtr): its clear() drops each
// element's 16-bit reference count and calls the object's deleteThis when it reaches zero.
// src: reasoned name (element release pattern of hkReferencedObject)
struct HkRefPtrArray
{
    ~HkRefPtrArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

void BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(HkRefPtrArray* array, bool freeMemory);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

HkRefPtrArray::~HkRefPtrArray()
{
    BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_Clear(this, true);
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_dtor

// @f4 0x141da91c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSClothUtils {
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
void __fastcall BSTObjectArenaScrapAllocBase_dtor(void* q);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(&scrapHeap);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    // src: PC_PDB_2019 0x141da91c0
    ~MeshArena();
};
MeshArena::~MeshArena() {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    while (freeList != 0) {
        MeshPage* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSClothUtils

// @f4 0x141da9320  bscore/BSTScatterTable.h:73
// Releases a handle: clears its second word, then, when the object is live (upper half of its count word set),
// atomically decrements the 16-bit reference count in the low half of +8 and destroys the object (virtual slot 3)
// when it reaches zero; finally clears the object pointer. Real names unknown.

class Counted
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Destroy();   // slot 3

    bool DecRef() throw()
    {
        long oldValue, newValue;
        do {
            oldValue = refCount;
            newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
        } while (_InterlockedCompareExchange(&refCount, newValue, oldValue) != oldValue);
        return (uint16_t)newValue == 0;
    }

    union
    {
        volatile long refCount;   // 08: low 16 bits count, high 16 bits live marker
        struct
        {
            uint16_t count;       // 08
            uint16_t live;        // 0a
        };
    };
};

struct CountedPtr
{
    void Reset() throw()
    {
        Counted* p = object;
        if (p && p->live != 0) {
            if (p->DecRef())
                p->Destroy();
        }
        object = 0;
    }

    Counted* object;   // 00
};

struct Handle
{
    void Release();

    CountedPtr ptr;    // 00
    void* extra;                // 08
};

void Handle::Release()
{
    extra = 0;
    ptr.Reset();
}

// @f4 0x141da9400  bscore/bstset.h:31
namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_dtor

// @f4 0x141da9460  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclClothData_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141da94c0  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclClothInstance_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141da9520
struct Member28
{
	char data[0x8];
};

struct BSInstantiationUtil
{
	void** pVtable;
	char pad08[0x20];
	Member28 MeshA;
};
void BSTObjectArena_dtor_BSClothUtils(void* apThis);
extern void* hkBaseObject_vftable[];

void BSClothUtils_BSInstantiationUtil_dtor(BSInstantiationUtil* apThis)
{
	BSTObjectArena_dtor_BSClothUtils(&apThis->MeshA);
	apThis->pVtable = hkBaseObject_vftable;
}

// @f4 0x141da9560
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void BSClothUtils_BSInstantiationUtil_Mesh_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor((reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}

// @f4 0x141da95e0  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hclBSWorld_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x141da9670  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hclClothData_operator_assign {
// A reference-counted object with a packed 32-bit word: the low half is the
// reference count and the high half is a lock/flag word.
struct RefCountedObject {
    void* vtable;            // 0x00
    uint16_t refCount;       // 0x08
    uint16_t refFlags;       // 0x0a
};

struct RefHandle {
    RefCountedObject* object; // 0x00

    // src: reasoned name from interlocked intrusive-refcount reassignment
    void assign(const RefHandle& other);
};

static uint32_t adjustRefCount(RefCountedObject* object, uint32_t delta)
{
    uint32_t* word = (uint32_t*)&object->refCount;
    uint32_t old;
    uint32_t next;
    for (;;) {
        old = *word;
        next = (old & 0xFFFF0000u) | ((old + delta) & 0xFFFFu);
        if (_InterlockedCompareExchange((long*)word, (long)next, (long)old) == (long)old)
            break;
    }
    return next;
}

void RefHandle::assign(const RefHandle& rp)
{
    RefHandle* self = this;
    RefCountedObject* incoming = rp.object;
    if (incoming && incoming->refFlags)
        adjustRefCount(incoming, 1u);

    RefCountedObject* previous = self->object;
    if (previous && previous->refFlags) {
        uint32_t left = adjustRefCount(previous, 0xFFFFFFFFu);
        if ((uint16_t)left == 0) {
            void** vt = (void**)previous->vtable;
            ((void (__fastcall*)(RefCountedObject*))vt[3])(previous);
        }
    }
    self->object = rp.object;
}
}   // namespace ns_hkRefPtr_hclClothData_operator_assign

// @f4 0x141da9850  bscore/bstset.h:171
namespace ns_BSTSetBase_CopyValues_operator_call_hkRefPtr {
void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_hkRefPtr(char** apThis, void* aValue)
{
	BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(*apThis + 8, aValue, aValue);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_hkRefPtr

// @f4 0x141da9870  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr(Outer* object, void* akKey)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&inner->unknown000->unknown008, akKey, akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_hkRefPtr

// @f4 0x141da98b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkRefPtr {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableEntry_dtor_hkRefPtr(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_hkRefPtr(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_hkRefPtr(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkRefPtr

// @f4 0x141da9910
namespace ns_hkRefPtr_hclClothData_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclClothData_scalar_deleting_dtor

// @f4 0x141da9980
namespace ns_hkRefPtr_hclClothInstance_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclClothInstance_scalar_deleting_dtor

// @f4 0x141da99f0
namespace ns_BSClothExtraData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSClothExtraData_dtor(void*, int);

void* BSClothExtraData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSClothExtraData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSClothExtraData_scalar_deleting_dtor

// @f4 0x141da9a50
namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141da9a50

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];        // cbuffer
    extern unsigned int MemoryManager_Instance_uiinitFence;  // uiinitFence
    void MemoryManager_UpdateInitState(char*, unsigned int*);     // MemoryManager::UpdateInitState
    void MemoryManager_Deallocate(char*, void*, bool);       // MemoryManager::Deallocate
    void BSScrapArrayAllocator_Deallocate(void*);                    // BSScrapArrayAllocator::Deallocate
    void BSTArrayBase_dtor(void*);                    // BSTArrayBase::~BSTArrayBase
}

// The allocator subobject of BSScrapArray<T>.
typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
} BSScrapArrayAllocatorData;

// The array object: allocator at +0, BSTArrayBase (size) at +0x10.
typedef struct {
    BSScrapArrayAllocatorData alloc;
    unsigned int size;
} ScrapArrayData;

// BSClothUtils::BSInstantiationUtil::Mesh: pName at +0, SectionA at +8.
class Mesh {
public:
    char* pName;
    ScrapArrayData SectionA;
};

extern "C" void* BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor(Mesh* pArray, unsigned int uiFlags)
{
    unsigned int* pSize = &pArray->SectionA.size;
    if (pArray->SectionA.alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&pArray->SectionA.alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);

    if (uiFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pArray, false);
    }
    return pArray;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_scalar_deleting_dtor

// @f4 0x141da9ad0  bscore/BSTArray.inl:584
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add {

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    int getMemorySizeAndFlags() const
    {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    uint32_t m_memSizeAndRefCount;
};

inline void hkReferencedObject::addReference() const
{
    if (getMemorySizeAndFlags() != 0)
    {
        uint32_t* address = const_cast<uint32_t*>(&m_memSizeAndRefCount);
        uint32_t oldValue;
        uint32_t newValue;
        do
        {
            oldValue = *address;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) + 1) & 0xFFFF);
        }
        while (_InterlockedCompareExchange(address, static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
    }
}


struct ArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add(ArrayStorage* array, const hkRefPtr<hkReferencedObject>& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(hkRefPtr<hkReferencedObject>));
    if (index != static_cast<uint32_t>(-1))
    {
        hkRefPtr<hkReferencedObject>* slot = static_cast<hkRefPtr<hkReferencedObject>*>(array->allocator.data) + index;
        if (slot)
        {
            new (slot) hkRefPtr<hkReferencedObject>(aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add

// @f4 0x141da9b70  bscore/BSTArray.inl:731
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_AddUninitialized {
struct HkRefPtrHclClothData;  // hkRefPtr<hclClothData>

// BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothData>) */);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141da9bb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hclClothInstance {
struct HkRefPtrHclClothInstance;  // hkRefPtr<hclClothInstance>

// BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>
struct HkRefPtrHclClothInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHclClothInstanceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hclClothInstance>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_hclClothInstance

// @f4 0x141da9bf0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hkRefPtr {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hkRefPtr(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hkRefPtr

// @f4 0x141da9c40  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x141da9cf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Clear

// @f4 0x141da9d20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear {
// An object whose low 16 bits at +08 hold the reference count.
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear(RefCountedArray* array, bool abFreeMemory)
{
    hkReferencedObject** item = static_cast<hkReferencedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            hkReferencedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (abFreeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Clear

// @f4 0x141da9dd0  bscore/BSTArray.inl:1188
// A reference-counted element: slot 3 destroys it, and the low word of the
// state field is the count with the flag word above it.  src: reasoned name
struct Element {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Destroy();

    union {
        volatile long state;
        struct {
            short refcount;  // +0x08
            short flags;     // +0x0a
        };
    };
};

// The array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and optionally frees the block.  src: reasoned name
void ReleaseAll(ElementArray* self, bool deallocate)
{
    if (self->allocator.data != NULL) {
        if (self->base.size != 0) {
            size_t count = self->base.size;
            Element** cursor = (Element**)self->allocator.data;
            do {
                Element* element = *cursor;
                if (element != NULL && element->flags != 0) {
                    long old;
                    for (;;) {
                        old = element->state;
                        long next = (old & ~0xFFFFL) | ((old - 1) & 0xFFFFL);
                        if (_InterlockedCompareExchange(&element->state, next, old) == old) {
                            if ((short)next == 0)
                                element->Destroy();
                            break;
                        }
                    }
                }
                *cursor = NULL;
                ++cursor;
            } while (--count != 0);
        }

        if (deallocate)
            self->allocator.Deallocate();

        self->base.size = 0;
    }
}

// @f4 0x141da9e80  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSClothUtils {
extern "C" {
void __fastcall BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void __fastcall BSScrapArrayAllocator_Deallocate(void* alloc);
void __fastcall BSTArrayBase_dtor(void* base);
}

struct MeshItem {
    uint64_t f00;
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad1c;
    uint32_t size;
    uint32_t pad24;
    __forceinline ~MeshItem() {
        if (data) {
            BSScrapArrayAllocator_Deallocate(&scrapHeap);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};
struct MeshPage {
    MeshItem items[32];
    MeshPage* next;
};
struct MeshArena {
    uint64_t unk00;
    MeshPage* head;
    MeshPage** tailNext;
    MeshPage* tail;
    MeshPage* freeList;
    MeshItem* headPtr;
    MeshItem* curItem;
    uint32_t count;
    void PopFrontPage(MeshPage* cur, MeshPage* next, bool freePages) {
        if (cur == tail) {
            headPtr = 0; curItem = 0; tailNext = &head; tail = 0;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList; freeList = head;
        }
        head = next;
    }
    // src: PC_PDB_2019 0x141da9e80
    void Clear(bool freePages);
};
void MeshArena::Clear(bool abFreeMemory) {
    while (count != 0) {
        curItem->~MeshItem();
        MeshPage* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != 0) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = 0; headPtr = 0; curItem = 0; tailNext = &head;
    if (abFreeMemory) {
        while (freeList != 0) {
            MeshPage* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSClothUtils

// @f4 0x141daa010  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSClothUtils {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSClothUtils(void* self, uint8_t flag);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    uint32_t unk38;
};

struct Sub {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[8];
    uint32_t unk20;
};

extern "C" void BSTObjectArena_ClearFront_BSClothUtils(Cls* self, uint8_t abFreeMemory)
{
    Sub* rdi = static_cast<Sub*>(self->unk30);
    if (rdi->unk10 != nullptr) {
        BSScrapArrayAllocator_Deallocate(&rdi->unk08);
        rdi->unk20 = 0;
    }
    BSTArrayBase_dtor(&rdi->unk20);
    void* rax = static_cast<uint8_t*>(self->unk08) + 0x500;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x28;
    if (self->unk30 < rax) {
        --self->unk38;
        return;
    }
    BSTObjectArena_RemoveHeadPage_BSClothUtils(self, abFreeMemory);
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSClothUtils

// @f4 0x141daa0c0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_hkRefPtr {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes a reference.
    LocalHkRefPtr(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object paired with a second pointer.  src: reasoned
struct hkRefPtrPair {
    // Copies the reference, keeps the pointer.
    hkRefPtrPair(void* second, const LocalHkRefPtr& first) : first(first), second(second) {}
    LocalHkRefPtr first;
    void* second;
};

// src: reasoned name (constructs a pair in place)
void ConstructHavokReferencePair(void* apEntry, void* apNext, const LocalHkRefPtr& aKey)
{
    new (apEntry) hkRefPtrPair(apNext, aKey);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_hkRefPtr

// @f4 0x141daa110  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkRefPtr {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hkRefPtr(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkRefPtr

// @f4 0x141daa170  bscore/BSTArray.inl:1452
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems {

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    hkReferencedObject** pointers = array->data + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems

// @f4 0x141daa1f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_DestructItems {

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    hkReferencedObject** pointers = array->data + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_DestructItems

// @f4 0x141daa2e0  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_hkRefPtr(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}

// @f4 0x141daa330  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_hkRefPtr {
// BSTScatterTableKernel_GetOccupied_hkRefPtr: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_hkRefPtr(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_hkRefPtr

// @f4 0x141daa350  bshavok/BSClothExtraData.h:54
namespace ns_BSClothExtraData_GetRTTI {
extern const NiRTTI BSClothExtraData_ms_RTTI;

class BSClothExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSClothExtraData::GetRTTI() const
{
    return &BSClothExtraData_ms_RTTI;
}
}   // namespace ns_BSClothExtraData_GetRTTI

// @f4 0x141daa360  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_hkRefPtr_hkaSkeleton_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}

// @f4 0x141daa3d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkRefPtr {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkRefPtr()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkRefPtr

// @f4 0x141daa3e0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x141daa3f0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_hkRefPtr(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}

// @f4 0x141daa400  bscore/BSTArray.inl:367
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_QAllocSize(const UnknownRecord* record)
{
    return record->unk08;
}

// @f4 0x141daa410  bscore/BSTObjectArena.h:157
bool BSTObjectArena_QEmpty_BSClothUtils(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x38) == 0;
}

// @f4 0x141daa420  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_hkRefPtr(void* value)
{
    return value;
}

// @f4 0x141daa430  bscore/bstset.h:32
void* BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QKey(void* value)
{
    return value;
}

// @f4 0x141daa440  bscore/bstscrapset.h:41
// Returns its argument unchanged.
void* BSTScrapSet_Entry_QKey_hkRefPtr(void* object)
{
    return object;
}

// @f4 0x141daa450  bshavok/bhkWorld.h:541
// mov eax, dword ptr [rip -> bhkWorld_uiNumClothStepsS]. // src: reasoned name

extern "C" { extern int bhkWorld_uiNumClothStepsS; }

int bhkWorld_QNumClothUpdateSteps(void)
{
    return bhkWorld_uiNumClothStepsS;
}

// @f4 0x141daa460  bshavok/BSClothUtils.h:201
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* BSClothUtils_BSTransformSet_QSkeleton(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}

// @f4 0x141daa470  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_hkRefPtr {
extern char BSTScatterTableKernel_deadbeef_hkRefPtr;

char *BSTScatterTableKernel_QTerminatorAddr_hkRefPtr() { return &BSTScatterTableKernel_deadbeef_hkRefPtr; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_hkRefPtr

// @f4 0x141daa480  bscore/BSTScatterTable.h:78
void* BSTScatterTableEntry_QValue_hkRefPtr(void* value)
{
    return value;
}

// @f4 0x141daa490  bscore/bstset.h:33
void* BSTSetKeyValuePolicy_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_QValue(void* value)
{
    return value;
}

// @f4 0x141daa4a0  bscore/bstscrapset.h:43
void* BSTScrapSet_Entry_QValue_hkRefPtr(void* value)
{
    return value;
}

// @f4 0x141daa4b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hkRefPtr {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_hkRefPtr
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_hkRefPtr* next;
};

struct Table_BSTScatterTableBase_Rehash_hkRefPtr
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_hkRefPtr* entries;
};

void BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_hkRefPtr* table, Entry_BSTScatterTableBase_Rehash_hkRefPtr* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_hkRefPtr* source);

void BSTScatterTableBase_Rehash_hkRefPtr(Table_BSTScatterTableBase_Rehash_hkRefPtr* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_hkRefPtr* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_hkRefPtr* entries = (Entry_BSTScatterTableBase_Rehash_hkRefPtr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_hkRefPtr), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_hkRefPtr* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_hkRefPtr

// @f4 0x141daa5c0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSClothUtils {
// Scrap-arena page. The link / cell pointer sits at offset 0x500.
struct ClothArenaPage
{
    char reserved[0x500];
    union
    {
        char* cBuffer;
        ClothArenaPage* pNext;
    };
};

// Object arena state.
struct ClothObjectArena
{
    char reserved0[8];
    ClothArenaPage* pHead;
    ClothArenaPage** ppTail;
    ClothArenaPage* pCurr;
    ClothArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(ClothObjectArena* arena, ClothArenaPage* page);

// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage  // src: PDB 1.10.155
void BSTObjectArena_RemoveHeadPage_BSClothUtils(ClothObjectArena* arena, bool abFreeMemory)
{
    ClothArenaPage** headSlot = &arena->pHead;
    ClothArenaPage* head = arena->pHead;
    char* cell = head->cBuffer;

    if (head == arena->pCurr)
    {
        arena->ppTail = headSlot;
        arena->pCurrAddPos = nullptr;
        arena->pCurrHeadPos = nullptr;
        arena->pCurr = nullptr;
    }
    else
    {
        arena->pCurrHeadPos = cell;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(arena, head);
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
    }
    else
    {
        head->pNext = arena->pAvail;
        ClothArenaPage* previousHead = *headSlot;
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
        arena->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSClothUtils

// @f4 0x141daa640  bscore/BSTArray.inl:451
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141daa680  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x141daa820  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_hkRefPtr(HashMap* map);

void BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_hkRefPtr(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hkRefPtr_hkaSkeleton_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x141daa8c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long m_memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = m_memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkReferencedObject* ptr;
    Elem() : ptr(0) {}
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem* p = static_cast<Elem*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141daa8c0
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItemsInline(size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_SetSize

// @f4 0x141daab80  bscore/BSTObjectArena.h:555
struct StreamBlock
{
    uint8_t bytes[256];
    const uint8_t* continuation;
};

struct StreamSource;
struct StreamCursor
{
    const uint8_t* position;
    StreamSource* source;

    StreamCursor(const uint8_t* cursor, StreamSource* owner)
        : position(cursor), source(owner)
    {
    }

    StreamCursor(const StreamCursor& other)
        : position(other.position), source(other.source)
    {
    }
};

struct StreamReader
{
    void* dispatch;
    StreamSource* source;
    StreamBlock* firstBlock;
    StreamBlock* activeBlock;
    StreamBlock* finalBlock;
    const uint8_t* position;
    const uint8_t* limit;

    const uint8_t* GetContinuation() const
    {
        const uint8_t* cursor = position;
        if (activeBlock && cursor >= activeBlock->bytes + sizeof(activeBlock->bytes))
        {
            if (activeBlock->continuation)
                cursor = activeBlock->continuation;
        }
        return cursor;
    }

    StreamCursor BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin() const;
};

StreamCursor StreamReader::BSTObjectArena_hkRefPtr_hclClothData_BSTObjectArenaScrapAlloc_32_begin() const
{
    return limit == position
        ? StreamCursor(GetContinuation(), 0)
        : StreamCursor(source ? limit : 0, source);
}

// @f4 0x141daace0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkRootLevelContainer {
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, void*, int) throw();
void hkStringPtr_ctor_2(void*, const void*) throw();




struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;

    __forceinline NamedVariant(const NamedVariant& other) throw()
        : m_name(other.m_name)
        , m_className(other.m_className)
        , m_variant(other.m_variant)
    {
    }
};

class hkArray {
public:
    NamedVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const NamedVariant& e);
};

void hkArray::pushBack(const NamedVariant& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x18);
    }
    new (&m_data[m_size]) NamedVariant(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hkRootLevelContainer

// @f4 0x142af7ed0  bshavok/BSClothExtraData.cpp:32
namespace ns_init_BSClothExtraData_ExtraDataStr {
class BSFixedString;

extern BSFixedString BSClothExtraData_ExtraDataStr;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSClothExtraData_ExtraDataStr();

// src: The initializer's string literal supplies the name.
void InitializeCEDFixedString()
{
    BSFixedString_ctor_char(&BSClothExtraData_ExtraDataStr, "CED");
    atexit_atonexit(atexit_BSClothExtraData_ExtraDataStr);
}
}   // namespace ns_init_BSClothExtraData_ExtraDataStr

// @f4 0x142af7f00  bshavok/BSClothExtraData.cpp:34
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSClothExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClothExtraData type by name.  src: STRING "BSClothExtraData"
void init_BSClothExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSClothExtraData_ms_RTTI, "BSClothExtraData", &NiExtraData_ms_RTTI);
}

// @f4 0x142af7f20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothExtraData {
extern float fHk2BSScaleSC_BSClothExtraData;
extern float fBS2HkScaleSC_BSClothExtraData;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSClothExtraData()
{
    fBS2HkScaleSC_BSClothExtraData = 1.0f / fHk2BSScaleSC_BSClothExtraData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothExtraData

// @f4 0x142af7f40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothExtraData {
extern float fBS2HkScaleSC_BSClothExtraData;
extern float vBS2HkScaleSC_BSClothExtraData;
extern float vBS2HkScaleSC_m128_f32_1_BSClothExtraData;
extern float vBS2HkScaleSC_m128_f32_2_BSClothExtraData;

void init_bhkConvert_vBS2HkScaleSC_BSClothExtraData()
{
	vBS2HkScaleSC_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
	vBS2HkScaleSC_m128_f32_1_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
	vBS2HkScaleSC_m128_f32_2_BSClothExtraData = fBS2HkScaleSC_BSClothExtraData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothExtraData

// @f4 0x142c00110
namespace ns_atexit_BSClothExtraData_ExtraDataStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSClothExtraData_ExtraDataStr;
void BSFixedString_dtor(void *object);

void atexit_BSClothExtraData_ExtraDataStr() { BSFixedString_dtor(&BSClothExtraData_ExtraDataStr); }
}   // namespace ns_atexit_BSClothExtraData_ExtraDataStr
