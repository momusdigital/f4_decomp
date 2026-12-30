// MultiActivateManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"

class MenuOpenCloseEvent;
struct PickRefUpdateEvent;

class MultiActivateManager : public BSTSingletonSDM<MultiActivateManager,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PickRefUpdateEvent>
{
public:
    // src: PC_PDB_2019
    enum BUTTON_INDEX
    {
        BTN_A,
        BTN_B,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X,
        BTN_Y,
        BTN_COUNT,
    };

    virtual ~MultiActivateManager();
    virtual int ProcessEvent(const PickRefUpdateEvent &, BSTEventSource<PickRefUpdateEvent> *);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    void OnButtonRelease(int);
    void ClearButtons();

    BSReadWriteLock RWLock;   // 0x14
    __declspec(align(8)) uint8_t UsersList[0x18];   // BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeap, 0x20
    __declspec(align(8)) uint8_t ButtonsDataA[0x90];   // BSTSmallArray<MultiActivateManager::ButtonInfo,4>, 0x38
    __declspec(align(8)) uint8_t UseRollover[0x18];   // BSTValueEventSource<MultiActivateUseRolloverEvent>, 0xc8
    bool ButtonsActive;   // 0xe0
    bool ButtonsDirty;   // 0xe1
};   // 0xe8
