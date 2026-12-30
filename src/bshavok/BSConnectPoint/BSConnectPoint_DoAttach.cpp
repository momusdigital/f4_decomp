#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <array>
#include <intrin.h>
#include <stdlib.h>
#include <string.h>
#include "NiObjectNET.h"
#include "types/NiDefaultAVObjectPalette.h"

class NiAVObject : public NiObjectNET
{
  public:
    NiAVObject* parent;
    NiAVObject* GetParent() const { return parent; }
};
class NiNode : public NiAVObject
{
};
class NiControllerSequence : public NiRefObject
{
  public:
    BSFixedString name;
    char playbackData[0x48];
    class NiControllerManager* owner;
};
class NiControllerManager
{
  public:
    char controllerData[0x50];
    NiControllerSequence** sequences;
    unsigned short capacity, size;
    char animationData[0xc0 - 0x5c];
    NiDefaultAVObjectPalette* palette;
    static NiControllerManager* GetNiControllerManager(const NiObjectNET*);
    NiControllerManager(NiAVObject*, bool);
    static void* operator new(size_t);
    bool AddSequence(NiControllerSequence*, const BSFixedString&, bool);
};
extern void RecurseAndAddObjectsToPalette(NiAVObject*, NiDefaultAVObjectPalette*);
extern void* operator_new(size_t);
inline void* NiControllerManager::operator new(size_t n)
{
    return operator_new(n);
}

