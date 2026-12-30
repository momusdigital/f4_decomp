// BSUIMessageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/IUIMessageData.h"

class BSFixedString;

class BSUIMessageData : public IUIMessageData
{
public:
    virtual ~BSUIMessageData();
    static void SendUIMessage(const BSFixedString &, int, unsigned int);
    static void SendUIStringMessage(const BSFixedString &, int, const BSFixedString &);
    static void SendUIStringBoolMessage(const BSFixedString &, int, const BSFixedString &, bool);
    static void SendUIStringUIntMessage(const BSFixedString &, int, const BSFixedString &, unsigned int);
    static void SendUIStringFloatMessage(const BSFixedString &, int, const BSFixedString &, float);
    static void SendUIBoolMessage(const BSFixedString &, int, bool);
    static void SendUIPtrMessage(const BSFixedString &, int, void *);

    BSStringT<char,-1,DynamicMemoryManagementPol> *pString;   // 0x18
    BSFixedString FixedString;   // 0x20
    union
    {
        unsigned int uiData;   // 0x28
        void *pData;   // 0x28
        float fData;   // 0x28
        bool bData;   // 0x28
    };
};   // 0x30
