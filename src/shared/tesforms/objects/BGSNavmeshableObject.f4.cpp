// Functions of shared/tesforms/objects/BGSNavmeshableObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "shared/TESChildCell.h"
#include "BSFixedString.h"

// @f4 0x1402f7940  shared/tesforms/objects/BGSNavmeshableObject.cpp:66
namespace ns_BGSNavmeshableObject_LoadEmbeddedNavmesh {
// Reads the navigation mesh embedded in an object's record (an NVNM chunk) and keeps it on the object.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

    // A temporary block from the scrap heap, freed when it goes out of scope.  src: PC_PDB_2019
    class AutoScrapBuffer {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* GetPtr() const { return data; }

        void* data;
    };

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* pointer) : object(pointer)
    {
        if (object) {
            RefCountPolicy::Acquire(object);
        }
    }

    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* old = object;
        if (other.object != old) {
            if (other.object) {
                RefCountPolicy::Acquire(other.object);
            }
            object = other.object;
            if (old) {
                RefCountPolicy::Release(old);
            }
        }
        return *this;
    }

    T* operator->() const { return object; }

    T* object;
};

class TESFile;

// Reads pathing data from a stream.  src: PC_PDB_2019 (vtable)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead() {}

private:
    virtual bool DoReadNumericID(uint32_t& value, bool& valid) = 0;
    virtual bool DoRead(BSFixedString& value) = 0;
};

// Reads pathing data from a buffer filled from a master file.  src: PC_PDB_2019 (vtable)
class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
    PathingStreamMasterFileRead(void* buffer, TESFile* file) : buffer(buffer), file(file) {}

private:
    // src: PC_PDB_2019 0x14077c1f0
    virtual bool DoReadNumericID(uint32_t& value, bool& valid);
    // src: PC_PDB_2019 0x14077c200
    virtual bool DoRead(BSFixedString& value);

    void* buffer;
    TESFile* file;
};

// The record chunk types.  src: PC_PDB_2019 (CHUNK_ID; the enumerator name is reasoned)
enum CHUNK_ID {
    kNavmeshChunk = 0x4D4E564E  // NVNM
};

// A plugin file being loaded.  src: PC_PDB_2019
class TESFile {
public:

    // src: PC_PDB_2019 0x1401316e0
    CHUNK_ID GetTESChunk();
    // src: PC_PDB_2019 0x1401317f0
    bool GetChunkData(void* buffer, uint32_t size);

    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint32_t actualChunkSize;
};

// A form record.  src: PC_PDB_2019
class TESForm {
public:
    virtual void DeleteThis(uint32_t flags);

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

// A navigation mesh.  src: PC_PDB_2019
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    // src: PC_PDB_2019 0x1424af9c0
    void Read(BSPathingStreamRead& stream);

    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The form of a navigation mesh.  src: PC_PDB_2019
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    // src: PC_PDB_2019 0x14073d9d0
    NavMesh();

    uint64_t Vertices_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t Triangles_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t ClosedDoors_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t CoverArray_pBuffer;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t CoverMap_pTerminator;
    uint64_t unk0E8;
    uint64_t CoverMap_pTable;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t MeshGrid_GridData;
    uint64_t Obstacles_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pTriangleToObstacleMap;
    uint64_t ObstaclePOVs_pBuffer;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t Precuts_pTerminator;
    uint64_t unk180;
    uint64_t Precuts_pTable;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t ActivePrecutsA_pTerminator;
    uint64_t unk1B0;
    uint64_t ActivePrecutsA_pTable;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t PortalSwapsA_pTerminator;
    uint64_t unk1E0;
    uint64_t PortalSwapsA_pTable;
    uint64_t DisabledLinksA_pBuffer;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t spParentCell_pPtr;
    uint64_t pNavmeshInfo;
    uint64_t WaypointsA_pBuffer;
    uint64_t unk220;
    uint64_t unk228;
};

// An object that can carry its own navigation mesh.  src: PC_PDB_2019
class BGSNavmeshableObject {
public:
    void LoadEmbeddedNavmesh(TESFile* file);

    BSTSmartPointer<NavMesh> embeddedNavmesh;
};

// src: PC_PDB_2019 0x1402f7940
void BGSNavmeshableObject::LoadEmbeddedNavmesh(TESFile* file)
{
    if (file && file->GetTESChunk() == kNavmeshChunk) {
        BSTSmartPointer<NavMesh> navmesh(new (MemoryManager::Instance().Allocate(sizeof(NavMesh), 0, false)) NavMesh);
        uint32_t size = file->actualChunkSize;
        MemoryManager::AutoScrapBuffer buffer(size, 8);
        void* data = buffer.GetPtr();
        file->GetChunkData(data, size);
        PathingStreamMasterFileRead readHelper(data, file);
        navmesh->Read(readHelper);
        embeddedNavmesh = navmesh;
    }
}
}   // namespace ns_BGSNavmeshableObject_LoadEmbeddedNavmesh
