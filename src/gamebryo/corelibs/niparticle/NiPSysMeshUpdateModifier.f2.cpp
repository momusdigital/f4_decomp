// Functions of gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>
#include "shared/NiColorA.h"
#include "types/NiCamera.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c65940  gamebryo/corelibs/niparticle/NiPSysMeshUpdateModifier.cpp:41
namespace ns_NiPSysMeshUpdateModifier_Update {

// src: PC_PDB_2019 (class and member names)
class NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3& operator=(const NiMatrix3& kMat)
    {
        for (int i = 0; i < 3; i++) {
            m_pEntry[i][0] = kMat.m_pEntry[i][0];
            m_pEntry[i][1] = kMat.m_pEntry[i][1];
            m_pEntry[i][2] = kMat.m_pEntry[i][2];
            m_pEntry[i][3] = kMat.m_pEntry[i][3];
        }
        return *this;
    }
    void MakeRotation(float fAngle, float fX, float fY, float fZ);
    void MakeRotation(float fAngle, const NiPoint3& kAxis) { MakeRotation(fAngle, kAxis.x, kAxis.y, kAxis.z); }

    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (class and member names)
class NiUpdateData {
public:
    explicit NiUpdateData(float fTime) : fTime(fTime), pCamera(nullptr), Flags(1), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PC_PDB_2019 (class name).  Reasoned: UpdateDownwardPass is virtual slot 48.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void UpdateDownwardPass(NiUpdateData& kData, unsigned int uFlags);   // slot 48

    void SetRotate(const NiMatrix3& kRot) { m_kLocalRotate = kRot; }
    void SetTranslate(const NiPoint3& kTranslate) { m_kLocalTranslate = kTranslate; }
    void SetScale(float fScale) { m_fLocalScale = fScale; }

    uint8_t unk08[0x30 - 0x08];
    NiMatrix3 m_kLocalRotate;
    NiPoint3 m_kLocalTranslate;
    float m_fLocalScale;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pkChildren[uiIndex].m_pObject; }

    uint8_t unk70[0x128 - 0x70];
    NiPointer<NiAVObject>* m_pkChildren;
};


// src: PC_PDB_2019 (class and member names)
class NiPSysData {
public:
    unsigned short GetNumParticles() const { return m_usActiveVertices; }

    uint8_t unk00[0x14];
    unsigned short m_usActiveVertices;
    uint8_t unk16[0x48 - 0x16];
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    uint8_t unk68[0x90 - 0x68];
    NiParticleInfo* m_pkParticleInfo;
    uint8_t unk98[0xb0 - 0x98];
};

// src: PC_PDB_2019 (class name)
class NiMeshPSysData : public NiPSysData {
public:
    NiPointer<NiNode> m_spParticleMeshes;
};

// src: PC_PDB_2019 (class and member names)
class NiPSysMeshUpdateModifier {
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);
};

// src: PC_PDB_2019 0x141c65940
bool NiPSysMeshUpdateModifier::Update(float, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    NiMeshPSysData* pkMeshData = static_cast<NiMeshPSysData*>(pkData);
    float* pfRotationAngles = pkData->m_pfRotationAngles;
    NiPoint3* pkRotationAxes = pkData->m_pkRotationAxes;
    for (unsigned short us = 0; us < pkData->GetNumParticles(); us++) {
        NiAVObject* pkMesh = pkMeshData->m_spParticleMeshes->GetAt(us);
        NiParticleInfo* pkInfo = &pkData->m_pkParticleInfo[us];
        pkMesh->SetTranslate(apVerts[us]);
        if (pfRotationAngles && pkRotationAxes) {
            NiMatrix3 kRotate;
            const NiPoint3 kAxis = pkRotationAxes[us];
            kRotate.MakeRotation(pfRotationAngles[us], kAxis);
            pkMesh->SetRotate(kRotate);
        }
        pkMesh->SetScale(fabsf(pkData->m_pfRadii[us] * pkData->m_pfSizes[us]));
        NiUpdateData UpdateData(pkInfo->m_fAge);
        pkMesh->UpdateDownwardPass(UpdateData, 0);
    }
    return true;
}
}   // namespace ns_NiPSysMeshUpdateModifier_Update

// @f4 0x142af2c20  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysMeshUpdateModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysMeshUpdateModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysMeshUpdateModifier = result;
}

// @f4 0x142af2c40  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysMeshUpdateModifier;

void init_ISQRT_FACTOR_NiPSysMeshUpdateModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysMeshUpdateModifier = result;
}
