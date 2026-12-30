// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "NiPoint3A.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSScrapArray.h"
#include <stddef.h>
#include <stdlib.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/FixedString.h"
#include "shared/Member10_Object.h"
#include "shared/Member20_Object.h"
#include "shared/Member28_Object.h"
#include "shared/Visitor.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "NiObject.h"
#include "NiExtraData.h"
#include "types/BSClothExtraData.h"
#include "NiObjectNET.h"
#include "types/hclTransformSet.h"
#include "types/hclAction.h"
#include "types/NiNode.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "types/BSShaderProperty.h"
#include "types/hclInstantiationUtil.h"
#include "enums/BSVisit.h"

// @f4 0x141daae30  bshavok/BSClothUtils.cpp:2445
namespace ns_BSClothUtils_CreateClothFor3d {
extern __declspec(thread) int32_t etMemContextS; // current allocation context of this thread

extern BSFixedString BSClothExtraData_ExtraDataStr; // cloth extra-data name


// Visitor state handed to the cloth bone-update walk.
struct ClothUpdateFunctor {
    bool bFound;
};

void BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(NiAVObject* apObject, ClothUpdateFunctor* apFunctor);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

namespace BSClothUtils {

// src: PC_PDB_2019 0x141daae30
BSClothExtraData* CreateClothFor3d(NiAVObject& arCloth3d, const char* apModelPath, const NiTransform& arRootTransf, NiAVObject* apModelRoot) {
    AllocationContextScope scope;
    scope.Enter(50);
    BSClothExtraData* pClothData = static_cast<BSClothExtraData*>(arCloth3d.GetExtraData(BSClothExtraData_ExtraDataStr));
    if (pClothData) {
        pClothData = static_cast<BSClothExtraData*>(pClothData->Clone());
        arCloth3d.RemoveExtraData(BSClothExtraData_ExtraDataStr);
        arCloth3d.AddExtraData(pClothData);
        pClothData->CreateInstance(arCloth3d, arRootTransf, apModelRoot);
        ClothUpdateFunctor functor = {};
        BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(&arCloth3d, &functor);
    }
    scope.Leave();
    return pClothData;
}

}
}   // namespace ns_BSClothUtils_CreateClothFor3d

// @f4 0x141daaf00  bshavok/BSClothUtils.cpp:2501
namespace ns_BSClothUtils_CacheCurrentAVObjectName {
struct NiAVObject;

struct NiAVObject
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CachedNameExtraDataNameSC[];
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 NiStringExtraData_ctor(unsigned __int64, void*);
void NiExtraData_SetName(unsigned __int64, void*);
void NiObjectNET_AddExtraData(NiAVObject*, unsigned __int64);

void BSClothUtils_CacheCurrentAVObjectName(NiAVObject& arObj)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 k102 = NiStringExtraData_ctor(r1, &arObj.k10);
	v0 = k102;
	}
	else
	{
	v0 = 0;
	}
	NiExtraData_SetName(v0, CachedNameExtraDataNameSC);
	NiObjectNET_AddExtraData(&arObj, v0);
}
}   // namespace ns_BSClothUtils_CacheCurrentAVObjectName

// @f4 0x141daaf90  bshavok/BSClothUtils.cpp:2512
namespace ns_BSClothUtils_RemoveClothFromWorld {
void BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(void* apThis, bool** appResult);

bool BSClothUtils_RemoveClothFromWorld(void* arObj)
{
	bool clothFound = false;
	bool* pResult = &clothFound;
	BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(arObj, &pResult);
	return clothFound;
}
}   // namespace ns_BSClothUtils_RemoveClothFromWorld

// @f4 0x141daafc0  bshavok/BSClothUtils.cpp:2533
namespace ns_BSClothUtils_Teleport {
class hkBitField;
__declspec(align(16)) struct Bounds {
    uint8_t data[0x30];
};

struct Child;

struct hclClothInstance {
    uint8_t pad0[0x40];
    Child** m_transformSets_m_data;
    int32_t m_transformSets_m_size;
};

void hclCharacterUtils_teleport_hclClothInstance(hclClothInstance* node, void* a, void* b, Bounds* out, uint8_t flag);
void BSClothUtils_BSTransformSet_Teleport(Child* child, Bounds* bounds, void* arg);

void BSClothUtils_Teleport(hclClothInstance* apCloth, void* arPreviousWorldFromModel, void* arNewWorldFromModel, void* apTransformsToUpdate, Bounds* apWorldDelta)
{
    Bounds worldDelta;
    hclCharacterUtils_teleport_hclClothInstance(apCloth, arPreviousWorldFromModel, arNewWorldFromModel, &worldDelta, 1);
    Child** it = apCloth->m_transformSets_m_data;
    Child** end = it + apCloth->m_transformSets_m_size;
    for (; it != end; ++it) {
        BSClothUtils_BSTransformSet_Teleport(*it, &worldDelta, apTransformsToUpdate);
    }
    if (apWorldDelta) {
        *apWorldDelta = worldDelta;
    }
}
}   // namespace ns_BSClothUtils_Teleport

// @f4 0x141dab2e0  bshavok/BSClothUtils.cpp:2724
namespace ns_BSClothUtils_BSInstantiationInput_ctor {
struct BSInstantiationInput {
    uint64_t m_clothInstance;
    uint64_t pRoot3d;
    uint64_t rSkeletonSet;
    uint64_t unk18;
    uint8_t unk20[0x30];
    uint8_t unk50[0x0c];
    uint32_t InitialTransform_m_fScale;
};

extern "C" BSInstantiationInput* BSClothUtils_BSInstantiationInput_ctor(BSInstantiationInput* self, uint64_t apRoot3d, uint64_t arSkeletonSet, uint64_t apClothInstance, const uint8_t* arInitialTransform)
{
    self->m_clothInstance = 0;
    self->pRoot3d = apRoot3d;
    self->rSkeletonSet = arSkeletonSet;
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(arInitialTransform));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(arInitialTransform + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x10), v1);
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(arInitialTransform + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(self->unk20 + 0x20), v2);
    self->InitialTransform_m_fScale = 0x3F800000U;
    __m128 v3 = _mm_load_ps(reinterpret_cast<const float*>(arInitialTransform + 0x30));
    self->m_clothInstance = apClothInstance;
    _mm_store_ps(reinterpret_cast<float*>(self->unk50), v3);
    return self;
}
}   // namespace ns_BSClothUtils_BSInstantiationInput_ctor

// @f4 0x141dab330  bshavok/BSClothUtils.cpp:2602
namespace ns_BSClothUtils_BSInstantiationUtil_ctor {
struct hclInstantiationOutput;

// src: PDB 1.10.155
// Base of the free-list arena; only its address is passed on here.
struct BSTObjectArenaScrapAllocBase
{
    unsigned int uiTotalSize;            // 0x00
    unsigned int uiUsedSize;             // 0x04
};

void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase* apArena);

namespace BSClothUtils
{

struct BSInstantiationInput;

class BSInstantiationUtil
{
public:
    // src: PC_PDB_2019 0x141dab330
    BSInstantiationUtil(NiAVObject* apCloth3d, BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw();
    virtual ~BSInstantiationUtil() throw();

    // src: PDB 1.10.155
    unsigned int m_memSizeAndRefCount;   // 0x08
    BSInstantiationInput* m_input;       // 0x10
    hclInstantiationOutput* m_output;    // 0x18
    NiAVObject* pCloth3d;                // 0x20

    // Scrapped arena plus the mesh free list that uses it.
    struct Mesh
    {
        BSTObjectArenaScrapAllocBase allocState;  // 0x28
        void* pHead;                              // 0x30
        void** ppTail;                            // 0x38
        void* pCurr;                              // 0x40
        void* pAvail;                             // 0x48
        void* pCurrAddPos;                        // 0x50
        void* pCurrHeadPos;                       // 0x58
        unsigned int Size;                        // 0x60
    };

    Mesh MeshA;                          // 0x28
};

}

BSClothUtils::BSInstantiationUtil::BSInstantiationUtil(NiAVObject* apCloth3d, BSClothUtils::BSInstantiationInput& arInput, hclInstantiationOutput& arOutput) throw()
{
    Mesh* mesh = &MeshA;

    m_memSizeAndRefCount = 0xFFFF0001;
    m_input = &arInput;
    m_output = &arOutput;
    pCloth3d = apCloth3d;
    BSTObjectArenaScrapAllocBase_ctor(&mesh->allocState);
    mesh->pCurr = nullptr;
    mesh->pAvail = nullptr;
    mesh->pHead = nullptr;
    mesh->ppTail = &mesh->pHead;
    mesh->pCurrAddPos = nullptr;
    mesh->pCurrHeadPos = nullptr;
    mesh->Size = 0;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_ctor

// @f4 0x141dab3a0  bshavok/BSClothUtils.cpp:2606
namespace ns_BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_getUserDisplayBuffer

// @f4 0x141dab3b0  bshavok/BSClothUtils.cpp:2612
namespace ns_BSClothUtils_BSInstantiationUtil_getUserStaticBuffer {
void BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();

void BSClothUtils_BSInstantiationUtil_getUserStaticBuffer(void)
{
    BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer();
    return;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_getUserStaticBuffer

// @f4 0x141dab3c0  bshavok/BSClothUtils.cpp:2617
void BSClothUtils_BSInstantiationUtil_instantiateTransformSet(void*);
void hclInstantiationUtil_instantiateBuffers(void*);

void BSClothUtils_BSInstantiationUtil_instantiate(void* apArg1)
{
    hclInstantiationUtil_instantiateBuffers(apArg1);
    BSClothUtils_BSInstantiationUtil_instantiateTransformSet(apArg1);
}

// @f4 0x141dab720  bshavok/BSClothUtils.cpp:2668
namespace ns_BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer {
struct hkMemoryAllocator {
    virtual void s0();
    virtual __int64 s1(int);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned char hkMemoryRouter_s_memoryRouter[];
void BSTArrayBase_ctor(__int64);
void BSTObjectArena_ForEach_BSClothUtils(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(__int64, __int64);
void BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(__int64, __int64);
__int64 BSClothUtils_BSTriShapeBuffer_ctor(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_BSClothUtils(__int64);

__int64 BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer(__int64 self, __int64 apBufferDefinition)
{
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v_lh1;
    __int64 v1027;
    __int64 v_lh2;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1045;
    __int64 v1046;
    __int64 bSClothUtils;
    __int64 v1060;
    __int64 v1061;
    __int64 v1075;
    __int64 v1076;
    unsigned int v1090;
    __int64 v1095;
    __int64 v1096;
    __int64 v1097;
    unsigned int v1098;
    void* v1103;
    unsigned int v1112;
    __int64 v1113;
    __int64 v1114;
    __int64 v1119;
    __int64 v1128;
    __int64 v1129;
    __int64 v1130;
    __int64 v1135;
    __int64 v1144;
    v1005 = (__int64)((__int64)(self) + (__int64)40);
    v1006 = (__int64)((__int64)(apBufferDefinition));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(self));
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (unsigned int)((unsigned int)0);
    v1011 = (__int64)(v1005);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1007);
    (&lframe.q[1])[0] = (__int64)((__int64)(apBufferDefinition));
    v_lh0 = (__int64)(v1010);
    BSTObjectArena_ForEach_BSClothUtils((__int64)(v1011), (__int64)(v1009));
    v1025 = (__int64)(v_lh0);
    if (v1025 == (__int64)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006) + 16));
        v_lh1 = (__int64)(v1010);
        v1027 = (__int64)(v1026 & (__int64)(-2));
        v_lh2 = (__int64)(v1027);
        if (v1027 != (__int64)0) {
            v1028 = (__int64)(*(__int64*)((char*)(v1008) + 32));
            v1029 = (__int64)((__int64)&v_lh2);
            v1030 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
            v1031 = (__int64)((__int64)&v_lh1);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
            BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5((__int64)(v1028), (__int64)(v1030));
            v1045 = (__int64)(v_lh1);
            if (v1045 != (__int64)0) {
                v1046 = (__int64)(v1005);
                bSClothUtils = (__int64)BSTObjectArena_Reserve_BSClothUtils((__int64)(v1046));
                v1060 = (__int64)(bSClothUtils);
                if (bSClothUtils != (__int64)0) {
                    v1061 = (__int64)(bSClothUtils + (__int64)32);
                    *(__int64*)((char*)(bSClothUtils) + 8) = (__int64)(v1010);
                    *(__int64*)((char*)(bSClothUtils) + 16) = (__int64)(v1010);
                    *(int*)((char*)(bSClothUtils) + 24) = (int)((unsigned int)(v1010));
                    BSTArrayBase_ctor((__int64)(v1061));
                } else {
                    v1060 = (__int64)(v1010);
                }
                v1075 = (__int64)((__int64)&lframe + (__int64)16);
                v1076 = (__int64)(v1045);
                v_lh0 = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1060);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
                BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d((__int64)(v1076), (__int64)(v1075));
            }
            v1025 = (__int64)(v_lh0);
            if (v1025 != (__int64)0) goto LocalL;
        }
        v1090 = (unsigned int)((unsigned int)0);
        return (__int64)((int)(v1090));
    }
    LocalL:;
    v1095 = (unsigned int)(*(int*)((char*)(v1006) + 28));
    v1096 = (__int64)(*(__int64*)((char*)(v1025) + 16));
    v1097 = (__int64)(*(__int64*)((char*)(v1096) + (v1095)*8));
    v1098 = (unsigned int)((int)(*(int*)hkMemoryRouter_s_memoryRouter));
    v1103 = TlsGetValue(v1098);
    v1112 = (unsigned int)((int)320);
    v1113 = (__int64)(*(__int64*)((char*)v1103 + 88));
    v1114 = (__int64)(*(__int64*)(v1113));
    v1119 = (__int64)((hkMemoryAllocator*)(v1113))->s1((int)((int)(v1112)));
    if (v1119 != (__int64)0) {
        v1128 = (__int64)(v1006);
        v1129 = (__int64)(v1097);
        v1130 = (__int64)(v1119);
        v1135 = (__int64)BSClothUtils_BSTriShapeBuffer_ctor((__int64)(v1130), (__int64)(v1129), (__int64)(v1128));
        v1010 = (__int64)(v1135);
    }
    v1144 = (__int64)(v1010);
    return (__int64)(v1144);
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_instantiateBSTriShapeBuffer

// @f4 0x141dad070  bshavok/BSClothUtils.cpp:1755
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* buffer, int numBytes);
};

template <class T>
struct Object
{
    ~Object() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Transform
{
    char m_storage[0x30];
};

struct BitField
{
    Object<uint32_t> m_words;
    int m_numBitsAndFlags;
};

struct hkReferencedObject
{
    virtual void unk00();
    virtual void slot01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_refCountAndSize;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_refCountAndSize, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        long m_refCountAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct SkeletonPointer
{
    ~SkeletonPointer() throw()
    {
        if (m_object)
        {
            m_object->removeReference();
        }
        m_object = 0;
    }

    hkReferencedObject* m_object;
};

// src: PC_PDB_2019 NiAVObject

class NiRefObject
{
public:
    virtual void unk00();
    virtual void DeleteThis();

