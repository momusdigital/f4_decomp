// Functions of gamebryo/corelibs/nimain/NiBSPNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "types/NiRTTI.h"
#include "types/NiPlane.h"

// @f4 0x141bd05b0  gamebryo/corelibs/nimain/NiBSPNode.cpp:83
namespace ns_NiBSPNode_CreateClone {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const void* NiBSPNode_vftable[];

void MemoryManager_UpdateInitState(void* manager, unsigned* state);
void* MemoryManager_Allocate(void* manager, uint64_t size, unsigned alignment, bool inPlace);
void NiNode_ctor(void* node, int value);
void NiPlane_ctor(void* plane);
void NiTArray_SetSize_NiAVObject_NiTNewInterface(void* array, unsigned size);
void NiNode_CopyMembers(void* source, void* node, void* cloning);

struct NiPlane {
    float m_kNormal_x;
    float m_kNormal_y;
    float m_kNormal_z;
    float m_fConstant;

    NiPlane& operator=(const NiPlane& other)
    {
        m_kNormal_x = other.m_kNormal_x;
        m_kNormal_y = other.m_kNormal_y;
        m_kNormal_z = other.m_kNormal_z;
        m_fConstant = other.m_fConstant;
        return *this;
    }
};

struct NiBSPNode {
    const void* vtbl;                     // +0x000
    unsigned char niNodeFields[0x118];    // +0x008
    unsigned char children[0x16];         // +0x120
    uint16_t m_kChildren_m_usGrowBy;                      // +0x136
    unsigned char reserved[8];            // +0x138
    NiPlane m_kModelPlane;         // +0x140
    NiPlane m_kWorldPlane;         // +0x150
};

struct SavedContext {
    uint32_t value;

    void restore() const { etMemContextS = value; }
};

// NiBSPNode::CreateClone  // src: PC_PDB_2019 0x141bd05b0
NiBSPNode* NiBSPNode_CreateClone(NiBSPNode* source, void* kCloning)
{
    const bool initNeeded = MemoryManager_Instance_uiinitFence != 2;
    const SavedContext saved = { etMemContextS };
    etMemContextS = 59;

    if (initNeeded)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* allocated = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x160, 0x10, true);
    NiBSPNode* clone = (NiBSPNode*)allocated;
    if (allocated) {
        NiNode_ctor(clone, 0);
        clone->vtbl = NiBSPNode_vftable;
        NiPlane_ctor(&clone->m_kModelPlane);
        NiPlane_ctor(&clone->m_kWorldPlane);
        NiTArray_SetSize_NiAVObject_NiTNewInterface(&clone->children, 2);
        clone->m_kChildren_m_usGrowBy = 0;
    } else {
        clone = 0;
    }

    NiNode_CopyMembers(source, clone, kCloning);
    clone->m_kModelPlane = source->m_kModelPlane;

    saved.restore();
    return clone;
}
}   // namespace ns_NiBSPNode_CreateClone

// @f4 0x141bd06f0  gamebryo/corelibs/nimain/NiBSPNode.cpp:87
namespace ns_NiBSPNode_CopyMembers {
struct NiBSPNode;
struct Arg1;

struct NiBSPNode
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int m_kModelPlane_m_fConstant;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void NiNode_CopyMembers();

void NiBSPNode::CopyMembers(Arg1* pDest)
{
	NiNode_CopyMembers();
	pDest->u140 = u140;
	pDest->u144 = u144;
	pDest->u148 = u148;
	unsigned int u14c2 = m_kModelPlane_m_fConstant;
	pDest->u14c = u14c2;
}
}   // namespace ns_NiBSPNode_CopyMembers

// @f4 0x141bd0750  gamebryo/corelibs/nimain/NiBSPNode.cpp:100
namespace ns_NiBSPNode_LoadBinary {
struct Arg;


// An object with a member at +0x140.  src: reasoned name
struct NiBSPNode {
    char unknown000[0x140];
    NiPlane m_kModelPlane;

    void NiBSPNode_LoadBinary(Arg* arg);
};

void NiNode_LoadBinary(NiBSPNode* owner, Arg* arg);
void NiPlane_LoadBinary(NiPlane* member, Arg* arg);

// Lets the object and then its member handle the argument.
void NiBSPNode::NiBSPNode_LoadBinary(Arg* stream)
{
    NiNode_LoadBinary(this, stream);
    NiPlane_LoadBinary(&m_kModelPlane, stream);
}
}   // namespace ns_NiBSPNode_LoadBinary

// @f4 0x141bd0790  gamebryo/corelibs/nimain/NiBSPNode.cpp:106
void NiNode_LinkObject();

void NiBSPNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}

// @f4 0x141bd07a0  gamebryo/corelibs/nimain/NiBSPNode.cpp:111
void NiNode_RegisterStreamables();

void NiBSPNode_RegisterStreamables(void)
{
    NiNode_RegisterStreamables();
    return;
}

// @f4 0x141bd07b0  gamebryo/corelibs/nimain/NiBSPNode.cpp:116
namespace ns_NiBSPNode_SaveBinary {
struct Arg;


// An object with a member at +0x140.  src: reasoned name
struct NiBSPNode {
    char unknown000[0x140];
    NiPlane m_kModelPlane;

