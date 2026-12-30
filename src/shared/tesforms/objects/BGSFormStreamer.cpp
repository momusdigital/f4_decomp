// Functions of shared/tesforms/objects/BGSFormStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include <string.h>
#include <intrin.h>
#include "enums/BSContainer.h"

// @f4 0x14030bb20  shared/tesforms/objects/BGSFormStreamer.cpp:36
// addr: 0x14030bb20
// src: reasoned (stream buffer constructor with two array members)

extern "C" void BSStreamer_ScrapAllocator_Allocate(void* self);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct HeapPart
{
    HeapPart() { BSTArrayHeapAllocator_ctor(this); }
    ~HeapPart() { BSTArrayHeapAllocator_dtor(this); }
    void*    data;
    uint32_t capacity;
};

struct BasePart
{
    BasePart() { BSTArrayBase_ctor(this); }
    ~BasePart() { BSTArrayBase_dtor(this); }
    uint32_t size;
};

struct ArrayPart : HeapPart, BasePart
{
};

struct ScrapPart
{
    ScrapPart(uint32_t a_size)
    {
        size = a_size;
        BSStreamer_ScrapAllocator_Allocate(this);
        flags = 0;
        cursor = buffer;
    }

    void*    buffer;   // 0x00
    uint32_t size;     // 0x08
    void*    cursor;   // 0x10
    uint16_t flags;    // 0x18
};

struct FormStreamer : ScrapPart
{
    FormStreamer(uint32_t a_size);

    ArrayPart array1;  // 0x20
    ArrayPart array2;  // 0x38
    bool      done;    // 0x50
};

FormStreamer::FormStreamer(uint32_t a_size) : ScrapPart(a_size)
{
    done = false;
}

// @f4 0x14030bb80  shared/tesforms/objects/BGSFormStreamer.cpp:41
namespace ns_BSStreamer_BGSFormStreamer_WriteHeader {
class TESFile;

// The save game's write buffer.
struct BGSFormStreamer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;

    void WriteByte(uint8_t value)
    {
        *cursor = value;
        ++cursor;
    }

    void WriteUInt32(uint32_t value)
    {
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&value);
        for (int i = 0; i < 4; ++i)
            WriteByte(bytes[i]);
    }
    void WriteHeader();
};

// Writes one plugin entry to the save buffer.
struct SaveFileEntryWriter
{
    explicit SaveFileEntryWriter(BGSFormStreamer* buffer) : buffer(buffer) {}

    BGSFormStreamer* buffer;
};

// A BSTArray of pointers.
struct PointerArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The loaded plugins, full and light.  src: modding community
struct TESFileCollection
{
    PointerArray files;
    PointerArray smallFiles;
};

// src: modding community (layout of the game's form data handler)
class TESRegionList;
struct TESDataHandler
{
    uint64_t unk000;
    uint64_t pSinksA_pBuffer;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pObjectList;
    PointerArray formArrays[0x9F];
    TESRegionList* regionList;
    uint64_t unkF58;
    uint64_t arrayInteriorCells_m_pBase;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t arrayAddonNodes_m_pBase;
    uint64_t unkF80;
    uint64_t listBadForms_m_pkHead;
    uint64_t listBadForms_m_pkTail;
    uint64_t unkF98;
    uint32_t nextID;
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
    TESFileCollection compiledFileCollection;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432(PointerArray* files, const SaveFileEntryWriter& writer);
void BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9(PointerArray* files, const SaveFileEntryWriter& writer);

// Writes the version and the names of the loaded plugins, full ones first, then light ones.
void BGSFormStreamer::WriteHeader()
{
    WriteUInt32(2);
    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;

    WriteUInt32(dataHandler->compiledFileCollection.files.base.size);
    BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432(&dataHandler->compiledFileCollection.files, SaveFileEntryWriter(this));

    WriteUInt32(dataHandler->compiledFileCollection.smallFiles.base.size);
    BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9(&dataHandler->compiledFileCollection.smallFiles, SaveFileEntryWriter(this));
}
}   // namespace ns_BSStreamer_BGSFormStreamer_WriteHeader

// @f4 0x14030bc80  shared/tesforms/objects/BGSFormStreamer.cpp:68
namespace ns_BSStreamer_BGSFormStreamer_ReadHeader {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A plugin file.  src: f4decomp_symbols.json (TESFile::GetCompileIndex)
class TESFile {
public:
    uint8_t GetCompileIndex();
};

// The loaded plugin files.  src: f4decomp_symbols.json (TESDataHandler::GetListFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
};

// The data handler singleton.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A BSTArray<TESFile*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (TESFileCollection field types)
class Unknown_FileArray {
public:
    void Add(TESFile* const& arFile)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESFile*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            TESFile** slot = static_cast<TESFile**>(allocator.data) + index;
            if (slot) {
                *slot = arFile;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The plugin files a form stream refers to.  src: PC_PDB_2019 TESFileCollection
class TESFileCollection {
public:
    Unknown_FileArray FileA;
    Unknown_FileArray SmallFileA;
};

namespace BSStreamer {

// The scrap-heap buffer of a streamer.  src: PC_PDB_2019 BSStreamer::ScrapAllocator
class ScrapAllocator {
public:
    uint8_t* BufferA;
    uint32_t uiSize;
};

// Reads and writes values at a position in a buffer.  src: PC_PDB_2019 BSStreamer::BaseT
template <class Allocator>
class BaseT : public Allocator {
public:
    // Reads a value byte by byte.
    template <class T>
    BaseT& operator>>(T& arValue)
    {
        uint8_t* pValue = reinterpret_cast<uint8_t*>(&arValue);
        for (uint32_t i = 0; i < sizeof(T); ++i) {
            pValue[i] = *pLoc++;
        }
        return *this;
    }

    // Reads a string: its length, then its characters.
    BaseT& operator>>(char* apString)
    {
        uint32_t uiLength;
        *this >> uiLength;
        if (uiLength) {
            strcpy_s(apString, uiLength, reinterpret_cast<const char*>(pLoc));
            pLoc += uiLength;
        }
        return *this;
    }

    uint8_t* pLoc;
    uint16_t usVersion;
};

// src: PC_PDB_2019 BSStreamer::ScrapStreamer
class ScrapStreamer : public BaseT<ScrapAllocator> {
};

// A stream of forms and the plugin files they come from.  src: PC_PDB_2019 BSStreamer::BGSFormStreamer
class BGSFormStreamer {
public:
    void ReadHeader();

    ScrapStreamer Streamer;
    TESFileCollection Files;
    bool bMissingFiles;
};

// Reads the header: the version, then the plugin files (and, from version 2, the small plugin files).
// src: PC_PDB_2019 0x14030bc80
void BGSFormStreamer::ReadHeader()
{
    uint32_t version = 0;
    Streamer >> version;
    Streamer.usVersion = static_cast<uint16_t>(version);
    uint32_t filecount = 0;
    Streamer >> filecount;
    for (uint32_t i = 0; i < filecount; ++i) {
        char pfilename[260];
        memset(pfilename, 0, sizeof(pfilename));
        Streamer >> pfilename;
        TESFile* pFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pfilename);
        if (!pFile || pFile->GetCompileIndex() == 0xff) {
            bMissingFiles = true;
        }
        Files.FileA.Add(pFile);
    }
    if (version >= 2) {
        Streamer >> filecount;
        for (uint32_t i = 0; i < filecount; ++i) {
            char pfilename[260];
            memset(pfilename, 0, sizeof(pfilename));
            Streamer >> pfilename;
            TESFile* pFile = BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pfilename);
            if (!pFile || pFile->GetCompileIndex() == 0xff) {
                bMissingFiles = true;
            }
            Files.SmallFileA.Add(pFile);
        }
    }
}

}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadHeader

// @f4 0x14030bfd0  shared/tesforms/objects/BGSFormStreamer.cpp:116
struct Writer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

struct Source {
    uint8_t unk00[0x14];
    uint32_t value;
};

extern "C" void BSStreamer_BGSFormStreamer_WriteForm(Writer* self, Source* src)
{
    uint32_t value = (src != nullptr) ? src->value : 0;
    uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
    self->cursor[0] = bytes[0];
    ++self->cursor;
    self->cursor[0] = bytes[1];
    ++self->cursor;
    self->cursor[0] = bytes[2];
    ++self->cursor;
    self->cursor[0] = bytes[3];
    ++self->cursor;
}

// @f4 0x14030c030  shared/tesforms/objects/BGSFormStreamer.cpp:124
namespace ns_BSStreamer_BGSFormStreamer_ReadForm {
class TESFile
{
public:
    bool IsCompiledFile() const;
    void AdjustFormIDFileIndex(uint32_t& aiFormID) const;
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);
};

