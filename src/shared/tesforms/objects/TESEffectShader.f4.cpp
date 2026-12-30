// Functions of shared/tesforms/objects/TESEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"

// @f4 0x140311570  shared/tesforms/objects/TESEffectShader.cpp:428
namespace ns_TESEffectShader_CreateEffectShaderData {
extern __declspec(thread) unsigned etMemContextS;

struct ScopedMemoryContext {
  unsigned previous;
  explicit ScopedMemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~ScopedMemoryContext() { etMemContextS = previous; }
};

class NiAVObject;
class NiTexture;

struct Slot {
  void *p;
  unsigned __int64 n;
  Slot() : p(0), n(3) {}
};

struct Scale3 {
  float x, y, z;
  Scale3() : x(1.0f), y(1.0f), z(1.0f) {}
};

class BSEffectShaderData {
public:
  long uiRefCount;
  void *p08, *p10, *p18;
  Slot slot;
  void *p30, *p38, *p40;
  unsigned u48;
  Scale3 fillScale;
  float f58, f5c;
  Scale3 rimScale;
  float fBoundDiameter;
  unsigned u70, u74, u78, u7c, u80;

  BSEffectShaderData()
      : uiRefCount(0), p08(0), p10(0), p18(0), p30(0), p38(0), p40(0), u48(0),
        f58(0.0f), f5c(0.0f), fBoundDiameter(0.0f), u70(6), u74(7), u78(1), u7c(0), u80(0) {}
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class TESEffectShader {
public:
  BSEffectShaderData *CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
  void ResetEffectShaderData(BSEffectShaderData &arData, NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
};

// src: PC_PDB_2019 0x140311570
BSEffectShaderData *TESEffectShader::CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex) {
  ScopedMemoryContext scope(0x5c);
  BSEffectShaderData *pData = new BSEffectShaderData();
  pData->IncRefCount();
  ResetEffectShaderData(*pData, apObject, apTex, apBlockOutTex, apPaletteTex);
  return pData;
}
}   // namespace ns_TESEffectShader_CreateEffectShaderData

// @f4 0x140312d10  shared/fileio/TESFile.h:638
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void EffectShaderData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_EffectShaderData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        EffectShaderData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x140312dc0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_ctor {
// The constructor of ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 88 (0x58); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESEffectShader;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESEffectShader, 88, 31, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_ctor

// @f4 0x140312e40
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_dtor {
// The destructor of ConcreteFormFactory<TESEffectShader, 88>: clears the factory slot of form type 88 (0x58), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESEffectShader;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESEffectShader_88_31_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESEffectShader_88_31_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESEffectShader, 88>::ConcreteObjectFormFactory_TESEffectShader_88_31_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_dtor

// @f4 0x1429c3390  shared/tesforms/objects/TESEffectShader.cpp:62
namespace ns_init_fEffectShaderFillEdgeMinFadeRate {
// src: PC_PDB_2019 0x1429c3390: fEffectShaderFillEdgeMinFadeRate. One definition, two functions: its dynamic initializer 0x1429c3390 and its atexit
// destructor 0x142b63c80.
SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);
}   // namespace ns_init_fEffectShaderFillEdgeMinFadeRate

// @f4 0x142b63c80
// src: PC_PDB_2019 0x1429c3390: fEffectShaderFillEdgeMinFadeRate. One definition, two functions: its dynamic initializer 0x1429c3390 and its atexit
// destructor 0x142b63c80.
SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate("fEffectShaderFillEdgeMinFadeRate", 0.05f);

// @f4 0x142b63cc0
namespace ns_atexit_sEffectShaderFactory {
// Destroys the global ConcreteFormFactory<TESEffectShader, 88>: clears the factory slot of form type 88 (0x58), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESEffectShader;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESEffectShader (form type 88).
extern ConcreteFormFactory<TESEffectShader, 88> sEffectShaderFactory;

// Destroys the global factory at shutdown.
void atexit_sEffectShaderFactory()
{
    sEffectShaderFactory.ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sEffectShaderFactory
