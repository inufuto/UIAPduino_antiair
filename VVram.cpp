#include <string.h>
#include "VVram.h"
#include "Chars.h"
#include "Sprite.h"
#include "Vram.h"
#include "Oled.h"
#include "Ufo.h"
#include "Sound.h"
#include "Block.h"

byte VVram[VVramWidth * VVramHeight];

ptr<byte> VVramPtr(byte x, byte y)
{
    return VVram + y * VVramWidth + x;
}

void DrawAll() 
{
    DrawBackground();
    DrawUfos();
    DrawSprites();
    VVramToVram();
}

void DrawBackground()
{
    const byte Ground_BlockMask = 0x03;
    const byte Ground_BombMask = 0x0c;

    memset(VVram, Char_Space, VVramWidth * (VVramHeight-2));
    auto pVVram = VVram + VVramWidth * (VVramHeight-2);
    auto pGround = Ground;
    repeat (VVramWidth) {
        byte c;
        auto b = *pGround++;
        c = b & Ground_BombMask;
        if (c != 0) {
            c = (c >> 2) - 1 + Char_BlockC;
            goto write;
        }
        c = b & Ground_BlockMask;
        if (c != 0) {
            c += Char_BlockA - 1;
            write:
            pVVram[0] = c;
            pVVram[VVramWidth] = c + 2;
        }
        else  {
            pVVram[0] = Char_Space;
            pVVram[VVramWidth] = Char_Space;
        }
        ++pVVram;
    }   
}