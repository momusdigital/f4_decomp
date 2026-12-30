// Functions of Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13b40  Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection.cpp:69
namespace ns_finishLoadedObjecthkaReferencePoseAnimation {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaReferencePoseAnimation_vftable;

void finishLoadedObjecthkaReferencePoseAnimation(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaReferencePoseAnimation_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaReferencePoseAnimation

// @f4 0x141e13b60  Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection.cpp:75
namespace ns_cleanupLoadedObjecthkaReferencePoseAnimation {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaReferencePoseAnimation;

struct hkaReferencePoseAnimation
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaReferencePoseAnimation(hkaReferencePoseAnimation* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaReferencePoseAnimation

// @f4 0x141e13b70  Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection.cpp:79
namespace ns_getVtablehkaReferencePoseAnimation {
extern unsigned char hkaReferencePoseAnimation_vftable[];

void* getVtablehkaReferencePoseAnimation()
{
    return hkaReferencePoseAnimation_vftable;
}
}   // namespace ns_getVtablehkaReferencePoseAnimation

// @f4 0x141e13b80  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.h:89
namespace ns_hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag {
struct hkaReferencePoseAnimation;

struct hkaReferencePoseAnimation
{
    void* m0; // +0x0
};

extern unsigned char hkaReferencePoseAnimation_vftable[];

hkaReferencePoseAnimation* hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag(hkaReferencePoseAnimation* apArg1)
{
    apArg1->m0 = hkaReferencePoseAnimation_vftable;
    return apArg1;
}
}   // namespace ns_hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13b90  Havok/animation/animation/animation/referencepose/hkaReferencePoseAnimation.h:20
// src: PC_PDB_2019 0x141e13b90
class hkaReferencePoseAnimation {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaReferencePoseAnimation::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b14600  Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection.cpp:59
extern unsigned char hkaReferencePoseAnimation_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaReferencePoseAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaReferencePoseAnimationClass()
{
    hkClass_ctor(hkaReferencePoseAnimationClass, "hkaReferencePoseAnimation", hkaAnimationClass, 64, 0, 0, 0, 0, hkaReferencePoseAnimation_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b14670  Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection.cpp:101
namespace ns_init_hkaReferencePoseAnimationTypeInfo {
extern const char* hkaReferencePoseAnimationTypeInfo;
extern const char* hkaReferencePoseAnimationTypeInfo_m_scopedName;
extern void* hkaReferencePoseAnimationTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaReferencePoseAnimationTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaReferencePoseAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaReferencePoseAnimationTypeInfo_m_size;
void* getVtablehkaReferencePoseAnimation();
void finishLoadedObjecthkaReferencePoseAnimation(void* apObject);
void cleanupLoadedObjecthkaReferencePoseAnimation(void* apObject);

void init_hkaReferencePoseAnimationTypeInfo()
{
	void* pType = getVtablehkaReferencePoseAnimation();
	hkaReferencePoseAnimationTypeInfo = "hkaReferencePoseAnimation";
	hkaReferencePoseAnimationTypeInfo_m_scopedName = "!hkaReferencePoseAnimation";
	hkaReferencePoseAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaReferencePoseAnimation;
	hkaReferencePoseAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaReferencePoseAnimation;
	hkaReferencePoseAnimationTypeInfo_m_vtable = pType;
	hkaReferencePoseAnimationTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkaReferencePoseAnimationTypeInfo
