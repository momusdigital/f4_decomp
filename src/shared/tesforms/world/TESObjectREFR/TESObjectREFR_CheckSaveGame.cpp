// TESObjectREFR::CheckSaveGame: the part of a reference's save-game check that decides which changes are saved at all.
// The bases are the shared headers; TESObjectREFR itself has no complete layout in include/ yet, so it is declared here
// with the members and virtual slots this function reaches (src: PC_PDB_2019 class layouts; slots from the game's vtable).
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "OBJ_REFR.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiAVObject.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSNumericIDIndex.h"
#include "types/BGSSaveLoadFormInfo.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/LOADED_REF_DATA.h"

class BGSInventoryList;
class ExtraDataList;
class TESObjectCELL;
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }

// The change flags of a saved form's header that this function tests. The enumerator names are the ones the series'
// TESObjectREFR.h gives these three bits; the values are the masks this function applies.
enum CHANGE_TYPE
{
	CHANGE_REFR_LEVELED_ITEM = 0x00000020,        // bit 5
	CHANGE_REFR_INVENTORY = 0x08000000,           // bit 27
	CHANGE_REFR_CREATE_EXTRADATA = 0x10000000,    // bit 28: with it the saved animation (extra data) of the reference
};

// src: PDB 1.10.155 (members; the change flags of a form header, tested, added and removed as a unit)
class BGSChangeFlags
{
public:
	bool CheckFlags(int aiFlags) const { return (iFlags & aiFlags) != 0; }
	void AddFlags(int aiFlags) { iFlags |= aiFlags; }
	void RemoveFlags(int aiFlags) { iFlags &= ~aiFlags; }

	int iFlags;
};



// The header is packed: its change flags start three bytes into it.
#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
	BGSNumericIDIndex FormIDIndex;   // 0x0
	BGSChangeFlags iChangeFlags;     // 0x3
	BGSSaveLoadFormInfo FormInfo;    // 0x7
	unsigned char cVersion;          // 0x8
};
#pragma pack(pop)


// src: PDB 1.10.155 (the header and form members; the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
	BGSSaveLoadFormHeader Header;   // 0x18
	TESForm* pForm;   // 0x28
};

// src: PDB 1.10.155 (GetSavedAnimation)
class ExtraDataList
{
public:
	BGSLoadGameSubBuffer* GetSavedAnimation() const;
};

// The save/load manager: bit 2 of its global flags (0x360) says that a save game is being written.
class BGSSaveLoadGame
{
public:
	bool GetSaveGameInProgress() const { return (iGlobalFlags >> 2) & 1; }

private:
	unsigned char unknown000[0x360];
	unsigned int iGlobalFlags;   // 0x360
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: PC_PDB_2019 0x1403ef360 (bases, members, the virtual slots this function reaches; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
                      public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
	bool IsDeleted() const { return (sInGameFormFlags >> 7) & 1; }

	virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

	// TESForm::CheckSaveGame (0x1401529f0): the base class's part of the check, called directly.
	bool TESForm_CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

	virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
	virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
	virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
	virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
	virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
	virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
	virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
	virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
	virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
	virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
	virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
	virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
	virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
	virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
	virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
	virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
	virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
	virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
	virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
	virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
	virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
	virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
	virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
	virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
	virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
	virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
	virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
	virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
	virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
	virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
	virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
	virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
	virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
	virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
	virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
	virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
	virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
	virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
	virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
	virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
	virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
	virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
	virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
	virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
	virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
	virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
	virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
	virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
	virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
	virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
	virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
	virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
	virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
	virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
	virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
	virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
	virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
	virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
	virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
	virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
	virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
	virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
	virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
	virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
	virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
	virtual void unresolved_vfunc_139();   // slot 139 (+0x458)
	virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 140 (+0x460); the compiler orders the two overloads
	virtual NiAVObject* Get3D() const;   // slot 141 (+0x468)
	virtual void unresolved_vfunc_142();   // slot 142 (+0x470)
	virtual void unresolved_vfunc_143();   // slot 143 (+0x478)
	virtual void unresolved_vfunc_144();   // slot 144 (+0x480)
	virtual void unresolved_vfunc_145();   // slot 145 (+0x488)
	virtual void unresolved_vfunc_146();   // slot 146 (+0x490)
	virtual void unresolved_vfunc_147();   // slot 147 (+0x498)
	virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0)
	virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8)
	virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0)
	virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8)
	virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0)
	virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8)
	virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0)
	virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8)
	virtual bool ShouldSaveAnimationOnUnloading() const;   // slot 156 (+0x4e0)
	virtual bool ShouldSaveAnimationOnSaving() const;   // slot 157 (+0x4e8)

private:
	TESObjectCELL* pParentCell;   // 0xb8
	OBJ_REFR data;   // 0xc0
	LOADED_REF_DATA* pLoadedData;   // 0xf0
	BGSInventoryList* pInventoryList;   // 0xf8
	BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
	unsigned short usRefScale;   // 0x108
	unsigned char eModelState;   // 0x10a
	bool bPredestroyed;   // 0x10b
};

// src: PC_PDB_2019 0x1403ef360
bool TESObjectREFR::CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
	bool bsaving = TESForm_CheckSaveGame(apSaveGameBuffer);
	BGSSaveLoadFormHeader& header = apSaveGameBuffer->Header;
	if (header.iChangeFlags.CheckFlags(CHANGE_REFR_CREATE_EXTRADATA))
	{
		if (!spExtraList.pPtr->GetSavedAnimation())
		{
			if (!Get3D())
				header.iChangeFlags.RemoveFlags(CHANGE_REFR_CREATE_EXTRADATA);
			else
			{
				// Q14: the flag goes into a bool that two separate checks test, one per case; an if/else on it, a
				// ternary or one combined condition gives other bytes (a test instead of the and, another prologue).
				const bool bSavingIn = pSaveLoadGame->GetSaveGameInProgress();
				if (!bSavingIn && !ShouldSaveAnimationOnUnloading())
					header.iChangeFlags.RemoveFlags(CHANGE_REFR_CREATE_EXTRADATA);
				if (bSavingIn && !ShouldSaveAnimationOnSaving())
					header.iChangeFlags.RemoveFlags(CHANGE_REFR_CREATE_EXTRADATA);
			}
		}
	}
	if (header.iChangeFlags.CheckFlags(CHANGE_REFR_INVENTORY | CHANGE_REFR_LEVELED_ITEM) && !pInventoryList)
		header.iChangeFlags.RemoveFlags(CHANGE_REFR_INVENTORY | CHANGE_REFR_LEVELED_ITEM);
	if (IsDeleted())
		bsaving = false;
	return bsaving;
}
