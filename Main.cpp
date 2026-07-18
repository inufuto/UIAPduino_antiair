#include "ch32fun.h"
#include "cate.h"
#include "Main.h"
#include "Timer.h"
#include "Oled.h"
#include "Status.h"
#include "ScanKeys.h"
#include "Sound.h"
#include "Stage.h"
#include "Cannon.h"
#include "Sprite.h"
#include "Bullet.h"
#include "Vram.h"
#include "VVram.h"
#include "Ufo.h"
#include "Bang.h"
#include "Block.h"

word Score;
byte RemainCount;
byte CurrentStage;
static byte Clock;

void Main()
{
    byte linger;

    Score = 0;
    CurrentStage = 0;
    RemainCount = 3;

    title:
    auto selection = Title();
    
    // play:
    Clock = 0;
    Score = 0;
    if (selection == 0) {
        CurrentStage = 0;
    }
    RemainCount = 3;
    InitStage();
    try_:
    linger = 0;
    InitPlaying();
    // DrawGround();
    DrawAll();
    Sound_Start();
    StartBGM();

    loop:
    // if (ScanStop()) return;
    if ((Clock & 0x01) == 0) {
        MoveFighter();
        MoveBlocks();
        UpdateBangs();
    }
    MoveBullets();
    if ((Clock & 0x07) == 0) {
        MoveUfos();
    }
    UpdateBlocks();
    DrawAll();
    WaitTimer(3);
    ++Clock;
    // UpdateSprites();
    if (UfoCount == 0) {
        ++linger;
        if (linger > 250 * CoordRate / 8) {
            ++CurrentStage;
            PrintStage();
            InitStage();
            linger = 0;
        }
    }
    if (!CannonLive) {
        ++linger;
        if (linger > 200 * CoordRate / 8) {
            StopBGM();
            --RemainCount;
            if (RemainCount != 0) {
                goto try_;
            }
            PrintGameOver();
            Sound_GameOver();
            goto title;
        }
    }
    goto loop;
}

int main()
{
    SystemInit();
    InitOled();
    InitKeys();
    InitSound();
    InitTimer();
    Main();
}

void _deb(){}