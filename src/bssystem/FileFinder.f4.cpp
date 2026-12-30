// Functions of bssystem/FileFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "Setting.h"
#include <new>

// @f4 0x141b4ed30  bssystem/FileFinder.cpp:85
namespace ns_FileFinder_dtor {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

// MemoryManager::UpdateInitState / MemoryManager::Deallocate (src: PC_PDB_2019)
void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Frees a block from the game heap.
inline void MemoryFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

// src: PC_PDB_2019 (FileFinder, BSSystem/FileFinder.cpp)
class FileFinder
{
public:
    ~FileFinder();

    BSTArray<const char*> PathA;   // 00
};

extern FileFinder* FileFinder_pFinder;   // the current file finder

// src: PC_PDB_2019 0x141b4ed30
// Frees the search paths and unregisters the finder if it is the current one.
FileFinder::~FileFinder()
{
    for (uint32_t i = PathA.size; i != 0;) {
        --i;
        MemoryFree(const_cast<char*>(PathA[i]));
        PathA.RemoveFast(i);
    }
    if (FileFinder_pFinder == this)
        FileFinder_pFinder = 0;
}
}   // namespace ns_FileFinder_dtor

// @f4 0x141b4ee20  bssystem/FileFinder.cpp:136
namespace ns_FileFinder_AccessFile {
// src: Gamebryo NiBinaryStream (virtual operator bool at slot 1)
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

// src: PC_PDB_2019 (NiFile::NiFile 0x141b3e7e0, NiFile::~NiFile 0x141b3e8f0)
class NiFile : public NiBinaryStream
{
public:
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2,
        READWRITE = 3
    };

    NiFile(const char* apcName, OpenMode aeMode, unsigned __int64 auiBufferSize);
    virtual ~NiFile();
    virtual operator bool() const;

    unsigned __int64 m_uiBufferAllocSize;
    unsigned __int64 m_uiBufferReadSize;
    unsigned __int64 m_uiPos;
    unsigned __int64 m_uiCurrentFilePos;
    char* m_pBuffer;
    unsigned int m_uiFlags;
    void* m_hFile;
    OpenMode m_eMode;
    bool m_bGood;
};

// src: PC_PDB_2019 (FileFinder, 24 bytes)
class FileFinder
{
public:
    enum FILE_LOCATION
    {
        NOTFOUND = 0,
        HARDDRIVE = 1,
        ARCHIVE = 2,
        CACHE = 3
    };

    static bool AccessFile(const char* apName, NiFile::OpenMode aeMode);

    // src: PC_PDB_2019 FileFinder::Exist; this body compiles byte-identical to its kept copy 0x141b4f6e0
    FILE_LOCATION Exist(const char* apName, char* apFullPath, unsigned int auiLocation, unsigned int auiFlags)
    {
        if (apName && *apName)
        {
            if (auiFlags == 0xFFFFFFFF)
                auiFlags = 0xFFFF;
            if (apName[1] == ':')
                auiLocation |= 5;
            else if (apName[0] == '.' && apName[1] == '\\')
            {
                auiLocation |= 4;
                apName += 2;
            }
            char acFullPath[260];
            if (*apName == '\\')
                strcpy_s(acFullPath, sizeof(acFullPath), apName + 1);
            else
                strcpy_s(acFullPath, sizeof(acFullPath), apName);
            FILE_LOCATION eLocation = LookForFile(acFullPath, auiLocation, auiFlags);
            if (eLocation == NOTFOUND)
            {
                if (apFullPath)
                    *apFullPath = '\0';
            }
            else if (apFullPath)
                strcpy_s(apFullPath, sizeof(acFullPath), acFullPath);
            return eLocation;
        }
        return NOTFOUND;
    }

protected:
    FILE_LOCATION LookForFile(char* apName, unsigned int auiLocation, unsigned int auiFlags);

    BSTArray<const char*, BSTArrayHeapAllocator> PathA;
};

// src: reasoned name (the FileFinder instance)
extern FileFinder* FileFinder_pFinder;

// src: PC_PDB_2019 0x141b4ee20
bool FileFinder::AccessFile(const char* apName, NiFile::OpenMode aeMode)
{
    bool bResult; // Q14: one exit; with a return in each branch the not-found result gets its own zero register
    if (aeMode == NiFile::READ_ONLY)
    {
        FileFinder* pFinder = FileFinder_pFinder;
        FILE_LOCATION eLocation = NOTFOUND;
        if (pFinder)
            eLocation = pFinder->Exist(apName, 0, 0, 0xFFFFFFFF);
        bResult = eLocation != NOTFOUND;
    }
    else
    {
        NiFile tempFile(apName, aeMode, 0);
        bResult = tempFile;
    }
    return bResult;
}
}   // namespace ns_FileFinder_AccessFile

// @f4 0x141b4f7d0  bssystem/FileFinder.cpp:104
namespace ns_FileFinder_AddPath {
// Adds a search path to the file finder, with a trailing backslash added when it lacks one.

// Files the thread's allocations under one memory context for the life of the object.
class ScopedMemoryContext_
{
public:
    explicit ScopedMemoryContext_(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext_() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

class FileFinder
{
public:
    void _AddPath(const char* apPath);

    BSTArray<const char*> PathA;
};

// src: PC_PDB_2019 0x141b4f7d0
void FileFinder::_AddPath(const char* apPath)
{
    ScopedMemoryContext_ context(9);
    if (!apPath)
        return;

    size_t uiLength = strlen(apPath);
    bool bAddSlash = apPath[uiLength - 1] != '\\';
    size_t uiSize = strlen(apPath) + (bAddSlash ? 2 : 1);
    char* pPath = static_cast<char*>(MemoryManager::GetSingleton().Allocate(uiSize, 0, false));
    strcpy_s(pPath, uiSize, apPath);
    if (bAddSlash)
    {
        pPath[uiLength] = '\\';
        pPath[uiLength + 1] = '\0';
    }
    PathA.Add(pPath);
}
}   // namespace ns_FileFinder_AddPath
