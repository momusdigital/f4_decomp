// Functions of shared/tesforms/objects/BGSHazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/SaveSource.h"

// @f4 0x1402ef3a0  shared/fileio/TESFile.h:638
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
void BGSHazardData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSHazardData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSHazardData_LoadFrom(a_target, &buffer);
    }
    return result;
}

// @f4 0x1402ef450  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 52 (0x34); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSHazard;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSHazard, 52, 92, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_ctor

// @f4 0x1402ef4f0
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_dtor {
// The destructor of ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSHazard;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSHazard_52_92_6_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSHazard_52_92_6_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSHazard, 52>::ConcreteObjectFormFactory_BGSHazard_52_92_6_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_dtor

// @f4 0x1429c1710  shared/tesforms/objects/BGSHazard.cpp:66
namespace ns_init_fHazardMinimumSpawnInterval {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace ns_init_fHazardMinimumSpawnInterval

// @f4 0x142b62c60
// src: PC_PDB_2019 0x1429c16a0: fHazardDefaultTargetInterval. One definition, two functions: its dynamic initializer 0x1429c16a0 and its atexit
// destructor 0x142b62c60.
SettingT<GameSettingCollection> fHazardDefaultTargetInterval("fHazardDefaultTargetInterval", 0.25f);

// @f4 0x142b62ca0
namespace ns_atexit_fHazardMinimumSpawnInterval {
// src: PC_PDB_2019 0x1429c1710: fHazardMinimumSpawnInterval. One definition, two functions: its dynamic initializer 0x1429c1710 and its atexit
// destructor 0x142b62ca0.
SettingT<GameSettingCollection> fHazardMinimumSpawnInterval("fHazardMinimumSpawnInterval", 0.1f);
}   // namespace ns_atexit_fHazardMinimumSpawnInterval

// @f4 0x142b62ce0
namespace ns_atexit_sHazardFactory {
// Destroys the global ConcreteFormFactory<BGSHazard, 52>: clears the factory slot of form type 52 (0x34), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSHazard;  // src: RTTI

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

// The global factory for BGSHazard (form type 52).
extern ConcreteFormFactory<BGSHazard, 52> sHazardFactory;

// Destroys the global factory at shutdown.
void atexit_sHazardFactory()
{
    sHazardFactory.ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sHazardFactory
