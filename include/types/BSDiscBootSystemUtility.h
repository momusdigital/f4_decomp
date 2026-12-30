// BSDiscBootSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSDiscBootSystemUtility
{
public:
    virtual ~BSDiscBootSystemUtility();
    virtual void Initialize(const char *, unsigned int, bool);
    virtual void Destroy();

    char cTitleID[64];   // 0x8
    char cLeadTitleID[64];   // 0x48
    bool bMultilingual;   // 0x88
    int iParentalLevel;   // 0x8c
    bool bAllowDiscEjectChange;   // 0x90
    void *pNotificationCallback;   // function *, 0x98
    bool bDiscBooted;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BSDiscBootSystemUtility &QInstance();
};   // 0xa8
