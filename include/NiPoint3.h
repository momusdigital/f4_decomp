// NiPoint3.h: the engine's 3D vector (header wave 3, 1 Dec 2026; standards Q5: use it, do not redefine it).
// Layout and class key from PC_PDB_2019: class NiPoint3, 12 bytes, float x, y, z. Of its 44 PDB member functions, these
// are declared (2 Dec 2026, RedWatchWanderer's W006, checked against PC_PDB_2019 and the image's kept copies):
//   - Unitize and GetUnclampedZAngleFromVector, bound to their addresses in the shared symbol map;
//   - the empty default constructor and the three-float constructor. They make NiPoint3 a non-aggregate, so 31 of the
//     tree's units (aggregate initialisers, NiPoint3 in private unions) no longer compile with them, although every unit
//     that compiles gives the same bytes. So they are opt-in: write #define NIPOINT3_SPECIAL_MEMBERS before the first
//     #include (the verifier then files the function in a staging unit of its own that defines it too).
// Opt-in operators (3 Dec 2026): write #define NIPOINT3OPS_SPECIAL_MEMBERS before the first #include (the verifier files the
//   function in a staging unit of its own that defines it too; it works with or without NIPOINT3_SPECIAL_MEMBERS) for the
//   engine's inline operators: == and != (the bodies of the game's kept copies 0x1400ad0e0 and 0x1400ad200, which the game
//   builds with /fp:fast: under /fp:fast they compile to exactly those bytes; under the default /fp:precise the compiler adds
//   the NaN parity checks the kept copies lack, so use the /fp:fast flag set), unary -, binary - and +, * by a float, +=, -=
//   and *= by a float, and float * NiPoint3 (no division: no matched function has one to check it against). With
//   NIPOINT3_SPECIAL_MEMBERS too, the arithmetic ones build their result with the three-float constructor, as the engine
//   does (16 of 16 tree functions that use them compile to their original bytes; the field-by-field form used without the
//   constructors gives 15 of 16). They are opt-in because 1,895 tree units define their own private NiPoint3, most with such
//   operators; a second definition clashes.
// No copy constructor or copy assignment by default: the game copies NiPoint3 as a trivial type (0x1428dadd0, and 51
// tree units change with a member-wise copy constructor). The map names their kept copies (0x140007950, 0x1400079e0).
// Opt-in member-wise copy (7 Dec 2026, 2-CD's request): some callers do use it, e.g. PowerArmorGeometry::InitializePAHUDGeom
// 0x14127b640 passes a named NiPoint3 by value (1133 B with it, 1136 without), and the NiTransform copies of
// PowerArmor::SwitchToPowerArmor 0x1409ccfd0 assign the translation member-wise. Write #define NIPOINT3COPY_SPECIAL_MEMBERS
// before the first #include (the verifier files the function in a staging unit of its own that defines it too) for the
// copy constructor and copy assignment, the bodies of the kept copies 0x140007950 and 0x1400079e0. A declared copy
// constructor removes the implicit default constructor, so without NIPOINT3_SPECIAL_MEMBERS this also declares the game's
// empty one (0x140007970); NiPoint3 is then not an aggregate (no brace initialisers).
// Opt-in math (7 Dec 2026): #define NIPOINT3MATH_SPECIAL_MEMBERS for the inline Length(), Unitize() and UnitizeGetLength()
// (kept copies 0x14000af60, 0x1400269b0, 0x14010d960; Unitize is otherwise declared out of line and bound to its copy). Use
// /fp:fast (the PDB unit set): under /fp:precise sqrtf is a call.
// Members added 10 Dec 2026 (kit 2026-12-10.2; RedWatchWanderer, checked against the PDB and the kept copies):
//   always: Dot(const NiPoint3&) const and operator*(const NiPoint3&) const (both return the dot product; kept copies
//   0x140022d20 and 0x1401d1780), SqrXYLength() const (0x140008960), Cross(const NiPoint3&) const (0x140022b40), and the
//   static constants ZERO (0x145c08da0) and UNIT_Z (0x1438487c0), named in the shared map;
//   with NIPOINT3MATH_SPECIAL_MEMBERS (they need /fp:fast for sqrtps): XYLength() const (0x14024eb80), and with
//   NIPOINT3_SPECIAL_MEMBERS as well, UnitCross(const NiPoint3&) const (0x1400ddc30) and the operator/(float) its body uses.
#pragma once
#include "f4_common.h"
#if defined(NIPOINT3MATH_SPECIAL_MEMBERS)
#include <math.h>
#endif

class NiStream;
class NiTransform;
class NiPoint3A;
class NiPoint3 {
public:
#if defined(NIPOINT3_SPECIAL_MEMBERS)
    NiPoint3() {}                                                                       // 0x140007970
    NiPoint3(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }                  // 0x14000a170
#endif
#if defined(NIPOINT3COPY_SPECIAL_MEMBERS)
#if !defined(NIPOINT3_SPECIAL_MEMBERS)
    NiPoint3() {}                                                                       // 0x140007970
#endif
    NiPoint3(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }                      // 0x140007950
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }   // 0x1400079e0
#endif
#if defined(NIPOINT3MATH_SPECIAL_MEMBERS)
    // opt-in (7 Dec 2026, RedWatchWanderer's 0x141253a80): the engine's inline Length, Unitize and UnitizeGetLength, the bodies of
    // their kept copies (exact under /fp:fast, which gives sqrtps; the proven PDB unit set has it)
    float Length() const { return sqrtf(x * x + y * y + z * z); }                       // kept copy 0x14000af60
    void Unitize() {                                                                    // kept copy 0x1400269b0
        float fLength = Length();
        if (fLength > 1e-06f) { float fRecip = 1.0f / fLength; x *= fRecip; y *= fRecip; z *= fRecip; }
        else { x = 0.0f; y = 0.0f; z = 0.0f; }
    }
    float XYLength() const { return sqrtf(x * x + y * y); }                             // kept copy 0x14024eb80
