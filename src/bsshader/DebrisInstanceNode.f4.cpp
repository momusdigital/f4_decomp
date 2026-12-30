// Functions of bsshader/DebrisInstanceNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/NiRTTI.h"

// @f4 0x142834550  bsshader/DebrisInstanceNode.cpp:59
struct DebrisInstanceNode;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct DebrisInstanceNode
{
	void** pVtable;
	char pad08[0x140];
	unsigned __int64 u148;
	char pad150[0x70];
	unsigned __int64 u1c0;
	unsigned __int64 u1c8;
	unsigned __int64 u1d0;
	unsigned __int64 u1d8;
};

extern char str_FLEX[];
extern void* NVFlex_DebrisInstanceNode_vftable[];
void BSNiNode_ctor_NiNode(DebrisInstanceNode*, unsigned __int64, unsigned char);
void NiObjectNET_SetName_2(DebrisInstanceNode*, const BSFixedString&);

DebrisInstanceNode* NVFlex_DebrisInstanceNode_ctor_NiNode(DebrisInstanceNode* apThis, unsigned __int64 node)
{
	BSNiNode_ctor_NiNode(apThis, node, 1);
	apThis->pVtable = NVFlex_DebrisInstanceNode_vftable;
	apThis->u1c0 = 0;
	apThis->u1c8 = 0;
	apThis->u1d0 = 0;
	apThis->u1d8 = 0;
	apThis->u148 = 0;
	NiObjectNET_SetName_2(apThis, BSFixedString(str_FLEX));
	return apThis;
}

// @f4 0x142834610  bsshader/DebrisInstanceNode.cpp:74
class NiNode;
extern NiRTTI BSLightingShaderProperty_ms_RTTI;

extern unsigned int BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int &aiCRC, char const *__restrict apString, int eForceCase, unsigned int aInitialValue);
extern void BSCRC32_GenerateCRC(unsigned int &aiCRC, void const *__restrict apData, unsigned int aiByteCount, unsigned int aInitialValue);
extern void *NiAVObject_operator_new(unsigned __int64 blocksize);


class BSTextureSet : public NiRefObject {
public:
  virtual void t2();
  virtual void t3();
  virtual void t4();
  virtual void t5();
  virtual void t6();
  virtual void t7();
  virtual void t8();
  virtual void t9();
  virtual void t10();
  virtual void t11();
  virtual void t12();
  virtual void t13();
  virtual void t14();
  virtual void t15();
  virtual void t16();
  virtual void t17();
  virtual void t18();
  virtual void t19();
  virtual void t20();
  virtual void t21();
  virtual void t22();
  virtual void t23();
  virtual void t24();
  virtual void t25();
  virtual void t26();
  virtual void t27();
  virtual void t28();
  virtual void t29();
  virtual void t30();
  virtual void t31();
  virtual void t32();
  virtual void t33();
  virtual void t34();
  virtual void t35();
  virtual void t36();
  virtual void t37();
  virtual void t38();
  virtual void t39();
  virtual void t40();
  virtual const char *GetTexturePath(unsigned index);
};

class BSLightingShaderMaterial {
public:
  virtual void v0();
  virtual void Create();
  virtual void CopyMembers();
  virtual void ComputeCRC32();
  virtual void GetDefault();
  virtual int GetType();
  char pad8[0x70];
  BSTextureSet *spTextureSet;
};

__declspec(align(16)) class NiAVObject : public NiRefObject {
public:
  static void *operator new(size_t size) { return NiAVObject_operator_new(size); }
  virtual const NiRTTI *GetRTTI() const;
  char pad10[0x18];
  NiNode *parent;
  unsigned __int64 flags;
};

