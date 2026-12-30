// Functions of game/script/BGSGameScriptLogger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14131baf0  game/script/BGSGameScriptLogger.cpp:18
namespace ns_GameScript_Logger_dtor {
// The engine's fixed string; only its destructor is needed here.  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// The manager instance and its initialisation guard.  src: reasoned name
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);
extern "C" void BSLog_dtor(void* pBuffer);

// The manager, initialising the instance on first use.  src: reasoned name
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return (MemoryManager*)MemoryManager_Instance_cbuffer;
}

// The script log writer's base, whose destructor is the next step of the chain.  src: reasoned name
class _BSScript_ErrorLogger_dtor
{
public:
    virtual ~_BSScript_ErrorLogger_dtor();
};

namespace GameScript
{
// The script log writer.  src: RTTI (class key)
class Logger : public _BSScript_ErrorLogger_dtor
{
public:
    virtual ~Logger() throw();

    uint8_t m_auUnk008[0x98];
    BSFixedString m_kName;  // 0xA0
    void* m_pBuffer;        // 0xA8
};
}

// Frees the log buffer and the name.  src: reasoned name
GameScript::Logger::~Logger() throw()
{
    void* pBuffer = m_pBuffer;
    if (pBuffer != NULL)
    {
        BSLog_dtor(pBuffer);
        GetMemoryManager()->Deallocate(pBuffer, false);
    }
}
}   // namespace ns_GameScript_Logger_dtor

// @f4 0x14131bb70  game/script/BGSGameScriptLogger.cpp:25
struct Obj { uint8_t unknown0[0x28]; uint32_t f28; };
Obj* GameScript_Logger_GetLog();
void BSLog_FlushBuffer(Obj* p, uint32_t v, bool flag);
// Resolves the current object and forwards it with its field set.
void GameScript_Logger_Flush()
{
    Obj* p = GameScript_Logger_GetLog();
    if (p)
        BSLog_FlushBuffer(p, p->f28, true);
}

// @f4 0x14131bba0  game/script/BGSGameScriptLogger.cpp:35
namespace ns_GameScript_Logger_PostErrorImpl {
// A lazy resource owner: resolves its resource on first use.  src: symbol
class Logger {
public:
    void* GetResource();
};

// Constructs the name string in place.  src: traced callee
extern "C" void* BSFixedString_ctor(void* pName);
// Returns the text held by the name string.  src: traced callee
extern "C" const char* BSFixedString_QString(void* pName);
// Applies a named setting to the resource.  src: reasoned name
extern "C" void BSLog_WriteEntry(void* pResource, const char* pName, bool bFlag);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The eight bytes of a name string.  src: reasoned name
struct NameHolder {
    char m_aucData[8];
};

// The object that supplies the name.  src: reasoned name
struct ICachedErrorMessage {
    virtual void Unknown00();                 // +0x00
    virtual void GetName(NameHolder* pName);  // +0x08
};

// Applies the object's name to the resource and refreshes the cache at the
// requested level.  src: reasoned name
void GameScript_Logger_PostErrorImpl(Logger* self, ICachedErrorMessage* aErrMsg,
                   int32_t aeSeverity)
{
    void* pResource = self->GetResource();
    if (pResource != NULL)
    {
        NameHolder serrorMsg;
        BSFixedString_ctor(&serrorMsg);
        aErrMsg->GetName(&serrorMsg);
        BSLog_WriteEntry(pResource, BSFixedString_QString(&serrorMsg), false);
        ((BSFixedString*)&serrorMsg)->~BSFixedString();
    }

    if (aeSeverity >= 2)
    {
        NameHolder serrorMsg;
        BSFixedString_ctor(&serrorMsg);
        aErrMsg->GetName(&serrorMsg);
        ((BSFixedString*)&serrorMsg)->~BSFixedString();
    }
}
}   // namespace ns_GameScript_Logger_PostErrorImpl

// @f4 0x14131bc40  game/script/BGSGameScriptLogger.cpp:57
namespace ns_GameScript_Logger_GetLog {
struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern bool bVMEnableLogging_uValue_str;
void MemoryManager_UpdateInitState(LocalMemoryManager* pool, int* initFlag);
void* MemoryManager_Allocate(LocalMemoryManager* pool, size_t size, uint32_t alignment, bool aligned);
const char* BSFixedString_QString(void** str);
void* BSLog_ctor(void* mem, const char* path, const char* name, bool flag, uint32_t type, uint32_t flags);

struct LazyResourceOwner {
    char unk00[0x60];
    void* path;
    char unk68[0x38];
    void* name;
    void* resource;
    void* GetResource();
};

// src: reasoned name (creates the 0x58-byte resource on first use from the stored strings)
void* LazyResourceOwner::GetResource()
{
    void* result = 0;
    if (bVMEnableLogging_uValue_str) {
        if (!resource) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
            if (mem)
                result = BSLog_ctor(mem, BSFixedString_QString(&path), BSFixedString_QString(&name), true, 4, 0x800);
            resource = result;
        }
        result = resource;
    }
    return result;
}
}   // namespace ns_GameScript_Logger_GetLog

// @f4 0x14131bd10
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_Logger_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Logger_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_Logger_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14131be10  bsscript/BSScriptErrorLogger.h:105
// Does nothing (an empty override or callback).
void BSScript_ErrorLogger_ResetImpl()
{
}