    void decRef()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
        {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiRefObject
{
};

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->decRef();
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

template <>
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x140173900
template <>
BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x1403d4190

struct SkinScale;
struct DeformationBone;


namespace BSClothUtils
{
    // src: PC_PDB_2019 BSClothUtils::BSTransformSet
    class BSTransformSet : public hclTransformSet
    {
    public:
        virtual ~BSTransformSet();

        SkeletonPointer spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        BitField TransformsWritten;
        BitField TransformsNeededForScaling;
        BitField TransformsToPredict;
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
        BSTArray<SkinScale, BSTArrayHeapAllocator> SkinBoneScales;
        BSTArray<uint16_t, BSTArrayHeapAllocator> SkinBoneScalesIndices;
        BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
        BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
        Object<Transform> ReferencePoseFromRoot;
        Object<Transform> FrameTransforms;
        Object<Transform> LastClothUpdateResultTransforms;
        Object<Transform> ScaleFixupTransformsCache;
    };
}

// src: PC_PDB_2019 0x141dad070
BSClothUtils::BSTransformSet::~BSTransformSet()
{
}
}   // namespace ns_BSClothUtils_BSTransformSet_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141dad380  bshavok/BSClothUtils.cpp:1765
#pragma push_macro("g_vectorfConstants")
namespace ns_BSClothUtils_BSTransformSet_Teleport {
#define g_vectorfConstants g_vectorfConstants_2

class hkBitField {
public:
  hkArray<hkUint32> m_words;
  int m_numBits;
  bool get(int i) const { return (m_words[hkLong(i) >> 5] >> (i & 31)) & 1; }
};
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  struct iterator {
    T *p;
    iterator(T *v) : p(v) {}
    T &operator*() const { return *p; }
    iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const iterator &other) const { return p != other.p; }
  };
  iterator begin() { return empty() ? 0 : static_cast<T *>(data); }
  iterator end() { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms, m_inverseTransposes;
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  char data[0x150];
  struct TransferMotionData {
    unsigned m_transformSetIndex, m_transformIndex;
  } m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData *m_simClothData;
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
class hclClothInstance {
public:
  char data[0x20];
  hkArray<hclSimClothInstance *> m_simClothInstances;
};
namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  struct DeformationBone {
    hkQsTransformf PreviousStepTransform;
    unsigned uiBoneIndex;
  };
  char boneMaps[0xe8 - 0x30];
  BSTArray<DeformationBone> DeformationBoneA;
  hkArray<hkQsTransformf> ReferencePoseFromRoot, FrameTransforms,
      LastClothUpdateResultTransforms, ScaleFixupTransformsCache;
  hkQsTransformf PreviousRootTransform;
  hkVector4f SimulationOffset;
  hclClothInstance *pCloth;
  void Teleport(const hkQsTransformf &, const hkBitField *);
};
// src: PC_PDB_2019 0x141dad380
void BSTransformSet::Teleport(const hkQsTransformf &arWorldDelta,
                              const hkBitField *apTransformsToUpdate) {
  for (int i = 0; i < LastClothUpdateResultTransforms.getSize(); ++i) {
    if (!apTransformsToUpdate || apTransformsToUpdate->get(i)) {
      LastClothUpdateResultTransforms[i].setMul(
          arWorldDelta, LastClothUpdateResultTransforms[i]);
    }
  }
  for (DeformationBone &bone : DeformationBoneA)
    bone.PreviousStepTransform.setMul(arWorldDelta, bone.PreviousStepTransform);
  if (pCloth) {
    hkMatrix4f worldDelta;
    worldDelta.set(arWorldDelta);
    for (int i = 0; i < pCloth->m_simClothInstances.getSize(); ++i) {
      hclSimClothInstance *sim = pCloth->m_simClothInstances[i];
      if (sim && sim->m_simClothData &&
          sim->getSimulationInfo().m_transferMotionEnabled) {
        int idx = sim->m_simClothData->m_transferMotionData.m_transformIndex;
        hkMatrix4f before = m_transforms[idx];
        m_transforms[idx].setMul(worldDelta, before);
      }
    }
  }
}
} // namespace BSClothUtils
}   // namespace ns_BSClothUtils_BSTransformSet_Teleport
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141dad830  bshavok/BSClothUtils.cpp:1804
namespace ns_BSClothUtils_BSTransformSet_BeginFrame {
// Sets a four-value range and its mode, and resets the progress counter.
// src: reasoned name unknown; kept as the placeholder.

struct BSTransformSet {
    uint8_t unk00[0x18c];
    int32_t mode;
    int32_t progress;
    uint8_t unk194[0x10];
    float valueC;
    float valueD;
    float valueA;
    float valueB;

    void BSClothUtils_BSTransformSet_BeginFrame(float a, float b, float c, float d, unsigned int newMode);
};

void BSTransformSet::BSClothUtils_BSTransformSet_BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder, float afFrameDelta, float afStepLength, unsigned int auiNumSteps)
{
    valueC = afFrameDelta;
    progress = 0;
    mode = auiNumSteps;
    valueA = afPreviousFrameRemainder;
    valueB = afCurrentFrameReminder;
    valueD = afStepLength;
}
}   // namespace ns_BSClothUtils_BSTransformSet_BeginFrame

// @f4 0x141dad880  bshavok/BSClothUtils.cpp:1817
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_ScaleSkinBones {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct hkBitField
{
    uint32_t* words;

    bool get(int index) const
    {
        return ((words[index >> 5] >> (index & 0x1f)) & 1) != 0;
    }
};

class NiAVObject
{
public:
    uint8_t pad00[0x10];
    BSFixedString name;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class TablePolicy>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* next;
    };

    uint8_t pad00[0x0c];
    uint32_t size;
    uint8_t pad10[0x08];
    Entry* sentinel;
    uint8_t pad20[0x08];
    Entry* entries;

    const Entry* FindEntry(const Key& arKey, uint32_t auiHash) const;
    bool GetAt(const Key& arKey, Value& arValue) const;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* apCRC, BSStringPool::Entry* apData, uint32_t auiSeed);
uint16_t BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3(BSTArrayHeapAllocator* apArray, NiPoint3 aPoint);

template <class Key, class Value, template <class, class> class TablePolicy>
inline const typename BSTHashMap<Key, Value, TablePolicy>::Entry*
BSTHashMap<Key, Value, TablePolicy>::FindEntry(const Key& arKey, uint32_t auiHash) const
{
    const Entry* pEntries = entries;
    const Entry* pMatch = 0;
    if (pEntries)
    {
        const Entry* pEntry = pEntries + ((size - 1) & auiHash);
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key.pData == arKey.pData)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != sentinel);
        }
    }
    return pMatch;
}

template <class Key, class Value, template <class, class> class TablePolicy>
inline bool BSTHashMap<Key, Value, TablePolicy>::GetAt(const Key& arKey, Value& arValue) const
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC_uint64(&uiHash, arKey.pData, 0);
    const Entry* pEntry = FindEntry(arKey, uiHash);
    bool bFound = (pEntry != 0);
    if (bFound)
    {
        arValue = pEntry->value;
    }
    return bFound;
}

namespace BSClothUtils
{
class BSTransformSet
{
public:
    // src: PC_PDB_2019 0x141dad880
    void ScaleSkinBones(
        const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
        const hkBitField& arTransformScaleInterested);

    uint8_t pad00[0x88];
    NiAVObject** BoneMapData;
    uint8_t pad90[0x08];
    uint32_t BoneMapSize;
    BSTArrayHeapAllocator SkinBoneScalesAllocator;
    BSTArrayBase SkinBoneScalesBase;
    uint16_t* SkinBoneScalesIndices;
};

void BSTransformSet::ScaleSkinBones(
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>& arBoneScaleMap,
    const hkBitField& arTransformScaleInterested)
{
    if (SkinBoneScalesAllocator.data)
    {
        SkinBoneScalesAllocator.Deallocate();
        SkinBoneScalesBase.size = 0;
    }

    for (uint32_t i = 0; i < BoneMapSize; ++i)
    {
        SkinBoneScalesIndices[i] = 0xffff;

        NiAVObject* pBone = BoneMapData[i];
        if (pBone && arTransformScaleInterested.get(static_cast<int>(i)))
        {
            NiPoint3 scale;
            if (arBoneScaleMap.GetAt(pBone->name, scale))
            {
                SkinBoneScalesIndices[i] = BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3(&SkinBoneScalesAllocator, scale);
            }
        }
    }
}
}
}   // namespace ns_BSClothUtils_BSTransformSet_ScaleSkinBones
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141dada00  bshavok/BSClothUtils.cpp:1834
namespace ns_BSClothUtils_BSTransformSet_TransformUnparentedBones {
struct TransformSource;


NiTransform* HK2NINS_NiTransform(NiTransform* out, const TransformSource* source);
int BSVisit_TraverseScenegraphNodes_lambda_2fc68331(Visitor* target, NiTransform** transform);

struct BSTransformSet
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    Visitor* unk38;

    void BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* source);
};

// Builds a transform from the source and passes it to the attached object, if there is one.
void BSTransformSet::BSClothUtils_BSTransformSet_TransformUnparentedBones(const TransformSource* arTransform)
{
    if (unk38) {
#ifdef __clang__
        // HK2NINS_NiTransform stores four aligned SIMD rows.
        alignas(16) NiTransform transform;
#else
        NiTransform transform;
#endif
        transform.m_fScale = 1.0f;
        HK2NINS_NiTransform(&transform, arTransform);
        NiTransform* transformPtr = &transform;
        BSVisit_TraverseScenegraphNodes_lambda_2fc68331(unk38, &transformPtr);
    }
}
}   // namespace ns_BSClothUtils_BSTransformSet_TransformUnparentedBones

// @f4 0x141dada50  bshavok/BSClothUtils.cpp:1862
namespace ns_BSClothUtils_BSTransformSet_ResetPrediction {
// Sets the two flag bytes at +0x1B4 and +0x1B5 of the object.
void BSClothUtils_BSTransformSet_ResetPrediction(char* object)
{
    object[0x1B4] = 1;
    object[0x1B5] = 1;
}
}   // namespace ns_BSClothUtils_BSTransformSet_ResetPrediction

// @f4 0x141dada60  bshavok/BSClothUtils.cpp:1871
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_notifyBeginAccess {
// Begins access to the transform set for a cloth step: on the first step it
// teleports the cloth when the root bone has moved, refreshes the frame
// transforms of the bones that need them, then uploads the transforms (or
// interpolates them between steps) and resets the collidables on the first
// simulate step.
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (unit conversion), image setting keys and their values.
extern const float fHk2BSScaleSC_BSClothUtils; // fHk2BSScaleSC
extern Setting BSClothUtils_fMaxRootDistanceBeforeTeleport;       // fMaxRootDistanceBeforeTeleport:Cloth
extern Setting BSClothUtils_fMaxRootAngleBeforeTeleport;       // fMaxRootAngleBeforeTeleport:Cloth
extern Setting BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness;       // fMaxBoneSpeedBeforeDefaultStiffness

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
        operator __m128() const { return v; }
    };

    extern const XMVECTORI32 g_XMMask3;
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, hkMonitorStream.h
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    char* getEnd()
    {
        return m_end.val();
    }

    char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkClass;
class hclSimClothInstance;
class hclBuffer;

struct hclTransformSetUsage;

// src: Havok SDK (word-backed bit field).
class hkBitField
{
public:
    int get(int index) const
    {
        const int wordIndex = index >> 5;
        return ((m_storage.m_words[wordIndex] >> (index & 31)) & 1);
    }

private:
    struct Storage
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_words;
        int m_numBits;
    };

    Storage m_storage;
};

class hclTransformSet : public hkReferencedObject
{
public:
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

    void updateInverseTransposesOrthonormal(hkBitField& transforms);

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_transforms;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseTransposes;
};

class hclClothData;
class hclClothInstance : public hkReferencedObject
{
public:
    const hclClothData* m_clothData;
    unsigned int m_currentState;
    float m_stateTiming;
    hkArray<hclSimClothInstance*, hkContainerHeapAllocator> m_simClothInstances;
    hkArray<hclBuffer*, hkContainerHeapAllocator> m_buffers;
    hkArray<hclTransformSet*, hkContainerHeapAllocator> m_transformSets;
    hkArray<const hclAction*, hkContainerHeapAllocator> m_actions;
};

class hclCharacterUtils
{
public:
    static void teleport(hclClothInstance* clothInstance, const hkQsTransformf& oldTransform, const hkQsTransformf& newTransform, hkQsTransformf& boneTransform, hkBool update);
    static void repositionPerInstanceCollidables(hclClothInstance* clothInstance);
    static void resetPreviousTransferMotionTransform(hclClothInstance* clothInstance, hclSimClothInstance* simClothInstance);
};

class hclConstraintStiffnessModelUtil
{
public:
    enum Type
    {
        Type2 = 2
    };

    static void setStiffnessModel(hclClothInstance* clothInstance, Type type, float firstValue, float secondValue);
};

class NiQuaternion
{
public:
    void FromRotation(const NiMatrix3& rotation);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

hkQsTransformf& NI2HKNS(hkQsTransformf& hkTransform, const NiTransform& niTransform);

// src: PC_PDB_2019 (BoneMap is a BSTArray of intrusive pointers).
template <class T, class Allocator>
static inline T& elementAt(BSTArray<T, Allocator>& array, unsigned int index)
{
    return static_cast<T*>(array.data)[index];
}

class hkaSkeleton;

// src: PC_PDB_2019 BSClothUtils::BSTransformSet (0x1c0).
namespace BSClothUtils
{
    enum BSClothLODLevel : int;

    class BSTransformSet : public hclTransformSet
    {
    public:
        struct DeformationBone;

        virtual hkResult notifyBeginAccess(const hclTransformSetUsage& usage);
        virtual hkResult notifyEndAccess();
        virtual void getDebugDisplayTransform(hkQsTransformf& transform) const;

        void Teleport(const hkQsTransformf& transform, const hkBitField* transforms);

