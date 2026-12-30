// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbCustomIdSelector.h"
#include "types/hkbEventPayload.h"

// @f4 0x141f49a00  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:38


class hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_();
    char pad08[0x98 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorSimpleTypes : public hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_
{
public:
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorSimpleTypes();
    char pad98[0xb8 - 0x98];
    hkStringPtr m_simpleTypeHkStringPtr;    // 0xb8
    char padc0[0x100 - 0xc0];
};

// src: PC_PDB_2019 0x141f49a00
hkbCustomTestGeneratorSimpleTypes::hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag_(flag), m_simpleTypeHkStringPtr(flag)
{
}

// @f4 0x141f49b10  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:63
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor {
// A behavior graph node that produces a pose.  src: PC_PDB_2019 (class name)
class hkbGenerator : public hkReferencedObject {
};
// A behavior graph node that changes a pose.  src: PC_PDB_2019 (class name)
class hkbModifier : public hkReferencedObject {
};
// A test generator with members of many Havok types.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorComplexTypes : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorComplexTypes(const hkbCustomTestGeneratorComplexTypes& gen);
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkUint8 m_complexTypes[0x170];
};

// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name, field names and types of 0x141f49b10)
struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    // src: PC_PDB_2019 0x141f49b10
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;                                                            // +180
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;                                                // +188
    hkbModifier* m_nestedTypeHkbModifierPtr;                                                              // +190
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;                                                  // +198
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;                                              // +1A0
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;                                  // +1A8
    hkArray<bool, hkContainerHeapAllocator> m_nestedTypeArrayBool;                                        // +1B0
    hkArray<hkBool, hkContainerHeapAllocator> m_nestedTypeArrayHkBool;                                    // +1C0
    hkArray<const char*, hkContainerHeapAllocator> m_nestedTypeArrayCString;                              // +1D0
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_nestedTypeArrayHkStringPtr;                          // +1E0
    hkArray<signed char, hkContainerHeapAllocator> m_nestedTypeArrayHkInt8;                               // +1F0
    hkArray<short, hkContainerHeapAllocator> m_nestedTypeArrayHkInt16;                                    // +200
    hkArray<int, hkContainerHeapAllocator> m_nestedTypeArrayHkInt32;                                      // +210
    hkArray<unsigned char, hkContainerHeapAllocator> m_nestedTypeArrayHkUint8;                            // +220
    hkArray<unsigned short, hkContainerHeapAllocator> m_nestedTypeArrayHkUint16;                          // +230
    hkArray<unsigned int, hkContainerHeapAllocator> m_nestedTypeArrayHkUint32;                            // +240
    hkArray<float, hkContainerHeapAllocator> m_nestedTypeArrayHkReal;                                     // +250
    hkArray<hkbGenerator*, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorPtr;                    // +260
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_nestedTypeArrayHkbGeneratorRefPtr;        // +270
    hkArray<hkbModifier*, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierPtr;                      // +280
    hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator> m_nestedTypeArrayHkbModifierRefPtr;          // +290
    hkArray<hkbCustomIdSelector*, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorPtr;      // +2A0
    hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator> m_nestedTypeArrayHkbCustomIdSelectorRefPtr;  // +2B0
};

// src: PC_PDB_2019 0x141f49b10
hkbCustomTestGeneratorNestedTypesBase::hkbCustomTestGeneratorNestedTypesBase(
    const hkbCustomTestGeneratorNestedTypesBase& gen) :
    hkbCustomTestGeneratorComplexTypes(gen), m_nestedTypeHkbGeneratorPtr(gen.m_nestedTypeHkbGeneratorPtr),
    m_nestedTypeHkbGeneratorRefPtr(gen.m_nestedTypeHkbGeneratorRefPtr),
    m_nestedTypeHkbModifierPtr(gen.m_nestedTypeHkbModifierPtr),
    m_nestedTypeHkbModifierRefPtr(gen.m_nestedTypeHkbModifierRefPtr),
    m_nestedTypeHkbCustomIdSelectorPtr(gen.m_nestedTypeHkbCustomIdSelectorPtr),
    m_nestedTypeHkbCustomIdSelectorRefPtr(gen.m_nestedTypeHkbCustomIdSelectorRefPtr)
{
    m_nestedTypeArrayBool = gen.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = gen.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = gen.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = gen.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = gen.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = gen.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = gen.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = gen.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = gen.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = gen.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = gen.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = gen.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = gen.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = gen.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = gen.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = gen.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor

// @f4 0x141f4adf0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:110
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbCustomTestGeneratorNestedTypes_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A test generator with pointer, counted-pointer and array members.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorNestedTypesBase : public hkReferencedObject {
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase();
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& gen);
    // src: PC_PDB_2019 (bound name)
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& other);
    uint8_t pad10[0x2b0];
};

