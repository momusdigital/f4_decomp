#include "hkPlanarPrelude.h"
#include "havok_base.h"

struct __declspec(align(16)) Echo { float m_timeSinceLastEcho, m_weight, m_dwdt; int m_pad; };
namespace hkTrait { template<> struct IsPodType<Echo> : public TypeIsPod {}; }
class hkbClipGeneratorInternalState : public hkReferencedObject {
public:
    hkQsTransformf m_extractedMotion;
    hkArray<Echo> m_echos;
    float m_localTime, m_time, m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd, m_ignoreStartTime, m_pingPongBackward;
};
class hkbClipGenerator : public hkReferencedObject {
public:
    char m_pad[0x100 - sizeof(hkReferencedObject)];
    hkQsTransformf m_extractedMotion;
    hkArray<Echo> m_echos;
    float m_localTime, m_time, m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd, m_ignoreStartTime, m_pingPongBackward;
    virtual void setInternalState(const hkReferencedObject &internalStateIn);
};

// src: PC_PDB_2019 0x1419ac450
void hkbClipGenerator::setInternalState(const hkReferencedObject &internalStateIn) {
    const hkbClipGeneratorInternalState &state = static_cast<const hkbClipGeneratorInternalState &>(internalStateIn);
    m_extractedMotion = state.m_extractedMotion;
    m_echos = state.m_echos;
    m_localTime = state.m_localTime;
    m_time = state.m_time;
    m_previousUserControlledTimeFraction = state.m_previousUserControlledTimeFraction;
    m_bufferSize = state.m_bufferSize;
    m_atEnd = state.m_atEnd;
    m_ignoreStartTime = state.m_ignoreStartTime;
    m_pingPongBackward = state.m_pingPongBackward;
}
