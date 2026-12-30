// TitleSequenceMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class BSFixedString;
class UIMessage;

class TitleSequenceMenu : public GameMenuBase
{
public:
    virtual ~TitleSequenceMenu();
    virtual int ProcessMessage(UIMessage &);
    static void ShowTitleSequenceMenu();
    static void HideTitleSequenceMenu();
    static void StartSequence(const BSFixedString &);
};   // 0xe0
