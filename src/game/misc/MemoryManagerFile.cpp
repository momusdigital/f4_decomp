// Functions of game/misc/MemoryManagerFile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/BSSystemFile.h"

// @f4 0x140d551c0  game/misc/MemoryManagerFile.cpp:23
void BSSystemFile_ctor_char(char*, char*, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);
extern char MemoryManagerFile_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* MemoryManagerFile_ctor(char* self, char* apFileName)
{
    *reinterpret_cast<char**>(self) = MemoryManagerFile_vftable;
    uint32_t value1 = 2 - 1;
    BSSystemFile_ctor_char((self + 0x8), apFileName, value1, BSSystemFile::OM_CREAT, 0x0, 0x0, 0x0);
    return self;
}

// @f4 0x140d55210  game/misc/MemoryManagerFile.cpp:27
namespace ns_MemoryManagerFile_dtor {

struct MemoryManagerFile
{
	void** pVtable;
	BSSystemFile File;
};
extern void* MemoryManagerFile_vftable[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(MemoryManagerFile* apThis);

void MemoryManagerFile_dtor(MemoryManagerFile* apThis)
{
	apThis->pVtable = MemoryManagerFile_vftable;
	BSSystemFile_dtor(&apThis->File);
	IMemoryManagerFile_dtor(apThis);
}
}   // namespace ns_MemoryManagerFile_dtor

// @f4 0x140d55240  game/misc/MemoryManagerFile.cpp:38
uint32_t BSSystemFile_DoRead(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Read(char* self, char* apData, char* aSize)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoRead((self + 0x8), apData, aSize, &out1);
    *reinterpret_cast<uint32_t*>((self + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((self + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}

// @f4 0x140d55270  game/misc/MemoryManagerFile.cpp:52
uint32_t BSSystemFile_DoWrite(char*, char*, char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Write(char* self, char* apData, char* aSize)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoWrite((self + 0x8), apData, aSize, &out1);
    *reinterpret_cast<uint32_t*>((self + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((self + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}

// @f4 0x140d552a0  game/misc/MemoryManagerFile.cpp:64
uint32_t BSSystemFile_DoGetSize(char*, uint32_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MemoryManagerFile_Size(char* self)
{
    uint32_t out1;
    uint32_t result1 = BSSystemFile_DoGetSize((self + 0x8), &out1);
    *reinterpret_cast<uint32_t*>((self + 0x8)) &= 0x80000000;
    *reinterpret_cast<uint32_t*>((self + 0x8)) |= result1;
    uint32_t value2 = out1;
    return value2;
}

// @f4 0x140d552d0  game/misc/MemoryManagerFile.cpp:78
extern "C" int BSSystemFile_DoSeek(void* field, int64_t offset, uint32_t zero, void* out);

// src: reasoned name
struct Self
{
    uint8_t  m_auGap00[8];
    uint32_t m_uFlags;  // 0x08
};

// src: reasoned name — seeks and keeps the high flag bit.
void MemoryManagerFile_Seek(Self* self, int32_t offset)
{
    int64_t newPosition;
    int result = BSSystemFile_DoSeek(&self->m_uFlags, offset, 0, &newPosition);
    self->m_uFlags = (self->m_uFlags & 0x80000000) | result;
}

// @f4 0x140d553e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFile_dtor(void*, int);

void* IMemoryManagerFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMemoryManagerFile_dtor(apArg1, apArg2);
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

// @f4 0x140d55440
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IMemoryManagerFileFactory_dtor(void*, int);

void* IMemoryManagerFileFactory_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IMemoryManagerFileFactory_dtor(apArg1, apArg2);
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

// @f4 0x140d554a0
namespace ns_MemoryManagerFile_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct MemoryManagerFile
{
	void** pVtable;
	BSSystemFile File;
};
extern void* MemoryManagerFile_vftable[];
void BSSystemFile_dtor(void* apThis);
void IMemoryManagerFile_dtor(MemoryManagerFile* apThis);

MemoryManagerFile* MemoryManagerFile_scalar_deleting_dtor(MemoryManagerFile* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MemoryManagerFile_vftable;
	BSSystemFile_dtor(&apThis->File);
	IMemoryManagerFile_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MemoryManagerFile_scalar_deleting_dtor

// @f4 0x140d55510
namespace ns_MemoryManagerFileFactory_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct MemoryManagerFileFactory
{
	void** pVtable;
};
extern void* MemoryManagerFileFactory_vftable[];
void IMemoryManagerFileFactory_dtor(MemoryManagerFileFactory* apThis);

MemoryManagerFileFactory* MemoryManagerFileFactory_scalar_deleting_dtor(MemoryManagerFileFactory* apThis, unsigned int auiFlags)
{
	apThis->pVtable = MemoryManagerFileFactory_vftable;
	IMemoryManagerFileFactory_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MemoryManagerFileFactory_scalar_deleting_dtor

// @f4 0x140d55570  game/misc/MemoryManagerFile.cpp:224
// src: PC_PDB_2019 0x140d55570 = `anonymous namespace'::MemoryManagerFileFactory::CloseSingletonFile (facts: Mathisto). Kept as FUN_: the anonymous-namespace decorated name carries a per-file hash (?A0x89b154ec) that cannot be reproduced here.

struct Task {
    virtual void Execute(uint32_t flags);
};

struct TaskObject {
    uint8_t unk00[8];
    Task task;          // +0x08
    uint8_t unk10[0x10];
    long refCount;      // +0x20
};

bool MemoryManagerFileFactory_CloseSingletonFile(TaskObject* self, Task** out)
{
    bool closed = (*out == &self->task) && (_InterlockedCompareExchange(&self->refCount, 0, 1) == 1);
    if (closed) {
        _mm_mfence();
        (*out)->Execute(0);
        *out = 0;
    }
    return closed;
}

// @f4 0x140d556a0  game/misc/MemoryManagerFile.cpp:191
namespace ns_MemoryManagerFileFactory_OpenSingletonFile {
struct BSSystemFile;
void BSSystemFile_ctor_char(BSSystemFile* handle, const char* path, uint32_t mode, uint32_t share, bool flag0, void* extra,
                   bool flag1) throw();

// The open file behind a memory manager file; set up by the engine's own code.
struct BSSystemFile {
    BSSystemFile(const char* path) throw() { BSSystemFile_ctor_char(this, path, ::BSSystemFile::AM_RDWR, ::BSSystemFile::OM_CREAT, false, 0, false); }

    uint64_t storage[2];
};

// A file the memory manager writes its reports to.  src: RTTI
class MemoryManagerFile {
public:
    MemoryManagerFile(const char* path) throw() : handle(path) {}

    virtual void Unk00() throw();

    BSSystemFile handle;
};

// A flag that one user at a time can claim.
struct ClaimFlag {
    bool TryClaim() throw()
    {
        bool claimed = _InterlockedCompareExchange(&state, 1, 0) == 0;
        if (claimed) {
            _mm_mfence();
        }
        return claimed;
    }

    long state;
};

// Hands out the one memory manager file it has room for.
struct MemoryManagerFileFactory {
    bool OpenSingletonFile(const char* path, MemoryManagerFile** file) throw();

    uint64_t unk00;
    uint64_t storage[3];
    ClaimFlag inUse;
};

// Opens the file in the factory's own storage when it is not in use yet; false when it is.
bool MemoryManagerFileFactory::OpenSingletonFile(const char* apFileName, MemoryManagerFile** apResult) throw()
{
    bool claimed = inUse.TryClaim();
    if (claimed) {
        *apResult = new (storage) MemoryManagerFile(apFileName);
    }
    return claimed;
}
}   // namespace ns_MemoryManagerFileFactory_OpenSingletonFile

// @f4 0x142aa3710  game/misc/MemoryManagerFile.cpp:247
extern unsigned char theFactory[];
extern void* BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS;
void atexit_atonexit(void (*)());
void atexit_theFactory();

void init_theFactory()
{
    BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS = theFactory;
    atexit_atonexit(atexit_theFactory);
}

// @f4 0x142bdc3b0
namespace ns_atexit_theFactory {
class FileFactory;
// The destructor of the base class, still without a name in the symbol map.
void IMemoryManagerFileFactory_dtor(FileFactory* factory);

namespace {
class MemoryManagerFileFactory
{
public:
    virtual ~MemoryManagerFileFactory() { IMemoryManagerFileFactory_dtor(reinterpret_cast<FileFactory*>(this)); }
};
}
extern uint64_t theFactory;

// Exit-time destructor of the global file factory of the memory manager.
void atexit_theFactory()
{
    reinterpret_cast<MemoryManagerFileFactory&>(theFactory).MemoryManagerFileFactory::~MemoryManagerFileFactory();
}
}   // namespace ns_atexit_theFactory
