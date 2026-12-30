// Functions of Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"

// @f4 0x141f42c70  Havok/behavior/utilities/modifier/alignbone/hkbAlignBoneModifier.cpp:46
namespace ns_hkbAlignBoneModifier_modify {
// src: PC_PDB_2019 0x141f42c70

extern "C" {
extern const float real_3f800000;
extern const float real_3b8efa35;
}


class __declspec(align(16)) hkQuaternionf {
public:
    float m_v[4];
    hkQuaternionf() {}
    void setSlerp(const hkQuaternionf& a, const hkQuaternionf& b, const hkSimdFloat32& t);
};



class hkbUtils {
public:
    static void alignLocalAxis(const hkQuaternionf& from, const hkQuaternionf& to,
                               const hkVector4f& axis, const hkVector4f& targetAxis,
                               hkQuaternionf& result, float weight, float param);
};

class hkbAlignBoneModifier {
public:
    char m_base[0x50];
    signed char m_alignMode;          // 0x58
    signed char m_alignTargetMode;    // 0x59
    char m_alignSingleAxis;           // 0x5a
    char m_pad[5];
    hkVector4f m_alignAxis;           // 0x60
    hkVector4f m_alignTargetAxis;     // 0x70
    hkQuaternionf m_frameOfReference; // 0x80
    float m_duration;                 // 0x90
    int m_alignModeIndex;             // 0x94
    int m_alignTargetModeIndex;       // 0x98
    float m_time;                     // 0x9c
    float m_timeSinceLastModify;      // 0xa0

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141f42c70
void hkbAlignBoneModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    (void)context;
    float weight = 0.0f;
    if (m_time < m_duration)
    {
        if (m_timeSinceLastModify > 0.0f)
        {
            float delta = m_duration - m_time;
            float divisor = (delta > m_timeSinceLastModify) ? delta : m_timeSinceLastModify;
            m_time += m_timeSinceLastModify;
            weight = m_timeSinceLastModify / divisor;
        }
    }
    else
    {
        weight = real_3f800000;
    }

    hkQuaternionf alignTarget;
    hkQuaternionf alignFrom;
    hkQuaternionf alignTo;

    if (m_alignMode == 0)
    {
        char* tracks = (char*)inOut.m_tracks;
        short idx = *(short*)(tracks + 0x14);
        _mm_store_ps(alignFrom.m_v, _mm_load_ps((const float*)(tracks + 0x10 + idx)));
    }
    if (m_alignTargetMode == 3)
    {
        _mm_store_ps(alignTarget.m_v, _mm_load_ps(m_frameOfReference.m_v));
    }
    if (m_alignSingleAxis)
    {
        hkbUtils::alignLocalAxis(alignTarget, alignFrom, m_alignTargetAxis, m_alignAxis,
                                 alignTo, weight, real_3b8efa35);
    }
    else
    {
        alignTo.setSlerp(alignFrom, alignTarget, hkSimdFloat32(weight));
    }

    __m128 result = _mm_load_ps(alignTo.m_v);
    char* tracks = (char*)inOut.m_tracks;
    short idx = *(short*)(tracks + 0x14);
    _mm_store_ps((float*)(tracks + 0x10 + idx), result);
}
}   // namespace ns_hkbAlignBoneModifier_modify
