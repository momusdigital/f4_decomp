// BSMsgDialogSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSMsgDialogSystemUtility
{
public:
    virtual ~BSMsgDialogSystemUtility();
    virtual int RunDialog(const char *, int, int, unsigned int);
    virtual void DisplayMessage(const char *, unsigned int);
    virtual void SetProgressBarText(unsigned int, const char *);
    virtual void ResetProgressBar(unsigned int);
    virtual void IncrementProgressBar(unsigned int, unsigned int);
    static BSMsgDialogSystemUtility &QInstance();

    unsigned int iNumProgressBars;   // 0x8
    bool bForceClose;   // 0xc
    void *pIdleCallback;   // function *, 0x10
};   // 0x18
