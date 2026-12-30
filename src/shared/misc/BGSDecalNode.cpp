// Functions of shared/misc/BGSDecalNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <immintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "NiPointer.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "fields/BGSDecalNode.h"
#include "fields/BSTempEffectGeometryDecal.h"
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "NiObject.h"
#include "types/BSTempEffect.h"
#include "types/TESObjectCELL.h"
#include "types/BSTriShape.h"
#include "types/SkinnedDecalCSData.h"
#include "enums/BSContainer.h"

// @f4 0x14018a5d0  shared/misc/BGSDecalNode.cpp:239
namespace ns_BGSDecalNode_CreateClone {
extern void* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
void BGSDecalManager_CreateDecalNode(void*, int, int);

void BGSDecalNode_CreateClone()
{
    BGSDecalManager_CreateDecalNode(BSTSingletonSDMBase_pinstanceS_BGSDecalManager, 0, 0);
}
}   // namespace ns_BGSDecalNode_CreateClone

// @f4 0x14018a5f0  shared/misc/BGSDecalNode.cpp:255
// Does nothing (an empty override or callback).
void BGSDecalNode_CopyMembers()
{
}

// @f4 0x14018a8e0  shared/misc/BGSDecalNode.cpp:82
struct Obj
{
    void** m_pVt;
};

typedef void* (*VFunc)(Obj* self);

extern "C" void NiNode_AttachChild(void* a1, void* a2, bool a3);

void BGSDecalNode_AttachChildEffect(void* self, Obj* apDecal, bool bFirstAvail)
{
    NiNode_AttachChild(self, ((VFunc)apDecal->m_pVt[0x2c])(apDecal), bFirstAvail);
}

// @f4 0x14018a920  shared/misc/BGSDecalNode.cpp:189
namespace ns_BGSDecalNode_RemoveTempDecals {
void RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct BGSDecalNode
{
    uint8_t unknown000[0x140];
    uint64_t DecalA_pBuffer;
    uint8_t unknown148[0x10];
    uint64_t DecalCreationFrameA_pBuffer;
    uint8_t unknown160[0x10];
    uint8_t bSkinnedNode;
    void RemoveTempDecals(uint64_t value);
};

void BGSDecalNode::RemoveTempDecals(uint64_t apAVObj)
{
    uint64_t output = apAVObj;
    RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor(&DecalA_pBuffer, &DecalCreationFrameA_pBuffer, &output, bSkinnedNode);
}
}   // namespace ns_BGSDecalNode_RemoveTempDecals

// @f4 0x14018a960  shared/misc/BGSDecalNode.cpp:182
namespace ns_BGSDecalNode_RemoveFromDecalList {
void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(uint64_t* object, uint64_t* source, uint64_t* output, uint8_t flag);

struct BGSDecalNode
{
    uint8_t unknown000[0x140];
    uint64_t DecalA_pBuffer;
    uint8_t unknown148[0x10];
    uint64_t DecalCreationFrameA_pBuffer;
    uint8_t unknown160[0x10];
    uint8_t bSkinnedNode;
    void RemoveFromDecalList(uint64_t value);
};

void BGSDecalNode::RemoveFromDecalList(uint64_t apDecal)
{
    uint64_t output = apDecal;
    RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&DecalA_pBuffer, &DecalCreationFrameA_pBuffer, &output, bSkinnedNode);
}
}   // namespace ns_BGSDecalNode_RemoveFromDecalList

// @f4 0x14018a9a0  shared/misc/BGSDecalNode.cpp:195
namespace ns_BGSDecalNode_DetachChildEffect {
struct Object;
struct BGSDecalNode;
struct BSTempEffect;
struct NiRefObject;

struct Object
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
    uint8_t padc[0xfc];
    __int64 m108;
};

struct BGSDecalNode
{
    uint8_t pad0[0x140];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
    uint8_t pad159[0x17];
    unsigned char bSkinnedNode;
    void DetachChildEffect(BSTempEffect* apDecal);
};

