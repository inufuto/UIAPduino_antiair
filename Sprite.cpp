#include "Sprite.h"
#include "Chars.h"
#include "VVram.h"
#include "Vram.h"

constexpr byte InvalidPattern = 0xff;
struct Sprite {
    byte x, y;
    byte pattern;
};
Sprite Sprites[Sprite_End];

void HideAllSprites()
{
    for (auto p = Sprites; p < Sprites + Sprite_End; ++p) {
        p->pattern = InvalidPattern;
    }
}


void ShowSprite(ptr<Movable> pMovable, byte pattern)
{
    ptr<Sprite> p;
    p = Sprites + pMovable->sprite;
    p->x = pMovable->x;
    p->y = pMovable->y;
    p->pattern = pattern;
}


void HideSprite(byte index) 
{
    ptr<Sprite> p;
    p = Sprites + index;
    p->pattern = InvalidPattern;
}


void DrawSprites()
{
    for (auto p = Sprites; p < Sprites + Sprite_End; ++p) {
        if (p->pattern != InvalidPattern) {
            auto x = p->x;
            auto y = p->y;
            auto pVVram = VVramPtr(x, y);
            auto c = p->pattern;
            repeat (2) {
                if (y < VVramHeight) {
                    repeat (2) {
                        if (x < VVramWidth) {
                            *pVVram = c;
                        }
                        ++pVVram;
                        ++c;
                        ++x;
                    }
                    x -= 2;
                    pVVram -= 2;
                }
                else {
                    c += 2;
                }
                pVVram += VVramWidth;
                ++y;
            }
        }
    }
}
