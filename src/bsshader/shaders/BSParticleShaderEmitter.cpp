// Functions of bsshader/shaders/BSParticleShaderEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include "NiTransform.h"
#include <new>
#include <stdint.h>
#include "shared/NiTObjectArray.h"
#include "NiExtraData.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiTNewInterface.h"
#include "fields/BSFlattenedBoneRef.h"
#include "types/NiTimeController.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiProperty.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"

// @f4 0x14284a840  bsshader/shaders/BSParticleShaderEmitter.cpp:180
namespace ns_BSParticleShaderEmitter_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSParticleShaderEmitter_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" volatile long NiRefObject_ms_uiObjects;

struct BSParticleShaderEmitter {
    void* vtable;
    uint8_t unk08[0x20];
    void* pTextureAnims;
};

extern "C" void BSParticleShaderEmitter_dtor(BSParticleShaderEmitter* self)
{
    void* rdi = self->pTextureAnims;
    self->vtable = &BSParticleShaderEmitter_vftable;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSParticleShaderEmitter_dtor

// @f4 0x14284a8b0  bsshader/shaders/BSParticleShaderEmitter.cpp:188
namespace ns_BSParticleShaderEmitter_GetBoundsObject {
class BSParticleShaderEmitter;

int BSParticleShaderEmitter_GetBoundsObject(const BSParticleShaderEmitter*)
{
    return 0;
}
}   // namespace ns_BSParticleShaderEmitter_GetBoundsObject

// @f4 0x14284a8c0  bsshader/shaders/BSParticleShaderEmitter.cpp:196
namespace ns_BSParticleShaderObjectEmitter_GetBoundsObject {
class NiAVObject;
struct BSParticleShaderObjectEmitter {
    char m_pad_0x0[0xed0];
    NiAVObject* spBoundsObject;
};

NiAVObject* BSParticleShaderObjectEmitter_GetBoundsObject(const BSParticleShaderObjectEmitter* self) { return self->spBoundsObject; }
}   // namespace ns_BSParticleShaderObjectEmitter_GetBoundsObject

// @f4 0x14284a8d0  bsshader/shaders/BSParticleShaderEmitter.cpp:210
namespace ns_BSParticleShaderGeometryEmitter_CollectObjects {
class BSGeometry;
class NiAVObject;
class NiNode;

// src: modding community
template <class T>
class NiPointer
{
public:
    NiPointer() : object(nullptr) {}
    NiPointer(const NiPointer& other)
    {
        T* retained = other.object;
        if (retained)
            retained->IncRefCount();
        object = retained;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(T* replacement)
    {
        T* previous = object;
        if (previous != replacement)
        {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* get() const { return object; }
    void ReplaceRetained(T* retained) { object = retained; }

private:
    T* object;
};

// src: PC_PDB_2019, array allocator and member names
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    unsigned int GetSize() const { return this->size; }

    unsigned int Add();
    template <class First, class Second>
    unsigned int Add(First first, Second second) throw(); // Q14: No unwind state for the argument copies.
    bool SetAllocSize(unsigned int count);
};


class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiAVObject* IsAVObject();
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtraData;
};

// src: PC_PDB_2019, NiAVObject layout
class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
    unsigned int uiDirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019, flattened bone tree and reference class names
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform local;
        NiTransform world;
        short parentIndex;
        short childIndex;
        unsigned int flags;
        NiPointer<NiNode> node;
        BSFixedString name;
        NiTransform* skinTransform;
    };

    unsigned int boneCount;
    unsigned int expandedBoneCount;
    FlattenedBone* bones;
};

class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() {}
    explicit BSFlattenedBoneRef(int boneIndex) : index(boneIndex) {}

    NiPointer<NiAVObject> object;
    int index;
};

// src: PC_PDB_2019, BSSkin member signature and BoundTransform type
namespace BSSkin
{
    struct BoundTransform;
    class BoneData;
    class Instance : public NiRefObject
    {
    public:
        bool GetFlattenedBoneReference(unsigned int index, BSFlattenedBoneRef& bone) const throw(); // Q14: No unwind state for the output reference.

        BSTArray<NiAVObject*, BSTArrayHeapAllocator> bones;
        BSTArray<BoundTransform, BSTArrayHeapAllocator> transforms;
    };
}

class BSShaderProperty : public NiProperty
{
public:
    float fAlpha;
    int iLastRenderPassState;
    uint64_t shaderFlags;
};
class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiPointer<NiProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
    NiPointer<BSSkin::Instance> skinInstance;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
extern const NiRTTI BSEffectShaderProperty_ms_RTTI;
extern const char str_Bip[];
const char* BSFixedString_QString(const BSFixedString* name);

// src: PC_PDB_2019, emitter classes and geometry source array
class BSParticleShaderObjectEmitter
{
public:
    virtual ~BSParticleShaderObjectEmitter();
    virtual void UpdateParticles(float elapsed);
    virtual NiAVObject* GetBoundsObject();
    virtual bool Generate(bool worldSpace, NiPoint3& position, NiPoint3& velocity);
    virtual void CollectObjects(NiAVObject*, unsigned short, unsigned short,
                                bool (*)(const BSFixedString&));

private:
    std::aligned_storage<0xed8, 8>::type particleState;
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter
{
public:
    struct BonePair
    {
        BSFlattenedBoneRef parent;
        BSFlattenedBoneRef bone;
    };
    struct EmissionSource
    {
        NiPointer<BSGeometry> geometry;
        BSTArray<BonePair, BSTArrayHeapAllocator> bones;
    };

    virtual void CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                unsigned short ausCurrentDepth, bool (*apFilterFn)(const BSFixedString&));

