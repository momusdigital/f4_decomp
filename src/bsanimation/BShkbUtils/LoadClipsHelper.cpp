// LoadClipsHelper: builds the animation name to filename map from the character string data, then walks the
// behaviour graph and loads a binding for every clip generator whose animation is not already indexed.
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include "havok_base.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"

class ScrapHeap
{
public:
	void* Allocate(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
	void Deallocate(void* apMemory);
};

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

const char* BSConvertStringData(const char* apString);
const char* hkString_strRchr(const char* apString, int aiCharacter);   // hkString::strRchr (src: PDB 1.10.155)

extern hkClass hkaAnimationBindingClass;   // hkaAnimationBinding::staticClass

class hkaSkeleton;

class hkaAnimation : public hkReferencedObject
{
public:
	enum AnimationType
	{
		HK_UNKNOWN_ANIMATION = 0,
		HK_INTERLEAVED_ANIMATION = 1,
		HK_MIRRORED_ANIMATION = 2,
		HK_SPLINE_COMPRESSED_ANIMATION = 3,
		HK_QUANTIZED_COMPRESSED_ANIMATION = 4,
		HK_PREDICTIVE_COMPRESSED_ANIMATION = 5,
		HK_REFERENCE_POSE_ANIMATION = 6
	};

	virtual void sampleTracks();
	virtual void samplePartialTracks();
	virtual void sampleIndividualTransformTracks();
	virtual void sampleIndividualFloatTracks();
	virtual void getSizeInBytes();
	virtual void getNumOriginalFrames();
	virtual void getNumDataChunks();
	virtual void getDataChunks();
	virtual void getMaxSizeOfCombinedDataChunks();
	virtual void getMaxDecompressionTempBytes();
	virtual void getExtractedMotionReferenceFrame();
	virtual void getExtractedMotionDeltaReferenceFrame();
	virtual void getNumAnnotations();
	virtual void getAnnotations();
	virtual void requiresSkeleton();
	virtual void getSkeleton();
	virtual void setSkeleton(const hkaSkeleton* apSkeleton);

	AnimationType type;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
	hkStringPtr originalSkeletonName;
	hkaAnimation* animation;
};

class hkbAssetLoader : public hkReferencedObject
{
public:
	virtual void* loadAsset(const char* apPath, const char* apFilename, const hkClass& arClassType);
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
	hkbAnimationBindingWithTriggers();

	hkRefPtr<hkaAnimationBinding> animationBinding;
	float unknown018;
	int unknown01c;
	void* unknown020;
	int unknown028;
	int unknown02c;
};

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbNode
{
public:
	void* unknown000;
	unsigned __int64 unknown008;
	hkbVariableBindingSet* m_variableBindingSet_m_pntr;
	void* m_cachedBindables_m_data;
	void* unknown020;
	void* unknown028;
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	signed char m_cloneState;
	unsigned char m_type;
	hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorSyncInfo;
class hkbClipTriggerArray;
class hkaDefaultAnimationControl;
class hkbClipGenerator : public hkbNode
{
public:
	enum PlaybackMode
	{
		MODE_SINGLE_PLAY = 0,
		MODE_LOOPING = 1,
		MODE_USER_CONTROLLED = 2,
		MODE_PING_PONG = 3,
		MODE_COUNT = 4
	};

	void* unknown050;
	void* unknown058;
	void* unknown060;
	void* unknown068;
	void* unknown070;
	hkbGeneratorSyncInfo* m_syncInfo;
	void* unknown080;
	hkStringPtr animationBundleName;
	hkStringPtr animationName;
	hkbClipTriggerArray* m_triggers_m_pntr;
	void* unknown0a0;
	void* unknown0a8;
	void* unknown0b0;
	int m_userControlledTimeFraction;
	short animationBindingIndex;
	signed char mode;
	signed char m_flags;
	void* m_animDatas_m_data;
	void* unknown0c8;
	hkaDefaultAnimationControl* animationControl;
};

class hkbAssetBundleStringData
{
public:
	hkStringPtr bundleName;
	hkArray<hkStringPtr, hkContainerHeapAllocator> assetNames;
};

class hkbCharacterStringData : public hkReferencedObject
{
public:
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_skinNames;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneAttachmentNames;
	hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleNameData;
	hkArray<hkbAssetBundleStringData, hkContainerHeapAllocator> m_animationBundleFilenameData;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
	hkArray<hkbAnimationBindingWithTriggers*, hkContainerHeapAllocator> m_bindings;
	hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_assetBundles;
};

// Scatter table (src: PDB 1.10.155 class templates): the kernel sizes the table, the scrap hash map allocates and clears it
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int Hash(const TLookup& arKey) const;
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash(const BSFixedString& arKey) const
{
	unsigned int uiCRC;
	BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
	return uiCRC;
}

template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
	TLookupKey Key;
	TMappedValue Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : public TStorage<TLookup, TStored>
{
	BSTScatterTableEntry* pNext;
};

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
	BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}

