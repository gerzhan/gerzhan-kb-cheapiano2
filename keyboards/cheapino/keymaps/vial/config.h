#pragma once

#define VIAL_KEYBOARD_UID {0x79, 0xED, 0x40, 0xBB, 0x09, 0x8B, 0xC1, 0x9E}
// Unlock combo is two inner thumb keys.
#define VIAL_UNLOCK_COMBO_ROWS { 6, 2 }
#define VIAL_UNLOCK_COMBO_COLS { 11, 5 }

#define DYNAMIC_KEYMAP_LAYER_COUNT 10




// Тайминги для комфортных Home Row Mods без ложных срабатываний при быстрой печати
#undef TAPPING_TERM
#define TAPPING_TERM 200
#define QUICK_TAP_TERM 120
#define PERMISSIVE_HOLD

// Настройка комбо-аккордов (для русских букв Х, Ъ, Ж, Э, Б, Ю и Esc)
#define COMBO_TERM 45
#define COMBO_ONLY_FROM_LAYER 0