struct BSTempEffect
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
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
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual void* Get3D();
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(void*, void*, void*, int);
void NiNode_DetachChild_NiPointer(void*, void*, void*);
Object* BSFadeNode_FindParentFadeNode(void*, void*);

void BGSDecalNode::DetachChildEffect(BSTempEffect* apDecal)
{
    NiRefObject* spobject;
    void* tmp2;
    spobject = 0;
    Object* result = BSFadeNode_FindParentFadeNode(this, apDecal);
    if (result != 0)
    {
        _InterlockedIncrement((long*)&result->m_uiRefCount);
        result->m108 &= -0x40000001;
    }
    int value2 = bSkinnedNode;
    tmp2 = apDecal;
    RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&m140, &m158, &tmp2, value2);
    void* result3 = apDecal->Get3D();
    NiNode_DetachChild_NiPointer(this, result3, &spobject);
    if (result != 0)
    {
        long count0 = _InterlockedDecrement((long*)&result->m_uiRefCount);
        if (count0 == 0)
        {
            result->DeleteThis();
        }
    }
    NiRefObject* value5 = spobject;
    if (value5 != 0)
    {
        if (_InterlockedDecrement((long*)&value5->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
}
}   // namespace ns_BGSDecalNode_DetachChildEffect

// @f4 0x14018aa50  shared/misc/BGSDecalNode.cpp:201
namespace ns_BGSDecalNode_DetachChildEffect_NiPointer {
class BSTempEffect;
struct BGSDecalNode;
class Result0;
struct Local8;

class BSTempEffect
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void Initialize();
	virtual void Attach();
	virtual void Detach();
	virtual void Update();
	virtual unsigned __int64 Get3D();
};

struct Member140_Object
{
	char data[0x18];
};

struct Member158_Object
{
	char data[0x18];
};

struct BGSDecalNode
{
	char pad00[0x140];
	Member140_Object DecalA;
	Member158_Object DecalCreationFrameA;
	unsigned char bSkinnedNode;
    void DetachChildEffect(BSTempEffect* apArg1, unsigned __int64 auiArg2);
};

class Result0
{

public:
	virtual void V0();
	virtual unsigned __int64 DeleteThis();
	volatile long u8;
	char pad0c[0xfc];
	unsigned __int64 u108;
};

struct Local8
{
	BSTempEffect* p0;
};

Result0* BSFadeNode_FindParentFadeNode();
void RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(void*, void*, void*, unsigned int);
unsigned __int64 NiNode_DetachChild_NiPointer(BGSDecalNode*, unsigned __int64, unsigned __int64);

void BGSDecalNode::DetachChildEffect(BSTempEffect* apDecal, unsigned __int64 aspAVObject)
{
	Local8 kLocal8;
	Result0* parentFadeNode = BSFadeNode_FindParentFadeNode();
	if (parentFadeNode)
	{
	_InterlockedIncrement(&parentFadeNode->u8);
	parentFadeNode->u108 = parentFadeNode->u108 & 0xffffffffbfffffff;
	}
	unsigned char u1702 = bSkinnedNode;
	kLocal8.p0 = apDecal;
	RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor(&DecalA, &DecalCreationFrameA, &kLocal8, u1702);
	unsigned __int64 r2 = apDecal->Get3D();
	unsigned __int64 niPointer = NiNode_DetachChild_NiPointer(this, r2, aspAVObject);
	unsigned __int64 v2;
	v2 = niPointer;
	if (parentFadeNode)
	{
	unsigned __int64 v1;
	v1 = niPointer;
	if (!_InterlockedDecrement(&parentFadeNode->u8))
	{
	unsigned __int64 r4 = parentFadeNode->DeleteThis();
	v1 = r4;
	}
	v2 = v1;
	}
}
}   // namespace ns_BGSDecalNode_DetachChildEffect_NiPointer

// @f4 0x14018ab00  shared/misc/BGSDecalNode.cpp:213
// rewrite: select (insights buffy-p48)

// src: PC_PDB_2019 0x14018ab00 (declaration types; members are read and written at byte offsets)

void NiAVObject_Cull(uint8_t*, uint8_t*);