        hkRefPtr<const hkaSkeleton> spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        hkBitField TransformsWritten;
        hkBitField TransformsNeededForScaling;
        hkBitField TransformsToPredict;
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
        BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
        BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
        BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
        BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> ReferencePoseFromRoot;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> FrameTransforms;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> LastClothUpdateResultTransforms;
        hkArray<hkQsTransformf, hkContainerHeapAllocator> ScaleFixupTransformsCache;
        hkQsTransformf PreviousRootTransform;
        NiPoint3A SimulationOffset;
        hclClothInstance* pCloth;
        unsigned int uiRootIdx;
        unsigned int uiNumSteps;
        unsigned int uiStepCounter;
        BSClothLODLevel eTargetLodLevel;
        int AnimateStateIndex;
        int SimulateStateIndex;
        int TransitionToSimulateStage;
        float fFrameDelta;
        float fStepLength;
        float fPreviousFrameRemainder;
        float fCurrentFrameRemainder;
        bool bFirstFrame;
        bool bFirstStep;
        bool bFirstStepInSimulate;
        bool bSettleOnTransitionToSim;
    };
}

// Engine SIMD copy of a transform: rotation rows, scale set to 1, then translation+scale row
inline void CopyTransform(NiTransform& arDest, const NiTransform& arSource)
{
    arDest.m_Rotate = arSource.m_Rotate;
    arDest.m_fScale = 1.0f;
    _mm_store_ps(&arDest.m_Translate.x, _mm_load_ps(&arSource.m_Translate.x));
}

// Scene graph point as a Havok vector without unit scaling (w cleared)
inline void NI2HKNS(const NiPoint3A& arNiPoint, hkVector4f& arhkVector)
{
    arhkVector.m_quad = _mm_and_ps(_mm_load_ps(&arNiPoint.x), DirectX::g_XMMask3);
}

// Scene graph transform as a Havok transform without unit scaling
inline void NI2HKNS(const NiTransform& arNiTransform, hkQsTransformf& arhkTransform)
{
    NiQuaternion kRotation;
    kRotation.FromRotation(arNiTransform.m_Rotate);
    arhkTransform.m_rotation.m_vec(0) = kRotation.m_fX;
    arhkTransform.m_rotation.m_vec(1) = kRotation.m_fY;
    arhkTransform.m_rotation.m_vec(2) = kRotation.m_fZ;
    arhkTransform.m_rotation.m_vec(3) = kRotation.m_fW;
    arhkTransform.m_rotation.normalize();
    hkVector4f translationAndScale;
    translationAndScale.m_quad = _mm_load_ps(&arNiTransform.m_Translate.x);
    arhkTransform.m_translation.m_quad = _mm_and_ps(translationAndScale.m_quad, DirectX::g_XMMask3);
    arhkTransform.m_scale.setBroadcast<3>(translationAndScale);
}


// src: Havok SDK hkQsTransformf::setInterpolate4. Choose the shorter arc and normalize.
static __forceinline void interpolateTransform(hkQsTransformf& v, const hkQsTransformf& a, const hkQsTransformf& b, hkSimdFloat32Parameter t)
{
    v.m_scale.setInterpolate(a.m_scale, b.m_scale, t);
    v.m_translation.setInterpolate(a.m_translation, b.m_translation, t);
    const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
    hkVector4fComparison lessZero = a.m_rotation.m_vec.dot<4>(b.m_rotation.m_vec).lessZero();
    hkSimdFloat32 signedT; signedT.setFlipSign(t, lessZero);
    hkQuaternionf rot;
    rot.m_vec.setMul(signedT, b.m_rotation.m_vec);
    rot.m_vec.addMul(oneMinusT, a.m_rotation.m_vec);
    const hkSimdFloat32 invLength = rot.m_vec.lengthInverse<4, HK_ACC_MID, HK_SQRT_IGNORE>();
    v.m_rotation.m_vec.m_quad = _mm_mul_ps(invLength.m_real, rot.m_vec.m_quad);
}

// src: Havok SDK hkVector4f::_setRotatedDir. Rotate the translation without scaling it.
static __forceinline void rotateOffset(hkVector4f& rotated, hkQuaternionfParameter quat, hkVector4f direction)
{
    const hkSimdFloat32 real = quat.m_vec.getComponent<3>();
    const hkSimdFloat32 factor = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f temp; temp.setMul(direction, factor);
    hkVector4f qRot; qRot.setPermutation<hkVectorPermutation::YZXW>(quat.getImag());
    hkVector4f pRot; pRot.setPermutation<hkVectorPermutation::YZXW>(direction);
    hkVector4f cross; cross.setMul(quat.getImag(), pRot);
    cross.subMul(direction, qRot);
    cross.setPermutation<hkVectorPermutation::YZXW>(cross);
    const hkSimdFloat32 projection = direction.dot<3>(quat.getImag());
    temp.addMul(quat.getImag(), projection);
    temp.addMul(cross, real);
    rotated.setAdd(temp, temp);
}

static __forceinline hkQuaternionf composeRotation(hkQuaternionfParameter a, hkQuaternionfParameter b, hkVector4f realB)
{
    const hkVector4f imagA = a.getImag();
    const hkVector4f imagB = b.getImag();
    const hkSimdFloat32 realA = a.getRealPart();
    hkVector4f vec; vec.setCross(imagA, imagB);
    vec.m_quad = _mm_add_ps(vec.m_quad, _mm_mul_ps(realA.m_real, imagB.m_quad));
    vec.addMul(realB, imagA);
    const hkSimdFloat32 w = realA * hkSimdFloat32::convert(realB.m_quad) - imagA.dot<3>(imagB);
    hkQuaternionf rotation;
    rotation.m_vec.setXYZ_W(vec, w);
    return rotation;
}

// src: Havok SDK hkQsTransformf::setMul. Compose the pose under the root transform.
static __forceinline void applyPose(hkQsTransformf& result, const hkQsTransformf& root, const hkQsTransformf& pose)
{
    hkVector4f extraTrans;
    rotateOffset(extraTrans, root.m_rotation, pose.m_translation);
    result.m_translation.setAdd(root.m_translation, extraTrans);
    hkVector4f wPose; wPose.setBroadcast<3>(pose.m_rotation.m_vec);
    result.m_rotation = composeRotation(root.m_rotation, pose.m_rotation, wPose);
    result.m_scale.setMul(root.m_scale, pose.m_scale);
}

// src: PC_PDB_2019 0x141dada60
hkResult BSClothUtils::BSTransformSet::notifyBeginAccess(const hclTransformSetUsage&)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBeginAccess BoneMap -> TransformSet";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    ++uiStepCounter;
    hkVector4f simulationOffset;
    NI2HKNS(SimulationOffset, simulationOffset);
    if (uiStepCounter == 1)
    {
        hkQsTransformf newRootTransform;
        newRootTransform.setIdentity();

        if (uiRootIdx != static_cast<unsigned int>(-1))
        {
            NiTransform niRootTransform;
            CopyTransform(niRootTransform, elementAt(BoneMap, uiRootIdx)->m_kWorld);
            NI2HKNS(niRootTransform, newRootTransform);

            hkVector4f translationDifference;
            translationDifference.setSub(newRootTransform.m_translation, PreviousRootTransform.m_translation);
            const hkSimdFloat32 translationDistanceSqr = translationDifference.lengthSquared<3>();

            hkQuaternionf oriDiff;
            oriDiff.setMulInverse(newRootTransform.m_rotation, PreviousRootTransform.m_rotation);
            oriDiff.normalize();
            const float angle = oriDiff.getAngleSr().getReal();

            if (translationDistanceSqr.getReal() > BSClothUtils_fMaxRootDistanceBeforeTeleport.uValue.f * BSClothUtils_fMaxRootDistanceBeforeTeleport.uValue.f || angle > BSClothUtils_fMaxRootAngleBeforeTeleport.uValue.f)
            {
                hkQsTransformf oldTransform;
                oldTransform.m_rotation = PreviousRootTransform.m_rotation;
                oldTransform.m_translation.setSub(PreviousRootTransform.m_translation, simulationOffset);
                oldTransform.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                hkQsTransformf newTransform;
                newTransform.m_rotation = newRootTransform.m_rotation;
                newTransform.m_translation.setSub(newRootTransform.m_translation, simulationOffset);
                newTransform.m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                hkQsTransformf boneTransf;
                hclClothInstance* clothInstance = pCloth;
                hclCharacterUtils::teleport(clothInstance, oldTransform, newTransform, boneTransf, true);

                hclTransformSet** endTransformSet = clothInstance->m_transformSets.end();
                for (hclTransformSet** transformSet = clothInstance->m_transformSets.begin(); transformSet != endTransformSet; ++transformSet)
                {
                    static_cast<BSTransformSet*>(*transformSet)->Teleport(boneTransf, &TransformsNeededForScaling);
                }
            }

            PreviousRootTransform = newRootTransform;
        }

        bool needsStiffnessUpdate = false;
        for (unsigned int i = 0; i < BoneMap.size; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                if (elementAt(BoneMap, i))
                {
                    NiTransform boneTransf;
                    CopyTransform(boneTransf, elementAt(BoneMap, i)->m_kWorld);
                    boneTransf.m_Translate -= SimulationOffset;
                    NI2HKNS(FrameTransforms[i], boneTransf);
                }
                else
                {
                    applyPose(FrameTransforms[i], newRootTransform, ReferencePoseFromRoot[i]);
                    FrameTransforms[i].m_translation.sub(simulationOffset);
                }

                FrameTransforms[i].m_scale = hkVector4f::getConstant<HK_QUADREAL_1>();

                const float maxDistance = fHk2BSScaleSC_BSClothUtils * BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness.uValue.f;
                if (!bFirstFrame && !needsStiffnessUpdate && TransformsNeededForScaling.get(i) && (bFirstStepInSimulate || FrameTransforms[i].m_translation.distanceToSquared(LastClothUpdateResultTransforms[i].m_translation).getReal() > maxDistance * maxDistance * (fPreviousFrameRemainder + fFrameDelta) * (fPreviousFrameRemainder + fFrameDelta)))
                {
                    needsStiffnessUpdate = true;
                }
            }
        }

        if (needsStiffnessUpdate)
        {
            hclConstraintStiffnessModelUtil::setStiffnessModel(pCloth, hclConstraintStiffnessModelUtil::Type2, 1.0f, 1.0f);
        }
    }

    const int numTransforms = m_transforms.getSize();

    if (bFirstFrame)
    {
        for (int i = 0; i < numTransforms; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                m_transforms[i].set(FrameTransforms[i]);
            }
        }
    }
    else
    {
        const float interpolationFactor = static_cast<float>(uiStepCounter) * fStepLength / (fPreviousFrameRemainder + fFrameDelta);

        for (int i = 0; i < numTransforms; ++i)
        {
            if (TransformsNeededForScaling.get(i))
            {
                hkQsTransformf interpolatedTransformNoScale;
                interpolateTransform(interpolatedTransformNoScale, LastClothUpdateResultTransforms.begin()[i], FrameTransforms.begin()[i], hkSimdFloat32(interpolationFactor));
                m_transforms[i].set(interpolatedTransformNoScale);
            }
        }
    }

    updateInverseTransposesOrthonormal(TransformsNeededForScaling);

    if (bFirstStepInSimulate)
    {
        hclCharacterUtils::repositionPerInstanceCollidables(pCloth);

        for (int i = 0; i < pCloth->m_simClothInstances.getSize(); ++i)
        {
            hclCharacterUtils::resetPreviousTransferMotionTransform(pCloth, pCloth->m_simClothInstances[i]);
        }

        bFirstStepInSimulate = false;
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    return hkResult(HK_SUCCESS);
}
}   // namespace ns_BSClothUtils_BSTransformSet_notifyBeginAccess
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141daf340  bshavok/BSClothUtils.cpp:2406
namespace ns_BSClothUtils_BSTransformSet_getDebugDisplayTransform {
struct BSTransformSet
{
    uint8_t unk000[0x170];
    __m128 value;
};

struct hkQsTransformf
{
    __m128 field00;
    __m128 field10;
    __m128 field20;
};

extern const __m128 vBS2HkScaleSC_BSClothUtils;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const float fBS2HkScaleSC_BSClothUtils;

void BSClothUtils_BSTransformSet_getDebugDisplayTransform(BSTransformSet* source, hkQsTransformf& arTransformOut)
{
    __m128 value = source->value;
    __m128 broadcast = _mm_set1_ps(fBS2HkScaleSC_BSClothUtils);
    __m128 scaled = _mm_mul_ps(value, vBS2HkScaleSC_BSClothUtils);
    arTransformOut.field00 = _mm_and_ps(scaled, DirectX_g_XMMask3);
    __m128 other = g_vectorfConstants_32_m128_f32_0;
    arTransformOut.field20 = broadcast;
    arTransformOut.field10 = other;
}
}   // namespace ns_BSClothUtils_BSTransformSet_getDebugDisplayTransform

// @f4 0x141daf380  bshavok/BSClothUtils.cpp:2416
extern char NiTransform_IDENTITY;  // the default entry

// Returns the part at +0x70 of the object's current entry (index at +0x188 into the table at +0x88), or the default
// NiTransform_IDENTITY without one.
char* BSClothUtils_BSTransformSet_GetRootTransform(const char* object)
{
    uint32_t index = *reinterpret_cast<const uint32_t*>(object + 0x188);
    if (index != 0xFFFFFFFF) {
        return (*reinterpret_cast<char* const* const*>(object + 0x88))[index] + 0x70;
    }
    return &NiTransform_IDENTITY;
}

// @f4 0x141daf3b0  bshavok/BSClothUtils.cpp:2422
namespace ns_BSClothUtils_BSTransformSet_QClothSupportsLOD {
// One entry of the object under test.
struct BSTransformSet
{
    unsigned char m_pad000[0x198];  // 0x000
    int m_field198;                 // 0x198
    int m_field19c;                 // 0x19c
    bool QClothSupportsLOD();
};

extern "C" unsigned char BSClothUtils_bAnimClothLOD_uValue_str;

// True while both tracked handles are set and the feature is enabled.
bool BSTransformSet::QClothSupportsLOD()
{
    return m_field19c != -1 && m_field198 != -1 && BSClothUtils_bAnimClothLOD_uValue_str != 0;
}
}   // namespace ns_BSClothUtils_BSTransformSet_QClothSupportsLOD

// @f4 0x141daf3e0  bshavok/BSClothUtils.cpp:2429
namespace ns_BSClothUtils_BSTransformSet_GatherDeformationBones {

class hkaSkeleton;


// src: PC_PDB_2019 0x140df2780
template <class T, class Allocator, unsigned int BlockSize>
class BSTObjectArena
{
public:
    // src: reasoned name for reserving and constructing one arena element
    void Append(T item)
    {
        if (void* slot = Reserve())
            new (slot) T(item);
    }

private:
    void* Reserve() throw(); // Q14: Reserve reports allocation failure by returning null.
};

// src: Havok bit field storage and bit lookup
class hkBitField
{
public:
    int get(int index) const
    {
        return (m_words[index >> 5] >> (index & 31)) & 1;
    }

private:
    hkArray<hkUint32> m_words;
    int m_numBits;
};


namespace BSClothUtils
{

// src: PC_PDB_2019 BSTransformSet layout
class BSTransformSet : public hclTransformSet
{
public:
    void GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones);

private:
    // src: PC_PDB_2019 DeformationBone, with reasoned member names
    struct DeformationBone
    {
        hkQsTransformf transform;
        unsigned int boneIndex;
    };

    hkRefPtr<const hkaSkeleton> spSkeleton;
    NiPointer<NiNode> spUnparentedClothNode;
    hkBitField TransformsWritten;
    hkBitField TransformsNeededForScaling;
    hkBitField TransformsToPredict;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
    BSTArray<NiPoint3A, BSTArrayHeapAllocator> SkinBoneScales;
    BSTArray<unsigned short, BSTArrayHeapAllocator> SkinBoneScalesIndices;
    BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
    BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
};

// src: PC_PDB_2019 0x141daf3e0
void BSTransformSet::GatherDeformationBones(BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 32>& arClothDeformedBones)
{
    unsigned int boneCount = DeformationBoneA.size;
    const DeformationBone* end = nullptr;
    const DeformationBone* bones = nullptr;
    if (boneCount)
    {
        bones = static_cast<const DeformationBone*>(DeformationBoneA.data);
        end = bones + boneCount;
    }
    for (const DeformationBone* bone = bones; bone != end; ++bone)
    {
        const unsigned int boneIndex = bone->boneIndex;
        const NiPointer<NiAVObject>* entry = &static_cast<NiPointer<NiAVObject>*>(BoneMap.data)[boneIndex];
        const bool hasBone = !(!*entry);
        if (!*entry)
            continue;
        const NiPointer<NiAVObject>* object = hasBone ? entry : nullptr;
        if (TransformsWritten.get(static_cast<int>(bone->boneIndex)))
        {
            const NiPointer<NiAVObject> heldBone(*object);
            arClothDeformedBones.Append(heldBone);
        }
    }
}

}
}   // namespace ns_BSClothUtils_BSTransformSet_GatherDeformationBones

// @f4 0x141daf4b0  bshavok/BSClothUtils.cpp:113
namespace ns_FindTriShapeOwnerByName {
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(void* key, void** args);
struct Args { void** target; uint64_t* result; };
uint64_t FindTriShapeOwnerByName(void* apName, void* ap3d)
{
    uint64_t pshapeOwner = 0;
    if (apName) {
        Args args = { &apName, &pshapeOwner };
        BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(ap3d, (void**)&args);
        return pshapeOwner;
    }
    return 0;
}
}   // namespace ns_FindTriShapeOwnerByName

// @f4 0x141daf520  bshavok/BSClothUtils.cpp:117
namespace ns_BSClothUtils_lambda_ab125ee5_operator_call {
int BSFixedString_QLength(const FixedString* string);                     // nonzero when the string is set
void BSFixedString_ctor_2(FixedString* string, const FixedString* source); // copy-construct
void BSFixedString_operator_assign(FixedString* string, const FixedString* source); // assign
const char* BSFixedString_QString(const FixedString* string);             // text
void BSFixedString_dtor(FixedString* string);                          // release

struct SceneObject;

// Extra data carrying a string at +0x18.
struct StringExtraData {
    uint8_t pad00[0x18];
    FixedString value;    // 18
};

StringExtraData* NiObjectNET_GetExtraData(SceneObject* object, const void* key);

extern const uint8_t CachedNameExtraDataNameSC;

struct SceneObject {
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void* IsTriShape();           // 50: nonzero for the kind of object searched

    uint8_t pad08[0x8];
    FixedString name;                 // 10
    uint8_t pad18[0x10];
    SceneObject* parent;              // 28
};

// Visitor that looks for an object whose name (or name override from extra data)
// starts with the wanted text; stops once a result is set.
struct FindNamedObjectVisitor {
    const char** wanted;              // 00
    SceneObject** result;             // 08

