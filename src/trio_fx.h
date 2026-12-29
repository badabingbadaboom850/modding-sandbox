// A single bounded animation callback owns this pool until it hands control
// back to Cmd_end. No battler offsets, screen registers or BG palettes change.
#include "trig.h"
#include "constants/songs.h"
#include "constants/rgb.h"

enum { FX_GLINT, FX_DUST, FX_RING, FX_CUT, FX_RAY, FX_MOON, FX_HEART, FX_CROWN, FX_SHIELD, FX_PAW, FX_EYE };
#include "trio_fx_tiles.h"

enum { TRIO_FLOOF = 18, TRIO_POM, TRIO_FIRST_CAST };
enum { TRIO_TAG = 0x76D1, TRIO_POOL = 20 };
enum { LULLABY, RAMPART, ORBIT, SIPHON, BINDING, LEAP, DASH, COMET, CLAWS, FRENZY, NOVA, RETORT, GAZE, CORONATION, BEAM, ROYAL, ASCENSION };
struct TrioCue
{
    u8 style, emblem, frames;
    u16 startSE, hitSE;
};

#define CUE(move, style, icon, duration, start, hit) \
    [MOVE_##move - MOVE_BLANKEY_TIME] = {style, FX_##icon, duration, SE_M_##start, SE_M_##hit}
static const struct TrioCue sTrioCues[] =
{
    CUE(BLANKEY_TIME, LULLABY, MOON, 68, MOONLIGHT, HEAL_BELL),
    CUE(GOOD_GIRL_GUARD, RAMPART, SHIELD, 52, HARDEN, BARRIER),
    CUE(PENNY_PATIENCE, ORBIT, SHIELD, 60, BARRIER, HARDEN),
    CUE(TINY_NIBBLES, SIPHON, HEART, 60, BITE, CHARM),
    CUE(LONG_GAME, BINDING, PAW, 62, SWIFT, SAND_TOMB),
    CUE(SAFE_WITH_YOU, LULLABY, HEART, 62, CHARM, MOONLIGHT),
    CUE(COCOA_POUNCE, LEAP, PAW, 51, GUST, COMET_PUNCH),
    CUE(BACKYARD_BLITZ, DASH, PAW, 34, DOUBLE_TEAM, WING_ATTACK),
    CUE(MIDNIGHT_ZOOM, COMET, MOON, 48, FAINT_ATTACK, SWIFT),
    CUE(CLAW_ENFORCEMENT, CLAWS, CUT, 46, CUT, SCRATCH),
    CUE(COCOA_CHAOS, ORBIT, MOON, 55, DOUBLE_TEAM, COSMIC_POWER),
    CUE(ABSOLUTELY_FERAL, FRENZY, PAW, 70, SCREECH, CUT),
    CUE(POM_TANTRUM, NOVA, PAW, 56, EMBER, EXPLOSION),
    CUE(EXCUSE_YOU, RETORT, EYE, 46, HARDEN, DOUBLE_SLAP),
    CUE(SIDE_EYE, GAZE, EYE, 50, PSYBEAM2, FAINT_ATTACK),
    CUE(MAIN_CHARACTER, CORONATION, CROWN, 66, CHARM, COSMIC_POWER),
    CUE(LAST_WORD, BEAM, GLINT, 36, SWIFT, PSYBEAM),
    CUE(DRAMA_QUEEN, ROYAL, CROWN, 78, COSMIC_POWER, TRI_ATTACK),
    [TRIO_FLOOF] = {FRENZY, FX_GLINT, 54, SE_M_GUST, SE_M_COMET_PUNCH}, // Floof Fury
    [TRIO_POM] = {ASCENSION, FX_PAW, 82, SE_M_MOONLIGHT, SE_M_HYPER_BEAM2}, // Pom Supremacy
    // Short tell before the boss's normal attack script, in species order below.
    [TRIO_FIRST_CAST] = {ORBIT, FX_SHIELD, 22, SE_M_HARDEN, 0},
    {ORBIT, FX_MOON, 22, SE_M_DOUBLE_TEAM, 0},
    {ORBIT, FX_EYE, 22, SE_M_PSYBEAM2, 0},
    {ORBIT, FX_PAW, 22, SE_M_EMBER, 0},
    {ORBIT, FX_HEART, 22, SE_M_CHARM, 0},
    {ORBIT, FX_CROWN, 26, SE_M_SWIFT, 0},
};
#undef CUE

static const u16 sTrioColors[][16] =
{
    {0, RGB(16,5,5), RGB(31,11,4), RGB(31,23,9), RGB(31,31,31), RGB(29,14,3), RGB(31,29,15)},
    {0, RGB(7,3,19), RGB(13,8,31), RGB(15,25,31), RGB(31,31,31), RGB(9,14,31), RGB(7,31,31)},
    {0, RGB(15,1,11), RGB(31,4,16), RGB(31,17,28), RGB(31,31,31), RGB(28,11,2), RGB(31,27,9)},
};
static const struct OamData sTrioOam = {.size = 1}; // 16x16
static const struct SpriteTemplate sTrioTemplate =
{
    .tileTag = TRIO_TAG, .paletteTag = TRIO_TAG, .oam = &sTrioOam,
    .anims = gDummySpriteAnimTable, .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};
static EWRAM_DATA struct
{
    u8 ids[TRIO_POOL], count, frame, cue, used;
    s16 x, y, tx, ty;
} sTrioFx = {0};

static void TrioStamp(u32 tile, s32 x, s32 y, bool32 mirror)
{
    struct Sprite *sprite;
    if (sTrioFx.used >= sTrioFx.count || x < -7 || x > 247 || y < -7 || y > 119)
        return;
    sprite = &gSprites[sTrioFx.ids[sTrioFx.used++]];
    sprite->invisible = FALSE;
    sprite->x = x;
    sprite->y = y;
    sprite->oam.tileNum = sprite->sheetTileStart + tile * 4;
    sprite->oam.matrixNum = mirror ? 8 : 0; // Non-affine OBJ horizontal flip
}

static void TrioHalo(s32 x, s32 y, s32 radius, s32 angle, s32 height, u32 icon, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        u8 a = angle + i * 256 / count;
        TrioStamp(i % 3 == 0 ? icon : (i & 1 ? FX_DUST : FX_GLINT),
                  x + Cos(a, radius), y + Sin(a, height), FALSE);
    }
}

