// Functions of gamebryo/corelibs/nimain/NiTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141ba4b90  gamebryo/corelibs/nimain/NiTexture.cpp:74
namespace ns_NiTexture_Create_BSFixedString {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// Thread flag at TLS offset 0xae4: texture degrading is allowed on this thread (meaning inferred from its use here).
extern __declspec(thread) bool NiTextureThreadData_AllowDegrade;

namespace BSStringPool
{
    class Entry;
}

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace BSResource
{
    class Stream;
}

namespace BSGraphics
{
    class Texture;
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory);

protected:
    NiObject();
};

class NiTexture;

// Abstract renderer resource interface; the game's instance is a BSShaderResourceManager. Only one slot is used here.
class IRendererResourceManager
{
public:
    virtual ~IRendererResourceManager();
    virtual void UnknownVirtual08() = 0; virtual void UnknownVirtual10() = 0; virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0; virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0; virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0; virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0; virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0; virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0; virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0; virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0;
    // Builds the renderer texture from the texture's stream (meaning read from the BSShaderResourceManager override).
    virtual void UnknownVirtualD0(NiTexture* apTexture) = 0;
};

// The renderer resource manager; BSShaderSDM::InitSDM sets it. Real name unknown.
extern IRendererResourceManager* IRendererResourceManager_pInstance;

class NiTexture : public NiObject
{
public:
    // src: PC_PDB_2019 0x141ba5670 (constructor; inlined here)
    NiTexture()
        : uiFlags(0x400), pRendererTexture(0), DesiredDegradeLevel(0), SavedDegradeLevel(0), m_bIsDDX(true), m_bIsSRGB(true)
    {
        AddTextureToList();
    }
    virtual ~NiTexture();

    static NiTexture* Create(const BSFixedString& kFileName, bool, bool aAllowDegrade);

protected:
    void AddTextureToList();

public:
    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 0x141ba4b90
NiTexture* NiTexture::Create(const BSFixedString& kFileName, bool, bool aAllowDegrade)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(42), false, 0, 0);

    NiTexture* pTexture = new NiTexture;

    if (aAllowDegrade && NiTextureThreadData_AllowDegrade)
        pTexture->uiFlags |= 0x40;
    else
        pTexture->uiFlags &= ~0x40;

    const char* pExtension = 0;
    const char* pName = kFileName.QString();
    int iChar;
    while ((iChar = *pName++) != 0)
    {
        if (iChar == '.')
            pExtension = pName;
    }
    pTexture->m_bIsDDX = pExtension && _stricmp(pExtension, "ddx") == 0;

    pTexture->m_kName = kFileName;
    IRendererResourceManager_pInstance->UnknownVirtualD0(pTexture);
    pTexture->uiFlags &= ~0x400;
    return pTexture;
}
}   // namespace ns_NiTexture_Create_BSFixedString

// @f4 0x141ba4e70  gamebryo/corelibs/nimain/NiTexture.cpp:91
namespace ns_NiTexture_Create_BSTSmartPointer {
namespace BSResource {
class Stream;
}

namespace BSGraphics {
class Texture;
}

// src: PC_PDB_2019 stream pointer layout and assignment signature.
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer const& operator=(BSTSmartPointer const& other);

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> ResourceStreamPtr;

// src: PC_PDB_2019 constructor, destructor and assignment signatures.
class BSFixedString {
public:
    BSFixedString();
    explicit BSFixedString(char const* text);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const& other);

private:
    char const* pData; // src: reasoned name for the interned string pointer.
};

extern char MemoryManager_Instance_cbuffer[];
extern char const str_ddx[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) bool NiTextureThreadData_AllowDegrade;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

// src: PC_PDB_2019 base layout and constructor signature.
class NiObject : public NiRefObject {
protected:
    NiObject();
};

// src: reasoned name for restoring the allocation context on scope exit.
class ScopedAllocationContext {
public:
    explicit ScopedAllocationContext(unsigned int context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedAllocationContext()
    {
        etMemContextS = previousContext;
    }

private:
    unsigned int previousContext;
};

class NiTexture;

// src: RTTI. The texture initializer is in the renderer resource manager's virtual dispatch table.
class IRendererResourceManager {
public:
    typedef void (*TextureInitializer)(IRendererResourceManager*, NiTexture*);
    enum { kInitializeTexture = 26 }; // src: reasoned name for the texture initialization slot.

    TextureInitializer const* virtualFunctions; // src: reasoned name for the dispatch table.
};
extern IRendererResourceManager* IRendererResourceManager_pInstance;

// src: PC_PDB_2019 class layout and member names.
class NiTexture : public NiObject {
public:
    static NiTexture* Create(ResourceStreamPtr const& arspStream, char const* apFileName,
                             bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade);

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    virtual ~NiTexture();

protected:
    void AddTextureToList();

private:
    enum {
        kAllowDegrade = 0x40, // src: reasoned name for the degradation permission flag.
        kInitializing = 0x400 // src: reasoned name for the flag cleared after renderer initialization.
    };

    NiTexture() : uiFlags(kInitializing)
    {
        m_bIsDDX = true;
        m_bIsSRGB = true;
        pRendererTexture = nullptr;
        DesiredDegradeLevel = 0;
        SavedDegradeLevel = 0;
        AddTextureToList();
    }

    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    ResourceStreamPtr spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
    bool m_bIsDDX : 1;
    bool m_bIsSRGB : 1;
};

// src: PC_PDB_2019 0x141ba4e70
NiTexture* NiTexture::Create(ResourceStreamPtr const& arspStream, char const* apFileName,
                             bool abIsDDXHint, bool abIsSRGB, bool aAllowDegrade)
{
    ScopedAllocationContext allocationContext(42);

    NiTexture* texture = new NiTexture;
    if (arspStream.get())
        texture->spStream = arspStream;
    texture->m_bIsSRGB = abIsSRGB;

    if (aAllowDegrade && NiTextureThreadData_AllowDegrade)
        texture->uiFlags |= kAllowDegrade;
    else
        texture->uiFlags &= ~kAllowDegrade;

    if (apFileName) {
        BSFixedString kFileName(apFileName);
        char const* extension = nullptr; // src: reasoned name for the suffix after the last dot.
        int character = *apFileName;
        while (character) {
            ++apFileName;
            if (character == '.')
                extension = apFileName;
            character = *apFileName;
        }
        texture->m_bIsDDX = extension && _stricmp(extension, str_ddx) == 0;
        texture->m_kName = kFileName;
    } else if (abIsDDXHint) {
        texture->m_bIsDDX = abIsDDXHint;
    }

    IRendererResourceManager_pInstance->virtualFunctions[IRendererResourceManager::kInitializeTexture](IRendererResourceManager_pInstance, texture);
    texture->uiFlags &= ~kInitializing;
    return texture;
}
}   // namespace ns_NiTexture_Create_BSTSmartPointer
