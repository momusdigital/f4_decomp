#include "f4_common.h"
#include "types/BSInputDeviceManager.h"
#include "types/BSInputEventQueue.h"
#include "types/BSInputEventReceiver.h"
#include "types/UI.h"

class BSFaceGenManager;
class BSSystemUtility;
class GameUIModel;
class LoadingMenu;
class PipboyCompanionService;
class PipboyInventoryData;
namespace BSGraphics {
class Context;
class Renderer;
}
namespace JobListManager {
class ServingThread;
}
namespace BSSystemFileStreamer { void EnableBulkLoading(bool); }
namespace BSMusicManager { void Update(); }
namespace BSGraphics {
class Renderer {
public:
    void Begin(unsigned int);
    void End();
    void SetContext(::BSGraphics::Context *);
};
}
namespace JobListManager {
class ServingThread {
private:
    void DisplayLoadingScreen();
};
}
class BSFaceGenManager {
public:
    void UpdatePendingCustomizationTextures();
};
class BSSystemUtility {
public:
    static ::BSSystemUtility & QInstance();
    bool GetUserSignedIn() const;
};
class GameUIModel {
public:
    void UpdateSaveLoadMessage();
};
class LoadingMenu {
public:
    static void Render();
};
class PipboyCompanionService {
public:
    static void Update();
    void SendDataUpdate();
};
class PipboyInventoryData {
public:
    void RepopulateItemCards(bool);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MenuControls;
extern int64_t BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_GameUIModel;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern float appTimer_fRealTimeDelta;
extern uint8_t BSGraphics_gRenderer;
extern __declspec(thread) uint32_t etMemContextS;

uint8_t BSGraphics_Renderer_Lock(uint8_t *);
uint8_t BSGraphics_Renderer_Unlock(uint8_t *);

uint8_t BSSystemUtility_Update(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140cbfe30
void JobListManager::ServingThread::DisplayLoadingScreen()
{
    uint8_t *self = (uint8_t *)this;
    int v2;
    bool v4;
    uint8_t *v5;

    MemoryContextScope ctx0(0x45);
    ::BSSystemFileStreamer::EnableBulkLoading(true);
    v2 = *(int *)(self + 0x68);
    while ((v2 == 2 && (v5 = ((uint8_t *)&(::BSSystemUtility::QInstance())), v5[0xbd] == (uint8_t)0x0))) {
        v5 = ((uint8_t *)&(::BSSystemUtility::QInstance()));
        BSSystemUtility_Update(v5);
        v5 = ((uint8_t *)&(::BSSystemUtility::QInstance()));
        if (((v5[0xe4] == (uint8_t)0x0) || (v4 = ((::BSSystemUtility *)(v5))->GetUserSignedIn(), v4)) && (::PipboyCompanionService::Update(), BSTSingletonSDMBase_pinstanceS_PipboyCompanionService != (uint8_t *)0x0)) {
            ((::PipboyCompanionService *)(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService))->SendDataUpdate();
        }
        ((::GameUIModel *)(BSTSingletonSDMBase_pinstanceS_GameUIModel))->UpdateSaveLoadMessage();
        ((::BSInputEventQueue *)(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue))->StartInputProcessing(*(::BSInputEventReceiver *)(BSTSingletonSDMBase_pinstanceS_MenuControls));
        ((::BSInputEventQueue *)(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue))->StartInputProcessing(*(::BSInputEventReceiver *)(BSTSingletonSDMBase_pinstanceS_MenuCursor));
        ((::BSInputEventQueue *)(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue))->StartInputProcessing(*(::BSInputEventReceiver *)(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
        ((::PipboyInventoryData *)((uint8_t *)(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0x358)))->RepopulateItemCards(true);
        ((::UI *)(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer))->ProcessMessages();
        ((::UI *)(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer))->AdvanceMenus();
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        ((::BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->Begin(0);
        ((::BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->SetContext((::BSGraphics::Context *)((uint8_t *)0x0));
        ::LoadingMenu::Render();
        if (BSTSingletonSDMBase_pinstanceS_BSFaceGenManager != (uint8_t *)0x0) {
            BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
            ((::BSFaceGenManager *)(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager))->UpdatePendingCustomizationTextures();
            BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        }
        ((::BSGraphics::Renderer *)((uint8_t *)&BSGraphics_gRenderer))->End();
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        ::BSMusicManager::Update();
        ((::BSInputDeviceManager *)(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager))->PollInputDevices(appTimer_fRealTimeDelta);
        v2 = *(int *)(self + 0x68);
    }
    ::BSSystemFileStreamer::EnableBulkLoading(false);
    return;
}