void BGSDecalNode_OnVisible(uint8_t* self, uint8_t* arCuller)
{
    uint64_t v0;
    uint32_t decalA_iSize;
    uint32_t v2;
    uint64_t v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t v6;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    if ((*(uint32_t *)&((fields::BGSDecalNode *)self)->m_kWorldBound_m_iRadiusAsInt != 0)) {
        v0 = (((((fields::BGSDecalNode *)self)->DecalA_iSize == 0)) ? (0) : ((*(uint64_t *)&((fields::BGSDecalNode *)self)->DecalA_pBuffer + ((uint64_t)(((fields::BGSDecalNode *)self)->DecalA_iSize + 0xffffffffu) * (uint64_t)8))));
        decalA_iSize = (((((fields::BGSDecalNode *)self)->DecalA_iSize == 0)) ? (0) : (((fields::BGSDecalNode *)self)->DecalA_iSize));
        if ((decalA_iSize != 0)) {
            v2 = decalA_iSize;
            v3 = (*(uint64_t *)&((fields::BGSDecalNode *)self)->DecalA_pBuffer - (uint64_t)8);
        } else {
            v2 = 0;
            v3 = 0;
        }
        if ((v0 != v3)) {
            v4 = v0;
            v5 = arCuller;
            do {
                t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v4);
                t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
                r2 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x160))(t0);
                if ((r2 != (uint64_t)0)) {
                    NiAVObject_Cull((uint8_t*)r2, arCuller);
                }
                v4 = (v4 - (uint64_t)8);
            } while ((v4 != v3));
            v6 = v4;
        } else {
            v6 = v0;
        }
    }
}

// @f4 0x14018aba0  shared/misc/BGSDecalNode.cpp:247
// Does nothing (an empty override or callback).
void BGSDecalNode_ProcessClone()
{
}

// @f4 0x14018abb0  shared/misc/BGSDecalNode.cpp:68
namespace ns_BGSDecalNode_AddDecal {
// A reference-counted engine object (refCount at +8); the third virtual returns its type descriptor.
class BSTempEffect {
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual void* GetRTTI();

    long m_uiRefCount;
};

// A heap array of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// A heap array of 32-bit values.
struct ValueArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct CounterBlock {
    char pad0[0x10];
    uint32_t count;
};

// The owner of the two parallel arrays.
struct BGSDecalNode {
    char pad0[0x140];
    PointerArray DecalA;
    ValueArray DecalCreationFrameA;
    bool bSkinnedNode;
    void AddDecal(BSTempEffect* object);
};

extern char BSTempEffectGeometryDecal_ms_RTTI;
extern CounterBlock* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern uint32_t BGSDecalManager_iMaxSkinDecals_uValue_str;
extern uint32_t BSShaderManager_St_uiFrameCount;
void BGSDecalManager_FadeOldestSkinnedDecal();

void BGSDecalNode::AddDecal(BSTempEffect* apDecal)
{
    if (bSkinnedNode && apDecal && apDecal->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI) {
        if (BSTSingletonSDMBase_pinstanceS_BGSDecalManager->count >= BGSDecalManager_iMaxSkinDecals_uValue_str) {
            BGSDecalManager_FadeOldestSkinnedDecal();
        }
        ++BSTSingletonSDMBase_pinstanceS_BGSDecalManager->count;
    }

    PointerArray* objects = &DecalA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> objectFunctor(objects);
    uint32_t index = objects->AddUninitialized(objectFunctor, objects->capacity, 8);
    if (index != (uint32_t)-1) {
        BSTempEffect** slot = (BSTempEffect**)objects->data + index;
        if (slot) {
            *slot = apDecal;
            if (apDecal) {
                _InterlockedIncrement(&apDecal->m_uiRefCount);
            }
        }
    }

    uint32_t stamp = BSShaderManager_St_uiFrameCount;
    ValueArray* stamps = &DecalCreationFrameA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> stampFunctor(stamps);
    uint32_t stampIndex = stamps->AddUninitialized(stampFunctor, stamps->capacity, 4);
    uint32_t* stampSlot = (uint32_t*)stamps->data + stampIndex;
    if (stampSlot) {
        *stampSlot = stamp;
    }
}
}   // namespace ns_BGSDecalNode_AddDecal

