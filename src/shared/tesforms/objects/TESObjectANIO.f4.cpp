// Functions of shared/tesforms/objects/TESObjectANIO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "TESForm.h"
#include "types/BGSModelMaterialSwap.h"

// @f4 0x14032d5d0  shared/tesforms/objects/TESObjectANIO.cpp:53
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    void __fastcall TESForm_LoadForm(void* form, void* file);
    int32_t __fastcall TESFile_GetTESChunk(void* file);
    void __fastcall TESModel_LoadModelChunk(void* modl, void* file);
    void __fastcall TESForm_LoadVMData(void* form, void* file);
    void __fastcall TESFile_GetChunkData_uint(void* file, void* dst, uint32_t sz);
    void* __fastcall MemoryManager_AutoScrapBuffer_ctor_uint64(void* outBuf, uint32_t sz, uint32_t align);
    void __fastcall MemoryManager_AutoScrapBuffer_dtor(void* buf);
    void __fastcall TESForm_LoadSoundTagComponent(void* form, void* file);
    void __fastcall BGSMod_Template_Items_Load(void* obj, void* file);
    bool __fastcall TESFile_NextChunk(void* file);
    char __fastcall TESFile_GetTESForm(void* file);
    void* __fastcall BSFixedString_ctor_char(void* s, const char* txt);
    void __fastcall BSFixedString_operator_assign_2(void* dst, void* s);
    void __fastcall BSFixedString_dtor(void* s);
}

struct Model {
    uint8_t pad00[0x30];
    uint64_t f30;
    float f38;
    uint32_t pad3C;
};

struct File {
    uint8_t pad00[0x2b8];
    uint32_t chunkSize;
};

struct TlsGuard {
    uint32_t saved;
    TlsGuard(uint32_t v) { saved = etMemContextS; etMemContextS = v; }
    ~TlsGuard() { etMemContextS = saved; }
};

struct Buf {
    void* p;
    Buf(uint32_t sz) { MemoryManager_AutoScrapBuffer_ctor_uint64(this, sz, 8); }
    ~Buf() { MemoryManager_AutoScrapBuffer_dtor(this); }
};
struct BSFS {
    void* p;
    ~BSFS() { BSFixedString_dtor(this); }
};

struct Form {
    virtual void v00() {}
    virtual void v08() {}
    virtual void v10() {}
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual void v30() {}
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void __fastcall Call158(void* f) {}
    virtual void v160() {}
    virtual void __fastcall Call168(void* f) {}
    virtual void v170() {}
    virtual void v178() {}
    virtual void v180() {}
    virtual void v188() {}
    virtual void v190() {}
    virtual void v198() {}
    virtual void v1a0() {}
    virtual void v1a8() {}
    virtual void v1b0() {}
    virtual void v1b8() {}
    virtual void v1c0() {}
    virtual void v1c8() {}
    virtual void v1d0() {}
    virtual void __fastcall Call1D8(void* edid) {}
    virtual void v1e0() {}
    virtual void v1e8() {}
    virtual void v1f0() {}
    virtual void v1f8() {}
    virtual void v200() {}
    virtual void v208() {}
    virtual void v210() {}
    virtual void v218() {}
    virtual void* __fastcall Call220() { return 0; }
    uint8_t pad08[24];
    Model modl;
    uint8_t f60[0x10];

    // src: reasoned name
    bool __fastcall Load(File* file);
};

bool __fastcall Form::Load(File* file) {
    if (TESFile_GetTESForm(file) != 'V') return false;
    TESForm_LoadForm(this, file);
    for (int32_t tag = TESFile_GetTESChunk(file); tag != 0; tag = TESFile_NextChunk(file) ? TESFile_GetTESChunk(file) : 0) {
        switch (tag) {
        case 0x44444f4d:
        case 0x44534f4d:
        case 0x4c444f4d:
        case 0x54444f4d:
            TESModel_LoadModelChunk(this ? &modl : 0, file);
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x43444f4d: {
            float v = 0.0f;
            TESFile_GetChunkData_uint(file, &v, 4);
            Model* m = this ? &modl : 0;
            m->f38 = v;
            break;
        }
        case 0x44494445: {
            TlsGuard guard(0x62);
            Buf buf(file->chunkSize);
            void* p = buf.p;
            TESFile_GetChunkData_uint(file, p, file->chunkSize);
            Call1D8(p);
            break;
        }
        case 0x444e424f:
            Call158(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f: {
            void* o = Call220();
            if (o) BGSMod_Template_Items_Load(o, file);
            break;
        }
        case 0x4e525450:
            Call168(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 0x53444f4d: {
            uint32_t v = 0;
            TESFile_GetChunkData_uint(file, &v, 4);
            Model* m = this ? &modl : 0;
            m->f30 = v;
            break;
        }
        case 0x4d414e42: {
            char buf[0x104];
            buf[0] = 0;
            TESFile_GetChunkData_uint(file, buf, 0x104);
            if (buf[0]) {
                BSFS s;
                BSFixedString_operator_assign_2(f60 + 8, BSFixedString_ctor_char(&s, buf));
            }
            break;
        }
        }
    }
    return true;
}

// @f4 0x14032d920  shared/tesforms/objects/TESObjectANIO.cpp:99
namespace ns_TESObjectANIO_SetFormEditorID {
class BSFixedString
{
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(unsigned __int64 size, unsigned __int64 alignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };
};



class TESObjectANIO : public TESForm, public BGSModelMaterialSwap
{
public:
    virtual bool SetFormEditorID(const char* apEditorID);

    BSFixedString cFormEditorID;    // +0x60
    BSFixedString UnloadEventName;  // +0x68
};

// src: PC_PDB_2019 0x14032d920
bool TESObjectANIO::SetFormEditorID(const char* apEditorID)
{
    size_t size = strlen(apEditorID) + 1;
    MemoryManager::AutoScrapBuffer buffer(size, 8);
    char* pbuffer = static_cast<char*>(buffer.GetPtr());
    strcpy_s(pbuffer, size, apEditorID);
    bool changed;
    if (cFormEditorID == BSFixedString(pbuffer))
    {
        changed = false;
    }
    else
    {
        cFormEditorID = pbuffer;
        changed = true;
    }
    return changed;
}
}   // namespace ns_TESObjectANIO_SetFormEditorID

// @f4 0x14032d9f0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 86 (0x56); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectANIO;  // src: RTTI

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

template ConcreteObjectFormFactory<TESObjectANIO, 86, 28, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_ctor

// @f4 0x14032da60
namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_dtor {
// The destructor of ConcreteFormFactory<TESObjectANIO, 86>: clears the factory slot of form type 86 (0x56), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectANIO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectANIO_86_28_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectANIO_86_28_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectANIO, 86>::ConcreteObjectFormFactory_TESObjectANIO_86_28_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectANIO_86_28_4_dtor

// @f4 0x142b64900
namespace ns_atexit_sAnimObjectFactory {
// Destroys the global ConcreteFormFactory<TESObjectANIO, 86>: clears the factory slot of form type 86 (0x56), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESObjectANIO;  // src: RTTI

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

// The global factory for TESObjectANIO (form type 86).
extern ConcreteFormFactory<TESObjectANIO, 86> sAnimObjectFactory;

// Destroys the global factory at shutdown.
void atexit_sAnimObjectFactory()
{
    sAnimObjectFactory.ConcreteFormFactory<TESObjectANIO, 86>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAnimObjectFactory
