// src/f4staging/f4blk_140d80000_9_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "AIProcess.h"

// @f4 0x140d89730
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140d89730 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (TESRace: only the head-forward axis word this function reads is known)
class TESRace
{
public:
    unsigned char unk000[0x1d8];
    unsigned int uiHeadAxisFlags;   // 0x1d8: bits 5-6 select the head's forward axis (0 = x, 1 = y, 2 = z, 3 = none)
};

NiAVObject* FUN_140e78520(AIProcess* apProcess);   // src: PC_PDB_2019 (AIProcess::GetTorsoNode)

// src: PC_PDB_2019 (Actor: the members this function uses at their offsets; the virtual is the target)
class Actor
{
public:
    virtual float GetEyeHeading() const;

    TESRace* GetRace() const { return pRace; }
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
    // Q14: the aim heading never reads this function's frame, so the failing checks tail-call it
    __declspec(noalias) float GetAimHeading() const;

    unsigned char unk008[0x2f8];
    AIProcess* pCurrentProcess;   // 0x300
    unsigned char unk308[0x110];
    TESRace* pRace;   // 0x418
};

// src: PC_PDB_2019 0x140d89730
float Actor::GetEyeHeading() const
{
    NiPoint3 eyeVector;
    NiPoint3 headForwardVector;
    // Q14: the node never aliases this function's frame, so the scheduler may store eyeVector.x before the
    // later matrix loads; without __restrict the store waits for the last load through the node
    NiAVObject* __restrict pHeadNode;
    int iEyeAxis;
    float fHeading = 0.0f;
    if (GetCurrentProcess())
    {
        pHeadNode = FUN_140e78520(GetCurrentProcess());
        if (pHeadNode)
        {
            iEyeAxis = (GetRace()->uiHeadAxisFlags >> 5) & 3;
            if (iEyeAxis != 3)
            {
                headForwardVector = NiPoint3::ZERO;
                (&headForwardVector.x)[iEyeAxis] = 1.0f;
                eyeVector = pHeadNode->m_kWorld.m_Rotate * headForwardVector;
                if (eyeVector.x != 0.0f || eyeVector.y != 0.0f)
                {
                    fHeading = eyeVector.GetZAngleFromVector();
                }
            }
            else
            {
                fHeading = GetAimHeading();
            }
        }
        else
        {
            fHeading = GetAimHeading();
        }
    }
    else
    {
        fHeading = GetAimHeading();
    }
    return fHeading;
}
}   // namespace f4m_140d89730
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
