// Functions of game/interface/menus/ConsoleNativeUIMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <memory>
#include <intrin.h>
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "types/UIMessage.h"

// @f4 0x141263490  bsmenu/tmenufactory.h:49
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

class MemoryHeap
{
public:
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty(); virtual void CreateHeap();
    virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef(); virtual void Release(); virtual void v9();
    virtual void* Allocate(size_t size, uint32_t alignment) throw();
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t pad20[0x58 - 0x20];
    uint32_t menuFlags;             // 0x58
    uint8_t pad5c[0xe0 - 0x5c];
};

class GameMenuBase_ctor_ : public IMenu
{
public:
    GameMenuBase_ctor_() throw();
};

class ConsoleNativeUIMenu : public GameMenuBase_ctor_
{
public:
    ConsoleNativeUIMenu() throw() : bFlag(false) { menuFlags |= 1; }
    static void* operator new(size_t size) throw() { return Scaleform_Memory_pGlobalHeap->Allocate(size, 0); }
    virtual void Dummy2();

    bool bFlag;                     // 0xe0
};

extern char* g_pConsoleNativeUIMenuNameA;

template <class T, char** Name>
struct TMenuFactory
{
    static IMenu* CreateMenu(const UIMessage& arMessage);
};

// src: PC_PDB_2019 0x141263490
template <class T, char** Name>
IMenu* TMenuFactory<T, Name>::CreateMenu(const UIMessage& arMessage)
{
    ScopedMemoryContext scope(0x42);
    return new T();
}

template struct TMenuFactory<ConsoleNativeUIMenu, &g_pConsoleNativeUIMenuNameA>;