    bool BSClothUtils_lambda_ab125ee5_operator_call(SceneObject* object);
};

// An exact name match gives the object itself; a prefix-only match gives its parent.
bool FindNamedObjectVisitor::BSClothUtils_lambda_ab125ee5_operator_call(SceneObject* apGeom)
{
    if (apGeom->IsTriShape() && BSFixedString_QLength(&apGeom->name))
    {
        FixedString geometryName;
        BSFixedString_ctor_2(&geometryName, &apGeom->name);
        StringExtraData* extra = NiObjectNET_GetExtraData(apGeom, &CachedNameExtraDataNameSC);
        if (extra)
            BSFixedString_operator_assign(&geometryName, &extra->value);
        size_t wantedLength = strlen(*wanted);
        if (strncmp(*wanted, BSFixedString_QString(&geometryName), wantedLength) == 0)
        {
            if (wantedLength == strlen(BSFixedString_QString(&geometryName)))
                *result = apGeom;
            else
                *result = apGeom->parent;
        }
        BSFixedString_dtor(&geometryName);
    }
    return *result != 0;
}
}   // namespace ns_BSClothUtils_lambda_ab125ee5_operator_call

// @f4 0x141daf630  bshavok/BSClothUtils.cpp:1102
namespace ns_BSClothUtils_ConvertBSTriShapeToBSDynamicTriShape {
// Turns a packed triangle shape into a dynamic one: unpacks positions, UVs,
// normals, tangents and bitangents from the shared vertex block into scrap
// buffers, builds the new shape from them, moves it into the old shape's
// parent with the old shape's properties, then frees the buffers.


class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};


class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;      // +0x08
};

class NiProperty : public NiRefObject
{
public:
    void* owner;        // +0x10
};


class BSGeometry : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void* GetSkinData();          // slot 0x1d8
    virtual void SetSkinData(void* data); // slot 0x1e0

    void* name;                     // +0x10
    uint64_t unk18[2];
    NiNode* parent;                 // +0x28
    uint64_t unk30[26];
    NiProperty* property;           // +0x100
    void* m_uFlags_Flags;                   // +0x108
    uint64_t unk110[4];
    void* unk130;                   // +0x130
    BSShaderProperty* shader;       // +0x138
    uint64_t spSkinInstance_m_pObject;
    void* vertexBlock;              // +0x148
    uint64_t vertexDesc;            // +0x150
    uint8_t type;                   // +0x158
    uint8_t Registered;
    uint16_t unk15a;
    uint32_t unk15c;
    uint32_t triangleCount;         // +0x160
    uint16_t vertexCount;           // +0x164
};

struct TriShapeDataAccess
{
    void* pQuery;            // +0x00
    uint64_t unk08[3];
    uint32_t uiVBSize;   // +0x20
    uint32_t unk24;
    uint8_t* pData;      // +0x28
    uint8_t* pIndices;       // +0x30
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* mem);
MemoryManager* MemoryManager_Instance();
uint64_t BSGeometry_GetVertexDesc(BSGeometry* shape);
TriShapeDataAccess* BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(void* table, void* block, bool lock);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* table, TriShapeDataAccess* entry);
void DirectX_PackedVector_XMConvertHalfToFloatStream(float* dst, int32_t dstStride, const uint8_t* src, uint64_t srcStride, uint64_t count);
void BSGraphics_Utility_ConvertUByteToFloatStream(float* dst, int32_t dstStride, const uint8_t* src, uint32_t srcStride, uint32_t count, float low, float high, void* unused);
BSGeometry* BSGraphics_Utility_CreateDynamicTriShape(uint32_t flags, uint32_t triangles, uint8_t* indices, uint32_t count, float* positions, float* uvs, void* a,
    float* normals, float* tangents, float* bitangents, void* b, void* c, void* d, void* e, void* f, void* g);
void BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors(BSGeometry* shape, float* positions, float* normals, float* tangents, float* bitangents, void* a, bool b);
void NiAVObject_CopyTransforms(BSGeometry* dst, BSGeometry* src);
void NiObjectNET_SetName(BSGeometry* dst, void** name);
void BSGeometry_AttachProperty_NiShadeProperty(BSGeometry* dst, BSShaderProperty* shader);

static inline void* VCall(void* obj, uint32_t offset)
{
    return (*(void***)obj)[offset / 8];
}

static inline BSGeometry* AsDynamicShape(BSGeometry* geom)
{
    return geom && geom->type == 4 ? geom : 0;
}

BSGeometry* BSClothUtils_ConvertBSTriShapeToBSDynamicTriShape(BSGeometry* apTriShape)
{
    if (BSGeometry* dynamic = AsDynamicShape(apTriShape))
        return dynamic;
    void** srcName = &apTriShape->name;
    if (apTriShape)
    {

    uint32_t count = apTriShape->vertexCount;
    uint64_t desc = BSGeometry_GetVertexDesc(apTriShape);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    float* positions = (float*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    float* normals;
    if (desc & 0x200800000000000)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        normals = (float*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        normals = 0;
    float* tangents;
    if (desc & 0x401000000000000)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        tangents = (float*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count * 12, 8);
    }
    else
        tangents = 0;
    float* bitangents = (normals && tangents) ? (float*)ScrapHeap_Allocate(MemoryManager_Instance()->GetThreadScrapHeap(), (uint64_t)count * 12, 8) : 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    float* uvs = (float*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), (uint64_t)count * 8, 8);
    TriShapeDataAccess* lock = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, apTriShape->vertexBlock, true);
    uint8_t* vertices = lock->pData;
    uint8_t* indices;
    if (lock->pQuery)
        indices = vertices + lock->uiVBSize;
    else
        indices = lock->pIndices;

    uint32_t stride = (uint32_t)(apTriShape->vertexDesc << 2) & 0x3c;
    uint32_t flags = 1;
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions, 12, vertices, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions + 1, 12, vertices + 2, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(positions + 2, 12, vertices + 4, stride, count);
    if (bitangents)
        DirectX_PackedVector_XMConvertHalfToFloatStream(bitangents, 12, vertices + 6, stride, count);
    uint32_t uvOffset = (uint32_t)(apTriShape->vertexDesc >> 6) & 0x3c;
    DirectX_PackedVector_XMConvertHalfToFloatStream(uvs, 8, vertices + uvOffset, stride, count);
    DirectX_PackedVector_XMConvertHalfToFloatStream(uvs + 1, 8, vertices + uvOffset + 2, stride, count);

    if (normals)
    {
        uint32_t normalOffset = (uint32_t)(apTriShape->vertexDesc >> 14) & 0x3c;
        flags |= 8;
        BSGraphics_Utility_ConvertUByteToFloatStream(normals, 3, vertices + normalOffset, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(normals + 1, 3, vertices + normalOffset + 1, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(normals + 2, 3, vertices + normalOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            BSGraphics_Utility_ConvertUByteToFloatStream(bitangents + 1, 3, vertices + normalOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }
    if (tangents)
    {
        uint32_t tangentOffset = (uint32_t)(apTriShape->vertexDesc >> 18) & 0x3c;
        flags |= 0x10;
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents, 3, vertices + tangentOffset, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents + 1, 3, vertices + tangentOffset + 1, stride, count, -1.0f, 1.0f, 0);
        BSGraphics_Utility_ConvertUByteToFloatStream(tangents + 2, 3, vertices + tangentOffset + 2, stride, count, -1.0f, 1.0f, 0);
        if (bitangents)
            BSGraphics_Utility_ConvertUByteToFloatStream(bitangents + 2, 3, vertices + tangentOffset + 3, stride, count, -1.0f, 1.0f, 0);
    }

    BSGeometry* shape = BSGraphics_Utility_CreateDynamicTriShape(flags, apTriShape->triangleCount, indices, count, positions, uvs, 0,
        normals, tangents, bitangents, 0, 0, 0, 0, 0, 0);
    BSDynamicTriShape_UpdateDynamicLandPositionsNormalsColors(shape, positions, normals, tangents, bitangents, 0, false);
    if (shape && apTriShape->parent)
    {
        _InterlockedIncrement(&apTriShape->refCount);
        NiNode* parent = apTriShape->parent;
        ((void (*)(NiNode*, BSGeometry*))VCall(parent, 0x1e8))(parent, apTriShape);
        ((void (*)(NiNode*, BSGeometry*, bool))VCall(parent, 0x1d0))(parent, shape, true);
        NiAVObject_CopyTransforms(shape, apTriShape);
        NiObjectNET_SetName(shape, srcName);
        NiProperty* prop = apTriShape->property;
        NiProperty* old = shape->property;
        if (old != prop)
        {
            if (prop)
                _InterlockedIncrement(&prop->refCount);
            shape->property = prop;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        NiProperty* own = shape->property;
        if (own && own->owner != shape)
            ((void (*)(NiProperty*, BSGeometry*))VCall(own, 0x140))(own, shape);
        shape->m_uFlags_Flags = apTriShape->m_uFlags_Flags;
        ((void (*)(BSGeometry*, void*))VCall(shape, 0x150))(shape, apTriShape->unk130);
        BSGeometry_AttachProperty_NiShadeProperty(shape, apTriShape->shader);
        shape->shader->SetFlag(1, false);
        shape->SetSkinData(apTriShape->GetSkinData());
        if (_InterlockedDecrement(&apTriShape->refCount) == 0)
            apTriShape->DeleteThis();
    }
    BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, lock);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), positions);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), normals);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), tangents);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), bitangents);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), uvs);
    return shape;
    }
    return 0;
}
}   // namespace ns_BSClothUtils_ConvertBSTriShapeToBSDynamicTriShape

// @f4 0x141dafe70  bshavok/BSClothUtils.cpp:1841
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_lambda_2fc68331_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMMaskW;

struct PackedRotation {
  __m128 row[3];

  __m128 rotate(__m128 v) const {
    // Q14: Broadcast the lanes in XYZ order, then weight the basis in YXZ order.
    PackedRotation lanes;
    lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
    lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
    lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
    PackedRotation weighted;
    weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
    weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
    weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
    return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline AffineMatrix loadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.setVector(_mm_load_ps(&src.m_Translate.x));
  return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
  AffineMatrix product;
  PackedRotation basis = loadTransform(left).rotation;
  PackedRotation input;
  input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  product.rotation.row[0] = basis.rotate(input.row[0]);
  input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  product.rotation.row[1] = basis.rotate(input.row[1]);
  product.rotation.row[2] = basis.rotate(input.row[2]);
  __m128 origin = _mm_load_ps(&left.m_Translate.x);
  __m128 position = _mm_load_ps(&right.m_Translate.x);
  __m128 rotated = Rotate(left.m_Rotate, position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DirectX_g_XMMask3);
  __m128 w = _mm_and_ps(position, DirectX_g_XMMaskW);
  __m128 xyz = _mm_and_ps(rotated, DirectX_g_XMMask3);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  result.m_fScale = 1.0f;
  storeTransform(result, product);
  return result;
}

static inline void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
  dest.m_pt[0] = src.m_pt[0];
  dest.m_pt[1] = src.m_pt[1];
  dest.m_pt[2] = src.m_pt[2];
  dest.m_pt[3] = src.m_pt[3];
}

static inline void copyRotation(NiMatrix3 &dest, const NiMatrix3 &src) {
  for (int i = 0; i < 3; ++i)
    copyRow(dest.m_pEntry[i], src.m_pEntry[i]);
}


// The closure holds the transform reference and receives the node as its first argument.
struct lambda_2fc68331f553379646c9d22e042eb059 {
  const NiTransform &transform;
  int operator()(NiNode *apNode) const;
};

