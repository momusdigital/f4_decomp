// Functions of shared/magic/ScrollItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x142b54200
// Destroys the global ConcreteFormFactory<ScrollItem, 26>: clears the factory slot of form type 26 (0x1a), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class ScrollItem;  // src: RTTI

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

// The global factory for ScrollItem (form type 26).
extern ConcreteFormFactory<ScrollItem, 26> sScrollItemFactory;

// Destroys the global factory at shutdown.
void atexit_sScrollItemFactory()
{
    sScrollItemFactory.ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
}
