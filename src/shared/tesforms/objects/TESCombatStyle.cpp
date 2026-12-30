// Functions of shared/tesforms/objects/TESCombatStyle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "BSFixedString.h"
#include "types/CombatStyleGeneralData.h"
#include "types/CombatStyleMeleeData.h"
#include "types/CombatStyleRangedData.h"
#include "types/CombatStyleCloseRangeData.h"
#include "types/CombatStyleLongRangeData.h"
#include "types/CombatStyleCoverData.h"
#include "types/CombatStyleFlightData.h"

// @f4 0x14030e920  shared/tesforms/objects/TESCombatStyle.h:196
// Returns the float stored at offset 0x20 of the object.
float TESCombatStyle_QOffensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x20);
}

// @f4 0x14030e930  shared/tesforms/objects/TESCombatStyle.h:197
// Returns the float stored at offset 0x24 of the object.
float TESCombatStyle_QDefensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x24);
}

// @f4 0x14030e940  shared/tesforms/objects/TESCombatStyle.h:198
// Returns the float stored at offset 0x28 of the object.
float TESCombatStyle_QGroupOffensiveMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x28);
}

// @f4 0x14030e950  shared/tesforms/objects/TESCombatStyle.h:199
// Returns the float stored at offset 0x44 of the object.
float TESCombatStyle_QAvoidThreatChance(float* self)
{
    return self[17];
}

// @f4 0x14030e960  shared/tesforms/objects/TESCombatStyle.h:200
// Returns the float stored at offset 0x48 of the object.
float TESCombatStyle_QDodgeThreatChance(float* self)
{
    return self[18];
}

// @f4 0x14030e970  shared/tesforms/objects/TESCombatStyle.h:201
// Returns the float stored at offset 0x4c of the object.
float TESCombatStyle_QEvadeThreatChance(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x4c);
}

// @f4 0x14030e980  shared/tesforms/objects/TESCombatStyle.h:202
// Returns the float stored at offset 0x2c of the object.
float TESCombatStyle_QMeleeScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x2c);
}

// @f4 0x14030e990  shared/tesforms/objects/TESCombatStyle.h:203
// Returns the float stored at offset 0x34 of the object.
float TESCombatStyle_QRangedScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x34);
}

// @f4 0x14030e9a0  shared/tesforms/objects/TESCombatStyle.h:204
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    float unk30;
};

float TESCombatStyle_QMagicScoreMult(C* self)
{
    return self->unk30;
}

// @f4 0x14030e9b0  shared/tesforms/objects/TESCombatStyle.h:205
namespace ns_TESCombatStyle_QShoutScoreMult {
// Owner of a float at 0x38; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    float GeneralData_fShoutScoreMult;

    float TESCombatStyle_QShoutScoreMult() const;
};

// Returns the float stored at 0x38.
float TESCombatStyle::TESCombatStyle_QShoutScoreMult() const
{
    return GeneralData_fShoutScoreMult;
}
}   // namespace ns_TESCombatStyle_QShoutScoreMult

// @f4 0x14030e9c0  shared/tesforms/objects/TESCombatStyle.h:206
// Returns the float stored at offset 0x3c of the object.
float TESCombatStyle_QUnarmedScoreMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x3c);
}

// @f4 0x14030e9d0  shared/tesforms/objects/TESCombatStyle.h:207
namespace ns_TESCombatStyle_QStaffScoreMult {
// Owner of a float at 0x40; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float GeneralData_fStaffScoreMult;

    float TESCombatStyle_QStaffScoreMult() const;
};

// Returns the float stored at 0x40.
float TESCombatStyle::TESCombatStyle_QStaffScoreMult() const
{
    return GeneralData_fStaffScoreMult;
}
}   // namespace ns_TESCombatStyle_QStaffScoreMult

// @f4 0x14030e9e0  shared/tesforms/objects/TESCombatStyle.h:223
namespace ns_TESCombatStyle_QAttackIncapacitatedMult {
// Owner of a float at 0x50; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    float MeleeData_fAttackIncapacitatedMult;

    float TESCombatStyle_QAttackIncapacitatedMult() const;
};

// Returns the float stored at 0x50.
float TESCombatStyle::TESCombatStyle_QAttackIncapacitatedMult() const
{
    return MeleeData_fAttackIncapacitatedMult;
}
}   // namespace ns_TESCombatStyle_QAttackIncapacitatedMult

// @f4 0x14030e9f0  shared/tesforms/objects/TESCombatStyle.h:224
// Returns the float stored at offset 0x74 of the object.
float TESCombatStyle_QAttackWhenIncapacitatedMult(const void* self)
{
    return *(const float*)((const uint8_t*)self + 0x74);
}

// @f4 0x14030ea00  shared/tesforms/objects/TESCombatStyle.h:225
namespace ns_TESCombatStyle_QPowerAttackIncapacitatedMult {
// Owner of a float at 0x54; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    int MeleeData_fAttackIncapacitatedMult;
    float MeleeData_fPowerAttackIncapacitatedMult;

    float TESCombatStyle_QPowerAttackIncapacitatedMult() const;
};

