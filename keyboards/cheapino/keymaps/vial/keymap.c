#include QMK_KEYBOARD_H

enum layers {
    _BASE = 0, // QWERTY / ЙЦУКЕН
    _NAV,      // Vim-навигация, стрелки, переключение языка
    _SYM,      // Символы программирования ({}, [], (), ;, :, |, ~, `)
    _NUM       // Цифры и F-клавиши
};

// Home Row Mods (GACS: Gui, Alt, Ctrl, Shift)
// Левая рука
#define HM_A LGUI_T(KC_A) // Ф
#define HM_S LALT_T(KC_S) // Ы
#define HM_D LCTL_T(KC_D) // В
#define HM_F LSFT_T(KC_F) // А

// Правая рука
#define HM_J RSFT_T(KC_J) // О
#define HM_K RCTL_T(KC_K) // Л
#define HM_L LALT_T(KC_L) // Д
#define HM_SCLN RGUI_T(KC_SCLN) // Ж (в ЙЦУКЕН)

// Переключение слоев на больших пальцах (Thumb cluster)
#define TH_ESC LT(_NAV, KC_ESC)
#define TH_SPC LT(_SYM, KC_SPC)
#define TH_ENT LT(_NUM, KC_ENT)

// --- КОМБО-АККОРДЫ (для недостающих букв ЙЦУКЕН и Esc) ---
enum combos {
    CMB_ESC,
    CMB_RU_HA,   // Х (KC_LBRC) -> I + O
    CMB_RU_HARD, // Ъ (KC_RBRC) -> O + P
    CMB_RU_E,    // Э (KC_QUOT) -> K + L
    CMB_RU_YU,   // Ю (KC_DOT)  -> , + .
    CMB_RU_YO    // Ё (KC_GRV)  -> Q + W
};

const uint16_t PROGMEM cmb_esc[]     = {HM_J, HM_K, COMBO_END};       // J + K = Esc (удобно в Vim)
const uint16_t PROGMEM cmb_ru_ha[]   = {KC_I, KC_O, COMBO_END};       // Ш + Щ -> Х
const uint16_t PROGMEM cmb_ru_hard[] = {KC_O, KC_P, COMBO_END};       // Щ + З -> Ъ
const uint16_t PROGMEM cmb_ru_e[]    = {HM_K, HM_L, COMBO_END};       // Л + Д -> Э
const uint16_t PROGMEM cmb_ru_yu[]   = {KC_COMM, KC_DOT, COMBO_END};  // Б + Ю -> Ю (в QWERTY это '.' на коде KC_SLSH)
const uint16_t PROGMEM cmb_ru_yo[]   = {KC_Q, KC_W, COMBO_END};       // Й + Ц -> Ё

combo_t key_combos[] = {
    [CMB_ESC]     = COMBO(cmb_esc, KC_ESC),
    [CMB_RU_HA]   = COMBO(cmb_ru_ha, KC_LBRC),   // Код '[' = 'Х' в ЙЦУКЕН
    [CMB_RU_HARD] = COMBO(cmb_ru_hard, KC_RBRC), // Код ']' = 'Ъ' в ЙЦУКЕН
    [CMB_RU_E]    = COMBO(cmb_ru_e, KC_QUOT),    // Код ''' = 'Э' в ЙЦУКЕН
    [CMB_RU_YU]   = COMBO(cmb_ru_yu, KC_SLSH),   // Код '/' = '.' в ЙЦУКЕН (а 'Ю' висит на KC_DOT)
    [CMB_RU_YO]   = COMBO(cmb_ru_yo, KC_GRV),    // Код '`' = 'Ё' в ЙЦУКЕН
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* Слой 0: Базовый (QWERTY / ЙЦУКЕН)
     * В русской раскладке клавиши ',', '.' и '/' дают 'Б', 'Ю' и '.' соответственно.
     */
    [_BASE] = LAYOUT_split_3x5_3(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        HM_A,    HM_S,    HM_D,    HM_F,    KC_G,         KC_H,    HM_J,    HM_K,    HM_L,    HM_SCLN,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,         KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                          KC_TAB,  TH_ESC,  TH_SPC,       TH_ENT,  KC_BSPC, KC_DEL
    ),

    /* Слой 1: Навигация (Vim-стрелки + переключение раскладки) */
    [_NAV] = LAYOUT_split_3x5_3(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_INS,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,      KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      LGUI(KC_SPC), LCTL(KC_SPC), XXXXXXX, XXXXXXX, XXXXXXX,
                          _______, _______, _______,      _______, _______, _______
    ),

    /* Слой 2: Символы программирования (оптимизировано под C/Python/JS/Bash/Vim) */
    [_SYM] = LAYOUT_split_3x5_3(
        KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN,
        KC_GRV,  KC_TILD, KC_MINS, KC_EQL,  KC_PIPE,      KC_COLN, KC_LCBR, KC_RCBR, KC_LBRC, KC_RBRC,
        XXXXXXX, XXXXXXX, KC_UNDS, KC_PLUS, KC_BSLS,      KC_SCLN, KC_LT,   KC_GT,   KC_QUOT, KC_DQUO,
                          _______, _______, _______,      _______, _______, _______
    ),

    /* Слой 3: Цифры и F-клавиши */
    [_NUM] = LAYOUT_split_3x5_3(
        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
        KC_F11,  KC_F12,  XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                          _______, _______, _______,      _______, _______, _______
    )
};