// src: PC_PDB_2019 0x141dafe70
int lambda_2fc68331f553379646c9d22e042eb059::operator()(NiNode *apNode) const {
  NiTransform newWorldFromBone = transform * apNode->m_kWorld;
  apNode->m_kWorld.m_Translate = newWorldFromBone.m_Translate;
  copyRotation(apNode->m_kWorld.m_Rotate, newWorldFromBone.m_Rotate);
  apNode->m_kWorld.m_fScale = newWorldFromBone.m_fScale;
  if (apNode->m_pkParent) {
    NiTransform parentFromWorld;
    parentFromWorld.m_fScale = 1.0f;
    InvertTransform(parentFromWorld, TransposePairs::Load(apNode->m_pkParent->m_kWorld));
    NiTransform local = compose(parentFromWorld, newWorldFromBone);
    copyRotation(apNode->m_kLocal.m_Rotate, local.m_Rotate);
    apNode->m_kLocal.m_Translate = local.m_Translate;
    apNode->m_kLocal.m_fScale = local.m_fScale;
  }
  return 0;
}
}   // namespace ns_BSClothUtils_lambda_2fc68331_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141db0200  bshavok/BSClothUtils.cpp:2487
namespace ns_BSClothUtils_lambda_43578cf2_operator_call {
extern unsigned char CachedNameExtraDataNameSC[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int BSClothUtils_lambda_43578cf2_operator_call(void*, void* apGeom)
{
    if (NiObjectNET_GetExtraData(apGeom, CachedNameExtraDataNameSC) != 0) {
        NiObjectNET_RemoveExtraData(apGeom, CachedNameExtraDataNameSC);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSClothUtils_lambda_43578cf2_operator_call

// @f4 0x141db0240  bshavok/BSClothUtils.cpp:2493
extern unsigned char CachedNameExtraDataNameSC[];

void* NiObjectNET_GetExtraData(void*, void*);
void NiObjectNET_RemoveExtraData(void*, void*);

int BSClothUtils_lambda_43578cf2_helper_func_cdecl(void* object)
{
    if (NiObjectNET_GetExtraData(object, CachedNameExtraDataNameSC) != 0) {
        NiObjectNET_RemoveExtraData(object, CachedNameExtraDataNameSC);
    }
    return 0;
}

// @f4 0x141db02a0  bshavok/BSClothUtils.cpp:2514
namespace ns_BSClothUtils_lambda_a1d1e4a7_operator_call {
extern char BSClothExtraData_ExtraDataStr;  // the property key

void* NiObjectNET_GetExtraData(void* object, void* key);
void BSClothExtraData_SetWorld(void* property, int mode);

// Looks the property BSClothExtraData_ExtraDataStr up on the object (NiObjectNET_GetExtraData); when found, flags the holder's byte and runs
// BSClothExtraData_SetWorld on it. Returns 0.
int BSClothUtils_lambda_a1d1e4a7_operator_call(uint8_t** holder, void* apObj)
{
    void* property = NiObjectNET_GetExtraData(apObj, &BSClothExtraData_ExtraDataStr);
    if (property) {
        **holder = 1;
        BSClothExtraData_SetWorld(property, 0);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSClothUtils_lambda_a1d1e4a7_operator_call

// @f4 0x141db0300  bshavok/BSClothUtils.cpp:2632
namespace ns_BSClothUtils_lambda_fbc51225_operator_call {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
};

struct Type2_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int BSClothUtils_lambda_fbc51225_operator_call(Object* apThis, Arg1* apSkeleton)
{
	unsigned __int64 v0 = apSkeleton->u10 & 0xfffffffffffffffe;
	unsigned int u102 = hkStringPtr_getLength(&apSkeleton->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)apThis->u8, (const char*)v0, (int)((unsigned int)u102));
	Type2_0* v2;
	v2 = (Type2_0*)r1;
	if (!(unsigned int)r1)
	{
	Type2_0* v1 = apThis->p0;
	apThis->p0->p0 = apSkeleton;
	v2 = v1;
	}
	return !apThis->p0->p0;
}
}   // namespace ns_BSClothUtils_lambda_fbc51225_operator_call

// @f4 0x141db0390  bshavok/BSClothUtils.cpp:2672
namespace ns_BSClothUtils_lambda_0e919126_operator_call {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type3_0
{
	Arg1* p0;
};

unsigned int hkStringPtr_getLength(void*);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, size_t);

unsigned int BSClothUtils_lambda_0e919126_operator_call(Object* apThis, Arg1* arMesh)
{
	unsigned __int64 v0 = apThis->p8->u10 & 0xfffffffffffffffe;
	unsigned int u102 = hkStringPtr_getLength(&apThis->p8->u10);
	unsigned int r1 = (unsigned int)strncmp((const char*)arMesh->u0, (const char*)v0, (int)((unsigned int)u102));
	Type3_0* v2;
	v2 = (Type3_0*)r1;
	if (!(unsigned int)r1)
	{
	Type3_0* v1 = apThis->p0;
	apThis->p0->p0 = arMesh;
	v2 = v1;
	}
	return !apThis->p0->p0;
}
}   // namespace ns_BSClothUtils_lambda_0e919126_operator_call

// @f4 0x141db0590  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils {
struct hkBitFieldWords
{
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkBitFieldStorage
{
    hkBitFieldWords m_words;
    int m_numBits;
};

// Applies op to each word of ret and the matching word of a, storing the result in ret.
void hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils(hkBitFieldStorage& ret, const hkBitFieldStorage& a, uint32_t (*op)(uint32_t, uint32_t))
{
    int64_t numWords = a.m_words.m_size;
    uint32_t* dst = ret.m_words.m_data;
    const uint32_t* src = a.m_words.m_data;
    while (numWords--)
        dst[numWords] = op(dst[numWords], src[numWords]);
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_BSClothUtils

// @f4 0x141db05f0  bscore/BSTObjectArena.h:195
namespace ns_BSTObjectArena_Add_NiAVObject_NiPointer {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


Object2* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_Add_NiAVObject_NiPointer(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        NiRefObject* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace ns_BSTObjectArena_Add_NiAVObject_NiPointer

// @f4 0x141db06b0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ConstructItems_NiPoint3 {

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

// src: PC_PDB_2019 0x141db06b0
template <> template <>
void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned aiStartIndex, unsigned aiCount, NiPoint3 aP0)
{
    NiPoint3A* next = static_cast<NiPoint3A*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3A(aP0);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ConstructItems_NiPoint3

// @f4 0x141db07a0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BSClothUtils {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Stop = 0,
        ForEachResult_Continue = 1
    };
}

struct Mesh
{
    const char* m_name;
    uint8_t m_pad[0x20];
};

struct Page
{
    Mesh m_meshes[0x20];
    Page* m_next;
};

struct hclBufferDefinition
{
    uint8_t m_pad[0x10];
    const char* m_name;
};

struct Functor
{
    Mesh** m_ppResult;
    hclBufferDefinition* m_holder;
};

class Arena
{
public:
    uint8_t m_base[8];
    Page* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

int hkStringPtr_getLength(const void*);

extern "C" __declspec(dllimport) int __cdecl strncmp(const char*, const char*, uint64_t);

BSContainer::ForEachResult Arena::ForEach(const Functor& aFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    Page* page = pHead;
    uint32_t count = Size;
    Mesh* curr = (Mesh*)pCurrHeadPos;
    char* end = (char*)page + 0x500;
    while (count != 0)
    {
        --count;
        if (result != BSContainer::ForEachResult_Continue)
            break;
        hclBufferDefinition* holder = aFunctor.m_holder;
        const char* raw = holder->m_name;
        const char* str = (const char*)((uintptr_t)raw & ~(uintptr_t)1);
        int len = hkStringPtr_getLength((const void*)((char*)holder + 0x10));
        if (strncmp(curr->m_name, str, len) == 0)
            *aFunctor.m_ppResult = curr;
        result = (*aFunctor.m_ppResult == 0) ? BSContainer::ForEachResult_Continue
                                            : BSContainer::ForEachResult_Stop;
        curr = (Mesh*)((char*)curr + 0x28);
        if ((char*)curr >= end)
        {
            page = page->m_next;
            if (page != 0)
            {
                curr = (Mesh*)page;
                end = (char*)page + 0x500;
            }
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_BSClothUtils

// @f4 0x141db0870  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_fbc51225 {
void BSTScatterTableBase_ForEachImpl_lambda_fbc51225(void* self, void** value);

void BSTSetBase_ForEach_lambda_fbc51225(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_fbc51225((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_fbc51225

// @f4 0x141db0890  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fbc51225 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

// src: Havok SDK (hkaSkeleton: the name follows hkReferencedObject)
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
};

// The lambda passed to ForEach (captures the result by reference and the name): find the skeleton with that name.
struct FindSkeletonFunctor
{
    BSContainer::ForEachResult operator()(const hkRefPtr<hkaSkeleton>& arSkeleton) const
    {
        hkaSkeleton* pSkeleton = arSkeleton;
        if (!strncmp(pName, pSkeleton->m_name.cString(), pSkeleton->m_name.getLength()))
            rpFound = pSkeleton;
        return rpFound ? BSContainer::kStop : BSContainer::kContinue;
    }
    hkaSkeleton*& rpFound;
    const char* pName;
};

typedef BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > SkeletonSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x141db0890
void BSTScatterTableBase_ForEachImpl_lambda_fbc51225(const SkeletonSet::table_type* apTable, const SkeletonSet::SetForEachConstShimFunctor<FindSkeletonFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fbc51225

// @f4 0x141db0980  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7 {
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

extern uint8_t BSClothExtraData_ExtraDataStr;

void* NiObjectNET_GetExtraData(NiAVObject* object, void* type);
void BSClothExtraData_SetWorld(void* target, int arg);

int BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(NiAVObject* apAVObject, uint8_t** visitor)
{
    int result = 0;
    if (apAVObject) {
        void* found = NiObjectNET_GetExtraData(apAVObject, &BSClothExtraData_ExtraDataStr);
        if (found) {
            **visitor = 1;
            BSClothExtraData_SetWorld(found, 0);
        }
        if (Node* node = apAVObject->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a1d1e4a7

// @f4 0x141db0a40  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSClothUtils_lambda_ab125ee5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSClothUtils_lambda_ab125ee5_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ab125ee5

// @f4 0x141db0b00  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_43578cf2 {
struct RttiKey;
extern uint8_t CachedNameExtraDataNameSC;
void* NiObjectNET_GetExtraData(void* object, const void* key);
void  NiObjectNET_RemoveExtraData(void* object, const void* key);

struct NiAVObject;
struct Container {
    char      pad[0x128];
    NiAVObject**    children;  // 0x128
    char      pad2[0x132 - 0x130];
    uint16_t  childCount;  // 0x132
    NiAVObject* GetChild(uint32_t index) const { return children[index]; }
};

struct NiAVObject {
    virtual void Vfunc0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Vfunc3();
    virtual Container* GetContainer();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* GetSpecial();
};

uint32_t BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(NiAVObject* apAVObject, void* visitor)
{
    uint32_t result = 0;
    if (apAVObject) {
        void* special = apAVObject->GetSpecial();
        if (special) {
            if (NiObjectNET_GetExtraData(special, &CachedNameExtraDataNameSC)) {
                NiObjectNET_RemoveExtraData(special, &CachedNameExtraDataNameSC);
            }
        } else {
            Container* container = apAVObject->GetContainer();
            if (container) {
                uint32_t count = container->childCount;
                for (uint32_t i = 0; i < count && result != 1; i++) {
                    result = BSVisit_TraverseScenegraphGeometries_lambda_43578cf2(container->GetChild(i), visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_43578cf2

// @f4 0x141db0be0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSClothUtils_lambda_ce4fe95d_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSClothUtils_lambda_ce4fe95d_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_ce4fe95d

// @f4 0x141db0ca0  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_2fc68331 {
// BSVisit_TraverseScenegraphNodes_lambda_2fc68331: walks a scene graph depth first. Each node is handed to BSClothUtils_lambda_2fc68331_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};


uint32_t BSClothUtils_lambda_2fc68331_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_2fc68331(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = BSClothUtils_lambda_2fc68331_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_2fc68331(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_2fc68331

// @f4 0x141db1170  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hclTransformSetUsage_TransformTracker {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// class key unknown (no RTTI)
class hclTransformSetUsage {
public:
    // class key unknown (no RTTI)
    struct TransformTracker {
    public:
        // hclTransformSetUsage::TransformTracker::~TransformTracker  // src: modding community (Buffout 4 PDB)
        void hclTransformSetUsage_TransformTracker_dtor();

        uint8_t data[0x48];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].hclTransformSetUsage_TransformTracker_dtor();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hclTransformSetUsage_TransformTracker

// @f4 0x141db11f0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short {
// src: reasoned; a one-byte functor passed by value (like an STL predicate)
struct Predicate {
    bool flag;
};

void hkAlgorithm_quickSortRecursive_ushort(void* items, int low, int high, Predicate predicate);

// src: reasoned; runs hkAlgorithm_quickSortRecursive_ushort over [0, count - 1] when there are at least two items (a sort entry point). Name unknown.
void hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short(void* pArr, int iSize, Predicate cmpLess)
{
    if (iSize > 1) {
        hkAlgorithm_quickSortRecursive_ushort(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_unsigned_short_hkAlgorithm_less_unsigned_short

// @f4 0x141db1210  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_ushort_less {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141db1210
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<unsigned short, less<unsigned short> >(unsigned short* pArr, int d, int h, less<unsigned short> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_ushort_less

// @f4 0x141db1380  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSDynamicTriShape_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSDynamicTriShape_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSDynamicTriShape_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSDynamicTriShape_ctor

// @f4 0x141db13b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_ctor

// @f4 0x141db1440  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_ctor

// @f4 0x141db1490  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSClothUtils {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSClothUtils(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSClothUtils

// @f4 0x141db1640  bshavok/BSClothUtils.cpp:1203
namespace ns_BSClothUtils_BSTriShapeBuffer_ctor {
struct BSTriShapeBuffer;
struct Object3;
struct Object4;
struct hclBufferDefinition;

struct BSTriShapeBuffer
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    int8_t m10;
    uint8_t pad11[0x17];
    void* m28;
    int m30;
    uint8_t m34;
    unsigned char m35;
    bool pad36[0x2];
    unsigned char m38;
    uint8_t pad39[0x17];
    unsigned char m50;
    uint8_t pad51[0x17];
    unsigned char m68;
    char pad69[0xa7];
    Object4* __restrict m110;
    bool m118;
    uint8_t pad119[0x7];
    void* m120;
    void* m128;
    void* m130;
};


struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x160];
    int m160;
    uint16_t m164;
};

struct hclBufferDefinition
{
    uint8_t pad0[0x2c];
    unsigned char m2c;
    uint8_t pad2d[0x3];
    unsigned char m30;
    uint8_t pad31[0x3];
    unsigned char m34;
};

extern unsigned char BSClothUtils_BSTriShapeBuffer_vftable[];
uint64_t BSGeometry_GetVertexDesc(Object4*);
void BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(BSTriShapeBuffer*);
void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(BSTriShapeBuffer*, void*, uint16_t, void*);
void hclBuffer_ctor(BSTriShapeBuffer*);

void* BSClothUtils_BSTriShapeBuffer_ctor(BSTriShapeBuffer* apArg1, BSTriShape* arTriShape, hclBufferDefinition* arBufferDefinition)
{
    int64_t mask;
    mask = 0;
    hclBuffer_ctor(apArg1);
    int64_t mask2;
    *(void**)apArg1 = BSClothUtils_BSTriShapeBuffer_vftable;
    (&apArg1->m110)[0] = (Object4*)(arTriShape);
    if (0 != arTriShape)
    {
        _InterlockedIncrement((long*)&arTriShape->m_uiRefCount);
    }
    Object4* ts;
    ts = apArg1->m110;
    Object3* sub = (Object3*)&apArg1->m118;
    apArg1->m120 = (void*)mask;
    (&apArg1->m128)[0] = (void*)mask;
    apArg1->m130 = (void*)mask;
    sub->m0 = (void*)mask;
    BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m10, ((ts->m164)), sub);
    Object4* ts2;
    ts2 = (&apArg1->m110)[0];
    int32_t value3;
    value3 = ts2->m160;
    apArg1->m28 = (void*)mask;
    (&apArg1->m34)[0] = 0x2;
    apArg1->m35 = 0x1;
    apArg1->m30 = value3;
    mask = 0x200800000000000;
    if (arBufferDefinition->m2c != 0xfa && (BSGeometry_GetVertexDesc(apArg1->m110) & mask) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m38, apArg1->m110->m164, &apArg1->m120);
    }
    mask2 = 0x401000000000000;
    if ((&arBufferDefinition->m34)[0] != 0xfa && (mask2 & BSGeometry_GetVertexDesc((&apArg1->m110)[0])) != 0)
    {
        auto t1 = apArg1->m110->m164;
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m68, ((t1)), &apArg1->m128);
    }
    if (0xfa != arBufferDefinition->m30 && (mask & BSGeometry_GetVertexDesc(apArg1->m110)) != 0 && (BSGeometry_GetVertexDesc(apArg1->m110) & mask2) != 0)
    {
        BSClothUtils_BSTriShapeBuffer_setupTempBuffer(apArg1, &apArg1->m50, (apArg1->m110->m164), &apArg1->m130);
    }
    BSClothUtils_BSTriShapeBuffer_fillInitialBuffers(apArg1);
    return apArg1;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_ctor

// @f4 0x141db1820
namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_ctor {
struct Mesh;

struct Mesh
{
	char pad00[0x8];
	unsigned __int64 SectionA_pScrapHeap;
	unsigned __int64 SectionA_pBuffer;
	unsigned int SectionA_uiAllocSize;
	char pad1c[0x4];
	Member20_Object k20;
};

void BSTArrayBase_ctor(void*);

Mesh* BSClothUtils_BSInstantiationUtil_Mesh_ctor(Mesh* apThis)
{
	apThis->SectionA_pScrapHeap = 0;
	apThis->SectionA_pBuffer = 0;
	apThis->SectionA_uiAllocSize = 0;
	BSTArrayBase_ctor(&apThis->k20);
	return apThis;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_Mesh_ctor

// @f4 0x141db1bd0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.inl:11
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates

struct hclTransformSetUsage
{
    struct TransformTracker
    {
        hkArray<unsigned int, hkContainerHeapAllocator> m_a;
        int m_aUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_b;
        int m_bUsed;
        hkArray<unsigned int, hkContainerHeapAllocator> m_c;
        int m_cUsed;
        TransformTracker() throw() : m_aUsed(0), m_bUsed(0), m_cUsed(0) {}
        ~TransformTracker();
    };

    hkUint8 m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;

    hclTransformSetUsage() throw();
};

// src: PC_PDB_2019 0x141db1bd0
hclTransformSetUsage::hclTransformSetUsage() throw()
{
    m_perComponentFlags[0] = 0;
    m_perComponentFlags[1] = 0;
    for (int i = 0; i < m_perComponentTransformTrackers.getSize(); ++i)
    {
        hkString::memSet4(m_perComponentTransformTrackers[i].m_a.begin(), 0, m_perComponentTransformTrackers[i].m_a.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_c.begin(), 0, m_perComponentTransformTrackers[i].m_c.getSize());
        hkString::memSet4(m_perComponentTransformTrackers[i].m_b.begin(), 0, m_perComponentTransformTrackers[i].m_b.getSize());
    }
    m_perComponentTransformTrackers.setSize(2);
}
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141db1d50  Havok/common/base/container/bitfield/hkBitField.h:471
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkBitField_ctor_BSClothUtils {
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

    Storage m_storage;
};

// A resizable set of bits stored in 32-bit words.  src: PC_PDB_2019 (class name and base of 0x141db1d50)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {
public:
    hkBitField(const hkBitField& other);
};

// src: PC_PDB_2019 0x141db1d50
hkBitField::hkBitField(const hkBitField& other)
    : hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >(other.m_storage.m_numBits)
{
    const int n = m_storage.m_words.getSize() < other.m_storage.m_words.getSize() ? m_storage.m_words.getSize()
                                                                                    : other.m_storage.m_words.getSize();
    hkArray<unsigned int, hkContainerHeapAllocator>::copy(m_storage.m_words.m_data, other.m_storage.m_words.m_data, n);
}
}   // namespace ns_hkBitField_ctor_BSClothUtils
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141db1e80  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSClothUtils();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSClothUtils_BSTransformSet_DeformationBoneArray::BSTArray_dtor_BSClothUtils()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSClothUtils

// @f4 0x141db1ec0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor {
struct NiPoint3A;  // NiPoint3A
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3AArray::BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_dtor

// @f4 0x141db1f30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_unsigned_short_hkContainerTempAllocator_dtor(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_dtor

// @f4 0x141db1f90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclTransformSetUsage {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hclTransformSetUsage {
    struct TransformTracker {
        ~TransformTracker();
        uint8_t data[0x48];
    };
};


template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141db1f90
template <>
hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray() {
    hclTransformSetUsage::TransformTracker* p = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        p[i].~TransformTracker();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(this).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hclTransformSetUsage::TransformTracker)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hclTransformSetUsage

// @f4 0x141db2150
namespace ns_hclTransformSetUsage_TransformTracker_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc


struct TransformTracker
{
    hkArray<int> a;     // 0x00
    int pad10[2];
    hkArray<int> b;     // 0x18
    int pad28[2];
    hkArray<int> c;     // 0x30

    void hclTransformSetUsage_TransformTracker_dtor();
};

void TransformTracker::hclTransformSetUsage_TransformTracker_dtor()
{
    c.clearAndDeallocate();
    b.clearAndDeallocate();
    a.clearAndDeallocate();
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_dtor

// @f4 0x141db22b0
namespace ns_hclTransformSetUsage_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}


// Which transforms of a transform set a cloth instance reads or writes.
class hclTransformSetUsage {
public:
    // The per-component record of the transforms touched.
    struct TransformTracker {
        ~TransformTracker();
        char m_data[0x48];
    };

    ~hclTransformSetUsage();

    uint8_t m_perComponentFlags[2];
    hkArray<TransformTracker, hkContainerHeapAllocator> m_perComponentTransformTrackers;
};

// src: PC_PDB_2019 0x141db22b0
hclTransformSetUsage::~hclTransformSetUsage()
{
}
}   // namespace ns_hclTransformSetUsage_dtor

// @f4 0x141db2340  Havok/cloth/cloth/buffer/hclBuffer.h:24
namespace ns_hclBuffer_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclBuffer_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclBuffer_operator_new

// @f4 0x141db2370  Havok/cloth/cloth/transformset/hclTransformSet.h:23
namespace ns_hclTransformSet_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclTransformSet_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclTransformSet_operator_new

// @f4 0x141db23a0  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.h:80
namespace ns_hclTransformSetUsage_TransformTracker_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// The slot of the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The per-thread set of allocators.
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

// Returns a 0x48-byte block to the calling thread's heap; a null pointer is ignored.
void hclTransformSetUsage_TransformTracker_operator_delete(void* p)
{
    if (p) {
        hkMemoryRouter::getInstance().heap->blockFree(p, 0x48);
    }
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_operator_delete

// @f4 0x141db23e0  Havok/cloth/cloth/buffer/hclBuffer.h:24
namespace ns_hclBuffer_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBuffer_operator_delete

// @f4 0x141db2430  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.h:41
namespace ns_hclInstantiationUtil_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclInstantiationUtil_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclInstantiationUtil_operator_delete

// @f4 0x141db2480  Havok/cloth/cloth/transformset/hclTransformSet.h:23
namespace ns_hclTransformSet_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclTransformSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclTransformSet_operator_delete

// @f4 0x141db2620
namespace ns_hkBitFieldBase_operator_assign {
void hkBitFieldStorage_operator_assign_hkArray(void* apThis);

void* hkBitFieldBase_operator_assign(void* apThis)
{
	hkBitFieldStorage_operator_assign_hkArray(apThis);
	return apThis;
}
}   // namespace ns_hkBitFieldBase_operator_assign

// @f4 0x141db2640
namespace ns_hkBitFieldStorage_operator_assign_hkArray {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
    virtual void bufFree(void* block, uint32_t size);
};

struct Object {
    uint32_t* data;
    int32_t size;
    int32_t capacity;
    uint32_t unk10;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

Object* hkBitFieldStorage_operator_assign_hkArray(Object* dest, Object* source)
{
    int32_t capacity = dest->capacity;
    int32_t available = capacity & 0x3fffffff;

    if (available < source->size) {
        if (capacity >= 0)
            GlobalAllocator()->bufFree(dest->data, (uint32_t)(available * 4));
        int bytes = source->size * 4;
        dest->data = (uint32_t*)GlobalAllocator()->bufAlloc(&bytes);
        dest->capacity = bytes / 4;
    }

    int32_t count = source->size;
    uint32_t* destData = dest->data;
    dest->size = count;
    uint32_t* sourceData = source->data;

    for (int32_t i = 0; i < count; ++i)
        destData[i] = sourceData[i];

    dest->unk10 = source->unk10;
    return dest;
}
}   // namespace ns_hkBitFieldStorage_operator_assign_hkArray

// @f4 0x141db2700
namespace ns_hclTransformSetUsage_TransformTracker_operator_assign {
void hkBitFieldStorage_operator_assign_hkArray(void* target, const void* source);

// Copies the three 0x18-byte parts of the source into the target (hkBitFieldStorage_operator_assign_hkArray each); returns the target.
char* hclTransformSetUsage_TransformTracker_operator_assign(char* target, const char* source)
{
    hkBitFieldStorage_operator_assign_hkArray(target, source);
    hkBitFieldStorage_operator_assign_hkArray(target + 0x18, source + 0x18);
    hkBitFieldStorage_operator_assign_hkArray(target + 0x30, source + 0x30);
    return target;
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_operator_assign

// @f4 0x141db28a0
namespace ns_hkBitField_operator_assign {
struct ChainedObject
{
    ChainedObject* hkBitField_operator_assign();
};

void hkBitFieldStorage_operator_assign_hkArray(ChainedObject* object);

// Runs the setup step and returns the object for chaining.
ChainedObject* ChainedObject::hkBitField_operator_assign()
{
    hkBitFieldStorage_operator_assign_hkArray(this);
    return this;
}
}   // namespace ns_hkBitField_operator_assign

// @f4 0x141db29a0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call {
struct StringHolder
{
    char* text;
};

struct NameRef
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Matcher
{
    void* unk00;
    char* text;
};

struct Target
{
    void** slot;
};

int hkStringPtr_getLength(void* stringBase);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call(Matcher** matcher, NameRef** akKey)
{
    Matcher* self = *matcher;
    NameRef* name = *akKey;
    char* text = (char*)(name->unk10 & 0xfffffffffffffffe);
    int length = hkStringPtr_getLength(&name->unk10);
    if (strncmp(self->text, text, length) == 0)
    {
        *(void**)self->unk00 = name;
    }
    return *(void**)self->unk00 == 0;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fbc51225_operator_call

// @f4 0x141db2a20
namespace ns_BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor {
struct BSInstantiationUtil;
struct Result1;
class hkMemoryAllocator;

struct BSInstantiationUtil
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x1c];
	Member28_Object k28;
};

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(BSInstantiationUtil*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
void BSTObjectArena_dtor_BSClothUtils(void*);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

BSInstantiationUtil* BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor(BSInstantiationUtil* apThis, unsigned int auiArg1)
{
	BSTObjectArena_dtor_BSClothUtils(&apThis->k28);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x68;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_BSClothUtils_BSInstantiationUtil_scalar_deleting_dtor

// @f4 0x141db2a90
namespace ns_BSClothUtils_BSTransformSet_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void BSClothUtils_BSTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTransformSet_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x1c0);
    }
    return self;
}
}   // namespace ns_BSClothUtils_BSTransformSet_scalar_deleting_dtor

// @f4 0x141db2af0
namespace ns_BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void BSClothUtils_BSTriShapeBuffer_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    BSClothUtils_BSTriShapeBuffer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x140);
    }
    return self;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_scalar_deleting_dtor

// @f4 0x141db2b50
namespace ns_hclTransformSetUsage_TransformTracker_scalar_deleting_dtor {
struct Result1;
class hkMemoryAllocator;

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hclTransformSetUsage_TransformTracker_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hclTransformSetUsage_TransformTracker_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hclTransformSetUsage_TransformTracker_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(auiArg0, 0x48);
	}
	}
	return auiArg0;
}
}   // namespace ns_hclTransformSetUsage_TransformTracker_scalar_deleting_dtor

// @f4 0x141db2ba0
namespace ns_hclInstantiationUtil_scalar_deleting_dtor {
struct hclInstantiationUtil;
struct Result0;
class hkMemoryAllocator;

struct hclInstantiationUtil
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
};

struct Result0
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(hclInstantiationUtil*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

hclInstantiationUtil* hclInstantiationUtil_scalar_deleting_dtor(hclInstantiationUtil* apThis, unsigned char auiArg1)
{
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)auiArg1 & 1))
	{
	unsigned short v0 = apThis->ua;
	unsigned int v1;
	v1 = 0x20;
	if ((unsigned short)v0 != 0xffff)
	{
	v1 = (unsigned short)v0;
	}
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r0->p58->blockFree(apThis, v1);
	}
	return apThis;
}
}   // namespace ns_hclInstantiationUtil_scalar_deleting_dtor

// @f4 0x141db2c00
namespace ns_hclTransformSet_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


extern void hclTransformSet_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* hclTransformSet_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hclTransformSet_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x30);
    }
    return self;
}
}   // namespace ns_hclTransformSet_scalar_deleting_dtor

// @f4 0x141db2df0  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_BSClothUtils {
uint64_t BSTObjectArena_Reserve_BSClothUtils();
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t BSTObjectArena_Allocate_BSClothUtils()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BSClothUtils();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = 0;
        BSTArrayBase_ctor(callResult1 + 0x20);
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_BSTObjectArena_Allocate_BSClothUtils

// @f4 0x141db2e30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSClothUtils_BSTransformSet_DeformationBoneArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSClothUtils

// @f4 0x141db2e60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Clear {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint3AArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Clear

// @f4 0x141db2f70  bscore/BSTObjectArena.h:72
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x500];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x500)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x508);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x28;
    return result;
}

// @f4 0x141db3000  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);


// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x141db3000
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

template bool BSTArray<NiPointer<NiAVObject> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_NiAVObject_BSTArrayHeapAllocator_SetSize

// @f4 0x141db3150  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_clearAndDeallocate {

struct TransformTracker;
void hclTransformSetUsage_TransformTracker_dtor(TransformTracker* entry);

struct TransformTracker {
    uint8_t unk00[0x48];
};

struct hkEntryArray {
    void hkArrayBase_hclTransformSetUsage_TransformTracker_clearAndDeallocate(hkMemoryAllocator* allocator);

    TransformTracker* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

// Destroys the entries in reverse and frees the storage.
void hkEntryArray::hkArrayBase_hclTransformSetUsage_TransformTracker_clearAndDeallocate(hkMemoryAllocator* alloc) {
    TransformTracker* data = m_data;
    for (int32_t i = m_size - 1; i >= 0; --i) {
        hclTransformSetUsage_TransformTracker_dtor(&data[i]);
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(TransformTracker));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_clearAndDeallocate

// @f4 0x141db31e0  Havok/cloth/cloth/buffer/hclBuffer.h:33
namespace ns_hclBuffer_getRuntimeBufferSize {
class hclBuffer;

int hclBuffer_getRuntimeBufferSize(const hclBuffer*)
{
    return 0;
}
}   // namespace ns_hclBuffer_getRuntimeBufferSize

// @f4 0x141db31f0  Havok/cloth/cloth/buffer/hclBuffer.h:36
namespace ns_hclBuffer_prepareRuntimeBuffers {
class hclBuffer;
// Returns its second argument unchanged.
void* hclBuffer_prepareRuntimeBuffers(hclBuffer* object, void* buffer)
{
    return buffer;
}
}   // namespace ns_hclBuffer_prepareRuntimeBuffers

// @f4 0x141db3200  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_reserve {
// src: modding community (Havok hkResult)
struct LocalHkResult
{
    LocalHkResult(int32_t value) : result(value) {}

    int32_t result; // 0 for success
};

struct Allocator;

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    LocalHkResult hkArrayBase_hclTransformSetUsage_TransformTracker_reserve(Allocator* allocator, int32_t count);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Reallocates the array's storage to the capacity, keeping its items.
LocalHkResult hkArrayUtil_reserve(Allocator* allocator, Array* array, int32_t capacity, int32_t itemSize);

// Makes room for count 0x48-byte items, at least doubling the capacity when it grows.
LocalHkResult Array::hkArrayBase_hclTransformSetUsage_TransformTracker_reserve(Allocator* alloc, int32_t n)
{
    int32_t capacity = capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n)
    {
        int32_t doubled = capacity * 2;
        return hkArrayUtil_reserve(alloc, this, n < doubled ? doubled : n, 0x48);
    }
    return LocalHkResult(0);
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_reserve

// @f4 0x141db3250  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141db3250
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBitField
{
public:
    hkBitField() : m_numBits(0) {}

    hkArray<unsigned int, hkContainerHeapAllocator> m_words;
    int                                             m_numBits;
};

class hclTransformSetUsage
{
public:
    struct TransformTracker
    {
        ~TransformTracker();

        hkBitField m_read;
        hkBitField m_readBeforeWrite;
        hkBitField m_written;
    };
};

template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_setSize

// @f4 0x141db3350  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkMatrix4f_setSize_BSClothUtils {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141db3350
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator& alloc, int n, hkMatrix4f const& fill);
}   // namespace ns_hkArrayBase_hkMatrix4f_setSize_BSClothUtils

// @f4 0x141db33f0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkQsTransformf_setSize_BSClothUtils {
// hkArrayBase<hkQsTransformf>::_setSize: grows the storage (doubling) when needed and fills new slots with a copy.
// src: symbol map (?_setSize@?$hkArrayBase@VhkQsTransformf@@@@QEAAXAEAVhkMemoryAllocator@@HAEBVhkQsTransformf@@@Z)


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};


template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n, const hkQsTransformf& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, sizeof(hkQsTransformf));
    }
    hkArrayUtil::constructWithCopy<hkQsTransformf>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_setSize_BSClothUtils

// @f4 0x141db3510  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_clear {
// Transform tracker stored in the transform set usage array.  // src: PDB 1.10.155
struct TransformTracker
{
    char data[72];
};

// Havok array base holding transform trackers.  // src: PDB 1.10.155
struct TransformTrackerArray
{
    TransformTracker* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// TransformTracker destructor.
extern "C" void hclTransformSetUsage_TransformTracker_dtor(TransformTracker* element);

// hkArrayBase<TransformTracker>::clear  // src: PDB 1.10.155
void hkArrayBase_hclTransformSetUsage_TransformTracker_clear(TransformTrackerArray* array)
{
    TransformTracker* data = array->m_data;
    for (int index = array->m_size - 1; index >= 0; --index)
    {
        hclTransformSetUsage_TransformTracker_dtor(&data[index]);
    }
    array->m_size = 0;
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_clear

// @f4 0x141db3560  Havok/cloth/cloth/transformset/usage/hclTransformSetUsage.inl:66
// Counter array: pointer and length.
struct CounterArray
{
    int* values;
    int count;  // 0x08
    uint32_t pad0c;
    uint64_t pad10;

    void Clear()
    {
        int* value = values;
        for (int i = count - 1; i >= 0; --i)
            *value++ = 0;
    }
};

// Statistics for one slot: three counter arrays.
struct SlotStatistics
{
    CounterArray first;   // 0x00
    CounterArray second;  // 0x18
    CounterArray third;   // 0x30
};

// Statistics table with two header flags.
struct StatisticsTable
{
    bool dirty;
    bool active;  // 0x01
    uint8_t pad02[6];
    SlotStatistics* slots;  // 0x08
    int slotCount;          // 0x10

    void hclTransformSetUsage_clear();
};

// Clears both flags and every counter of every slot.
void StatisticsTable::hclTransformSetUsage_clear()
{
    dirty = false;
    active = false;
    for (int i = 0; i < slotCount; ++i)
    {
        slots[i].first.Clear();
        slots[i].third.Clear();
        slots[i].second.Clear();
    }
}

// @f4 0x141db35e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkArrayBase {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

const int CAPACITY_MASK = 0x3FFFFFFF;
const int DONT_DEALLOCATE_FLAG = (int)0x80000000;

void hkArray_unsigned_short_hkContainerTempAllocator_clearAndDeallocate(hkArrayBase* array)
{
    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;

    if (capacityAndFlags >= 0)
    {
        int numBytes = (capacityAndFlags & CAPACITY_MASK) * 2;
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(array->m_data, numBytes);
    }

    array->m_data = 0;
    array->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141db3640  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsage {
// src: PC_PDB_2019 0x141db3640 (hkArray<hclTransformSetUsage::TransformTracker,hkContainerHeapAllocator>::clearAndDeallocate,
// BSHavok/BSClothUtils.cpp); body follows the Havok hkArrayBase/hkArrayUtil templates.

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);   // slot 4

	template <class T>
	void _bufFree(T* p, int numElem) { bufFree(p, numElem * (int)sizeof(T)); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hclTransformSetUsage::TransformTracker, 0x48 bytes)
class hclTransformSetUsage
{
public:
	struct TransformTracker
	{
		~TransformTracker();

		char m_data[0x48];
	};
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
	template <class T>
	static void destruct(T* t, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			t[i].~T();
	}
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clear()
	{
		hkArrayUtil::destruct(m_data, m_size);
		m_size = 0;
	}

	void _clearAndDeallocate(hkMemoryAllocator& alloc)
	{
		clear();
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			alloc._bufFree<T>(m_data, getCapacity());
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
	void clearAndDeallocate();
};

template <class T, class Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
	this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hclTransformSetUsage

// @f4 0x141db36c0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_copy {
// Copies one sub-object pair.  src: reasoned name
extern "C" void hkBitFieldStorage_operator_assign_hkArray(void* aDestination, const void* aSource);

// One 0x18-byte sub-object.
// src: reasoned name
struct hkBitField
{
    char pad0[0x18];
};

// A 0x48-byte element made of three sub-objects.
// src: reasoned name
struct TransformTracker
{
    hkBitField m_first;   // +0x00
    hkBitField m_second;  // +0x18
    hkBitField m_third;   // +0x30
};

// Copies the three sub-objects of each element pair.
// src: reasoned name
void hkArrayBase_hclTransformSetUsage_TransformTracker_copy(TransformTracker* dst, const TransformTracker* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        hkBitFieldStorage_operator_assign_hkArray(&dst[i].m_first, &src[i].m_first);
        hkBitFieldStorage_operator_assign_hkArray(&dst[i].m_second, &src[i].m_second);
        hkBitFieldStorage_operator_assign_hkArray(&dst[i].m_third, &src[i].m_third);
    }
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_copy

// @f4 0x141db3910  bshavok/BSClothUtils.cpp:1391
namespace ns_BSClothUtils_BSTriShapeBuffer_fillInitialBuffers {
struct hclBuffer {
  char bufferDescription[0x40];
  unsigned numNormals;
  char normalLayout[0x14];
  unsigned numTangents;
  char tangentLayout[0x14];
  unsigned numBiNormals;
  char remainingLayout[0x9c];
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
  BSTriShape *spTriShape;
  __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;

protected:
  void fillInitialBuffers();
};
} // namespace BSClothUtils

extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *);
extern void BSDynamicTriShape_UnlockDynamicData(BSDynamicTriShape *);
extern float *DirectX_PackedVector_XMConvertHalfToFloatStream(float *, size_t, const unsigned short *, size_t,
                            size_t);
extern void BSGraphics_Utility_ConvertUByteToFloatStream(float *, unsigned, const unsigned char *, unsigned,
                          unsigned, float, float, unsigned short *);
extern const __m128 DirectX_g_XMInfinity, DirectX_g_XMQNaN;

namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR XMVector3Normalize(const XMVECTOR &V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
  vLengthSq = _mm_cmpneq_ps(DirectX_g_XMInfinity, vLengthSq);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

// src: PC_PDB_2019 0x141db3910
void BSClothUtils::BSTriShapeBuffer::fillInitialBuffers() {
  BSDynamicTriShape *shape = spTriShape->ucType == 4
                                 ? static_cast<BSDynamicTriShape *>(spTriShape)
                                 : 0;
  unsigned vertexCount = spTriShape->VertexCount;
  if (!shape)
    return;
  const unsigned char *data =
      static_cast<const unsigned char *>(BSDynamicTriShape_LockDynamicDataForRead(shape));
  unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
  if (pPositionBuffer) {
    const unsigned short *positions =
        reinterpret_cast<const unsigned short *>(data);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[0], 16, positions, stride,
                  vertexCount);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[1], 16, positions + 1, stride,
                  vertexCount);
    DirectX_PackedVector_XMConvertHalfToFloatStream(&pPositionBuffer->m128_f32[2], 16, positions + 2, stride,
                  vertexCount);
    if (pTangentBuffer)
      DirectX_PackedVector_XMConvertHalfToFloatStream(&pTangentBuffer->m128_f32[0], 16, positions + 3, stride,
                    vertexCount);
  }
  if (pNormalBuffer) {
    const unsigned char *source =
        data + (static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[0], 4, source, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[1], 4, source + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pNormalBuffer->m128_f32[2], 4, source + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      BSGraphics_Utility_ConvertUByteToFloatStream(&pTangentBuffer->m128_f32[1], 4, source + 3, stride,
                    vertexCount, -1.0f, 1.0f, 0);
  }
  if (pBiNormalBuffer) {
    unsigned offset =
        (static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[0], 4, data + offset, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[1], 4, data + offset + 1, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    BSGraphics_Utility_ConvertUByteToFloatStream(&pBiNormalBuffer->m128_f32[2], 4, data + offset + 2, stride,
                  vertexCount, -1.0f, 1.0f, 0);
    if (pTangentBuffer)
      BSGraphics_Utility_ConvertUByteToFloatStream(&pTangentBuffer->m128_f32[2], 4, data + offset + 3,
                    stride, vertexCount, -1.0f, 1.0f, 0);
  }
  if (pNormalBuffer) {
    for (unsigned i = 0; i < numNormals; ++i)
      pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i]);
  }
  if (pBiNormalBuffer) {
    for (unsigned i = 0; i < numBiNormals; ++i)
      pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i]);
  }
  if (pTangentBuffer) {
    for (unsigned i = 0; i < numTangents; ++i)
      pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i]);
  }
  BSDynamicTriShape_UnlockDynamicData(shape);
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_fillInitialBuffers

// @f4 0x141db3d90  Havok/cloth/cloth/transformset/hclTransformSet.h:55
namespace ns_hclTransformSet_getDebugDisplayTransform {
class hclTransformSet;

extern const __m128 g_vectorfConstants_32_m128_f32_0;  // a constant vector
extern const __m128 g_vectorfConstants_3_m128_f32_0;  // a constant vector

// src: RTTI (slot 6 of hclTransformSet's vtable); the function's name is not known. Writes the identity entry (a zero
// vector, then the constants g_vectorfConstants_32_m128_f32_0 and g_vectorfConstants_3_m128_f32_0) into the output.
void hclTransformSet_getDebugDisplayTransform(const hclTransformSet* object, __m128* transformOut)
{
    transformOut[0] = _mm_setzero_ps();
    transformOut[1] = g_vectorfConstants_32_m128_f32_0;
    transformOut[2] = g_vectorfConstants_3_m128_f32_0;
}
}   // namespace ns_hclTransformSet_getDebugDisplayTransform

// @f4 0x141db3db0  Havok/common/base/math/matrix/hkMatrix4f.inl:376
namespace ns_hkMatrix4f_getIdentity {
extern char g_vectorfConstants_29_m128_f32_0;

class BGSProcedureRangeExecState
{
public:
    const void* hkMatrix4f_getIdentity() const;
};

const void* BGSProcedureRangeExecState::hkMatrix4f_getIdentity() const
{
    return &g_vectorfConstants_29_m128_f32_0;
}
}   // namespace ns_hkMatrix4f_getIdentity

// @f4 0x141db3dc0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclSimClothInstance_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclSimClothInstance_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclSimClothInstance_getSize

// @f4 0x141db3dd0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclClothState_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclClothState_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclClothState_getSize

// @f4 0x141db3de0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclTransformSetDefinition_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclTransformSetDefinition_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclTransformSetDefinition_getSize

// @f4 0x141db3df0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclClothState_TransformSetAccess_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclClothState_TransformSetAccess_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclClothState_TransformSetAccess_getSize

// @f4 0x141db3e00  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hclTransformSetUsage_TransformTracker_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hclTransformSetUsage_TransformTracker_getSize

// @f4 0x141db3e10  Havok/common/base/container/bitfield/hkBitField.inl:142
// Returns a null pointer.
void *hkBitFieldBase_getStartBit()
{
    return 0;
}

// @f4 0x141db3e20  Havok/common/base/math/matrix/hkMatrix4Util.inl:113
void hkMatrix4UtilAlgo_invert(void* apThis);

void* hkMatrix4UtilImpl_float_invert(void* apThis)
{
	hkMatrix4UtilAlgo_invert(apThis);
	return apThis;
}

// @f4 0x141db3e50  Havok/cloth/cloth/buffer/hclBuffer.h:48
namespace ns_hclBuffer_notifyActive {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* hclBuffer_notifyActive(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace ns_hclBuffer_notifyActive

// @f4 0x141db3e60  bshavok/BSClothUtils.cpp:1249
namespace ns_BSClothUtils_BSTriShapeBuffer_notifyBeginAccess {
extern const __m128 g_vectorfConstants_35_m128_f32_0;


struct hclBufferUsage
{
    unsigned char m_perComponentFlags[4];
    bool m_trianglesRead;
};


hkQsTransformf& NI2HKNS(hkQsTransformf& out, const NiTransform& in);
namespace __hkMatrix4UtilAlgo { hkResult invert(hkMatrix4f& m, const hkSimdFloat32& tol); }

namespace BSClothUtils {

class NiTriShapeLike
{
public:
    uint8_t pad[0x70];
    NiTransform world;
};

class hclBuffer
{
public:
    virtual void v0();
    uint8_t pad08[8];
    __m128* ptr10;           // 0x10
    uint8_t pad18[0x20];
    __m128* ptr38;           // 0x38
    uint8_t pad40[0x10];
    __m128* ptr50;           // 0x50
    uint8_t pad58[0x10];
    __m128* ptr68;           // 0x68
    uint8_t pad70[0x10];
    hkMatrix4f m80;          // 0x80
    hkMatrix4f mC0;          // 0xc0
    uint8_t padOO[0x110 - 0x100];
};

class BSTriShapeBuffer : public hclBuffer
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual hkResult notifyBeginAccess(const hclBufferUsage&);

    NiTriShapeLike* spTriShape;   // 0x110
    __m128* pPositionBuffer;      // 0x118
    __m128* pNormalBuffer;        // 0x120
    __m128* pBiNormalBuffer;      // 0x128
    __m128* pTangentBuffer;       // 0x130
};

// src: PC_PDB_2019 0x141db3e60
hkResult BSTriShapeBuffer::notifyBeginAccess(const hclBufferUsage&)
{
    static_assert(offsetof(hclBuffer, ptr10) == 0x10, "positions");
    static_assert(offsetof(hclBuffer, ptr38) == 0x38, "normals");
    static_assert(offsetof(hclBuffer, ptr50) == 0x50, "tangents");
    static_assert(offsetof(hclBuffer, ptr68) == 0x68, "binormals");
    static_assert(offsetof(hclBuffer, m80) == 0x80, "transform");
    static_assert(offsetof(BSTriShapeBuffer, spTriShape) == 0x110, "shape");
    ptr10 = pPositionBuffer;
    ptr38 = pNormalBuffer;
    ptr68 = pBiNormalBuffer;
    ptr50 = pTangentBuffer;
    hkQsTransformf trishapeTransfWS;
    NI2HKNS(trishapeTransfWS, spTriShape->world);
    m80.set(trishapeTransfWS);
    mC0 = m80;
    hkSimdFloat32 tol;
    tol.m_real = g_vectorfConstants_35_m128_f32_0;
    __hkMatrix4UtilAlgo::invert(mC0, tol);
    return HK_SUCCESS;
}

}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_notifyBeginAccess

// @f4 0x141db3f30  bshavok/BSClothUtils.cpp:1264
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTriShapeBuffer_notifyEndAccess {
// src: PC_PDB_2019 0x141db3f30
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN, xmm_3f0000003f0000003f0000003f000000;

class NiBound {
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiBound& operator=(const NiBound& b) {
        m_kCenter = b.m_kCenter;
        m_fRadius = b.m_fRadius;
        return *this;
    }
    void Calculate(unsigned count, const __m128* vertices);
};
class BSGeometry {
public:
    char sceneObject[288];
    NiBound kModelBound;
    char renderState[32];
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    char flags[7];
};
class BSTriShape : public BSGeometry {
public:
    char counts[16];
};
class BSDynamicTriShape : public BSTriShape {
public:
    void UnlockDynamicData();
    char dynamicState[64];
};
const void* BSDynamicTriShape_LockDynamicData(BSDynamicTriShape*);
template<> class NiPointer<BSTriShape> {
public:
    BSTriShape* m_pObject;
    BSTriShape* operator->() const { return m_pObject; }
};
struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    unsigned m_flags;
};
struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
    hkMatrix4f m_worldFromMesh, m_meshFromWorld;
    unsigned m_currentShadowIndex;
};
namespace BSClothUtils {
class BSTriShapeBuffer : public hclBuffer {
public:
    virtual hkResult notifyEndAccess();
    NiPointer<BSTriShape> spTriShape;
    __m128 *pPositionBuffer, *pNormalBuffer, *pBiNormalBuffer, *pTangentBuffer;
};
}
static_assert(sizeof(BSDynamicTriShape)==432 && sizeof(NiBound)==16,"shape");
static_assert(sizeof(BSClothUtils::BSTriShapeBuffer)==320 && sizeof(hclBuffer)==272,"buffers");
namespace BSGraphics { namespace Utility {
    void ConvertFloatToUByteStream(unsigned char*,unsigned,float*,unsigned,unsigned,float,float,unsigned short*);
    void ConvertFloatToHalfStream(unsigned short*,unsigned,float*,unsigned,unsigned,unsigned short*);
} }
namespace DirectX { namespace PackedVector {
    unsigned short* XMConvertFloatToHalfStream(unsigned short*,size_t,const float*,size_t,size_t);
} }
namespace DirectX {
typedef __m128 XMVECTOR;
inline XMVECTOR lengthSquared(const XMVECTOR& V) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

  return vLengthSq;
}
inline XMVECTOR XMVector3Normalize(const XMVECTOR& V, XMVECTOR infinity, XMVECTOR nan) {
  XMVECTOR vLengthSq = _mm_mul_ps(V, V);
  XMVECTOR vTemp =
      _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));
  XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

  XMVECTOR vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vResult);
  vLengthSq = _mm_cmpneq_ps(vLengthSq, infinity);
  vResult = _mm_div_ps(V, vResult);
  vResult = _mm_and_ps(vResult, vZeroMask);

  XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, nan);
  XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
  vResult = _mm_or_ps(vTemp2, vTemp1);
  return vResult;
}

} // namespace DirectX

