// hkVector4d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuadDouble64.h"

class hkBool;
class hkMatrix3d;
class hkQTransformd;
class hkQsTransformd;
class hkQuaterniond;
class hkSimdDouble64;
class hkTransformd;
class hkVector4dComparison;

class hkVector4d
{
public:
    const hkVector4dComparison greaterEqual(const hkVector4d &) const;
    void _setRotatedDir(const hkQuaterniond &, const hkVector4d &);
    void _setRotatedDir(const hkMatrix3d &, const hkVector4d &);
    void _setTransformedPos(const hkQTransformd &, const hkVector4d &);
    void _setTransformedPos(const hkQsTransformd &, const hkVector4d &);
    void _setTransformedPos(const hkTransformd &, const hkVector4d &);
    const hkSimdDouble64 distanceToSquared(const hkVector4d &) const;
    hkSimdDouble64 lengthSquared3() const;
    hkBool isOk3() const;
    hkBool isOk4() const;

    hkQuadDouble64 m_quad;   // 0x0
};   // 0x20
