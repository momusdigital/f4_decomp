// NiQuatTransform: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"

class NiMatrix3;
class NiPoint3;
class NiQuaternion;

class NiStream;
class NiQuatTransform
{
public:
    const NiPoint3 &GetTranslate() const;
    void SetTranslate(const NiPoint3 &);
    const NiQuaternion &GetRotate() const;
    void SetRotate(const NiMatrix3 &);
    void SetRotate(const NiQuaternion &);
    float GetScale() const;
    void SetScale(float);
    bool IsTranslateValid() const;
    bool IsRotateValid() const;
    bool IsScaleValid() const;
    bool IsTransformInvalid() const;
    void Invert(NiQuatTransform &) const;
    void HierInvert(NiQuatTransform &) const;
    NiQuatTransform HierApply(const NiQuatTransform &) const;
    void MakeInvalid();
    void SetTranslateValid(bool);
    void SetRotateValid(bool);
    void SetScaleValid(bool);

    NiPoint3 m_kTranslate;   // 0x0
    NiQuaternion m_kRotate;   // 0xc
    float m_fScale;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadBinary(NiStream &);
    void SaveBinary(NiStream &);
};   // 0x20