// Array of file pointers as laid out in TESFileCollection.
struct TESFileArray
{
    TESFile** pData;      // +0x00
    uint32_t uiCapacity;  // +0x08
    uint32_t uiPad0c;     // +0x0c
    uint32_t uiSize;      // +0x10
};

struct TESFileCollection
{
    TESFileArray Files;       // +0x00
    TESFileArray SmallFiles;  // +0x18
};

namespace BSStreamer
{
    class ScrapStreamer
    {
    public:
        template <class T>
        void Read(T& arValue) const
        {
            for (uint32_t i = 0; i < sizeof(T); ++i)
                ((uint8_t*)&arValue)[i] = *pCurrent++;
        }

        void* pBuffer;               // +0x00
        uint64_t uiSize;             // +0x08
        mutable uint8_t* pCurrent;   // +0x10
        uint64_t uiUnk18;            // +0x18
    };

    class BGSFormStreamer
    {
    public:
        void ReadForm(TESForm*& arpForm) const;

        ScrapStreamer Streamer;   // +0x00
        TESFileCollection Files;  // +0x20
        bool bMissingFiles;       // +0x50
    };
}

// src: PC_PDB_2019 0x14030c030
void BSStreamer::BGSFormStreamer::ReadForm(TESForm*& arpForm) const
{
    TESForm* pForm = 0;
    uint32_t id = 0;
    Streamer.Read(id);
    if (id) {
        TESFile* pFile = 0;
        uint32_t uiIndex = id >> 24;
        if (uiIndex == 0xFE) {
            uiIndex = (id >> 12) & 0xFFF;
            if (uiIndex < Files.SmallFiles.uiSize)
                pFile = Files.SmallFiles.pData[uiIndex];
        } else if (uiIndex < Files.Files.uiSize) {
            pFile = Files.Files.pData[uiIndex];
        }
        if (pFile && pFile->IsCompiledFile()) {
            pFile->AdjustFormIDFileIndex(id);
            pForm = TESForm::GetFormByNumericID(id);
        }
    }
    arpForm = pForm;
}
}   // namespace ns_BSStreamer_BGSFormStreamer_ReadForm

// @f4 0x14030c140  shared/tesforms/objects/BGSFormStreamer.cpp:52
extern "C" {
    void BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char(void* param_rcx, void* param_rdx);
}

int32_t BGSFormStreamer_lambda_401be432_operator_call(void* self, void* apFile)
{
    void* param_rcx_deref = *(void**)self;
    void* param_rdx_adj = (void*)((uint8_t*)apFile + 0x70);

    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char(param_rcx_deref, param_rdx_adj);

    return 1;
}

// @f4 0x14030c170  shared/tesforms/objects/BGSFormStreamer.cpp:60
extern "C" {
    void BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char(void* param_rcx, void* param_rdx);
}

int32_t BGSFormStreamer_lambda_c2f858c9_operator_call(void* self, void* apFile)
{
    void* param_rcx_deref = *(void**)self;
    void* param_rdx_adj = (void*)((uint8_t*)apFile + 0x70);

    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char(param_rcx_deref, param_rdx_adj);

    return 1;
}

// @f4 0x14030c1a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSFormStreamer_lambda_2f5b605a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSFormStreamer_lambda_2f5b605a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSFormStreamer_lambda_2f5b605a_operator_call

// @f4 0x14030c230  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSFormStreamer_lambda_6d5b4515_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14030c250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFormStreamer_lambda_6d5b4515_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSFormStreamer_lambda_6d5b4515_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSFormStreamer_lambda_6d5b4515_helper_func_cdecl

// @f4 0x14030c280  bscore/BSTArray.h:712
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct LocalTESFile
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct BGSFormStreamer
{
    char pad00[0x10];
    char* Streamer_pLoc;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *Streamer_pLoc = pBytes[i];
            ++Streamer_pLoc;
        }
    }
};

struct WriteFileNameFunctor
{
    BGSFormStreamer* pStream;   // 0x00

