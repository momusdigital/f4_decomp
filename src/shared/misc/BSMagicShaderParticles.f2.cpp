// Functions of shared/misc/BSMagicShaderParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "fields/BSMagicShaderParticles.h"
#include "fields/NiNode.h"

// @f4 0x1401cc790  shared/misc/BSMagicShaderParticles.cpp:156
extern uint8_t MSParticleRootName;
extern uint8_t BSXFlags_TagS;
void BSMagicShaderParticles_Update3D(uint8_t *, uint8_t *);
int64_t NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(uint8_t *, uint8_t *, uint8_t *);
uint8_t * NiObject_Clone(uint8_t *);
uint8_t NiObjectNET_SetName(uint64_t, uint64_t *);
inline bool bit_14(uint64_t f) { return (f >> 14) & 1; }

inline void set_bit37(uint64_t &f) { f |= 0x2000000000; }

inline uint8_t *name_of(uint8_t *owner) { return *(uint8_t **)(owner + 0x20); }

void BSMagicShaderParticles_Apply_NiNode(uint8_t *self,uint8_t *apNode,uint32_t auiBoneDepth)
{
    uint8_t *spParticlesRoot_m_pObject2;
    int64_t *spParticlesRoot_m_pObject3;
    int64_t v3;
    uint8_t *v4;
    uint64_t home_8;

    if (((self[0x10] != (uint8_t)0x0) && (self[0x11] == (uint8_t)0x0)) && (apNode != (uint8_t *)0x0)) {
        v3 = NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(apNode,&BSXFlags_TagS,(uint8_t *)(&home_8));
        *(uint32_t *)(v3 + 0x18) = *(uint32_t *)(v3 + 0x18) | 0x400;
        v4 = NiObject_Clone(name_of(*(uint8_t **)self));
        spParticlesRoot_m_pObject2 = *(uint8_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject;
        if (spParticlesRoot_m_pObject2 != v4) {
            if (v4 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 8));
            }
            *(uint8_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject = v4;
            if (spParticlesRoot_m_pObject2 != (uint8_t *)0x0) {
                v4 = spParticlesRoot_m_pObject2 + 8;
                if (_InterlockedDecrement((long *)&*v4) == 0) {
                    (*(void (**)(uint8_t *))(*(int64_t *)spParticlesRoot_m_pObject2 + 8))(spParticlesRoot_m_pObject2);
                }
            }
        }
        NiObjectNET_SetName(*(uint64_t *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject,(uint64_t *)(&MSParticleRootName));
        spParticlesRoot_m_pObject3 = *(int64_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject;
        if (bit_14(*(uint64_t *)(spParticlesRoot_m_pObject3 + 0x21))) {
            v3 = (*(int64_t (**)(int64_t *))(*spParticlesRoot_m_pObject3 + 0x30))(spParticlesRoot_m_pObject3);
            if (v3 != 0) {
                *(uint32_t *)(v3 + 0x1b4) = 0x3f800000;
                *(uint32_t *)(v3 + 0x1a4) = 0x3f800000;
                *(uint32_t *)(v3 + 0x1a0) = 0x3f800000;
                set_bit37(*(uint64_t *)(v3 + 0x108));
            }
        }
        BSMagicShaderParticles_Update3D(self,apNode);
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)apNode + 0x1d0))(apNode,*(uint64_t *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject,true);
        *(float *)(*(int64_t *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject + 0x6c) = fabsf(1.0f / ((fields::NiNode *)apNode)->m_kLocal_m_fScale);
        self[0x11] = (uint8_t)0x1;
    }
    return;
}
