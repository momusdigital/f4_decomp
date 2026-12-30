// Functions of shared/radiant story/BGSStoryManagerBranchNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x142bc2050
// Destroys the global ConcreteFormFactory<BGSStoryManagerBranchNode, 116>: clears the factory slot of form type 116 (0x74), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStoryManagerBranchNode;  // src: RTTI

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

// The global factory for BGSStoryManagerBranchNode (form type 116).
extern ConcreteFormFactory<BGSStoryManagerBranchNode, 116> sBranchNodeFactory;

// Destroys the global factory at shutdown.
void atexit_sBranchNodeFactory()
{
    sBranchNodeFactory.ConcreteFormFactory<BGSStoryManagerBranchNode, 116>::~ConcreteFormFactory();
}