// @f4 0x14018acc0  shared/misc/BGSDecalNode.cpp:265
namespace ns_BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex {

extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t padding08[0xCA - 0x08];
    bool bInterfaceEffect;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};


class BGSDecalNode : public NiNode
{
public:
    // src: PC_PDB_2019 0x14018acc0
    unsigned int GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame);

    BSTArray<BSTempEffect*, BSTArrayHeapAllocator> DecalA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> DecalCreationFrameA;
    bool bSkinnedNode;
};

unsigned int BGSDecalNode::GetOldestSkinnedDecalCreationFrameIndex(unsigned int& arCreationFrame)
{
    unsigned int uiOldestIndex = 0;
    arCreationFrame = 0xFFFFFFFF;
    if (bSkinnedNode)
    {
        for (unsigned int i = 0; i < DecalA.size; ++i)
        {
            BSTempEffect* pDecal = DecalA[i];
            if (pDecal && pDecal->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI && !pDecal->bInterfaceEffect)
            {
                if (DecalCreationFrameA[i] < arCreationFrame)
                {
                    arCreationFrame = DecalCreationFrameA[i];
                    uiOldestIndex = i;
                }
            }
        }
    }
    return uiOldestIndex;
}
}   // namespace ns_BGSDecalNode_GetOldestSkinnedDecalCreationFrameIndex

// @f4 0x14018ada0  shared/misc/BGSDecalNode.cpp:168
namespace ns_BGSDecalNode_FadeSkinnedDecalAtIndex {
extern "C" void* BSTempEffectGeometryDecal_ms_RTTI;
extern "C" void BSTempEffectGeometryDecal_StartFading(void* self);

struct BGSDecalNode {
    uint8_t unk00[0x140];
    void** DecalA_pBuffer;
    uint8_t unk148[8];
    uint32_t DecalA_iSize;
    uint8_t unk154[0x1c];
    uint8_t bSkinnedNode;
};

extern "C" void BGSDecalNode_FadeSkinnedDecalAtIndex(BGSDecalNode* self, uint32_t aIndex)
{
    if (self->bSkinnedNode == 0) {
        return;
    }
    if (self->DecalA_iSize <= aIndex) {
        return;
    }
    void** slot = &self->DecalA_pBuffer[aIndex];
    void* obj = *slot;
    if (obj == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtable[2])(obj);
    if (result != &BSTempEffectGeometryDecal_ms_RTTI) {
        return;
    }
    BSTempEffectGeometryDecal_StartFading(*slot);
}
}   // namespace ns_BGSDecalNode_FadeSkinnedDecalAtIndex

// @f4 0x14018ae10  shared/misc/BGSDecalNode.cpp:145
namespace ns_RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor {





extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;   // BSTempEffectGeometryDecal::ms_RTTI

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    uint32_t uiDecalsThisFrame;
    uint32_t uiSkinnedDecalsThisFrame;
    uint32_t uiDecalCount;
    uint32_t uiSkinnedDecalCount;
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = GetData() + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            pEntry->~T();
            ++pEntry;
        }
    }
public:
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI;
}

namespace BSContainer
{
    enum ForEachResult { Stop, Continue };
}

namespace
{
    struct RemoveDecalFunctor
    {
        BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
        {
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            if (arEffect == pDecal)
            {
                eResult = BSContainer::Stop;
                abRemove = true;
            }
            else
                abRemove = false;
            return eResult;
        }

        BSTempEffect* pDecal;
    };
}

// src: PC_PDB_2019 0x14018ae10
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0 && eResult == BSContainer::Continue; --i)
    {
        bool bRemove = false;
        eResult = arFunctor(arDecalList[i], bRemove);
        if (bRemove)
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --BSTSingletonSDMBase_pinstanceS_BGSDecalManager->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i, 1);
            arDecalCreationFrameList.RemoveFast(i, 1);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace ns_RemoveFromDecalsListsWithFunctor_RemoveDecalFunctor

