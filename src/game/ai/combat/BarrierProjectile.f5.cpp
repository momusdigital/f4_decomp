// Functions of game/ai/combat/BarrierProjectile in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include "shared/BSTHashMapTraits.h"

// @f4 0x140fa3000  game/ai/combat/BarrierProjectile.cpp:144
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern unsigned NiObjectNET_ms_eCopyType;        // NiObjectNET::ms_eCopyType
extern unsigned char NiObjectNET_ms_cAppendCharacter;   // NiObjectNET::ms_cAppendCharacter
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[]; // scatter table terminator for the clone map
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[]; // scatter table terminator for the process map

class NiNode;
class NiAVObject;
class NiCloningProcess;

// NetImmerse object hierarchy (private stand-ins; include/ has no NiObject/NiAVObject/NiNode).
// src: reasoned (slot order fits the calls made here: IsNode +0x20, AttachChild +0x1d0, DetachChildAt +0x1f0)
class NiObject : public NiRefObject
{
public:
	virtual const void* GetRTTI() const;                 // 02
	virtual NiNode* IsNode();                            // 04 (overloads take slots in reverse order)
	virtual const NiNode* IsNode() const;                // 03
	virtual void* IsSwitchNode();                        // 05
	virtual void* IsFadeNode();                          // 06
	virtual void* IsMultiBoundNode();                    // 07
	virtual void* IsGeometry();                          // 08
	virtual void* IsTriStrips();                         // 09
	virtual void* IsTriShape();                          // 0A
	virtual void* IsDynamicTriShape();                   // 0B
	virtual void* IsSegmentedTriShape();                 // 0C
	virtual void* IsSubIndexTriShape();                  // 0D
	virtual void* IsNiGeometry();                        // 0E
	virtual void* IsTriBasedGeom();                      // 0F
	virtual void* IsNiTriShape();                        // 10
	virtual void* IsParticlesGeom();                     // 11
	virtual void* IsParticleSystem();                    // 12
	virtual void* IsLinesGeom();                         // 13
	virtual void* IsLight();                             // 14
	virtual void* IsBhkNiCollisionObject();              // 15
	virtual void* IsBhkBlendCollisionObject();           // 16
	virtual void* IsBhkRigidBody();                      // 17
	virtual void* IsBhkLimitedHingeConstraint();         // 18
	virtual void* IsbhkNPCollisionObject();              // 19
	virtual NiObject* CreateClone(void* apCloneData);    // 1A
	virtual void LoadBinary(void* apStream);             // 1B
	virtual void LinkObject(void* apStream);             // 1C
	virtual bool RegisterStreamables(void* apStream);    // 1D
	virtual void SaveBinary(void* apStream);             // 1E
	virtual bool IsEqual(NiObject* apObject);            // 1F
	virtual void ProcessClone(void* apCloneData);        // 20
	virtual void PostLinkObject(void* apStream);         // 21
	virtual bool StreamCanSkip();                        // 22
	virtual const void* GetStreamableRTTI();             // 23
	virtual unsigned int GetBlockAllocationSize() const; // 24
	virtual void* GetGroup() const;                      // 25
	virtual void SetGroup(void* apGroup);                // 26
	virtual void* IsNiControllerManager();               // 27

	NiObject* Clone(NiCloningProcess& kCloning);        // 0x141b94be0
};

class NiObjectNET : public NiObject
{
public:
	char m_kPad10[0x18];    // 10
};


// src: reasoned (Gamebryo intrusive smart pointer NiPointer<T>)
template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = nullptr) : m_pObject(apObject)
	{
		if (m_pObject)
			m_pObject->IncRefCount();
	}
	~NiPointer()
	{
		T* pObject = m_pObject;
		if (pObject)
			pObject->DecRefCount();
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;  // 00
};

class NiAVObject : public NiObjectNET
{
public:
	virtual void UpdateControllers();                 // 28
	virtual void PerformOp();                         // 29
	virtual void AttachProperty();                    // 2A
	virtual void SetMaterialNeedsUpdate();            // 2B
	virtual void SetDefaultMaterialNeedsUpdateFlag();// 2C
	virtual void SetAppCulled(bool abAppCulled);      // 2D
	virtual NiAVObject* GetObjectByName(const void* apName); // 2E
	virtual void SetSelectiveUpdateFlags(bool* apSelectiveUpdate, bool abSelectiveUpdateTransforms, bool* apRigid); // 2F
	virtual void UpdateDownwardPass();                // 30
	virtual void UpdateSelectedDownwardPass();        // 31
	virtual void UpdateRigidDownwardPass();           // 32
	virtual void UpdateWorldBound();                  // 33
	virtual void UpdateWorldData(void* apData);       // 34
	virtual void UpdateTransformAndBounds();          // 35
	virtual void UpdateTransforms();                  // 36
	virtual void PreAttachUpdate();                   // 37
	virtual void PostAttachUpdate();                  // 38
	virtual void OnVisible();                         // 39

	NiNode* m_pkParent;       // 28 // src: PC_PDB_2019 layout
	NiTransform m_kLocal;     // 30
	char m_kPad70[0xB0];      // 70
};

struct NiTObjectArray
{
	char m_kVtable[8];        // 00
	NiPointer<NiAVObject>* m_pBase;       // 08 // src: reasoned
	unsigned short m_usMaxSize;// 10
	unsigned short m_usSize;  // 12
	unsigned short m_usESize; // 14
	unsigned short m_usGrowBy; // 16
};

