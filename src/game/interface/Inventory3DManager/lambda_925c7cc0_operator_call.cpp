#include "f4_common.h"
#include "BaseFormComponent.h"
#include <string>
#include "types/TESFullName.h"

// src: PC_PDB_2019 0x14128ef00
// Inventory3DManager lambda (Game/Interface/Inventory3DManager.cpp): folds the name of each attached mod into a
// running hash, using the standard library's string hash.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its init state

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The game routes the global heap operators to its own heap.  src: PC_PDB_2019
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}



// src: modding community (BGSMod::Attachment::Mod: TESForm, then TESFullName at +0x20)
class BGSModAttachmentMod
{
public:
    char formData[0x20];         // 00 (TESForm)
    TESFullName fullName;        // 20
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Reasoned: the lambda's captures (the running hash, by reference).
struct ModNameHashCaptures
{
    unsigned __int64& uiHash;
};

// src: PC_PDB_2019 0x14128ef00 (<lambda>::operator())
BSContainer::ForEachResult Inventory3DManager_lambda_925c7cc0_operator_call(const ModNameHashCaptures* apCaptures, const BGSModAttachmentMod* arMod)
{
    std::string name(arMod->fullName.GetFullName());
    apCaptures->uiHash += std::hash<std::string>()(name);
    return BSContainer::kContinue;
}