// @f4 0x14018af70  shared/misc/BGSDecalNode.cpp:145
namespace ns_RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor {
// The class names and the RTTI test are from the symbols; the field at +0x48 and the manager's counter at +0x10
// are reasoned names (guesses).







class BSTempEffectGeometryDecal : public BSTempEffect
{
public:
    void DetachFromWorld();

    SkinnedDecalCSData* pCSData;                // +0x30 unused placeholder
    void* hBaseTexture_pEntry;                // +0x38 unused placeholder
    NiAVObject* pGeometry;      // +0x40 (guess: detached from pNode by DetachFromWorld)
    BSTriShape* pTarget;              // +0x48 (guess: the object the decal was made for)
    void* pOldIndex;                // +0x50 unused placeholder
    NiNode* spParent_m_pObject;                // +0x58 unused placeholder
    NiNode* pNode;              // +0x60 (guess)
};

extern const NiRTTI BSTempEffectGeometryDecal_ms_RTTI;   // BSTempEffectGeometryDecal::ms_RTTI

// Only the count of skinned decals (+0x10) is changed here.
class BGSDecalManager
{
public:
    void* unk00;   // unused placeholder
    void* unk08;   // unused placeholder
    uint32_t uiSkinnedDecalCount;   // +0x10 (guess)
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;   // BGSDecalManager::pinstanceS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) const { return GetData()[auiIndex]; }

    // Destroys the entries and fills their place with the ones from the end.
    void RemoveFast(uint32_t auiIndex, uint32_t auiNum = 1)
    {
        uint32_t uiCount = auiNum;
        uint32_t uiAfter = size - auiIndex - auiNum;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        for (uint32_t uiEntry = 0; uiEntry < auiNum; ++uiEntry)
            GetData()[auiIndex + uiEntry].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        size -= auiNum;
    }
};

// Gamebryo's NiIsExactKindOf(BSTempEffectGeometryDecal, apObject) test.
inline bool IsExactGeometryDecal(const BSTempEffect* apObject)
{
    return apObject && apObject->GetRTTI() == &BSTempEffectGeometryDecal_ms_RTTI;
}

namespace
{
    // Detaches every geometry decal, or only the ones made for the given target, and asks for its removal.
    struct RemoveTempDecalFunctor
    {
        bool operator()(NiPointer<BSTempEffect>& arspEffect) const
        {
            if (IsExactGeometryDecal(arspEffect))
            {
                BSTempEffectGeometryDecal* pDecal = static_cast<BSTempEffectGeometryDecal*>(static_cast<BSTempEffect*>(arspEffect));
                if (!pTarget || pTarget == pDecal->pTarget)
                {
                    pDecal->DetachFromWorld();
                    return true;
                }
            }
            return false;
        }

        void* pTarget;
    };
}

// src: PC_PDB_2019 0x14018af70
template <class Functor>
void RemoveFromDecalsListsWithFunctor(BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
                                      BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
                                      Functor& arFunctor, bool bSkinnedNode)
{
    for (int i = static_cast<int>(arDecalList.size) - 1; i >= 0; --i)
    {
        if (arFunctor(arDecalList[i]))
        {
            if (bSkinnedNode && IsExactGeometryDecal(arDecalList[i]))
                --BSTSingletonSDMBase_pinstanceS_BGSDecalManager->uiSkinnedDecalCount;
            arDecalList.RemoveFast(i);
            arDecalCreationFrameList.RemoveFast(i);
        }
    }
}

template void RemoveFromDecalsListsWithFunctor<const RemoveTempDecalFunctor>(
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>& arDecalList,
    BSTArray<uint32_t, BSTArrayHeapAllocator>& arDecalCreationFrameList,
    const RemoveTempDecalFunctor& arFunctor, bool bSkinnedNode);
}   // namespace ns_RemoveFromDecalsListsWithFunctor_RemoveTempDecalFunctor

// @f4 0x14018b0d0  bscore/BSTArray.inl:629
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator_Add_BSTempEffect(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}

