// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "shared/ArrayCount.h"
#include "shared/BSTPoint2.h"
#include "shared/BSTPoint2Base.h"
#include "shared/ChainTarget.h"
#include "shared/Member38_Object.h"
#include "shared/NiBinaryStream.h"
#include "shared/ScatterEntry.h"
#include "shared/BSTPointDefaultOps.h"
#include "BSTArray_inst.h"
#include "shared/NiQuaternion.h"
#include "NiAVObject.h"
#include "types/AnimationBoneTransform.h"
#include "types/IAnimationStanceData.h"
#include "types/NiStream.h"

// @f4 0x1416adcf0  bsanimation/AnimationStanceData.cpp:32
namespace ns_AnimationStanceDataUtils_InitSDM {
extern "C" unsigned int S2_AnimationStanceData;
extern "C" void* registerAnimationStanceData_NiPoint3;
extern "C" void* registerAnimationStanceData_AnimationBoneTransform;
extern "C" char AnimationStanceDataType_NiPoint3;
extern "C" char AnimationStanceDataType_AnimationBoneTransform;
extern "C" char AutoRegisterFactory_vftable_NiPoint3;
extern "C" char AutoRegisterCreator_vftable_NiPoint3;
extern "C" char AutoRegisterFactory_vftable_AnimationBoneTransform;
extern "C" char AutoRegisterCreator_vftable_AnimationBoneTransform;
extern "C" char atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3;
extern "C" char atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform;
extern "C" void atexit_atonexit(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance_IAnimationStanceData();
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_IAnimationStanceData_4(void* table);

// src: PC_PDB_2019 0x1416adcf0
void AnimationStanceDataUtils_InitSDM()
{
    unsigned int guard = S2_AnimationStanceData;
    if ((guard & 1) == 0)
    {
        S2_AnimationStanceData = guard | 1;
        void* factory = &AutoRegisterFactory_vftable_NiPoint3;
        registerAnimationStanceData_NiPoint3 = factory;
        {
            void* factoryObj = &registerAnimationStanceData_NiPoint3;
            void* table;
            {
                void* mgr = BSTSingletonImplicit_QInstance_IAnimationStanceData();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            BSCRC32_GenerateCRC_uint64(&crc, *(unsigned __int64*)&AnimationStanceDataType_NiPoint3, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(table, *(void**)((char*)table + 0xd8), crcVal, &AnimationStanceDataType_NiPoint3, valueSlot, &functor))
                BSTScatterTableBase_Rehash_IAnimationStanceData_4(table);
        }
        void* vt2 = &AutoRegisterCreator_vftable_NiPoint3;
        registerAnimationStanceData_NiPoint3 = vt2;
        atexit_atonexit((void (*)())&atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3);
    }

    unsigned int guard2 = S2_AnimationStanceData;
    if ((guard2 & 2) == 0)
    {
        S2_AnimationStanceData = guard2 | 2;
        void* factory = &AutoRegisterFactory_vftable_AnimationBoneTransform;
        registerAnimationStanceData_AnimationBoneTransform = factory;
        {
            void* factoryObj = &registerAnimationStanceData_AnimationBoneTransform;
            void* table;
            {
                void* mgr = BSTSingletonImplicit_QInstance_IAnimationStanceData();
                table = (char*)mgr + 8;
            }
            unsigned int crc;
            BSCRC32_GenerateCRC_uint64(&crc, *(unsigned __int64*)&AnimationStanceDataType_AnimationBoneTransform, 0);
            unsigned int crcVal = crc;
            char functor;
            void** valueSlot = &factoryObj;
            while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(table, *(void**)((char*)table + 0xd8), crcVal, &AnimationStanceDataType_AnimationBoneTransform, valueSlot, &functor))
                BSTScatterTableBase_Rehash_IAnimationStanceData_4(table);
        }
        void* vt2 = &AutoRegisterCreator_vftable_AnimationBoneTransform;
        registerAnimationStanceData_AnimationBoneTransform = vt2;
        atexit_atonexit((void (*)())&atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform);
    }
}
}   // namespace ns_AnimationStanceDataUtils_InitSDM

// @f4 0x1416ae0d0  bsanimation/AnimationStanceData.cpp:56
namespace ns_AnimationStanceDataUtils_ConvertTransformData_NiPoint3 {
extern "C" void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(void* self, void* out);


extern "C" void AnimationStanceDataUtils_ConvertTransformData_NiPoint3(void* arTransformData, NiPoint3& arLocation)
{
    uint8_t transform[0x20];
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(arTransformData, transform);
    float x = *reinterpret_cast<float*>(transform + 0x10);
    float y = *reinterpret_cast<float*>(transform + 0x14);
    float z = *reinterpret_cast<float*>(transform + 0x18);
    arLocation.x = x;
    arLocation.y = y;
    arLocation.z = z;
}
}   // namespace ns_AnimationStanceDataUtils_ConvertTransformData_NiPoint3

// @f4 0x1416ae350  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_AnimationStanceFireLocationData_AnimationBoneTransform {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct EffectData {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c;
    uint8_t unk1d;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    void* unk30;
};

struct ArrayOwner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct Functor {
    void** vtbl;
    BSTArrayHeapAllocator* allocator;
};

void BSTArray_ConstructItems_AnimationBoneTransform(ArrayOwner* owner, uint32_t index, uint32_t flag, uint32_t id, const EffectData& data);
void MemoryManager_UpdateInitState(void* allocator, void* state);

uint32_t BSTArray_Add_AnimationStanceFireLocationData_AnimationBoneTransform(ArrayOwner* owner, uint32_t aP0, const EffectData* aP1)
{
    Functor functor;
    functor.vtbl = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &owner->allocator;

    uint32_t index = owner->elements.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        owner->allocator.capacity,
        0x40);

    if (index != -1) {
        EffectData data;
        data.unk00 = aP1->unk00;
        data.unk04 = aP1->unk04;
        data.unk08 = aP1->unk08;
        data.unk0c = aP1->unk0c;
        data.unk10 = aP1->unk10;
        data.unk14 = aP1->unk14;
        data.unk18 = aP1->unk18;
        data.unk1c = aP1->unk1c;
        data.unk1d = aP1->unk1d;
        data.unk20 = aP1->unk20;
        data.unk24 = aP1->unk24;
        data.unk28 = aP1->unk28;
        data.unk2c = aP1->unk2c;
        data.unk30 = aP1->unk30;
        BSTArray_ConstructItems_AnimationBoneTransform(owner, index, 1, aP0, data);
    }

    void* block = aP1->unk30;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416ae4a0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_AnimationStanceFireLocationData_NiPoint3 {
struct Object2;
struct StackObj40;
struct StackObj30;

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t GetItemIndex(void* const& item, uint32_t startIndex) const;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj40
{
    float m0;
    float m4;
    float m8;
    unsigned char mc;
    unsigned char md;
    uint8_t pade[0x2];
    float m10;
    float m14;
    float m18;
    float m1c;
    void* m20;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_ConstructItems_AnimationStanceFireLocationData_NiPoint3(void*, int, int, int, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

uint32_t BSTArray_Add_AnimationStanceFireLocationData_NiPoint3(BSTPointerArray* apArg1, uint32_t aP0, Object2* aP1)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(apArg1);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    tmp.m8 = apArg1;
    uint32_t result = apArg1->AddUninitialized(allocator, apArg1->capacity, 0x30);
    if (result != -1)
    {
        unsigned char c = aP1->mc;
        float v0 = aP1->m0;
        float v4 = aP1->m4;
        unsigned char d = aP1->md;
        (&tmp2.m0)[0] = v0;
        float v8 = aP1->m8;
        (&tmp2.m4)[0] = v4;
        tmp2.mc = c;
        tmp2.md = d;
        (&tmp2.m8)[0] = v8;
        float v14 = aP1->m14;
        (&tmp2.m14)[0] = v14;
        float v10 = aP1->m10;
        (&tmp2.m10)[0] = v10;
        void* p20 = aP1->m20;
        tmp2.m20 = p20;
        float v18 = aP1->m18;
        float v1c = aP1->m1c;
        void* arg = &tmp2;
        (&tmp2.m18)[0] = v18;
        (&tmp2.m1c)[0] = v1c;
        BSTArray_ConstructItems_AnimationStanceFireLocationData_NiPoint3(apArg1, result, 1, aP0, arg);
    }
    void* value = aP1->m20;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    return result;
}
}   // namespace ns_BSTArray_Add_AnimationStanceFireLocationData_NiPoint3

// @f4 0x1416ae5c0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform {
// src: PC_PDB_2019 0x1416ae5c0


// Translation with the engine's user-written member-wise copy constructor (12 bytes).
// Stand-in for NiPoint3, whose kit header does not declare its copy constructor yet.  src: PC_PDB_2019 (NiPoint3)
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    float x, y, z;
};

// One bone's rotation and position (28 bytes).  src: PC_PDB_2019 (AnimationBoneTransform)
struct AnimationBoneTransform {
    NiQuaternion kRotate;
    NiPoint3 kTranslate;
};

// The stance's tracked node transforms (84 bytes).  src: PC_PDB_2019 (AnimationStanceNodeLocationData<T>)
template <class T>
class AnimationStanceNodeLocationData {
public:
    T NodeLocationArray[3];
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (bone index, stance locations) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x1416ae5c0
template <>
template <>
unsigned int BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::Add<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(unsigned int aP0, AnimationStanceNodeLocationData<AnimationBoneTransform> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace ns_BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416ae730  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3 {
// src: PC_PDB_2019 0x1416ae730

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& aSrc) : x(aSrc.x), y(aSrc.y), z(aSrc.z) {}

    float x;
    float y;
    float z;
};

template <class T>
class AnimationStanceNodeLocationData
{
public:
    NiPoint3 NodeLocationArray[3];
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1>
    __forceinline void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator> AnimationStanceNodeLocationArray;

template unsigned int AnimationStanceNodeLocationArray::Add<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >(
    unsigned int aP0, AnimationStanceNodeLocationData<NiPoint3> aP1);
}   // namespace ns_BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x1416ae830  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_AnimationStanceFireLocationData_AnimationBoneTransform {
// src: PC_PDB_2019 0x1416ae830

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* aBuffer, unsigned int* aInitFence);
public:
    void Deallocate(void* aMemory, bool aAligned);

    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};