// A test generator that also holds nested-types objects.  src: PC_PDB_2019 (class name)
struct hkbCustomTestGeneratorNestedTypes : public hkbCustomTestGeneratorNestedTypesBase {
    // src: PC_PDB_2019 0x141f4adf0
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes& gen);

    hkbCustomTestGeneratorNestedTypesBase m_nestedTypeStruct;                                       // +2C0
    hkArray<hkbCustomTestGeneratorNestedTypesBase, hkContainerHeapAllocator> m_nestedTypeArrayStruct;  // +580
};

// src: PC_PDB_2019 0x141f4adf0
hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes& gen) :
    hkbCustomTestGeneratorNestedTypesBase(gen)
{
    m_nestedTypeStruct = gen.m_nestedTypeStruct;
    m_nestedTypeArrayStruct = gen.m_nestedTypeArrayStruct;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f4af90  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:118
namespace ns_hkbCustomTestGeneratorNestedTypes_ctor_hkFinishLoadedObjectFlag {

// src: RTTI
class hkbCustomTestGeneratorNestedTypesBase
{
public:
    hkbCustomTestGeneratorNestedTypesBase(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad08[0x2c0 - 8];
};

// src: RTTI
class hkbCustomTestGeneratorNestedTypes : public hkbCustomTestGeneratorNestedTypesBase
{
public:
    hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag flag);
    virtual ~hkbCustomTestGeneratorNestedTypes();
    hkbCustomTestGeneratorNestedTypesBase m_nestedTypeStruct;   // 0x2c0
};

// src: PC_PDB_2019 0x141f4af90
hkbCustomTestGeneratorNestedTypes::hkbCustomTestGeneratorNestedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorNestedTypesBase(flag), m_nestedTypeStruct(flag)
{
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4afd0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:124
namespace ns_hkbCustomTestGeneratorBoneTypes_ctor {
extern void hkString_memCpy(void* destination, const void* source, int bytes);

struct hkbCustomTestGeneratorNestedTypes {
    virtual ~hkbCustomTestGeneratorNestedTypes();
    hkbCustomTestGeneratorNestedTypes(const hkbCustomTestGeneratorNestedTypes&);
    char nestedFields[1416];
};
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject {
public:
    hkbVariableBindingSet* m_variableBindingSet;
    char bindingState[24];
};
class hkbBoneWeightArray : public hkbBindable {
public:
    hkArray<float> m_boneWeights;
    hkbBoneWeightArray(const hkbBoneWeightArray&);
};
class hkbBoneIndexArray : public hkbBindable {
public:
    hkArray<short> m_boneIndices;
    hkbBoneIndexArray(const hkbBoneIndexArray&);
};
struct hkbCustomTestGeneratorBoneTypes : hkbCustomTestGeneratorNestedTypes {
    bool m_boneHiddenTypeCopyStart;
    short m_oldBoneIndex, m_oldBoneIndexNoVar, m_boneIndex, m_boneIndexNoVar;
    short m_boneChainIndex0, m_boneChainIndex1, m_boneChainIndex2;
    short m_boneContractIndex0, m_boneContractIndex1, m_boneContractIndex2;
    bool m_boneHiddenTypeCopyEnd;
    hkRefPtr<hkbBoneWeightArray> m_boneWeightArray;
    hkRefPtr<hkbBoneIndexArray> m_boneIndexArray;
    hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes&);
    virtual ~hkbCustomTestGeneratorBoneTypes();
};
// src: PC_PDB_2019 0x141f4afd0
hkbCustomTestGeneratorBoneTypes::hkbCustomTestGeneratorBoneTypes(const hkbCustomTestGeneratorBoneTypes& gen)
    : hkbCustomTestGeneratorNestedTypes(gen)
{
    hkString_memCpy(&m_boneHiddenTypeCopyStart, &gen.m_boneHiddenTypeCopyStart, 23);
    if (gen.m_boneWeightArray && gen.m_boneWeightArray->m_variableBindingSet)
        m_boneWeightArray.setAndDontIncrementRefCount(new hkbBoneWeightArray(*gen.m_boneWeightArray));
    else
        m_boneWeightArray = gen.m_boneWeightArray;
    if (gen.m_boneIndexArray && gen.m_boneIndexArray->m_variableBindingSet)
        m_boneIndexArray.setAndDontIncrementRefCount(new hkbBoneIndexArray(*gen.m_boneIndexArray));
    else
        m_boneIndexArray = gen.m_boneIndexArray;
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_ctor

// @f4 0x141f4b3f0  Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator.cpp:184
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f4b3f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag);
    virtual ~hkbCustomTestGeneratorBoneTypes();
    uint8_t pad08[0x5b8];
};


class hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag);

    void* m_annotatedTypeCStringFilename;   // 5C0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrFilename;   // 5C8
    void* m_annotatedTypeCStringScript;   // 5D0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrScript;   // 5D8
    void* m_annotatedTypeCStringBoneAttachment;   // 5E0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrBoneAttachment;   // 5E8
    void* m_annotatedTypeCStringLocalFrame;   // 5F0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrLocalFrame;   // 5F8
    bool m_annotatedHiddenTypeCopyStart;   // 600
    int m_annotatedTypeHkInt32EventID;   // 604
    int m_annotatedTypeHkInt32VariableIndex;   // 608
    int m_annotatedTypeHkInt32AttributeIndex;   // 60C
    float m_annotatedTypeHkRealTime;   // 610
    bool m_annotatedTypeBoolNoVar;   // 614
    uint8_t m_annotatedTypeHkBoolNoVar[0x1];   // 615 hkBool
    char m_annotatedTypeHkInt8NoVar;   // 616
    short m_annotatedTypeHkInt16NoVar;   // 618
    int m_annotatedTypeHkInt32NoVar;   // 61C
    unsigned char m_annotatedTypeHkUint8NoVar;   // 620
    unsigned short m_annotatedTypeHkUint16NoVar;   // 622
    unsigned int m_annotatedTypeHkUint32NoVar;   // 624
    float m_annotatedTypeHkRealNoVar;   // 628
    bool m_annotatedTypeBoolOutput;   // 62C
    uint8_t m_annotatedTypeHkBoolOutput[0x1];   // 62D hkBool
    char m_annotatedTypeHkInt8Output;   // 62E
    short m_annotatedTypeHkInt16Output;   // 630
    int m_annotatedTypeHkInt32Output;   // 634
    unsigned char m_annotatedTypeHkUint8Output;   // 638
    unsigned short m_annotatedTypeHkUint16Output;   // 63A
    unsigned int m_annotatedTypeHkUint32Output;   // 63C
    float m_annotatedTypeHkRealOutput;   // 640
    bool m_annotatedHiddenTypeBool;   // 644
    uint8_t m_annotatedHiddenTypeHkBool[0x3];   // 645 hkBool
    void* m_annotatedHiddenTypeCString1;   // 648 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr1;   // 650
    void* m_annotatedHiddenTypeCString2;   // 658 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr2;   // 660
    char m_annotatedHiddenTypeHkInt8;   // 668
    short m_annotatedHiddenTypeHkInt16;   // 66A
    int m_annotatedHiddenTypeHkInt32;   // 66C
    unsigned char m_annotatedHiddenTypeHkUint8;   // 670
    unsigned short m_annotatedHiddenTypeHkUint16;   // 672
    unsigned int m_annotatedHiddenTypeHkUint32;   // 674
    bool m_annotatedHiddenTypeCopyEnd;   // 678
};

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorBoneTypes(flag), m_annotatedTypeHkStringPtrFilename(flag), m_annotatedTypeHkStringPtrScript(flag), m_annotatedTypeHkStringPtrBoneAttachment(flag), m_annotatedTypeHkStringPtrLocalFrame(flag), m_annotatedHiddenTypeHkStringPtr1(flag), m_annotatedHiddenTypeHkStringPtr2(flag)
{
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4c490
namespace ns_hkbCustomTestGeneratorComplexTypes_dtor {



class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
};
class __declspec(novtable) hkbCustomTestGeneratorComplexTypes : public hkbGenerator {
public:
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkStringPtr m_complexTypeHkStringPtr;                        // b8
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    hkRefPtr<hkReferencedObject> m_complexHkReferencedObject;   // 100
};

// src: PC_PDB_2019 0x141f4c490
hkbCustomTestGeneratorComplexTypes::~hkbCustomTestGeneratorComplexTypes() {
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_dtor

// @f4 0x141f4c510
namespace ns_hkbCustomTestGeneratorNestedTypes_dtor {
class hkbCustomTestGeneratorNestedTypesBase {
public:
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    char pad[0x2c0 - 8];
};

class __declspec(novtable) Derived : public hkbCustomTestGeneratorNestedTypesBase {
public:
    hkbCustomTestGeneratorNestedTypesBase m_member;
    hkArray<hkbCustomTestGeneratorNestedTypesBase> m_arr;

    ~Derived();
};

Derived::~Derived() {}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_dtor

// @f4 0x141f4c5e0
namespace ns_hkbCustomTestGeneratorNestedTypesBase_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




class hkbGenerator : public hkReferencedObject {};
class hkbModifier : public hkReferencedObject {};


template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;
    hkbModifier* m_nestedTypeHkbModifierPtr;
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;
    hkPodArray<bool> m_nestedTypeArrayBool;
    hkPodArray<hkBool> m_nestedTypeArrayHkBool;
    hkPodArray<const char*> m_nestedTypeArrayCString;
    hkObjArray<hkStringPtr> m_nestedTypeArrayHkStringPtr;
    hkPodArray<signed char> m_nestedTypeArrayHkInt8;
    hkPodArray<short> m_nestedTypeArrayHkInt16;
    hkPodArray<int> m_nestedTypeArrayHkInt32;
    hkPodArray<unsigned char> m_nestedTypeArrayHkUint8;
    hkPodArray<unsigned short> m_nestedTypeArrayHkUint16;
    hkPodArray<unsigned int> m_nestedTypeArrayHkUint32;
    hkPodArray<float> m_nestedTypeArrayHkReal;
    hkPodArray<hkbGenerator*> m_nestedTypeArrayHkbGeneratorPtr;
    hkObjArray<hkRefPtr<hkbGenerator> > m_nestedTypeArrayHkbGeneratorRefPtr;
    hkPodArray<hkbModifier*> m_nestedTypeArrayHkbModifierPtr;
    hkObjArray<hkRefPtr<hkbModifier> > m_nestedTypeArrayHkbModifierRefPtr;
    hkPodArray<hkbCustomIdSelector*> m_nestedTypeArrayHkbCustomIdSelectorPtr;
    hkObjArray<hkRefPtr<hkbCustomIdSelector> > m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
};

// src: PC_PDB_2019 0x141f4c5e0
template <class T>
void instantiateDestructor(T* p) { p->T::~T(); }
template void instantiateDestructor<hkbCustomTestGeneratorNestedTypesBase>(hkbCustomTestGeneratorNestedTypesBase*);
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_dtor

// @f4 0x141f4d1f0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_hkbCustomTestGeneratorNestedTypesBase {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

struct hkbCustomTestGeneratorNestedTypesBase
{
	virtual ~hkbCustomTestGeneratorNestedTypesBase();
	hkbCustomTestGeneratorNestedTypesBase(hkbCustomTestGeneratorNestedTypesBase const&);
	hkbCustomTestGeneratorNestedTypesBase& operator=(hkbCustomTestGeneratorNestedTypesBase const&);
	double m_data[87];
};

// src: PC_PDB_2019 0x141f4d1f0
hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>& hkArray_operator_assign_hkbCustomTestGeneratorNestedTypesBase(hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator>* self, hkArray<hkbCustomTestGeneratorNestedTypesBase,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_hkbCustomTestGeneratorNestedTypesBase
#pragma pop_macro("s_alloc")

// @f4 0x141f4dd80
namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_assign {


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};





class hkbGenerator : public hkReferencedObject {};
class hkbModifier : public hkReferencedObject {};


template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkPodArray& operator=(const hkPodArray& a) {
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < a.m_size) {
            if ((m_capacityAndFlags & 0x80000000) == 0) {
                hkContainerHeapAllocator::get().bufFree(m_data, cap * static_cast<int32_t>(sizeof(T)));
            }
            int32_t req = a.m_size * static_cast<int32_t>(sizeof(T));
            m_data = static_cast<T*>(hkContainerHeapAllocator::get().bufAlloc(req));
            m_capacityAndFlags = req / static_cast<int32_t>(sizeof(T));
        }
        int32_t n = a.m_size;
        m_size = n;
        T* dst = m_data;
        const T* src = a.m_data;
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
        return *this;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkObjArray& operator=(const hkObjArray& other) {
        int32_t oldSize = m_size;
        int32_t newSize = other.m_size;
        int32_t minSize = (newSize > oldSize) ? oldSize : newSize;
        int32_t cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize) {
            int32_t doubled = cap + cap;
            int32_t req = (newSize < doubled) ? doubled : newSize;
            hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, req, static_cast<int32_t>(sizeof(T)));
        }
        T* destroyBase = m_data + newSize;
        for (int32_t i = oldSize - newSize - 1; i >= 0; --i) {
            destroyBase[i].~T();
        }
        const T* srcAssign = other.m_data;
        T* dstAssign = m_data;
        for (int32_t i = 0; i < minSize; ++i) {
            dstAssign[i] = srcAssign[i];
        }
        const T* src = other.m_data + minSize;
        T* dst = m_data + minSize;
        int32_t extra = newSize - minSize;
        for (int32_t i = 0; i < extra; ++i) {
            new (dst + i) T(src[i]);
        }
        m_size = newSize;
        return *this;
    }
};

