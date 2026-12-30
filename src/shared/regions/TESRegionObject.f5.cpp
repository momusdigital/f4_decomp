// Functions of shared/regions/TESRegionObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <math.h>
#include <new>
#include "types/TESRegionObjectBase.h"

// @f4 0x140294790  shared/regions/TESRegionObject.cpp:61
extern float flastXDim;  // flastXDim
extern float flastYDim;  // flastYDim
extern float fLastDiagonalDim;  // fLastDiagonalDim

class TESBoundObject : public TESForm {};


class TESRegionObject;

class TESRegionObjectList : public BSSimpleList<TESRegionObject*>
{
public:
    virtual ~TESRegionObjectList();
    TESRegionObjectList(bool);
    bool bUnknown18;  // meaning unknown
    uint32_t uiUnknown1C;  // meaning unknown
};

class TESRegionObject : public TESRegionObjectBase
{
public:
    TESRegionObject(TESRegionObject* apParent, TESForm* apForm, short asRadius);
    void ConstrainData();

    TESForm* pForm;
    struct REGION_OBJECT_DATA
    {
        float fUnknown10;  // meaning unknown
        uint8_t cUnknown14;  // meaning unknown
        uint8_t cUnknown15;  // meaning unknown
        uint8_t cUnknown16;  // meaning unknown
        uint8_t cUnknown17;  // meaning unknown
        uint16_t sUnknown18;  // meaning unknown
        uint16_t sUnknown1A;  // meaning unknown
        float fUnknown1C;  // meaning unknown
        float fUnknown20;  // meaning unknown
        float fUnknown24;  // meaning unknown
        float fUnknown28;  // meaning unknown
        float fUnknown2C;  // meaning unknown
        float fUnknown30;  // meaning unknown
        uint16_t sUnknown34;  // meaning unknown
        uint32_t uiUnknown38;  // meaning unknown
    } Data;
    TESRegionObjectList* pChildren;
    TESRegionObject* pParent;
};

// src: PC_PDB_2019 0x140294790
TESRegionObject::TESRegionObject(TESRegionObject* apParent, TESForm* apForm, short asRadius)
    : pForm(apForm)
{
    Data.fUnknown10 = 30.0f;
    Data.cUnknown14 = 0;
    Data.cUnknown15 = 0;
    Data.cUnknown16 = 90;
    Data.cUnknown17 = 0;
    Data.sUnknown18 = 512;
    Data.fUnknown1C = 0.0f;
    Data.fUnknown20 = 200000.0f;
    Data.fUnknown24 = 0.0f;
    Data.fUnknown28 = 0.0f;
    Data.fUnknown2C = 0.0f;
    Data.fUnknown30 = 0.0f;
    Data.sUnknown34 = 0;
    Data.uiUnknown38 = 0xffffff;

    if (asRadius >= 0)
        Data.sUnknown1A = static_cast<uint16_t>(asRadius);
    else
    {
        float diagonal;
        if (!apForm)
            diagonal = 0.0f;
        else if (!dynamic_cast<TESBoundObject*>(apForm))
            diagonal = 0.0f;
        else
        {
            float fXDim = 0.0f;
            float fYDim = 0.0f;
            if (fXDim != flastXDim || fYDim != flastYDim)
            {
                flastXDim = fXDim;
                flastYDim = fYDim;
                fLastDiagonalDim = sqrtf(fXDim * fXDim + fYDim * fYDim);
            }
            diagonal = fLastDiagonalDim;
        }
        Data.sUnknown1A = static_cast<uint16_t>(diagonal * 0.5f);
    }

    void* memory = MemoryManager::Instance().Allocate(sizeof(TESRegionObjectList), 0, false);
    pChildren = memory ? new (memory) TESRegionObjectList(true) : nullptr;
    pParent = apParent;
    BSSimpleList<TESRegionObject*>* node = pChildren;

    if (apParent)
    {
        if (Data.cUnknown15 < apParent->Data.cUnknown15)
            Data.cUnknown15 = apParent->Data.cUnknown15;
        if (Data.cUnknown16 > apParent->Data.cUnknown16)
            Data.cUnknown16 = apParent->Data.cUnknown16;
    }
    for (; node && node->m_item; node = node->m_pkNext)
        node->m_item->ConstrainData();
}