// Returns the float stored at 0x54.
float TESCombatStyle::TESCombatStyle_QPowerAttackIncapacitatedMult() const
{
    return MeleeData_fPowerAttackIncapacitatedMult;
}
}   // namespace ns_TESCombatStyle_QPowerAttackIncapacitatedMult

// @f4 0x14030ea10  shared/tesforms/objects/TESCombatStyle.h:226
namespace ns_TESCombatStyle_QPowerAttackBlockingMult {
// Owner of a float at 0x58; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    float MeleeData_fPowerAttackBlockingMult;

    float TESCombatStyle_QPowerAttackBlockingMult() const;
};

// Returns the float stored at 0x58.
float TESCombatStyle::TESCombatStyle_QPowerAttackBlockingMult() const
{
    return MeleeData_fPowerAttackBlockingMult;
}
}   // namespace ns_TESCombatStyle_QPowerAttackBlockingMult

// @f4 0x14030ea20  shared/tesforms/objects/TESCombatStyle.h:227
namespace ns_TESCombatStyle_QBashMult {
// Owner of a float at 0x5c; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    int MeleeData_fPowerAttackBlockingMult;
    float MeleeData_fBashMult;

    float TESCombatStyle_QBashMult() const;
};

// Returns the float stored at 0x5c.
float TESCombatStyle::TESCombatStyle_QBashMult() const
{
    return MeleeData_fBashMult;
}
}   // namespace ns_TESCombatStyle_QBashMult

// @f4 0x14030ea30  shared/tesforms/objects/TESCombatStyle.h:228
namespace ns_TESCombatStyle_QBashRecoiledMult {
// Owner of a float at 0x60; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    float MeleeData_fBashRecoiledMult;

    float TESCombatStyle_QBashRecoiledMult() const;
};

// Returns the float stored at 0x60.
float TESCombatStyle::TESCombatStyle_QBashRecoiledMult() const
{
    return MeleeData_fBashRecoiledMult;
}
}   // namespace ns_TESCombatStyle_QBashRecoiledMult

// @f4 0x14030ea40  shared/tesforms/objects/TESCombatStyle.h:229
namespace ns_TESCombatStyle_QBashAttackMult {
// Owner of a float at 0x64; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    int MeleeData_fBashRecoiledMult;
    float MeleeData_fBashAttackMult;

    float TESCombatStyle_QBashAttackMult() const;
};

// Returns the float stored at 0x64.
float TESCombatStyle::TESCombatStyle_QBashAttackMult() const
{
    return MeleeData_fBashAttackMult;
}
}   // namespace ns_TESCombatStyle_QBashAttackMult

// @f4 0x14030ea50  shared/tesforms/objects/TESCombatStyle.h:230
namespace ns_TESCombatStyle_QBashPowerAttackMult {
// Owner of a float at 0x68; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    float MeleeData_fBashPowerAttackMult;

    float TESCombatStyle_QBashPowerAttackMult() const;
};

// Returns the float stored at 0x68.
float TESCombatStyle::TESCombatStyle_QBashPowerAttackMult() const
{
    return MeleeData_fBashPowerAttackMult;
}
}   // namespace ns_TESCombatStyle_QBashPowerAttackMult

// @f4 0x14030ea60  shared/tesforms/objects/TESCombatStyle.h:231
namespace ns_TESCombatStyle_QBlockWhenIncapacitatedMult {
// Owner of a float at 0x70; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    float MeleeData_fBlockWhenIncapacitatedMult;

    float TESCombatStyle_QBlockWhenIncapacitatedMult() const;
};

// Returns the float stored at 0x70.
float TESCombatStyle::TESCombatStyle_QBlockWhenIncapacitatedMult() const
{
    return MeleeData_fBlockWhenIncapacitatedMult;
}
}   // namespace ns_TESCombatStyle_QBlockWhenIncapacitatedMult

// @f4 0x14030ea70  shared/tesforms/objects/TESCombatStyle.h:232
namespace ns_TESCombatStyle_QSpecialAttackMult {
// Owner of a float at 0x6c; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int MeleeData_fBashPowerAttackMult;
    float MeleeData_fSpecialAttackMult;

    float TESCombatStyle_QSpecialAttackMult() const;
};

// Returns the float stored at 0x6c.
float TESCombatStyle::TESCombatStyle_QSpecialAttackMult() const
{
    return MeleeData_fSpecialAttackMult;
}
}   // namespace ns_TESCombatStyle_QSpecialAttackMult

// @f4 0x14030ea80  shared/tesforms/objects/TESCombatStyle.h:246
namespace ns_TESCombatStyle_QAccuracyMult {
// Owner of a float at 0x78; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    float RangedData;

    float TESCombatStyle_QAccuracyMult() const;
};

// Returns the float stored at 0x78.
float TESCombatStyle::TESCombatStyle_QAccuracyMult() const
{
    return RangedData;
}
}   // namespace ns_TESCombatStyle_QAccuracyMult

// @f4 0x14030ea90  shared/tesforms/objects/TESCombatStyle.h:251
namespace ns_TESCombatStyle_QCircleMult {
// Owner of a float at 0x7c; the class is not identified yet.
class TESFileArray;
class TESCombatStyle {
public:
    void* unk00;
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int RangedData;
    float CloseRangeData_fCircleMult;

