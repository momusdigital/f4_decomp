// Functions of Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141f49290  Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier.cpp:29
namespace ns_hkbComputeWorldFromModelModifier_ctor {
enum hkbNodeType { HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER = 0x67 };
class hkbNode {
public:
    hkbNode(hkbNodeType type);
    virtual ~hkbNode();
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
};
class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}
    hkBool m_enable;   // 50
    uint8_t unk51;
    uint16_t unk52;
    uint32_t unk54;
};
class hkbComputeWorldFromModelModifier : public hkbModifier {
public:
    hkbComputeWorldFromModelModifier();
    virtual ~hkbComputeWorldFromModelModifier();
    short m_poseMatchingRootBoneIndex;      // 58
    short m_poseMatchingOtherBoneIndex;     // 5a
    short m_poseMatchingAnotherBoneIndex;   // 5c
};

// src: PC_PDB_2019 0x141f49290
hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier()
    : hkbModifier(HKB_NODE_TYPE_COMPUTE_WORLD_FROM_MODEL_MODIFIER), m_poseMatchingRootBoneIndex(-1), m_poseMatchingOtherBoneIndex(-1), m_poseMatchingAnotherBoneIndex(-1) {}
}   // namespace ns_hkbComputeWorldFromModelModifier_ctor

// @f4 0x141f492d0  Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier.cpp:42
namespace ns_hkbComputeWorldFromModelModifier_cloneNode {
// src: PC_PDB_2019 0x141f492d0
class hkbBehaviorGraph;

class hkbNode
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const;
};

class hkbModifier : public hkbNode
{
};

class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    virtual hkbNode* cloneNode(hkbBehaviorGraph& rootBehavior) const override;
};

// src: PC_PDB_2019 0x141f492d0
hkbNode* hkbComputeWorldFromModelModifier::cloneNode(hkbBehaviorGraph& rootBehavior) const
{
    return hkbNode::cloneNode(rootBehavior);
}
}   // namespace ns_hkbComputeWorldFromModelModifier_cloneNode

// @f4 0x141f49820  Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier.cpp:34
// src: PC_PDB_2019 0x141f49820


// A behavior graph node. Only the layout and the constructor are needed here.
class hkbVariableBindingSet;
class hkbNode
{
public:
    virtual ~hkbNode();

    hkbNode(hkFinishLoadedObjectFlag flag);

    int    m_unk08;
    int    m_unk0C;
    hkbVariableBindingSet*  m_unk10;
    void*  m_unk18;
    int    m_unk20;
    int    m_unk24;
    short  m_unk28;
    short  m_unk2A;
    int    m_unk2C;
    void*  m_unk30;
    void*  m_name;       // 0x38
    short  m_unk40;
    char   m_unk42;
    char   m_nodeType;   // 0x43
    int    m_unk44;
    hkbNodeInfo*  m_unk48;
};

// A behavior modifier (hkbNode plus the enable flag).
class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    char m_enable;       // 0x50
    int  m_unk54;
};

// The computed-world modifier: the indices of the bones used for pose
// matching, all filled in when the object is loaded.
class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

    short m_poseMatchingRootBoneIndex;      // 0x58
    short m_poseMatchingOtherBoneIndex;     // 0x5A
    short m_poseMatchingAnotherBoneIndex;   // 0x5C
};

hkbComputeWorldFromModelModifier::hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x67;
}

// @f4 0x141f49860  Havok/behavior/utilities/modifier/computeworldfrommodel/hkbComputeWorldFromModelModifier.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbComputeWorldFromModelModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f498b0
namespace ns_hkbComputeWorldFromModelModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbNode_dtor(void* self);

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
    hkbNode_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbComputeWorldFromModelModifier_scalar_deleting_dtor
