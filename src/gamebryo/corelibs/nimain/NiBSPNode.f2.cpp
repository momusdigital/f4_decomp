// Functions of gamebryo/corelibs/nimain/NiBSPNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include <math.h>

// @f4 0x141bd07f0  gamebryo/corelibs/nimain/NiBSPNode.cpp:122
// src: RTTI (.?AVNiBSPNode@@); compared fields from this function
class NiBSPNode {
public:
    virtual ~NiBSPNode();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5C;
    uint32_t m_kLocal_m_Translate_x;
    uint32_t m_kLocal_m_Translate_y;
    uint32_t m_kLocal_m_Translate_z;
    uint32_t m_kLocal_m_fScale;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7C;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8C;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9C;
    uint32_t m_kWorld_m_Translate_x;
    uint32_t m_kWorld_m_Translate_y;
    uint32_t m_kWorld_m_Translate_z;
    uint32_t m_kWorld_m_fScale;
    uint32_t m_kWorldBound_m_kCenter_x;
    uint32_t m_kWorldBound_m_kCenter_y;
    uint32_t m_kWorldBound_m_kCenter_z;
    uint32_t m_kWorldBound_m_iRadiusAsInt;
    uint32_t unkC0;
    uint32_t unkC4;
    uint32_t unkC8;
    uint32_t unkCC;
    uint32_t unkD0;
    uint32_t unkD4;
    uint32_t unkD8;
    uint32_t unkDC;
    uint32_t unkE0;
    uint32_t unkE4;
    uint32_t unkE8;
    uint32_t unkEC;
    uint32_t m_kPreviousWorld_m_Translate_x;
    uint32_t m_kPreviousWorld_m_Translate_y;
    uint32_t m_kPreviousWorld_m_Translate_z;
    uint32_t m_kPreviousWorld_m_fScale;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10C;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t fFadeAmount;
    uint32_t unk11C;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12C;
    uint32_t unk130;
    uint32_t unk134;
    uint32_t DirtyState_Value;
    uint32_t fMeshLODFadeAmount;
    float value140;  // 140
    float value144;  // 144
    float value148;  // 148
    float value14C;  // 14C
};

bool NiNode_IsEqual(NiBSPNode* object, NiBSPNode* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBSPNode) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBSPNode* object, NiBSPNode* pObject)
{
    if (!NiNode_IsEqual(object, pObject)) {
        return false;
    }
    if (object->value140 != pObject->value140 ||
        object->value144 != pObject->value144 ||
        object->value148 != pObject->value148 ||
        object->value14C != pObject->value14C) {
        return false;
    }
    return true;
}

// @f4 0x141bd0960  gamebryo/corelibs/nimain/NiBSPNode.cpp:52
struct Vector{float x,y,z;};struct Plane{Vector normal;float distance;int Classify(const Vector& v)const{float d=normal.x*v.x+normal.y*v.y+normal.z*v.z-distance;int side;if(d<0)side=2;else side=d>0;return side;}};
struct Data{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;Vector second;unsigned field7c;void* p80;void* p88;void* p90;void* p98;Vector first;};struct NiCullingProcess{void* p0;void* p8;void* p10;Data* data;};struct Child{void NiAVObject_Cull(NiCullingProcess&);};struct Pair{Child* first;Child* second;};struct Object{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;Pair* children;void* p130;void* p138;void* p140;void* p148;Plane plane;void NiBSPNode_OnVisible(NiCullingProcess&);};void Object::NiBSPNode_OnVisible(NiCullingProcess& kCuller){Data* data=kCuller.data;int r=plane.Classify(data->first);if(r==0){Vector v;v.x=data->second.x;v.y=data->second.y;v.z=data->second.z;r=plane.Classify(v);}Pair* p=children;Child* a=p->first;Child* b=p->second;if(r==2){if(b)b->NiAVObject_Cull(kCuller);if(a)a->NiAVObject_Cull(kCuller);}else{if(a)a->NiAVObject_Cull(kCuller);if(b)b->NiAVObject_Cull(kCuller);}}

// @f4 0x141bd0d30  gamebryo/corelibs/nimain/NiPlane.inl:76
struct NiPlane
{
    NiPoint3 m_kNormal;
    float m_fConstant;

    // NiPlane::WhichSide  // src: PDB 1.10.155
    __int64 WhichSide(const NiPoint3& point);
};

__int64 NiPlane::WhichSide(const NiPoint3& kPoint)
{
    float side = (kPoint.y * m_kNormal.y + kPoint.x * m_kNormal.x)
               + kPoint.z * m_kNormal.z - m_fConstant;
    if (side < 0.0f)
        return 2;
    return side > 0.0f;
}

// @f4 0x142aefe90  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBSPNode;

void init_ISQRT_ADDITIVE_CONSTANT_NiBSPNode()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBSPNode = result;
}

// @f4 0x142aefeb0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBSPNode;

void init_ISQRT_FACTOR_NiBSPNode()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBSPNode = result;
}
