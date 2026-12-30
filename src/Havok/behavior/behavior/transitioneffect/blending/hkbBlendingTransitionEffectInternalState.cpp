// Functions of Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141f50db0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.cpp:16
namespace ns_hkbBlendingTransitionEffect_createInternalState {
class hkbBlendingTransitionEffectInternalState : public hkReferencedObject
{
public:
    hkbBlendingTransitionEffectInternalState() {}
    virtual ~hkbBlendingTransitionEffectInternalState() {}

    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;
    float m_timeRemaining;
    float m_timeInTransition;
    signed char m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
    uint32_t m_pad8c;
};

class hkbBlendingTransitionEffect
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141f50db0
hkReferencedObject* hkbBlendingTransitionEffect::createInternalState()
{
    return new hkbBlendingTransitionEffectInternalState();
}
}   // namespace ns_hkbBlendingTransitionEffect_createInternalState

// @f4 0x141f50e10  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.cpp:21
namespace ns_hkbBlendingTransitionEffect_getInternalState {


struct AllocatorVtable
{
    void* m_reserved0;
    void* m_reserved1;
    void* m_reserved2;
    void* (*bufAlloc)(void* allocator, int* sizeInOut);
    void (*bufFree)(void* allocator, void* address, int sizeInBytes);
};

struct hkContainerHeapAllocator
{
    AllocatorVtable* m_vtable;
};

extern "C" hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkbBlendingTransitionEffect
{
    char m_base[0xc0];
    __m128 m_vectors[6];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition;
    int m_poseSize;
    int m_poseCapacityAndFlags;
    float m_timeRemaining;
    float m_timeInTransition;
    char m_toGeneratorSelfTranstitionMode;
    char m_initializeCharacterPose;
    char m_alignThisFrame;
    char m_alignmentFinished;
};

struct hkbBlendingTransitionEffectInternalState : hkReferencedObject
{
    __m128 m_vectors[6];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition;
    int m_poseSize;
    int m_poseCapacityAndFlags;
    float m_timeRemaining;
    float m_timeInTransition;
    char m_toGeneratorSelfTranstitionMode;
    char m_initializeCharacterPose;
    char m_alignThisFrame;
    char m_alignmentFinished;
};

// hkbBlendingTransitionEffect::getInternalState  // src: PC_PDB_2019 0x141f50e10
void hkbBlendingTransitionEffect_getInternalState(const hkbBlendingTransitionEffect* thisPtr,
                   hkReferencedObject& internalStateOut)
{
    hkbBlendingTransitionEffectInternalState& out =
        static_cast<hkbBlendingTransitionEffectInternalState&>(internalStateOut);

    for (int i = 0; i < 6; ++i)
        out.m_vectors[i] = thisPtr->m_vectors[i];

    int capacityAndFlags = out.m_poseCapacityAndFlags;
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < thisPtr->m_poseSize)
    {
        if (capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.m_vtable->bufFree(&hkContainerHeapAllocator_s_alloc,
                                             out.m_characterPoseAtBeginningOfTransition,
                                             capacity * 48);
        int byteSize = thisPtr->m_poseSize * 48;
        out.m_characterPoseAtBeginningOfTransition =
            (hkQsTransformf*)hkContainerHeapAllocator_s_alloc.m_vtable->bufAlloc(&hkContainerHeapAllocator_s_alloc, &byteSize);
        out.m_poseCapacityAndFlags = byteSize / 48;
    }

    int count = thisPtr->m_poseSize;
    out.m_poseSize = count;
    hkQsTransformf* destination = out.m_characterPoseAtBeginningOfTransition;
    hkQsTransformf* source = thisPtr->m_characterPoseAtBeginningOfTransition;
    __int64 remaining = count;
    __int64 index = 0;
    if (count > 0)
    {
        do
        {
            destination[index].m_translation = source[index].m_translation;
            destination[index].m_rotation = source[index].m_rotation;
            destination[index].m_scale = source[index].m_scale;
            ++index;
        }
        while (--remaining);
    }

    out.m_timeRemaining = thisPtr->m_timeRemaining;
    out.m_timeInTransition = thisPtr->m_timeInTransition;
    out.m_toGeneratorSelfTranstitionMode = thisPtr->m_toGeneratorSelfTranstitionMode;
    out.m_initializeCharacterPose = thisPtr->m_initializeCharacterPose;
    out.m_alignThisFrame = thisPtr->m_alignThisFrame;
    out.m_alignmentFinished = thisPtr->m_alignmentFinished;
}
}   // namespace ns_hkbBlendingTransitionEffect_getInternalState

// @f4 0x141f50f90  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.cpp:40
struct hkbBlendingTransitionEffectInternalState {
  char m_head[0x10];
  hkVector4f m_fromPos;
  hkQuaternionf m_fromRot;
  hkVector4f m_toPos;
  hkQuaternionf m_toRot;
  hkVector4f m_lastPos;
  hkQuaternionf m_lastRot;
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
  hkBool m_alignThisFrame;
  hkBool m_alignmentFinished;
};

class hkbBlendingTransitionEffect {
public:
  void setInternalState(const hkbBlendingTransitionEffectInternalState &state);
  char m_pad[0xc0];
  hkVector4f m_fromPos;
  hkQuaternionf m_fromRot;
  hkVector4f m_toPos;
  hkQuaternionf m_toRot;
  hkVector4f m_lastPos;
  hkQuaternionf m_lastRot;
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
  hkBool m_alignThisFrame;
  hkBool m_alignmentFinished;
};

// src: PC_PDB_2019 0x141f50f90
void hkbBlendingTransitionEffect::setInternalState(
    const hkbBlendingTransitionEffectInternalState &state) {
  m_fromPos = state.m_fromPos;
  m_fromRot = state.m_fromRot;
  m_toPos = state.m_toPos;
  m_toRot = state.m_toRot;
  m_lastPos = state.m_lastPos;
  m_lastRot = state.m_lastRot;
  m_characterPoseAtBeginningOfTransition = state.m_characterPoseAtBeginningOfTransition;
  m_timeRemaining = state.m_timeRemaining;
  m_timeInTransition = state.m_timeInTransition;
  m_applySelfTransition = state.m_applySelfTransition;
  m_initializeCharacterPose = state.m_initializeCharacterPose;
  m_alignThisFrame = state.m_alignThisFrame;
  m_alignmentFinished = state.m_alignmentFinished;
}

// @f4 0x141f51130  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.h:24
namespace ns_hkbBlendingTransitionEffectInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBlendingTransitionEffectInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_operator_new
