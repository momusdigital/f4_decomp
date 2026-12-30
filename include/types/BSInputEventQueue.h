// BSInputEventQueue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "types/ButtonEvent.h"
#include "types/CharacterEvent.h"
#include "types/CursorMoveEvent.h"
#include "types/DeviceConnectEvent.h"
#include "types/KinectEvent.h"
#include "types/MouseMoveEvent.h"
#include "types/ThumbstickEvent.h"

class BSInputEventReceiver;
class InputEvent;

class BSFixedString;
class BSInputEventQueue : public BSTSingletonSDM<BSInputEventQueue,BSTSingletonSDMOpStaticBuffer>
{
public:
    void StartInputProcessing(BSInputEventReceiver &);
    void RestartTimeCount(BSInputEventReceiver &);
    void AddButtonEvent(int, int, int, float, float);
    void AddMouseMoveEvent(int, int, int);
    void AddCursorMoveEvent(int, int, int);
    void AddConnectEvent(int, int, bool);

    ButtonEvent ButtonEventsA[30];   // 0x8
    CharacterEvent CharEventsA[15];   // 0x788
    MouseMoveEvent MouseEventsA[3];   // 0xa58
    CursorMoveEvent CursorEventsA[3];   // 0xb18
    ThumbstickEvent ThumbstickEventsA[6];   // 0xbd8
    DeviceConnectEvent ConnectEventsA[3];   // 0xd88
    KinectEvent KinectEventsA[3];   // 0xe18
    BSReadWriteLock InputLock;   // 0xed8
    InputEvent *pQueueHead;   // 0xee0
    InputEvent *pQueueTail;   // 0xee8
    unsigned int uiEventTimeCounter;   // 0xef0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddCharEvent(unsigned int);
    void AddThumbstickEvent(int, int, float, float, int, int);
    void AddKinectEvent(const BSFixedString &, const BSFixedString &);
    InputEvent *GetQueueHead(unsigned int &);
    void PushOntoInputQueue(InputEvent *);
};   // 0xef8
