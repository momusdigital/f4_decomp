// Functions of Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a68d50  Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection.cpp:67
struct NamedEntry {
    NamedEntry(hkFinishLoadedObjectFlag f) : m_name(f) {}
    uint64_t m_id;          // 00
    hkStringPtr m_name;     // 08
};

// Havok type-info finishLoadedObject callback
void finishLoadedObjecthkaAnnotationTrackAnnotation(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) NamedEntry(f);
}

// @f4 0x141a68d80  Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection.cpp:120

// Havok type-info finishLoadedObject callback
void finishLoadedObjecthkaAnnotationTrack(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) hkStringPtr(f);
}
