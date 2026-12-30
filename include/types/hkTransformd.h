// hkTransformd: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkRotationd.h"
#include "types/hkVector4d.h"

class hkQuaterniond;
class hkRotationd;
class hkVector4d;

class hkTransformd
{
public:
    void set(const hkRotationd &, const hkVector4d &);
    void set(const hkQuaterniond &, const hkVector4d &);
    void setIdentity();
    const hkVector4d &getTranslation() const;
    hkVector4d &getTranslation();

    hkRotationd m_rotation;   // 0x0
    hkVector4d m_translation;   // 0x60
};   // 0x80