    void operator()(LocalTESFile* apFile) const
    {
        BGSFormStreamer* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator
{
    LocalTESFile** pCurrent;

    FileIterator(LocalTESFile** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator& operator++() { ++pCurrent; return *this; }
    LocalTESFile*& operator*() const { return *pCurrent; }
};

struct FileArray
{
    LocalTESFile** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator begin() const
    {
        LocalTESFile** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator(pResult);
    }

    FileIterator end() const
    {
        LocalTESFile** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator(pResult);
    }

    int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432(const WriteFileNameFunctor& arFunctor) const;
};

int FileArray::BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432(const WriteFileNameFunctor& functor) const
{
    FileIterator kIter = begin();
    FileIterator kEnd = end();
    for (; kIter != kEnd; ++kIter)
        functor(*kIter);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_401be432

// @f4 0x14030c360  bscore/BSTArray.h:712
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9 {
// addr: 0x14030c360
// src: public symbol name, PC_PDB_2019 0x14030c360
// BSTArray<TESFile*>::ForEach with a functor that streams each file name
// as a length prefixed, null terminated string.

struct LocalTESFile
{
    char pad00[0x70];
    char cFileName[0x104];   // 0x70
};

struct BGSFormStreamer
{
    char pad00[0x10];
    char* Streamer_pLoc;           // 0x10

    void WriteBytes(const void* apData, unsigned int auiSize)
    {
        const char* pBytes = (const char*)apData;
        for (unsigned int i = 0; i < auiSize; ++i)
        {
            *Streamer_pLoc = pBytes[i];
            ++Streamer_pLoc;
        }
    }
};

struct WriteFileNameFunctor
{
    BGSFormStreamer* pStream;   // 0x00

    void operator()(LocalTESFile* apFile) const
    {
        BGSFormStreamer* pOut = pStream;
        const char* pName = apFile->cFileName;
        unsigned int uiLength = (unsigned int)strlen(pName) + 1;
        pOut->WriteBytes(&uiLength, sizeof(uiLength));
        pOut->WriteBytes(pName, uiLength);
    }
};

struct FileIterator
{
    LocalTESFile** pCurrent;

    FileIterator(LocalTESFile** apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const FileIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    FileIterator& operator++() { ++pCurrent; return *this; }
    LocalTESFile*& operator*() const { return *pCurrent; }
};

struct FileArray
{
    LocalTESFile** pData;   // 0x00
    unsigned int uiCapacity;     // 0x08
    unsigned int uiPad0C;        // 0x0c
    unsigned int uiSize;         // 0x10

    FileIterator begin() const
    {
        LocalTESFile** pResult = 0;
        if (uiSize)
            pResult = pData;
        return FileIterator(pResult);
    }

    FileIterator end() const
    {
        LocalTESFile** pResult = 0;
        if (uiSize)
            pResult = pData + uiSize;
        return FileIterator(pResult);
    }

    int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9(const WriteFileNameFunctor& arFunctor) const;
};

int FileArray::BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9(const WriteFileNameFunctor& functor) const
{
    FileIterator kIter = begin();
    FileIterator kEnd = end();
    for (; kIter != kEnd; ++kIter)
        functor(*kIter);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_c2f858c9

// @f4 0x14030c460  bssystem/BSBasicStreamer.h:233
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_char {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dest, size_t destSize, const char* src);

struct Cls {
    uint8_t unk00[0x10];
    const char* cursor;
};

extern "C" Cls* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_char(Cls* self, char* apValue)
{
    const char* cursor2 = self->cursor;
    char buf[4];
    buf[0] = *cursor2;
    ++cursor2;
    self->cursor = cursor2;
    ++cursor2;
    buf[1] = *(cursor2 - 1);
    self->cursor = cursor2;
    ++cursor2;
    buf[2] = *(cursor2 - 1);
    self->cursor = cursor2;
    buf[3] = *cursor2;
    ++cursor2;
    uint32_t len = *reinterpret_cast<uint32_t*>(buf);
    self->cursor = cursor2;
    if (len != 0) {
        strcpy_s(apValue, len, self->cursor);
        self->cursor += len;
    }
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_char

// @f4 0x14030c4e0  bssystem/BSBasicStreamer.h:213
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char {
// addr: 0x14030c4e0
// src: PC_PDB_2019 0x14030c4e0
// src: public symbols, BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<
struct LocalBaseT {
    void* pad0;
    void* pad8;
    unsigned char* pLoc;
    unsigned short usVersion;
};

LocalBaseT& BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char(LocalBaseT* self, const char* apValue) {
    unsigned int uilen = (unsigned int)strlen(apValue) + 1;
    const unsigned char* p = (const unsigned char*)&uilen;
    for (unsigned int i = 0; i < sizeof(uilen); ++i) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    p = (const unsigned char*)apValue;
    for (unsigned int j = 0; j < uilen; ++j) {
        *self->pLoc = *p++;
        ++self->pLoc;
    }
    return *self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_char

// @f4 0x1429c30e0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer);
}

// @f4 0x142b63ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFormStreamer
