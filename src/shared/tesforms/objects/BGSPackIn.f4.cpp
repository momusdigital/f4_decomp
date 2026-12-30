// Functions of shared/tesforms/objects/BGSPackIn in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1402f8e60  shared/tesforms/objects/BGSPackIn.cpp:39
extern __declspec(thread) uint32_t etMemContextS;

struct TESFile {
    int64_t field_0000;
    int64_t pThreadSafeParent;
    int64_t field_0010;
    int64_t field_0018;
    int64_t field_0020;
    int64_t ThreadSafeFileMap_pTerminator;
    int64_t field_0030;
    int64_t ThreadSafeFileMap_pTable;
    int64_t spPageCache_pPtr;
    int64_t m_pLockedFile;
    int64_t m_pFile;
    int64_t pFormUserDataBitArray;
    int64_t pFormVersionBitArray;
    int64_t pFormIDBitArray;
    int64_t field_0070;
    int64_t field_0078;
    int64_t field_0080;
    int64_t field_0088;
    int64_t field_0090;
    int64_t field_0098;
    int64_t field_00a0;
    int64_t field_00a8;
    int64_t field_00b0;
    int64_t field_00b8;
    int64_t field_00c0;
    int64_t field_00c8;
    int64_t field_00d0;
    int64_t field_00d8;
    int64_t field_00e0;
    int64_t field_00e8;
    int64_t field_00f0;
    int64_t field_00f8;
    int64_t field_0100;
    int64_t field_0108;
    int64_t field_0110;
    int64_t field_0118;
    int64_t field_0120;
    int64_t field_0128;
    int64_t field_0130;
    int64_t field_0138;
    int64_t field_0140;
    int64_t field_0148;
    int64_t field_0150;
    int64_t field_0158;
    int64_t field_0160;
    int64_t field_0168;
    int64_t field_0170;
    int64_t field_0178;
    int64_t field_0180;
    int64_t field_0188;
    int64_t field_0190;
    int64_t field_0198;
    int64_t field_01a0;
    int64_t field_01a8;
    int64_t field_01b0;
    int64_t field_01b8;
    int64_t field_01c0;
    int64_t field_01c8;
    int64_t field_01d0;
    int64_t field_01d8;
    int64_t field_01e0;
    int64_t field_01e8;
    int64_t field_01f0;
    int64_t field_01f8;
    int64_t field_0200;
    int64_t field_0208;
    int64_t field_0210;
    int64_t field_0218;
    int64_t field_0220;
    int64_t field_0228;
    int64_t field_0230;
    int64_t field_0238;
    int64_t field_0240;
    int64_t field_0248;
    int64_t field_0250;
    int64_t field_0258;
    int64_t field_0260;
    int64_t field_0268;
    int64_t field_0270;
    int64_t m_pBuffer;
    int64_t field_0280;
    int64_t field_0288;
    int64_t m_pCurrCell;
    int64_t field_0298;
    int64_t field_02a0;
    int64_t field_02a8;
    int64_t field_02b0;
    uint32_t m_actualChunkSize;
};

struct ScrapBufferHolder {
    void* buffer;
};

struct ScopedTag {
    uint32_t saved;
    ScopedTag() : saved(etMemContextS) { etMemContextS = 0x62; }
    ~ScopedTag() { etMemContextS = saved; }
};

struct ChunkHandler {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43(TESFile* file);
    virtual void Slot44();
    virtual void Slot45(TESFile* file);
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59(void* buffer);
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void* Slot68();
};

void TESForm_LoadForm(ChunkHandler* object, TESFile* file);
void TESForm_SetInitialized(ChunkHandler* object, uint32_t flags);
int32_t TESFile_GetTESChunk(TESFile* file);
bool TESFile_NextChunk(TESFile* file);
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBufferHolder* holder, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(ScrapBufferHolder* holder);
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void TESForm_LoadVMData(ChunkHandler* object, TESFile* file);
void TESForm_LoadSoundTagComponent(ChunkHandler* object, TESFile* file);
void BGSMod_Template_Items_Load(void* result, TESFile* file);

// Walks the chunks of a record and dispatches each one to its handler.
bool BGSPackIn_Load(ChunkHandler* object, TESFile* file)
{
    TESForm_LoadForm(object, file);
    TESForm_SetInitialized(object, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk != 0) {
        switch (chunk) {
        case 0x4c4d424f:
        case 0x544c424f:
        case 0x4554424f: {
            void* result = object->Slot68();
            if (result != 0) {
                BGSMod_Template_Items_Load(result, file);
            }
            break;
        }
        case 0x44414d56:
            TESForm_LoadVMData(object, file);
            break;
        case 0x44494445: {
            ScopedTag tag;
            ScrapBufferHolder holder;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&holder, file->m_actualChunkSize, 8);
            void* buffer = holder.buffer;
            TESFile_GetChunkData_uint(file, buffer, file->m_actualChunkSize);
            object->Slot59(buffer);
            MemoryManager_AutoScrapBuffer_dtor(&holder);
            break;
        }
        case 0x444e424f:
            object->Slot43(file);
            break;
        case 0x4e525450:
            object->Slot45(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(object, file);
            break;
        default:
            break;
        }
        if (!TESFile_NextChunk(file)) {
            break;
        }
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}

// @f4 0x1402f92e0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 139 (0x8b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSPackIn;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSPackIn, 139, 103, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_ctor

// @f4 0x1402f9350
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_dtor {
// The destructor of ConcreteFormFactory<BGSPackIn, 139>: clears the factory slot of form type 139 (0x8b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSPackIn;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSPackIn_139_103_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSPackIn_139_103_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSPackIn, 139>::ConcreteObjectFormFactory_BGSPackIn_139_103_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_dtor

// @f4 0x142b633d0
namespace ns_atexit_sPackInFactory {
// Destroys the global ConcreteFormFactory<BGSPackIn, 139>: clears the factory slot of form type 139 (0x8b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSPackIn;  // src: RTTI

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

// The global factory for BGSPackIn (form type 139).
extern ConcreteFormFactory<BGSPackIn, 139> sPackInFactory;

// Destroys the global factory at shutdown.
void atexit_sPackInFactory()
{
    sPackInFactory.ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sPackInFactory
