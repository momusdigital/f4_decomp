// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <xmmintrin.h>
#include "types/CombatUtilities.h"

// @f4 0x1410b1800  game/ai/combat/CombatUtilities.cpp:791
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// Line of sight between two references: each side aims from its head when it is an actor and
// from the centre of its bounding box otherwise, offset from the caller's start points.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_HEAD = 2
};

enum
{
    kFormType_Actor = 0x41
};

class LOSActor : public Actor
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation);
};
__forceinline NiPoint3 GetLOSOffset(TESObjectREFR* apRef)
{
    LOSActor* pRef = static_cast<LOSActor*>(apRef);
    LOSActor* pActor = pRef->cFormType == kFormType_Actor ? pRef : 0;
    NiPoint3 aimPoint;
    if (pActor)
        aimPoint = pActor->CalculateLOSLocation(ACTOR_LOS_LOCATION_HEAD);
    else
    {
        __declspec(align(16)) NiPoint3A center((pRef->GetBoundMax() + pRef->GetBoundMin()) * 0.5f);
        aimPoint = NiPoint3A(_mm_add_ps(pRef->data.Location, center));
    }
    return aimPoint - pRef->data.Location;
}


__forceinline NiPoint3 GetLOSLocation(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    NiPoint3 location = (apRef ? GetLOSOffset(apRef) : NiPoint3::ZERO) + arLocation;
    return location;
}
__forceinline NiPoint3 GetLOSLocation2(TESObjectREFR* apRef, const NiPoint3& arLocation)
{
    NiPoint3 location = arLocation + (apRef ? GetLOSOffset(apRef) : NiPoint3::ZERO);
    return location;
}


void CombatUtilities_CheckLOS_part(float afX, float afY, float afZ, int aiLayer);
float CombatUtilities_CheckLOS_part_2(int aiIndex);

// @f4-second-body 0x1410b1af0
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation, const NiPoint3& arTargetLocation, int aiCollisionLayer)
{
    float fTotal = 0.0f;

    for (int i0 = 0; i0 < aiCollisionLayer; ++i0)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i0 + 0) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 1.0f, arAttackerLocation.z, i0);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 0);
            break;
        }
    }
    for (int i1 = 0; i1 < aiCollisionLayer; ++i1)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i1 + 1) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 2.0f, arAttackerLocation.z, i1);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 1);
            break;
        }
    }
    for (int i2 = 0; i2 < aiCollisionLayer; ++i2)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i2 + 2) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 3.0f, arAttackerLocation.z, i2);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 2);
            break;
        }
    }
    for (int i3 = 0; i3 < aiCollisionLayer; ++i3)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i3 + 3) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 4.0f, arAttackerLocation.z, i3);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 3);
            break;
        }
    }
    for (int i4 = 0; i4 < aiCollisionLayer; ++i4)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i4 + 4) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 5.0f, arAttackerLocation.z, i4);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 4);
            break;
        }
    }
    for (int i5 = 0; i5 < aiCollisionLayer; ++i5)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i5 + 5) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 6.0f, arAttackerLocation.z, i5);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 5);
            break;
        }
    }
    for (int i6 = 0; i6 < aiCollisionLayer; ++i6)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i6 + 6) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 7.0f, arAttackerLocation.z, i6);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 6);
            break;
        }
    }
    for (int i7 = 0; i7 < aiCollisionLayer; ++i7)
    {
        fTotal += CombatUtilities_CheckLOS_part_2(i7 + 7) * arAttackerLocation.x;
        CombatUtilities_CheckLOS_part(arAttackerLocation.x + fTotal, arAttackerLocation.y * 8.0f, arAttackerLocation.z, i7);
        if (fTotal > arTargetLocation.z)
        {
            CombatUtilities_CheckLOS_part(arTargetLocation.x, arTargetLocation.y - fTotal, arTargetLocation.z, 7);
            break;
        }
    }
    return fTotal > arAttackerLocation.y;
}

// src: PC_PDB_2019 0x1410b1800
bool CombatUtilities::CalculateLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation, const NiPoint3& arTargetLocation, int aiCollisionLayer)
{

    NiPoint3 attackerLOSLocation = GetLOSLocation(apAttacker, arAttackerLocation);
    NiPoint3 targetLOSLocation = GetLOSLocation2(apTarget, arTargetLocation);
    return CalculateExactLOS(apAttacker, apTarget, attackerLOSLocation, targetLOSLocation, aiCollisionLayer);
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
