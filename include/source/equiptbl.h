#ifndef EQUIPTBL_H
#define EQUIPTBL_H

#include "source/registry.h"

class ccEquipmentParam;

extern ccEquipmentParam equipmentHeadTbl[];
extern ccEquipmentParam equipmentBodyTbl[];
extern ccEquipmentParam equipmentArmTbl[];
extern ccEquipmentParam equipmentLegTbl[];
extern ccEquipmentParam equipmentWeapon1Tbl[];
extern ccEquipmentParam equipmentWeapon2Tbl[];
extern ccEquipmentParam equipmentWeapon3Tbl[];
extern ccEquipmentParam equipmentWeapon4Tbl[];
extern ccEquipmentParam equipmentWeapon5Tbl[];
extern ccEquipmentParam equipmentWeapon6Tbl[];

imoq::Span<ccEquipmentParam> ccGetEquipTable(int category);
int ccGetEquipCount(int category);

#endif