    void NiBSPNode_SaveBinary(Arg* arg);
};

void NiNode_SaveBinary(NiBSPNode* owner, Arg* arg);
void NiPlane_SaveBinary(NiPlane* member, Arg* arg);

// Lets the object and then its member handle the argument.
void NiBSPNode::NiBSPNode_SaveBinary(Arg* stream)
{
    NiNode_SaveBinary(this, stream);
    NiPlane_SaveBinary(&m_kModelPlane, stream);
}
}   // namespace ns_NiBSPNode_SaveBinary

// @f4 0x141bd0a80  gamebryo/corelibs/nimain/NiBSPNode.cpp:46
void NiAVObject_UpdateWorldData(void*);
void NiBSPNode_UpdateWorldPlane(void*);

void NiBSPNode_UpdateWorldData(void* apArg1)
{
    NiAVObject_UpdateWorldData(apArg1);
    NiBSPNode_UpdateWorldPlane(apArg1);
}

// @f4 0x141bd0ab0  gamebryo/corelibs/nimain/NiBSPNode.cpp:26
namespace ns_NiBSPNode_UpdateWorldPlane {
// Reference: FNV nibspnode.cpp; target uses scalar float precision.
struct NiMatrix3 {float x,y,z;NiMatrix3(){}NiMatrix3& operator=(const NiMatrix3& v){x=v.x;y=v.y;z=v.z;return *this;}NiMatrix3(float a,float b,float c):x(a),y(b),z(c){}float Dot(const NiMatrix3& b)const{return x*b.x+y*b.y+z*b.z;}};
struct PlaneValue {NiMatrix3 normal;float constant;PlaneValue(){}PlaneValue(const NiMatrix3& n,float c):normal(n),constant(c){}};
struct NiTransform {NiMatrix3 a;float padA;NiMatrix3 b;float padB;NiMatrix3 c;float padC;NiMatrix3 operator*(const NiMatrix3& v)const{return NiMatrix3(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct NiBSPNode {
unsigned int field0;
unsigned int field4;
unsigned int m_uiRefCount;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int m_kLocal_m_Translate_x;
unsigned int m_kLocal_m_Translate_y;
unsigned int m_kLocal_m_Translate_z;
unsigned int m_kLocal_m_fScale;
NiTransform m_kWorld;NiMatrix3 translation;float scale;
unsigned int m_kWorldBound_m_kCenter_x;
unsigned int m_kWorldBound_m_kCenter_y;
unsigned int m_kWorldBound_m_kCenter_z;
unsigned int m_kWorldBound_m_fRadius;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int m_kPreviousWorld_m_Translate_x;
unsigned int m_kPreviousWorld_m_Translate_y;
unsigned int m_kPreviousWorld_m_Translate_z;
unsigned int m_kPreviousWorld_m_fScale;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int fFadeAmount;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int DirtyState;
unsigned int fMeshLODFadeAmount;
PlaneValue model,world;
 void NiBSPNode_UpdateWorldPlane();
};
void NiBSPNode::NiBSPNode_UpdateWorldPlane(){NiMatrix3 normal=m_kWorld*model.normal;float constant=translation.Dot(normal);world=PlaneValue(normal,constant+scale*model.constant);}
}   // namespace ns_NiBSPNode_UpdateWorldPlane

// @f4 0x141bd0bc0  gamebryo/corelibs/nimain/NiBSPNode.inl:18
namespace ns_NiBSPNode_ctor {
extern "C" void* NiBSPNode_vftable;
extern "C" void NiNode_ctor(void* self, uint32_t flags);
extern "C" void NiPlane_ctor(void* self);
extern "C" void NiTArray_SetSize_NiAVObject_NiTNewInterface(void* self, uint32_t value);

struct NiBSPNode {
    void* vtable;
    uint8_t unk08[0x118];
    uint8_t unk120[0x16];
    uint16_t m_kChildren_m_usGrowBy;
    uint8_t unk138[0x08];
    uint8_t unk140[0x10];
    uint8_t unk150[0x08];
};

extern "C" NiBSPNode* NiBSPNode_ctor(NiBSPNode* self)
{
    NiNode_ctor(self, 0);
    self->vtable = &NiBSPNode_vftable;
    NiPlane_ctor(&self->unk140);
    NiPlane_ctor(&self->unk150);
    NiTArray_SetSize_NiAVObject_NiTNewInterface(&self->unk120, 2);
    self->m_kChildren_m_usGrowBy = 0;
    return self;
}
}   // namespace ns_NiBSPNode_ctor

// @f4 0x141bd0ca0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiNode_dtor(void*, int);

void* NiBSPNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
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

// @f4 0x141bd0d00  gamebryo/corelibs/nimain/NiBSPNode.h:33
namespace ns_NiBSPNode_GetRTTI {
extern const NiRTTI NiBSPNode_ms_RTTI;

class NiBSPNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSPNode::GetRTTI() const
{
    return &NiBSPNode_ms_RTTI;
}
}   // namespace ns_NiBSPNode_GetRTTI

// @f4 0x141bd0d10  gamebryo/corelibs/nimain/NiPlane.inl:42
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141bd0d10(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// @f4 0x142aefe70  gamebryo/corelibs/nimain/NiBSPNode.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSPNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSPNode type by name.  src: STRING "NiBSPNode"
void init_NiBSPNode_ms_RTTI()
{
    NiRTTI_ctor(&NiBSPNode_ms_RTTI, "NiBSPNode", &NiNode_ms_RTTI);
}
