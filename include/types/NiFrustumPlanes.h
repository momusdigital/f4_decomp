// NiFrustumPlanes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiPlane.h"

class NiCamera;
class NiFrustum;
class NiPlane;
class NiPoint3;
class NiTransform;

class NiFrustumPlanes
{
public:
    void Set(const NiFrustum &, const NiTransform &);
    void Set(const NiCamera &);
    const NiPlane &GetPlane(unsigned int) const;
    void SetPlane(unsigned int, const NiPlane &);
    bool IsPlaneActive(unsigned int) const;
    void EnablePlane(unsigned int);
    void DisablePlane(unsigned int);
    void EnableAllPlanes();
    void CopyToViewOffset(NiFrustumPlanes &, const NiPoint3 &) const;

    NiPlane m_akCullingPlanes[6];   // 0x0
    unsigned int m_uiActivePlanes;   // 0x60
    unsigned int m_uiBasePlaneStates;   // 0x64
    unsigned int m_Pad[2];   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsAnyPlaneActive() const;
    unsigned int GetActivePlaneState() const;
};   // 0x70