struct NiPoint3 {
    NiPoint3(const NiPoint3& aOther)
        : x(aOther.x), y(aOther.y), z(aOther.z) {}

    float x;
    float y;
    float z;
};

struct AnimationBoneTransform {
    NiQuaternion Rotation;
    NiPoint3 Translation;
};


template <class T, class Ops = BSTPointDefaultOps<T> >
struct BSTPoint2 {
    BSTPoint2(const BSTPoint2& aOther) : x(aOther.x), y(aOther.y) {}

    T x;
    T y;
};

template <class T>
class AnimationStanceFireLocationData {
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        MemoryManager::GetSingleton().Deallocate(grid, false);
    }

    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
};

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class P0, class P1>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1);
};

template <class T, class Allocator>
template <class P0, class P1>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1) {
    T* items = static_cast<T*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++items) {
        new (items) T(aP0, aP1);
    }
}

template void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >, BSTArrayHeapAllocator>::ConstructItems<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> >(
    unsigned int aiStartIndex,
    unsigned int aiCount,
    unsigned int aP0,
    AnimationStanceFireLocationData<AnimationBoneTransform> aP1);
}   // namespace ns_BSTArray_ConstructItems_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416aeae0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_AnimationStanceFireLocationData_NiPoint3 {
extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void*, unsigned*);
extern void MemoryManager_Deallocate(void*, void*, bool);

struct StanceGridPoint {
    float x, y, z;
};

struct StancePair {
    float x, y;
    StancePair(const StancePair& p) : x(p.x), y(p.y) {}
};
struct StanceGridSize {
    signed char x, y;
    StanceGridSize(const StanceGridSize& s) : x(s.x), y(s.y) {}
};
struct StanceGrid {
    StanceGridPoint position;
    StanceGridSize size;
    StancePair first, second;
    StanceGridPoint* samples;
    ~StanceGrid() {
        void* allocation = samples;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
    }
};

struct IndexedStanceGrid {
    unsigned key;
    StanceGrid value;
    IndexedStanceGrid(unsigned key, const StanceGrid& entry) : key(key), value(entry) {}
};

// src: animation stance grid initialization and stream reader
void ConstructStanceGrids(BSTArrayHeapAllocator* storage, unsigned aiStartIndex, unsigned aiCount,
                   unsigned aP0, StanceGrid aP1) {
    IndexedStanceGrid* next = static_cast<IndexedStanceGrid*>(storage->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) IndexedStanceGrid(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_AnimationStanceFireLocationData_NiPoint3

// @f4 0x1416aed00  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_AnimationStanceNodeLocationData_AnimationBoneTransform {
struct StanceRotation {
    float w, x, y, z;
};

struct StancePosition {
    float x, y, z;

    StancePosition(const StancePosition& p) : x(p.x), y(p.y), z(p.z) {}
};

struct StanceTransform {
    StanceRotation rotation;
    StancePosition position;
};

struct AnimationBoneTransform {
    StanceTransform transforms[3];
};

struct IndexedBoneTransform {
    unsigned key;
    AnimationBoneTransform transform;

    IndexedBoneTransform(unsigned key, const AnimationBoneTransform& value)
        : key(key), transform(value) {}
};

// src: reasoned from the animation stance array append
void ConstructStanceBoneTransforms(BSTArrayHeapAllocator* storage, unsigned aiStartIndex, unsigned aiCount,
                                  unsigned aP0, AnimationBoneTransform aP1)
{
    IndexedBoneTransform* next = static_cast<IndexedBoneTransform*>(storage->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) IndexedBoneTransform(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416af090  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_AnimationStanceNodeLocationData_NiPoint3 {
struct EntryValue
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;

    EntryValue(const EntryValue& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk1C(other.unk1C), unk20(other.unk20)
    {
    }
};

struct Entry
{
    uint32_t key;
    EntryValue value;

    Entry(uint32_t entryKey, const EntryValue& entryValue) : key(entryKey), value(entryValue) {}
};

struct EntryArray
{
    Entry* data;

    void BSTArray_ConstructItems_AnimationStanceNodeLocationData(uint32_t start, uint32_t count, uint32_t key, const EntryValue& value);
};

// Constructs count entries from start on, each holding the same key and value.
void EntryArray::BSTArray_ConstructItems_AnimationStanceNodeLocationData(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0, const EntryValue& aP1)
{
    Entry* entry = data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (entry) Entry(aP0, aP1);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x1416af290  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AnimationBoneTransform {
struct Container {
    uint8_t* data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" bool IsInArray_AnimationBoneTransform(Container* arArray, uint32_t* arValue)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = arArray->data;
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*arValue == value) {
                idx = i;
            }
            ++i;
            offset += 0x40;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_AnimationBoneTransform

// @f4 0x1416af2f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_NiPoint3 {
struct Cls {
    void* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool IsInArray_NiPoint3(Cls* arArray, const uint32_t* arValue)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uintptr_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* base = static_cast<uint8_t*>(arArray->data);
            uint32_t value = *reinterpret_cast<uint32_t*>(base + offset);
            if (*arValue == value) {
                idx = i;
            }
            ++i;
            offset += 0x30;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_NiPoint3

// @f4 0x1416af350  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_char {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_char(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_char

// @f4 0x1416af370  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads count values as raw bytes.  src: modding community (Buffout 4 PDB)
template <>
void NiBinaryStreamLoad<AnimationBoneTransform>(NiBinaryStream& stream, AnimationBoneTransform* values, uint32_t count)
{
    stream.Read(values, count * sizeof(AnimationBoneTransform));
}

// @f4 0x1416af390  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiPoint3 {
class NiBinaryStream {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint64_t size);   // 0x28

    uint64_t m_uiAbsoluteCurrentPos;   // 0x08
    void NiBinaryStreamLoad_NiPoint3(void* buffer, uint32_t count);
};

void NiBinaryStream::NiBinaryStreamLoad_NiPoint3(void* apValue, uint32_t auiNumEls)
{
    m_uiAbsoluteCurrentPos += Read(apValue, (uint64_t)auiNumEls * 12);
}
}   // namespace ns_NiBinaryStreamLoad_NiPoint3

// @f4 0x1416af3c0  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_char_NiBinaryStream {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;

    void NiStreamLoadBinary_char_AnimationStanceData(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void NiBinaryStream::NiStreamLoadBinary_char_AnimationStanceData(void* value)
{
    m_uiAbsoluteCurrentPos += Read(value, 1);
}
}   // namespace ns_NiStreamLoadBinary_char_NiBinaryStream

// @f4 0x1416af3e0  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_AnimationBoneTransform {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;

    void NiStreamLoadBinary_AnimationBoneTransform(void* buffer);
};

// Reads 28 bytes and moves on by what was read.
void NiBinaryStream::NiStreamLoadBinary_AnimationBoneTransform(void* value)
{
    m_uiAbsoluteCurrentPos += Read(value, 28);
}
}   // namespace ns_NiStreamLoadBinary_AnimationBoneTransform

// @f4 0x1416af400  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_NiPoint3 {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;

    void NiStreamLoadBinary_NiPoint3(void* buffer);
};

// Reads 12 bytes and moves on by what was read.
void NiBinaryStream::NiStreamLoadBinary_NiPoint3(void* value)
{
    m_uiAbsoluteCurrentPos += Read(value, 12);
}
}   // namespace ns_NiStreamLoadBinary_NiPoint3

// @f4 0x1416af420  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_IAnimationStanceData(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_IAnimationStanceData_4(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IAnimationStanceData_4(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_IAnimationStanceData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_IAnimationStanceData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData

// @f4 0x1416af590  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_IAnimationStanceData_4(void* self);
}

struct EntryOwner
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_IAnimationStanceData_4(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x1416af630  bsanimation/AnimationStanceData.cpp:335
namespace ns_AnimationStanceData_AnimationBoneTransform_ctor {
struct AnimationBoneTransform;

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage) throw();
ArrayCount* BSTArrayBase_ctor(ArrayCount* count) throw();

struct TransformArray
{
    ArrayStorage storage;
    ArrayCount count;

    TransformArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

class StanceReference
{
public:
    StanceReference() throw() : references(0) {}

private:
    uint32_t references;
};

template <class Transform>
class AnimationStanceData : public StanceReference
{
public:
    __forceinline AnimationStanceData() throw() {}
    virtual ~AnimationStanceData();

    AnimationStanceData* AnimationStanceData_AnimationBoneTransform_ctor();

private:
    TransformArray sourceTransforms;
    TransformArray targetTransforms;
};

template <>
AnimationStanceData<AnimationBoneTransform>*
AnimationStanceData<AnimationBoneTransform>::AnimationStanceData_AnimationBoneTransform_ctor()
{
    this->AnimationStanceData::AnimationStanceData();
    return this;
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_ctor

// @f4 0x1416af680  bsanimation/AnimationStanceData.cpp:335
namespace ns_AnimationStanceData_NiPoint3_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *allocator);
extern void BSTArrayBase_ctor(BSTArrayBase *array);

struct AnimationStanceStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;

  AnimationStanceStorage() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&elements);
  }
};


class AnimationStanceDataBase {
public:
  AnimationStanceDataBase() : value(0) {}
  uint32_t value;
};

template <class T> class AnimationStanceData : public AnimationStanceDataBase {
public:
  AnimationStanceData();
  virtual ~AnimationStanceData();
  AnimationStanceStorage first;
  AnimationStanceStorage second;
};

