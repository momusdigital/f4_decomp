// src/f4staging/f4blk_141c40000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiExtraData.h"

// @f4 0x141c485a0
namespace f4m_141c485a0 {
extern unsigned int DAT_1438cce00, DAT_1458d4178;
extern char DAT_1438cc980[];
extern BSFixedString DAT_146098d88, DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void DAT_142b57d10();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (DAT_1438cce00 != 2) UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiObject { protected: NiObject(); public: virtual ~NiObject(); uint64_t refCount; };
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct AllocationCategory {
    unsigned int previous;
    AllocationCategory(unsigned int category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    ~AllocationCategory() { DAT_146a8c9c0 = previous; }
};
class BSAnimNote : public NiObject {
public:
    unsigned int eType;
    float time;
    BSAnimNote() : eType(1), time(0) {}
};
class BSGrabIKNote : public BSAnimNote {
public:
    unsigned int eArm;
    float fGain;
    unsigned int eState;
    BSGrabIKNote() : eArm(0), fGain(0), eState(0) {}
    virtual ~BSGrabIKNote();
    static NiObject* CreateObject();
};
// src: PC_PDB_2019 0x141c485a0
NiObject* BSGrabIKNote::CreateObject()
{
    AllocationCategory category(0x74);
    void* memory = MemoryManager::GetInstance()->Allocate(sizeof(BSGrabIKNote), 0, false);
    return memory ? new(memory) BSGrabIKNote : 0;
}
}   // namespace f4m_141c485a0

// @f4 0x141c48850
namespace f4m_141c48850 {
// src: PC_PDB_2019 NiTextKey, size 0x10: m_fTime at 0x0, m_kText at 0x8
class NiTextKey
{
public:
	float m_fTime;
	BSFixedString m_kText;
};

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

// src: PC_PDB_2019 BSAnimNote, size 0x18: eType at 0x10, fTime at 0x14
class BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

protected:
	char pad_08[8];
	int eType;
	float fTime;
};

// src: PC_PDB_2019 BSGrabIKNote, size 0x28: eArm (GRABIK_ARM) at 0x18, fGain at 0x1c, eState (GRABIK_STATE) at 0x20
class BSGrabIKNote : public BSAnimNote
{
public:
	virtual bool ParseTextKey(const NiTextKey* apTextKey);

	int eArm;
	float fGain;
	int eState;
};

// src: PC_PDB_2019 0x141c48850
bool BSGrabIKNote::ParseTextKey(const NiTextKey* apTextKey)
{
	bool bret = BSAnimNote::ParseTextKey(apTextKey);
	const char* ptext = apTextKey->m_kText.QString();

	if (strncmp(ptext, "GrabIK", 6) == 0)
	{
		ptext += 6;
		if (*ptext == ' ' && (ptext[1] == 'R' || ptext[1] == 'L'))
		{
			eArm = (ptext[1] == 'R');
			bret = true;
		}
		ptext += 2;

		if (bret && *ptext == ' ')
		{
			++ptext;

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
				++ptext;
				if (strncmp(ptext, "Start", 5) == 0)
					eState = 1;
				if (strncmp(ptext, "Stop", 4) == 0)
					eState = 2;
			}
		}
		else
		{
			bret = false;
		}
	}
	return bret;
}
}   // namespace f4m_141c48850

// @f4 0x141c48d60
namespace f4m_141c48d60 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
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
    void* memory = GetMemoryManager().FUN_141b0efd0(sizeof(BSLookIKNote), 0, false);
    if (memory) {
        return new (memory) BSLookIKNote;
    }
    return 0;
}
}   // namespace f4m_141c48d60
