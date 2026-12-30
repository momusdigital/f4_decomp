// Functions of shared/tesforms/objects/TESAmmo in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"

// @f4 0x14030c6b0  shared/tesforms/objects/TESAmmo.cpp:67
namespace ns_TESAmmo_ctor {
class BSFixedStringCS {
  const char *data;

public:
  ~BSFixedStringCS();
};
extern void BGSLocalizedString_SetString(BGSLocalizedString *self, const char *apData);
class TESBoundObject {
protected:
  char formData[0x12];
  unsigned char cFormType;
  char boundState[0x4d];

public:
  TESBoundObject();
  virtual ~TESBoundObject();
};
class TESFullName : public BaseFormComponent {
  BGSLocalizedString fullName;
};
class BGSModelMaterialSwap {
  char modelState[0x38];

public:
  BGSModelMaterialSwap();
  virtual ~BGSModelMaterialSwap();
};
class TESTexture {
  BSFixedStringCS textureName;

public:
  virtual ~TESTexture();
};
class TESIcon : public TESTexture { public: TESIcon(); };
class BGSMessageIcon {
  TESIcon icon;

public:
  BGSMessageIcon();
  virtual ~BGSMessageIcon();
};
class TESValueForm {
  unsigned value;

public:
  TESValueForm();
  virtual ~TESValueForm();
};
class DestructibleObjectData;
class BGSDestructibleObjectForm {
  DestructibleObjectData* destructible;

public:
  BGSDestructibleObjectForm();
  virtual ~BGSDestructibleObjectForm();
};
class BGSPickupPutdownSounds {
  void *pickupSound, *putdownSound;
public:
  BGSPickupPutdownSounds();
  virtual ~BGSPickupPutdownSounds();
};
class TESDescription : public BaseFormComponent {
public:
  TESDescription();
  virtual ~TESDescription();
  char descriptionState[0x10];
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
  void *keywords;
  unsigned numKeywords;

public:
  BGSKeywordForm();
  virtual ~BGSKeywordForm();
};
class TESWeightForm {
  float weight;

public:
  TESWeightForm();
  virtual ~TESWeightForm();
};
class TESModel {
  char modelState[40];

public:
  TESModel();
  virtual ~TESModel();
  virtual void InitializeData();
  virtual void ClearData();
};
class TESAmmo : public TESBoundObject,
                public TESFullName,
                public BGSModelMaterialSwap,
                public TESIcon,
                public BGSMessageIcon,
                public TESValueForm,
                public BGSDestructibleObjectForm,
                public BGSPickupPutdownSounds,
                public TESDescription,
                public BGSKeywordForm,
                public TESWeightForm {
  char data[24];
  BGSLocalizedString ShortDesc;
  TESModel ShellCasing;

public:
  TESAmmo();
  virtual ~TESAmmo();
};

// src: PC_PDB_2019 0x14030c6b0
TESAmmo::TESAmmo() {
  cFormType = 44;
  memset(&data, 0, sizeof(data));
  BGSLocalizedString_SetString(&ShortDesc, 0);
  ShellCasing.ClearData();
}
}   // namespace ns_TESAmmo_ctor

// @f4 0x14030dc10  bshavok/bhkUtilFunctions.h:232
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray() { Clear(); }

    void Clear(bool abFreeMemory = true)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    // Calls the functor on each item until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& aFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
        if (size)
        {
            for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                eResult = aFunctor(*it);
                if (eResult != BSContainer::CONTINUE)
                    break;
            }
        }
        return eResult;
    }

    uint32_t QSize() const { return size; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve = 0) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

class bhkPhysicsSystem;

// src: reasoned layout (a physics system and the indices of its bodies to recalculate, 0x28 bytes)
struct SystemIndex
{
    bhkPhysicsSystem* pSystem;
    BSScrapArray<uint32_t> indexA;
};

// The visitor that collects the physics systems under a node (it captures the collection array).
struct lambda_2f1ad5b44122da25ca388a139a66bf5a
{
    lambda_2f1ad5b44122da25ca388a139a66bf5a(BSScrapArray<SystemIndex>& arArray) : systemindexA(arArray) {}
    BSScrapArray<SystemIndex>& systemindexA;
};

// The per-system step (it captures the objects and the success flag).
struct lambda_ac199c06a82302c7c874d33ff4278b85
{
    lambda_ac199c06a82302c7c874d33ff4278b85(bool& abSuccess, NiAVObject* const (&aObjects)[1]) : bsuccess(abSuccess), arObjects(aObjects) {}
    bool& bsuccess;
    NiAVObject* const (&arObjects)[1];

    BSContainer::ForEachResult TESAmmo_lambda_ac199c06_operator_call(SystemIndex& arEntry) const;   // its operator() (no map name)
    BSContainer::ForEachResult operator()(SystemIndex& arEntry) const { return TESAmmo_lambda_ac199c06_operator_call(arEntry); }
};

namespace BSVisit
{
// BSVisit::TraverseScenegraphNPCollision<lambda_2f1ad5b44122da25ca388a139a66bf5a> (no map name)
BSContainer::ForEachResult TraverseScenegraphNPCollision(NiAVObject* apObject, const lambda_2f1ad5b44122da25ca388a139a66bf5a& arFunctor);
}

namespace bhkUtilFunctions
{
template <class T>
bool RecalcPhysicsSystem(const T& arObjects);
}

// src: PC_PDB_2019 0x14030dc10
// Recalculates the physics systems found under the given objects; true when one of them was recalculated.
template <class T>
bool bhkUtilFunctions::RecalcPhysicsSystem(const T& arObjects)
{
    bool bsuccess = false;
    BSScrapArray<SystemIndex> systemindexA(8);
    for (auto pObject : arObjects)
        BSVisit::TraverseScenegraphNPCollision(pObject, lambda_2f1ad5b44122da25ca388a139a66bf5a(systemindexA));
    // Q14: the size test is written here, before the step functor is built (the game stores its captures after the test)
    if (systemindexA.QSize())
        systemindexA.ForEach(lambda_ac199c06a82302c7c874d33ff4278b85(bsuccess, arObjects));
    return bsuccess;
}


template bool bhkUtilFunctions::RecalcPhysicsSystem<NiAVObject* [1]>(NiAVObject* const (&)[1]);
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14030e040  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 44 (0x2c); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESAmmo;  // src: RTTI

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

template ConcreteObjectFormFactory<TESAmmo, 44, 20, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_ctor

// @f4 0x14030e210
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor {
// The destructor of ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESAmmo;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESAmmo, 44>::ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_dtor

// @f4 0x1429c3270  shared/tesforms/objects/TESAmmo.cpp:46
namespace ns_init_iMaxArrowsInQuiver {
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);
}   // namespace ns_init_iMaxArrowsInQuiver

// @f4 0x142b63ba0
// src: PC_PDB_2019 0x1429c3270: iMaxArrowsInQuiver. One definition, two functions: its dynamic initializer 0x1429c3270 and its atexit
// destructor 0x142b63ba0.
SettingT<GameSettingCollection> iMaxArrowsInQuiver("iMaxArrowsInQuiver", 20);

// @f4 0x142b63be0
namespace ns_atexit_sAmmoFactory {
// Destroys the global ConcreteFormFactory<TESAmmo, 44>: clears the factory slot of form type 44 (0x2c), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class TESAmmo;  // src: RTTI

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

// The global factory for TESAmmo (form type 44).
extern ConcreteFormFactory<TESAmmo, 44> sAmmoFactory;

// Destroys the global factory at shutdown.
void atexit_sAmmoFactory()
{
    sAmmoFactory.ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sAmmoFactory
