// InternalInertiaTensorComputer: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSimdFloat32.h"
#include "types/hkVector4f.h"

struct hkGeometry;
class hkMatrix3f;
class hkSimdFloat32;
class hkVector4f;

struct InternalInertiaTensorComputer
{
public:
    void computeInertialTensorInternal(const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f &, hkMatrix3f &);
    void compProjectionIntegrals(const hkVector4f *);
    void compFaceIntegrals(const hkVector4f *, const hkVector4f &);
    void compVolumeIntegrals(const hkGeometry *, const hkVector4f &);
    const hkVector4f forwardSubstitute(int, const hkVector4f &) const;
    const hkVector4f backSubstitute(int, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &) const;
    const hkVector4f backSubstitute(int, const hkVector4f &) const;
    static void compGeometryAabb(const float *, int, int, hkVector4f &, hkVector4f &);

    int m_C;   // 0x0
    hkSimdFloat32 m_P1;   // 0x10
    hkSimdFloat32 m_Pab;   // 0x20
    hkSimdFloat32 m_Paab;   // 0x30
    hkSimdFloat32 m_Pabb;   // 0x40
    hkVector4f m_P_a;   // 0x50
    hkVector4f m_P_b;   // 0x60
    hkSimdFloat32 m_Faab;   // 0x70
    hkSimdFloat32 m_Fbbc;   // 0x80
    hkSimdFloat32 m_Fcca;   // 0x90
    hkVector4f m_F_a;   // 0xa0
    hkVector4f m_F_b;   // 0xb0
    hkVector4f m_F_c;   // 0xc0
    hkSimdFloat32 m_T0;   // 0xd0
    hkVector4f m_T1;   // 0xe0
    hkVector4f m_T2;   // 0xf0
    hkVector4f m_TP;   // 0x100
};   // 0x110