    float TESCombatStyle_QCircleMult() const;
};

// Returns the float stored at 0x7c.
float TESCombatStyle::TESCombatStyle_QCircleMult() const
{
    return CloseRangeData_fCircleMult;
}
}   // namespace ns_TESCombatStyle_QCircleMult

// @f4 0x14030eaa0  shared/tesforms/objects/TESCombatStyle.h:252
namespace ns_TESCombatStyle_QFallbackMult {
struct TESCombatStyle {
    char m_pad_0x0[0x80];
    float CloseRangeData_fFallbackMult;
    float QFallbackMult();
};

float TESCombatStyle::QFallbackMult() { return CloseRangeData_fFallbackMult; }
}   // namespace ns_TESCombatStyle_QFallbackMult

// @f4 0x14030eab0  shared/tesforms/objects/TESCombatStyle.h:253
namespace ns_TESCombatStyle_QFlankDistanceMult {
struct TESCombatStyle {
    char m_pad_0x0[0x84];
    float CloseRangeData_fFlankDistanceMult;
    float QFlankDistanceMult();
};

float TESCombatStyle::QFlankDistanceMult() { return CloseRangeData_fFlankDistanceMult; }
}   // namespace ns_TESCombatStyle_QFlankDistanceMult

// @f4 0x14030eac0  shared/tesforms/objects/TESCombatStyle.h:254
namespace ns_TESCombatStyle_QFlankVarianceMult {
struct TESCombatStyle {
    char m_pad_0x0[0xa4];
    float CloseRangeData_fFlankVarianceMult;
    float QFlankVarianceMult();
};

float TESCombatStyle::QFlankVarianceMult() { return CloseRangeData_fFlankVarianceMult; }
}   // namespace ns_TESCombatStyle_QFlankVarianceMult

// @f4 0x14030ead0  shared/tesforms/objects/TESCombatStyle.h:255
namespace ns_TESCombatStyle_QStalkTimeMult {
struct TESCombatStyle {
    char m_pad_0x0[0x88];
    float CloseRangeData_fStalkTimeMult;
    float QStalkTimeMult();
};

float TESCombatStyle::QStalkTimeMult() { return CloseRangeData_fStalkTimeMult; }
}   // namespace ns_TESCombatStyle_QStalkTimeMult

// @f4 0x14030eae0  shared/tesforms/objects/TESCombatStyle.h:276
namespace ns_TESCombatStyle_QStrafeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xa8];
    float LongRangeData_fStrafeMult;
    float QStrafeMult();
};

float TESCombatStyle::QStrafeMult() { return LongRangeData_fStrafeMult; }
}   // namespace ns_TESCombatStyle_QStrafeMult

// @f4 0x14030eaf0  shared/tesforms/objects/TESCombatStyle.h:277
namespace ns_TESCombatStyle_QAdjustRangeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xac];
    float LongRangeData_fAdjustRangeMult;
    float QAdjustRangeMult();
};

float TESCombatStyle::QAdjustRangeMult() { return LongRangeData_fAdjustRangeMult; }
}   // namespace ns_TESCombatStyle_QAdjustRangeMult

// @f4 0x14030eb00  shared/tesforms/objects/TESCombatStyle.h:278
namespace ns_TESCombatStyle_QCrouchMult {
struct TESCombatStyle {
    char m_pad_0x0[0xb0];
    float LongRangeData_fCrouchMult;
    float QCrouchMult();
};

float TESCombatStyle::QCrouchMult() { return LongRangeData_fCrouchMult; }
}   // namespace ns_TESCombatStyle_QCrouchMult

// @f4 0x14030eb10  shared/tesforms/objects/TESCombatStyle.h:279
namespace ns_TESCombatStyle_QWaitMult {
struct TESCombatStyle {
    char m_pad_0x0[0xb4];
    float LongRangeData_fWaitMult;
    float QWaitMult();
};

float TESCombatStyle::QWaitMult() { return LongRangeData_fWaitMult; }
}   // namespace ns_TESCombatStyle_QWaitMult

// @f4 0x14030eb20  shared/tesforms/objects/TESCombatStyle.h:280
namespace ns_TESCombatStyle_QRangeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xb8];
    float LongRangeData_fRangeMult;
    float QRangeMult();
};

float TESCombatStyle::QRangeMult() { return LongRangeData_fRangeMult; }
}   // namespace ns_TESCombatStyle_QRangeMult

// @f4 0x14030eb30  shared/tesforms/objects/TESCombatStyle.h:289
namespace ns_TESCombatStyle_QCoverSearchDistanceMult {
struct TESCombatStyle {
    char m_pad_0x0[0xbc];
    float CoverData;
    float QCoverSearchDistanceMult();
};

float TESCombatStyle::QCoverSearchDistanceMult() { return CoverData; }
}   // namespace ns_TESCombatStyle_QCoverSearchDistanceMult

// @f4 0x14030eb40  shared/tesforms/objects/TESCombatStyle.h:294
namespace ns_TESCombatStyle_QHoverChance {
struct TESCombatStyle {
    char m_pad_0x0[0xc0];
    float FlightData_fHoverChance;
    float QHoverChance();
};

float TESCombatStyle::QHoverChance() { return FlightData_fHoverChance; }
}   // namespace ns_TESCombatStyle_QHoverChance

