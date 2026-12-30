// Functions of bsmain/BSPSysSubTexModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "types/NiParticleSystem.h"

// @f4 0x141cfddb0  bsmain/BSPSysSubTexModifier.cpp:156
// src: RTTI (.?AVBSPSysSubTexModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysSubTexModifier {
public:
    virtual ~BSPSysSubTexModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    float startFrame;  // 30
    float startFrameFudge;  // 34
    float endFrame;  // 38
    float loopStartFrame;  // 3C
    float loopStartFrameFudge;  // 40
    float frameCount;  // 44
    float frameCountFudge;  // 48
};

bool NiPSysModifier_IsEqual(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysSubTexModifier) and RTTI. Equal when the
// modifier base is equal and all sub-texture frame settings match.
bool IsEqual(BSPSysSubTexModifier* modifier, BSPSysSubTexModifier* pkObject)
{
    if (!NiPSysModifier_IsEqual(modifier, pkObject)) {
        return false;
    }
    if (pkObject->startFrame != modifier->startFrame ||
        pkObject->startFrameFudge != modifier->startFrameFudge ||
        pkObject->endFrame != modifier->endFrame ||
        pkObject->loopStartFrame != modifier->loopStartFrame ||
        pkObject->loopStartFrameFudge != modifier->loopStartFrameFudge ||
        pkObject->frameCount != modifier->frameCount ||
        pkObject->frameCountFudge != modifier->frameCountFudge) {
        return false;
    }
    return true;
}

// @f4 0x141cfdfa0  bsmain/BSPSysSubTexModifier.cpp:55
struct Elem141cf {
    char pad0[0xc];
    float m0c;
    float m10;
    char pad14[8];
    short m1c;
    unsigned short m1e;
};
float BSRandom_Float(float, float);

unsigned char BSPSysSubTexModifier_Update(__int64 self, __int64 a1, __int64 pkData)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1004;
    int v1012;
    __int64 v1013;
    Elem141cf* v1014;
    unsigned int v1015;
    float v1016;
    float v1017;
    float v1025;
    float v1031;
    int v1032;
    unsigned int v1033;
    float v1034;
    float v1035;
    float v1039;
    float v1040;
    float v1048;
    float v1054;
    unsigned int v1055;
    float v1058;
    float v1059;
    float v1067;
    float v1073;
    unsigned char v1074;
    unsigned char v1079;
    v1009 = (__int64)(*(__int64*)((char*)((__int64)(pkData)) + 112));
    v1010 = (__int64)((__int64)(pkData));
    v1011 = (__int64)((__int64)(self));
    if (v1009 != (__int64)0) {
        v1004 = (unsigned int)(*(unsigned short*)((char*)((__int64)(pkData)) + 20));
        if ((unsigned int)(v1004) != (unsigned int)0) {
            v1012 = (unsigned int)((unsigned int)0);
            v1013 = (unsigned int)((unsigned int)(v1004));
            do {
                v1014 = *(Elem141cf**)((char*)(v1010) + 144);
                v1015 = (unsigned int)(v1014[v1012].m1c);
                if (v1015 == (unsigned int)(-1)) {
                    v1016 = (float)(*(float*)((char*)(v1011) + 72));
                    v1017 = (float)((float)0);
                    v1025 = (float)BSRandom_Float((float)(v1017), (float)(v1016));
                    v1031 = (float)(v1025 + (float)*(float*)((char*)(v1011) + 68));
                    v1032 = (int)(v1031);
                    v1014[v1012].m1e = (unsigned short)((unsigned short)(v1032));
                }
                v1033 = (unsigned int)(v1014[v1012].m1e);
                v1034 = (float)(v1014[v1012].m0c);
                v1035 = (float)(v1034 / (float)v1014[v1012].m10);
                v1004 = (__int64)((float)(int)v1033 * v1035);
                if ((int)((unsigned int)(v1004)) > (int)(v1015)) {
                    v1014[v1012].m1c = (unsigned short)((unsigned short)(v1004));
                    if (v1015 == (unsigned int)(-1)) {
                        v1039 = (float)(*(float*)((char*)(v1011) + 52));
                        v1040 = (float)((float)0);
                        v1048 = (float)BSRandom_Float((float)(v1040), (float)(v1039));
                        v1054 = (float)(v1048 + (float)*(float*)((char*)(v1011) + 48));
                        v1004 = (__int64)(v1054);
                        *(unsigned char*)((char*)(v1009)) = (unsigned char)((unsigned char)(v1004));
                        goto LocalL;
                    }
                    v1055 = (unsigned int)(*(unsigned char*)((char*)(v1009)));
                    v1004 = (unsigned int)(v1055 + (unsigned int)1);
                    if (!((float)(int)v1004 <= (float)*(float*)((char*)(v1011) + 56))) {
                        v1058 = (float)(*(float*)((char*)(v1011) + 64));
                        v1059 = (float)((float)0);
                        v1067 = (float)BSRandom_Float((float)(v1059), (float)(v1058));
                        v1073 = (float)(v1067 + (float)*(float*)((char*)(v1011) + 60));
                        v1004 = (__int64)(v1073);
                        *(unsigned char*)((char*)(v1009)) = (unsigned char)((unsigned char)(v1004));
                        goto LocalL;
                    }
                    v1074 = (unsigned char)((unsigned char)(v1055) + (unsigned char)1);
                    *(unsigned char*)((char*)(v1009)) = (unsigned char)(v1074);
                }
                LocalL:;
                v1012 = (int)(v1012 + 1);
                v1009 = (__int64)(v1009 + (__int64)1);
                v1013 = (__int64)(v1013 - (__int64)1);
            } while (v1013 != (__int64)0);
        }
    }
    v1079 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1079);
}