	TEntry* Allocate(unsigned int auiCount)
	{
		return static_cast<TEntry*>(pThreadScrapHeap->Allocate(auiCount * sizeof(TEntry), 16));
	}

	ScrapHeap* pThreadScrapHeap;
};

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
	typedef TLookup KeyType;
	typedef TStored ValueType;
	typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
	typedef THashPolicy HashPolicyType;
	typedef TAllocator AllocatorType;
};

extern BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage;   // terminator of the string to string tables
extern BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> BSTScatterTableKernel_deadbeef_BSFixedString_short_BSTScatterTableScrapAllocator;   // terminator of the string to index tables

template <class TEntry>
struct TerminatorOf;
template <>
struct TerminatorOf<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage> >
{
	static BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage>* Get() { return &BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSFixedString_BSTScatterTableDefaultKVStorage; }
};
template <>
struct TerminatorOf<BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> >
{
	static BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage>* Get() { return &BSTScatterTableKernel_deadbeef_BSFixedString_short_BSTScatterTableScrapAllocator; }
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
	typedef typename TTraits::KeyType KeyType;
	typedef typename TTraits::ValueType ValueType;
	typedef typename TTraits::EntryType EntryType;

	struct NoOpPreviousValueFunctor
	{
	};

	explicit BSTScatterTableKernel(unsigned int auiSize) : uiSize(auiSize), uiFree(auiSize), uiLastFree(auiSize), pTerminator(TerminatorOf<EntryType>::Get())
	{
	}

	static unsigned int CalculateSize(unsigned int auiMinSize)
	{
		unsigned int uiNewSize = 1;
		unsigned int uiBits = 31;
		do
		{
			if (!uiBits--)
				break;
			uiNewSize <<= 1;
		} while (uiNewSize < auiMinSize);
		return uiNewSize;
	}

	const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
	{
		const EntryType* pFound = 0;
		if (apTable)
		{
			const EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->Key.pData == aKey.pData)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pTerminator);
			}
		}
		return pFound;
	}

	// Q14: simplified stand-in body of the game's out-of-line SetAt (it never keeps the table's address)
	template <class TFunctor>
	bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor)
	{
		if (!apTable)
			return false;
		EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
		if (!pEntry->pNext)
		{
			if (!uiFree)
				return false;
			--uiFree;
			pEntry->Key = arKey;
			pEntry->Value = arValue;
			pEntry->pNext = pTerminator;
			return true;
		}
		unsigned int uiHomeHash = this->Hash(pEntry->Key);
		if ((uiHomeHash & (uiSize - 1)) != (auiHashValue & (uiSize - 1)))
		{
			if (!uiFree)
				return false;
			while (apTable[uiLastFree - 1].pNext)
				--uiLastFree;
			EntryType* pMoved = &apTable[--uiLastFree];
			--uiFree;
			EntryType* pPrevious = &apTable[uiHomeHash & (uiSize - 1)];
			while (pPrevious->pNext != pEntry)
				pPrevious = pPrevious->pNext;
			pMoved->Key = pEntry->Key;
			pMoved->Value = pEntry->Value;
			pMoved->pNext = pEntry->pNext;
			pPrevious->pNext = pMoved;
			pEntry->Key = arKey;
			pEntry->Value = arValue;
			pEntry->pNext = pTerminator;
			return true;
		}
		for (EntryType* pSearch = pEntry; pSearch != pTerminator; pSearch = pSearch->pNext)
		{
			if (pSearch->Key.pData == arKey.pData)
			{
				pSearch->Value = arValue;
				return true;
			}
		}
		if (!uiFree)
			return false;
		while (apTable[uiLastFree - 1].pNext)
			--uiLastFree;
		EntryType* pFree = &apTable[--uiLastFree];
		--uiFree;
		pFree->Key = arKey;
		pFree->Value = arValue;
		pFree->pNext = pEntry->pNext;
		pEntry->pNext = pFree;
		return true;
	}
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	EntryType* pTerminator;
};