// @f4 0x14030eb50  shared/tesforms/objects/TESCombatStyle.h:295
namespace ns_TESCombatStyle_QDiveBombChance {
struct TESCombatStyle {
    char m_pad_0x0[0xc4];
    float FlightData_fDiveBombChance;
    float QDiveBombChance();
};

float TESCombatStyle::QDiveBombChance() { return FlightData_fDiveBombChance; }
}   // namespace ns_TESCombatStyle_QDiveBombChance

// @f4 0x14030eb60  shared/tesforms/objects/TESCombatStyle.h:296
namespace ns_TESCombatStyle_QGroundAttackChance {
struct TESCombatStyle {
    char m_pad_0x0[0xc8];
    float FlightData_fGroundAttackChance;
    float QGroundAttackChance();
};

float TESCombatStyle::QGroundAttackChance() { return FlightData_fGroundAttackChance; }
}   // namespace ns_TESCombatStyle_QGroundAttackChance

// @f4 0x14030eb70  shared/tesforms/objects/TESCombatStyle.h:297
namespace ns_TESCombatStyle_QHoverTimeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xcc];
    float FlightData_fHoverTimeMult;
    float QHoverTimeMult();
};

float TESCombatStyle::QHoverTimeMult() { return FlightData_fHoverTimeMult; }
}   // namespace ns_TESCombatStyle_QHoverTimeMult

// @f4 0x14030eb80  shared/tesforms/objects/TESCombatStyle.h:298
namespace ns_TESCombatStyle_QGroundAttackTimeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xd0];
    float FlightData_fGroundAttackTimeMult;
    float QGroundAttackTimeMult();
};

float TESCombatStyle::QGroundAttackTimeMult() { return FlightData_fGroundAttackTimeMult; }
}   // namespace ns_TESCombatStyle_QGroundAttackTimeMult

// @f4 0x14030eb90  shared/tesforms/objects/TESCombatStyle.h:299
namespace ns_TESCombatStyle_QPerchAttackChance {
struct TESCombatStyle {
    char m_pad_0x0[0xd4];
    float FlightData_fPerchAttackChance;
    float QPerchAttackChance();
};

float TESCombatStyle::QPerchAttackChance() { return FlightData_fPerchAttackChance; }
}   // namespace ns_TESCombatStyle_QPerchAttackChance

// @f4 0x14030eba0  shared/tesforms/objects/TESCombatStyle.h:300
namespace ns_TESCombatStyle_QPerchAttackTimeMult {
struct TESCombatStyle {
    char m_pad_0x0[0xd8];
    float FlightData_fPerchAttackTimeMult;
    float QPerchAttackTimeMult();
};

float TESCombatStyle::QPerchAttackTimeMult() { return FlightData_fPerchAttackTimeMult; }
}   // namespace ns_TESCombatStyle_QPerchAttackTimeMult

// @f4 0x14030ebb0  shared/tesforms/objects/TESCombatStyle.h:301
float TESCombatStyle_QFlyingAttackChance(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0xdc);
}

// @f4 0x14030ebc0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESCombatStyle_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14030ebe0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESCombatStyle_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESCombatStyle_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14030ec20  shared/tesforms/objects/TESCombatStyle.cpp:30
namespace ns_CombatStyleGeneralData_ctor {
struct CombatStyleGeneralData
{
	unsigned int fOffensiveMult;
	unsigned int fDefensiveMult;
	unsigned int fGroupOffensiveMult;
	unsigned int fMeleeScoreMult;
	unsigned int fMagicScoreMult;
	unsigned int fRangedScoreMult;
	unsigned int fShoutScoreMult;
	unsigned int fUnarmedScoreMult;
	unsigned int fStaffScoreMult;
	unsigned int fAvoidThreatChance;
	unsigned int fDodgeThreatChance;
	unsigned int fEvadeThreatChance;
};


CombatStyleGeneralData* CombatStyleGeneralData_ctor(CombatStyleGeneralData* apThis)
{
	apThis->fOffensiveMult = 0x3f000000;
	apThis->fDefensiveMult = 0x3f000000;
	apThis->fGroupOffensiveMult = 0x3f800000;
	apThis->fMeleeScoreMult = 0x3f800000;
	apThis->fMagicScoreMult = 0x3f800000;
	apThis->fRangedScoreMult = 0x3f800000;
	apThis->fShoutScoreMult = 0x3f800000;
	apThis->fUnarmedScoreMult = 0x3f800000;
	apThis->fStaffScoreMult = 0x3f800000;
	apThis->fAvoidThreatChance = 0x3e4ccccd;
	apThis->fDodgeThreatChance = 0x3e4ccccd;
	apThis->fEvadeThreatChance = 0x3e4ccccd;
	return apThis;
}
}   // namespace ns_CombatStyleGeneralData_ctor

