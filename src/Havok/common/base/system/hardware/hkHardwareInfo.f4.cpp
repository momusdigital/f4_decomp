// Functions of Havok/common/base/system/hardware/hkHardwareInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141891710  Havok/common/base/system/hardware/hkHardwareInfo.cpp:61
extern int hkHardwareInfo_calcNumHardwareThreads();
extern int get_cpuid(int, unsigned*, unsigned*, unsigned*, unsigned*);
extern int hkString_strCmp(const char*, const char*);
extern int hkError_messageWarning(int, const char*, const char*, int);
class hkHardwareInfo : public hkReferencedObject
{
  public:
    enum Feature
    {
        FeatureCMPXCHG8B = 1u << 0,
        FeatureCMPXCHG16B = 1u << 1,
        FeatureCMOV = 1u << 2,
        FeatureCLFLUSH = 1u << 3,
        FeaturePCLMULQDQ = 1u << 4,
        FeatureMOVBE = 1u << 5,
        FeaturePOPCNT = 1u << 6,
        FeatureLZCNT = 1u << 7,
        FeatureF16C = 1u << 8,
        FeatureFMA = 1u << 9,
        FeatureAES = 1u << 10,
        FeatureMMX = 1u << 11,
        FeatureAVX = 1u << 12,
        FeatureAVX2 = 1u << 13,
        FeatureSSE = 1u << 14,
        FeatureSSE2 = 1u << 15,
        FeatureSSE3 = 1u << 16,
        FeatureSSSE3 = 1u << 17,
        FeatureSSE41 = 1u << 18,
        FeatureSSE42 = 1u << 19,
        FeatureBMI1 = 1u << 21,
        FeatureBMI2 = 1u << 22,
        FeatureBASELINE = 1u << 23
    };
    int m_numHardwareThreads;
    unsigned m_cpuFeatures;
    static inline unsigned cpuFeature(unsigned bits, int shift, Feature flag)
    {
        if (bits & (1u << shift))
            return flag;
        return 0;
    }
    hkHardwareInfo();
    virtual ~hkHardwareInfo();
};
// src: PC_PDB_2019 0x141891710
hkHardwareInfo::hkHardwareInfo() : m_cpuFeatures(FeatureBASELINE)
{
    m_numHardwareThreads = hkHardwareInfo_calcNumHardwareThreads();
    unsigned eax, ebx, ecx, edx;
    get_cpuid(0, &eax, &ebx, &ecx, &edx);
    unsigned maxLeaf = eax;
    unsigned vendorString[8];
    vendorString[0] = ebx;
    vendorString[1] = edx;
    vendorString[2] = ecx;
    vendorString[3] = 0;
    bool intel = hkString_strCmp(reinterpret_cast<char*>(vendorString), "GenuineIntel") == 0;
    bool amd = hkString_strCmp(reinterpret_cast<char*>(vendorString), "AuthenticAMD") == 0;
    if (intel || amd)
    {
        get_cpuid(1, &eax, &ebx, &ecx, &edx);
        m_cpuFeatures |= cpuFeature(edx, 8, FeatureCMPXCHG8B);
        m_cpuFeatures |= cpuFeature(edx, 15, FeatureCMOV);
        m_cpuFeatures |= cpuFeature(edx, 19, FeatureCLFLUSH);
        m_cpuFeatures |= cpuFeature(edx, 25, FeatureSSE);
        m_cpuFeatures |= cpuFeature(edx, 26, FeatureSSE2);
        m_cpuFeatures |= cpuFeature(edx, 23, FeatureMMX);
        m_cpuFeatures |= cpuFeature(ecx, 0, FeatureSSE3);
        m_cpuFeatures |= cpuFeature(ecx, 1, FeaturePCLMULQDQ);
        m_cpuFeatures |= cpuFeature(ecx, 9, FeatureSSSE3);
        m_cpuFeatures |= cpuFeature(ecx, 13, FeatureCMPXCHG16B);
        m_cpuFeatures |= cpuFeature(ecx, 19, FeatureSSE41);
        m_cpuFeatures |= cpuFeature(ecx, 20, FeatureSSE42);
        m_cpuFeatures |= cpuFeature(ecx, 22, FeatureMOVBE);
        m_cpuFeatures |= cpuFeature(ecx, 23, FeaturePOPCNT);
        m_cpuFeatures |= cpuFeature(ecx, 25, FeatureAES);
        m_cpuFeatures |= cpuFeature(ecx, 12, FeatureFMA);
        m_cpuFeatures |= cpuFeature(ecx, 28, FeatureAVX);
        m_cpuFeatures |= cpuFeature(ecx, 29, FeatureF16C);
        get_cpuid(0x80000001, &eax, &ebx, &ecx, &edx);
        m_cpuFeatures |= cpuFeature(ecx, 5, FeatureLZCNT);
    }
    if (intel)
    {
        if (maxLeaf >= 7)
        {
            get_cpuid(7, &eax, &ebx, &ecx, &edx);
            m_cpuFeatures |= cpuFeature(ebx, 5, FeatureAVX2);
            m_cpuFeatures |= cpuFeature(ebx, 3, FeatureBMI1);
            m_cpuFeatures |= cpuFeature(ebx, 8, FeatureBMI2);
        }
    }
    else if (!amd)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "CPU vendor information's ('" << vendorString
             << "') not recognized.";
        hkError_messageWarning(0x4fa4b98c, assertBuf, "System\\Hardware\\hkHardwareInfo.cpp", 154);
    }
}
