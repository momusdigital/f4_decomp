// Functions of bsaudio/BSNullImplAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include "shared/BSAudio.h"
#include "types/BSGameSound.h"

// @f4 0x141af0f20  bsaudio/BSNullImplAudio.cpp:44
namespace ns_BSNullImplAudio_Init {
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
    friend class BSNullImplAudioListener;
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSNullImplAudioListener {
public:
    BSNullImplAudioListener() throw();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    char pad[0x48];
};

class BSAudio {
public:
    virtual bool Init();
    BSNullImplAudioListener* pListener;
    char pad[4];
    bool bInit;
};

class BSNullImplAudio : public BSAudio {
public:
    virtual bool Init();
};

// src: PC_PDB_2019 0x141af0f20
bool BSNullImplAudio::Init()
{
    MemoryContextScope scope(0x2e);
    pListener = new BSNullImplAudioListener();
    bInit = true;
    return true;
}
}   // namespace ns_BSNullImplAudio_Init

// @f4 0x141af0fc0  bsaudio/BSNullImplAudio.cpp:54
namespace ns_BSNullImplAudio_Shutdown {
typedef uint64_t vfunc_t(...);

class BSNullImplAudio;
class BSNullImplAudio {
public:
    virtual void Shutdown();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141af0fc0
void BSNullImplAudio::Shutdown()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v2;

    MemoryContextScope ctx0(0x2e);
    v2 = *(uint64_t **)(self + 8);
    self[0x14] = (uint8_t)0x0;
    if (v2 != (uint64_t *)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
    }
    *(uint64_t *)(self + 8) = 0;
    return;
}
}   // namespace ns_BSNullImplAudio_Shutdown

// @f4 0x141af1030  bsaudio/BSNullImplAudio.cpp:64
namespace ns_BSNullImplAudio_GetGameSound {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void* AllocateChecked(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return Allocate(size, 0, false);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned* state) throw();
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };
}


class BSNullImplGameSound : public BSGameSound
{
public:
    BSNullImplGameSound(const BSResource::ID& arFile);
};


class BSNullImplAudio : public BSAudio
{
public:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);
};

// src: PC_PDB_2019 0x141af1030
BSGameSound* BSNullImplAudio::GetGameSound(const BSResource::ID& arFile)
{
    ScopedMemoryContext scope(0x2f);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->AllocateChecked(0xd8);
    return memory ? new (memory) BSNullImplGameSound(arFile) : 0;
}
}   // namespace ns_BSNullImplAudio_GetGameSound

// @f4 0x141af10e0  bsaudio/BSNullImplAudio.cpp:73
namespace ns_BSNullImplAudio_ReleaseGameSound {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};



// src: PC_PDB_2019 0x141af10e0
class BSNullImplAudio : public BSAudio {
public:
    virtual void ReleaseGameSound(BSGameSound* apSound);
};

// src: PC_PDB_2019 0x141af10e0
void BSNullImplAudio::ReleaseGameSound(BSGameSound* apSound) {
    MemoryContextScope context(0x2f);
    delete apSound;
}
}   // namespace ns_BSNullImplAudio_ReleaseGameSound
