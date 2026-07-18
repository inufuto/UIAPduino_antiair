#pragma once
#include "cate.h"

extern word Score;
extern byte RemainCount;
extern byte CurrentStage;

extern void PrintStatus();
extern void PrintScore();
extern void PrintStage();
extern void PrintGameOver();
extern byte Title();
extern void AddScore(word pts);
