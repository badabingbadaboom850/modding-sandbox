#ifndef GUARD_TRIO_FORM_ITEMS_H
#define GUARD_TRIO_FORM_ITEMS_H

#include "constants/items.h"

// Every personal transformation/reversion item is reusable; ordinary stones are consumed.
static inline bool32 IsReusableTrioFormItem(u16 item)
{
    switch (item)
    {
    case ITEM_RIKOS_WAND:
    case ITEM_BLUE_BRUSH:
    case ITEM_BIJUUS_FISH_TOY:
    case ITEM_BIJUUS_CAT_NIP:
    case ITEM_DADS_KEYS:
    case ITEM_PIECE_OF_CHICKEN:
    case ITEM_GREEN_PEPPER:
    case ITEM_EEL_SUSHI:
    case ITEM_TOXIC_MOUSE:
    case ITEM_FROZEN_FISH:
    case ITEM_MOUSE_TOY:
    case ITEM_DOG_BOWL:
    case ITEM_FETCHING_STICK:
        return TRUE;
    default:
        return FALSE;
    }
}

#endif // GUARD_TRIO_FORM_ITEMS_H