// src: RTTI
template <> AnimationStanceData<NiPoint3>::AnimationStanceData() {}
}   // namespace ns_AnimationStanceData_NiPoint3_ctor

// @f4 0x1416af880  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_AnimationBoneTransform {
class BSFixedString;

extern const void* const AutoRegisterFactory_vftable_AnimationBoneTransform;
extern const void* const AutoRegisterCreator_vftable_AnimationBoneTransform;
void* BSTSingletonImplicit_QInstance_IAnimationStanceData();
void BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(void* creatorMap, const BSFixedString& name, void* creator);

// src: reasoned name (vtables AutoRegisterFactory / AutoRegisterCreator for AnimationStanceData<AnimationBoneTransform>)
const void** ConstructAnimationBoneTransformStanceCreator(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_AnimationBoneTransform;
    const void** registered = creator;
    char* manager = static_cast<char*>(BSTSingletonImplicit_QInstance_IAnimationStanceData());
    BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(manager + 8, arIdentifier, &registered);
    *creator = &AutoRegisterCreator_vftable_AnimationBoneTransform;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_AnimationBoneTransform

// @f4 0x1416af8d0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_NiPoint3 {
template <class T0>
class AnimationStanceData;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IAnimationStanceData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IAnimationStanceData>* creator = this;
        BSTSingletonImplicit_QInstance_IAnimationStanceData()->creators.BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<AnimationStanceData<NiPoint3 >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_NiPoint3

// @f4 0x1416af920  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_AnimationBoneTransform {
struct AnimationBoneTransform;
template <class T0>
class AnimationStanceData;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IAnimationStanceData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    BSTSingletonImplicit_QInstance_IAnimationStanceData()->creators.BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_AnimationBoneTransform

// @f4 0x1416af970  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_NiPoint3 {
template <class T0>
class AnimationStanceData;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IAnimationStanceData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(BSFixedString& key, IBSTCreator<IAnimationStanceData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IAnimationStanceData();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<AnimationStanceData<NiPoint3 >, IAnimationStanceData >, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<IAnimationStanceData>* creator = this;
    BSTSingletonImplicit_QInstance_IAnimationStanceData()->creators.BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_NiPoint3

// @f4 0x1416af9c0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_AnimationStanceFireLocationData_AnimationBoneTransform: construct the array allocator and base, then return it.
void* BSTArray_ctor_AnimationStanceFireLocationData_AnimationBoneTransform(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1416af9e0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_AnimationStanceNodeLocationData_AnimationBoneTransform: construct the array allocator and base, then return it.
void* BSTArray_ctor_AnimationStanceNodeLocationData_AnimationBoneTransform(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1416afab0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_IAnimationStanceData {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_IAnimationStanceData(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_IAnimationStanceData

// @f4 0x1416afae0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_IAnimationStanceData(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_IAnimationStanceData(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1416afd40  bsanimation/AnimationStanceData.cpp:341
namespace ns_AnimationStanceData_AnimationBoneTransform_dtor {
struct Object;

struct Member28_Object
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	BSTArrayHeapAllocator k10;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	Member38_Object k38;
};

extern void* AnimationStanceData_AnimationBoneTransform_vftable[];
extern void* IAnimationStanceData_vftable[];
void BSTArray_Clear_AnimationBoneTransform(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void AnimationStanceData_AnimationBoneTransform_dtor(Object* apThis)
{
	apThis->pVtable = AnimationStanceData_AnimationBoneTransform_vftable;
	BSTArray_Clear_AnimationBoneTransform(&apThis->k28, 1);
	BSTArrayBase_dtor(&apThis->k38);
	BSTArrayHeapAllocator_dtor(&apThis->k28);
	if (apThis->k10.data)
	{
	apThis->k10.Deallocate();
	apThis->u20 = 0;
	}
	BSTArrayBase_dtor(&apThis->u20);
	BSTArrayHeapAllocator_dtor(&apThis->k10);
	apThis->pVtable = IAnimationStanceData_vftable;
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_dtor

// @f4 0x1416afdc0  bsanimation/AnimationStanceData.cpp:341
namespace ns_AnimationStanceData_NiPoint3_dtor {
uint64_t BSTArray_Clear_AnimationStanceFireLocationData_NiPoint3(uint64_t, uint8_t);
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

extern unsigned char AnimationStanceData_NiPoint3_vftable[];
extern unsigned char IAnimationStanceData_vftable[];

uint64_t AnimationStanceData_NiPoint3_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(AnimationStanceData_NiPoint3_vftable);
    BSTArray_Clear_AnimationStanceFireLocationData_NiPoint3((self + 0x28), 1);
    BSTArrayBase_dtor(self + 0x38);
    BSTArrayHeapAllocator_dtor(self + 0x28);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value521 == 0)) {
        BSTArrayHeapAllocator_Deallocate(self + 0x10);
        *reinterpret_cast<uint32_t*>(self + 0x20) = 0;
    }
    BSTArrayBase_dtor(self + 0x20);
    BSTArrayHeapAllocator_dtor(self + 0x10);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IAnimationStanceData_vftable);
    return reinterpret_cast<uintptr_t>(IAnimationStanceData_vftable);
}
}   // namespace ns_AnimationStanceData_NiPoint3_dtor

// @f4 0x1416afe40  bsanimation/AnimationStanceData.cpp:189
namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x30];
    void* ptr30;
};

extern "C" void AnimationStanceFireLocationData_AnimationBoneTransform_dtor(Cls* self)
{
    void* p = self->ptr30;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_dtor

// @f4 0x1416afe80  bsanimation/AnimationStanceData.cpp:189
namespace ns_AnimationStanceFireLocationData_NiPoint3_dtor {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void AnimationStanceFireLocationData_NiPoint3_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_AnimationStanceFireLocationData_NiPoint3_dtor

// @f4 0x1416afed0  bsanimation/AnimationStanceData.cpp:122
// Does nothing (an empty override or callback).
void AnimationStanceNodeLocationData_NiPoint3_dtor()
{
}

// @f4 0x1416afee0
namespace ns_AutoRegisterCreator_dtor_AnimationBoneTransform {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const IBSTCreator_IAnimationStanceData_vftable[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_AnimationBoneTransform

// @f4 0x1416afef0
namespace ns_AutoRegisterCreator_dtor_NiPoint3 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const IBSTCreator_IAnimationStanceData_vftable[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_NiPoint3

// @f4 0x1416aff00
namespace ns_AutoRegisterFactory_dtor_AnimationBoneTransform {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const IBSTCreator_IAnimationStanceData_vftable[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_AnimationBoneTransform

// @f4 0x1416aff10
namespace ns_AutoRegisterFactory_dtor_NiPoint3 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IAnimationStanceData>).
struct IBSTCreator_IAnimationStanceData {
    const void* const* vtable;
};

// vtable of IBSTCreator<IAnimationStanceData> (src: RTTI .?AU?$IBSTCreator@VIAnimationStanceData@@@@)
extern const void* const IBSTCreator_IAnimationStanceData_vftable[];

// src: RTTI (constructor of IBSTCreator<IAnimationStanceData> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IAnimationStanceData(IBSTCreator_IAnimationStanceData* object)
{
    object->vtable = IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_NiPoint3

// @f4 0x1416aff20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationStanceFireLocationData_AnimationBoneTransform {
void BSTArray_Clear_AnimationBoneTransform(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_AnimationStanceFireLocationData_AnimationBoneTransform(void* apArg1)
{
    BSTArray_Clear_AnimationBoneTransform(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416aff50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationStanceNodeLocationData_AnimationBoneTransform {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_AnimationStanceNodeLocationData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::BSTArray_dtor_AnimationStanceNodeLocationData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416b0000
namespace ns_BSTTuple_dtor_AnimationStanceFireLocationData {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct Object {
    char unk00[0x38];
    void* memory;  // 38
};

// src: reasoned (MemoryManager::Deallocate on the heap singleton, constructed on first use); frees the +0x38 buffer. Name unknown.
void BSTTuple_dtor_AnimationStanceFireLocationData(const Object* object)
{
    void* memory = object->memory;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}
}   // namespace ns_BSTTuple_dtor_AnimationStanceFireLocationData

// @f4 0x1416b0170
namespace ns_AnimationStanceData_AnimationBoneTransform_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationStanceData_AnimationBoneTransform_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceData_AnimationBoneTransform_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationStanceData_AnimationBoneTransform_dtor(apArg1, apArg2);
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
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_scalar_deleting_dtor

// @f4 0x1416b01d0
namespace ns_AnimationStanceData_NiPoint3_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationStanceData_NiPoint3_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationStanceData_NiPoint3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationStanceData_NiPoint3_dtor(apArg1, apArg2);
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
}   // namespace ns_AnimationStanceData_NiPoint3_scalar_deleting_dtor

// @f4 0x1416b0230
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_AnimationBoneTransform {
extern const unsigned char IBSTCreator_IAnimationStanceData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);

// AutoRegisterCreator<AnimationStanceData<AnimationBoneTransform>,BSTCreateFactoryManager<BSFixedString,IAnimationStanceData,4> >::`scalar deleting destructor'  // src: PDB 1.10.155
void* AutoRegisterCreator_scalar_deleting_dtor_AnimationStanceData(void* thisPtr, int flags)
{
    *(void**)thisPtr = (void*)IBSTCreator_IAnimationStanceData_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_AnimationBoneTransform

// @f4 0x1416b0280
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_NiPoint3 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<AnimationStanceData<NiPoint3>, BSTCreateFactoryManager<BSFixedString, IAnimationStanceData, 4>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* AutoRegisterCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_NiPoint3

// @f4 0x1416b02d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_AnimationBoneTransform {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class IAnimationStanceData;

// src: RTTI (IBSTCreator<IAnimationStanceData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_AnimationBoneTransform(unsigned int flags);
};

template <>
void* IBSTCreator<IAnimationStanceData>::AutoRegisterFactory_scalar_deleting_dtor_AnimationBoneTransform(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_AnimationBoneTransform

// @f4 0x1416b0320
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_NiPoint3 {
class IAnimationStanceData;

// The engine's heap.  src: modding community (MemoryManager)
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    static void operator delete(void* block) { MemoryManager_Deallocate(&MemoryManager::GetSingleton(), block, false); }

    void* AutoRegisterFactory_scalar_deleting_dtor_NiPoint3(uint32_t flags);
};

// The deleting destructor (vtable slot 0) of the AutoRegisterFactory that creates AnimationStanceData<NiPoint3>,
// written out by hand: the derived destructor is empty, so only the base class part remains.
template <>
void* IBSTCreator<IAnimationStanceData>::AutoRegisterFactory_scalar_deleting_dtor_NiPoint3(uint32_t flags)
{
    this->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_NiPoint3

// @f4 0x1416b0370
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_AnimationBoneTransform {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<AnimationBoneTransform>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_AnimationBoneTransform_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_AnimationBoneTransform

// @f4 0x1416b03c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NiPoint3 {
class IAnimationStanceData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IAnimationStanceData>* BSTDerivedCreator_AnimationStanceData_NiPoint3_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_NiPoint3

// @f4 0x1416b0410
namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_AnimationBoneTransform {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct ReleasedObject
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* secondaryBlock;
};

ReleasedObject* BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_AnimationBoneTransform(ReleasedObject* object, int flags)
{
    void* secondaryBlock = object->secondaryBlock;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, secondaryBlock, false);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416b04a0
namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_AnimationBoneTransform {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_AnimationBoneTransform(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416b04f0

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IAnimationStanceData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IAnimationStanceData>* IBSTCreator_IAnimationStanceData_ScalarDeletingDestructor(IBSTCreator<IAnimationStanceData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IAnimationStanceData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1416b0540
namespace ns_IAnimationStanceData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationStanceData, vtable slot 0 is its scalar deleting destructor)
class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData() {}

	void* IAnimationStanceData_scalar_deleting_dtor(unsigned int flags);
};

void* IAnimationStanceData::IAnimationStanceData_scalar_deleting_dtor(unsigned int flags)
{
	this->IAnimationStanceData::~IAnimationStanceData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IAnimationStanceData_scalar_deleting_dtor

// @f4 0x1416b0590  bsanimation/AnimationStanceData.cpp:365
namespace ns_AnimationStanceData_AnimationBoneTransform_AddFireLocationData_float {
struct AnimationBoneTransformData;



template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class T>
class AnimationStanceFireLocationData
{
public:
    AnimationStanceFireLocationData() : pGrid(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData&);
    void Init(
        const AnimationBoneTransformData&,
        const BSTPoint2<char, BSTPointDefaultOps<char> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&,
        const BSTPoint2<float, BSTPointDefaultOps<float> >&);

    uint64_t transform00;
    uint64_t transform08;
    uint64_t transform10;
    uint64_t transform18;
    uint64_t transform20;
    uint64_t transform28;
    void* pGrid;
};

template <class T>
class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* Data() const { return static_cast<T*>(this->data); }
    template <class K, class V>
    unsigned int Add(K k, V v);

    template <class K>
    unsigned int Find(const K& arKey) const
    {
        unsigned int uiIdx = 0xFFFFFFFFu;
        for (unsigned int i = 0; i < size; ++i)
        {
            if (uiIdx != 0xFFFFFFFFu)
            {
                break;
            }
            if (arKey == Data()[i].first)
            {
                uiIdx = i;
            }
        }
        return uiIdx;
    }
};


template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
    virtual unsigned int AddFireLocationData(
        unsigned int auiFireLocationKey,
        const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0590
template <>
unsigned int AnimationStanceData<AnimationBoneTransform>::AddFireLocationData(
    unsigned int auiFireLocationKey,
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    unsigned int uiIndex = 0xFFFFFFFFu;
    if (FireLocationDataArray.Find(auiFireLocationKey) == 0xFFFFFFFFu)
    {
        uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        FireLocationDataArray.Data()[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    }
    return uiIndex;
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_AddFireLocationData_float

// @f4 0x1416b0650  bsanimation/AnimationStanceData.cpp:382
namespace ns_AnimationStanceData_AnimationBoneTransform_AddFireLocationData {
struct Item
{
    uint8_t unknown000[0x1c];
};

struct Entry
{
    uint8_t unknown000[0x25];
    int8_t unknown025;
    uint8_t unknown026[0x12];
    Item* unknown038;
};

struct Object
{
    uint8_t unknown000[0x28];
    Entry* entries;
};

void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(void* target, Item* item);

void AnimationStanceData_AnimationBoneTransform_AddFireLocationData(Object* object, uint32_t auiFireLocationIndex, const int8_t* arGridLocation, void* arFireLocationTransformData)
{
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(arFireLocationTransformData, &object->entries[auiFireLocationIndex].unknown038[(uint32_t)(arGridLocation[0] * object->entries[auiFireLocationIndex].unknown025 + arGridLocation[1])]);
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_AddFireLocationData

// @f4 0x1416b0680  bsanimation/AnimationStanceData.cpp:365
namespace ns_AnimationStanceData_NiPoint3_AddFireLocationData_float {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};



struct AnimationBoneTransformData;

template <class T>
class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() : uiUnknown20(0) {}
    // The class is not trivial (the array destructor calls an element destructor); its copy is member-wise.
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arOther)
        : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08), uiUnknown10(arOther.uiUnknown10),
          uiUnknown18(arOther.uiUnknown18), uiUnknown20(arOther.uiUnknown20) {}
    void Init(const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20;
};


template <class T> class AnimationStanceNodeLocationData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Key, class Value>
    uint32_t Add(Key aKey, Value aValue);
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }
};


template <class T>
class AnimationStanceData : public IAnimationStanceData {
public:
    virtual void AddNodeLocationData(uint32_t auiNodeLocationKey, const AnimationBoneTransformData* const apTransformData);
    virtual void AddFireLocationData(uint32_t auiFireLocationKey, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const AnimationBoneTransformData& arFireLocationTransformData);
    virtual uint32_t AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);

    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<T> >, BSTArrayHeapAllocator> FireLocationDataArray;
};

// src: PC_PDB_2019 0x1416b0680
template <>
uint32_t AnimationStanceData<NiPoint3>::AddFireLocationData(uint32_t auiFireLocationKey, const AnimationBoneTransformData& arFireLocationTransformData, const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart, const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize)
{
    BSTArray<BSTTuple<uint32_t, AnimationStanceFireLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arr = FireLocationDataArray;
    uint32_t idx = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arr.size && idx == 0xFFFFFFFF; ++i) {
        if (auiFireLocationKey == arr[i].first)
            idx = i;
    }
    if (idx != 0xFFFFFFFF)
        return 0xFFFFFFFF;

    uint32_t uiIndex = FireLocationDataArray.Add(auiFireLocationKey, AnimationStanceFireLocationData<NiPoint3>());
    FireLocationDataArray[uiIndex].second.Init(arFireLocationTransformData, arGridExtents, arGridStart, arGridSize);
    return uiIndex;
}
}   // namespace ns_AnimationStanceData_NiPoint3_AddFireLocationData_float

// @f4 0x1416b0740  bsanimation/AnimationStanceData.cpp:382
namespace ns_AnimationStanceData_NiPoint3_AddFireLocationData {
void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(__int64, __int64, __int64, int);

float AnimationStanceData_NiPoint3_AddFireLocationData(__int64 self, uint32_t auiFireLocationIndex, __int64 arGridLocation, __int64 arFireLocationTransformData)
{
    struct { __int64 q[4]; } lframe;
    uint32_t v1003;
    __int64 v1004;
    uint32_t v1006;
    __int64 v1007;
    uint32_t v1008;
    __int64 v1009;
    __int64 v1010;
    uint32_t v1011;
    uint32_t v1012;
    uint32_t v1013;
    __int64 v1014;
    float v1029;
    float v1030;
    float v1031;
    v1003 = (uint32_t)(auiFireLocationIndex);
    v1006 = (uint32_t)(*(signed char*)((char*)((__int64)(arGridLocation))));
    v1007 = (__int64)v1003 * 6;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 0x28));
    v1008 = (uint32_t)(*(signed char*)((char*)(v1004) + (v1007)*8 + 0x15));
    v1011 = (uint32_t)(v1008 * v1006);
    v1012 = (uint32_t)(*(signed char*)((char*)((__int64)(arGridLocation)) + 1));
    v1013 = (uint32_t)(v1011 + v1012);
    v1014 = (__int64)v1013 + ((__int64)v1013 << 1);
    v1009 = (__int64)(*(__int64*)((char*)(v1004) + (v1007)*8 + 0x28));
    v1010 = (__int64)(__int64)&lframe;
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform((__int64)(arFireLocationTransformData), (__int64)(v1010), (__int64)(arGridLocation), (int)(arFireLocationTransformData));
    v1029 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1030 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1009) + (v1014)*4) = (float)(v1029);
    v1031 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1009) + (v1014)*4 + 4) = (float)(v1030);
    *(float*)((char*)(v1009) + (v1014)*4 + 8) = (float)(v1031);
    return v1031;
}
}   // namespace ns_AnimationStanceData_NiPoint3_AddFireLocationData

// @f4 0x1416b07e0  bsanimation/AnimationStanceData.cpp:222
namespace ns_AnimationStanceFireLocationData_NiPoint3_AddFireLocationData {
void AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform(__int64, __int64, __int64, int);

float AnimationStanceFireLocationData_NiPoint3_AddFireLocationData(__int64 self, __int64 arGridLocation, __int64 arFireLocationTransformData)
{
    struct { __int64 q[4]; } lframe;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    float v1025;
    float v1026;
    float v1027;
    v1004 = (unsigned int)(*(signed char*)((char*)((__int64)(arGridLocation))));
    v1003 = (unsigned int)(*(signed char*)((char*)((__int64)(self)) + 13));
    v1006 = (unsigned int)(v1003 * v1004);
    v1007 = (unsigned int)(*(signed char*)((char*)((__int64)(arGridLocation)) + 1));
    v1010 = (unsigned int)(v1006 + v1007);
    v1011 = (__int64)v1010 + ((__int64)v1010 << 1);
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
    v1008 = (__int64)(__int64)&lframe;
    v1009 = (__int64)(__int64)(arFireLocationTransformData);
    AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform((__int64)(v1009), (__int64)(v1008), (__int64)((__int64)(arFireLocationTransformData)), (int)((int)(v1010)));
    v1025 = (float)(*(float*)((char*)((__int64)&lframe) + 16));
    v1026 = (float)(*(float*)((char*)((__int64)&lframe) + 20));
    *(float*)((char*)(v1005) + (v1011)*4) = (float)(v1025);
    v1027 = (float)(*(float*)((char*)((__int64)&lframe) + 24));
    *(float*)((char*)(v1005) + (v1011)*4 + 8) = (float)(v1027);
    *(float*)((char*)(v1005) + (v1011)*4 + 4) = (float)(v1026);
    return v1027;
}
}   // namespace ns_AnimationStanceFireLocationData_NiPoint3_AddFireLocationData

// @f4 0x1416b0840  bsanimation/AnimationStanceData.cpp:349
namespace ns_AnimationStanceData_AnimationBoneTransform_AddNodeLocationData {
struct AnimationBoneTransform;
struct AnimationBoneTransformData;

template <class T>
class AnimationStanceNodeLocationData {
public:
    uint8_t state[84];
};

template <class Key, class Value>
struct BSTTuple {
    Key key;
    Value value;
};


uint32_t BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform(void* array, uint32_t key, void* location);
void AnimationStanceNodeLocationData_AnimationBoneTransform_Init(void* location, const AnimationBoneTransformData* data);

template <class T>
class AnimationStanceData {
public:
    // src: PC_PDB_2019 0x1416b0840
    virtual void AddNodeLocationData(uint32_t key, const AnimationBoneTransformData* const data);
private:
    uint64_t unused;
    BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

template <class T>
void AnimationStanceData<T>::AddNodeLocationData(uint32_t auiStanceKey, const AnimationBoneTransformData* const aTransformDataArray)
{
    uint32_t index;
    {
        AnimationStanceNodeLocationData<T> location;
        index = BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform(&NodeLocationDataArray, auiStanceKey, &location);
    }
    unsigned char* base = reinterpret_cast<unsigned char*>(NodeLocationDataArray.data) + 4;
    AnimationStanceNodeLocationData_AnimationBoneTransform_Init(base + (size_t)index * 0x58, aTransformDataArray);
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_AddNodeLocationData

// @f4 0x1416b0890  bsanimation/AnimationStanceData.cpp:349
extern uint32_t BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3(uint64_t, uint64_t, uint64_t);
extern void AnimationStanceNodeLocationData_NiPoint3_Init(uint64_t, uint64_t);

void AnimationStanceData_NiPoint3_AddNodeLocationData(int64_t self,uint64_t auiStanceKey,uint64_t aTransformDataArray)
{
  uint32_t niPoint;
  {
    uint8_t buffer38 [48];
    niPoint = BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3((uint64_t)((int64_t *)(self + 0x10)), (uint64_t)(auiStanceKey), (uint64_t)(buffer38));
  }
  AnimationStanceNodeLocationData_NiPoint3_Init((uint64_t)(*(int64_t *)(self + 0x10) + 4 + (uint64_t)niPoint * 0x28), (uint64_t)(aTransformDataArray));
  return;
}

// @f4 0x1416b08e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationStanceFireLocationData_AnimationBoneTransform {
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<AnimationBoneTransform>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416b0920  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationStanceFireLocationData_NiPoint3 {
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceFireLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<uint,AnimationStanceFireLocationData<NiPoint3>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationStanceFireLocationData_NiPoint3

// @f4 0x1416b0960  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationStanceNodeLocationData_AnimationBoneTransform {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416b09a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationStanceNodeLocationData_NiPoint3 {
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3;  // BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintAnimationStanceNodeLocationDataNiPoint3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(BSTTuple<uint,AnimationStanceNodeLocationData<NiPoint3>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationStanceNodeLocationData_NiPoint3

// @f4 0x1416b09f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationStanceFireLocationData_AnimationBoneTransform {
struct MemoryManager;
struct AllocationEntry {
    uint64_t key;
    uint64_t metadata[6];
    void* allocation;
};
struct AllocationArray {
    AllocationEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

extern "C" {
    extern MemoryManager MemoryManager_Instance_cbuffer;
    extern int32_t MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
    void BSTArrayHeapAllocator_Deallocate(AllocationArray*);
}

void BSTArray_Clear_AnimationBoneTransform(AllocationArray* array, bool abFreeMemory)
{
    AllocationEntry* entry = array->entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                void* allocation = entry->allocation;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationStanceFireLocationData_AnimationBoneTransform

// @f4 0x1416b0aa0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationStanceNodeLocationData_AnimationBoneTransform {
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransform;  // BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>

// BSTArray<BSTTuple<uint,AnimationStanceNodeLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>
struct BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintAnimationStanceNodeLocationDataAnimationBoneTransformArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationStanceNodeLocationData_AnimationBoneTransform

// @f4 0x1416b0ae0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_IAnimationStanceData {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_IAnimationStanceData(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_IAnimationStanceData

// @f4 0x1416b0bc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_NiPoint3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern const void* AnimationStanceData_NiPoint3_vftable[];

class IAnimationStanceData;

struct StanceArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

template <class T>
class AnimationStanceData
{
public:
    const void* const* vtable;
    uint32_t refCount;
    StanceArray first;
    StanceArray second;
};

template <class T, class Base>
struct BSTDerivedCreator
{
    virtual void* DeleteThis(uint32_t flags);
    virtual T* Create();
};

// src: RTTI
template <>
AnimationStanceData<NiPoint3>* BSTDerivedCreator<AnimationStanceData<NiPoint3>, IAnimationStanceData>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(AnimationStanceData<NiPoint3>), 0, false);
    if (memory)
    {
        AnimationStanceData<NiPoint3>* data = static_cast<AnimationStanceData<NiPoint3>*>(memory);
        data->refCount = 0;
        data->vtable = AnimationStanceData_NiPoint3_vftable;
        data->first.Construct();
        data->second.Construct();
        return data;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_NiPoint3

// @f4 0x1416b0c50  bssystem/bstcreatefactory.h:111
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_AnimationBoneTransform(void*, IAnimationStanceData* product)
{
    delete product;
}
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c70  bssystem/bstcreatefactory.h:111
#pragma push_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IAnimationStanceData_DESTRUCTOR_DECLARED
#define IAnimationStanceData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_NiPoint3(void*, IAnimationStanceData* product)
{
    delete product;
}
#pragma pop_macro("IAnimationStanceData_DESTRUCTOR_DECLARED")

// @f4 0x1416b0c90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AnimationBoneTransform {

template <class T> struct BSTPoint2 {
    T x, y;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

template <class T> class AnimationStanceFireLocationData {
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart;
    BSTPoint2<float> GridSize;
    T* pFireLocationGridArray;
public:
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, grid, false);
    }
};

template <class A, class B> struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416b0c90
void BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>>, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform>> Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace ns_BSTArray_DestructItems_AnimationBoneTransform

// @f4 0x1416b0d10  bsanimation/AnimationStanceData.cpp:234
namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_GenerateData {
class NiPoint3;
struct AnimationBoneTransform;
extern void AnimationStanceDataUtils_TransformData(const AnimationBoneTransform& arInput, const NiAVObject* apSkeleton,
                         const NiPoint3& arOffset, NiPoint3& arOutput);
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

class NiPoint3 {
public:
    float x, y, z;
    static void* operator new[](size_t bytes) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
    }
};
struct AnimationBoneTransform {
    float rotation[4];
    NiPoint3 translation;
};

template<class T, class Ops = BSTPointDefaultOps<T> > struct BSTPoint2 {
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& point) {
        x = point.x;
        y = point.y;
        return *this;
    }
};
template<class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char> GridExtents;
    BSTPoint2<float> GridStart, GridSize;
    T* pFireLocationGridArray;

    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
                      AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const;
};

template<>
// src: PC_PDB_2019 0x1416b0d10
void AnimationStanceFireLocationData<AnimationBoneTransform>::GenerateData(
    const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset,
    AnimationStanceFireLocationData<NiPoint3>& arFireLocationData) const
{
    AnimationStanceDataUtils_TransformData(FireLocation, apSkeleton, arFireLocationOffset, arFireLocationData.FireLocation);
    arFireLocationData.GridExtents = GridExtents;
    arFireLocationData.GridStart = GridStart;
    arFireLocationData.GridSize = GridSize;
    unsigned count = GridExtents.x * GridExtents.y;
    arFireLocationData.pFireLocationGridArray = count ? new NiPoint3[count] : 0;
    for (unsigned i = 0; i < count; ++i)
        AnimationStanceDataUtils_TransformData(pFireLocationGridArray[i], apSkeleton, arFireLocationOffset,
                      arFireLocationData.pFireLocationGridArray[i]);
}
}   // namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_GenerateData

// @f4 0x1416b0e30  bsanimation/AnimationStanceData.cpp:234
namespace ns_AnimationStanceFireLocationData_NiPoint3_GenerateData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct NiPoint3 {
  float x, y, z;

  static void *operator new[](size_t bytes) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3() {}
  NiPoint3 operator*(float scale) const {
    return NiPoint3(x * scale, y * scale, z * scale);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiAVObject {
  char nodeState[0x6c];
  float m_kLocal_m_fScale;
};
struct StanceGridSize {
  signed char x, y;
  StanceGridSize &operator=(const StanceGridSize &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct StanceGridPair {
  float x, y;
  StanceGridPair &operator=(const StanceGridPair &rhs) {
    x = rhs.x;
    y = rhs.y;
    return *this;
  }
};
struct AnimationStanceGrid {
  NiPoint3 origin;
  StanceGridSize size;
  StanceGridPair first, second;
  NiPoint3 *points;
};

inline NiPoint3 transformPoint(const NiPoint3 &point,
                                const NiAVObject *node,
                                const NiPoint3 &translation) {
  return point * (node ? node->m_kLocal_m_fScale : 1.0f) + translation;
}

// Transforms the origin and samples of an animation stance grid.
void AnimationStanceFireLocationData_NiPoint3_GenerateData(const AnimationStanceGrid &source,
                   const NiAVObject *apSkeleton, const NiPoint3 &arFireLocationOffset,
                   AnimationStanceGrid &arFireLocationData) {
  arFireLocationData.origin = transformPoint(source.origin, apSkeleton, arFireLocationOffset);
  arFireLocationData.size = source.size;
  arFireLocationData.first = source.first;
  arFireLocationData.second = source.second;
  unsigned count = source.size.x * source.size.y;
  arFireLocationData.points = count ? new NiPoint3[count] : 0;
  for (unsigned i = 0; i < count; ++i) {
    const NiPoint3 &point = source.points[i];
    NiPoint3 &target = arFireLocationData.points[i];
    target = transformPoint(point, apSkeleton, arFireLocationOffset);
  }
}
}   // namespace ns_AnimationStanceFireLocationData_NiPoint3_GenerateData

// @f4 0x1416b12b0  bsanimation/AnimationStanceData.cpp:408
namespace ns_AnimationStanceData_AnimationBoneTransform_GenerateFireLocationDataArray {
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Frees a block through the memory manager singleton, initialising it on first use.
inline void Free(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apMemory, false);
}

// src: PC_PDB_2019 AnimationBoneTransform
// src: RTTI NiAVObject

// src: PC_PDB_2019 AnimationStanceFireLocationData
template <class T>
class AnimationStanceFireLocationData;

// Fire location data generated for one stance; owns a heap block.
template <>
class AnimationStanceFireLocationData<NiPoint3>
{
public:
    AnimationStanceFireLocationData() : pData(0) {}
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& arData);
    ~AnimationStanceFireLocationData() { Free(pData); }

    char unk00[0x20];
    void* pData;  // 20
};

template <>
class AnimationStanceFireLocationData<AnimationBoneTransform>
{
public:
    void GenerateData(const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, AnimationStanceFireLocationData<NiPoint3>& arData) const;

    uint64_t unk00[7];
};

// src: PC_PDB_2019 BSTTuple
template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class A, class B>
    uint32_t Add(A a, B b);

    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};


// src: PC_PDB_2019 AnimationStanceData<AnimationBoneTransform>
template <class T>
class AnimationStanceData;

template <>
class AnimationStanceData<AnimationBoneTransform> : public IAnimationStanceData
{
public:
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > OutEntry;
    typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry;

    virtual void GenerateFireLocationDataArray(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry, BSTArrayHeapAllocator>& arFireLocationArray);

    BSTArray<BSTTuple<unsigned int, uint64_t>, BSTArrayHeapAllocator> NodeLocationDataArray;  // 10
    BSTArray<FireEntry, BSTArrayHeapAllocator> FireLocationDataArray;               // 28
};

// src: PC_PDB_2019 0x1416b12b0
void AnimationStanceData<AnimationBoneTransform>::GenerateFireLocationDataArray(unsigned int auiFireLocationKey, const NiAVObject* apSkeleton, const NiPoint3& arFireLocationOffset, BSTArray<OutEntry, BSTArrayHeapAllocator>& arFireLocationArray)
{
    unsigned int uiKeyGroup = auiFireLocationKey & 0xFFFF0000;

    OutEntry* pOut = static_cast<OutEntry*>(arFireLocationArray.data);
    if (pOut)
    {
        uint32_t uiSize = arFireLocationArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pOut[i].second.~AnimationStanceFireLocationData<NiPoint3>();
        arFireLocationArray.size = 0;
    }

    FireEntry* pIter = FireLocationDataArray.begin();
    FireEntry* pEnd = FireLocationDataArray.end();
    for (; pIter != pEnd; ++pIter)
    {
        if (auiFireLocationKey == 0xFFFFFFFF || (pIter->first & 0xFFFF0000) == uiKeyGroup)
        {
            uint32_t uiIndex = arFireLocationArray.Add(auiFireLocationKey == 0xFFFFFFFF ? pIter->first : (unsigned short)pIter->first, AnimationStanceFireLocationData<NiPoint3>());
            pIter->second.GenerateData(apSkeleton, arFireLocationOffset, arFireLocationArray[uiIndex].second);
        }
    }
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_GenerateFireLocationDataArray

// @f4 0x1416b1410  bsanimation/AnimationStanceData.cpp:408
namespace ns_AnimationStanceData_NiPoint3_GenerateFireLocationDataArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// AnimationStanceData<NiPoint3>::GenerateFireLocationDataArray  // src: PC_PDB_2019 0x1416b1410

struct NiAVObject;  // src: PDB 1.10.155

// AnimationStanceFireLocationData<NiPoint3>  // src: PDB 1.10.155
struct FireLocationData {
    char pad[0x20];
    void* pFireLocationGridArray;  // +0x20
};

// BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>  // src: PDB 1.10.155
struct FireLocationTuple {
    uint32_t key;  // +0x00
    char pad[4];
    FireLocationData data;  // +0x08
};

// BSTArray<BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3>>, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct FireLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// AnimationStanceData<NiPoint3>  // src: PDB 1.10.155
struct AnimationStanceData {
    char pad[40];
    FireLocationArray FireLocationDataArray;  // +0x28

    void GenerateFireLocationDataArray(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                       const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray);
};

extern void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned int* fence);
extern void MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, bool freeAll);
extern uint32_t BSTArray_Add_AnimationStanceFireLocationData_NiPoint3(FireLocationArray* array, uint32_t key, FireLocationData* item);
extern void AnimationStanceFireLocationData_NiPoint3_GenerateData(const void* source, const NiAVObject* skeleton, const NiPoint3& offset,
                          FireLocationData* dest);

void AnimationStanceData::GenerateFireLocationDataArray(uint32_t auiFireLocationKey, const NiAVObject* apSkeleton,
                                        const NiPoint3& arFireLocationOffset, FireLocationArray* arFireLocationArray)
{
    const NiAVObject* skeleton = apSkeleton;
    uint32_t keyHigh = auiFireLocationKey & 0xFFFF0000;
    FireLocationTuple* outBuffer = (FireLocationTuple*)arFireLocationArray->data;
    if (arFireLocationArray->data != nullptr)
    {
        uint32_t count = arFireLocationArray->size;
        if (arFireLocationArray->size != 0)
        {
            void** entry = (void**)((char*)outBuffer + 0x28);
            int64_t remaining = count;
            do
            {
                void* ptr = *entry;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, false);
                entry = (void**)((char*)entry + 0x30);
            } while (--remaining != 0);
            skeleton = apSkeleton;
        }
        arFireLocationArray->size = 0;
    }

    uint32_t srcCount1 = this->FireLocationDataArray.size;
    char* pBuffer = srcCount1 == 0 ? nullptr : (char*)this->FireLocationDataArray.data;
    uint32_t srcCount2 = this->FireLocationDataArray.size;
    char* pEnd = srcCount2 == 0 ? nullptr : (char*)this->FireLocationDataArray.data + (uint64_t)srcCount2 * 48;
    if (pBuffer != pEnd)
    {
        for (;;)
        {
            if (auiFireLocationKey == 0xFFFFFFFF ||
                ((*(uint32_t*)pBuffer & 0xFFFF0000) == keyHigh))
            {
                uint32_t foundKey = auiFireLocationKey == 0xFFFFFFFF ? *(uint32_t*)pBuffer : *(uint16_t*)pBuffer;
                FireLocationData item;
                item.pFireLocationGridArray = nullptr;
                uint32_t index = BSTArray_Add_AnimationStanceFireLocationData_NiPoint3(arFireLocationArray, foundKey, &item);
                AnimationStanceFireLocationData_NiPoint3_GenerateData(pBuffer + 8, skeleton, arFireLocationOffset,
                              (FireLocationData*)((char*)arFireLocationArray->data + (uint64_t)index * 48 + 8));
            }
            pBuffer += 48;
            if (pBuffer == pEnd)
                return;
        }
    }
}
}   // namespace ns_AnimationStanceData_NiPoint3_GenerateFireLocationDataArray

// @f4 0x1416b1570  bsanimation/AnimationStanceData.cpp:392
namespace ns_AnimationStanceData_AnimationBoneTransform_GenerateNodeLocationDataArray {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	bool SetSize(unsigned int auiSize);

	unsigned int GetSize() const { return size; }
	T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
	const T& operator[](unsigned int i) const { return this->data[i]; }
};

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO



template <class T>
class AnimationStanceNodeLocationData
{
public:
	T Locations[3];
};

namespace AnimationStanceDataUtils
{
	void TransformData(const AnimationBoneTransform& arSource, const NiAVObject* apSkeleton, const NiPoint3& arOffset, NiPoint3& arResult);
}

class IAnimationStanceData
{
public:
	virtual ~IAnimationStanceData();
	virtual void AddNodeLocationData();
	virtual void Unk02();
	virtual void Unk03();
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray) = 0;

	unsigned int uiRefCount;
};

template <class T>
class AnimationStanceData : public IAnimationStanceData
{
public:
	virtual void GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray);

	BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<T> >, BSTArrayHeapAllocator> NodeLocationDataArray;
};

// src: PC_PDB_2019 0x1416b1570
template <class T>
void AnimationStanceData<T>::GenerateNodeLocationDataArray(const NiAVObject* apSkeleton, BSTArray<BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>& arNodeLocationArray)
{
	arNodeLocationArray.SetSize(NodeLocationDataArray.GetSize());
	for (unsigned int i = 0; i < NodeLocationDataArray.GetSize(); ++i)
	{
		arNodeLocationArray[i].first = NodeLocationDataArray[i].first;
		const AnimationStanceNodeLocationData<T>& rSource = NodeLocationDataArray[i].second;
		AnimationStanceNodeLocationData<NiPoint3>& rResult = arNodeLocationArray[i].second;
		for (unsigned int j = 0; j < 3; ++j)
		{
			AnimationStanceDataUtils::TransformData(rSource.Locations[j], apSkeleton, NiPoint3_ZERO, rResult.Locations[j]);
		}
	}
}

template class AnimationStanceData<AnimationBoneTransform>;
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_GenerateNodeLocationDataArray

// @f4 0x1416b1650  bsanimation/AnimationStanceData.cpp:392
struct Rest {
    uint32_t words[9];
};

struct Entry40 {
    uint32_t id;
    Rest rest;
};

struct SourceList {
    uint8_t pad0[0x10];
    Entry40* data;
    uint8_t pad1[0x8];
    uint32_t count;
};

struct DestList {
    Entry40* data;
};

void BSTArray_SetSize_AnimationStanceNodeLocationData(DestList* dest, uint32_t count);
void AnimationStanceNodeLocationData_NiPoint3_GenerateData(const Rest* source, void* context, Rest* dest);

void AnimationStanceData_NiPoint3_GenerateNodeLocationDataArray(SourceList* source, void* context, DestList* dest)
{
    BSTArray_SetSize_AnimationStanceNodeLocationData(dest, source->count);
    for (uint32_t i = 0; i < source->count; ++i) {
        dest->data[i].id = source->data[i].id;
        AnimationStanceNodeLocationData_NiPoint3_GenerateData(&source->data[i].rest, context, &dest->data[i].rest);
    }
}

// @f4 0x1416b16e0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IAnimationStanceData>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IAnimationStanceData>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIAnimationStanceDataEntry* BSFixedStringIBSTCreatorIAnimationStanceDataEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entries)
{
    BSFixedStringIBSTCreatorIAnimationStanceDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1416b1740  bsanimation/AnimationStanceData.cpp:428
namespace ns_AnimationStanceData_AnimationBoneTransform_GetType {
extern char AnimationStanceDataType_AnimationBoneTransform;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceData_AnimationBoneTransform_GetType() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceData_AnimationBoneTransform_GetType() const
{
    return &AnimationStanceDataType_AnimationBoneTransform;
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_GetType

// @f4 0x1416b1750  bsanimation/AnimationStanceData.cpp:428
namespace ns_AnimationStanceData_NiPoint3_GetType {
extern char AnimationStanceDataType_NiPoint3;

class BGSProcedureRangeExecState
{
public:
    const void* AnimationStanceData_NiPoint3_GetType() const;
};

const void* BGSProcedureRangeExecState::AnimationStanceData_NiPoint3_GetType() const
{
    return &AnimationStanceDataType_NiPoint3;
}
}   // namespace ns_AnimationStanceData_NiPoint3_GetType

// @f4 0x1416b1760  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_IAnimationStanceData(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x1416b1780  bsanimation/AnimationStanceData.cpp:200
namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_Init {
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static MemoryManager* GetSingleton();
protected:
    static void UpdateInitState(char* state, unsigned int* initStatus);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
inline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct AnimationBoneTransform {
    float components[7];
    static void* operator new[](size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }
};
struct AnimationBoneTransformData;
namespace AnimationStanceDataUtils {
    void ConvertTransformData(const AnimationBoneTransformData& source, AnimationBoneTransform& dest);
}

template <class T, class Ops> class BSTPoint2 {
public:
    T x, y;
    BSTPoint2& operator=(const BSTPoint2& other) { x = other.x; y = other.y; return *this; }
};

template <class T> class AnimationStanceFireLocationData {
public:
    T FireLocation;
    BSTPoint2<char, BSTPointDefaultOps<char> > GridExtents;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridStart;
    BSTPoint2<float, BSTPointDefaultOps<float> > GridSize;
    T* pFireLocationGridArray;
    void Init(const AnimationBoneTransformData& arFireLocationTransformData,
        const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
        const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize);
};

// src: PC_PDB_2019 0x1416b1780
template <>
void AnimationStanceFireLocationData<AnimationBoneTransform>::Init(
    const AnimationBoneTransformData& arFireLocationTransformData,
    const BSTPoint2<char, BSTPointDefaultOps<char> >& arGridExtents,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridStart,
    const BSTPoint2<float, BSTPointDefaultOps<float> >& arGridSize) {
    AnimationStanceDataUtils::ConvertTransformData(arFireLocationTransformData, FireLocation);
    GridExtents = arGridExtents;
    GridStart = arGridStart;
    GridSize = arGridSize;
    unsigned int count = GridExtents.x * GridExtents.y;
    if (count != 0) {
        pFireLocationGridArray = new AnimationBoneTransform[count];
        memset(pFireLocationGridArray, 0, sizeof(AnimationBoneTransform) * count);
    }
}
}   // namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_Init

// @f4 0x1416b1b90  bsanimation/AnimationStanceData.cpp:129
// Fills the three points of a triangle-like record (12 bytes each) from three source entries (32 bytes each):
// each entry is converted by AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform and the point part of the result is kept. Real names unknown.

// src: Gamebryo (NiPoint3)
struct LocalNiPoint3
{
    LocalNiPoint3& operator=(const LocalNiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

struct Converted
{
    char unk00[0x10];
    LocalNiPoint3 point;   // 10
    float unk1c;               // 1c
};

struct Source
{
    Converted AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform() const;

    char data[0x20];
};

struct Triangle
{
    void SetPoints(const Source* sources);

    LocalNiPoint3 points[3];     // 00
};

void Triangle::SetPoints(const Source* sources)
{
    for (int i = 0; i < 3; ++i) {
        Converted converted = sources[i].AnimationStanceDataUtils_ConvertTransformData_AnimationBoneTransform();
        points[i] = converted.point;
    }
}

// @f4 0x1416b1c20  bsanimation/AnimationStanceData.cpp:437
namespace ns_AnimationStanceData_AnimationBoneTransform_LoadBinary {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);



template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<AnimationBoneTransform> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<AnimationBoneTransform> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<AnimationBoneTransform> value);
extern unsigned BSTArray_Add_AnimationStanceFireLocationData_AnimationBoneTransform(FireArray* self, unsigned key, AnimationStanceFireLocationData<AnimationBoneTransform> value);
extern void AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1c20
bool AnimationStanceData<AnimationBoneTransform>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = BSTArray_Add_AnimationStanceNodeLocationData_AnimationBoneTransform(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<AnimationBoneTransform>());
        AnimationBoneTransform* t = reinterpret_cast<AnimationBoneTransform*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(AnimationBoneTransform));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = BSTArray_Add_AnimationStanceFireLocationData_AnimationBoneTransform(fires, uistanceKey, AnimationStanceFireLocationData<AnimationBoneTransform>());
        AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace ns_AnimationStanceData_AnimationBoneTransform_LoadBinary

// @f4 0x1416b1e30  bsanimation/AnimationStanceData.cpp:437
namespace ns_AnimationStanceData_NiPoint3_LoadBinary {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager* self, void* apMem, bool abAlignmentRequired);



template <class T> class AnimationStanceNodeLocationData {
public:
    AnimationStanceNodeLocationData() {}
    AnimationStanceNodeLocationData(const AnimationStanceNodeLocationData& o) {
        for (int i = 0; i < 3; ++i)
            nodeLocationArray[i] = o.nodeLocationArray[i];
    }
    T nodeLocationArray[3];
};

template <class T> class AnimationStanceFireLocationData {
public:
    AnimationStanceFireLocationData() { pFireLocationGridArray = 0; }
    AnimationStanceFireLocationData(const AnimationStanceFireLocationData& o) : FireLocation(o.FireLocation), pFireLocationGridArray(o.pFireLocationGridArray) {
        gridExtents[0] = o.gridExtents[0];
        gridExtents[1] = o.gridExtents[1];
        for (int i = 0; i < 4; ++i)
            grid[i] = o.grid[i];
    }
    ~AnimationStanceFireLocationData() {
        T* grid = pFireLocationGridArray;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, grid, false);
    }
    T FireLocation;
    char gridExtents[2];
    float grid[4];
    T* pFireLocationGridArray;
};

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<unsigned int, AnimationStanceNodeLocationData<NiPoint3> > NodeEntry;
typedef BSTTuple<unsigned int, AnimationStanceFireLocationData<NiPoint3> > FireEntry;

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct FireArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void DestructItems(unsigned start, unsigned count) {
        FireEntry* first = static_cast<FireEntry*>(data) + start;
        for (unsigned i = 0; i < count; ++i)
            first[i].~FireEntry();
    }
    __forceinline void Clear() {
        if (data) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

extern unsigned BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3(NodeArray* self, unsigned key, AnimationStanceNodeLocationData<NiPoint3> value);
extern unsigned BSTArray_Add_AnimationStanceFireLocationData_NiPoint3(FireArray* self, unsigned key, AnimationStanceFireLocationData<NiPoint3> value);
extern void AnimationStanceFireLocationData_NiPoint3_LoadBinary(void* self, NiBinaryStream& arStream);

class IAnimationStanceData {
public:
    virtual ~IAnimationStanceData();
    virtual bool LoadBinary(NiBinaryStream& arStream) = 0;
};

template <class T> class AnimationStanceData : public IAnimationStanceData {
public:
    char pad[8];
    NodeArray NodeLocationDataArray;
    FireArray FireLocationDataArray;
    virtual bool LoadBinary(NiBinaryStream& arStream);
};

template <>
// src: PC_PDB_2019 0x1416b1e30
bool AnimationStanceData<NiPoint3>::LoadBinary(NiBinaryStream& arStream)
{
    unsigned int uiloadVersion = 1;
    arStream.Read(&uiloadVersion, 4);
    unsigned int uinodeLocationDataCount = 0;
    arStream.Read(&uinodeLocationDataCount, 4);
    if (NodeLocationDataArray.data)
        NodeLocationDataArray.size = 0;
    for (unsigned int i = 0; i < uinodeLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        size_t idx = BSTArray_Add_AnimationStanceNodeLocationData_NiPoint3(&NodeLocationDataArray, uistanceKey, AnimationStanceNodeLocationData<NiPoint3>());
        NiPoint3* t = reinterpret_cast<NiPoint3*>(
            reinterpret_cast<char*>(&static_cast<NodeEntry*>(NodeLocationDataArray.data)->second) + idx * sizeof(NodeEntry));
        for (int j = 0; j < 3; ++j)
            arStream.Read(&t[j], sizeof(NiPoint3));
    }
    unsigned int uifireLocationDataCount = 0;
    arStream.Read(&uifireLocationDataCount, 4);
    FireArray* fires = &FireLocationDataArray;
    fires->Clear();
    for (unsigned int i = 0; i < uifireLocationDataCount; ++i) {
        unsigned int uistanceKey = 0;
        arStream.Read(&uistanceKey, 4);
        unsigned idx = BSTArray_Add_AnimationStanceFireLocationData_NiPoint3(fires, uistanceKey, AnimationStanceFireLocationData<NiPoint3>());
        AnimationStanceFireLocationData_NiPoint3_LoadBinary(&static_cast<FireEntry*>(fires->data)[idx].second, arStream);
    }
    return true;
}
}   // namespace ns_AnimationStanceData_NiPoint3_LoadBinary

// @f4 0x1416b2040  bsanimation/AnimationStanceData.cpp:252
namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary {
// The MemoryManager singleton state used by array allocations.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// BSTPoint2<char, BSTPointDefaultOps<char>>::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155


struct AnimationBoneTransform {   // src: PDB 1.10.155 (name and size; fields reasoned)
    float translate[3];
    float rotation[4];

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<int, BSTPointDefaultOps> GridStart;
    BSTPoint2<int, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PDB 1.10.155
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T temp;   // the single element is read only to advance the stream
            arStream->Read(&temp, sizeof(T));
            GridExtents.x = BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
            GridExtents.y = BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<AnimationBoneTransform>;
}   // namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary

// @f4 0x1416b21f0  bsanimation/AnimationStanceData.cpp:252
namespace ns_AnimationStanceFireLocationData_NiPoint3_LoadBinary {
// The MemoryManager singleton state used by array allocations.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// BSTPoint2<char, BSTPointDefaultOps<char> >::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155


struct NiPoint3 {   // src: PDB 1.10.155
    float x;
    float y;
    float z;

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<float, BSTPointDefaultOps> GridStart;
    BSTPoint2<float, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PC_PDB_2019 0x1416b21f0
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T temp;   // the single element is read only to advance the stream
            arStream->Read(&temp, sizeof(T));
            GridExtents.x = BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
            GridExtents.y = BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<NiPoint3>;
}   // namespace ns_AnimationStanceFireLocationData_NiPoint3_LoadBinary

// @f4 0x1416b23a0  bsanimation/AnimationStanceData.cpp:148
struct CountingRecordStream {
  void **vtable;
  uint64_t transferred;
};

// src: reasoned transfer of three consecutive 28-byte records.
void TransferThreeRecords(void *records, CountingRecordStream *stream) {
  uint8_t *record = static_cast<uint8_t *>(records);
  uint64_t remaining = 3;
  do {
    typedef uint64_t (*Transfer)(CountingRecordStream *, void *, uint64_t);
    uint64_t transferred =
        reinterpret_cast<Transfer>(stream->vtable[5])(stream, record, 0x1C);
    record += 0x1C;
    stream->transferred += transferred;
  } while (--remaining);
}

// @f4 0x1416b23f0  bsanimation/AnimationStanceData.cpp:148
namespace ns_AnimationStanceNodeLocationData_NiPoint3_LoadBinary {
// The stream's vtable, addressed by the read slot.  src: reasoned name
struct StreamVtable {
    void* pad00[5];
    size_t (*read)(void* self, void* dest, size_t size);   // +0x28
};

// The stream being read.  src: reasoned name
struct NiBinaryStream {
    StreamVtable* vtable;   // +0x00
    char* m_uiAbsoluteCurrentPos;         // +0x08
};

// Reads three twelve-byte records into the destination.
void AnimationStanceNodeLocationData_NiPoint3_LoadBinary(char* dest, NiBinaryStream* arStream)
{
    int64_t count = 3;
    do {
        size_t size = arStream->vtable->read(arStream, dest, 12);
        dest += 12;
        arStream->m_uiAbsoluteCurrentPos += size;
    } while (--count != 0);
}
}   // namespace ns_AnimationStanceNodeLocationData_NiPoint3_LoadBinary

// @f4 0x1416b24f0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IAnimationStanceData {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_IAnimationStanceData(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_IAnimationStanceData(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IAnimationStanceData

// @f4 0x1416b2510  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IAnimationStanceData_4 {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IAnimationStanceData_4(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IAnimationStanceData_4

// @f4 0x1416b25d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_IAnimationStanceData_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IAnimationStanceData_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2

// @f4 0x1416b2720  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_uint64(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash_IAnimationStanceData_4(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl_IAnimationStanceData_4(Container* self, void** aKey, void* aValue)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC_uint64(&hashed, *aKey, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(self, self->field_d8, hash, aKey, aValue, &result);
    while (!found) {
        BSTScatterTableBase_Rehash_IAnimationStanceData_4(self);
        found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData(self, self->field_d8, hash, aKey, aValue, &result);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationStanceData_2

// @f4 0x1416b27b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_AnimationStanceNodeLocationData {
// BSTArrayHeapAllocator::Allocate (0x141b10ff0) and ::Reallocate (0x141b11070) are not declared on the allocator in
// the shared BSTArray.h yet, so they are called through their address placeholders.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// The positions of the stance nodes.  src: PC_PDB_2019 (class layout)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    // The engine declares this empty destructor (0x1416afed0); the array code is built around it.
    ~AnimationStanceNodeLocationData() {}

    T NodeLocationArray[3];
};

// src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1416b27b0
template bool BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_SetSize_AnimationStanceNodeLocationData

// @f4 0x142ae0be0  bsanimation/AnimationStanceData.cpp:21
namespace ns_init_AnimationStanceDataType_AnimationBoneTransform {
class BSFixedString;
extern BSFixedString AnimationStanceDataType_AnimationBoneTransform;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDataType_AnimationBoneTransform();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "AnimationBoneTransform" string literal.
void InitializeAnimationBoneTransformFixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDataType_AnimationBoneTransform, "AnimationBoneTransform");
    atexit_atonexit(atexit_AnimationStanceDataType_AnimationBoneTransform);
}
}   // namespace ns_init_AnimationStanceDataType_AnimationBoneTransform

// @f4 0x142ae0c10  bsanimation/AnimationStanceData.cpp:20
namespace ns_init_AnimationStanceDataType_NiPoint3 {
class BSFixedString;
extern BSFixedString AnimationStanceDataType_NiPoint3;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_AnimationStanceDataType_NiPoint3();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "NiPoint3" string literal.
void InitializeNiPoint3FixedString()
{
    BSFixedString_ctor_char(&AnimationStanceDataType_NiPoint3, "NiPoint3");
    atexit_atonexit(atexit_AnimationStanceDataType_NiPoint3);
}
}   // namespace ns_init_AnimationStanceDataType_NiPoint3

// @f4 0x142bfc6b0
namespace ns_atexit_AnimationStanceDataType_AnimationBoneTransform {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDataType_AnimationBoneTransform;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDataType_AnimationBoneTransform() { BSFixedString_dtor(&AnimationStanceDataType_AnimationBoneTransform); }
}   // namespace ns_atexit_AnimationStanceDataType_AnimationBoneTransform

// @f4 0x142bfc6c0
namespace ns_atexit_AnimationStanceDataType_NiPoint3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AnimationStanceDataType_NiPoint3;
void BSFixedString_dtor(void *object);

void atexit_AnimationStanceDataType_NiPoint3() { BSFixedString_dtor(&AnimationStanceDataType_NiPoint3); }
}   // namespace ns_atexit_AnimationStanceDataType_NiPoint3

// @f4 0x142bfc6d0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAnimationStanceData_vftable;
extern void* registerAnimationStanceData_AnimationBoneTransform;

void atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_AnimationBoneTransform()
{
    registerAnimationStanceData_AnimationBoneTransform = &IBSTCreator_IAnimationStanceData_vftable;
}

// @f4 0x142bfc6e0
namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IAnimationStanceData_vftable;
extern void* registerAnimationStanceData_NiPoint3;

void atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3()
{
    registerAnimationStanceData_NiPoint3 = &IBSTCreator_IAnimationStanceData_vftable;
}
}   // namespace ns_atexit_AnimationStanceDataUtils_InitSDM_registerAnimationStanceData_NiPoint3