template <class TLookup, class TStored> class BSTScrapHashMap;

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
	template <class TLookup, class TStored> friend class BSTScrapHashMap;
public:
	typedef BSTScatterTableKernel<TTraits> KernelType;
	typedef typename TTraits::KeyType KeyType;
	typedef typename TTraits::ValueType ValueType;
	typedef typename TTraits::EntryType EntryType;

	// Q14: force-inlined constructor matching the game's inline table setup
	__forceinline explicit BSTScatterTableBase(unsigned int auiSize) : KernelType(auiSize)
	{
		pTable = this->Allocate(auiSize);
		if (pTable)
		{
			unsigned int uiCount = auiSize;
			if (uiCount)
			{
				EntryType* pEntry = pTable;
				do
				{
					pEntry->pNext = 0;
					++pEntry;
				} while (--uiCount);
			}
		}
	}

	bool GetAtImpl(const KeyType& arKey, ValueType& arValue) const
	{
		const EntryType* pEntry = KernelType::GetAt(pTable, this->Hash(arKey), arKey);
		bool bFound = pEntry != 0;
		if (bFound)
			arValue = pEntry->Value;
		return bFound;
	}

	void SetAtImpl(const KeyType& arKey, const ValueType& arValue)
	{
		unsigned int uiHash = this->Hash(arKey);
		typename KernelType::NoOpPreviousValueFunctor functor;
		while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, functor))
			Rehash();
	}

protected:
	// Q14: simplified stand-in body of the game's out-of-line destructor (it never keeps the table's address)
	~BSTScatterTableBase()
	{
		if (pTable)
		{
			for (unsigned int i = 0; i < this->uiSize; ++i)
			{
				EntryType& rEntry = pTable[i];
				if (rEntry.pNext)
				{
					rEntry.Key.~KeyType();
					rEntry.Value.~ValueType();
					if (rEntry.pNext != this->pTerminator)
					{
						EntryType* pChained = rEntry.pNext;
						while (pChained && pChained != this->pTerminator)
						{
							EntryType* pFollowing = pChained->pNext;
							pChained->pNext = 0;
							pChained = pFollowing;
						}
					}
					--this->uiFree;
				}
			}
			EntryType* pEntry = pTable;
			for (unsigned int uiCount = this->uiSize; uiCount; --uiCount)
			{
				pEntry->pNext = 0;
				++pEntry;
			}
			this->pThreadScrapHeap->Deallocate(pTable);
		}
		pTable = 0;
		this->uiSize = 0;
		this->uiFree = 0;
		this->uiLastFree = 0;
	}

private:
	// Q14: simplified stand-in body of the game's out-of-line Rehash (it never keeps the table's address)
	void Rehash()
	{
		EntryType* pOldTable = pTable;
		unsigned int uiOldSize = this->uiSize;
		unsigned int uiNewSize = uiOldSize << 1;
		pTable = this->Allocate(uiNewSize);
		this->uiSize = uiNewSize;
		this->uiFree = uiNewSize;
		this->uiLastFree = uiNewSize;
		for (unsigned int i = 0; i < uiNewSize; ++i)
			pTable[i].pNext = 0;
		typename KernelType::NoOpPreviousValueFunctor functor;
		for (unsigned int i = 0; i < uiOldSize; ++i)
		{
			if (pOldTable[i].pNext)
				KernelType::SetAt(pTable, this->Hash(pOldTable[i].Key), pOldTable[i].Key, pOldTable[i].Value, functor);
		}
	}
protected:
	EntryType* pTable;
};

