// Functions of shared/tesforms/gameplay/BGSMusicTrackFormWrapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1404bacb0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 120 (0x78); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicTrackFormWrapper;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSMusicTrackFormWrapper, 120, 77, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_ctor

// @f4 0x1404bad20
namespace ns_ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_dtor {
// The destructor of ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>: clears the factory slot of form type 120 (0x78), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMusicTrackFormWrapper;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>::ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicTrackFormWrapper_120_77_8_dtor

// @f4 0x1404baf30  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESFileArray;
class TESForm
{
public:
    TESForm();
    virtual ~TESForm();
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    TESFileArray* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSIMusicTrack
{
public:
    BSIMusicTrack() : uiUnk08(0) {}
    virtual ~BSIMusicTrack();
    unsigned int uiUnk08;
};

class BGSMusicTrackFormWrapper : public TESForm, public BSIMusicTrack
{
public:
    BGSMusicTrackFormWrapper() : pTrack(0) { cFormType = 0x78; }
    virtual ~BGSMusicTrackFormWrapper();
    BSIMusicTrack* pTrack;
};

class IFormFactory
{
public:
    virtual ~IFormFactory();
    virtual TESForm* Create() = 0;
};

template <class T, int FORM_TYPE>
class ConcreteFormFactory : public IFormFactory
{
public:
    virtual TESForm* Create();
};

template <class T, int FORM_TYPE>
TESForm* ConcreteFormFactory<T, FORM_TYPE>::Create()
{
    return new T();
}

// src: PC_PDB_2019 0x1404baf30
template class ConcreteFormFactory<BGSMusicTrackFormWrapper, 120>;
}   // namespace ns_ConcreteFormFactory_BGSMusicTrackFormWrapper_120_Create
