// Functions of Havok/behavior/behavior/generator/docking/hkbDockingGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/hkbDockingGenerator.h"
#include "types/hkbClipGenerator.h"
#include "types/hkbNode.h"
#include "types/hkbBehaviorGraph.h"

// @f4 0x141ecfa50  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:85
extern float HK_INTERVAL_UNINITALIZED;
extern void hkbDockingGenerator_intializeDockingInterval(void);

void hkbDockingGenerator_update(int64_t self,uint64_t context,float timestep)
{
  if ((*(char *)&((fields::hkbDockingGenerator *)self)->m_blendType_m_storage == '\0') &&
     ((HK_INTERVAL_UNINITALIZED == ((fields::hkbDockingGenerator *)self)->m_intervalStartLocalTime || (HK_INTERVAL_UNINITALIZED == ((fields::hkbDockingGenerator *)self)->m_intervalEndLocalTime))
     )) {
    hkbDockingGenerator_intializeDockingInterval();
  }
  ((fields::hkbDockingGenerator *)self)->m_previousLocalTime = ((fields::hkbDockingGenerator *)self)->m_localTime;
  ((fields::hkbDockingGenerator *)self)->m_localTime = ((fields::hkbDockingGenerator *)self)->m_localTime + timestep;
  return;
}

// @f4 0x141ed0150  Havok/behavior/behavior/generator/docking/hkbDockingGenerator.cpp:222
namespace ns_hkbDockingGenerator_intializeDockingInterval {
class hkbContext;
class hkbDockingGenerator;
class hkbDockingGenerator {
protected:
    void intializeDockingInterval(hkbContext const & context);
    hkbClipGenerator * findFirstLeafWardClip(hkbContext const &, hkbNode *) const;
};

extern float HK_INTERVAL_INVALID;

// src: PC_PDB_2019 0x141ed0150
void hkbDockingGenerator::intializeDockingInterval(hkbContext const & context)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    int64_t v1;
    int64_t v2;
    uint8_t *this_00;
    uint8_t *v3;
    int64_t index2;
    uint8_t *this_01;
    int index;
    float v6;
    float v7;

    *(float *)(self + 0xd0) = HK_INTERVAL_INVALID;
    *(float *)(self + 0xd4) = HK_INTERVAL_INVALID;
    if (!((*(int *)(self + 0xc0) == -1) || (*(int *)(self + 0xc4) == -1))) {
        this_00 = ((uint8_t *)(((hkbDockingGenerator *)(self))->findFirstLeafWardClip(*(hkbContext const *)(a1), (hkbNode *)(*(uint8_t **)(self + 0xb8)))));
        if ((this_00 != (uint8_t *)0x0) && (v1 = *(int64_t *)(this_00 + 0x98), v1 != 0)) {
            v6 = ((hkbClipGenerator *)(this_00))->getDurationLocalTime();
            index = 0;
            if (0 < *(int *)(v1 + 0x18)) {
                index2 = 0;
                do {
                    v2 = *(int64_t *)(v1 + 0x10);
                    if (*(int *)(v2 + 8 + index2) == *(int *)(self + 0xc0)) {
                        if (*(char *)(v2 + 0x19 + index2) != '\0') {
                            v7 = *(float *)(v2 + index2);
                        }
                        else {
                            if (*(char *)(v2 + 0x18 + index2) != '\0') {
                                v7 = v6 + *(float *)(v2 + index2);
                            }
                            else {
                                v7 = *(float *)(v2 + index2);
                            }
                            if (!(0.0f <= v7)) {
                                v7 = 0.0f;
                            }
                            if (v7 > v6) {
                                v7 = v6;
                            }
                        }
                        *(float *)(self + 0xd0) = v7;
                        if (0.0f < *(float *)(self + 0xd4)) break;
                    }
                    v2 = *(int64_t *)(v1 + 0x10);
                    if (*(int *)(v2 + 8 + index2) == *(int *)(self + 0xc4)) {
                        if (*(char *)(v2 + 0x19 + index2) != '\0') {
                            v7 = *(float *)(v2 + index2);
                        }
                        else {
                            if (*(char *)(v2 + 0x18 + index2) != '\0') {
                                v7 = v6 + *(float *)(v2 + index2);
                            }
                            else {
                                v7 = *(float *)(v2 + index2);
                            }
                            if (!(0.0f <= v7)) {
                                v7 = 0.0f;
                            }
                            if (v7 > v6) {
                                v7 = v6;
                            }
                        }
                        *(float *)(self + 0xd4) = v7;
                        if (0.0f < *(float *)(self + 0xd0)) break;
                    }
                    index = index + 1;
                    index2 = index2 + 0x20;
                } while (index < *(int *)(v1 + 0x18));
            }
            if ((HK_INTERVAL_INVALID == *(float *)(self + 0xd0)) || (HK_INTERVAL_INVALID == *(float *)(self + 0xd4))) {
                *(float *)(self + 0xd0) = HK_INTERVAL_INVALID;
                *(float *)(self + 0xd4) = HK_INTERVAL_INVALID;
            }
        }
    }
    else {
        this_01 = *(uint8_t **)(a1 + 8);
        if (this_01 == (uint8_t *)0x0) {
            this_01 = *(uint8_t **)(*(int64_t *)a1 + 0x80);
        }
        v3 = ((uint8_t *)(((hkbBehaviorGraph *)(this_01))->getNodeClone((hkbNode *)(*(uint8_t **)(self + 0xb8)))));
        v1 = *(int64_t *)(v3 + 0x78);
        if (*(float *)(v1 + 0x80) != 0.0f) {
            *(uint32_t *)(self + 0xd0) = 0;
            *(uint32_t *)(self + 0xd4) = *(uint32_t *)(v1 + 0x80);
            return;
        }
    }
    return;
}
}   // namespace ns_hkbDockingGenerator_intializeDockingInterval
