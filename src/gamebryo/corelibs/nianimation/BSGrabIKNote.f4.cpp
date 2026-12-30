// Functions of gamebryo/corelibs/nianimation/BSGrabIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "types/NiTextKey.h"
#include "types/BSAnimNote.h"
#include "types/BSGrabIKNote.h"

// @f4 0x141c485a0  gamebryo/corelibs/nianimation/BSGrabIKNote.cpp:51
namespace ns_BSGrabIKNote_CreateObject {
extern unsigned int MemoryManager_Instance_uiinitFence, BSFixedString_QEmptyString_local_static_guard;
extern char MemoryManager_Instance_cbuffer[];
extern BSFixedString BSFurnitureMarkerNode_TagS, BSFixedString_QEmptyString_empty;
class MemoryManager {
public:
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(uint64_t, unsigned int, bool);
};
class NiObject { protected: NiObject(); public: virtual ~NiObject(); uint64_t refCount; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
extern __declspec(thread) unsigned int etMemContextS;
struct AllocationCategory {
    unsigned int previous;
    AllocationCategory(unsigned int category) : previous(etMemContextS) { etMemContextS = category; }
    ~AllocationCategory() { etMemContextS = previous; }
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
}   // namespace ns_BSGrabIKNote_CreateObject

// @f4 0x141c48850  gamebryo/corelibs/nianimation/BSGrabIKNote.cpp:196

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