struct hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorComplexTypes();
    hkbCustomTestGeneratorComplexTypes& operator=(const hkbCustomTestGeneratorComplexTypes& rhs);

    uint8_t unk08[0x178];
};

struct hkbCustomTestGeneratorNestedTypesBase : public hkbCustomTestGeneratorComplexTypes {
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& __that);

    hkbGenerator* m_nestedTypeHkbGeneratorPtr;
    hkRefPtr<hkbGenerator> m_nestedTypeHkbGeneratorRefPtr;
    hkbModifier* m_nestedTypeHkbModifierPtr;
    hkRefPtr<hkbModifier> m_nestedTypeHkbModifierRefPtr;
    hkbCustomIdSelector* m_nestedTypeHkbCustomIdSelectorPtr;
    hkRefPtr<hkbCustomIdSelector> m_nestedTypeHkbCustomIdSelectorRefPtr;
    hkPodArray<bool> m_nestedTypeArrayBool;
    hkPodArray<hkBool> m_nestedTypeArrayHkBool;
    hkPodArray<const char*> m_nestedTypeArrayCString;
    hkObjArray<hkStringPtr> m_nestedTypeArrayHkStringPtr;
    hkPodArray<signed char> m_nestedTypeArrayHkInt8;
    hkPodArray<short> m_nestedTypeArrayHkInt16;
    hkPodArray<int> m_nestedTypeArrayHkInt32;
    hkPodArray<unsigned char> m_nestedTypeArrayHkUint8;
    hkPodArray<unsigned short> m_nestedTypeArrayHkUint16;
    hkPodArray<unsigned int> m_nestedTypeArrayHkUint32;
    hkPodArray<float> m_nestedTypeArrayHkReal;
    hkPodArray<hkbGenerator*> m_nestedTypeArrayHkbGeneratorPtr;
    hkObjArray<hkRefPtr<hkbGenerator> > m_nestedTypeArrayHkbGeneratorRefPtr;
    hkPodArray<hkbModifier*> m_nestedTypeArrayHkbModifierPtr;
    hkObjArray<hkRefPtr<hkbModifier> > m_nestedTypeArrayHkbModifierRefPtr;
    hkPodArray<hkbCustomIdSelector*> m_nestedTypeArrayHkbCustomIdSelectorPtr;
    hkObjArray<hkRefPtr<hkbCustomIdSelector> > m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
};