inline void NiBound::Calculate(unsigned count, const __m128 *vertices) {
    __m128 lo = vertices[0], hi = lo;
    for(unsigned i=1; i<count; ++i) {
        lo = _mm_min_ps(lo,vertices[i]);
        hi = _mm_max_ps(hi,vertices[i]);
    }
    __m128 middle = _mm_mul_ps(_mm_add_ps(lo,hi),xmm_3f0000003f0000003f0000003f000000);
    _mm_store_ss(&m_kCenter.x,middle);
    _mm_store_ss(&m_kCenter.y,_mm_shuffle_ps(middle,middle,0x55));
    _mm_store_ss(&m_kCenter.z,_mm_shuffle_ps(middle,middle,0xaa));
    __m128 largest = _mm_setzero_ps();
    for(unsigned i=0;i<count;++i)
        largest = _mm_max_ps(largest,DirectX::lengthSquared(_mm_sub_ps(vertices[i],middle)));
    _mm_store_ss(&m_fRadius,_mm_sqrt_ps(largest));
}

// src: PC_PDB_2019 0x141db3f30
hkResult BSClothUtils::BSTriShapeBuffer::notifyEndAccess() {
    BSDynamicTriShape *shape = static_cast<BSDynamicTriShape *>(spTriShape.m_pObject);
    if (shape->ucType == 4) {
        unsigned char *data = static_cast<unsigned char *>(const_cast<void*>(BSDynamicTriShape_LockDynamicData(shape)));
        unsigned stride = static_cast<unsigned>((spTriShape->uiVertexDesc >> 2) & 60);
        if (pPositionBuffer) {
            unsigned short *dest = reinterpret_cast<unsigned short *>(data);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 0, stride, &pPositionBuffer->m128_f32[0], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 1, stride, &pPositionBuffer->m128_f32[1], 16, m_positions.m_numElements);
            DirectX::PackedVector::XMConvertFloatToHalfStream(dest + 2, stride, &pPositionBuffer->m128_f32[2], 16, m_positions.m_numElements);
        }
        const __m128& inf=DirectX_g_XMInfinity;
        const __m128& qnan=DirectX_g_XMQNaN;
        if (pNormalBuffer) {
            for(unsigned i=0; i<m_normals.m_numElements; ++i)
                pNormalBuffer[i] = DirectX::XMVector3Normalize(pNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pNormalBuffer->m128_f32[0], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pNormalBuffer->m128_f32[1], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pNormalBuffer->m128_f32[2], 16, m_normals.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pBiNormalBuffer) {
            for(unsigned i=0; i<m_biTangents.m_numElements; ++i)
                pBiNormalBuffer[i] = DirectX::XMVector3Normalize(pBiNormalBuffer[i], inf, qnan);
            unsigned offset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            unsigned char *dest = data + offset;
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 0, stride, &pBiNormalBuffer->m128_f32[0], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 1, stride, &pBiNormalBuffer->m128_f32[1], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(dest + 2, stride, &pBiNormalBuffer->m128_f32[2], 16, m_biTangents.m_numElements, -1.0f, 1.0f, 0);
        }
        if (pTangentBuffer) {
            for(unsigned i=0; i<m_tangents.m_numElements; ++i)
                pTangentBuffer[i] = DirectX::XMVector3Normalize(pTangentBuffer[i], inf, qnan);
            unsigned normalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 14) & 60u;
            unsigned binormalOffset = static_cast<short>(spTriShape->uiVertexDesc >> 18) & 60u;
            BSGraphics::Utility::ConvertFloatToHalfStream(reinterpret_cast<unsigned short *>(data) + 3, stride, &pTangentBuffer->m128_f32[0], 16, m_tangents.m_numElements, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + normalOffset + 3, stride, &pTangentBuffer->m128_f32[1], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
            BSGraphics::Utility::ConvertFloatToUByteStream(data + binormalOffset + 3, stride, &pTangentBuffer->m128_f32[2], 16, m_tangents.m_numElements, -1.0f, 1.0f, 0);
        }
        shape->UnlockDynamicData();
        NiBound bound;
        if (m_positions.m_numElements && pPositionBuffer)
            bound.Calculate(m_positions.m_numElements, pPositionBuffer);
        shape->kModelBound = bound;
    }
    m_positions.m_bufferStart = 0;
    m_normals.m_bufferStart = 0;
    m_tangents.m_bufferStart = 0;
    m_biTangents.m_bufferStart = 0;
    return HK_SUCCESS;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_notifyEndAccess
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141db4500  Havok/cloth/cloth/transformset/hclTransformSet.h:51
namespace ns_hclTransformSet_notifyEndAccess {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* hclTransformSet_notifyEndAccess(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace ns_hclTransformSet_notifyEndAccess

// @f4 0x141db4510  Havok/cloth/cloth/buffer/hclBuffer.h:52
namespace ns_hclBuffer_notifyInactive {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* hclBuffer_notifyInactive(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace ns_hclBuffer_notifyInactive

// @f4 0x141db4520  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.h:68


// src: RTTI (slot 9 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil::postInstantiate()
{
}


// @f4 0x141db4530  Havok/cloth/cloth/utilities/instantiation/hclInstantiationUtil.h:65


// src: RTTI (slot 8 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil::preInstantiate()
{
}


// @f4 0x141db4540  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_pushBack {
extern char hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

static inline void ConstructWithCopy(uint16_t* p, int n, const uint16_t& t) { for (int i = 0; i < n; ++i) p[i] = t; }
struct Array
{
    uint16_t* data;             // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_unsigned_short_hkContainerTempAllocator_pushBack(const uint16_t* value);
};

void Array::hkArray_unsigned_short_hkContainerTempAllocator_pushBack(const uint16_t* e)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, 2);
    ConstructWithCopy(data + size, 1, *e);
    ++size;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_pushBack

// @f4 0x141db45a0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_reserve {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerTempAllocator_s_alloc[];

uint64_t hkArray_unsigned_short_hkContainerTempAllocator_reserve(uint64_t arg1, uint64_t arg2, uint64_t size)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(size)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerTempAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(size)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(size), 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_reserve

// @f4 0x141db4600  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hclTransformSetUsage {
struct hkMemoryAllocator;

// Heap allocator shared by Havok containers.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// hkArrayUtil::_reserve: grows an array's block to the requested capacity.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);


template <class T, class Allocator>
struct hkArray : public hkArrayBase<T>
{
	void setSize(int size);
};

// Bit set stored in an array of 32-bit words.
struct hkBitField
{
	hkBitField() : m_numBits(0) {}

	hkArray<unsigned int, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

struct hclTransformSetUsage
{
	// Which transforms are read, read before being written, and written.
	struct TransformTracker
	{
		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
};

// Default-constructs n trackers in place.
inline void constructTrackers(hclTransformSetUsage::TransformTracker* t, int n)
{
	for (int i = 0; i < n; ++i)
	{
		new (t + i) hclTransformSetUsage::TransformTracker();
	}
}

// hclTransformSetUsage::TransformTracker::~TransformTracker
void hclTransformSetUsage_TransformTracker_dtor(hclTransformSetUsage::TransformTracker* tracker);

// Resizes the array, destroying the trackers past the new size and default-constructing new ones.
// src: PC_PDB_2019 0x141db4600
template <>
void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int size)
{
	const int cap = getCapacity();
	if (cap < size)
	{
		int cap2 = 2 * cap;
		int newCap = (size < cap2) ? cap2 : size;
		hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(hclTransformSetUsage::TransformTracker));
	}

	hclTransformSetUsage::TransformTracker* tail = m_data + size;
	for (int i = m_size - size - 1; i >= 0; --i)
	{
		hclTransformSetUsage_TransformTracker_dtor(tail + i);
	}

	constructTrackers(m_data + m_size, size - m_size);
	m_size = size;
}
}   // namespace ns_hkArray_setSize_hclTransformSetUsage

// @f4 0x141db4710  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_BSClothUtils {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    // src: PC_PDB_2019 0x141db4710
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int n, hkMatrix4f const& fill);
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_BSClothUtils

// @f4 0x141db47c0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_BSClothUtils {


class hkMemoryAllocator;

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size, const T& fill);
};

