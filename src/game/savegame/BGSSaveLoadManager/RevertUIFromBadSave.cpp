#include "f4_common.h"
#include "BSFixedString.h"
#include "types/UI.h"

class BSUIMessageData;
enum UI_MESSAGE_TYPE {};
namespace InterfaceStrings { ::BSFixedString const & QMainMenu(); }
namespace InterfaceStrings { ::BSFixedString const & QPauseMenu(); }
namespace InterfaceStrings { ::BSFixedString const & QPauseMenuBackOutFromLoadGame(); }
namespace InterfaceStrings { ::BSFixedString const & QRefreshMenu(); }
void RevertUIFromBadSave(void);
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(::BSFixedString const &, ::UI_MESSAGE_TYPE, ::BSFixedString const &, bool);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void RevertUIFromBadSave(void)
{
    uint8_t *self;
    bool v2;
    uint8_t *v3;
    uint8_t *v4;

    MemoryContextScope ctx0(0x42);
    self = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    v3 = ((uint8_t *)&(::InterfaceStrings::QPauseMenu()));
    v2 = ((::UI *)(self))->GetMenuOpen(*(::BSFixedString const *)(v3));
    if (v2) {
        v3 = ((uint8_t *)&(::InterfaceStrings::QPauseMenuBackOutFromLoadGame()));
        v4 = ((uint8_t *)&(::InterfaceStrings::QPauseMenu()));
    }
    else {
        v3 = ((uint8_t *)&(::InterfaceStrings::QRefreshMenu()));
        v4 = ((uint8_t *)&(::InterfaceStrings::QMainMenu()));
    }
    ::BSUIMessageData::SendUIStringBoolMessage(*(::BSFixedString const *)(v4), (::UI_MESSAGE_TYPE)(0), *(::BSFixedString const *)(v3), true);
    return;
}
