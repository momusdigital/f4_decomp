// Functions of gamebryo/corelibs/nianimation/NiBoolInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/NiBoolKey.h"
#include "types/NiBoolData.h"

// @f4 0x141c34200  gamebryo/corelibs/nianimation/NiBoolInterpolator.cpp:191
extern unsigned char NiInterpolator_INVALID_BOOL;
int __cdecl NiBoolKey_GenInterp(float fValue, void* uiArg1, unsigned int uiArg2, unsigned int uiArg3,
                                  void* pArg4, unsigned char ucArg5);
struct NiBoolInterpolator
{
    unsigned char prefix[0x10];
    float m_fLastTime;
    unsigned int reserved;
    unsigned char m_bBoolValue;
    NiBoolData* m_spBoolData_m_pObject;
    unsigned char unk14;
    bool __thiscall NiBoolInterpolator_Update_bool(float fValue, int iValue, unsigned char* pOut);
};
bool __thiscall NiBoolInterpolator::NiBoolInterpolator_Update_bool(float fTime, int pkInterpTarget, unsigned char* bValue)

{

    if (m_fLastTime == fTime)

    {

        if (m_bBoolValue == NiInterpolator_INVALID_BOOL)

        {

            *bValue = 0;

            return false;

        }

        *bValue = (m_bBoolValue != 0);

        return true;

    }

    NiBoolData* pData = m_spBoolData_m_pObject;

    if (pData != 0)

    {

        unsigned int uiOther = pData->m_eType;

        unsigned int ItemUpdateArray = pData->m_uiNumKeys;

        unsigned char ucFlag = pData->m_ucKeySize;

        void* uiKey = pData->m_pkKeys;

        if (ItemUpdateArray > 0)

        {

            m_bBoolValue = ((unsigned char)NiBoolKey_GenInterp(fTime, uiKey, uiOther, ItemUpdateArray, &unk14, ucFlag) != 0);

        }

    }

    if (m_bBoolValue == NiInterpolator_INVALID_BOOL)

    {

        *bValue = 0;

        return false;

    }

    *bValue = (m_bBoolValue != 0);

    m_fLastTime = fTime;

    return true;

}
