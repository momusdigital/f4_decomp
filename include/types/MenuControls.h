// MenuControls: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "shared/BSInputEventUser.h"
#include "types/BSInputEventReceiver.h"

struct CameraZoomHandler;
struct ClickHandler;
struct DisconnectHandler;
struct GFxConvertHandler;
class InputEvent;
struct MenuOpenHandler;
struct PipboyHandler;
struct QuickSaveLoadHandler;
struct ScreenshotHandler;

class BSInputEventUser;
class MenuControls : public BSInputEventReceiver, public BSTSingletonSDM<MenuControls,BSTSingletonSDMOpStaticBuffer>
{
public:
    void ForcePauseGame();
    void ForceResumeGame();
    virtual void PerformInputProcessing(const InputEvent *);
    void RegisterHandlers();
    void UnregisterHandlers();

    BSTArray<BSInputEventUser *,BSTArrayHeapAllocator> HandlersA;   // 0x18
    GFxConvertHandler *pConvertHandler;   // 0x30
    DisconnectHandler *pDisconnectHandler;   // 0x38
    ClickHandler *pClickHandler;   // 0x40
    QuickSaveLoadHandler *pQuickSaveLoadHandler;   // 0x48
    MenuOpenHandler *pMenuOpenHandler;   // 0x50
    ScreenshotHandler *pScreenshotHandler;   // 0x58
    CameraZoomHandler *pCameraZoomHandler;   // 0x60
    PipboyHandler *pPipboyHandler;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsScreenshotQueued();
    bool IsMultiScreenshotQueued();
    bool QueueScreenshot();
    void RegisterHandler(BSInputEventUser *);
    void UnregisterHandler(BSInputEventUser *);
};   // 0x70
