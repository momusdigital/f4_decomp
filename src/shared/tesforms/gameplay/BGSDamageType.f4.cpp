// Functions of shared/tesforms/gameplay/BGSDamageType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1402d1610  shared/fileio/TESFile.h:638
namespace BSStreamer {
class ScrapAllocator {
public:
    explicit ScrapAllocator(unsigned int length) : size(length) { Allocate(); }
    ~ScrapAllocator() { Free(); }
    unsigned char* GetBuffer() const { return buffer; }
    unsigned int GetSize() const { return size; }

protected:
    void Allocate();
    void Free();

private:
    unsigned char* buffer;
    unsigned int size;
};

template <class Allocator> class BaseT : public Allocator {
public:
    explicit BaseT(unsigned int length) : Allocator(length), cursor(this->GetBuffer()) {}
    void SetVersion(unsigned short streamVersion) { version = streamVersion; }

    const BaseT& operator>>(unsigned int& value) const {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&value);
        bytes[0] = *cursor++;
        bytes[1] = *cursor++;
        bytes[2] = *cursor++;
        bytes[3] = *cursor++;
        return *this;
    }

private:
    mutable unsigned char* cursor;
    unsigned short version;
};
}

struct OLD_Data {
    unsigned int firstValue;
    uint64_t secondValue;
};

class TESFile {
    char fileState[0x2b0];
    unsigned short formVersion;
    char chunkHeader[6];
    unsigned int chunkSize;

public:
    bool GetChunkData(void* data, unsigned int size);
    template <class T> bool GetChunkDataStructStream(T& output);
};

// src: PC_PDB_2019 0x1402d1610
template <> bool TESFile::GetChunkDataStructStream<OLD_Data>(OLD_Data& output) {
    BSStreamer::BaseT<BSStreamer::ScrapAllocator> stream(chunkSize);
    stream.SetVersion(formVersion);
    const bool read = GetChunkData(stream.GetBuffer(), stream.GetSize());
    if (read) {
        unsigned int first = 0;
        unsigned int second = 0;
        stream >> first >> second;
        output.firstValue = first;
        output.secondValue = second;
    }
    return read;
}

// @f4 0x1402d17e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 12 (0xc); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSDamageType;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSDamageType, 12, 118, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_ctor

// @f4 0x1402d1870
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_dtor {
// The destructor of ConcreteFormFactory<BGSDamageType, 12>: clears the factory slot of form type 12 (0xc), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDamageType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSDamageType_12_118_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSDamageType_12_118_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSDamageType, 12>::ConcreteObjectFormFactory_BGSDamageType_12_118_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_dtor

// @f4 0x142b62550
namespace ns_atexit_sDamageTypeFactory {
// Destroys the global ConcreteFormFactory<BGSDamageType, 12>: clears the factory slot of form type 12 (0xc), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDamageType;  // src: RTTI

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

// The global factory for BGSDamageType (form type 12).
extern ConcreteFormFactory<BGSDamageType, 12> sDamageTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sDamageTypeFactory()
{
    sDamageTypeFactory.ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sDamageTypeFactory
