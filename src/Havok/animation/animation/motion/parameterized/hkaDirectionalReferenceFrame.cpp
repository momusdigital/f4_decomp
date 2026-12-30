// Functions of Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141f9f7b0  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.cpp:33
namespace ns_hkaDirectionalReferenceFrame_ctor_hkFinishLoadedObjectFlag {
struct hkaDirectionalReferenceFrame;

struct hkaDirectionalReferenceFrame
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkaDirectionalReferenceFrame_vftable[];

hkaDirectionalReferenceFrame* hkaDirectionalReferenceFrame_ctor(hkaDirectionalReferenceFrame* apArg1)
{
    apArg1->m10 = 2;
    apArg1->m0 = hkaDirectionalReferenceFrame_vftable;
    return apArg1;
}
}   // namespace ns_hkaDirectionalReferenceFrame_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f9f7d0  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.cpp:37
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaDirectionalReferenceFrame_getParameters {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
  hkVector4f m_up, m_forward;
  float m_duration;
  hkArray<hkVector4f> m_referenceFrameSamples;
};
class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame {
public:
  virtual void getParameters(hkVector4f &) const = 0;
};
class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame {
public:
  virtual void getParameters(hkVector4f &) const;
  hkVector4f m_movementDir;
};

// src: PC_PDB_2019 0x141f9f7d0
void hkaDirectionalReferenceFrame::getParameters(
    hkVector4f &outParamVec) const {
  hkSimdFloat32 duration;
  duration.setFromFloat(getDuration());
  hkSimdFloat32 speed = m_movementDir.length<3>() * duration.reciprocal();
  hkSimdFloat32 dirAngle;
  if (speed.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
    hkVector4f direction;
    direction.load<4, HK_IO_SIMD_ALIGNED>(&m_movementDir(0));
    direction.normalize<3>();
    hkQuaternionf restQuat, rotQuat;
    hkQuaternionfUtil::_computeShortestRotation(m_forward, direction, rotQuat);
    rotQuat.decomposeRestAxis(m_up, restQuat, dirAngle);
  } else
    dirAngle.setZero();
  const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  outParamVec.set(dirAngle, speed, zero, zero);
}
}   // namespace ns_hkaDirectionalReferenceFrame_getParameters
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9fb00  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.cpp:64
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PC_PDB_2019 0x141f9fb00
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Motion/Parameterized/hkaDirectionalReferenceFrame.h
// (declaration only; the SDK has no body). Length via hkVector4f::length3 from the shared prelude.
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaAnimation (release), used for logic only.

class hkaParameterizedReferenceFrame
{
public:
    virtual ~hkaParameterizedReferenceFrame();
    virtual hkReal getDistanceCovered() const = 0;

protected:
    unsigned char m_base[88];
};

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    virtual hkReal getDistanceCovered() const;

public:
    hkVector4f m_movementDir;
};

hkReal hkaDirectionalReferenceFrame::getDistanceCovered() const
{
    hkSimdFloat32 l = m_movementDir.length3();
    return _mm_cvtss_f32(_mm_add_ps(l.m_real, g_vectorfConstants[HK_QUADREAL_1]));
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f9fb60
namespace ns_hkaDirectionalReferenceFrame_dtor {
struct hkaDirectionalReferenceFrame;
struct hkMemoryAllocator;

class hkVector4f;
struct hkaDirectionalReferenceFrame
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    hkVector4f* m_referenceFrameSamples_m_data; // +0x48
    int m_referenceFrameSamples_m_size; // +0x50
    int m_referenceFrameSamples_m_capacityAndFlags; // +0x54
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkaParameterizedReferenceFrame_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkaDirectionalReferenceFrame_dtor(hkaDirectionalReferenceFrame* apArg1)
{
    apArg1->m0 = hkaParameterizedReferenceFrame_vftable;
    int value = (&apArg1->m_referenceFrameSamples_m_capacityAndFlags)[0];
    apArg1->m_referenceFrameSamples_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_referenceFrameSamples_m_data, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m_referenceFrameSamples_m_data = 0;
    apArg1->m_referenceFrameSamples_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkaDirectionalReferenceFrame_dtor

// @f4 0x141f9fbd0  Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaDirectionalReferenceFrame_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