    BSTArray<EmissionSource, BSTArrayHeapAllocator> Objects;
};

// src: PC_PDB_2019 0x14284a8d0
void BSParticleShaderGeometryEmitter::CollectObjects(NiAVObject* apObject, unsigned short ausDepthLimit,
                                                     unsigned short ausCurrentDepth,
                                                     bool (*apFilterFn)(const BSFixedString&))
{
    if (!apObject)
        return;
    if (ausDepthLimit && ausCurrentDepth >= ausDepthLimit)
        return;

    BSGeometry* geometry = apObject->IsGeometry();
    if (geometry)
    {
        BSShaderProperty* shader = geometry->shaderProperty.get();
        if (!shader || (shader->GetRTTI() != &BSLightingShaderProperty_ms_RTTI &&
                        (shader->GetRTTI() != &BSEffectShaderProperty_ms_RTTI ||
                         (shader->shaderFlags & 0x4000000ull) <= 0)))
            return;

        unsigned int sourceIndex = Objects.Add();
        EmissionSource& source = Objects[sourceIndex];
        BSGeometry* previous = source.geometry.get();
        if (previous != geometry)
        {
            geometry->IncRefCount();
            source.geometry.ReplaceRetained(geometry);
            if (previous)
                previous->DecRefCount();
        }

        BSSkin::Instance* skin = geometry->skinInstance.get();
        if (!skin)
            return;

        unsigned int boneCount = skin->transforms.GetSize();
        if (!boneCount)
            return;

        source.bones.SetAllocSize(boneCount);
        for (unsigned int boneIndex = 0; boneIndex < boneCount; ++boneIndex)
        {
            BSFlattenedBoneRef bone(-1);
            BSFlattenedBoneRef parent;
            if (skin->GetFlattenedBoneReference(boneIndex, bone))
            {
                if (!bone.object.get())
                    continue;

                bool hasParent;
                if (bone.index >= 0)
                {
                    NiAVObject* boneObject = bone.object.get();
                    parent.index = static_cast<BSFlattenedBoneTree*>(boneObject)
                                       ->bones[bone.index].parentIndex;
                    boneObject->IncRefCount();
                    parent.object.ReplaceRetained(boneObject);
                    hasParent = true;
                }
                else
                {
                    NiNode* parentNode = bone.object.get()->m_pkParent;
                    parent.index = -1;
                    if (parentNode)
                    {
                        parentNode->IncRefCount();
                        parent.object.ReplaceRetained(parentNode);
                    }
                    hasParent = parent.object.get() != nullptr;
                }

                if (hasParent)
                    source.bones.Add(parent, bone);
            }
        }
    }
    else
    {
        NiNode* node = apObject->IsNode();
        if (!node)
            return;

        const char* name = BSFixedString_QString(&node->m_kName);
        if (name && strncmp(name, str_Bip, 3) == 0)
            return;
        if (apFilterFn && apFilterFn(node->m_kName))
            return;

        unsigned int childIndex = 0;
        if (childIndex < node->m_kChildren.m_usSize)
        {
            ++ausCurrentDepth;
            do
            {
                CollectObjects(node->m_kChildren.m_pBase[childIndex].get(), ausDepthLimit,
                               ausCurrentDepth, apFilterFn);
                ++childIndex;
            } while (childIndex < node->m_kChildren.m_usSize);
        }
    }
}
}   // namespace ns_BSParticleShaderGeometryEmitter_CollectObjects

// @f4 0x14284abf0  bsshader/shaders/BSParticleShaderEmitter.cpp:288
namespace ns_BSParticleShaderGeometryEmitter_Generate {
// src: PC_PDB_2019 0x14284abf0


class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Row vector times matrix.
inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& matrix)
{
    return NiPoint3(point.x * matrix.m_pEntry[0][0] + point.y * matrix.m_pEntry[1][0] + point.z * matrix.m_pEntry[2][0],
                    point.x * matrix.m_pEntry[0][1] + point.y * matrix.m_pEntry[1][1] + point.z * matrix.m_pEntry[2][1],
                    point.x * matrix.m_pEntry[0][2] + point.y * matrix.m_pEntry[1][2] + point.z * matrix.m_pEntry[2][2]);
}

namespace BSRandom {
unsigned int UnsignedInt(unsigned int max);
float Float0To1();
float Float(float min, float max);
}

class NiAVObject {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    bool IsHidden() const { return ((m_uFlags >> 39) & 1) != 0; }

    void* pVtable;
    uint32_t m_uiRefCount;
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtra;
    NiAVObject* m_pkParent;
    unsigned char transformData[0xd8];
    uint64_t m_uFlags;
};

class BSFlattenedBoneSmartRef {
public:
    const NiPoint3& GetWorldTranslate() const;
    const NiMatrix3& GetWorldRotate() const;

