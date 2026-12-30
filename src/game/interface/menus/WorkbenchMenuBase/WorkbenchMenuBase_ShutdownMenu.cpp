#include "f4_common.h"
#include "TESObjectREFR.h"

class BSFixedString {
    void* m_data;
public:
    BSFixedString(char const* aText) throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
};

class Inventory3DManager {
public:
    void End3D();
};

class TESBoundObject;

extern "C" {
    void VatsEffectControl_ClearTargets(void*);
    void VatsEffectControl_Disable(bool);
    void Inventory3DManager_End3D(void*);
    void* Interface3D_Renderer_GetByName(BSFixedString const&);
    void Interface3D_Renderer_Disable(void*);
    void Interface3D_Renderer_Release(void*);
    bool BSSoundHandle_IsValid(void*);
    void BSSoundHandle_Stop(void*);
    void TESFurniture_Activate(void*, void*, void*, int, int);
    int atexit(void (*)());
    extern BSFixedString strWorkbenchItem3D;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern unsigned int BSFixedString_QEmptyString_local_static_guard;
    extern char str_empty[];
    extern void atexit_BSFixedString_QEmptyString_empty();
    extern char hCraftingSoundLoop[];
    extern void* pPlayer_2;
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }

struct InitHelper {
    unsigned int flags;
    InitHelper() throw() : flags(BSFixedString_QEmptyString_local_static_guard) {}
    bool need() const throw() { return !(flags & 1); }
    void run() throw() {
        flags |= 1;
        BSFixedString_QEmptyString_local_static_guard = flags;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(&atexit_BSFixedString_QEmptyString_empty);
    }
};

struct WorkbenchMenuBase {
    char m_pad0[0x110];
    Inventory3DManager m_3DManager;
    char m_pad1[0xbf];
    BSFixedString m_str;
    char m_pad2[0x120];
    TESObjectREFR* m_ref;
public:
    void ShutdownMenu();
};

void WorkbenchMenuBase::ShutdownMenu() // src: PC_PDB_2019 0x140bea810
{
    VatsEffectControl_ClearTargets(this);
    VatsEffectControl_Disable(true);
    Inventory3DManager_End3D(&m_3DManager);

    void* pRenderer = Interface3D_Renderer_GetByName(strWorkbenchItem3D);
    if (pRenderer)
    {
        InitHelper init;
        if (!(init.flags & 1)) { init.run(); }
        m_str = BSFixedString_QEmptyString_empty;
        Interface3D_Renderer_Disable(pRenderer);
        Interface3D_Renderer_Release(pRenderer);
    }

    if (BSSoundHandle_IsValid(&hCraftingSoundLoop))
        BSSoundHandle_Stop(&hCraftingSoundLoop);

    if (m_ref)
    {
        char* pHolder = (char*)pPlayer_2 + 0x128;
        void** vtbl = *(void***)pHolder;
        int state = ((int(*)(void*))vtbl[0x120 / 8])(pHolder);
        if (state == 3)
        {
            void* pRef = m_ref;
            TESFurniture_Activate(*(void**)((char*)pRef + 0xe0), pRef, pPlayer_2, 0, 0);
        }
    }
}
