// UIMessage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class IUIMessageData;

class UIMessage
{
public:
    virtual ~UIMessage();
    virtual IUIMessageData *QData();
    virtual const IUIMessageData *QData() const;
    void SetMenuAndType(const BSFixedString &, int);
    int QType() const;
    const BSFixedString &QMenu() const;

    BSFixedString Menu;   // 0x8
    int eType;   // 0x10
};   // 0x18
