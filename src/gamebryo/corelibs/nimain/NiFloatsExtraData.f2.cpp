// Functions of gamebryo/corelibs/nimain/NiFloatsExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>
#include "types/NiFloatsExtraData.h"

// @f4 0x141bd1880  gamebryo/corelibs/nimain/NiFloatsExtraData.cpp:155

// Compares count and contents of the float array against another extra-data
// object. A null array on only one side is a difference; both null compares
// equal once the counts are equal.
// src: PC_PDB_2019 0x141bd1880
bool NiFloatsExtraData::IsEqual(NiObject* pObject)
{
    NiFloatsExtraData* pkOther = (NiFloatsExtraData*)pObject;
    if (!pkOther)
        return false;

    if (m_uiSize != pkOther->m_uiSize)
        return false;

    if (m_pfValue && !pkOther->m_pfValue)
        return false;

    if (!m_pfValue && pkOther->m_pfValue)
        return false;

    if (m_pfValue)
    {
        for (unsigned int i = 0; i < m_uiSize; i++)
        {
            if (m_pfValue[i] != pkOther->m_pfValue[i])
                return false;
        }
    }
    return true;
}