class NiNode : public NiAVObject {
public:
  virtual void n3();
  virtual void n4();
  virtual void n5();
  virtual void n6();
  virtual void n7();
  virtual void n8();
  virtual void n9();
  virtual void n10();
  virtual void n11();
  virtual void n12();
  virtual void n13();
  virtual void n14();
  virtual void n15();
  virtual void n16();
  virtual void n17();
  virtual void n18();
  virtual void n19();
  virtual void n20();
  virtual void n21();
  virtual void n22();
  virtual void n23();
  virtual void n24();
  virtual void n25();
  virtual void n26();
  virtual void n27();
  virtual void n28();
  virtual void n29();
  virtual void n30();
  virtual void n31();
  virtual void n32();
  virtual void n33();
  virtual void n34();
  virtual void n35();
  virtual void n36();
  virtual void n37();
  virtual void n38();
  virtual void n39();
  virtual void n40();
  virtual void n41();
  virtual void n42();
  virtual void n43();
  virtual void n44();
  virtual void n45();
  virtual void n46();
  virtual void n47();
  virtual void n48();
  virtual void n49();
  virtual void n50();
  virtual void n51();
  virtual void n52();
  virtual void n53();
  virtual void n54();
  virtual void n55();
  virtual void n56();
  virtual void n57();
  virtual void AttachChild(NiAVObject *child, bool firstAvail);
};

struct ShaderProperty : NiAVObject {
  char pad38[0x20];
  BSLightingShaderMaterial *material;
};

struct EffectState {
  char pad0[0x28];
  unsigned char flags;
};

class BSGeometry : public NiAVObject {
public:
  char pad38[0xf8];
  EffectState *effect;
  ShaderProperty *shaderProperty;
  void *skin;
  unsigned __int64 id;
};

struct UIPropCRC {
  int type;
  unsigned crc[6];
  bool b0, b1;
};

namespace NVFlex {
class DebrisData {
public:
  char data[0x90];
};

class BSNiNode : public NiNode {
  char padBSNi[0x140 - sizeof(NiNode)];
};

class DebrisInstanceNode : public BSNiNode {
public:
  static NiPointer<DebrisInstanceNode> Interpose(BSGeometry *geom);
  unsigned __int64 m_key;
  NiPointer<BSGeometry> m_geom;
  DebrisData m_data;
  bool m_initialUpdate;
private:
  DebrisInstanceNode(unsigned __int64 key, BSGeometry *geom);
};

// src: PC_PDB_2019 0x142834610
NiPointer<DebrisInstanceNode> DebrisInstanceNode::Interpose(BSGeometry *geom) {
  if (!geom)
    return NiPointer<DebrisInstanceNode>();
  if (geom->skin)
    return NiPointer<DebrisInstanceNode>();
  ShaderProperty *prop = geom->shaderProperty;
  if (!prop || prop->GetRTTI() != &BSLightingShaderProperty_ms_RTTI || (prop->flags & 0x2000000000000000) > 0)
    return NiPointer<DebrisInstanceNode>();
  if (geom->effect && (geom->effect->flags & 1))
    return NiPointer<DebrisInstanceNode>();
  BSLightingShaderMaterial *material = prop->material;
  BSTextureSet *textures = material->spTextureSet;
  NiPointer<BSTextureSet> keep(textures);
  UIPropCRC db;
  db.type = material->GetType();
  if (textures) {
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[0], textures->GetTexturePath(0), 2, 0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[1], textures->GetTexturePath(1), 2, 0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[2], textures->GetTexturePath(2), 2, 0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[3], textures->GetTexturePath(7), 2, 0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[4], textures->GetTexturePath(4), 2, 0);
    BSCRC32_GenerateCRC_char_ForceCaseMode(db.crc[5], textures->GetTexturePath(2), 2, 0);
  } else {
    for (int i = 0; i < 6; i++)
      db.crc[i] = 0;
  }
  db.b0 = (prop->flags & 0x4000000) > 0;
  db.b1 = (prop->flags & 0x1000) > 0;
  unsigned uipropCRC = 0;
  BSCRC32_GenerateCRC(uipropCRC, &db, 0x20, 0);
  unsigned __int64 key = ((unsigned __int64)uipropCRC << 32) | geom->id;
  DebrisInstanceNode *node = new DebrisInstanceNode(key, geom);
  if (geom->parent)
    geom->parent->AttachChild(node, true);
  node->AttachChild(geom, true);
  return NiPointer<DebrisInstanceNode>(node);
}
} // namespace NVFlex