#if defined(NIPOINT3_SPECIAL_MEMBERS)
    // UnitCross needs the three-float constructor too; its body divides by the length through the engine's operator/
    NiPoint3 operator/(float fScalar) const { float fInvScalar = 1.0f / fScalar; return NiPoint3(x * fInvScalar, y * fInvScalar, z * fInvScalar); }
    NiPoint3 UnitCross(const NiPoint3& pt) const {                                      // kept copy 0x1400ddc30
        NiPoint3 kCross(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
        float fLength = kCross.Length();
        if (fLength > 1e-06f) return kCross / fLength;
        return NiPoint3(0.0f, 0.0f, 0.0f);
    }
#endif
    float UnitizeGetLength() {                                                          // kept copy 0x14010d960
        float fLength = Length();
        if (fLength > 1e-06f) { float fRecip = 1.0f / fLength; x *= fRecip; y *= fRecip; z *= fRecip; return fLength; }
        x = 0.0f; y = 0.0f; z = 0.0f; return 0.0f;
    }
#else
    void Unitize();                                                                     // 0x1400269b0
#endif
    float GetUnclampedZAngleFromVector() const;                                         // 0x141b8f7d0
    float GetZAngleFromVector() const;                                                  // 0x141b8f780 (11 Dec 2026)
    bool IsOk() const;                                                                  // 0x141b8f6d0 (11 Dec 2026)

    // 10 Dec 2026: the PDB's inline products (see the note at the top)
    float Dot(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }          // kept copy 0x140022d20
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }    // kept copy 0x1401d1780
    float SqrXYLength() const { return x * x + y * y; }                                     // kept copy 0x140008960
    NiPoint3 Cross(const NiPoint3& pt) const {                                              // kept copy 0x140022b40
        NiPoint3 kCross; kCross.x = y * pt.z - z * pt.y; kCross.y = z * pt.x - x * pt.z; kCross.z = x * pt.y - y * pt.x; return kCross;
    }
    static const NiPoint3 ZERO;     // 0x145c08da0
    static const NiPoint3 UNIT_Z;   // 0x1438487c0

#if defined(NIPOINT3OPS_SPECIAL_MEMBERS)
    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }                       // kept copy 0x1400ad0e0 (37 bytes)
    bool operator!=(const NiPoint3& pt) const { return !(*this == pt); }                                              // kept copy 0x1400ad200 (44 bytes; !(x == ... && z == ...) written out gives 43)
#if defined(NIPOINT3_SPECIAL_MEMBERS)
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }
#else
    NiPoint3 operator-() const { NiPoint3 r; r.x = -x; r.y = -y; r.z = -z; return r; }
    NiPoint3 operator+(const NiPoint3& pt) const { NiPoint3 r; r.x = x + pt.x; r.y = y + pt.y; r.z = z + pt.z; return r; }
    NiPoint3 operator-(const NiPoint3& pt) const { NiPoint3 r; r.x = x - pt.x; r.y = y - pt.y; r.z = z - pt.z; return r; }
    NiPoint3 operator*(float fScalar) const { NiPoint3 r; r.x = x * fScalar; r.y = y * fScalar; r.z = z * fScalar; return r; }
#endif
    NiPoint3& operator+=(const NiPoint3& pt) { x += pt.x; y += pt.y; z += pt.z; return *this; }
    NiPoint3& operator-=(const NiPoint3& pt) { x -= pt.x; y -= pt.y; z -= pt.z; return *this; }
    NiPoint3& operator*=(float fScalar) { x *= fScalar; y *= fScalar; z *= fScalar; return *this; }
#endif

    float x;
    float y;
    float z;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float SqrLength() const;
    void TransformPoint(const NiTransform &, NiPoint3 &) const;
    bool CloseEnough(const NiPoint3 &, float) const;
    bool CloseEnoughXY(const NiPoint3 &, float) const;
    static void LoadBinary(NiStream &, NiPoint3 *, unsigned int);
    void LoadBinary(NiStream &);
    static void SaveBinary(NiStream &, const NiPoint3 *, unsigned int);
    void SaveBinary(NiStream &) const;
    static void PointsEqualFloatTimesPoints(NiPoint3 *, float, const NiPoint3 *, unsigned int);
    static void PointsPlusEqualFloatTimesPoints(NiPoint3 *, float, const NiPoint3 *, unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void UnitizeVector(NiPoint3A &);
    static void UnitizeVector(NiPoint3 &);
    static void WeightedPointsPlusWeightedPoints(NiPoint3 *, float, const NiPoint3 *, unsigned int);
    static unsigned int *InitSqrtTable();
};
#if defined(NIPOINT3OPS_SPECIAL_MEMBERS)
inline NiPoint3 operator*(float fScalar, const NiPoint3& pt) { NiPoint3 r; r.x = fScalar * pt.x; r.y = fScalar * pt.y; r.z = fScalar * pt.z; return r; }
#endif
