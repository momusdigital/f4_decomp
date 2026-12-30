// Functions of shared/tesforms/objects/BGSDebris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "TESForm.h"
#include "shared/BGSPreloadable.h"

// @f4 0x1402eb140  shared/tesforms/objects/BGSDebris.cpp:312
namespace ns_BGSDebris_TestHavokLayer {
// src: PC_PDB_2019 0x1402eb140

// One record in the debris form's data list.
struct BGSDebrisData
{
    uint64_t TextureIDA_pBuffer;        // 0x00
    uint64_t unk08;        // 0x08
    uint64_t unk10;        // 0x10
    uint64_t MaterialIDA_pBuffer;        // 0x18
    uint64_t unk20;        // 0x20
    uint64_t unk28;        // 0x28
    uint64_t AddOnsA_pBuffer;        // 0x30
    uint64_t unk38;        // 0x38
    uint64_t unk40;        // 0x40
    const char* pszModelPath; // 0x48
};



class BGSDebris : public TESForm, public BGSPreloadable
{
public:
    void TestHavokLayer();

    BSSimpleList<BGSDebrisData*> DataList; // 0x28
};

// Reference-counted scene object.
class NiRefObject
{
public:
    virtual void Unused0();
    void DeleteThis();
    virtual void Delete();

    long refCount; // 0x08
};

class NiNode : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    T* m_pObject; // 0x00
};

template <class T>
NiPointer<T>::~NiPointer()
{
    if (m_pObject)
        m_pObject->DeleteThis();
}

void NiRefObject::DeleteThis()
{
    if (_InterlockedDecrement(&refCount) == 0)
        Delete();
}

namespace BSResource
{
enum ErrorCode
{
    kErrorCode_None
};
}

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    uint64_t TextureIDA_pBuffer;      // 0x00
    uint8_t unk08_0 : 1; // 0x08
    uint8_t unk08_1 : 1;
    uint8_t unk08_2 : 1;
    uint8_t unk08_3 : 1;
    uint8_t unk08_4 : 1;
    uint8_t unk08_5 : 1;
    uint8_t unk08_6 : 2;
};
}

BSResource::ErrorCode Demand(const char* pszPath, NiPointer<NiNode>& spModel, const DBTraits::ArgsType& kArgs);
}

// Visitor handed to the scene-graph walk; the walk calls it for each object.
struct HavokLayerVisitor
{
    bool* pbFound; // 0x00
};

extern void BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(NiNode* pRoot, HavokLayerVisitor& rVisitor);

void BGSDebris::TestHavokLayer()
{
    for (BSSimpleList<BGSDebrisData*>* pNode = &DataList; pNode; pNode = pNode->m_pkNext)
    {
        BGSDebrisData* pData = pNode->m_item;
        if (!pData)
            continue;

        const char* pszModelPath = pData->pszModelPath;
        if (!pszModelPath)
            continue;
        if (strlen(pszModelPath) == 0)
            continue;

        NiPointer<NiNode> spModel;
        BSModelDB::DBTraits::ArgsType kArgs;
        kArgs.TextureIDA_pBuffer = 0;
        kArgs.unk08_0 = 1;
        kArgs.unk08_1 = 0;
        kArgs.unk08_2 = 1;
        kArgs.unk08_3 = 1;
        kArgs.unk08_4 = 0;
        kArgs.unk08_5 = 1;
        BSModelDB::Demand(pszModelPath, spModel, kArgs);

        bool bHasHavokLayer = false;
        if (spModel.m_pObject)
        {
            HavokLayerVisitor kVisitor;
            kVisitor.pbFound = &bHasHavokLayer;
            BSVisit_TraverseScenegraphNPCollision_lambda_1ce18dab(spModel.m_pObject, kVisitor);
        }
    }
}
}   // namespace ns_BGSDebris_TestHavokLayer

// @f4 0x1402ebe60  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_ctor {
// The constructor of ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 91 (0x5b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSDebris;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSDebris, 91, 36, 6>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_ctor

// @f4 0x1402ec020
namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_dtor {
// The destructor of ConcreteFormFactory<BGSDebris, 91>: clears the factory slot of form type 91 (0x5b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDebris;  // src: RTTI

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

template ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
}   // namespace ns_ConcreteObjectFormFactory_BGSDebris_91_36_6_dtor

// @f4 0x1402ec470  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSDebris_91_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class TESForm;
void TESForm_ctor(TESForm* form);

class __declspec(novtable) TESForm {
public:
    __forceinline TESForm() {
        TESForm_ctor(this);
    }
    virtual ~TESForm();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint8_t SourceFiles_pArray[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
};


class BGSDebris : public TESForm, public BGSPreloadable {
public:
    __forceinline BGSDebris() {
        formType = 0x5b;
    }
    virtual ~BGSDebris();

    struct Data {
        __forceinline Data() : data(0), SourceFiles_pArray(0) {}

        void* data;
        uint64_t SourceFiles_pArray;
    } debris;
};

// Allocates a new debris form.
BGSDebris* ConcreteFormFactory_BGSDebris_91_Create() {
    return new BGSDebris();
}
}   // namespace ns_ConcreteFormFactory_BGSDebris_91_Create

// @f4 0x142b62ba0
namespace ns_atexit_sDebrisFactory {
// Destroys the global ConcreteFormFactory<BGSDebris, 91>: clears the factory slot of form type 91 (0x5b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSDebris;  // src: RTTI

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

// The global factory for BGSDebris (form type 91).
extern ConcreteFormFactory<BGSDebris, 91> sDebrisFactory;

// Destroys the global factory at shutdown.
void atexit_sDebrisFactory()
{
    sDebrisFactory.ConcreteFormFactory<BGSDebris, 91>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sDebrisFactory