    NiAVObject* pBoneTree;
    uint32_t uiBoneIndex;
};

template <class T>
class BSTArray {
public:
    struct HeapBlock {
        T* data;
        uint32_t capacity;
    };

    T& operator[](uint32_t index) { return block.data[index]; }
    uint32_t GetSize() const { return size; }

    HeapBlock block;
    uint32_t size;
};

class BSParticleShaderObjectEmitter {
public:
    virtual ~BSParticleShaderObjectEmitter();

    unsigned char emitterData[0xed8];
};

class BSParticleShaderGeometryEmitter : public BSParticleShaderObjectEmitter {
public:
    struct BonePair {
        BSFlattenedBoneSmartRef Start;
        BSFlattenedBoneSmartRef End;
    };
    struct EmissionSource {
        NiAVObject* pGeometry;
        BSTArray<BonePair> Bones;
    };

    virtual bool Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal);

    BSTArray<EmissionSource> Objects;
};

bool BSParticleShaderGeometryEmitter::Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal)
{
    if (Objects.GetSize() > 0) {
        unsigned int random = BSRandom::UnsignedInt(0xffffffff);
        EmissionSource& source = Objects[random % Objects.GetSize()];
        NiAVObject* pGeometry = source.pGeometry;
        if (pGeometry->m_pkParent && !pGeometry->IsHidden() && !pGeometry->GetAppCulled() && source.Bones.GetSize() > 0) {
            // Pick a point along a random bone segment.
            random = BSRandom::UnsignedInt(0xffffffff);
            BonePair& bones = source.Bones[random % source.Bones.GetSize()];
            float t = BSRandom::Float0To1();
            arOutPosition = t * bones.Start.GetWorldTranslate() + (1.0f - t) * bones.End.GetWorldTranslate();

            NiPoint3 randNormal(BSRandom::Float(-1.0f, 1.0f), 0.0f, BSRandom::Float(-1.0f, 1.0f));
            randNormal.Unitize();
            arOutNormal = randNormal * bones.Start.GetWorldRotate();
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_BSParticleShaderGeometryEmitter_Generate

// @f4 0x14284ae30  bsshader/shaders/BSParticleShaderEmitter.cpp:414
namespace ns_BSParticleShaderCollisionEmitter_CollectObjects {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class Source;

class Node
{
public:
    virtual void Slot00();
    virtual void DeleteThis() throw();
    volatile long refCount;         // 0x08
    char pad0c[4];
    char payload[0x118];            // 0x10
    Source** children;    // 0x128
    char pad130[2];
    uint16_t childCount;            // 0x132
};

class Source
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual Node* GetNode();      // 0x20

    char pad08[0xf8];
    void* field100;                         // 0x100
};

struct NodeHandle
{
    Node* node;
};

void NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_AddFirstEmpty(void* list, NodeHandle* handle) throw();

class BSParticleShaderCollisionEmitter
{
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetBoundsObject();
    virtual void Generate();
    virtual void BSParticleShaderCollisionEmitter_CollectObjects(Source* source, uint16_t minDepth, uint16_t depth, bool (*filter)(void*));

    char pad08[0xed8];
    char list[8];       // 0xee0
};

void BSParticleShaderCollisionEmitter::BSParticleShaderCollisionEmitter_CollectObjects(Source* source, uint16_t ausDepthLimit, uint16_t ausCurrentDepth, bool (*apFilterFn)(void*))
{
    if (!source)
        return;
    if (ausDepthLimit != 0 && ausCurrentDepth >= ausDepthLimit)
        return;
    Node* node = source->GetNode();
    if (!node)
        return;
    if (source->field100)
    {
        NodeHandle held;
        held.node = node;
        _InterlockedIncrement(&node->refCount);
        NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_AddFirstEmpty(list, &held);
        if (AtomicDecrement(&node->refCount) == 0)
            node->DeleteThis();
    }
    if (apFilterFn && apFilterFn(node->payload))
        return;
    for (uint32_t i = 0; i < node->childCount; ++i)
        BSParticleShaderCollisionEmitter_CollectObjects(node->children[i], ausDepthLimit, ausCurrentDepth + 1, apFilterFn);
}
}   // namespace ns_BSParticleShaderCollisionEmitter_CollectObjects

// @f4 0x14284af60  bsshader/shaders/BSParticleShaderEmitter.cpp:465
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSParticleShaderCollisionEmitter_Generate {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax);
float Float0To1();
float Float(float aMin, float aMax);
} // namespace BSRandom

static inline float randomSigned() { return BSRandom::Float(-1.0f, 1.0f); }


template <> class NiPointer<NiNode> {
  public:
    NiNode *m_pObject;
};




class BSParticleShaderCollisionEmitter {
  public:
    virtual bool Generate(bool, NiPoint3 &, NiPoint3 &);
    unsigned char emitterState[0xed8];
    NiTObjectArray<NiPointer<NiNode>> Objects;
};

// src: PC_PDB_2019 0x14284af60
bool BSParticleShaderCollisionEmitter::Generate(bool abWorldSpace, NiPoint3 &arOutPosition,
                                                NiPoint3 &arOutNormal) {
    if (Objects.m_usSize > 0u) {
        NiNode *node;
        do {
            const unsigned draw = BSRandom::UnsignedInt(~0u);
            const auto &list = Objects;
            node = list.m_pBase[draw % list.m_usSize].m_pObject;
        } while (!node);

        if (node->m_kChildren.m_usESize > 0u && node->m_pkParent) {
            const NiNode *parent = node->m_pkParent;
            const float nodeWeight = BSRandom::Float0To1();
            const float parentWeight = 1.0f - nodeWeight;
            const NiPoint3 weightedParent = parent->m_kWorld.m_Translate * parentWeight;
            const NiPoint3 weightedNode = node->m_kWorld.m_Translate * nodeWeight;
            arOutPosition = NiPoint3(weightedNode.x + weightedParent.x, weightedParent.y + weightedNode.y,
                                     weightedNode.z + weightedParent.z);

            arOutNormal = NiPoint3(randomSigned(), 0.0f, randomSigned());
            arOutNormal.Unitize();
            arOutNormal = node->m_kWorld.m_Rotate * arOutNormal;
        } else {
            arOutPosition = node->m_kWorld.m_Translate;
            arOutNormal = NiPoint3(randomSigned(), randomSigned(), randomSigned());
            arOutNormal.Unitize();
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSParticleShaderCollisionEmitter_Generate
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14284b220  bsshader/shaders/BSParticleShaderEmitter.cpp:546
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSParticleShaderRayEmitter_Generate {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
    T* m_pObject;
};

namespace BSRandom {
    float Float0To1();
    float Float(float aMin, float aMax);
}

class BSParticleShaderRayEmitter {
public:
    unsigned char emitterState[0xed8];
    NiPointer<NiAVObject> spObject;
    float fRayLength;

    virtual bool Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal);
};

// src: PC_PDB_2019 0x14284b220
bool BSParticleShaderRayEmitter::Generate(bool abWorldSpace, NiPoint3& arOutPosition, NiPoint3& arOutNormal) {
    NiAVObject* pObject = spObject.m_pObject;
    if (pObject) {
        float fy = BSRandom::Float0To1() * fRayLength;
        arOutPosition.x = 0.0f;
        arOutPosition.y = fy;
        arOutPosition.z = 0.0f;
        float fz = BSRandom::Float(-1.0f, 1.0f);
        float fx = BSRandom::Float(-1.0f, 1.0f);
        arOutNormal.x = fx;
        arOutNormal.y = 0.0f;
        arOutNormal.z = fz;
        arOutNormal.Unitize();
        if (abWorldSpace) {
            const NiTransform& world = pObject->m_kWorld;
            __declspec(align(16)) NiPoint3A translate(world.m_Translate);
            const float y = arOutPosition.y;
            __declspec(align(16)) NiPoint3A rotated;
            rotated.x = world.m_Rotate.m_pEntry[0].v.x * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.x * y
                      + world.m_Rotate.m_pEntry[2].v.x * arOutPosition.z;
            rotated.y = world.m_Rotate.m_pEntry[0].v.y * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.y * y
                      + world.m_Rotate.m_pEntry[2].v.y * arOutPosition.z;
            rotated.z = world.m_Rotate.m_pEntry[0].v.z * arOutPosition.x
                      + world.m_Rotate.m_pEntry[1].v.z * y
                      + world.m_Rotate.m_pEntry[2].v.z * arOutPosition.z;
            translate += NiPoint3A(_mm_mul_ps(_mm_set1_ps(world.m_fScale), rotated));
            arOutPosition = translate;
            arOutNormal = world.m_Rotate * arOutNormal;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSParticleShaderRayEmitter_Generate
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14284b470  bsshader/shaders/BSParticleShaderEmitter.cpp:570
class BSParticleShaderCubeEmitter;

bool BSParticleShaderCubeEmitter_Generate(const BSParticleShaderCubeEmitter*)
{
    return false;
}

// @f4 0x14284b480  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSParticleShaderEmitter_lambda_632482ae_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14284b490  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSParticleShaderEmitter_lambda_632482ae_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_NiTexture(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool BSParticleShaderEmitter_lambda_632482ae_operator_call(void* const* object);
};

bool LocalVisitor::BSParticleShaderEmitter_lambda_632482ae_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_BSParticleShaderEmitter_lambda_632482ae_operator_call

// @f4 0x14284b520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSParticleShaderEmitter_lambda_d0450b14_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSParticleShaderEmitter_lambda_d0450b14_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSParticleShaderEmitter_lambda_d0450b14_operator_call

// @f4 0x14284b540  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSParticleShaderEmitter_lambda_d0450b14_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x14284b570  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BonePair {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
void BSTArray_ConstructItems_BSParticleShaderGeometryEmitter(__int64, int, int, __int64, __int64);

int BSTArray_Add_BonePair(__int64 obj, __int64 aP0, __int64 aP1)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        int fourth;
        int fifth;
        __int64 sixth;
        int seventh;
        int eighth;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    unsigned int iBone2;
    __int64 sixth2;
    int interlockedDecrement;
    unsigned int value = *(int*)(obj + 8);
    locals.second = obj;
    __int64 value2 = (__int64)&locals;
    __int64 value3 = obj + 16;
    locals.first = (__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(value3, value2, value, 32);
    if (result != -1) {
        ptr = *(__int64*)aP1;
        if (ptr != 0) {
            _InterlockedIncrement((long*)(ptr + 8));
        }
        ptr2 = *(__int64*)aP0;
        locals.third = ptr;
        locals.fourth = (unsigned int)((fields::BSFlattenedBoneRef *)aP1)->iBone;
        if (ptr2 != 0) {
            _InterlockedIncrement((long*)(ptr2 + 8));
        }
        locals.sixth = ptr2;
        iBone2 = ((fields::BSFlattenedBoneRef *)aP0)->iBone;
        sixth2 = (__int64)&locals.sixth;
        locals.seventh = iBone2;
        BSTArray_ConstructItems_BSParticleShaderGeometryEmitter(obj, result, 1, sixth2, (__int64)&locals.third);
    }
    __int64 ptr3 = *(__int64*)aP0;
    if (ptr3 != 0) {
        if (_InterlockedDecrement((long*)(ptr3 + 8)) == 0) {
            ((NiRefObject*)ptr3)->DeleteThis();
        }
    }
    __int64 ptr4 = *(__int64*)aP1;
    if (ptr4 != 0) {
        interlockedDecrement = _InterlockedDecrement((long*)(ptr4 + 8));
        if (interlockedDecrement == 0) {
            ((VObject2*)ptr4)->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_BonePair

// @f4 0x14284b710  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSParticleShaderGeometryEmitter {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSParticleShaderGeometryEmitter: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSParticleShaderGeometryEmitter(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSParticleShaderGeometryEmitter

// @f4 0x14284b7c0
namespace ns_BSParticleShaderGeometryEmitter_EmissionSource_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BSParticleShaderGeometryEmitter {
// A geometry particles are sent from.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class EmissionSource {
public:
    EmissionSource();

    void* geometry;
    BSTArray triangles;
};

// src: modding community (Buffout 4 PDB)
EmissionSource::EmissionSource() : geometry(0)
{
}
}
}   // namespace ns_BSParticleShaderGeometryEmitter_EmissionSource_ctor

// @f4 0x14284b800  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSParticleShaderGeometryEmitter {
struct Resource;
struct ResourceEntry {
    uint64_t key;
    void* context;
    Resource* resource;
    void* auxiliary;
};

struct ResourceStorage {
    ResourceEntry* entries;
    uint32_t capacity;
};

struct ResourceArray {
    ResourceStorage storage;
    uint32_t count;
};

void BSParticleShaderGeometryEmitter_BonePair_dtor(ResourceEntry*);
void BSTArrayHeapAllocator_Deallocate(ResourceStorage*);
void BSTArrayBase_dtor(uint32_t*);
void BSTArrayHeapAllocator_dtor(ResourceStorage*);

void BSTArray_dtor_BSParticleShaderGeometryEmitter(ResourceArray* array)
{
    ResourceEntry* entry = array->storage.entries;
    if (entry) {
        const uint32_t count = array->count;
        if (count) {
            size_t remaining = count;
            do {
                BSParticleShaderGeometryEmitter_BonePair_dtor(entry);
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace ns_BSTArray_dtor_BSParticleShaderGeometryEmitter

// @f4 0x14284b870  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:150
namespace ns_BSFlattenedBoneSmartRef_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// A holder whose reference-counted pointer sits at +0.
struct BSFlattenedBoneSmartRef
{
	NiPointer<NiRefObject> m_object;  // 00

	void BSFlattenedBoneSmartRef_dtor();
};

// Releases the pointer, then sets it to null releasing what it held, then releases it once more (a teardown that
// drops the reference, clears the pointer and runs the pointer's destructor).
void BSFlattenedBoneSmartRef::BSFlattenedBoneSmartRef_dtor()
{
	NiRefObject* object = m_object.m_object;
	if (object) {
		object->DecRefCount();
		object = m_object.m_object;
		if (object) {
			m_object.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_object.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace ns_BSFlattenedBoneSmartRef_dtor

// @f4 0x14284b8d0
namespace ns_BSParticleShaderGeometryEmitter_BonePair_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};


// An owner of two reference-counted pointers, at +0 and +0x10.
struct BonePair
{
	NiPointer<NiRefObject> m_first;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_second;  // 10

	void BSParticleShaderGeometryEmitter_BonePair_dtor();
};

// Tears down the pointer at +0x10, then the one at +0: each is released, then cleared to null releasing what it
// held, then released once more (the same steps as BSFlattenedBoneSmartRef_dtor on each).
void BonePair::BSParticleShaderGeometryEmitter_BonePair_dtor()
{
	NiRefObject* object = m_second.m_object;
	if (object) {
		object->DecRefCount();
		object = m_second.m_object;
		if (object) {
			m_second.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_second.m_object;
	if (object) {
		object->DecRefCount();
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
		object = m_first.m_object;
		if (object) {
			m_first.m_object = 0;
			object->DecRefCount();
		}
	}
	object = m_first.m_object;
	if (object) {
		object->DecRefCount();
	}
}
}   // namespace ns_BSParticleShaderGeometryEmitter_BonePair_dtor

// @f4 0x14284b9a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSParticleShaderGeometryEmitter_BonePair_dtor(void*, int);

void* BSParticleShaderGeometryEmitter_BonePair_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSParticleShaderGeometryEmitter_BonePair_dtor(apArg1, apArg2);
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

// @f4 0x14284ba00  bscore/BSTArray.inl:616
namespace ns_BSTArray_Add_EmissionSource {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

class Unknown_Geometry;

// A BSTArray of bone pairs on the heap allocator.
class Unknown_Bones {
public:
    Unknown_Bones()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An emission source: its geometry and its bones.  src: PC_PDB_2019 BSParticleShaderGeometryEmitter::EmissionSource
struct Unknown_Source {
    Unknown_Source() : geom(nullptr) {}

    Unknown_Geometry* geom;
    Unknown_Bones bones;
};

// A BSTArray of emission sources on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed source and returns its index.
    // src: PC_PDB_2019 0x14284ba00 (BSTArray<BSParticleShaderGeometryEmitter::EmissionSource,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_Add_EmissionSource();
};

uint32_t Unknown_Array::BSTArray_Add_EmissionSource()
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Source));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Source*>(data) + index) Unknown_Source();
    }
    return index;
}
}   // namespace ns_BSTArray_Add_EmissionSource

// @f4 0x14284baa0  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_AddFirstEmpty {

// src: RTTI (class key)
class NiNode : public NiRefObject {
};



// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);
    unsigned int AddFirstEmpty(const T& element);
    T RemoveAt(unsigned int index);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Puts the element in the first empty slot, or at the end (growing the block); returns its index.
// src: PC_PDB_2019 0x14284baa0
template <>
unsigned int NiTArray<NiPointer<NiNode>, NiTNewInterface<NiPointer<NiNode> > >::AddFirstEmpty(const NiPointer<NiNode>& element)
{
    if (element == NiPointer<NiNode>(0)) {
        return 0xffffffff;
    }
    for (uint16_t i = 0; i < size; i++) {
        if (base[i] == NiPointer<NiNode>(0)) {
            base[i] = element;
            emptyCount++;
            return i;
        }
    }
    unsigned int index = size;
    if (index >= maxSize) {
        SetSize(index + growBy);
    }
    SetAt(index, element);
    return index;
}
}   // namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_AddFirstEmpty

// @f4 0x14284bb80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BonePair {
struct BSParticleShaderGeometryEmitter_BonePair;  // BSParticleShaderGeometryEmitter::BonePair

// BSTArray<BSParticleShaderGeometryEmitter::BonePair, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_BonePairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_BonePairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::BonePair) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BonePair

// @f4 0x14284bbc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_EmissionSource {
struct BSParticleShaderGeometryEmitter_EmissionSource;  // BSParticleShaderGeometryEmitter::EmissionSource

// BSTArray<BSParticleShaderGeometryEmitter::EmissionSource, BSTArrayHeapAllocator>
struct BSParticleShaderGeometryEmitter_EmissionSourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSParticleShaderGeometryEmitter_EmissionSourceArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSParticleShaderGeometryEmitter::EmissionSource) */);
}
}   // namespace ns_BSTArray_AddUninitialized_EmissionSource

// @f4 0x14284bca0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSParticleShaderGeometryEmitter {
extern "C" void BSParticleShaderGeometryEmitter_BonePair_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_BSParticleShaderGeometryEmitter(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSParticleShaderGeometryEmitter_BonePair_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSParticleShaderGeometryEmitter

// @f4 0x14284bd10  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:223
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSFlattenedBoneSmartRef_ClearRef(uint64_t self)
{
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value91 == 0)) {
        const uint32_t atomicValue171 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value91)->value));
        if (!(atomicValue171 != 0)) {
            const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value91);
            reinterpret_cast<DispatchInterface_1f*>(value91)->Invoke();
        }
        const uint64_t value341 = *reinterpret_cast<const uint64_t*>(self);
        if (!(value341 == 0)) {
            *reinterpret_cast<uint64_t*>(self) = 0;
            const uint32_t atomicValue491 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value341)->value));
            if (!(atomicValue491 != 0)) {
                const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value341);
                reinterpret_cast<DispatchInterface_3a*>(value341)->Invoke();
            }
        }
    }
}

