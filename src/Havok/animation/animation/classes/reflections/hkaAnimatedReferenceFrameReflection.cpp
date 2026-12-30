// Functions of Havok/animation/animation/classes/reflections/hkaAnimatedReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7e90  Havok/animation/animation/classes/reflections/hkaAnimatedReferenceFrameReflection.cpp:73
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkaAnimatedReferenceFrameClass[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaAnimatedReferenceFrameEnums[];
extern unsigned char hkaAnimatedReferenceFrameClass_Members[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkaAnimatedReferenceFrameClass()
{
    hkClass_ctor(hkaAnimatedReferenceFrameClass, "hkaAnimatedReferenceFrame", hkReferencedObjectClass_2, 24,
                  0, 0, hkaAnimatedReferenceFrameEnums, 1, hkaAnimatedReferenceFrameClass_Members, 1, 0, 0, 0, 0);
}
