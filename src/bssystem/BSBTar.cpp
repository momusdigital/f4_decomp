// Functions of bssystem/BSBTar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include <memory>
#include "BSScrapArray.h"
#include <cstdint>
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSSystemFile.h"

// @f4 0x141b616d0  bssystem/BSBTar.cpp:225
namespace ns_BTar_SourceFile_ctor_BSBTar {
void BSFixedString_ctor_2(void* object, void* source);

struct SourceFile {
    char first[8];   // 00
    char second[8];  // 08
};

// src: reasoned; copies the source into both halves (BSFixedString_ctor_2) and returns the pair. Name unknown.
SourceFile* BTar_SourceFile_ctor_BSBTar(SourceFile* pair, void* aFileOnDisk)
{
    BSFixedString_ctor_2(pair, aFileOnDisk);
    BSFixedString_ctor_2(pair->second, aFileOnDisk);
    return pair;
}
}   // namespace ns_BTar_SourceFile_ctor_BSBTar

// @f4 0x141b61710  bssystem/BSBTar.cpp:235
namespace ns_BTar_SourceFile_ctor_BSBTar_2 {
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* BTar_SourceFile_ctor_BSBTar_2(NiObject* object1, NiObject* aFileOnDisk, NiObject* aTarName)
{
    BSFixedString_ctor_2(object1, aFileOnDisk);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), aTarName);
    return object1;
}
}   // namespace ns_BTar_SourceFile_ctor_BSBTar_2

// @f4 0x141b61750  bssystem/BSBTar.cpp:243
namespace ns_BTar_CalculateSize {
// src: PC_PDB_2019 0x141b61750
namespace BTar {
struct SourceFile {
    uint64_t first;
    uint64_t second;
};
struct FileArray : BSTArrayHeapAllocator, BSTArrayBase {
};
}  // namespace BTar

uint64_t CalculateFileSize(const BTar::SourceFile* file);

namespace BTar {

unsigned __int64 CalculateSize(const FileArray& aFiles) {
    unsigned __int64 total = 8;
    const SourceFile* end = nullptr;
    const SourceFile* begin = nullptr;
    if (aFiles.size != 0) {
        begin = static_cast<const SourceFile*>(aFiles.data);
        end = begin + aFiles.size;
    }
    for (const SourceFile* p = begin; p != end; ++p) {
        total += CalculateFileSize(p);
    }
    return total;
}

}  // namespace BTar
}   // namespace ns_BTar_CalculateSize

// @f4 0x141b617b0  bssystem/BSBTar.cpp:258
namespace ns_BTar_Create {
namespace BSStorageDefs {
    enum ErrorCode { NONE, FAILED, NOTSUPPORTED };
    enum SeekMode { BEGIN, CUR, END };

    class StreamBuffer {
    public:
        uint64_t Capacity;
        MemoryManager::AutoScrapBuffer Buffer;
        unsigned char* pHead;
    };
}


class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::NONE)
                return error;
            BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
            memcpy(buffer->pHead, &value, sizeof(T));
            buffer->pHead += sizeof(T);
            return BSStorageDefs::NONE;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return !size ? nullptr : static_cast<const T*>(this->data); }
    const T* end() const { return !size ? nullptr : static_cast<const T*>(this->data) + size; }
};

namespace BTar {
    enum Result { SUCCESS, BAD_HEADER, NO_FILES, CANT_READ, CANT_CREATE_DEST_DIR, CANT_CREATE_FILE, FILE_WRITE_FAIL };
    class SourceFile {
    public:
        BSFixedString FileOnDisk;
        BSFixedString TarName;
    };
}

BTar::Result WriteFile_BSStorage_BTar(BSStorage& destination, const BTar::SourceFile& file);

namespace BTar {
    // src: PC_PDB_2019 0x141b617b0
    Result Create(BSStorage& arDestination, const BSTArray<SourceFile, BSTArrayHeapAllocator>& aFiles)
    {
        Result result = aFiles.size > UINT16_MAX ? BAD_HEADER : SUCCESS;
        if (result == SUCCESS && arDestination.Write<uint32_t>(0x52415442))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(1))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS && arDestination.Write<uint16_t>(static_cast<uint16_t>(aFiles.size)))
            result = FILE_WRITE_FAIL;
        if (result == SUCCESS) {
            for (const SourceFile& file : aFiles) {
                result = WriteFile_BSStorage_BTar(arDestination, file);
                if (result != SUCCESS)
                    break;
            }
        }
        return result;
    }
}
}   // namespace ns_BTar_Create

// @f4 0x141b61e90  bssystem/BSBTar.cpp:68
namespace ns_WriteFile {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];


struct BTar_SourceFile
{
    BSFixedString FileOnDisk;
    BSFixedString TarName;
};

struct BSSystemFileStorage
{
    uint64_t pad00[8];
};

struct StreamBuffer
{
    uint64_t pad00[2];
    uint64_t* pHead;
};