// @f4 0x14018b190  gamebryo/corelibs/nimain/NiAVObject.h:63
namespace ns_NiAVObject_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void NiAVObject_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_NiAVObject_operator_delete

// @f4 0x14018b230  shared/misc/BGSDecalNode.cpp:116
namespace ns_RemoveTempDecalFunctor_operator_call {
struct BSTempEffect {
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual __int64 GetRTTI();
};

extern unsigned char BSTempEffectGeometryDecal_ms_RTTI[];
void BSTempEffectGeometryDecal_DetachFromWorld(__int64);

int RemoveTempDecalFunctor_operator_call(__int64 obj, __int64 arEffectPtr, __int64 arbShouldDelete)
{
    __int64 ptr;
    __int64 value;
    __int64 ptr2;
    unsigned int value2;
    ptr = *(__int64*)arEffectPtr;
    if (ptr != 0) {
        if (((BSTempEffect*)ptr)->GetRTTI() == (__int64)BSTempEffectGeometryDecal_ms_RTTI) {
            value = *(__int64*)obj;
            ptr2 = *(__int64*)arEffectPtr;
            if (value != 0) {
                if (value != *(__int64*)(ptr2 + 0x48)) {
                    value2 = 0;
                    goto done;
                }
            }
            value2 = 1;
            done:
            *(unsigned char*)arbShouldDelete = (unsigned char)value2;
            if ((unsigned char)value2 != 0) {
                BSTempEffectGeometryDecal_DetachFromWorld(ptr2);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RemoveTempDecalFunctor_operator_call

// @f4 0x14018b2a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSDecalNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDecalNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSDecalNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x14018b300  bscore/BSTArray.inl:602
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArray::Add(uint32_t&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(amValue);
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Add_BGSDecalNode

// @f4 0x14018b370  shared/misc/BGSDecalNode.h:47
namespace ns_BGSDecalNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI BGSDecalNode_ms_RTTI;

class BGSDecalNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSDecalNode::GetRTTI() const
{
    return &BGSDecalNode_ms_RTTI;
}
}   // namespace ns_BGSDecalNode_GetRTTI

// @f4 0x14018b380  shared/tempeffects/BSTempEffectGeometryDecal.h:148
// movzx eax, byte ptr [rcx + 0xca]. // src: reasoned name

unsigned char BSTempEffectGeometryDecal_IsFading(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BSTempEffectGeometryDecal *)self)->bFading;
}

// @f4 0x14018b390  gamebryo/corelibs/nimain/NiNode.h:122
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode(BGSDecalNode* self)
{
    return self;
}

// @f4 0x14018b3a0  gamebryo/corelibs/nimain/NiNode.h:123
namespace ns_NiNode_IsNode_BGSDecalNode_2 {
class BGSDecalNode;

BGSDecalNode* NiNode_IsNode_BGSDecalNode_2(BGSDecalNode* self)
{
    return self;
}
}   // namespace ns_NiNode_IsNode_BGSDecalNode_2

// @f4 0x14018b3b0  gamebryo/corelibs/nimain/NiAVObject.inl:392
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    unsigned char padb8;
    unsigned char padb9;
    unsigned char padba;
    unsigned char padbb;
    unsigned int unkbc;
};

unsigned int NiAVObject_IsVisualObjectI(C* self)
{
    return self->unkbc;
}

// @f4 0x14018b3c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UintArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 4  /* sizeof(uint) */);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_MoveItems

// @f4 0x14018b460  bscore/BSTArray.inl:1146
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_BGSDecalNode {
// BSTArray<uint, BSTArrayHeapAllocator>
struct UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void UintArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 4  /* sizeof(uint) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_RemoveFast_BGSDecalNode

// @f4 0x1429ae0c0  shared/misc/BGSDecalNode.cpp:31
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BGSDecalNode_ms_RTTI;
extern uint8_t NiNode_ms_RTTI;
}

// src: string BGSDecalNode; registers this Gamebryo type.
void RegisterType_BGSDecalNode()
{
    NiRTTI_ctor(&BGSDecalNode_ms_RTTI, "BGSDecalNode", &NiNode_ms_RTTI);
}