// src: PC_PDB_2019 0x141db47c0
template <>
void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int size, const hkQsTransformf& fill)
{
    int capacity = m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size)
    {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkQsTransformf));
    }
    int count = size - m_size;
    hkQsTransformf* dst = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_BSClothUtils

// @f4 0x141db4870  bshavok/BSClothUtils.cpp:1377
namespace ns_BSClothUtils_BSTriShapeBuffer_setupTempBuffer {
struct Arg3;
struct Arg1;

struct Arg3
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned int u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(void*, Arg1* arBuffer, unsigned int auiNumElem, Arg3* arpTempBuffer)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate((unsigned __int64)((unsigned int)auiNumElem) << 4, 0x10, true);
	arpTempBuffer->u0 = r1;
	arBuffer->u10 = 1;
	arBuffer->uc = 0x10;
	arBuffer->u8 = (unsigned int)auiNumElem;
	arBuffer->u0 = 0;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_setupTempBuffer

// @f4 0x142af7f70  bshavok/BSClothUtils.cpp:105
namespace ns_init_CachedNameExtraDataNameSC {
class BSFixedString;

extern BSFixedString CachedNameExtraDataNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CachedNameExtraDataNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCachedGeomNameFixedString()
{
    BSFixedString_ctor_char(&CachedNameExtraDataNameSC, "CachedGeomName");
    atexit_atonexit(atexit_CachedNameExtraDataNameSC);
}
}   // namespace ns_init_CachedNameExtraDataNameSC

// @f4 0x142af7fa0  bshavok/BSClothUtils.cpp:1081
namespace ns_init_BSClothUtils_bAnimClothLOD {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bAnimClothLOD;   // INISetting "bAnimClothLOD:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bAnimClothLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimClothLOD:Cloth": registers it with the INISettingCollection.
// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void InitINISetting_bAnimClothLOD_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bAnimClothLOD);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bAnimClothLOD);
}
}   // namespace ns_init_BSClothUtils_bAnimClothLOD