// @f4 0x14030ec80  shared/tesforms/objects/TESCombatStyle.cpp:54
struct CombatStyleMeleeData_ctor_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" CombatStyleMeleeData_ctor_Struct* CombatStyleMeleeData_ctor(CombatStyleMeleeData_ctor_Struct* self)
{
    self->unk00 = 0x3F800000U;
    self->unk04 = 0x3F800000U;
    self->unk08 = 0x3F800000U;
    self->unk0c = 0x3F800000U;
    self->unk10 = 0x3F800000U;
    self->unk14 = 0x3F800000U;
    self->unk18 = 0x3F800000U;
    self->unk1c = 0x3DCCCCCDU;
    self->unk20 = 0x3F800000U;
    self->unk24 = 0x3F800000U;
    return self;
}

// @f4 0x14030ecd0  shared/tesforms/objects/TESCombatStyle.cpp:76
namespace ns_CombatStyleRangedData_ctor {
struct CombatStyleRangedData
{
    CombatStyleRangedData* CombatStyleRangedData_ctor();

    uint32_t fAccuracyMult; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f400000.
CombatStyleRangedData* CombatStyleRangedData::CombatStyleRangedData_ctor()
{
    fAccuracyMult = 0x3f400000;
    return this;
}
}   // namespace ns_CombatStyleRangedData_ctor

// @f4 0x14030ece0  shared/tesforms/objects/TESCombatStyle.cpp:89
struct CombatStyleCloseRangeData_ctor_Struct
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    float unk28;
};

extern "C" CombatStyleCloseRangeData_ctor_Struct* CombatStyleCloseRangeData_ctor(CombatStyleCloseRangeData_ctor_Struct* self)
{
    self->unk00 = 0.2f;
    self->unk04 = 0.2f;
    self->unk08 = 0.2f;
    self->unk0c = 0.2f;
    self->unk10 = 0x3e4ccccd;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk24 = 1;
    self->unk28 = 0.5f;
    return self;
}

// @f4 0x14030ed30  shared/tesforms/objects/TESCombatStyle.cpp:112
namespace ns_CombatStyleLongRangeData_ctor {
struct CombatStyleLongRangeData
{
	unsigned int fStrafeMult;
	unsigned int fAdjustRangeMult;
	unsigned int fCrouchMult;
	unsigned int fWaitMult;
	unsigned int fRangeMult;
};


CombatStyleLongRangeData* CombatStyleLongRangeData_ctor(CombatStyleLongRangeData* apThis)
{
	apThis->fStrafeMult = 0x3f000000;
	apThis->fAdjustRangeMult = 0x3f000000;
	apThis->fCrouchMult = 0x3f000000;
	apThis->fWaitMult = 0x3f000000;
	apThis->fRangeMult = 0x3f000000;
	return apThis;
}
}   // namespace ns_CombatStyleLongRangeData_ctor

// @f4 0x14030ed60  shared/tesforms/objects/TESCombatStyle.cpp:129
namespace ns_CombatStyleCoverData_ctor {
struct CombatStyleCoverData
{
    CombatStyleCoverData* CombatStyleCoverData_ctor();

    uint32_t fCoverSearchDistanceMult; // 0x00
};

// Constructor: sets the field at 0x0 to 0x3f000000.
CombatStyleCoverData* CombatStyleCoverData::CombatStyleCoverData_ctor()
{
    fCoverSearchDistanceMult = 0x3f000000;
    return this;
}
}   // namespace ns_CombatStyleCoverData_ctor

// @f4 0x14030ed70  shared/tesforms/objects/TESCombatStyle.cpp:142
namespace ns_CombatStyleFlightData_ctor {
struct CombatStyleFlightData
{
	unsigned int fHoverChance;
	unsigned int fDiveBombChance;
	unsigned int fGroundAttackChance;
	unsigned int fHoverTimeMult;
	unsigned int fGroundAttackTimeMult;
	unsigned int fPerchAttackChance;
	unsigned int fPerchAttackTimeMult;
	unsigned int fFlyingAttackChance;
};


CombatStyleFlightData* CombatStyleFlightData_ctor(CombatStyleFlightData* apThis)
{
	apThis->fHoverChance = 0x3f000000;
	apThis->fDiveBombChance = 0x3f800000;
	apThis->fGroundAttackChance = 0x3f000000;
	apThis->fHoverTimeMult = 0x3f000000;
	apThis->fGroundAttackTimeMult = 0x3f000000;
	apThis->fPerchAttackChance = 0x3f000000;
	apThis->fPerchAttackTimeMult = 0x3f000000;
	apThis->fFlyingAttackChance = 0x3f400000;
	return apThis;
}
}   // namespace ns_CombatStyleFlightData_ctor

// @f4 0x14030efa0  shared/tesforms/objects/TESCombatStyle.cpp:163
extern void *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
inline bool IsRegistryInitialized(const void *object) {
  return (*reinterpret_cast<const uint32_t *>(
              static_cast<const uint8_t *>(object) + 0x10) >>
          3) &
         1;
}
// src: reasoned — retrieves the selected registry object only after
// initialization.
void *GetInitializedRegistryObject25() {
  if (IsRegistryInitialized(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance())) {
    return *reinterpret_cast<void **>(static_cast<uint8_t *>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) +
                                      0xE8);
  }
  return 0;
}

// @f4 0x14030efe0  shared/tesforms/objects/TESCombatStyle.cpp:183
namespace ns_TESCombatStyle_InitializeData {
struct CombatStyleGeneralData {
    uint8_t bytes[0x5C];
};

struct CombatStyleCloseRangeData {
    uint8_t bytes[0x2C];
};

struct CombatStyleLongRangeData {
    uint8_t bytes[0x10];
};

struct CombatStyleFlightData {
    uint8_t bytes[0x24];
};

class TESCombatStyle;

struct DefaultCombatStyleInfo {
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint8_t unk14[0xD4];
    TESCombatStyle* defaultStyle;

    bool HasDefaultStyle() const {
        return bit3 != 0;
    }
};

extern "C" DefaultCombatStyleInfo* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class TESCombatStyle {
public:
    uint8_t unk08[0x18];
    CombatStyleGeneralData data20;
    CombatStyleCloseRangeData data7C;
    CombatStyleLongRangeData dataA8;
    uint32_t LongRangeData_fRangeMult;
    uint32_t CoverData_fCoverSearchDistanceMult;
    CombatStyleFlightData dataC0;

    virtual void InitializeData();
};

void TESCombatStyle::InitializeData() {
    if (BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->HasDefaultStyle()) {
        TESCombatStyle* def = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->defaultStyle;
        if (def) {
            data20 = def->data20;
            data7C = def->data7C;
            dataA8 = def->dataA8;
            LongRangeData_fRangeMult = def->LongRangeData_fRangeMult;
            CoverData_fCoverSearchDistanceMult = def->CoverData_fCoverSearchDistanceMult;
            dataC0 = def->dataC0;
        }
    }
}
}   // namespace ns_TESCombatStyle_InitializeData

// @f4 0x14030f140  shared/tesforms/objects/TESCombatStyle.cpp:203
namespace ns_TESCombatStyle_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_CSGD = 0x44475343,
    CHUNK_CSME = 0x454D5343,
    CHUNK_CSRA = 0x41525343,
    CHUNK_CSCR = 0x52435343,
    CHUNK_CSLR = 0x524C5343,
    CHUNK_CSCV = 0x56435343,
    CHUNK_CSFL = 0x4C465343,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID



class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// src: RTTI (TESCombatStyle)
class TESCombatStyle : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    CombatStyleGeneralData m_generalData;       // 20
    CombatStyleMeleeData m_meleeData;           // 50
    CombatStyleRangedData m_rangedData;         // 78
    CombatStyleCloseRangeData m_closeRangeData; // 7c
    CombatStyleLongRangeData m_longRangeData;   // a8
    CombatStyleCoverData m_coverData;           // bc
    CombatStyleFlightData m_flightData;         // c0
    uint32_t m_flags;                           // e0
};

// src: symbol map (TESCombatStyle::Load)
bool TESCombatStyle::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x53)
        return false;
    ClearData();
    LoadForm(apFile);
    SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_CSGD:
            apFile->GetChunkData(&m_generalData, sizeof(m_generalData));
            break;
        case CHUNK_CSME:
            apFile->GetChunkData(&m_meleeData, sizeof(m_meleeData));
            break;
        case CHUNK_CSRA:
            apFile->GetChunkData(&m_rangedData, sizeof(m_rangedData));
            break;
        case CHUNK_CSCR:
            apFile->GetChunkData(&m_closeRangeData, sizeof(m_closeRangeData));
            break;
        case CHUNK_CSLR:
            apFile->GetChunkData(&m_longRangeData, sizeof(m_longRangeData));
            break;
        case CHUNK_CSCV:
            apFile->GetChunkData(&m_coverData, sizeof(m_coverData));
            break;
        case CHUNK_CSFL:
            apFile->GetChunkData(&m_flightData, sizeof(m_flightData));
            break;
        case CHUNK_DATA:
            apFile->GetChunkData(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_TESCombatStyle_Load

// @f4 0x14030f3e0  shared/tesforms/objects/TESCombatStyle.cpp:370
// The debug text output: a column/line break and formatted lines.
class DebugTextOutput
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void Break(int column, int lines);
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void Print(int column, int lines, const char* format, ...);
};

// The combat style form: its name and its dueling/flanking flag.
class StyleForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual const char* GetEditorID();   // 0x1d0

    uint8_t unk008[0xe0 - 0x08];
    uint8_t flags;                       // 0xe0
};

// One named combat style setting and the function that reads it.
struct StyleSetting
{
    const char* name;
    float (*get)(StyleForm* style);
};

extern StyleSetting GeneralMembers[];   // general
extern StyleSetting MeleeMembers[];   // melee
extern StyleSetting RangedMembers[];   // ranged
extern StyleSetting CloseRangeMembers[];   // close range
extern StyleSetting LongRangeMembers[];   // long range
extern StyleSetting CoverMembers[];   // cover
extern StyleSetting FlightMembers[];   // flight
extern uint32_t uiGeneralMemberCount;
extern uint32_t uiMeleeMemberCount;
extern uint32_t uiRangedMemberCount;
extern uint32_t uiCloseRangeMemberCount;
extern uint32_t uiLongRangeMemberCount;
extern uint32_t uiCoverMemberCount;
extern uint32_t uiFlightMemberCount;

// Prints a combat style's settings, group by group, to the debug text output.
void TESCombatStyle_DisplayDebugText(StyleForm* style, DebugTextOutput* output)
{
    output->Print(0, 1, "COMBAT STYLE: %s", style->GetEditorID());
    output->Break(0, 1);
    output->Break(2, 2);
    output->Break(1, 2);

    output->Print(0, 1, "General:");
    for (uint32_t i = 0; i < uiGeneralMemberCount; ++i)
        output->Print(0, 1, "%s: %.2f", GeneralMembers[i].name, GeneralMembers[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Melee:");
    for (uint32_t i = 0; i < uiMeleeMemberCount; ++i)
        output->Print(0, 1, "%s: %.2f", MeleeMembers[i].name, MeleeMembers[i].get(style));
    output->Break(0, 1);

    output->Print(0, 1, "Ranged:");
    for (uint32_t i = 0; i < uiRangedMemberCount; ++i)
        output->Print(0, 1, "%s: %.2f", RangedMembers[i].name, RangedMembers[i].get(style));
    output->Break(0, 1);

    output->Print(2, 1, "Close Range( %s ):", (style->flags & 1) ? "Dueling" : "Flanking");
    for (uint32_t i = 0; i < uiCloseRangeMemberCount; ++i)
        output->Print(2, 1, "%s: %.2f", CloseRangeMembers[i].name, CloseRangeMembers[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Long Range:");
    for (uint32_t i = 0; i < uiLongRangeMemberCount; ++i)
        output->Print(2, 1, "%s: %.2f", LongRangeMembers[i].name, LongRangeMembers[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Cover:");
    for (uint32_t i = 0; i < uiCoverMemberCount; ++i)
        output->Print(2, 1, "%s: %.2f", CoverMembers[i].name, CoverMembers[i].get(style));
    output->Break(2, 1);

    output->Print(2, 1, "Flight:");
    for (uint32_t i = 0; i < uiFlightMemberCount; ++i)
        output->Print(2, 1, "%s: %.2f", FlightMembers[i].name, FlightMembers[i].get(style));
    output->Break(2, 1);
}

// @f4 0x14030f860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESCombatStyle_lambda_f9045d47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESCombatStyle_lambda_f9045d47_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESCombatStyle_lambda_f9045d47_operator_call

// @f4 0x14030f8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESCombatStyle_lambda_0afd1125_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESCombatStyle_lambda_0afd1125_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESCombatStyle_lambda_0afd1125_operator_call

// @f4 0x14030f970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCombatStyle_lambda_cfd9703b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESCombatStyle_lambda_cfd9703b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESCombatStyle_lambda_cfd9703b_operator_call

// @f4 0x14030f9c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESCombatStyle_lambda_cfd9703b_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14030fa40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCombatStyle_lambda_1b02b3ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESCombatStyle_lambda_1b02b3ce_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESCombatStyle_lambda_1b02b3ce_operator_call

// @f4 0x14030fa60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESCombatStyle_lambda_1b02b3ce_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESCombatStyle_lambda_1b02b3ce_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESCombatStyle_lambda_1b02b3ce_helper_func_cdecl

// @f4 0x14030fb00  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESCombatStyle_83_ctor {
class TESCombatStyle;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESCombatStyle, 83>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(83, this);
}
}   // namespace ns_ConcreteFormFactory_TESCombatStyle_83_ctor

// @f4 0x14030fb70  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESCombatStyle_83_dtor {
class TESCombatStyle;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(83);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESCombatStyle_83_dtor

// @f4 0x14030fbd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESCombatStyle_83_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* ConcreteFormFactory_TESCombatStyle_83_scalar_deleting_dtor(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESCombatStyle_83_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fc40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESCombatStyle;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESCombatStyle, 83>* ConcreteObjectFormFactory_TESCombatStyle_83_25_4_scalar_deleting_dtor(ConcreteFormFactory<TESCombatStyle, 83>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESCombatStyle, 83>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030fcb0
namespace ns_TESCombatStyle_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (TESCombatStyle, vtable slot 0 is its scalar deleting destructor)
class TESCombatStyle
{
public:
	virtual ~TESCombatStyle() { TESForm_dtor(this); }

	void* TESCombatStyle_scalar_deleting_dtor(unsigned int flags);
};

void* TESCombatStyle::TESCombatStyle_scalar_deleting_dtor(unsigned int flags)
{
	this->TESCombatStyle::~TESCombatStyle();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TESCombatStyle_scalar_deleting_dtor

// @f4 0x14030fd10  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESCombatStyle_83_Create {
class MemoryManager;
class TESCombatStyle;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESCombatStyle* TESCombatStyle_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)> {
public:
    virtual TESCombatStyle* Create();
};

// src: RTTI identifies the form factory specialization.
TESCombatStyle* ConcreteFormFactory<TESCombatStyle, static_cast<ENUM_FORM_ID>(83)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xe8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESCombatStyle_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESCombatStyle_83_Create

// @f4 0x14030fd60  shared/formcomponents/TESForm.h:219
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESCombatStyleFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x53);
}

// @f4 0x14030fd70  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESCombatStyle_83_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESCombatStyle_83_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESCombatStyle_83_GetFormName

// @f4 0x14030fd80  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESCombatStyle factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESCombatStyleFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectCategory

// @f4 0x14030fd90  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectName

// @f4 0x14030fda0  shared/formcomponents/TESForm.h:234
class CombatStyleFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectType() const;
};

unsigned int CombatStyleFormFactory::ConcreteObjectFormFactory_TESCombatStyle_83_25_4_GetObjectType() const
{
    return 0x19;
}

// @f4 0x14030fdb0  shared/tesforms/objects/TESCombatStyle.h:190
namespace ns_TESCombatStyle_QCloseRangeData {
struct CombatStyleCloseRangeData;
struct TESCombatStyle {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t RangedData;
    uint8_t unk7C;
    void* QCloseRangeData();
};

void* TESCombatStyle::QCloseRangeData() {
    return &unk7C;
}
}   // namespace ns_TESCombatStyle_QCloseRangeData

// @f4 0x14030fdc0  shared/tesforms/objects/TESCombatStyle.h:192
namespace ns_TESCombatStyle_QCoverData {
    struct TESCombatStyle { char m_pad[1];
    TESCombatStyle* QCoverData();
};
TESCombatStyle* TESCombatStyle::QCoverData() { return (TESCombatStyle*)(this + 0xbc); }
}   // namespace ns_TESCombatStyle_QCoverData

// @f4 0x14030fdd0  shared/tesforms/objects/TESCombatStyle.h:322
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtE0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[56] & mask) != 0;
}

// @f4 0x14030fde0  shared/tesforms/objects/TESCombatStyle.h:323
namespace ns_TESCombatStyle_QFlags {
struct TESCombatStyle {
    char m_pad[0xe0];
    int uiFlags;
    int QFlags();
};

int TESCombatStyle::QFlags() { return uiFlags; }
}   // namespace ns_TESCombatStyle_QFlags

// @f4 0x14030fdf0  shared/tesforms/objects/TESCombatStyle.h:193
namespace ns_TESCombatStyle_QFlightData {
    struct TESCombatStyle { char m_pad[1];
    TESCombatStyle* QFlightData();
};
TESCombatStyle* TESCombatStyle::QFlightData() { return (TESCombatStyle*)(this + 0xc0); }
}   // namespace ns_TESCombatStyle_QFlightData

// @f4 0x14030fe00  shared/tesforms/objects/TESCombatStyle.h:187
namespace ns_TESCombatStyle_QGeneralData {
struct CombatStyleGeneralData;
struct TESCombatStyle {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
    void* QGeneralData();
};

void* TESCombatStyle::QGeneralData() {
    return &unk20;
}
}   // namespace ns_TESCombatStyle_QGeneralData

// @f4 0x14030fe10  shared/tesforms/objects/TESCombatStyle.h:191
    struct TESCombatStyle { char m_pad[1];
    TESCombatStyle* QLongRangeData();
};
TESCombatStyle* TESCombatStyle::QLongRangeData() { return (TESCombatStyle*)(this + 0xa8); }

// @f4 0x14030fe20  shared/tesforms/objects/TESCombatStyle.h:188
namespace ns_TESCombatStyle_QMeleeData {
struct CombatStyleMeleeData;
struct TESCombatStyle {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
    void* QMeleeData();
};

void* TESCombatStyle::QMeleeData() {
    return &unk50;
}
}   // namespace ns_TESCombatStyle_QMeleeData

// @f4 0x14030fe30  shared/tesforms/objects/TESCombatStyle.h:189
namespace ns_TESCombatStyle_QRangedData {
struct CombatStyleRangedData;
struct TESCombatStyle {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint8_t unk78;
    void* QRangedData();
};

void* TESCombatStyle::QRangedData() {
    return &unk78;
}
}   // namespace ns_TESCombatStyle_QRangedData

// @f4 0x1429c3320  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESCombatStyle[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESCombatStyle()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESCombatStyle, 0);
}

// @f4 0x1429c3330  shared/tesforms/objects/TESCombatStyle.cpp:23
extern void* sCombatStyleFactory;
extern void* ConcreteObjectFormFactory_TESCombatStyle_83_25_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sCombatStyleFactory();
int atexit_atonexit(void (*apFunc)());

void init_sCombatStyleFactory()
{
	IFormFactory_RegisterFormFactory(0x53, &sCombatStyleFactory);
	sCombatStyleFactory = ConcreteObjectFormFactory_TESCombatStyle_83_25_4_vftable;
	atexit_atonexit(atexit_sCombatStyleFactory);
}

// @f4 0x142b63c30
namespace ns_atexit_sCombatStyleFactory {
class TESForm_ctor_;
class TESCombatStyle;

void IFormFactory_UnregisterFormFactory(uint8_t formType) throw();
void IFormFactory_dtor(void* factory) throw();

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    ConcreteFormFactory() throw()
    {
        IFormFactory_UnregisterFormFactory(TypeID);
        IFormFactory_dtor(this);
    }
    virtual TESForm_ctor_* Create();
};


extern ConcreteFormFactory<TESCombatStyle, 0x53> sCombatStyleFactory;

void atexit_sCombatStyleFactory()
{
    new (&sCombatStyleFactory) ConcreteFormFactory<TESCombatStyle, 0x53>();
}
}   // namespace ns_atexit_sCombatStyleFactory
