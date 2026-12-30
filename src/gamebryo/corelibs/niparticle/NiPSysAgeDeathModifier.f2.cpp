// Functions of gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>
#include "NiPoint3.h"
#include "shared/NiColorA.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c6a2d0  gamebryo/corelibs/niparticle/NiPSysAgeDeathModifier.cpp:44


// src: PC_PDB_2019 (class and member names).  Reasoned: RemoveParticle is virtual slot 42.
class NiPSysData {
public:
    virtual ~NiPSysData();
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
    virtual void RemoveParticle(unsigned short usParticle);   // slot 42

    unsigned short GetNumParticles() const { return m_usActiveVertices; }
    NiParticleInfo* GetParticleInfo() const { return m_pkParticleInfo; }

    uint8_t unk08[0x14 - 0x08];
    unsigned short m_usActiveVertices;
    uint8_t unk16[0x90 - 0x16];
    NiParticleInfo* m_pkParticleInfo;
};

// src: PC_PDB_2019 (class and member names).  Reasoned: SpawnParticles is virtual slot 45.
class NiPSysSpawnModifier {
public:
    virtual ~NiPSysSpawnModifier();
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
    virtual void SpawnParticles(float fCurrentTime, float fTargetTime, unsigned short usOldIndex,
                                NiParticleSystem* pkTarget, NiPoint3* apVerts, NiColorA* apColors);   // slot 45
};

// src: PC_PDB_2019 (class and member names)
class NiPSysAgeDeathModifier {
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3* apNormals, NiColorA* apColors);

    uint8_t unk08[0x20 - 0x08];
    NiParticleSystem* m_pkTarget;
    uint8_t unk28[0x30 - 0x28];
    bool m_bSpawnOnDeath;
    NiPSysSpawnModifier* m_pkSpawnModifier;
};

// src: PC_PDB_2019 0x141c6a2d0
bool NiPSysAgeDeathModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA* apColors)
{
    if (m_bSpawnOnDeath && m_pkSpawnModifier) {
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--) {
            const unsigned short usIndex = us - 1;
            NiParticleInfo* pkInfo = &pkData->GetParticleInfo()[usIndex];
            const float fAge = pkInfo->m_fAge + (fTime - pkInfo->m_fLastUpdate);
            pkInfo->m_fAge = fAge;
            if (fAge > pkInfo->m_fLifeSpan) {
                m_pkSpawnModifier->SpawnParticles(fTime, fTime + pkInfo->m_fLifeSpan - fAge, usIndex, m_pkTarget,
                                                  apVerts, apColors);
                pkData->RemoveParticle(usIndex);
            }
        }
    } else {
        for (unsigned short us = pkData->GetNumParticles(); us > 0; us--) {
            const unsigned short usIndex = us - 1;
            NiParticleInfo* pkInfo = &pkData->GetParticleInfo()[usIndex];
            float fDelta = fTime - pkInfo->m_fLastUpdate;
            if (fDelta < 0.0f) {
                fDelta = 0.0f;
            }
            const float fAge = pkInfo->m_fAge + fDelta;
            pkInfo->m_fAge = fAge;
            if (fAge > pkInfo->m_fLifeSpan) {
                pkData->RemoveParticle(usIndex);
            }
        }
    }
    return true;
}

// @f4 0x142af2f30  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysAgeDeathModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysAgeDeathModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysAgeDeathModifier = result;
}

// @f4 0x142af2f50  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysAgeDeathModifier;

void init_ISQRT_FACTOR_NiPSysAgeDeathModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysAgeDeathModifier = result;
}
