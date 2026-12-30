#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/TESChildCell.h"

class TESFile {
public:
    char fileState[0x2b8];
    unsigned uiChunkSize;
};

extern unsigned char TESFile_GetTESForm(TESFile*);
extern int TESFile_GetTESChunk(TESFile*);
extern bool TESFile_GetChunkData_uint(TESFile*, void*, unsigned);
extern bool TESFile_NextChunk(TESFile*);
extern void TESForm_LoadForm(TESForm*, TESFile*);
extern void TESForm_LoadVMData(const TESForm*, TESFile*);
extern void TESForm_LoadSoundTagComponent(TESForm*, TESFile*);
extern void* operator_new(size_t);
extern void BSCRC32_GenerateCRC_2(unsigned&, unsigned, unsigned);

namespace BGSMod {
namespace Template {
class Items {
public:
    void Load(TESFile*);
};
}
}

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead() {}
    virtual bool DoReadNumericID(unsigned&, bool&);
};

class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
    char* pPointer;
    TESFile* pFile;
    PathingStreamMasterFileRead(char* p, TESFile* file)
        : pPointer(p), pFile(file) {}
    virtual bool DoReadNumericID(unsigned&, bool&);
};

struct MemoryContextScope {
    unsigned uiPrevious;
    MemoryContextScope(unsigned uiContext) : uiPrevious(etMemContextS) {
        etMemContextS = uiContext;
    }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    long refCount;
};


class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};

struct MeshReference {
    NavMesh* ptr;
    MeshReference() : ptr(0) {}
    void Set(NavMesh* mesh) {
        if (ptr != mesh) {
            if (mesh)
                _InterlockedIncrement(&mesh->refCount);
            NavMesh* old = ptr;
            ptr = mesh;
            if (old && !_InterlockedDecrement(&old->refCount))
                delete old;
        }
    }
    ~MeshReference() {
        if (ptr && !_InterlockedDecrement(&ptr->refCount))
            delete ptr;
    }
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    char navmeshInfo[0x40 - 4];
    BSNavmesh* pNavMesh;
    char boundsAndCell[0x18];
    void Read(BSPathingStreamRead&);
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    NavMeshInfo();
    ~NavMeshInfo();
    static void* operator new(size_t n) { return operator_new(n); }
    static void operator delete(void* p) {
        MemoryManager::Instance().Deallocate(p, false);
    }
    void CopyTo(NavMeshInfo*) const;
    void SetNavMesh(NavMesh*);
};

class BSNavmeshInfoMap {
public:
    virtual void reserved0();
    virtual void GetFormComponentType();
    virtual NavMeshInfo* GetNavMeshInfo(unsigned);
};

class BSPrecomputedNavmeshInfoPathMap {
public:
    char paths[0x48];
    void Read(BSPathingStreamRead&);
};

struct InfoTable {
    void* pAllocator;
    struct Kernel {
        unsigned counts[4];
        void* sentinel;
        void* allocator;
        void* entries;
        struct NoOp {};
        __declspec(noalias) bool BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(void*, unsigned, const unsigned&, NavMeshInfo* const&, NoOp&);
        void BSTScatterTableBase_Rehash_NavMeshInfo();
        __forceinline void SetAt(const unsigned& key, NavMeshInfo* const& value) {
            NoOp handler;
            unsigned crc;
            BSCRC32_GenerateCRC_2(crc, key, 0);
            unsigned hash = crc;
            while (!BSTScatterTableKernel_SetAt_NavMeshInfo_NoOpPreviousValueFunctor(entries, hash, key, value, handler))
                BSTScatterTableBase_Rehash_NavMeshInfo();
        }
    } kernel;
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
    void* mapState;
    BSPrecomputedNavmeshInfoPathMap paths;
    bool bUpdateAll;
    char stale[0x98 - 0x79];
    InfoTable InfoMap;
    char secondaryMapAndLock[0x100 - 0xc8];
    bool bInit;

public:
    virtual bool Load(TESFile* apFile);
};

// src: PC_PDB_2019 0x14074db30
bool NavMeshInfoMap::Load(TESFile* apFile) {
    MemoryContextScope context(73);
    if (TESFile_GetTESForm(apFile) != 62)
        return false;
    TESForm_LoadForm(this, apFile);
    int ifileVersionNumber = 1;
    do {
        switch (TESFile_GetTESChunk(apFile)) {
        case 'IMVN': {
            NavMeshInfo* pnewInfo = new NavMeshInfo;
            unsigned size = apFile->uiChunkSize;
            MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            TESFile_GetChunkData_uint(apFile, buffer, size);
            PathingStreamMasterFileRead readHelper(buffer, apFile);
            pnewInfo->Read(readHelper);
            NavMeshInfo* previous = GetNavMeshInfo(pnewInfo->NavMeshID);
            if (previous) {
                MeshReference old;
                if (previous->pNavMesh)
                    old.Set(static_cast<NavMesh*>(previous->pNavMesh));
                bool hadMesh = previous->pNavMesh != 0;
                pnewInfo->CopyTo(previous);
                if (hadMesh)
                    previous->SetNavMesh(old.ptr);
                delete pnewInfo;
            } else {
                unsigned key = pnewInfo->NavMeshID;
                InfoMap.kernel.SetAt(key, pnewInfo);
            }
            break;
        }
        case 'DNBO':
            LoadObjectBound(apFile);
            break;
        case 'DIDE': {
            MemoryContextScope editor(98);
            MemoryManager::AutoScrapBuffer autoBuffer(apFile->uiChunkSize, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            TESFile_GetChunkData_uint(apFile, buffer, apFile->uiChunkSize);
            SetFormEditorID(buffer);
            break;
        }
        case 'DAMV':
            TESForm_LoadVMData(this, apFile);
            break;
        case 'LMBO':
        case 'TLBO':
        case 'ETBO': {
            BGSMod::Template::Items* items = GetObjectTemplate();
            if (items)
                items->Load(apFile);
            break;
        }
        case 'REVN':
            TESFile_GetChunkData_uint(apFile, &ifileVersionNumber, 4);
            if (ifileVersionNumber < 5)
                bUpdateAll = true;
            break;
        case 'PPVN': {
            unsigned size = apFile->uiChunkSize;
            MemoryManager::AutoScrapBuffer autoBuffer(size, 8);
            char* buffer = static_cast<char*>(autoBuffer.pPtr);
            TESFile_GetChunkData_uint(apFile, buffer, size);
            PathingStreamMasterFileRead readHelper(buffer, apFile);
            paths.Read(readHelper);
            break;
        }
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 'NRTP':
            LoadPreviewTransform(apFile);
            break;
        }
    } while (TESFile_NextChunk(apFile));
    bInit = false;
    return true;
}
