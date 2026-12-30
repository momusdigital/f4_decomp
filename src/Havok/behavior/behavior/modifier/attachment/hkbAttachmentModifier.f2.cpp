// Functions of Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/hkbAttachmentModifier.h"

// @f4 0x141ecb140  Havok/behavior/behavior/modifier/attachment/hkbAttachmentModifier.cpp:144
extern uint64_t hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbAttachmentModifier_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  int64_t attachmentSetup_m_pntr;
  uint64_t value2;

  attachmentSetup_m_pntr = *(int64_t *)&((fields::hkbAttachmentModifier *)self)->m_attachmentSetup_m_pntr;
  if (attachmentSetup_m_pntr == 0) {
    value2 = hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("You must provide an Attachment Setup"));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  if (((*(char *)(attachmentSetup_m_pntr + 0x2c) == '\x03') && (*(float *)(attachmentSetup_m_pntr + 0x18) == 0.0)) &&
     (*(float *)(attachmentSetup_m_pntr + 0x20) == 0.0)) {
    value2 = hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("When using ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL both the gain and fixUpGain cannot be zero."));
    return (uint8_t)(value2 & 0xffffffffffffff00);
  }
  return (1);
}