// src: PC_PDB_2019 0x141f4dd80
hkbCustomTestGeneratorNestedTypesBase& hkbCustomTestGeneratorNestedTypesBase::operator=(
    const hkbCustomTestGeneratorNestedTypesBase& __that) {
    hkbCustomTestGeneratorComplexTypes::operator=(__that);
    m_nestedTypeHkbGeneratorPtr = __that.m_nestedTypeHkbGeneratorPtr;
    m_nestedTypeHkbGeneratorRefPtr = __that.m_nestedTypeHkbGeneratorRefPtr;
    m_nestedTypeHkbModifierPtr = __that.m_nestedTypeHkbModifierPtr;
    m_nestedTypeHkbModifierRefPtr = __that.m_nestedTypeHkbModifierRefPtr;
    m_nestedTypeHkbCustomIdSelectorPtr = __that.m_nestedTypeHkbCustomIdSelectorPtr;
    m_nestedTypeHkbCustomIdSelectorRefPtr = __that.m_nestedTypeHkbCustomIdSelectorRefPtr;
    m_nestedTypeArrayBool = __that.m_nestedTypeArrayBool;
    m_nestedTypeArrayHkBool = __that.m_nestedTypeArrayHkBool;
    m_nestedTypeArrayCString = __that.m_nestedTypeArrayCString;
    m_nestedTypeArrayHkStringPtr = __that.m_nestedTypeArrayHkStringPtr;
    m_nestedTypeArrayHkInt8 = __that.m_nestedTypeArrayHkInt8;
    m_nestedTypeArrayHkInt16 = __that.m_nestedTypeArrayHkInt16;
    m_nestedTypeArrayHkInt32 = __that.m_nestedTypeArrayHkInt32;
    m_nestedTypeArrayHkUint8 = __that.m_nestedTypeArrayHkUint8;
    m_nestedTypeArrayHkUint16 = __that.m_nestedTypeArrayHkUint16;
    m_nestedTypeArrayHkUint32 = __that.m_nestedTypeArrayHkUint32;
    m_nestedTypeArrayHkReal = __that.m_nestedTypeArrayHkReal;
    m_nestedTypeArrayHkbGeneratorPtr = __that.m_nestedTypeArrayHkbGeneratorPtr;
    m_nestedTypeArrayHkbGeneratorRefPtr = __that.m_nestedTypeArrayHkbGeneratorRefPtr;
    m_nestedTypeArrayHkbModifierPtr = __that.m_nestedTypeArrayHkbModifierPtr;
    m_nestedTypeArrayHkbModifierRefPtr = __that.m_nestedTypeArrayHkbModifierRefPtr;
    m_nestedTypeArrayHkbCustomIdSelectorPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorPtr;
    m_nestedTypeArrayHkbCustomIdSelectorRefPtr = __that.m_nestedTypeArrayHkbCustomIdSelectorRefPtr;
    return *this;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_assign

// @f4 0x141f4f360
namespace ns_hkbCustomTestGenerator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f360
// hkbCustomTestGenerator's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGenerator : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGenerator() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGenerator) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGenerator_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x690 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGenerator::hkbCustomTestGenerator_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbCustomTestGenerator::~hkbCustomTestGenerator();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbCustomTestGenerator_scalar_deleting_dtor

// @f4 0x141f4f410
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f410
// hkbCustomTestGeneratorAnnotatedTypes's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGeneratorAnnotatedTypes() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGeneratorAnnotatedTypes) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x680 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbCustomTestGeneratorAnnotatedTypes::~hkbCustomTestGeneratorAnnotatedTypes();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor

// @f4 0x141f50420  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_copyFromArray {

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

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

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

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
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkbCustomTestGeneratorNestedTypesBase {
    uint8_t unk08[0x2b8];
    hkbCustomTestGeneratorNestedTypesBase(const hkbCustomTestGeneratorNestedTypesBase& other);
    virtual ~hkbCustomTestGeneratorNestedTypesBase();
    hkbCustomTestGeneratorNestedTypesBase& operator=(const hkbCustomTestGeneratorNestedTypesBase& other);
};

// src: PC_PDB_2019 0x141f50420
template <>
hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>&
hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbCustomTestGeneratorNestedTypesBase>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbCustomTestGeneratorNestedTypesBase));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbCustomTestGeneratorNestedTypesBase_copyFromArray