// @f4 0x14284bdc0  gamebryo/corelibs/nimain/NiTCollection.h:42
namespace ns_NiTNewInterface_NiPointer_NiNode_Deallocate {
struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct ArrayHeader {
    int count;
    int field_04;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases every reference held in a counted array of objects and frees the array block.
void NiTNewInterface_NiPointer_NiNode_Deallocate(NiRefObject** items)
{
    if (items) {
        ArrayHeader* header = reinterpret_cast<ArrayHeader*>(items) - 1;
        int count = header->count;
        NiRefObject** cursor = items + count;
        while (--count >= 0) {
            NiRefObject* object = *--cursor;
            if (object) {
                uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
                if (newRefCount == 0)
                    object->DeleteThis();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
}
}   // namespace ns_NiTNewInterface_NiPointer_NiNode_Deallocate

// @f4 0x14284be60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSParticleShaderGeometryEmitter {
void BSParticleShaderGeometryEmitter_BonePair_dtor(void* entry);

struct EntryArrayOwner
{
    uint8_t* entries;
};

void BSTArray_DestructItems_BSParticleShaderGeometryEmitter(EntryArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* entry = owner->entries + ((uint64_t)aiStartIndex << 5);
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSParticleShaderGeometryEmitter_BonePair_dtor(entry);
        entry += 0x20;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSParticleShaderGeometryEmitter

// @f4 0x14284bfc0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:490
namespace ns_BSFlattenedBoneRef_GetParent {
struct NiRefObject;

struct NiRefObject_vtbl
{
    void (*dtr_NiRefObject)(NiRefObject *);
    void (*DeleteThis)(NiRefObject *);
};

struct NiRefObject
{
    NiRefObject_vtbl *__vftable;
    volatile unsigned int m_uiRefCount;
};

struct FlattenedBone;

struct NiAVObject : NiRefObject
{
    char pad0[0x18];
    NiAVObject *m_pkParent;
    char pad1[0x118];
    FlattenedBone *m_pBones;
};

struct FlattenedBone
{
    char pad0[0x80];
    short ParentIndex;
    char pad1[0x1E];
};

struct NiPointer_NiAVObject
{
    NiAVObject *m_pObject;
};

struct BSFlattenedBoneRef
{
    NiPointer_NiAVObject spBaseObj;
    int iBone;

    // BSFlattenedBoneRef::GetParent  // src: PDB 1.10.155
    bool GetParent(BSFlattenedBoneRef *arOutParent, __int64 a3);
};

bool BSFlattenedBoneRef::GetParent(BSFlattenedBoneRef *arOutParent, __int64 a3)
{
    NiAVObject *base = this->spBaseObj.m_pObject;
    if (base != nullptr)
    {
        int iBoneIndex = this->iBone;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (iBoneIndex >= 0)
        {
            arOutParent->iBone = base->m_pBones[iBoneIndex].ParentIndex;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *newObject = this->spBaseObj.m_pObject;
            if (*outSlot != newObject)
            {
                if (newObject != nullptr)
                    _InterlockedIncrement((long *)&newObject->m_uiRefCount);
                *outSlot = newObject;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return true;
        }
        else
        {
            arOutParent->iBone = -1;
            NiAVObject *oldObject = *outSlot;
            NiAVObject *parent = this->spBaseObj.m_pObject->m_pkParent;
            if (*outSlot != parent)
            {
                if (parent != nullptr)
                    _InterlockedIncrement((long *)&parent->m_uiRefCount);
                *outSlot = parent;
                if (oldObject != nullptr)
                {
                    if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                        oldObject->__vftable->DeleteThis(oldObject);
                }
            }
            return *outSlot != nullptr ? true : false;
        }
    }
    else
    {
        arOutParent->iBone = -1;
        NiAVObject **outSlot = &arOutParent->spBaseObj.m_pObject;
        if (*outSlot != nullptr)
        {
            NiAVObject *oldObject = *outSlot;
            *outSlot = nullptr;
            if (_InterlockedDecrement((long *)&oldObject->m_uiRefCount) == 0)
                oldObject->__vftable->DeleteThis(oldObject);
        }
        return false;
    }
}
}   // namespace ns_BSFlattenedBoneRef_GetParent

// @f4 0x14284c180  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:207
namespace ns_BSFlattenedBoneSmartRef_GetWorldRotate {
// Opaque transform block.
struct NiMatrix3
{
    float data[16];
};

// Scene object whose world transform sits at 0x70.
struct TransformNode
{
    uint8_t headerData[0x70];
    NiMatrix3 world;  // 0x70
};

// Per-part record: local transform at 0x40, optional attached node at 0x88.
struct PartRecord
{
    uint8_t headerData[0x40];
    NiMatrix3 local;          // 0x40
    uint8_t pad80[8];
    TransformNode* attached;  // 0x88
    uint8_t pad90[0x10];
};

// Owner of the parts: its own world transform at 0x70 and the part records at 0x148.
struct PartOwner
{
    uint8_t headerData[0x70];
    NiMatrix3 world;          // 0x70
    uint8_t padb0[0x98];
    PartRecord* parts;        // 0x148
};

// Handle to a part: the owner and the part index (negative for the owner itself).
struct BSFlattenedBoneSmartRef
{
    PartOwner* BaseRef_spBaseObj;
    int BaseRef_iBone;  // 0x08
    const NiMatrix3* GetWorldRotate() const;
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

// Transform the handle refers to; the shared default when the handle is empty.
const NiMatrix3* BSFlattenedBoneSmartRef::GetWorldRotate() const
{
    PartOwner* owner = BaseRef_spBaseObj;
    if (owner)
    {
        if (BaseRef_iBone >= 0)
        {
            PartRecord* part = &owner->parts[BaseRef_iBone];
            return part->attached ? &part->attached->world : &part->local;
        }
        return &owner->world;
    }
    return &NiMatrix3_IDENTITY;
}
}   // namespace ns_BSFlattenedBoneSmartRef_GetWorldRotate

// @f4 0x14284c1d0  bsshader/shaders/BSParticleShaderProperty.h:118
// The object this accessor reads from; the byte it returns sits at 0x70.
struct Rec {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint8_t unk70;    // 0x70
};

uint8_t BSParticleShaderProperty_GetWorldSpace(Rec* self)
{
    return self->unk70;
}

// @f4 0x14284c1e0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:206
namespace ns_BSFlattenedBoneSmartRef_GetWorldTranslate {
struct BoneEntry {
    char reserved00[0x70];
    NiPoint3 localTranslate;
    char reserved7c[0x88 - 0x7c];
    BoneEntry* linked;
    char reserved90[0xa0 - 0x90];
};

struct FlattenedBoneTree {
    char reserved00[0xa0];
    NiPoint3 rootTranslate;
    char reservedac[0x148 - 0xac];
    BoneEntry* bones;
};

struct BSFlattenedBoneRef {
    FlattenedBoneTree* tree;
    int32_t boneIndex;
};

struct BSFlattenedBoneSmartRef {
    BSFlattenedBoneRef BaseRef;
    NiPoint3 const& GetWorldTranslate() const;
};

extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14284c1e0
NiPoint3 const& BSFlattenedBoneSmartRef::GetWorldTranslate() const
{
    FlattenedBoneTree* tree = BaseRef.tree;
    if (tree != nullptr) {
        int32_t index = BaseRef.boneIndex;
        if (index >= 0) {
            BoneEntry& entry = tree->bones[index];
            return entry.linked ? *(NiPoint3 const*)((char const*)entry.linked + 0xa0) : entry.localTranslate;
        }
        return tree->rootTranslate;
    }
    return NiPoint3_ZERO;
}
}   // namespace ns_BSFlattenedBoneSmartRef_GetWorldTranslate

// @f4 0x14284c230  gamebryo/corelibs/nimain/BSFlattenedBoneTree.h:214
struct Counted {
    char pad00[8];
    volatile long refCount;  // 08
};

// Adds a reference to the object the holder points to, if any.
void BSFlattenedBoneSmartRef_IncRef(Counted** holder)
{
    Counted* object = *holder;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
}

// @f4 0x14284c3d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSParticleShaderGeometryEmitter {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSParticleShaderGeometryEmitter(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSParticleShaderGeometryEmitter(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_SetAllocSize_BSParticleShaderGeometryEmitter

// @f4 0x14284c410  gamebryo/corelibs/nimain/NiTArray.inl:151
namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiNode : public NiRefObject
{
};

template <class T> class NiPointer
{
public:
	T* m_pObject;

	bool operator==(const NiPointer& p) const { return m_pObject == p.m_pObject; }
	bool operator!=(const NiPointer& p) const { return m_pObject != p.m_pObject; }
	NiPointer& operator=(const NiPointer& p)
	{
		T* old = m_pObject;
		T* next = p.m_pObject;
		if (old != next) {
			if (next)
				_InterlockedIncrement(&next->m_uiRefCount);
			m_pObject = next;
			if (old)
				old->DecRefCount();
		}
		return *this;
	}
};

extern "C" {
	extern unsigned int NiTArray_local_static_guard_NiNode;
	extern NiPointer<NiNode> NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp;
	void atexit_NiTArray_tcmp_NiNode();
	int atexit_atonexit(void (*)());
}

class NiTArrayNiNode
{
public:
	void* vtable;
	NiPointer<NiNode>* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;

	void SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element);
};

// src: PC_PDB_2019 0x14284c410
void NiTArrayNiNode::SetAt(unsigned int uiIndex, const NiPointer<NiNode>& element)
{
	if (!(NiTArray_local_static_guard_NiNode & 1)) {
		NiTArray_local_static_guard_NiNode |= 1;
		NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp.m_pObject = 0;
		atexit_atonexit(atexit_NiTArray_tcmp_NiNode);
	}
	if (uiIndex >= m_usSize) {
		m_usSize = (unsigned short)(uiIndex + 1);
		if (element != NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp)
			++m_usESize;
	} else if (element != NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp) {
		if (m_pBase[uiIndex] == NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp)
			++m_usESize;
	} else if (m_pBase[uiIndex] != NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp) {
		--m_usESize;
	}
	m_pBase[uiIndex] = element;
}
}   // namespace ns_NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt

// @f4 0x14284c4e0  gamebryo/corelibs/nimain/NiTArray.inl:189
struct StringArray
{
    virtual ~StringArray();
    char** data;
    unsigned short capacity, size, occupied, growth;
    void NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetSize(unsigned int capacity);
    void NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt(unsigned int index, char* const& element);
    unsigned int NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAtGrow(unsigned int index, char* const& element);
};

// src: New Vegas growable array reference.
unsigned int StringArray::NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAtGrow(unsigned int index, char* const& element)
{
    if (index >= capacity)
        NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetSize(index + growth);
    NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt(index, element);
    return index;
}

// @f4 0x142b4bfc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter();

void init_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter

// @f4 0x142c09570
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSParticleShaderEmitter()
{
}

// @f4 0x142c09580
namespace ns_atexit_NiTArray_tcmp_NiNode {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp;

void atexit_NiTArray_tcmp_NiNode()
{
    NiRefObject* object = NiTArray_NiPointer_NiNode_NiTNewInterface_NiPointer_NiNode_SetAt_tcmp;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_NiTArray_tcmp_NiNode
