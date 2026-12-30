// Functions of Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/DispatchObject.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ddf3a0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:107
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkaSplineCompressedAnimationTrackCompressionParams()
{
}

// @f4 0x141ddf3b0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:154
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkaSplineCompressedAnimationAnimationCompressionParams()
{
}

// @f4 0x141ddf3c0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:214
namespace ns_finishLoadedObjecthkaSplineCompressedAnimation {
extern void* hkaSplineCompressedAnimation_vftable[]; // ??_7hkaSplineCompressedAnimation@@6B@

// src: RTTI (hkaSplineCompressedAnimation, finished in place after loading)
struct LocalHkaSplineCompressedAnimation
{
    void** vtable;
};

void hkaSplineCompressedAnimation_handleEndian(LocalHkaSplineCompressedAnimation* animation, int32_t flag); // finishes the base

void finishLoadedObjecthkaSplineCompressedAnimation(LocalHkaSplineCompressedAnimation* p, int32_t finishing)
{
    if (p)
    {
        p->vtable = hkaSplineCompressedAnimation_vftable;
        if (finishing)
            hkaSplineCompressedAnimation_handleEndian(p, finishing);
    }
}
}   // namespace ns_finishLoadedObjecthkaSplineCompressedAnimation

// @f4 0x141ddf3e0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:220
namespace ns_cleanupLoadedObjecthkaSplineCompressedAnimation {
struct hkaSplineCompressedAnimation
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkaSplineCompressedAnimation();
};

// Calls virtual function 0 with 0.
void hkaSplineCompressedAnimation::cleanupLoadedObjecthkaSplineCompressedAnimation()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkaSplineCompressedAnimation

// @f4 0x141ddf3f0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:224
namespace ns_getVtablehkaSplineCompressedAnimation {
// src: reasoned name

extern unsigned char hkaSplineCompressedAnimation_vftable[];

void* getVtablehkaSplineCompressedAnimation()
{
    return hkaSplineCompressedAnimation_vftable;
}
}   // namespace ns_getVtablehkaSplineCompressedAnimation

// @f4 0x141ddf400  Havok/common/base/container/array/hkarray.h:327
void* hkArray_hkaAnnotationTrack_hkContainerHeapAllocator_ctor(void* value)
{
    return value;
}

// @f4 0x141ddf410  Havok/common/base/container/array/hkarray.h:291
struct ObjectView
{
    ObjectView* hkArrayBase_hkaAnnotationTrack_ctor();
};

ObjectView* ObjectView::hkArrayBase_hkaAnnotationTrack_ctor()
{
    return this;
}

// @f4 0x141ddf420  Havok/common/base/types/hkrefptr.inl:15
void* hkRefPtr_hkaAnimatedReferenceFrame_ctor(void* value)
{
    return value;
}

// @f4 0x141ddf430  Havok/animation/animation/animation/hkaAnimation.h:251
extern const char hkaAnimation_vftable[];

DispatchObject* hkaAnimation_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hkaAnimation_vftable;
    return self;
}

// @f4 0x141ddf440  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.h:190
namespace ns_hkaSplineCompressedAnimation_ctor_hkFinishLoadedObjectFlag {
uint64_t hkaSplineCompressedAnimation_handleEndian();

extern unsigned char hkaSplineCompressedAnimation_vftable[];

uint64_t hkaSplineCompressedAnimation_ctor(uint64_t self, uint64_t flag)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkaSplineCompressedAnimation_vftable);
    if (static_cast<uint32_t>(flag) == 0) {
        return self;
    }
    hkaSplineCompressedAnimation_handleEndian();
    return self;
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ddf480  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.h:28
namespace ns_hkaSplineCompressedAnimation_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaSplineCompressedAnimation_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaSplineCompressedAnimation_operator_delete

// @f4 0x141ddf4d0
namespace ns_hkaSplineCompressedAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSplineCompressedAnimation_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaSplineCompressedAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaSplineCompressedAnimation_scalar_deleting_dtor

