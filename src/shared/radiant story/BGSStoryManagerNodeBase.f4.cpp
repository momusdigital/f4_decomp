// Functions of shared/radiant story/BGSStoryManagerNodeBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407f1e10  shared/radiant story/BGSStoryManagerNodeBase.cpp:60
class TESFile {
public:
    bool NextChunk();
    char header[0x2b8];
    unsigned chunkSize;
};

struct ChunkedForm {
    void** vtable;
    char baseData[0x20];
    uint64_t pnam;
    uint64_t snam;
    unsigned xnam;
    unsigned dnam;
    void* conditions;

    void LoadBounds(TESFile* file)
    {
        typedef void (*Fn)(ChunkedForm*, TESFile*);
        reinterpret_cast<Fn>(vtable[43])(this, file);
    }

    void SetEditorID(const char* id)
    {
        typedef void (*Fn)(ChunkedForm*, const char*);
        reinterpret_cast<Fn>(vtable[59])(this, id);
    }

    void LoadPattern(TESFile* file)
    {
        typedef void (*Fn)(ChunkedForm*, TESFile*);
        reinterpret_cast<Fn>(vtable[45])(this, file);
    }

    void* FindTemplate()
    {
        typedef void* (*Fn)(ChunkedForm*);
        return reinterpret_cast<Fn>(vtable[68])(this);
    }
};

extern __declspec(thread) unsigned etMemContextS;
extern "C" void TESForm_LoadForm(ChunkedForm*, TESFile*);
extern "C" int TESFile_GetTESChunk(TESFile*);
extern "C" void TESFile_GetChunkData_uint(TESFile*, void*, unsigned);
extern "C" void TESForm_LoadVMData(ChunkedForm*, TESFile*);
extern "C" void TESForm_LoadSoundTagComponent(ChunkedForm*, TESFile*);
extern "C" void TESCondition_LoadCompact(void*, TESFile*);
extern "C" void BGSMod_Template_Items_Load(void*, TESFile*);
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(char**, unsigned, unsigned);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(char**);

struct EditorIDBuffer {
    char* data;

    explicit EditorIDBuffer(unsigned count) throw()
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(&data, count, 8);
    }

    ~EditorIDBuffer() throw()
    {
        MemoryManager_AutoScrapBuffer_dtor(&data);
    }
};

struct ScopedMemoryCategory {
    unsigned previous;

    explicit ScopedMemoryCategory(unsigned value) throw() : previous(etMemContextS)
    {
        etMemContextS = value;
    }

    ~ScopedMemoryCategory() throw()
    {
        etMemContextS = previous;
    }
};

// src: The subrecord tags and TESFile operations identify the form chunk loader.
bool LoadFormChunks(ChunkedForm* form, TESFile* apFile)
{
    TESForm_LoadForm(form, apFile);
    int tag = TESFile_GetTESChunk(apFile);
    if (tag != 0) {
        do {
            switch (tag) {
            case 'DNBO':
                form->LoadBounds(apFile);
                break;
            case 'DIDE': {
                ScopedMemoryCategory scope(0x62);
                EditorIDBuffer buffer(apFile->chunkSize);
                const char* const value = buffer.data;
                TESFile_GetChunkData_uint(apFile, buffer.data, apFile->chunkSize);
                form->SetEditorID(value);
                break;
            }
            case 'DAMV':
                TESForm_LoadVMData(form, apFile);
                break;
            case 'CTIC':
                TESCondition_LoadCompact(&form->conditions, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData_uint(apFile, &form->dnam, sizeof(form->dnam));
                break;
            case 'MANP': {
                unsigned id = 0;
                TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
                form->pnam = id;
                break;
            }
            case 'MANS': {
                unsigned id = 0;
                TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
                form->snam = id;
                break;
            }
            case 'MANX':
                TESFile_GetChunkData_uint(apFile, &form->xnam, sizeof(form->xnam));
                break;
            case 'LMBO':
            case 'ETBO':
            case 'TLBO': {
                void* objectTemplate = form->FindTemplate();
                if (objectTemplate != nullptr)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
                break;
            }
            case 'PCTS':
                TESForm_LoadSoundTagComponent(form, apFile);
                break;
            case 'NRTP':
                form->LoadPattern(apFile);
                break;
            case 'MANH':
            case 'MANE':
            case 'MANM':
            case 'MANQ':
                return true;
            }
        } while (apFile->NextChunk() && (tag = TESFile_GetTESChunk(apFile)) != 0);
        return true;
    }
    return true;
}
