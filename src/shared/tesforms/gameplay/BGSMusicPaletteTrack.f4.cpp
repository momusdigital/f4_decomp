// Functions of shared/tesforms/gameplay/BGSMusicPaletteTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "shared/TESCondition.h"
#include "types/BSIMusicTrack.h"

// @f4 0x1404b69c0  shared/tesforms/gameplay/BGSMusicPaletteTrack.cpp:215

// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_DNAM = 0x4d414e44,
    CHUNK_SNAM = 0x4d414e53,
    CHUNK_FLTV = 0x56544c46
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile), PC_PDB_2019 (m_actualChunkSize)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* apData, uint32_t auiSize);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint32_t unk2b0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};


// A BSTArray<BSIMusicTrack*>.
struct Unknown_Array {
    void Add(BSIMusicTrack* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSIMusicTrack*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<BSIMusicTrack**>(allocator.data) + index) BSIMusicTrack*(item);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};



// src: PC_PDB_2019 BGSMusicTrack
class BGSMusicTrack : public BSIMusicTrack {
public:
    bool IsConditionChunk(CHUNK_ID aeChunk);
    void LoadConditions(TESFile* apFile);

    TESCondition* pConditions;
};

// src: PC_PDB_2019 0x1404b69c0
class BGSMusicPaletteTrack : public BGSMusicTrack {
public:
    virtual void Load(TESFile* apFile);

    Unknown_Array pLayersA[3];
    uint32_t pPlayingIndexA[3];
    float fDuration;
    float fFadeOutTime;
    uint64_t uiPlayTime;
    uint64_t uiPauseTime;
};

// Reads the track's layers (form ids, a zero starting the next layer), duration and fade-out time.
// src: PC_PDB_2019 0x1404b69c0
void BGSMusicPaletteTrack::Load(TESFile* apFile)
{
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        if (IsConditionChunk(eChunk)) {
            LoadConditions(apFile);
        } else {
            switch (eChunk) {
            case CHUNK_SNAM: {
                uint32_t uiLayer = 0;
                uint32_t uiSize = apFile->m_actualChunkSize;
                uint32_t uiCount = uiSize >> 2;
                MemoryManager::AutoScrapBuffer buffer(uiSize, 8);
                uint32_t* pIDs = static_cast<uint32_t*>(buffer.pPtr);
                apFile->GetChunkData(pIDs, uiCount * 4);
                for (uint32_t i = 0; i < uiCount; ++i) {
                    if (pIDs[i] == 0) {
                        ++uiLayer;
                    } else {
                        pLayersA[uiLayer].Add(reinterpret_cast<BSIMusicTrack*>(static_cast<uintptr_t>(pIDs[i])));
                    }
                }
                break;
            }
            case CHUNK_DNAM:
                apFile->GetChunkData(&fFadeOutTime, 4);
                break;
            case CHUNK_FLTV:
                apFile->GetChunkData(&fDuration, 4);
                break;
            }
        }
        if (!apFile->NextChunk()) {
            break;
        }
    }
}

// @f4 0x1404b7010  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BSIMusicTrack {
struct Ctx {
    int operator()(void* const& e, bool& remove) const {
        remove = (e == 0); return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void** Data() const { return static_cast<void**>(data); }

    struct Iter {
        void** ptr;
        Iter(void** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes null pointer elements.
// src: PC_PDB_2019 0x1404b7010
void Array::ForEachRemovable(Ctx& aFunctor, bool abRemoveFast) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = aFunctor(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (abRemoveFast) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(void*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(void*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BSIMusicTrack
