// TutorialMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/GameMenuBase.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class UIMessage;

class TutorialMenu : public GameMenuBase
{
public:
    virtual ~TutorialMenu();
    virtual int ProcessMessage(UIMessage &);
    static void OpenTutorialMenu(int);
    static void SaveGame(BGSSaveGameBuffer *);
    static void LoadGame(BGSLoadGameBuffer *);
    static void Revert(BGSLoadGameBuffer *);
};   // 0xe0
