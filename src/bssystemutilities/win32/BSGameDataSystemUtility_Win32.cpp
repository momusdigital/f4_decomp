// Functions of bssystemutilities/win32/BSGameDataSystemUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "shared/DispatchObject.h"
#include "enums/BSContainer.h"

// @f4 0x14292ca40  bssystemutilities/win32/BSGameDataSystemUtility_Win32.cpp:109
namespace ns_BSGameDataSystemUtility_QInstance {
extern int S1_BSGameDataSystemUtility_Win32;
extern unsigned char BSWin32GameDataSystemUtility_vftable[];
extern void* stGameDataSystemUtility;
void BSGameDataSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSGameDataSystemUtility_QInstance_stGameDataSystemUtility();

void* BSGameDataSystemUtility_QInstance()
{
    if ((S1_BSGameDataSystemUtility_Win32 & 1) == 0)
    {
        S1_BSGameDataSystemUtility_Win32 = S1_BSGameDataSystemUtility_Win32 | 1;
        BSGameDataSystemUtility_ctor(&stGameDataSystemUtility);
        stGameDataSystemUtility = BSWin32GameDataSystemUtility_vftable;
        atexit_atonexit(atexit_BSGameDataSystemUtility_QInstance_stGameDataSystemUtility);
    }
    return &stGameDataSystemUtility;
}
}   // namespace ns_BSGameDataSystemUtility_QInstance

// @f4 0x14292caa0  bssystemutilities/win32/BSGameDataSystemUtility_Win32.cpp:40
extern const char BSWin32GameDataSystemUtility_vftable[];
void BSGameDataSystemUtility_ctor(DispatchObject* self);

DispatchObject* BSWin32GameDataSystemUtility_ctor(DispatchObject* self)
{
    BSGameDataSystemUtility_ctor(self);
    self->dispatch = BSWin32GameDataSystemUtility_vftable;
    return self;
}

// @f4 0x14292caf0  bssystemutilities/win32/BSGameDataSystemUtility_Win32.cpp:53
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Release(bool flag);  // slot 3
};

// When asked to, calls slot 3 with false.
void BSWin32GameDataSystemUtility_FindAndRegisterDLC(Object* object, bool release)
{
    if (release) {
        object->Release(false);
    }
}

