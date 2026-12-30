// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf6f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB();

void init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbHkxDB

// @f4 0x142adf700  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BShkbHkxDB {
extern float DEG_1_BShkbHkxDB;
extern float DEG_15_BShkbHkxDB;

// Derives one global setting from another at startup.
void init_DEG_15_BShkbHkxDB()
{
    DEG_15_BShkbHkxDB = DEG_1_BShkbHkxDB * 15.0f;
}
}   // namespace ns_init_DEG_15_BShkbHkxDB

// @f4 0x142adf720  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BShkbHkxDB {
extern float DEG_TO_RAD_BShkbHkxDB;
extern float DEG_1_BShkbHkxDB;

void init_DEG_1_BShkbHkxDB()
{
    DEG_1_BShkbHkxDB = DEG_TO_RAD_BShkbHkxDB;
}
}   // namespace ns_init_DEG_1_BShkbHkxDB

// @f4 0x142adf740  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BShkbHkxDB[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbHkxDB()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BShkbHkxDB, 0);
}

// @f4 0x142adf750  bsanimation/BShkbHkxDB.cpp:41
class BSFixedString;

extern BSFixedString HktExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_HktExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_HktExtensionSC()
{
    BSFixedString_ctor_char(&HktExtensionSC, ".hkt");
    atexit_atonexit(atexit_HktExtensionSC);
}

// @f4 0x142adf780  bsanimation/BShkbHkxDB.cpp:194
namespace ns_init_BShkbHkxDB_HktID {
extern unsigned char HktExtensionSC[];
extern unsigned char HktID[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_BShkbHkxDB_HktID()
{
    BSResource_ID_ctor_char_BSResourceID(HktID, BSFixedString_QString(HktExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_HktID

// @f4 0x142adf7b0  bsanimation/BShkbHkxDB.cpp:40
namespace ns_init_HkxExtensionSC {
class BSFixedString;

extern BSFixedString HkxExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_HkxExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_HkxExtensionSC()
{
    BSFixedString_ctor_char(&HkxExtensionSC, ".hkx");
    atexit_atonexit(atexit_HkxExtensionSC);
}
}   // namespace ns_init_HkxExtensionSC

// @f4 0x142adf7e0  bsanimation/BShkbHkxDB.cpp:191
namespace ns_init_BShkbHkxDB_HkxID {
extern unsigned char HkxExtensionSC[];
extern unsigned char HkxID[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_BShkbHkxDB_HkxID()
{
    BSResource_ID_ctor_char_BSResourceID(HkxID, BSFixedString_QString(HkxExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_HkxID

// @f4 0x142adf810  bsanimation/BShkbHkxDB.cpp:44
class BSFixedString;
extern BSFixedString ProjecthkxDBDataName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ProjecthkxDBDataName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "ProjecthkxDBData" string literal.
void InitializeProjecthkxDBDataFixedString()
{
    BSFixedString_ctor_char(&ProjecthkxDBDataName, "ProjecthkxDBData");
    atexit_atonexit(atexit_ProjecthkxDBDataName);
}

// @f4 0x142adf840  bsanimation/BShkbHkxDB.cpp:42
namespace ns_init_TxtExtensionSC {
class BSFixedString;

extern BSFixedString TxtExtensionSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TxtExtensionSC();
extern int atexit_atonexit(void (*cleanup)());

void init_TxtExtensionSC()
{
    BSFixedString_ctor_char(&TxtExtensionSC, ".txt");
    atexit_atonexit(atexit_TxtExtensionSC);
}
}   // namespace ns_init_TxtExtensionSC

// @f4 0x142adf870  bsanimation/BShkbHkxDB.cpp:192
namespace ns_init_BShkbHkxDB_TxtID {
extern unsigned char TxtExtensionSC[];
extern unsigned char TxtID[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor_char_BSResourceID(void*, void*);

void init_BShkbHkxDB_TxtID()
{
    BSResource_ID_ctor_char_BSResourceID(TxtID, BSFixedString_QString(TxtExtensionSC));
}
}   // namespace ns_init_BShkbHkxDB_TxtID

// @f4 0x142adf8a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB {
extern float DEG_15_BShkbHkxDB;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB = DEG_15_BShkbHkxDB;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BShkbHkxDB

// @f4 0x142adf8c0  bsanimation/BShkbHkxDB.cpp:43
class BSFixedString;
extern BSFixedString hkxDBDataName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_hkxDBDataName();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "hkxDBData" string literal.
void InitializeHkxDBDataFixedString()
{
    BSFixedString_ctor_char(&hkxDBDataName, "hkxDBData");
    atexit_atonexit(atexit_hkxDBDataName);
}

// @f4 0x142adf8f0  bsanimation/BShkbHkxDB.cpp:47
namespace ns_init_registerProjectDBData {
extern unsigned char atexit_registerProjectDBData[];
extern unsigned char AutoRegisterCreator_vftable_ProjectDBData[];
extern unsigned char registerProjectDBData[];
extern unsigned char ProjecthkxDBDataName[];
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BSAnimationDBData();
void BSTScatterTableBase_Rehash_BSAnimationDBData(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void init_registerProjectDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 bSAnimationDBData;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char bShkbHkxDB;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char bShkbHkxDB2;
        char v_lh0;
        v1003 = (__int64)((__int64)registerProjectDBData);
        v_lh2 = (__int64)(v1003);
        bSAnimationDBData = (__int64)BSTSingletonImplicit_QInstance_BSAnimationDBData();
        v1017 = (__int64)((__int64)(*(__int64*)ProjecthkxDBDataName));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(bSAnimationDBData + (__int64)8);
        BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)ProjecthkxDBDataName);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        bShkbHkxDB = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (bShkbHkxDB == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BSAnimationDBData((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)ProjecthkxDBDataName);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                bShkbHkxDB2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (bShkbHkxDB2 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_ProjectDBData);
    __int64 v1088 = (__int64)((__int64)atexit_registerProjectDBData);
    *(__int64*)registerProjectDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerProjectDBData

// @f4 0x142adf9c0  bsanimation/BShkbHkxDB.cpp:46
namespace ns_init_registerhkxDBData {
extern unsigned char atexit_registerhkxDBData[];
extern unsigned char AutoRegisterCreator_vftable_hkxDBData[];
extern unsigned char registerhkxDBData[];
extern unsigned char hkxDBDataName[];
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance_BSAnimationDBData();
void BSTScatterTableBase_Rehash_BSAnimationDBData(__int64);
void BSCRC32_GenerateCRC_uint64(__int64, __int64, int);

void init_registerhkxDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 bSAnimationDBData;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char bShkbHkxDB;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char bShkbHkxDB2;
        char v_lh0;
        v1003 = (__int64)((__int64)registerhkxDBData);
        v_lh2 = (__int64)(v1003);
        bSAnimationDBData = (__int64)BSTSingletonImplicit_QInstance_BSAnimationDBData();
        v1017 = (__int64)((__int64)(*(__int64*)hkxDBDataName));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(bSAnimationDBData + (__int64)8);
        BSCRC32_GenerateCRC_uint64((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)hkxDBDataName);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        bShkbHkxDB = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (bShkbHkxDB == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash_BSAnimationDBData((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)hkxDBDataName);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                bShkbHkxDB2 = (unsigned char)BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (bShkbHkxDB2 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)AutoRegisterCreator_vftable_hkxDBData);
    __int64 v1088 = (__int64)((__int64)atexit_registerhkxDBData);
    *(__int64*)registerhkxDBData = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace ns_init_registerhkxDBData
