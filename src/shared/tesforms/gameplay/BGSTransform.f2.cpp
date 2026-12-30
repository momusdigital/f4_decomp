// Functions of shared/tesforms/gameplay/BGSTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "types/NiCamera.h"

// @f4 0x1402e0c80  shared/tesforms/gameplay/BGSTransform.cpp:73
namespace ns_BGSTransform_ApplyTo3D {
// addr: 0x1402e0c80
// src: public symbol name, PC_PDB_2019 0x1402e0c80


struct NiPoint4
{
    NiPoint4& operator=(const NiPoint4& p) { x = p.x; y = p.y; z = p.z; w = p.w; return *this; }
    float x, y, z, w;
};

struct LocalNiMatrix3 {};

class NiMatrix3 : LocalNiMatrix3
{
public:
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    NiMatrix3& operator=(const NiMatrix3& mat)
    {
        for (int i = 0; i < 3; i++) m_pEntry[i] = mat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiUpdateData
{
    float fTime;
    NiCamera* pCamera;
    void* pFlags;
    unsigned int uiFlags;
};

class LocalNiAVObject
{
public:
    char pad00[0x30];
    NiTransform m_kLocal;
};

class NiAVObject : public LocalNiAVObject
{
public:
};

struct LocalBhkNPCollisionObject {};

class bhkNPCollisionObject : LocalBhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* ap3D, bool abReset);
};

class BGSTransform
{
public:
    char pad00[0x20];
    NiPoint3 kPosition;
    NiPoint3 kRotation;
    float fScale;
public:
    void ApplyTo3D(NiAVObject* ap3D);
};

void ProcessForwardableRequest(void* a, void* b);

void BGSTransform::ApplyTo3D(NiAVObject* ap3D)
{
    if (!ap3D) return;
    ap3D->m_kLocal.m_Translate = kPosition;
    NiMatrix3 rot;
    rot.FromEulerAnglesXYZ(kRotation.x, kRotation.y, kRotation.z);
    ap3D->m_kLocal.m_Rotate = rot;
    ap3D->m_kLocal.m_fScale = fabsf(fScale);
    bhkNPCollisionObject::ResetSim(ap3D, true);
    NiUpdateData UpdateData;
    UpdateData.pCamera = 0;
    UpdateData.pFlags = 0;
    UpdateData.uiFlags = 0;
    UpdateData.fTime = 0.0f;
    ProcessForwardableRequest(ap3D, &UpdateData);
}
}   // namespace ns_BGSTransform_ApplyTo3D
