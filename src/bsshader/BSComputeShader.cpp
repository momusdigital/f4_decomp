// Functions of bsshader/BSComputeShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include "types/BSReloadShaderI.h"
#include "types/BSShaderManager.h"
#include "types/BSComputeShader.h"

// @f4 0x1428dccb0  bsshader/BSComputeShader.cpp:22
namespace ns_BSComputeShader_ctor {
extern "C" {
    extern long NiRefObject_ms_uiObjects;
    extern char BSTScatterTableKernel_deadbeef_ComputeShader;
}

class BSIStream;

class NiRefObject {
public:
    virtual ~NiRefObject();
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    volatile unsigned int m_uiRefCount;
};



struct BSTScatterTableBase {
    uint32_t pad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    uint64_t padAlloc;
    void* pEntries;
    BSTScatterTableBase() throw() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_ComputeShader), pEntries(0) {}
};

namespace BSGraphics {
    class ComputeShader;
}

namespace BSShaderTechniqueIDMap {
    template <class T>
    struct MapType {
        void* pad00;
        BSTScatterTableBase table;
    };
}

class BSComputeShader : public NiRefObject, public BSReloadShaderI {
public:
    virtual ~BSComputeShader();
    virtual void Run(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    virtual void ReloadShaders(BSIStream* apStream);

    BSComputeShader(char const* apFXPFilename) throw();

    const char* pFXPFilename;
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;
};

// src: PC_PDB_2019 0x1428dccb0
BSComputeShader::BSComputeShader(char const* apFXPFilename) throw()
    : pFXPFilename(apFXPFilename)
{
    if (pFXPFilename) {
        BSShaderManager::RegisterShaderLoader(pFXPFilename, this);
    }
}
}   // namespace ns_BSComputeShader_ctor

