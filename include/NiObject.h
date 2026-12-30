// NiObject.h: NiObject, the base of every Gamebryo scene object (standards Q5: use it, do not redefine it).
// src: PC_PDB_2019 (class NiObject, 0x10 bytes: nothing of its own beyond NiRefObject) and CommonLibF4
// (RE::NiObject, MIT) for the virtual functions and their order, which is the 1.10.163 one. The tree names the same
// functions in its own copies (IsNode in 558 of them, GetRTTI in 403, CreateClone, LoadBinary, LinkObject,
// RegisterStreamables, SaveBinary, IsEqual, ProcessClone, PostLinkObject), which is the check on the order.
// Where the two sources disagree the symbols win: IsBhkRigidBody (slot 23) and GetStreamableRTTI (slot 35) are
// const in PC_PDB_2019 and are written const here, though CommonLibF4 has them without it. The trailing const is
// part of the decorated name (UEBA, not UEAA), so a derived declaration without it does not override the slot: it
// quietly adds one, and Visual C++ 2012 says nothing at /W3 (C4263 and C4264 are off by default). NiRTTI is a class
// in PC_PDB_2019, as the forward declaration says.
// The two IsNode overloads are declared as CommonLibF4 declares them, the one without const first: Visual C++ gives
// an overload set its slots in reverse, so the const one is slot 3 and the other slot 4. That pair is the one place
// where the slot numbers below do not ascend; do not reorder it to make them.
// Nothing here is defined, meaning none of these functions has a body. A unit that only holds or passes an
// NiObject* compiles as it did; one that constructs a derived object still emits the vftables and the references
// its bases need, as the game's code does.
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"
template<class T> class NiPointer;

class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiRTTI;

// gamebryo/corelibs/nimain/niobject.h  (size 0x10)
class NiObject : public NiRefObject
{
public:
    // virtual functions in vftable order (the slots this class adds to NiRefObject's two)
    virtual const NiRTTI* GetRTTI() const;                             // slot 2  (+0x10)
    virtual NiNode* IsNode();                                          // slot 4  (+0x20)
    virtual const NiNode* IsNode() const;                              // slot 3  (+0x18)
    virtual NiSwitchNode* IsSwitchNode();                              // slot 5  (+0x28)
    virtual BSFadeNode* IsFadeNode();                                  // slot 6  (+0x30)
    virtual BSMultiBoundNode* IsMultiBoundNode();                      // slot 7  (+0x38)
    virtual BSGeometry* IsGeometry();                                  // slot 8  (+0x40)
    virtual NiTriStrips* IsTriStrips();                                // slot 9  (+0x48)
    virtual BSTriShape* IsTriShape();                                  // slot 10 (+0x50)
    virtual BSDynamicTriShape* IsDynamicTriShape();                    // slot 11 (+0x58)
    virtual BSSegmentedTriShape* IsSegmentedTriShape();                // slot 12 (+0x60)
    virtual BSSubIndexTriShape* IsSubIndexTriShape();                  // slot 13 (+0x68)
    virtual NiGeometry* IsNiGeometry();                                // slot 14 (+0x70)
    virtual NiTriBasedGeom* IsNiTriBasedGeom();                        // slot 15 (+0x78)
    virtual NiTriShape* IsNiTriShape();                                // slot 16 (+0x80)
    virtual NiParticles* IsParticlesGeom();                            // slot 17 (+0x88)
    virtual NiParticleSystem* IsParticleSystem();                      // slot 18 (+0x90)
    virtual BSLines* IsLinesGeom();                                    // slot 19 (+0x98)
    virtual NiLight* IsLight();                                        // slot 20 (+0xa0)
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();            // slot 21 (+0xa8)
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();      // slot 22 (+0xb0)
    virtual bhkRigidBody* IsBhkRigidBody() const;                      // slot 23 (+0xb8)
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24 (+0xc0)
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();            // slot 25 (+0xc8)
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);        // slot 26 (+0xd0)
    virtual void LoadBinary(NiStream& arStream);                       // slot 27 (+0xd8)
    virtual void LinkObject(NiStream& arStream);                       // slot 28 (+0xe0)
    virtual bool RegisterStreamables(NiStream& arStream);              // slot 29 (+0xe8)
    virtual void SaveBinary(NiStream& arStream);                       // slot 30 (+0xf0)
    virtual bool IsEqual(NiObject* apObject);                          // slot 31 (+0xf8)
    virtual void ProcessClone(NiCloningProcess& arCloning);            // slot 32 (+0x100)
    virtual void PostLinkObject(NiStream& arStream);                   // slot 33 (+0x108)
    virtual bool StreamCanSkip();                                      // slot 34 (+0x110)
    virtual const NiRTTI* GetStreamableRTTI() const;                   // slot 35 (+0x118)
    virtual uint32_t GetBlockAllocationSize() const;                   // slot 36 (+0x120)
    virtual NiObjectGroup* GetGroup() const;                           // slot 37 (+0x128)
    virtual void SetGroup(NiObjectGroup* apGroup);                     // slot 38 (+0x130)
    virtual NiControllerManager* IsNiControllerManager();              // slot 39 (+0x138)

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsExactKindOf(const NiRTTI *) const;
    static bool IsExactKindOf(const NiRTTI *, const NiObject *);
    bool IsKindOf(const NiRTTI *) const;
    static bool IsKindOf(const NiRTTI *, const NiObject *);
    NiObject *DynamicCast(const NiRTTI *) const;
    static NiObject *DynamicCast(const NiRTTI *, const NiObject *);
    void CopyMembers(NiObject *, NiCloningProcess &);
    static NiObject *CreateObject();
    NiObject *Clone(NiCloningProcess &);
    NiObject *Clone();
    NiObject *CreateSharedClone(NiCloningProcess &);
    void CreateDeepCopy(NiPointer<NiObject> &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsFinalKindOf(const NiRTTI *) const;
    static bool IsFinalKindOf(const NiRTTI *, const NiObject *);
};