// Q14: 8-byte header slot matching BSTHashMap size (48 bytes) ahead of BSTScatterTableBase (40 bytes)
template <class TLookup, class TStored>
class BSTScrapHashMap
{
public:
	typedef BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, BSTScatterTableDefaultKVStorage,
		BSTScatterTableDefaultHashPolicy<TLookup>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<TLookup, TStored, BSTScatterTableDefaultKVStorage> >, 8> > TableType;
	// Q14: force-inlined constructor matching the game's inline table setup
	__forceinline BSTScrapHashMap() : m_table(TableType::CalculateSize(256)) {}
	bool GetAt(const TLookup& arKey, TStored& arValue) const { return m_table.GetAtImpl(arKey, arValue); }
	void SetAt(const TLookup& arKey, const TStored& arValue) { m_table.SetAtImpl(arKey, arValue); }
	uint64_t m_header;
	TableType m_table;
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable;

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap
{
public:
	void* unknown000;
	void* unknown008;
	void* m_variableBindingSet_m_pntr;
	void* unknown018;
	void* unknown020;
	void* unknown028;
};


struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
	void* Allocate(unsigned int auiSize) const;
};

template <class TItem, class TAllocator, unsigned int CHUNK>
class BSTObjectArena
{
public:
	BSTObjectArena() : unknown008(0), m_variableBindingSet_m_pntr(&unknown008), unknown018(0), unknown020(0), unknown028(0), sampleIndividualTransformTracks(0), sampleIndividualFloatTracks(0)
	{
	}
	~BSTObjectArena();

	// Q14: stand-in public helper over the private Reserve
	void Add(const TItem& arItem)
	{
		void* pSlot = Reserve();
		if (pSlot)
			new (pSlot) TItem(arItem);
	}

private:
	void* Reserve();

	TAllocator kAllocator;
	void* unknown008;
	void* m_variableBindingSet_m_pntr;
	void* unknown018;
	void* unknown020;
	void* unknown028;
	void* sampleIndividualTransformTracks;
	int sampleIndividualFloatTracks;
};

template <class TKey, class TValue, class TEntry, class TAllocator, unsigned int CHUNK, unsigned int FLAGS>
class BSTBTreePolicy
{
public:
	BSTBTreePolicy() : unknown008(0), unknown00c(6), pRootEntry(0), unknown018(0)
	{
		TEntry* pRoot = static_cast<TEntry*>(kAllocator.Allocate(CHUNK));
		pRoot->unknown068 = 0;
		pRoot->sampleIndividualTransformTracks = 0;
		pRootEntry = pRoot;
	}
	~BSTBTreePolicy();

	bool SetAtImpl(const TKey& arKey, const TValue& arValue);

	TAllocator kAllocator;
	unsigned int unknown008;
	unsigned int unknown00c;
	TEntry* pRootEntry;
	void* unknown018;
};

template <class TItem>
class BSTScrapSet
{
public:
	struct Entry
	{
		void* unknown000;
		void* unknown008;
		void* m_variableBindingSet_m_pntr;
		void* unknown018;
		void* unknown020;
		void* unknown028;
		void* sampleIndividualTransformTracks;
		void* sampleIndividualFloatTracks;
		void* getSizeInBytes;
		void* getNumOriginalFrames;
		void* unknown050;
		void* unknown058;
		void* unknown060;
		int unknown068;
	};

	// Q14: stand-in helper over the tree insert
	bool Add(const TItem& arItem) { return kTree.SetAtImpl(arItem, arItem); }

	BSTBTreePolicy<TItem, TItem, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

namespace BShkbUtils
{
	void ConvertAnimationAnnotations(const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arAnnotationToEventIdMap, hkbAnimationBindingWithTriggers& arBinding, const char* apFilename, const char* apNodeName);

	class GraphTraverser
	{
	public:
		GraphTraverser(int aiFlags, hkbNode* apRootNode) : Flags(aiFlags)
		{
			if (apRootNode)
			{
				VisitQueue.Add(apRootNode);
				SeenNodes.Add(apRootNode);
			}
		}

		hkbNode* Next();

		void PushNode(hkbNode* apNode)
		{
			VisitQueue.Add(apNode);
			SeenNodes.Add(apNode);
		}

		BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> VisitQueue;
		BSTScrapSet<hkbNode*> SeenNodes;
		int Flags;
	};
}

namespace
{
	// src: PC_PDB_2019 0x1417079f0
	void LoadClipsHelper(const hkbCharacterStringData* apStringData, hkbAnimationBindingSet& arBindingSet, hkbAssetLoader& arAssetLoader, hkbNode* apRootNode, const char* apAnimationPath, const BSTHashMap<BSFixedString, int, BSTDefaultScatterTable>& arAnnotationToEventIdMap, const hkaSkeleton* apSkeleton, bool& arbHasUserControlledGenerators)
	{
		const hkbCharacterStringData* pStringData = apStringData;
		BSTScrapHashMap<BSFixedString, BSFixedString> animationNameToFilenameMap;
		if (!pStringData)
			return;

		for (int i = 0; i < pStringData->m_animationBundleNameData.getSize(); i++)
		{
			for (int j = 0; j < pStringData->m_animationBundleNameData[i].assetNames.getSize(); ++j)
			{
				BSFixedString animationName(BSConvertStringData(pStringData->m_animationBundleNameData[i].assetNames[j]));
				bool bHasFilename = false;   // Q14: whether a filename entry was inserted
				if (i < pStringData->m_animationBundleFilenameData.getSize())
				{
					if (j < pStringData->m_animationBundleFilenameData[i].assetNames.getSize())
					{
						BSFixedString animationFilename(pStringData->m_animationBundleFilenameData[i].assetNames[j]);
						if (animationFilename.QLength())
						{
							animationNameToFilenameMap.SetAt(animationName, animationFilename);
							bHasFilename = true;
						}
					}
				}
				if (!bHasFilename)
					animationNameToFilenameMap.SetAt(animationName, BSFixedString(pStringData->m_animationBundleNameData[i].assetNames[j]));
			}
		}

		BSTScrapHashMap<BSFixedString, short> animationNameToIndexMap;
		BShkbUtils::GraphTraverser traverser(4, apRootNode);
		short nextAnimationIndex = 0;   // Q14: the next binding index to hand out

		for (hkbNode* pNode = traverser.Next(); pNode; pNode = traverser.Next())
		{
			if (7 == pNode->m_type)
			{
				arbHasUserControlledGenerators = true;
				continue;
			}
			if (4 != pNode->m_type)
				continue;

			hkbClipGenerator* pClipGenerator = static_cast<hkbClipGenerator*>(pNode);
			if (pClipGenerator->mode == hkbClipGenerator::MODE_USER_CONTROLLED)
				arbHasUserControlledGenerators = true;
			if (!pClipGenerator->animationName)
				continue;
			if (pClipGenerator->animationControl)
				continue;

			hkStringBuf animationNameBuff(hkString_strRchr(pClipGenerator->animationName, '\\'));
			if (animationNameBuff.getLength() == 0)
				animationNameBuff = pClipGenerator->animationName;
			else
				animationNameBuff.lowerCase();

			BSFixedString animationName(animationNameBuff);
			short index;
			if (!animationNameToIndexMap.GetAt(animationName, index))
			{
				BSFixedString animationFilename;
				animationNameToFilenameMap.GetAt(animationName, animationFilename);
				if (animationFilename.QLength() == 0)
					animationFilename = BSFixedString(pClipGenerator->animationName);

				hkbAnimationBindingWithTriggers* pBinding = new hkbAnimationBindingWithTriggers();
				// Q14: named local keeps the asset-loader load after QString()
				const char* pAnimFilename = animationFilename.QString();
				hkaAnimationBinding* pAnimationBinding = static_cast<hkaAnimationBinding*>(arAssetLoader.loadAsset(apAnimationPath, pAnimFilename, hkaAnimationBindingClass));
				pBinding->animationBinding = pAnimationBinding;
				if (pAnimationBinding && pAnimationBinding->animation && pAnimationBinding->animation->type == hkaAnimation::HK_QUANTIZED_COMPRESSED_ANIMATION)
					pAnimationBinding->animation->setSkeleton(apSkeleton);

				BShkbUtils::ConvertAnimationAnnotations(arAnnotationToEventIdMap, *pBinding, animationFilename.QString(), apRootNode->m_name);
				arBindingSet.m_bindings.pushBack(pBinding);

				index = nextAnimationIndex++;
				animationNameToIndexMap.SetAt(animationName, index);
			}
			pClipGenerator->animationBindingIndex = index;
		}
	}
}
