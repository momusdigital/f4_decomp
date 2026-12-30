// Functions of Havok/animation/animation/animation/hkaAnnotationTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141a84410  Havok/animation/animation/animation/hkaAnnotationTrack.cpp:13
struct hkaAnnotationTrack;

struct hkaAnnotationTrack
{
    uint8_t pad0[0x8];
    void* m_annotations_m_data; // +0x8
    int m_annotations_m_size; // +0x10
    unsigned int m_annotations_m_capacityAndFlags; // +0x14
};

void hkStringPtr_ctor(void*);

void* hkaAnnotationTrack_ctor(hkaAnnotationTrack* apArg1)
{
    hkStringPtr_ctor(apArg1);
    apArg1->m_annotations_m_data = 0;
    apArg1->m_annotations_m_size = 0;
    apArg1->m_annotations_m_capacityAndFlags = 0x80000000;
    return apArg1;
}
