// Functions of Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f5b370  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.cpp:45
namespace ns_BSAlignBoneModifier_ctor {
class hkbVariableBindingSet;
class hkbNodeInternalStateInfo;

// src: reasoned name (Havok behavior node type id 0x7e passed to hkbNode::hkbNode)
enum hkbNodeType
{
    HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER = 0x7e
};

// Havok behavior base classes (layouts only; hkbModifier is 0x58 bytes in the PDB).
class hkbBindable : public hkReferencedObject
{
public:
    virtual ~hkbBindable();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkbNode(hkbNodeType nodeType);
    virtual ~hkbNode();

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInternalStateInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType nodeType)
        : hkbNode(nodeType)
        , m_enable(true)
    {
    }

    hkBool m_enable;
};

// src: PC_PDB_2019 class layout (BSAlignBoneModifier, 0xe0 bytes)
class BSAlignBoneModifier : public hkbModifier
{
public:
    // src: reasoned name (enumerator values not in the PDB facts)
    enum CONTEXT
    {
        CONTEXT_0 = 0
    };

    BSAlignBoneModifier();

    hkEnum<CONTEXT, signed char> m_context;     // 0x58
    short m_boneIndex;                          // 0x5a
    hkStringPtr m_targetName;                   // 0x60
    hkBool m_rotation;                          // 0x68
    hkBool m_translation;                       // 0x69
    hkBool m_mirrored;                          // 0x6a
    short m_weaponBoneIndex;                    // 0x6c
    short m_weaponMirroredBoneIndex;            // 0x6e
    hkBool m_debugVisuals;                      // 0x70
    hkBool m_debugMode;                         // 0x71
    hkVector4f m_debugTargetLocation;           // 0x80
    hkQuaternionf m_debugTargetRotation;        // 0x90
    hkBool m_hasTarget;                         // 0xa0
    hkQsTransformf m_targetMS;                  // 0xb0
};

// src: PC_PDB_2019 0x141f5b370
BSAlignBoneModifier::BSAlignBoneModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_ALIGN_BONE_MODIFIER)
    , m_context(CONTEXT_0)
    , m_boneIndex(-1)
    , m_rotation(true)
    , m_translation(true)
    , m_mirrored(false)
    , m_weaponBoneIndex(-1)
    , m_weaponMirroredBoneIndex(-1)
    , m_debugVisuals(false)
    , m_debugMode(false)
{
    // Q14: setAll(0.0f) rather than setZero() (setZero swaps xmm0/xmm1 with the identity loads)
    m_debugTargetLocation.setAll(0.0f);
    m_debugTargetRotation.setIdentity();
    // Q14: m_hasTarget set here, between the rotation and the transform, as the game stores it
    m_hasTarget = false;
    m_targetMS.setIdentity();
}
}   // namespace ns_BSAlignBoneModifier_ctor

// @f4 0x141f5b9a0  Havok/behavior/custom/modifier/bsalignbone/BSAlignBoneModifier.cpp:80
namespace ns_BSAlignBoneModifier_ctor_2 {
class hkbNode_ctor_
{
public:
    hkbNode_ctor_(const hkbNode_ctor_& other);
    virtual ~hkbNode_ctor_();

    char pad08[0x50 - 0x08];
};

class hkbModifier : public hkbNode_ctor_
{
public:
    hkbModifier(const hkbModifier& other) : hkbNode_ctor_(other), enable(other.enable) {}
    virtual ~hkbModifier();

    uint8_t enable;                 // 0x50
};

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);

    void* m_stringAndFlag;
};

class BSAlignBoneModifier : public hkbModifier
{
public:
    BSAlignBoneModifier(const BSAlignBoneModifier& other);
    virtual ~BSAlignBoneModifier();

    uint8_t m_context_m_storage;                    // 0x58
    uint16_t m_boneIndex;                   // 0x5a
    char pad5c[4];
    hkStringPtr member;    // 0x60
    uint8_t m_rotation_m_bool;
    uint8_t m_translation_m_bool;
    uint8_t m_mirrored_m_bool;
    char pad6b;
    uint16_t m_weaponBoneIndex;
    uint16_t m_weaponMirroredBoneIndex;
    uint8_t m_debugVisuals_m_bool;
    uint8_t m_debugMode_m_bool;
    char pad72[0x80 - 0x72];
    __m128 v80;
    __m128 v90;
    uint8_t m_hasTarget_m_bool;
    char pada1[0xb0 - 0xa1];
    __m128 vb0;
    __m128 vc0;
    __m128 vd0;
};

BSAlignBoneModifier::BSAlignBoneModifier(const BSAlignBoneModifier& mod)
    : hkbModifier(mod), m_context_m_storage(mod.m_context_m_storage), m_boneIndex(mod.m_boneIndex), member(mod.member), m_rotation_m_bool(mod.m_rotation_m_bool), m_translation_m_bool(mod.m_translation_m_bool),
      m_mirrored_m_bool(mod.m_mirrored_m_bool), m_weaponBoneIndex(mod.m_weaponBoneIndex), m_weaponMirroredBoneIndex(mod.m_weaponMirroredBoneIndex), m_debugVisuals_m_bool(mod.m_debugVisuals_m_bool), m_debugMode_m_bool(mod.m_debugMode_m_bool), v80(mod.v80), v90(mod.v90),
      m_hasTarget_m_bool(mod.m_hasTarget_m_bool), vb0(mod.vb0), vc0(mod.vc0), vd0(mod.vd0)
{
}
}   // namespace ns_BSAlignBoneModifier_ctor_2
