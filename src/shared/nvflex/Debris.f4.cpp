// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <stdio.h>
#include "MemoryManager.h"

// @f4 0x14025e360  shared/nvflex/Debris.cpp:502
namespace ns_NVFlex_InitDebris {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

namespace NVFlex {

struct DebrisTemplate;

// A BSTArray<DebrisTemplate*>.  src: PC_PDB_2019 (BSTArray<NVFlex::DebrisTemplate*> copy constructor)
struct Unknown_TemplateArray {
    Unknown_TemplateArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_TemplateArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(Unknown_TemplateArray* array, const Unknown_TemplateArray& other);

// A BSTArray<BSTArray<DebrisTemplate*>>.
struct Unknown_Array {
    Unknown_TemplateArray* Data() const { return static_cast<Unknown_TemplateArray*>(allocator.data); }

    void Add(const Unknown_TemplateArray& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_TemplateArray));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        Unknown_TemplateArray* slot = Data() + index;
        if (slot) {
            BSTArray_NVFlex_DebrisTemplate_BSTArrayHeapAllocator_ctor(slot, item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern Unknown_Array NVFlex_debrisTemplates;

void LoadDebrisPrefs();
void InitDebris();

// Fills the debris template table with 24 empty template lists, then loads the debris preferences.
// src: PC_PDB_2019 0x14025e360
void InitDebris()
{
    for (int i = 0; i < 24; ++i) {
        Unknown_TemplateArray empty;
        NVFlex_debrisTemplates.Add(empty);
    }
    LoadDebrisPrefs();
}

}
}   // namespace ns_NVFlex_InitDebris

// @f4 0x14025f660  shared/nvflex/Debris.cpp:266
namespace ns_NVFlex_LoadDebris {
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
  NiPoint4 rows[3];
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
class NiAVObject {
public:
  char objectState[0x30];
  NiMatrix3 rotation;
  NiPoint3 translation;
};
struct FlexExtAsset;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
static inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
static inline char *AllocatePath(size_t bytes) {
  return static_cast<char *>(
      MemoryManager_Allocate(GetMemoryManager(), bytes, 0, false));
}
struct ModelEntry {
  char entryState[0x20];
  NiAVObject *model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(1), priority(0) {
    useLOD = 1;
    forceLoad = 0;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int BSModelDB_Demand_BSResource(const char *, void *, void *);
extern FlexExtAsset *NVFlex_ConvertMeshToFlexAsset(NiAVObject *, float, float, const char *);

namespace NVFlex {
struct DebrisTemplate {
  char *path;
  FlexExtAsset *asset;
  float scale;
  char particleState[20];
  DebrisTemplate() : path(0), asset(0) {}
};
// src: PC_PDB_2019 0x14025f660
DebrisTemplate *LoadDebris(const char *path, float scale,
                           float particleSpacingScale) {
  ModelArgs argstype;
  ModelHandle hmodel;
  int error = BSModelDB_Demand_BSResource(path, &hmodel, &argstype);
  if (!error) {
    NiAVObject *root = hmodel.entry->model;
    FlexExtAsset *asset =
        NVFlex_ConvertMeshToFlexAsset(root, scale, particleSpacingScale, path);
    root->translation.x = 0;
    root->translation.y = 0;
    root->translation.z = 0;
    root->rotation = NiMatrix3_IDENTITY;
    DebrisTemplate *result = new (MemoryManager_Allocate(
        GetMemoryManager(), sizeof(DebrisTemplate), 0, false)) DebrisTemplate;
    result->asset = asset;
    result->scale = scale;
    result->path = AllocatePath(strlen(path) + 1);
    strcpy(result->path, path);
    return result;
  } else {
    printf("%s:", path);
    if (error == 1)
      printf("EC_NOT_EXIST\n");
    else if (error == 2)
      printf("EC_INVALID_PATH\n");
    else if (error == 3)
      printf("EC_FILE_ERROR\n");
    else if (error == 4)
      printf("EC_INVALID_TYPE\n");
    else if (error == 5)
      printf("EC_MEMORY_ERROR\n");
    else if (error == 7)
      printf("EC_INVALID_PARAM\n");
    else if (error == 8)
      printf("EC_UNSUPPORTED\n");
    else
      printf("POOP ERROR\n");
    return 0;
  }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_LoadDebris

// @f4 0x140260a70  VC/fstream:950
extern "C" int std_basic_filebuf_char_std_char_traits_char_Init_Stinit;

namespace std {

template <class T>
struct char_traits {
    typedef T char_type;
    typedef int int_type;
    typedef int state_type;
};

class ios_base {
public:
    virtual ~ios_base();
};

template <class C, class T>
class basic_ios : public ios_base {
protected:
    __declspec(dllimport) basic_ios();

public:
    __declspec(dllimport) void setstate(int state, bool reraise);
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();
};

template <class C, class T>
class basic_streambuf {
public:
    virtual ~basic_streambuf();

protected:
    __declspec(dllimport) basic_streambuf();
    __declspec(dllimport) void _Init();

private:
    char _padding[0x60];
};

template <class C, class T>
class basic_filebuf : public basic_streambuf<C, T> {
public:
    basic_filebuf();
    virtual ~basic_filebuf();

    basic_filebuf *open(const char *filename, int mode, int prot);

private:
    char _putback_begin[8];
    char _putback_end[8];
    const void *_codecvt;
    C _putback_char;
    bool _wrote_some;
    char _align_state[2];
    int _state;
    bool _close_file;
    char _align_file[7];
    void *_file;
};

template <class C, class T>
class basic_ostream : virtual public basic_ios<C, T> {
public:
    __declspec(dllimport) basic_ostream(basic_streambuf<C, T> *buffer, bool noskipws);
};

template <class C, class T>
class basic_ofstream : public basic_ostream<C, T> {
public:
    basic_ofstream(const char *filename, int mode, int prot);
    virtual ~basic_ofstream();
    virtual void _Add_vtordisp1();
    virtual void _Add_vtordisp2();

private:
    basic_filebuf<C, T> _filebuffer;
};

template <class C, class T>
basic_filebuf<C, T>::basic_filebuf() : basic_streambuf<C, T>()
{
    this->_close_file = false;
    this->_wrote_some = false;
    this->_Init();
    this->_file = 0;
    this->_state = std_basic_filebuf_char_std_char_traits_char_Init_Stinit;
    this->_codecvt = 0;
}

// src: PC_PDB_2019 0x140260a70
template <class C, class T>
basic_ofstream<C, T>::basic_ofstream(const char *filename, int mode, int prot)
    : basic_ostream<C, T>(&this->_filebuffer, false)
{
    if (this->_filebuffer.open(filename, mode | 2, prot) == 0)
        this->setstate(2, false);
}

}  // namespace std

template std::basic_ofstream<char, std::char_traits<char> >::basic_ofstream(
    const char *, int, int);