// @f4 0x142af8000  bshavok/BSClothUtils.cpp:1075
namespace ns_init_BSClothUtils_bDrawClothDeformedBones {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bDrawClothDeformedBones;   // INISetting "bDrawClothDeformedBones:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bDrawClothDeformedBones();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawClothDeformedBones:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void InitINISetting_bDrawClothDeformedBones_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bDrawClothDeformedBones);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bDrawClothDeformedBones);
}
}   // namespace ns_init_BSClothUtils_bDrawClothDeformedBones

// @f4 0x142af8060  bshavok/BSClothUtils.cpp:1078
namespace ns_init_BSClothUtils_bDrawParticleStepPositions {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bDrawParticleStepPositions;   // INISetting "bDrawParticleStepPositions:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bDrawParticleStepPositions();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDrawParticleStepPositions:Cloth": registers it with the INISettingCollection.
// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void InitINISetting_bDrawParticleStepPositions_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bDrawParticleStepPositions);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bDrawParticleStepPositions);
}
}   // namespace ns_init_BSClothUtils_bDrawParticleStepPositions

// @f4 0x142af80c0  bshavok/BSClothUtils.cpp:1084


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bEnablePrediction;   // INISetting "bEnablePrediction:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bEnablePrediction();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnablePrediction:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void InitINISetting_bEnablePrediction_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bEnablePrediction);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bEnablePrediction);
}

// @f4 0x142af8120  bshavok/BSClothUtils.cpp:1087
namespace ns_init_BSClothUtils_bEnableScaling {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bEnableScaling;   // INISetting "bEnableScaling:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bEnableScaling();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableScaling:Cloth": registers it with the INISettingCollection.
// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void InitINISetting_bEnableScaling_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bEnableScaling);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bEnableScaling);
}
}   // namespace ns_init_BSClothUtils_bEnableScaling

// @f4 0x142af8180  bshavok/BSClothUtils.cpp:1072
namespace ns_init_BSClothUtils_bLoadLocalSetupData {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSClothUtils_bLoadLocalSetupData;   // INISetting "bLoadLocalSetupData:Cloth"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSClothUtils_bLoadLocalSetupData();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadLocalSetupData:Cloth": registers it with the INISettingCollection.
// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void InitINISetting_bLoadLocalSetupData_Cloth()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSClothUtils_bLoadLocalSetupData);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSClothUtils_bLoadLocalSetupData);
}
}   // namespace ns_init_BSClothUtils_bLoadLocalSetupData

// @f4 0x142af81e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothUtils {
extern float fHk2BSScaleSC_BSClothUtils;
extern float fBS2HkScaleSC_BSClothUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSClothUtils()
{
    fBS2HkScaleSC_BSClothUtils = 1.0f / fHk2BSScaleSC_BSClothUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSClothUtils

// @f4 0x142af8350  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothUtils {
extern float fBS2HkScaleSC_BSClothUtils;
extern float vBS2HkScaleSC_BSClothUtils;
extern float vBS2HkScaleSC_m128_f32_1_BSClothUtils;
extern float vBS2HkScaleSC_m128_f32_2_BSClothUtils;

void init_bhkConvert_vBS2HkScaleSC_BSClothUtils()
{
	vBS2HkScaleSC_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
	vBS2HkScaleSC_m128_f32_1_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
	vBS2HkScaleSC_m128_f32_2_BSClothUtils = fBS2HkScaleSC_BSClothUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSClothUtils

// @f4 0x142c00120
namespace ns_atexit_CachedNameExtraDataNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CachedNameExtraDataNameSC;
void BSFixedString_dtor(void *object);

void atexit_CachedNameExtraDataNameSC() { BSFixedString_dtor(&CachedNameExtraDataNameSC); }
}   // namespace ns_atexit_CachedNameExtraDataNameSC

// @f4 0x142c00130
namespace ns_atexit_BSClothUtils_bAnimClothLOD {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bAnimClothLOD;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at BSClothUtils_bAnimClothLOD)
void DestroyINISetting_bAnimClothLOD_Cloth()
{
	BSClothUtils_bAnimClothLOD = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bAnimClothLOD));
	Setting_dtor(&BSClothUtils_bAnimClothLOD);
}
}   // namespace ns_atexit_BSClothUtils_bAnimClothLOD

// @f4 0x142c00170
namespace ns_atexit_BSClothUtils_bDrawClothDeformedBones {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bDrawClothDeformedBones;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawClothDeformedBones:Cloth" (the key of the setting at BSClothUtils_bDrawClothDeformedBones)
void DestroyINISetting_bDrawClothDeformedBones_Cloth()
{
	BSClothUtils_bDrawClothDeformedBones = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawClothDeformedBones));
	Setting_dtor(&BSClothUtils_bDrawClothDeformedBones);
}
}   // namespace ns_atexit_BSClothUtils_bDrawClothDeformedBones

// @f4 0x142c001b0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bDrawParticleStepPositions;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawParticleStepPositions:Cloth" (the key of the setting at BSClothUtils_bDrawParticleStepPositions)
void DestroyINISetting_bDrawParticleStepPositions_Cloth()
{
	BSClothUtils_bDrawParticleStepPositions = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bDrawParticleStepPositions));
	Setting_dtor(&BSClothUtils_bDrawParticleStepPositions);
}

// @f4 0x142c001f0
namespace ns_atexit_BSClothUtils_bEnablePrediction {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bEnablePrediction;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnablePrediction:Cloth" (the key of the setting at BSClothUtils_bEnablePrediction)
void DestroyINISetting_bEnablePrediction_Cloth()
{
	BSClothUtils_bEnablePrediction = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnablePrediction));
	Setting_dtor(&BSClothUtils_bEnablePrediction);
}
}   // namespace ns_atexit_BSClothUtils_bEnablePrediction

// @f4 0x142c00230
namespace ns_atexit_BSClothUtils_bEnableScaling {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bEnableScaling;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bEnableScaling:Cloth" (the key of the setting at BSClothUtils_bEnableScaling)
void DestroyINISetting_bEnableScaling_Cloth()
{
	BSClothUtils_bEnableScaling = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bEnableScaling));
	Setting_dtor(&BSClothUtils_bEnableScaling);
}
}   // namespace ns_atexit_BSClothUtils_bEnableScaling

// @f4 0x142c00270
namespace ns_atexit_BSClothUtils_bLoadLocalSetupData {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_bLoadLocalSetupData;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLoadLocalSetupData:Cloth" (the key of the setting at BSClothUtils_bLoadLocalSetupData)
void DestroyINISetting_bLoadLocalSetupData_Cloth()
{
	BSClothUtils_bLoadLocalSetupData = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_bLoadLocalSetupData));
	Setting_dtor(&BSClothUtils_bLoadLocalSetupData);
}
}   // namespace ns_atexit_BSClothUtils_bLoadLocalSetupData

// @f4 0x142c002b0
namespace ns_atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxBoneSpeedBeforeDefaultStiffness" (the key of the setting at BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness)
void DestroyINISetting_fMaxBoneSpeedBeforeDefaultStiffness()
{
	BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness));
	Setting_dtor(&BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
}
}   // namespace ns_atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness

// @f4 0x142c002f0
namespace ns_atexit_BSClothUtils_fMaxRootAngleBeforeTeleport {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxRootAngleBeforeTeleport;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootAngleBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootAngleBeforeTeleport)
void DestroyINISetting_fMaxRootAngleBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootAngleBeforeTeleport = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootAngleBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootAngleBeforeTeleport);
}
}   // namespace ns_atexit_BSClothUtils_fMaxRootAngleBeforeTeleport

// @f4 0x142c00330
namespace ns_atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSClothUtils_fMaxRootDistanceBeforeTeleport;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxRootDistanceBeforeTeleport:Cloth" (the key of the setting at BSClothUtils_fMaxRootDistanceBeforeTeleport)
void DestroyINISetting_fMaxRootDistanceBeforeTeleport_Cloth()
{
	BSClothUtils_fMaxRootDistanceBeforeTeleport = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSClothUtils_fMaxRootDistanceBeforeTeleport));
	Setting_dtor(&BSClothUtils_fMaxRootDistanceBeforeTeleport);
}
}   // namespace ns_atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport
