#include "BSTArray.h"
#include <new>
#include <string>
#include "MemoryManager.h"

extern void std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(std::string *self, std::string &&right);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(std::string *, size_t, size_t);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

inline void operator delete(void *block) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

namespace std {
template <> inline void string::_Copy(size_t capacity, size_t oldLength) {
  std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, capacity, oldLength);
}
}


class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char *);
    ~BSFixedString();
    BSFixedString &operator=(const BSFixedString &);
    BSFixedString &operator=(BSFixedString &&);
    const char *data;
};
struct KeyFunctor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
};
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned Add(const T &);
};
enum INPUT_DEVICE { kKeyboard };
namespace UserEvents { enum INPUT_CONTEXT_ID { kGameplay }; }

class ControlMap {
public:
    struct LinkedMapping {
        BSFixedString linkedMappingName;
        UserEvents::INPUT_CONTEXT_ID linkedMappingContext;
        INPUT_DEVICE device;
        UserEvents::INPUT_CONTEXT_ID linkFromContext;
        BSFixedString linkFromName;
    };
    char singleton;
    void *pControlMapA[33];
    BSTArray<LinkedMapping> LinkedMappingsA;
protected:
    void AddToLinkedMappings(BSTArray<int> &, const BSFixedString &, UserEvents::INPUT_CONTEXT_ID, INPUT_DEVICE, const char *);
};

// src: PC_PDB_2019 0x141b29370
void ControlMap::AddToLinkedMappings(BSTArray<int> &arInputKeyArray, const BSFixedString &arLinkedMappingName,
                                     UserEvents::INPUT_CONTEXT_ID aeLinkedMappingContext, INPUT_DEVICE aeDevice,
                                     const char *astrLinkFrom) {
    std::string parseString(astrLinkFrom);
    while (!parseString.empty()) {
        std::string contextEntry;
        std::string linkFromName;
        size_t pos = parseString.find(',');
        LinkedMapping newLink;
        contextEntry = parseString.substr(1);
        if (pos != std::string::npos) {
            linkFromName = parseString.substr(1, pos - 1);
            parseString = parseString.substr(pos + 1);
        } else {
            {
                std::string name = parseString.substr(1);
                linkFromName._Tidy(true);
                std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(&linkFromName, std::move(name));
            }
            parseString.clear();
        }
        newLink.linkedMappingName = arLinkedMappingName;
        newLink.linkedMappingContext = aeLinkedMappingContext;
        newLink.device = aeDevice;
        newLink.linkFromContext = UserEvents::kGameplay;
        newLink.linkFromName = BSFixedString(linkFromName.c_str());
        LinkedMappingsA.Add(newLink);
        KeyFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &arInputKeyArray};
        unsigned index = arInputKeyArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
                                                          arInputKeyArray.capacity, sizeof(int));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<int *>(arInputKeyArray.data) + index) int(0x7fffffff);
    }
}
