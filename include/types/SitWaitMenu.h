// SitWaitMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/GameMenuBase.h"

class BSFixedString;
class UIMessage;

class SitWaitMenu : public GameMenuBase
{
public:
    virtual ~SitWaitMenu();
    virtual void OnMenuStackChanged(const BSFixedString &, bool);
    virtual int ProcessMessage(UIMessage &);
    static void OnExitFurniture();
    void UpdateSitWaitVisibility();
    void UpdateSitWaitVisibilityAndInputContext();

    BSTArray<BSFixedString,BSTArrayHeapAllocator> OverridingMenusA;   // 0xe0
};   // 0xf8