namespace BSConnectPoint
{
struct ConnectData
{
    NiNode* target;
    NiNode* source;
    const char* suffix;
    unsigned id;
    NiNode* GetSource() const { return source; }
    NiNode* GetTarget() const { return target; }
    const char* GetSuffix() const { return suffix; }
    unsigned char GetIndex() const { return !suffix ? 0 : (unsigned char)_strtoi64(suffix, 0, 10); }
};
class Parent : public BSIntrusiveRefCounted
{
  public:
    BSFixedString ParentName, Name;
    float Rot[4], Pos[3], fScale;
    void ConnectChild(const ConnectData&, bool) const;
    static __forceinline void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentPtr;

static inline void ReleaseParent(const ParentPtr& handle)
{
    Parent* parent = handle.pPtr;
    if (parent && !_InterlockedDecrement(reinterpret_cast<long*>(&parent->uiRefCount)))
    {
        parent->~Parent();
        Parent::operator delete(parent);
    }
}

class Parents : public NiExtraData
{
};
class ConnectPointName;
// The caller supplies the smart pointer result in the second argument.
extern ParentPtr* BSConnectPoint_Parents_FindMatch_ConnectPointName(const Parents*, ParentPtr*, const ConnectPointName&);
struct ChildNames : BSTArray<BSFixedString, BSTArrayHeapAllocator>
{
    BSFixedString* begin() const { return size == 0 ? 0 : static_cast<BSFixedString*>(data); }
    BSFixedString* end() const { return size == 0 ? 0 : static_cast<BSFixedString*>(data) + size; }
};
class Children : public NiExtraData
{
  public:
    ChildNames ChildA;
    bool bSkinned;
};
class ConnectPointName
{
  public:
    typedef std::array<char, 128> Part;
    Part name, suffix;
    __forceinline ConnectPointName(const BSFixedString& text)
    {
        const char* src = text.QString() + 2;
        char* n = &*name.begin();
        char* s = &*suffix.begin();
        unsigned part = 0;
        for (;;)
        {
            char c = *src++;
            switch (part)
            {
            case 0:
                if (c == ',' || c == '|')
                {
                    ++part;
                    continue;
                }
                *n = c;
                ++n;
                if (c && n < &*(name.end() - 1))
                    continue;
                break;
            case 1:
                *s = c;
                ++s;
                if (c && s < &*(suffix.end() - 1))
                    continue;
                break;
            }
            break;
        }
        *s = 0;
        *n = 0;
    }
    const char* GetName() const { return name.data(); }
    const char* GetSuffix() const { return suffix.data(); }
    void SetSuffix(const char* src)
    {
        // The suffix must leave space for the terminating null.
        if (src)
        {
            char* dest = suffix.data();
            while (*src && dest < suffix.data() + suffix.size())
                *dest++ = *src++;
            *dest = 0;
        }
    }
};
struct SearchChild
{
    const ConnectData& data;
    ParentPtr& parent;
    Parents*& parents;
};
class ChildOrigin : public NiRefObject
{
};
extern void BSTScatterTableBase_dtor_BSFlattenedBoneRef(void*);
struct SkinAttach
{
    struct
    {
        char mapBase[8], table[0x2020];
    } KillMap;
    ChildOrigin* spOriginData;
    SkinAttach(NiNode*, NiNode*, unsigned, unsigned char);
    ~SkinAttach()
    {
        if (spOriginData)
            spOriginData->DecRefCount();
        BSTScatterTableBase_dtor_BSFlattenedBoneRef(KillMap.table);
    }
};
struct FixedStringBuffer
{
    char storage[256];
    char* data;
    unsigned short length, capacity;
    __forceinline FixedStringBuffer() : data(0), length(0), capacity(0) {}
    __forceinline void Append(const char* text);
    __forceinline const char* GetString() const;
};
// The append calls pass the fixed storage and return it by reference.
extern FixedStringBuffer& BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(FixedStringBuffer*, const char*);
extern BSFixedString BSConnectPoint_Parents_TagS;
extern const char str_empty[], str_P[], str_empty_5[];
__forceinline void FixedStringBuffer::Append(const char* text)
{
    BSStringT_char_256_FixedLengthMemoryManagementPol_operator_add_assign(this, text);
}
__forceinline const char* FixedStringBuffer::GetString() const
{
    return data ? data : str_empty;
}
extern int BSConnectPoint_lambda_45517b40_operator_call(SearchChild*, const BSFixedString&);
extern NiNode* FindRoot(NiAVObject*);
extern bool BSPistonController_AttachPiston(const Parent&, const ConnectData&);
void ChangeSuffix(NiNode*, const char*);

// src: PC_PDB_2019 0x141d68ae0
bool DoAttach(const ConnectData& arData, const Children& arChildren)
{
    bool attached = false;
    if (!arData.GetSource() || !arData.GetTarget())
        return false;
    Parents* pparents = static_cast<Parents*>(arData.GetTarget()->GetExtraData(BSConnectPoint_Parents_TagS));
    if (pparents)
    {
        ParentPtr spparent = {0};
        SearchChild find = {arData, spparent, pparents};
        for (const BSFixedString& child : arChildren.ChildA)
            if (BSConnectPoint_lambda_45517b40_operator_call(&find, child) != 1)
                break;
        Parent* match = spparent.pPtr;
        if (match)
        {
            match->ConnectChild(arData, arChildren.bSkinned);
            attached = true;
            ChangeSuffix(arData.GetSource(), arData.GetSuffix());
            NiNode* root = FindRoot(arData.GetTarget());
            if (arChildren.bSkinned && root)
            {
                unsigned char index = arData.GetIndex();
                SkinAttach(arData.GetSource(), root, arData.id, index);
                attached = true;
            }
            Parent* parent = spparent.pPtr;
            if (!_strnicmp(parent->Name.QString(), "P-Piston", 8))
            {
                const char* suffix = arData.GetSuffix();
                ConnectPointName targetName(parent->Name);
                targetName.SetSuffix(suffix);
                FixedStringBuffer targetNameText;
                targetNameText.Append(str_P);
                targetNameText.Append(targetName.GetName());
                targetNameText.Append("Target");
                targetNameText.Append(str_empty_5);
                targetNameText.Append(targetName.GetSuffix());
                BSFixedString targetNameFS(targetNameText.GetString());
                Parents* parents = pparents;
                ParentPtr sptargetCP;
                BSConnectPoint_Parents_FindMatch_ConnectPointName(parents, &sptargetCP, ConnectPointName(targetNameFS));
                Parent* target = sptargetCP.pPtr;
                if (target)
                {
                    BSPistonController_AttachPiston(*target, arData);
                    if (!_InterlockedDecrement(reinterpret_cast<long*>(&target->uiRefCount)))
                    {
                        Parent* last = sptargetCP.pPtr;
                        last->~Parent();
                        Parent::operator delete(last);
                    }
                }
            }
            NiControllerManager* from = NiControllerManager::GetNiControllerManager(arData.GetSource());
            if (from && arData.GetTarget())
            {
                NiAVObject* root = arData.GetTarget();
                while (root && root->GetParent())
                    root = root->GetParent();
                NiControllerManager* to = NiControllerManager::GetNiControllerManager(root);
                if (!to)
                    to = new NiControllerManager(root, false);
                for (unsigned i = 0; i < from->size; ++i)
                {
                    NiControllerSequence* seq = from->sequences[i];
                    seq->owner = 0;
                    to->AddSequence(seq, seq->name, true);
                }
                if (to->palette)
                    RecurseAndAddObjectsToPalette(arData.GetSource(), to->palette);
            }
        }
        ReleaseParent(spparent);
    }
    return attached;
}
}