typedef uint32_t (*BSStorageWriteFn)(void*, uint64_t, const void*);

struct BSStorage
{
    BSStorageWriteFn* vtable;
    uint64_t pad08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
    uint8_t pad19[7];
};

const char* BSFixedString_QString(const BSFixedString* str);
uint32_t BSStorage_WriteString(BSStorage* storage, const char* text, bool flush);
uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint64_t size);
void BSSystemFileStorage_ctor(BSSystemFileStorage* file, const char* path, uint32_t flags, uint32_t mode);
bool BSSystemFileStorage_IsGood(const BSSystemFileStorage* file);
uint64_t BSSystemFileStorage_GetSize(const BSSystemFileStorage* file);
uint32_t BSSystemFileStorage_Read(BSSystemFileStorage* file, uint64_t size, const void* buffer);
void BSSystemFileStorage_dtor(BSSystemFileStorage* file);
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* buffer, bool aligned);

namespace
{
// src: PC_PDB_2019 0x141b61e90
uint32_t WriteFile(BSStorage& aBTarFile, const BTar_SourceFile& aFile)
{
    BSSystemFileStorage fileToTar;
    uint64_t fileSize;
    uint32_t error;
    struct { uint8_t* p; } buffer;
    uint64_t chunk;

    BSSystemFileStorage_ctor(&fileToTar, BSFixedString_QString(&aFile.FileOnDisk), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE);
    fileSize = BSSystemFileStorage_IsGood(&fileToTar) ? BSSystemFileStorage_GetSize(&fileToTar) : 0;
    error = BSStorage_WriteString(&aBTarFile, BSFixedString_QString(&aFile.TarName), true) != 0 ? 6 : 0;

    if (error == 0)
    {
        uint64_t value = fileSize;
        uint32_t status;
        if (aBTarFile.UseStreamBuffer != false && aBTarFile.upStreamBuffer != 0)
        {
            status = BSStorage_PrepareStreamBuffer(&aBTarFile, 8);
            if (status == 0)
            {
                StreamBuffer* streamBuffer = aBTarFile.upStreamBuffer;
                *streamBuffer->pHead = value;
                streamBuffer->pHead += 1;
            }
        }
        else
        {
            status = aBTarFile.vtable[5](&aBTarFile, 8, &value);
        }
        if (status != 0)
            error = 6;
    }

    if (fileSize != 0 && error == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        buffer.p = (uint8_t*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa00000, 0, false);
        while (fileSize != 0 && error == 0)
        {
            chunk = 0xa00000;
            if (fileSize < chunk)
                chunk = fileSize;
            error = BSSystemFileStorage_Read(&fileToTar, chunk, buffer.p) != 0 ? 3 : 0;
            if (error == 0)
            {
                if (aBTarFile.vtable[5](&aBTarFile, chunk, buffer.p) != 0)
                    error = 6;
            }
            fileSize -= chunk;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, buffer.p, false);
    }

    BSSystemFileStorage_dtor(&fileToTar);
    return error;
}
}
}   // namespace ns_WriteFile

// @f4 0x141b62060  bssystem/BSBTar.cpp:103
namespace ns_ReadHeader {
namespace BTar
{
    enum Result
    {
        kOK = 0,
        kBadFormat = 1,
        kReadError = 3
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 aBytes, void* apBuffer) const;
    template <class T> __forceinline BSStorageDefs::ErrorCode ReadT(T& arOut) const
    {
        T value;
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &value);
        if (eErr == BSStorageDefs::kSuccess)
            arOut = value;
        return eErr;
    }
};

namespace
{
// src: PC_PDB_2019 0x141b62060
BTar::Result ReadHeader(const BSStorage& aSource, unsigned short& arOutVersion, unsigned short& arOutFileCount)
{
    unsigned int uiMagic = 0;
    BTar::Result eResult = aSource.ReadT(uiMagic) ? BTar::kReadError : BTar::kOK;
    if (eResult == BTar::kOK)
    {
        if (uiMagic != 0x52415442)
            eResult = BTar::kBadFormat;
        else
        {
            if (aSource.ReadT(arOutVersion) == BSStorageDefs::kSuccess)
            {
                if (arOutVersion != 1)
                    eResult = BTar::kBadFormat;
                else
                {
                    if (aSource.ReadT(arOutFileCount))
                        eResult = BTar::kReadError;
                }
            }
            else
                eResult = BTar::kReadError;
        }
    }
    return eResult;
}
}
// Keeps the internal function referenced so it is emitted.
BTar::Result (*g_pfnReadHeader)(const BSStorage&, unsigned short&, unsigned short&) = &ReadHeader;
}   // namespace ns_ReadHeader

// @f4 0x141b62120  bssystem/BSBTar.cpp:133
namespace ns_PassesBlacklist {
// src: PC_PDB_2019 0x141b62120
// BSSystem/BSBTar.cpp


template <int N>
class BSStaticStringT
{
public:
    BSStaticStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}

    char m_buffer[N + 4];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    char m_pad[12];
};

