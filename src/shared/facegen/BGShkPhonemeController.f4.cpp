// Functions of shared/facegen/BGShkPhonemeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include "shared/BShkNonTransformController.h"

// @f4 0x142a519b0  shared/facegen/BGShkPhonemeController.cpp:78
// A pooled, case-insensitive string handle.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

class BGShkPhonemeController;

// Creates objects of one interface.  src: RTTI
template <class Interface>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

// Creates a Derived as its Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
};

// The registry of creators by name.  src: RTTI
template <class Key, class Interface, int32_t Size>
class BSTCreateFactoryManager;

// The name map inside the creator registry.
struct CreatorMap;

struct CreatorRegistry {
    void* vtable;
    CreatorMap* map;
};

CreatorRegistry* BSTSingletonImplicit_QInstance_BShkNonTransformController();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(void* map, const BSFixedString& name, void* const& creator);

// A creator that registers itself under its name when constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(const BSFixedString& name) {
        void* creator = this;
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGShkPhonemeController_2(reinterpret_cast<char*>(BSTSingletonImplicit_QInstance_BShkNonTransformController()) + 8, name, creator);
    }
};

// The registered creator of one class.  src: RTTI
template <class Object, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager> {
public:
    AutoRegisterCreator(const BSFixedString& name)
        : AutoRegisterFactory<BSTDerivedCreator<Object, BShkNonTransformController>, Manager>(name) {}
};

typedef AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32> >
    PhonemeControllerCreator;

extern char registerPhonemeController[8];

// Constructs the creator in its static storage.
inline void ConstructCreator(void* storage, const BSFixedString& name) {
    new (storage) PhonemeControllerCreator(name);
}

void atexit_registerPhonemeController();
void atexit_atonexit(void (*function)());

// Registers the "hkPhoneme" controller creator at start-up and its destructor for exit.
void init_registerPhonemeController() {
    ConstructCreator(registerPhonemeController, BSFixedString("hkPhoneme"));
    atexit_atonexit(atexit_registerPhonemeController);
}
