#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class MainMenu;
class MainMenu {
public:
    static void UpdateProfileSpecificData();
private:
    static bool CheckSaveDevice();
};

extern int64_t * StartMenuBase_pMenu_S;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1412a1c50
void MainMenu::UpdateProfileSpecificData()
{
    bool v2;

    MemoryContextScope ctx0(0x42);
    v2 = ::MainMenu::CheckSaveDevice();
    if ((v2) && (StartMenuBase_pMenu_S != (int64_t *)0x0)) {
        (*(vfunc_t *)(*(vfunc_t **)(*StartMenuBase_pMenu_S + 0xa8)))(StartMenuBase_pMenu_S);
    }
    return;
}
