// PlayBinkMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/GameMenuBase.h"

struct BinkMovieStoppedPlayingEvent;
class InputEvent;
class UIMessage;

class PlayBinkMenu : public GameMenuBase, public BSTEventSink<BinkMovieStoppedPlayingEvent>
{
public:
    virtual ~PlayBinkMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual int ProcessEvent(const BinkMovieStoppedPlayingEvent &, BSTEventSource<BinkMovieStoppedPlayingEvent> *);

    unsigned __int64 LastAdvanceMovieTime;   // 0xe8
    unsigned __int64 TimeButtonWasPressed;   // 0xf0
    __declspec(align(8)) uint8_t MenuInitData[0x10];   // const nsPlayBinkMenu::InitData, 0xf8
};   // 0x108