// @f4 0x142af9380  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:144
extern unsigned char hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members[];
extern unsigned char hkaSplineCompressedAnimationAnimationCompressionParamsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaSplineCompressedAnimationAnimationCompressionParamsClass()
{
    hkClass_ctor(hkaSplineCompressedAnimationAnimationCompressionParamsClass, "hkaSplineCompressedAnimationAnimationCompressionParams", 0, 4, 0, 0, 0, 0, hkaSplineCompressedAnimation_AnimationCompressionParamsClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142af93e0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:204
extern char hkaSplineCompressedAnimationClass;
extern char hkaSplineCompressedAnimation_Members;
extern char hkaAnimationClass;

extern void hkClass_ctor(
    void*, const char*, void*, int,
    uint64_t, uint32_t, uint64_t, uint32_t,
    void*, uint32_t, uint64_t, uint64_t,
    uint32_t, uint32_t);

void init_hkaSplineCompressedAnimationClass()
{
    hkClass_ctor(
        &hkaSplineCompressedAnimationClass,
        "hkaSplineCompressedAnimation",
        &hkaAnimationClass,
        0xb0,
        0,
        0,
        0,
        0,
        &hkaSplineCompressedAnimation_Members,
        0xd,
        0,
        0,
        0,
        0);
}

// @f4 0x142af9450  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:97
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hkaSplineCompressedAnimationTrackCompressionParamsClass;
extern const HkClassEnum hkaSplineCompressedAnimationTrackCompressionParamsEnums[];
extern const HkClassMember hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkaSplineCompressedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(&hkaSplineCompressedAnimationTrackCompressionParamsClass, "hkaSplineCompressedAnimationTrackCompressionParams", 0, 0x1c,
                  0, 0, hkaSplineCompressedAnimationTrackCompressionParamsEnums, 2, hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members, 12, 0, 0, 0, 0);
}

// @f4 0x142af94c0  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:246
namespace ns_init_hkaSplineCompressedAnimationTypeInfo {
extern const char* hkaSplineCompressedAnimationTypeInfo;
extern const char* hkaSplineCompressedAnimationTypeInfo_m_scopedName;
extern void* hkaSplineCompressedAnimationTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaSplineCompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaSplineCompressedAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaSplineCompressedAnimationTypeInfo_m_size;
void* getVtablehkaSplineCompressedAnimation();
void finishLoadedObjecthkaSplineCompressedAnimation(void* apObject);
void cleanupLoadedObjecthkaSplineCompressedAnimation(void* apObject);

void init_hkaSplineCompressedAnimationTypeInfo()
{
	void* pType = getVtablehkaSplineCompressedAnimation();
	hkaSplineCompressedAnimationTypeInfo = "hkaSplineCompressedAnimation";
	hkaSplineCompressedAnimationTypeInfo_m_scopedName = "!hkaSplineCompressedAnimation";
	hkaSplineCompressedAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaSplineCompressedAnimation;
	hkaSplineCompressedAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaSplineCompressedAnimation;
	hkaSplineCompressedAnimationTypeInfo_m_vtable = pType;
	hkaSplineCompressedAnimationTypeInfo_m_size = 0xb0;
}
}   // namespace ns_init_hkaSplineCompressedAnimationTypeInfo

// @f4 0x142af9520  Havok/animation/animation/classes/reflections/hkaSplineCompressedAnimationReflection.cpp:78
extern void* hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
extern void* hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
extern void* hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_8_m_enum;
extern void* hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_9_m_enum;
extern void* hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_10_m_enum;
extern void* hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_11_m_enum;

void* init_hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members()
{
    hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_8_m_enum = hkaSplineCompressedAnimationTrackCompressionParamsRotationQuantizationEnum;
    hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_9_m_enum = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_10_m_enum = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    hkaSplineCompressedAnimation_TrackCompressionParamsClass_Members_11_m_enum = hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
    return hkaSplineCompressedAnimationTrackCompressionParamsScalarQuantizationEnum;
}
