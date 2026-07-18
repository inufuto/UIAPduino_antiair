#pragma once
#include "cate.h"
#include "Stage.h"

struct UfoRow {
    byte memberCount;
    byte columns[ColumnCount];
};

extern UfoRow UfoRows[];
extern byte UfoCount;
extern byte UfoRowCenterX;

extern void InitUfos();
extern void ResetUfos();
extern void DrawUfos();
extern void MoveUfos();
extern bool HitUfo(byte bulletX, byte bulletY);