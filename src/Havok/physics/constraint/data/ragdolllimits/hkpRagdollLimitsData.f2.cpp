// Functions of Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192c8b0  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.cpp:107
extern unsigned char real_40490fdb[];
extern unsigned char real_c2c80000[];
extern unsigned char real_3727c5ac[];
unsigned char hkRotationf_isOrthonormal(void*, float);

char* hkpRagdollLimitsData_isValid(__int64 a0, char* a1)
{
    float v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned char isOrthonormal;
    unsigned char v1020;
    float v1021;
    __int64 v1022;
    unsigned char v1035;
    float v1036;
    unsigned char v1037;
    float v1038;
    unsigned char v1039;
    float v1040;
    unsigned char v1041;
    unsigned char v1043;
    float v1046;
    float v1047;
    float v1050;
    float v1051;

    v1003 = (float)((float)(*(float*)real_3727c5ac));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(a0) + (__int64)48);
    v1006 = (__int64)((__int64)(a1));
    *(unsigned char*)((char*)((__int64)(a1))) = (unsigned char)((unsigned char)1);
    isOrthonormal = (unsigned char)hkRotationf_isOrthonormal((void*)(v1005), (float)(v1003));
    v1020 = (unsigned char)(isOrthonormal != (unsigned char)0);
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1020);
    if (v1020 != (unsigned char)0) {
        v1021 = (float)((float)(*(float*)real_3727c5ac));
        v1022 = (__int64)(v1004 + (__int64)96);
        v1020 = (unsigned char)hkRotationf_isOrthonormal((void*)(v1022), (float)(v1021));
        if (v1020 != (unsigned char)0) {
            v1035 = (unsigned char)((unsigned char)1);
            goto LocalL;
        }
    }
    v1035 = (unsigned char)((unsigned char)0);
    LocalL:;
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1035);
    if (v1035 != (unsigned char)0) {
        v1036 = (float)((float)(*(float*)real_c2c80000));
        if (!(v1036 != (float)*(float*)((char*)(v1004) + 184))) {
            v1037 = (unsigned char)((unsigned char)1);
            goto LCopy;
        }
    }
    v1037 = (unsigned char)((unsigned char)0);
    LCopy:;
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1037);
    if (v1037 != (unsigned char)0) {
        v1038 = (float)((float)0);
        if (!(v1038 > (float)*(float*)((char*)(v1004) + 188))) {
            v1039 = (unsigned char)((unsigned char)1);
            goto LType;
        }
    }
    v1039 = (unsigned char)((unsigned char)0);
    LType:;
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1039);
    if (v1039 != (unsigned char)0) {
        v1040 = (float)((float)(*(float*)real_40490fdb));
        if (!(v1040 <= (float)*(float*)((char*)(v1004) + 188))) {
            v1041 = (unsigned char)((unsigned char)1);
            goto L14192c94c;
        }
    }
    v1041 = (unsigned char)((unsigned char)0);
    L14192c94c:;
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1041);
    if (v1041 != (unsigned char)0) {
        v1047 = (float)*(float*)((char*)(v1004) + 216);
        v1046 = (float)*(float*)((char*)(v1004) + 220);
        if (v1047 <= v1046) {
            v1043 = (unsigned char)((unsigned char)1);
            goto L14192c969;
        }
    }
    v1043 = (unsigned char)((unsigned char)0);
    L14192c969:;
    *(unsigned char*)((char*)(v1006)) = (unsigned char)(v1043);
    if (v1043 != (unsigned char)0) {
        v1051 = (float)*(float*)((char*)(v1004) + 152);
        v1050 = (float)*(float*)((char*)(v1004) + 156);
        if (v1051 <= v1050) {
            *(unsigned char*)((char*)(v1006)) = (unsigned char)((unsigned char)1);
            return (char*)(v1006);
        }
    }
    *(unsigned char*)((char*)(v1006)) = (unsigned char)((unsigned char)0);
    return (char*)(v1006);
}
