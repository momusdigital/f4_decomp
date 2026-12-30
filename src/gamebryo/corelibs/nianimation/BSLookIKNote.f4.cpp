// Functions of gamebryo/corelibs/nianimation/BSLookIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include "types/NiTextKey.h"
#include "types/BSAnimNote.h"
#include "types/BSLookIKNote.h"

// @f4 0x141c48d60  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:51
namespace ns_BSLookIKNote_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// A timed note in an animation.  src: RTTI
class BSAnimNote : public NiObject {
protected:
    BSAnimNote(uint32_t noteType) : eType(noteType), fTime(0) {}

    uint32_t eType;  // src: reasoned (+0x10, the note's kind)
    float fTime;     // src: reasoned (+0x14)
};

// An animation note that turns the head to look at something.  src: RTTI
class BSLookIKNote : public BSAnimNote {
public:
    // What the look-at is doing.  src: PC_PDB_2019 (type name); value name src: reasoned
    enum LOOKIK_STATE { LOOKIK_STATE_NONE = 0 };

    BSLookIKNote() : BSAnimNote(2), fGain(0), eState(LOOKIK_STATE_NONE) {}
    static NiObject* CreateObject();

    float fGain;         // src: PC_PDB_2019 (+0x18)
    LOOKIK_STATE eState; // src: PC_PDB_2019 (+0x1c)
};

// Makes an empty note for the stream loader.  src: PC_PDB_2019 0x141c48d60
NiObject* BSLookIKNote::CreateObject()
{
    MemoryContextScope context(0x74);
    void* memory = GetMemoryManager().Allocate(sizeof(BSLookIKNote), 0, false);
    if (memory) {
        return new (memory) BSLookIKNote;
    }
    return 0;
}
}   // namespace ns_BSLookIKNote_CreateObject

// @f4 0x141c49010  gamebryo/corelibs/nianimation/BSLookIKNote.cpp:182

// src: PC_PDB_2019 NiString, size 0x8: m_kHandle at 0x0
class NiString
{
public:
	NiString(const char* pcStr);
	~NiString();
	bool ToFloat(float& f);

private:
	char* m_kHandle;
};



// src: PC_PDB_2019 0x141c49010
bool BSLookIKNote::ParseTextKey(const NiTextKey* apTextKey)
{
	bool bret = BSAnimNote::ParseTextKey(apTextKey);
	const char* ptext = apTextKey->m_kText.QString();

	if (strncmp(ptext, "LookIK", 6) == 0)
	{
		ptext += 6;
		if (!bret || *ptext != ' ')
			return false;
		ptext++;

		char gain[5];
		strncpy_s(gain, ptext, 4);
		{
			NiString gainStr(gain);
			if (!gainStr.ToFloat(fGain))
				bret = false;
			ptext += 4;
		}

		if (bret && *ptext == ' ')
		{
			ptext++;
			if (strncmp(ptext, "Start", 5) == 0)
				eState = 1;
			if (strncmp(ptext, "Stop", 4) != 0)
				return bret;
			eState = 2;
			return bret;
		}
	}
	return bret;
}