class NiNode : public NiAVObject
{
public:
	virtual void AttachChild(NiAVObject* apChild, bool abFirstAvailable);   // 3A
	virtual void InsertChildAt(unsigned int auiIndex, NiAVObject* apChild);// 3B
	virtual void DetachChild(NiPointer<NiAVObject>& arAVObject);                        // 3C
	virtual void DetachChild(NiAVObject* apChild);                          // 3D
	virtual void DetachChildAt(unsigned int auiIndex, NiPointer<NiAVObject>& arAVObject);// 3E

	NiTObjectArray m_kChildren;   // 120 // src: reasoned
	unsigned int m_uiDirtyState;  // 138
	float m_fMeshLODFadeAmount;   // 13C

	NiNode(unsigned int uiChildCount);  // 0x141b98920
};

// --- cloning data handed to NiObject::Clone ---

// BSTScatterTable family (template shapes as the symbol map spells them).
template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
	K key;      // 00
	V value;    // 08
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
	BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
	typedef BSTScatterTableEntry<K, V, S> entry_type;
	typedef Hash hash_policy_type;
	typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
	unsigned int uiSize;                         // 04
	unsigned int uiFree;                         // 08
	unsigned int uiLastFree;                     // 0C
	typename Traits::entry_type* pTerminator;    // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
	BSTScatterTableBase(typename Traits::entry_type* apTerminator)
	{
		this->uiSize = 0;
		this->uiFree = 0;
		this->uiLastFree = 0;
		this->pTerminator = apTerminator;
		pTable = nullptr;
	}
	~BSTScatterTableBase();

public:
	typename Traits::entry_type* pTable;         // 20
};


// src: reasoned (BSTHashMap over the default scatter table, 256 entries)
template <class K, class V>
class BSTHashMap : public BSTHashMapTraits<K, V>,
	public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
		BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 256> >
{
public:
	typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
	BSTHashMap(entry_type* apTerminator) : BSTHashMap::BSTScatterTableBase(apTerminator) {}
};

// src: reasoned (layout from the stores the inlined constructor makes; the local name cloneData is PC_PDB_2019)
class NiCloningProcess
{
public:
	NiCloningProcess()
		: m_kCloneMap(reinterpret_cast<BSTHashMap<NiObject*, NiObject*>::entry_type*>(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256)),
		  m_kProcessMap(reinterpret_cast<BSTHashMap<NiObject*, bool>::entry_type*>(BSTScatterTableKernel_deadbeef_NiObject_bool_256)),
		  m_eCopyType(NiObjectNET_ms_eCopyType),
		  m_cAppendChar(NiObjectNET_ms_cAppendCharacter)
	{
		Scale.x = Scale.y = Scale.z = 1.0f;
	}

	BSTHashMap<NiObject*, NiObject*> m_kCloneMap;  // 00
	BSTHashMap<NiObject*, bool> m_kProcessMap;     // 30
	unsigned int m_eCopyType;                      // 60
	char m_cAppendChar;                            // 64
	NiPoint3 Scale;                                // 68
};

class TESObjectREFR
{
public:
	virtual NiAVObject* Load3D(bool abBackgroundLoading);    // vtable slot 134 (0x430)
};

class BarrierProjectile : public TESObjectREFR
{
public:
	// src: PC_PDB_2019 0x140fa3000
	virtual NiAVObject* Load3D(bool abBackgroundLoading);    // vtable slot 134 (0x430)

	char m_kPad08[0x268];              // 008
	float fWidth;                      // 270 // src: PC_PDB_2019 layout
	char m_kCollisionData[0x20];       // 278
};

extern SettingT<GameSettingCollection> fMagicBarrierSpacing;

// src: PC_PDB_2019 0x140fa3000
NiAVObject* BarrierProjectile::Load3D(bool abBackgroundLoading)
{
	NiAVObject* p3D = TESObjectREFR::Load3D(abBackgroundLoading);
	NiPointer<NiAVObject> sp3D = p3D;
	if (sp3D) {
		NiPointer<NiNode> spRoot = sp3D->IsNode();
		if (spRoot) {
			void* pMemory = MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true);
			NiPointer<NiNode> spBarrierNode = new (pMemory) NiNode(0);

			// move every child of the loaded root under one barrier node
			for (unsigned int i = 0; spRoot->m_kChildren.m_usSize != 0; ++i) {
				NiPointer<NiAVObject> spchild;
				spRoot->DetachChildAt(i, spchild);
				if (spchild)
					spBarrierNode->AttachChild(spchild, true);
			}
			spRoot->AttachChild(spBarrierNode, true);

			// add copies alternately left and right of the first until the barrier is fWidth wide
			unsigned int uiCount = 0;
			for (float fSize = fMagicBarrierSpacing.uValue.f; fSize < fWidth; fSize += fMagicBarrierSpacing.uValue.f) {
				NiCloningProcess cloneData;
				NiAVObject* pClone = static_cast<NiAVObject*>(spBarrierNode->Clone(cloneData));
				++uiCount;
				int iSide = (uiCount & 1) ? -1 : 1;
				NiPoint3 kPos = pClone->m_kLocal.m_Translate;
				kPos.x += static_cast<float>(iSide) * fMagicBarrierSpacing.uValue.f * static_cast<float>((uiCount + 1) >> 1);
				pClone->m_kLocal.m_Translate = kPos;
				spRoot->AttachChild(pClone, true);
			}
		}
	}
	return p3D;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
