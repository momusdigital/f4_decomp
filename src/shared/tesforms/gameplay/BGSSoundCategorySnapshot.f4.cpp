// Functions of shared/tesforms/gameplay/BGSSoundCategorySnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1402da1e0
namespace ns_ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_dtor {
// The destructor of ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSSoundCategorySnapshot;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSSoundCategorySnapshot_152_121_8_dtor

// @f4 0x142b62630
namespace ns_atexit_sSoundCategorySnapshotFactory {
// Destroys the global ConcreteFormFactory<BGSSoundCategorySnapshot, 152>: clears the factory slot of form type 152 (0x98), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSSoundCategorySnapshot;  // src: RTTI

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

// The global factory for BGSSoundCategorySnapshot (form type 152).
extern ConcreteFormFactory<BGSSoundCategorySnapshot, 152> sSoundCategorySnapshotFactory;

// Destroys the global factory at shutdown.
void atexit_sSoundCategorySnapshotFactory()
{
    sSoundCategorySnapshotFactory.ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSoundCategorySnapshotFactory
