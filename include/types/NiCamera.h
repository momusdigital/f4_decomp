// NiCamera: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "shared/NiFrustum.h"
#include "shared/NiRect.h"

class NiBound;
class NiCloningProcess;
class NiFrustum;
class NiObject;
class NiPoint2;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiCamera : public NiAVObject
{
public:
    virtual ~NiCamera();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiCamera *, NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    const NiPoint3 &GetWorldLocation() const;
    NiPoint3 GetWorldDirection() const;
    NiPoint3 GetWorldUpVector() const;
    NiPoint3 GetWorldRightVector() const;
    void SetViewFrustum(const NiFrustum &);
    const NiFrustum &GetViewFrustum() const;
    void SetMaxFarNearRatio(float);
    void SetViewPort(const NiRect<float> &);
    const NiRect<float> &GetViewPort() const;
    bool FitNearAndFarToBound(const NiBound &);
    bool LookAtWorldPoint(const NiPoint3 &, const NiPoint3 &);
    bool WindowPointToRay(long, long, NiPoint3 &, NiPoint3 &, float, float) const;
    void ViewPointToRay(float, float, NiPoint3 &, NiPoint3 &) const;
    void ScreenSpaceBoundBound(const NiBound &, NiPoint3 &, NiPoint3 &, float) const;
    void ScreenSpaceBoundBoundNoClip(const NiBound &, NiPoint3 &, NiPoint3 &, float) const;
    void ScreenSpaceBoundSize(const NiBound &, NiPoint2 &, float) const;
    bool WorldPtToScreenPt(const NiPoint3 &, float &, float &, float) const;
    void WorldPtToScreenPtNoClip(const NiPoint3 &, float &, float &, float) const;
    static bool WorldPtToScreenPt3(void *, const NiRect<float> &, const NiPoint3 &, float &, float &, float &, float);
    bool WorldPtToScreenPt3(const NiPoint3 &, float &, float &, float &, float) const;
    float GetLODAdjust() const;
    void WorldToCameraMatrix();
    virtual void UpdateWorldBound();

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;   // 0x160
    float m_fMinNearPlaneDist;   // 0x17c
    float m_fMaxFarNearRatio;   // 0x180
    NiRect<float> m_kPort;   // 0x184
    float m_fLODAdjust;   // 0x194

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AdjustAspectRatio(float, bool);
};   // 0x1a0