namespace FilePathUtilities
{
    bool SplitExt(char const* apPath, BSStaticStringT<260>& arRoot, BSStaticStringT<260>& arExtension) throw();
}

class BSFixedString
{
public:
    BSFixedString() throw();
    explicit BSFixedString(char const* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& arOther) throw();
    char const* QString() const throw();

    bool operator==(BSFixedString const& arOther) const throw() { return pData == arOther.pData; }

    char const* pData;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    T const* GetData() const throw() { return static_cast<T const*>(data); }
};

extern char const str_empty;

namespace
{

    // True when the filename's extension is not in the blacklist (or no blacklist was given).
    bool PassesBlacklist(BSFixedString const& aFilename, BSScrapArray<BSFixedString> const* apExtensionBlacklist) throw()
    {
        bool result = true;
        if (apExtensionBlacklist)
        {
            unsigned int i = 0;
            BSStaticStringT<260> root;
            BSStaticStringT<260> extension;
            BSFixedString extensionCI;

            if (FilePathUtilities::SplitExt(aFilename.QString(), root, extension))
                extensionCI = BSFixedString(extension.pString ? extension.pString : &str_empty);

            unsigned int index = 0xFFFFFFFFu;
            unsigned int count = apExtensionBlacklist->size;
            for (; i < count; ++i)
            {
                if (index != 0xFFFFFFFFu)
                    break;
                if (apExtensionBlacklist->GetData()[i] == extensionCI)
                    index = i;
            }
            result = index == 0xFFFFFFFFu;
        }
        return result;
    }
}
}   // namespace ns_PassesBlacklist

// @f4 0x141b625a0  bscore/bstarrayalg.h:197
int32_t Find_BSFixedString_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x141b625f0  bscore/bstarrayalg.h:220
struct ListedObject;

// Pointer array (heap block at 0x08, count at 0x18).
struct ObjectArray
{
    void* allocatorHeader;
    ListedObject** data;  // 0x08
    uint32_t capacity;    // 0x10
    uint32_t pad14;
    uint32_t size;        // 0x18

    uint32_t Find_BSFixedString_BSScrapArrayAllocator_BSFixedString(ListedObject* const* object) const;
};

// Returns the index of the first slot holding the object, or -1.
uint32_t ObjectArray::Find_BSFixedString_BSScrapArrayAllocator_BSFixedString(ListedObject* const* object) const
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i)
    {
        if (data[i] == *object)
            index = i;
    }
    return index;
}

// @f4 0x141b62690
namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSBTar {
void BSFixedString_ctor_2(void*);
void* BTar_ArchiveInfo_FileInfo_ctor(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSBTar

// @f4 0x141b626c0  bssystem/BSBTar.h:69
namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSFixedString {
// The engine's interned string; its copy constructor is in the shared symbol map.
// src: reasoned name (shared symbol map)
class BSFixedString {
public:
    void* data;  // +0x00
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
};

// A named value: a string followed by a pointer payload.
// src: reasoned name
class NamedValue {
public:
    BSFixedString name;  // +0x00
    void* value;         // +0x08

    NamedValue(const BSFixedString& a_name, void* a_value);
};

// Stores a copy of the name and the payload.
// src: reasoned name
NamedValue::NamedValue(const BSFixedString& aName, void* aSize)
    : name(aName), value(aSize)
{
}
}   // namespace ns_BTar_ArchiveInfo_FileInfo_ctor_BSFixedString

// @f4 0x141b62700  VC/Memory:1555
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_dtor(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141b62780  VC/Memory:1169
namespace ns_std_default_delete_unsigned_char_0_operator_call {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_default_delete_unsigned_char_0_operator_call(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_unsigned_char_0_operator_call

// @f4 0x141b627c0
namespace ns_BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BTar_ArchiveInfo_FileInfo_scalar_deleting_dtor

// @f4 0x141b62820  bscore/BSTArray.inl:602
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSFixedString_ctor_2(void* a1, void* a2);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add(void* pThis, void* amValue) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
    if (elem) {
        BSFixedString_ctor_2(elem, amValue);
        *reinterpret_cast<uint64_t*>(elem + 8) = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(amValue) + 8);
    }
    return idx;
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Add

// @f4 0x141b628b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BTar {
struct BTar_ArchiveInfo_FileInfo;  // BTar::ArchiveInfo::FileInfo

// BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>
struct BTar_ArchiveInfo_FileInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BTar_ArchiveInfo_FileInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BTar::ArchiveInfo::FileInfo) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BTar

// @f4 0x141b628f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedString_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_Clear

// @f4 0x141b62960  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems {
void BSFixedString_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(entry);
        ++entry;
    }
}
}   // namespace ns_BSTArray_BTar_ArchiveInfo_FileInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b629c0  VC/Memory:1614
namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete(void* const* storage)
{
    void* block = *storage;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_std_unique_ptr_unsigned_char_0_std_default_delete_unsigned_char_0_Delete
