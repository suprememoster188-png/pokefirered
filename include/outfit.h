#ifndef GUARD_OUTFIT_H
#define GUARD_OUTFIT_H

bool8 Outfit_IsWorn(void);
bool8 Outfit_HasShirt(void);
const u16 *Outfit_GetFieldPalette(const u16 *original, bool8 isGirl, bool8 isReflection);
bool8 Outfit_LoadFrontPic(u16 trainerPic, u8 *dest);
void Outfit_PatchFrontPalette(u16 trainerPic, u16 offset);
const struct SpriteFrameImage *Outfit_GetBackPicTable(u16 backPic);
void Outfit_PatchBackPalette(u16 backPic, u16 offset);

#endif // GUARD_OUTFIT_H