// @f4 0x14292ccc0  bssystemutilities/win32/BSGameDataSystemUtility_Win32.cpp:81
namespace ns_BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call {
// Strings in the game image.
extern const char str_Data_s[];   // "Data\\%s"
extern const char str_s_ba2[];   // "%s*.ba2"
extern const char str_empty[];   // empty default

extern "C" {
char* BSFixedString_QString(const void* fixedString);   // BSFixedString::QString
void FilePathUtilities_SplitExt(const char* path, void* rootName, void* extension);  // FilePathUtilities::SplitExt
void BSsprintf_char_uint64(char* dest, unsigned int destLen, const char* format, const char* text);  // BSsprintf
void* BSFixedString_ctor_char(void* fixedString, const char* text);  // BSFixedString::BSFixedString
void BSFixedString_dtor(void* fixedString);                     // BSFixedString::~BSFixedString
void BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(void* array, const void* item);         // BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add
char BSGameDataSystemUtility_ShouldRegisterArchive(const char* fileName);                  // BSGameDataSystemUtility::ShouldRegisterArchive
__declspec(dllimport) void* FindFirstFileA(const char* fileName, void* findData);
__declspec(dllimport) int FindNextFileA(void* handle, void* findData);
__declspec(dllimport) int FindClose(void* handle);
}

// A fixed-capacity path string (BSStringT<char,260> shape).
struct BSStaticString {
    char text[260];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

// The parts of WIN32_FIND_DATAA the archive search uses.
struct BSFindData {
    uint32_t dwFileAttributes;
    uint32_t ftCreationTime[2];
    uint32_t ftLastAccessTime[2];
    uint32_t ftLastWriteTime[2];
    uint32_t nFileSizeHigh;
    uint32_t nFileSizeLow;
    uint32_t dwReserved0;
    uint32_t dwReserved1;
    char cFileName[260];
    char cAlternateFileName[14];
};

// The dynamic array of registered archive names.  // src: RTTI (BSTArray layout)
class BSFixedStringArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The utility object that owns the archive list.  // src: PDB 1.10.155 (BSWin32GameDataSystemUtility)
struct BSWin32GameDataSystemUtility {
    char unknown_000[0x6b0];
    BSFixedStringArray registeredArchives;  // 0x6b0
};

// What the archive search captures.
struct ArchiveSearchContext {
    char* searchPath;                 // 0x00, buffer for "%s*.ba2"
    BSFindData* findData;             // 0x08, receives the first match
    char* archivePath;                // 0x10, buffer for "Data\%s"
    BSWin32GameDataSystemUtility* utility;  // 0x18
};

// Adds every archive in the game data folder to the utility's registered list.
// <lambda_c2bc34709639fb47a42d508d7cb786f6>::operator()  // src: PC_PDB_2019 0x14292ccc0
int BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call(ArchiveSearchContext* context, const BSFixedString* arRegisteredESM)
{
    BSStaticString rootName;
    BSStaticString extension;
    rootName.pString = nullptr;
    rootName.sLen = 0;
    extension.pString = nullptr;
    extension.sLen = 0;
    FilePathUtilities_SplitExt(BSFixedString_QString(arRegisteredESM), &rootName, &extension);

    const char* root = rootName.pString != nullptr ? rootName.pString : str_empty;
    BSsprintf_char_uint64(context->searchPath, 0x104, str_s_ba2, root);

    void* handle = FindFirstFileA(context->searchPath, context->findData);
    if (handle != (void*)-1) {
        do {
            if (BSGameDataSystemUtility_ShouldRegisterArchive(context->findData->cFileName)) {
                BSsprintf_char_uint64(context->archivePath, 0x104, str_Data_s, context->findData->cFileName);

                BSFixedString archiveName;
                const BSFixedString* pArchiveName = (const BSFixedString*)BSFixedString_ctor_char(&archiveName, context->archivePath);

                BSFixedStringArray* archives = &context->utility->registeredArchives;
                int found = -1;
                for (unsigned int i = 0; i < archives->size && found == -1; ++i) {
                    if (static_cast<BSFixedString*>(archives->data)[i].pData == pArchiveName->pData)
                        found = i;
                }
                if (found == -1)
                    BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSPluginsFile(archives, pArchiveName);
                BSFixedString_dtor(&archiveName);
            }
        } while (FindNextFileA(handle, context->findData));
    }
    FindClose(handle);
    return BSContainer::Continue;
}
}   // namespace ns_BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call

// @f4 0x14292ce40  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_c2bc3470 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_c2bc3470(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = BSGameDataSystemUtility_Win32_lambda_c2bc3470_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_c2bc3470

// @f4 0x14292ceb0
namespace ns_BSWin32GameDataSystemUtility_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BSGameDataSystemUtility_dtor(void* object);

// src: RTTI (BSWin32GameDataSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSWin32GameDataSystemUtility
{
public:
	virtual ~BSWin32GameDataSystemUtility() { BSGameDataSystemUtility_dtor(this); }

	void* BSWin32GameDataSystemUtility_scalar_deleting_dtor(unsigned int flags);
};

void* BSWin32GameDataSystemUtility::BSWin32GameDataSystemUtility_scalar_deleting_dtor(unsigned int flags)
{
	this->BSWin32GameDataSystemUtility::~BSWin32GameDataSystemUtility();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSWin32GameDataSystemUtility_scalar_deleting_dtor

// @f4 0x142c0bda0
namespace ns_atexit_BSGameDataSystemUtility_QInstance_stGameDataSystemUtility {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char BSWin32GameDataSystemUtility_vftable[];
extern void* stGameDataSystemUtility;
void BSGameDataSystemUtility_dtor(void*);

void atexit_BSGameDataSystemUtility_QInstance_stGameDataSystemUtility()
{
    stGameDataSystemUtility = BSWin32GameDataSystemUtility_vftable;
    BSGameDataSystemUtility_dtor(&stGameDataSystemUtility);
}
}   // namespace ns_atexit_BSGameDataSystemUtility_QInstance_stGameDataSystemUtility