// @f4 0x1428dcd30  bsshader/BSComputeShader.cpp:30
namespace ns_BSComputeShader_dtor {
// Releases the shader object held at self+0x18.  src: reasoned name
extern "C" void BSShaderManager_UnregisterShaderLoader(void* shader);

// Destroys the member embedded at self+0x28.  src: reasoned name
extern "C" void BSTScatterTableBase_dtor_ComputeShader(void* member);

// The BSComputeShader vtable and its BSReloadShaderI secondary vtable.  src: RTTI (class keys)
extern "C" uint8_t BSComputeShader_vftable_NiRefObject[];
extern "C" uint8_t BSComputeShader_vftable_BSReloadShaderI[];

// The NiRefObject base vtable.  src: RTTI (class key)
extern "C" uint8_t NiRefObject_vftable[];

// The live BSComputeShader count.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// A compute shader: base vtable at 0x00, reload interface at 0x10, shader pointer at 0x18 and the
// member at 0x28.  src: reasoned name
struct BSComputeShaderObject {
    void* vtable;        // 0x00
    char pad08[8];       // 0x08
    void* reloadVtable;  // 0x10
    void* shader;        // 0x18
    char pad20[8];       // 0x20
    char member28[1];    // 0x28
};

// Tears down the shader, its member, and the reload interface, then returns to the NiRefObject base and
// drops the live-instance count.  src: reasoned name
void BSComputeShader_Destroy(BSComputeShaderObject* self)
{
    *(void**)self = BSComputeShader_vftable_NiRefObject;
    self->reloadVtable = BSComputeShader_vftable_BSReloadShaderI;

    if (self->shader != NULL)
        BSShaderManager_UnregisterShaderLoader(self->shader);

    BSTScatterTableBase_dtor_ComputeShader(self->member28);

    *(void**)self = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSComputeShader_dtor

// @f4 0x1428dcd90  bsshader/BSComputeShader.cpp:39
namespace ns_BSComputeShader_Run {
// Target: BSComputeShader_Run (100 bytes)
namespace BSGraphics {
class ComputeShader { public: unsigned int id; };
struct Renderer {
    void RunComputeShader(ComputeShader* shader, unsigned int x, unsigned int y, unsigned int z);
};
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

struct Entry {
    BSGraphics::ComputeShader* value;
    Entry* next;
};

struct ShaderSet {
    char pad0[0x2c];
    unsigned int capacity;
    char pad30[0x8];
    Entry* sentinel;
    char pad40[0x8];
    Entry* entries;

    Entry* Find(unsigned int key) {
        Entry* found = nullptr;
        if (entries) {
            Entry* e = &entries[(unsigned long long)((capacity - 1) & key)];
            if (e && e->next) {
                do {
                    if (e->value->id == key) { found = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }

    void Dispatch(unsigned int key, unsigned int x, unsigned int y, unsigned int z);
};

// src: reasoned name (looks up compute shader by id and dispatches it)
void ShaderSet::Dispatch(unsigned int auiTechniqueID, unsigned int auiThreadsX, unsigned int auiThreadsY, unsigned int auiThreadsZ) {
    BSGraphics::ComputeShader* shader = nullptr;
    Entry* p = Find(auiTechniqueID);
    if (p) shader = p->value;
    BSGraphics_gRenderer.RunComputeShader(shader, auiThreadsX, auiThreadsY, auiThreadsZ);
}
}   // namespace ns_BSComputeShader_Run

// @f4 0x1428dce00  bsshader/BSComputeShader.cpp:106
namespace ns_BSComputeShader_LoadTechniquesFromStream {
struct CacheStream {
  void *resource;
  bool available;
};
struct BSIStream {
  void *owner;
  CacheStream spStream;
};
struct ShaderRecord {
  unsigned id;
};
struct ShaderSlot {
  ShaderRecord *value;
  ShaderSlot *next;
  void set(ShaderRecord *record, ShaderSlot *link) {
    value = record;
    next = link;
  }
};
struct ShaderTable {
  unsigned state, capacity, available, cursor;
  ShaderSlot *end;
  void *allocator;
  ShaderSlot *entries;
};
struct BSComputeShader {
  unsigned char header[0x28];
  ShaderTable shaders;
    unsigned LoadTechniquesFromStream(BSIStream *input);
};
struct ShaderManager;
extern ShaderManager BSGraphics_gRenderer;
extern ShaderRecord *BSGraphics_Renderer_CreateComputeShaderFromStream(ShaderManager *, BSIStream *);
extern void BSIOStreamTraits_Read(CacheStream *, void *, unsigned);
extern void BSTScatterTableBase_Rehash_ComputeShader(ShaderTable *);

inline bool insertRecord(ShaderTable &table, ShaderRecord *record,
                         unsigned hash) {

  ShaderSlot *entries = table.entries;
  if (!entries)
    return false;
  unsigned mask = table.capacity - 1;
  ShaderSlot *bucket = entries + (size_t(hash) & mask);
  if (!bucket->next) {
    bucket->set(record, table.end);
    --table.available;
    return true;
  }
  ShaderSlot *slot = bucket;
  do {
    if (slot->value->id == record->id) {
      slot->value = record;
      return true;
    }
    slot = slot->next;
  } while (slot != table.end);
  unsigned remaining = table.available;
  ShaderSlot *freeSlot = 0;
  if (!remaining)
    return false;
  do {
    table.cursor = (table.cursor - 1) & mask;
    ShaderSlot *probe = entries + table.cursor;
    if (!probe->next)
      freeSlot = probe;
  } while (!freeSlot);
  table.available = static_cast<unsigned>(remaining - 1);
  ShaderSlot *home = entries + (size_t(table.capacity - 1) & bucket->value->id);
  if (bucket == home) {
    freeSlot->set(record, bucket->next);
    bucket->next = freeSlot;
  } else {
    while (home->next != bucket)
      home = home->next;
    memcpy_s(freeSlot, sizeof(*freeSlot), bucket, sizeof(*bucket));
    home->next = freeSlot;
    bucket->next = table.end;
    bucket->value = record;
  }
  return true;
}

unsigned BSComputeShader::LoadTechniquesFromStream(BSIStream *input) {

  if (input->spStream.available) {
    unsigned version = 0, uinumhs = 0, uinumds = 0, uinumps = 0, uinumcs = 0;
    BSIOStreamTraits_Read(&input->spStream, &version, sizeof(version));
    BSIOStreamTraits_Read(&input->spStream, &uinumhs, sizeof(uinumhs));
    BSIOStreamTraits_Read(&input->spStream, &uinumds, sizeof(uinumds));
    BSIOStreamTraits_Read(&input->spStream, &uinumps, sizeof(uinumps));
    BSIOStreamTraits_Read(&input->spStream, &uinumcs, sizeof(uinumcs));
    for (unsigned i = 0; i < uinumcs; ++i) {
      ShaderRecord *record = BSGraphics_Renderer_CreateComputeShaderFromStream(&BSGraphics_gRenderer, input);
      if (!record)
        continue;
      ShaderTable &table = shaders;
      unsigned hash = record->id;
      while (!insertRecord(table, record, hash))
        BSTScatterTableBase_Rehash_ComputeShader(&table);
    }
  }
  return shaders.capacity - shaders.available;
}
}   // namespace ns_BSComputeShader_LoadTechniquesFromStream

// @f4 0x1428dd050  bsshader/BSComputeShader.cpp:132
class BSIStream;



// src: PC_PDB_2019 0x1428dd050
void BSComputeShader::ReloadShaders(BSIStream* apStream) {
    LoadTechniquesFromStream(apStream);
}

// @f4 0x1428dd060  bsshader/BSComputeShader.cpp:137
namespace ns_BSComputeShader_FreeComputeShaders {
extern unsigned char BSGraphics_gRenderer[];
extern void __fastcall BSGraphics_Renderer_DestroyShader_ComputeShader(void* renderer, void* shader); // src: PDB 1.10.155 BSGraphics::Renderer::DestroyShader

// One entry of the compute-shader scatter table.
struct ComputeShaderEntry {
    void* shader;
    void* next;
};

// BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader *>.  src: PDB 1.10.155
struct ComputeShaderMapType {
    unsigned char unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    unsigned char unk18;
    ComputeShaderEntry* pTable;
    unsigned __int64 unk28;
};

// BSComputeShader.  src: PDB 1.10.155
struct BSComputeShader {
    void* vtable;
    unsigned int refCount;
    unsigned int unk0c;
    void* unk10;
    void* unk18;
    const char* pFXPFilename;
    ComputeShaderMapType ComputeShaderMap;
    void FreeComputeShaders();
};

// BSComputeShader::FreeComputeShaders  // src: PDB 1.10.155
void BSComputeShader::FreeComputeShaders()
{
    ComputeShaderEntry* entry = ComputeShaderMap.pTable;
    if (entry != nullptr)
    {
        for (unsigned int count = ComputeShaderMap.uiSize; count != 0; ++entry)
        {
            --count;
            if (entry->next != nullptr)
            {
                BSGraphics_Renderer_DestroyShader_ComputeShader(BSGraphics_gRenderer, entry->shader);
                entry->next = nullptr;
            }
        }
    }
    else
    {
        ComputeShaderMap.uiSize = 0;
    }

    unsigned int size = ComputeShaderMap.uiSize;
    ComputeShaderMap.uiFree = size;
    ComputeShaderMap.uiLastFree = size;
}
}   // namespace ns_BSComputeShader_FreeComputeShaders

// @f4 0x1428dd0e0
namespace ns_BSComputeShader_scalar_deleting_dtor {
struct BSComputeShader;

struct BSComputeShader
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* pFXPFilename; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BSComputeShader_vftable_NiRefObject[];
extern unsigned char BSComputeShader_vftable_BSReloadShaderI[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSShaderManager_UnregisterShaderLoader(void*, int);
void* BSTScatterTableBase_dtor_ComputeShader(void*);

void* BSComputeShader_scalar_deleting_dtor(BSComputeShader* apArg1, int apArg2)
{
    apArg1->m0 = BSComputeShader_vftable_NiRefObject;
    apArg1->m10 = BSComputeShader_vftable_BSReloadShaderI;
    if (apArg1->pFXPFilename != 0)
    {
        BSShaderManager_UnregisterShaderLoader(apArg1->pFXPFilename, apArg2);
    }
    BSTScatterTableBase_dtor_ComputeShader(&apArg1->m28);
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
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
}   // namespace ns_BSComputeShader_scalar_deleting_dtor