static void TrioFinish(void)
{
    while (sTrioFx.count)
        DestroySprite(&gSprites[sTrioFx.ids[--sTrioFx.count]]);
    FreeSpriteTilesByTag(TRIO_TAG);
    FreeSpritePaletteByTag(TRIO_TAG);
}

static void TrioFrame(void)
{
    const struct TrioCue *cue = &sTrioCues[sTrioFx.cue];
    s32 x = sTrioFx.x, y = sTrioFx.y, tx = sTrioFx.tx, ty = sTrioFx.ty;
    s32 t = sTrioFx.frame++, n = cue->frames, hit = n - 20, age = t - hit;
    s32 icon = cue->emblem, dx = tx - x, dy = ty - y, dir = x < 120 ? 1 : -1;
    s32 i, j, k, a, r;

    if (t >= n)
    {
        TrioFinish();
        if (sTrioFx.cue >= TRIO_FIRST_CAST)
        {
            gAnimScriptCallback = RunAnimScriptCommand;
            return;
        }
        gAnimScriptCallback = Cmd_end;
        Cmd_end();
        return;
    }
    sTrioFx.used = 0;
    if (t == 0)
        PlaySE12WithPanning(cue->startSE, BattleAnimAdjustPanning(-48));
    if (age == 0 && cue->hitSE)
        PlaySE12WithPanning(cue->hitSE, BattleAnimAdjustPanning(tx == x ? -48 : 48));

    if (sTrioFx.cue >= TRIO_FIRST_CAST)
    {
        r = 46 - t * 34 / n;
        TrioHalo(x, y, r, t * 6, r / 2, icon, 12);
        TrioHalo(x, y, r / 2, -t * 6, r, FX_GLINT, 6);
        TrioStamp(icon, x, y - 24, FALSE);
    }
    else switch (cue->style)
    {
    case ASCENSION:
        for (i = 0; i < 3; i++)
        {
            k = (t + i * 14) % 42;
            if (k <= t)
                TrioHalo(x, y + 22 - k, 34 - k / 3, t * 5 + i * 32, 8, icon, 6);
        }
        TrioStamp(FX_CROWN, x, y - (t < 30 ? t : 30), FALSE);
        break;
    case LULLABY:
        // Tuck in under a moon, or draw three hearts close together.
        for (i = 0; i < 15; i++)
        {
            k = (t + i * 13) % 40;
            if (k <= t && k < n - t + 6)
                TrioStamp(i % 4 ? FX_DUST : FX_HEART, x + (i * 23 % 70) - 35 + Sin(k * 6, 6),
                          y + (icon == FX_MOON ? k - 36 : 22 - k), FALSE);
        }
        for (i = -1; i <= 1; i++)
            TrioStamp(i && icon == FX_MOON ? FX_GLINT : icon, x + i * (age < 0 ? 18 : 18 - age / 2),
                      y - 28 + i * i * 6 + Sin((t * 5) & 255, 3), FALSE);
        break;
    case RAMPART:
        for (i = -2; i <= 2; i++)
        {
            k = t - i * i * 3;
            if (k < 0) continue;
            r = k < 16 ? 16 - k : 0;
            TrioStamp(icon, x + dir * (33 - i * i * 2 - r), y + i * 13, FALSE);
            TrioStamp(FX_GLINT, x + dir * (45 - i * i * 2), y + i * 13 + Sin((t * 7 + i * 25) & 255, 4), FALSE);
        }
        if (age >= 0) TrioHalo(x, y, 30 + age, age * 3, 16 + age, FX_SHIELD, 9);
        break;
    case ORBIT:
    case CORONATION:
        r = age < 0 ? 46 - t * 23 / hit : 23 + age;
        a = t * (icon == FX_MOON ? 10 : 4);
        TrioHalo(x, y + 7, r, a, 12, icon == FX_CROWN ? FX_HEART : icon, 9);
        TrioHalo(x, y - 4, r - 8, -a, r - 7, FX_GLINT, 8);
        if (cue->style == CORONATION)
            TrioStamp(FX_CROWN, x, y - 27 - (age < 0 ? -age / 2 : 0), FALSE);
        break;
    case SIPHON:
    case BINDING:
        if (cue->style == BINDING)
        {
            for (i = 0; i < 3; i++)
                if (t > i * 7)
                    TrioHalo(tx, ty + 12 - i * 12, 46 - 22 * t / n, t * 6 + i * 20, 7, icon, 6);
        }
        else
        {
            if (t < 22) TrioHalo(tx, ty, 28 - t, t * 4, 27 - t, FX_PAW, 9);
            for (i = 0; i < 10; i++)
            {
                k = t - 9 - i * 2;
                if (k >= 0 && k <= 30)
                    TrioStamp(i % 3 ? FX_DUST : icon, tx - dx * k / 30, ty - dy * k / 30 - Sin(k * 4, 18), FALSE);
            }
            if (age >= 0) TrioHalo(x, y, age * 2, t, age, icon, 9);
        }
        break;
    case CLAWS:
    case FRENZY:
        k = t * (cue->style == FRENZY ? 4 : 2) / hit;
        if (age < 0)
        {
            r = (t * (cue->style == FRENZY ? 4 : 2) % hit) * 64 / hit;
            if (r < 5 && t > 0) PlaySE(SE_M_SCRATCH);
            for (i = -1; i <= 1; i++)
                for (j = 0; j < 5; j++)
                {
                    a = r - j * 14;
                    if (a >= 0)
                        TrioStamp(icon == FX_GLINT ? icon : FX_CUT, tx + (k & 1 ? 1 : -1) * (a - 32) + i * 9,
                                  ty - 28 + a, k & 1);
                }
        }
        break;
    default:
        // Wind-up, flight and impact. Royal attacks weave three streams.
        k = hit > 20 ? hit - 20 : 0;
        if (t < k)
        {
            r = 42 - 29 * t / k;
            TrioHalo(x, y, r, t * 5, r * 2 / 3, icon, 12);
            TrioStamp(icon, x, y - 27, FALSE);
            if (cue->style == ROYAL)
                TrioHalo(x, y, 35, -t * 3, 18, FX_CROWN, 7);
        }
        else if (age < 0)
        {
            if (cue->style == GAZE || cue->style == RETORT)
                TrioStamp(FX_EYE, x + dir * 22, y - 9, FALSE);
            for (i = 0; i < (cue->style == ROYAL ? 10 : 16); i++)
            {
                s32 px, py;
                a = (t - k) * 256 / (hit - k);
                if (cue->style == BEAM || cue->style == GAZE || cue->style == ROYAL)
                    a = i * a / (cue->style == ROYAL ? 9 : 15);
                else
                    a -= i * 10;
                if (a < 0) break;
                px = x + dx * a / 256;
                py = y + dy * a / 256;
                if (cue->style == LEAP || cue->style == COMET)
                    py -= Sin(a / 2, cue->style == LEAP ? 31 : 18);
                if (cue->style == NOVA || cue->style == COMET)
                    py += Sin((i * 23 + t * 8) & 255, 9);
                if (cue->style == ROYAL)
                {
                    r = Sin((i * 20 + t * 8) & 255, 13);
                    TrioStamp(i % 4 ? FX_GLINT : icon, px, py + r, FALSE);
                    TrioStamp(FX_DUST, px, py - r, FALSE);
                    continue;
                }
                TrioStamp(i % 5 == 0 ? icon : (cue->style == DASH || cue->style == BEAM ? FX_RAY : FX_GLINT), px, py, FALSE);
            }
        }
        break;
    }
    if (age >= 0 && cue->style >= LEAP && cue->style != CORONATION && cue->style != ASCENSION)
    {
        TrioHalo(tx, ty, 8 + age * 3, age * 3, 7 + age * 2, icon, 12);
        if (age < 12)
            TrioHalo(tx, ty, 4 + age * 2, -age * 4, 4 + age * 2, FX_RING, 7);
        if (age < 15) TrioStamp(icon, tx, ty, FALSE);
    }
    for (i = sTrioFx.used; i < sTrioFx.count; i++)
        gSprites[sTrioFx.ids[i]].invisible = TRUE;
}

static void TryTrioAnimation(u32 move)
{
    static const struct SpriteSheet sheet = {sTrioTiles, sizeof(sTrioTiles), TRIO_TAG};
    u32 index, id, freeSlots = 0;
    u32 target = gBattleAnimTarget;
    u32 family;
    if (IsContest() || gBattleAnimAttacker >= MAX_BATTLERS_COUNT)
        return;
    // Reuse each girl's ceremonial wind-up before the terrain transition.
    if (move == MOVE_CROWN_COURT) index = TRIO_FIRST_CAST + 5;
    else if (move == MOVE_DAWN_KEEP) index = TRIO_FIRST_CAST;
    else if (move == MOVE_NINTH_SKY) index = TRIO_FIRST_CAST + 1;
    else if (move == MOVE_FLOOF_FURY) index = TRIO_FLOOF;
    else if (move == MOVE_MEGA_RIKO) index = TRIO_POM;
    else if (move >= MOVE_BLANKEY_TIME && move <= MOVE_DRAMA_QUEEN) index = move - MOVE_BLANKEY_TIME;
    else
    {
        // Keep common moves untouched outside these particular Spirit casts.
        switch (gAnimBattlerSpecies[gBattleAnimAttacker])
        {
        case SPECIES_PENNY_SPIRIT:
            if (move != MOVE_IRON_HEAD && move != MOVE_PLAY_ROUGH) return;
            index = TRIO_FIRST_CAST;
            break;
        case SPECIES_BIJUU_SPIRIT:
            if (move != MOVE_SHADOW_BALL && move != MOVE_PSYBEAM) return;
            index = TRIO_FIRST_CAST + 1;
            break;
        case SPECIES_RIKO_ASPECT_MIND:
            if (move != MOVE_PSYCHIC && move != MOVE_DAZZLING_GLEAM) return;
            index = TRIO_FIRST_CAST + 2;
            break;
        case SPECIES_RIKO_ASPECT_BODY:
            if (move != MOVE_BODY_SLAM && move != MOVE_CRUNCH) return;
            index = TRIO_FIRST_CAST + 3;
            break;
        case SPECIES_RIKO_ASPECT_SOUL:
            if (move != MOVE_DRAINING_KISS && move != MOVE_SWIFT) return;
            index = TRIO_FIRST_CAST + 4;
            break;
        case SPECIES_RIKO_SPIRIT:
            if (move != MOVE_MOONBLAST && move != MOVE_DARK_PULSE) return;
            index = TRIO_FIRST_CAST + 5;
            break;
        default:
            return;
        }
    }
    if (!IsBattlerSpriteVisible(gBattleAnimAttacker)
        || GetSpriteTileStartByTag(TRIO_TAG) != TAG_NONE || IndexOfSpritePaletteTag(TRIO_TAG) != 0xFF)
        return;
    if (sTrioCues[index].style <= ORBIT || move == MOVE_MAIN_CHARACTER || move == MOVE_MEGA_RIKO)
        target = gBattleAnimAttacker;
    if (target >= MAX_BATTLERS_COUNT || !IsBattlerSpriteVisible(target))
        return;
    for (id = 0; id < MAX_SPRITES; id++)
        freeSlots += !gSprites[id].inUse;
    if (freeSlots < 16 || IndexOfSpritePaletteTag(TAG_NONE) == 0xFF)
        return;
    LoadSpriteSheet(&sheet);
    if (GetSpriteTileStartByTag(TRIO_TAG) == TAG_NONE)
        return;
    family = index < 6 ? 0 : index < 12 ? 1 : 2;
    if (index >= TRIO_FIRST_CAST)
        family = min(index - TRIO_FIRST_CAST, 2u);
    if (LoadSpritePaletteWithTag(sTrioColors[family], TRIO_TAG) == 0xFF)
    {
        FreeSpriteTilesByTag(TRIO_TAG);
        return;
    }

    sTrioFx.count = 0;
    while (sTrioFx.count < TRIO_POOL && sTrioFx.count + 6u < freeSlots)
    {
        id = CreateSpriteUnchecked(&sTrioTemplate, 0, 0, 0);
        if (id >= MAX_SPRITES) break;
        gSprites[id].invisible = TRUE;
        gSprites[id].animPaused = TRUE;
        gSprites[id].animBeginning = FALSE;
        sTrioFx.ids[sTrioFx.count++] = id;
    }
    if (!sTrioFx.count)
    {
        TrioFinish();
        return;
    }
    sTrioFx.cue = index;
    sTrioFx.frame = 0;
    sTrioFx.x = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_X_2);
    sTrioFx.y = GetBattlerSpriteCoord(gBattleAnimAttacker, BATTLER_COORD_Y_PIC_OFFSET);
    sTrioFx.tx = GetBattlerSpriteCoord(target, BATTLER_COORD_X_2);
    sTrioFx.ty = GetBattlerSpriteCoord(target, BATTLER_COORD_Y_PIC_OFFSET);
    gAnimScriptCallback = TrioFrame;
}
