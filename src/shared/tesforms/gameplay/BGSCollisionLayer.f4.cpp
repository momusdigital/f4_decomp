// Functions of shared/tesforms/gameplay/BGSCollisionLayer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/ScrapHeap.h"
#include "types/TESDescription.h"

// @f4 0x1404a70c0  shared/tesforms/gameplay/BGSCollisionLayer.cpp:117
namespace ns_BGSCollisionLayer_InitItemImpl {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESFile;
class BGSCollisionLayer;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray of collision layers on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BGSCollisionLayer* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSCollisionLayer*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BGSCollisionLayer** slot = static_cast<BGSCollisionLayer**>(data) + index;
        if (slot) {
            *slot = item;
        }
    }

    void Free()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class Unknown_ScrapArray;

// BSTArray<BGSCollisionLayer*, BSScrapArrayAllocator>::BSTArray(const BSTArray<BGSCollisionLayer*, BSTArrayHeapAllocator>&)
// src: PC_PDB_2019 0x1404a73b0
void BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(Unknown_ScrapArray* array, const Unknown_Array* aCopy);

// A BSTArray of collision layers on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_ScrapArray(const Unknown_Array& aCopy) { BSTArray_BGSCollisionLayer_BSScrapArrayAllocator_ctor(this, &aCopy); }
    ~Unknown_ScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSCollisionLayer*& operator[](uint32_t index) { return static_cast<BGSCollisionLayer**>(pBuffer)[index]; }
};

// A form.  src: PC_PDB_2019 TESForm
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool IsInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sFormEditorIDFlags;
    uint8_t cFormType;
};

// TESForm::SetInitialized  src: PC_PDB_2019 0x140153d70
void TESForm_SetInitialized(TESForm* form, bool abInit);

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}



struct Unknown_Entry;
class Unknown_Map;

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> and BSTScatterTableBase<...>::Rehash.
// src: PC_PDB_2019 0x1404a7600, 0x1404a83a0
bool BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(Unknown_Map* map, Unknown_Entry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
                   BGSCollisionLayer* const& aValue, NoOpPreviousValueFunctor& arPreviousValueHandler);
void BSTScatterTableBase_Rehash_BGSCollisionLayer(Unknown_Map* map);

// A BSTHashMap<unsigned int, BGSCollisionLayer*>.  src: PC_PDB_2019 (BSTScatterTable layout)
class Unknown_Map {
public:
    void Insert(unsigned int aKey, BGSCollisionLayer* aValue)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey, 0);
        unsigned int hash = crc;
        NoOpPreviousValueFunctor handler;
        while (!BSTScatterTableKernel_SetAt_BGSCollisionLayer_NoOpPreviousValueFunctor(this, pTable, hash, aKey, aValue, handler)) {
            BSTScatterTableBase_Rehash_BGSCollisionLayer(this);
        }
    }

    uint64_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t unk14;
    uint64_t unk18;
    Unknown_Entry* pTable;
};

extern Unknown_Map CollisionLayerMap_at_8;

static const uint8_t kFormTypeCollisionLayer = 0x88;

// A collision layer.  src: PC_PDB_2019 BGSCollisionLayer
class BGSCollisionLayer : public TESForm, public TESDescription {
public:
    virtual void InitItemImpl();

    uint32_t uiCollisionIdx;
    uint32_t uiDebugColor;
    uint32_t uiFlags;
    const char* Name;
    Unknown_Array CollidesWithA;
};

// Turns the form IDs read for the layers this one collides with into layers and registers the layer by its index.
// src: PC_PDB_2019 0x1404a70c0
void BGSCollisionLayer::InitItemImpl()
{
    if (!IsInitialized()) {
        Unknown_ScrapArray tempA(CollidesWithA);
        CollidesWithA.Free();
        for (uint32_t i = 0; i < tempA.size; ++i) {
            unsigned int uicompileIdx = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(tempA[i]));
            AddCompileIndex(uicompileIdx, GetFile(-1));
            TESForm* form = GetFormByNumericID(uicompileIdx);
            if (form && form->cFormType == kFormTypeCollisionLayer) {
                CollidesWithA.Add(static_cast<BGSCollisionLayer*>(form));
            }
        }
        CollisionLayerMap_at_8.Insert(uiCollisionIdx, this);
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace ns_BGSCollisionLayer_InitItemImpl

// @f4 0x1404a7970  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 136 (0x88); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSCollisionLayer;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSCollisionLayer, 136, 99, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_ctor

// @f4 0x1404a7bc0
namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_dtor {
// The destructor of ConcreteFormFactory<BGSCollisionLayer, 136>: clears the factory slot of form type 136 (0x88), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSCollisionLayer;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSCollisionLayer, 136>::ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSCollisionLayer_136_99_4_dtor

// @f4 0x142b6b840
namespace ns_atexit_sCollisionLayerFactory {
// Destroys the global ConcreteFormFactory<BGSCollisionLayer, 136>: clears the factory slot of form type 136 (0x88), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSCollisionLayer;  // src: RTTI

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

// The global factory for BGSCollisionLayer (form type 136).
extern ConcreteFormFactory<BGSCollisionLayer, 136> sCollisionLayerFactory;

// Destroys the global factory at shutdown.
void atexit_sCollisionLayerFactory()
{
    sCollisionLayerFactory.ConcreteFormFactory<BGSCollisionLayer, 136>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sCollisionLayerFactory
