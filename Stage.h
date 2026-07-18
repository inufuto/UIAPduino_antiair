#pragma once
#include "cate.h"

constexpr byte RowCount = 3;
constexpr byte ColumnCount = 4;
constexpr byte SourceByteCount = (ColumnCount + 3) / 4 * RowCount;

struct Stage {
    byte bytes[SourceByteCount];
};

extern constptr<Stage> pStage;

extern void InitPlaying();
extern void InitStage();
