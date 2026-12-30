// Functions of bsshader/BSClearZNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x14289a480  bsshader/BSClearZNode.cpp:48
namespace ns_BSClearZNode_CreateClone {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
extern void* BSClearZNode_vftable[];struct Clone;struct BSClearZNode{void* vtable;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;bool flag140,flag141;unsigned short field142;float value144,value148;void NiNode_ctor(unsigned);void NiNode_CopyMembers(BSClearZNode*,Clone*);BSClearZNode* BSClearZNode_CreateClone(Clone&);};
BSClearZNode* BSClearZNode::BSClearZNode_CreateClone(Clone& arCloneData){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);BSClearZNode* result=(BSClearZNode*)MemoryManager_Instance_cbuffer.MemoryManager_Allocate(0x150,16,true);if(result){result->NiNode_ctor(0);result->vtable=BSClearZNode_vftable;result->flag140=false;result->flag141=false;result->value148=100.0f;result->value144=283840.0f;}else result=0;NiNode_CopyMembers(result,&arCloneData);return result;}
}   // namespace ns_BSClearZNode_CreateClone

// @f4 0x14289a540  bsshader/BSClearZNode.cpp:25
// Layout stand-in for the NiNode base subobject; its real members are supplied by the engine headers.
class NiNode {
public:
    NiNode(unsigned int count);
    virtual ~NiNode();

    uint64_t base_008;
    uint64_t base_010;
    uint64_t base_018;
    uint64_t base_020;
    uint64_t base_028;
    uint64_t base_030;
    uint64_t base_038;
    uint64_t base_040;
    uint64_t base_048;
    uint64_t base_050;
    uint64_t base_058;
    uint64_t base_060;
    uint64_t base_068;
    uint64_t base_070;
    uint64_t base_078;
    uint64_t base_080;
    uint64_t base_088;
    uint64_t base_090;
    uint64_t base_098;
    uint64_t base_0a0;
    uint64_t base_0a8;
    uint64_t base_0b0;
    uint64_t base_0b8;
    uint64_t base_0c0;
    uint64_t base_0c8;
    uint64_t base_0d0;
    uint64_t base_0d8;
    uint64_t base_0e0;
    uint64_t base_0e8;
    uint64_t base_0f0;
    uint64_t base_0f8;
    uint64_t base_100;
    uint64_t base_108;
    uint64_t base_110;
    uint64_t base_118;
    uint64_t base_120;
    uint64_t base_128;
    uint64_t base_130;
    uint64_t base_138;
};

// BSClearZNode constructor.  // src: RTTI symbol ??_7BSClearZNode@@6B@ in the executable.
class BSClearZNode : public NiNode {
public:
    BSClearZNode();

    uint8_t clearFlag1;
    uint8_t clearFlag2;
    float clearZFar;
    float clearZNear;
};

BSClearZNode::BSClearZNode() : NiNode(0) {
    clearFlag1 = 0;
    clearFlag2 = 0;
    clearZNear = 100.0f;
    clearZFar = 283840.0f;
}

// @f4 0x14289a5c0
namespace ns_BSClearZNode_scalar_deleting_dtor {
struct BSClearZNode;

struct BSClearZNode
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    uint8_t bChangeFarClip;
    uint8_t bChangeNearClip; // +0x140
    uint8_t pad142[0x2];
    int fFarClip; // +0x144
    int fNearClip; // +0x148
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSClearZNode_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiNode_dtor(BSClearZNode*, int);

void* BSClearZNode_scalar_deleting_dtor(BSClearZNode* apArg1, int apArg2)
{
    apArg1->bChangeFarClip = 0x0; apArg1->bChangeNearClip = 0x0;
    apArg1->fNearClip = 0x42c80000;
    apArg1->fFarClip = 0x488a9800;
    apArg1->m0 = BSClearZNode_vftable;
    NiNode_dtor(apArg1, apArg2);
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
}   // namespace ns_BSClearZNode_scalar_deleting_dtor

// @f4 0x14289a640  bsshader/BSClearZNode.h:31
namespace ns_BSClearZNode_GetRTTI {
class NiRTTI;
class BSClearZNode;
extern const NiRTTI BSClearZNode_ms_RTTI;

// src: RTTI identifies the receiver of BSClearZNode_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSClearZNode_GetRTTI(const BSClearZNode*)
{
    return &BSClearZNode_ms_RTTI;
}
}   // namespace ns_BSClearZNode_GetRTTI

// @f4 0x142b4f4e0  bsshader/BSClearZNode.cpp:18
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSClearZNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClearZNode type by name.  src: STRING "BSClearZNode"
void init_BSClearZNode_ms_RTTI()
{
    NiRTTI_ctor(&BSClearZNode_ms_RTTI, "BSClearZNode", &NiNode_ms_RTTI);
}
