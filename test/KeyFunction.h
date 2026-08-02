#pragma once
#include "Bitmaps.h"
enum KeyFunction {
    NONE = 0x00,
    ERR_OVF = 0x01,
    A = 0x04,
    B = 0x05,
    C = 0x06,
    D = 0x07,
    E = 0x08,
    F = 0x09,
    G = 0x0a,
    H = 0x0b,
    I = 0x0c,
    J = 0x0d,
    K = 0x0e,
    L = 0x0f,
    M = 0x10,
    N = 0x11,
    O = 0x12,
    P = 0x13,
    Q = 0x14,
    R = 0x15,
    S = 0x16,
    T = 0x17,
    U = 0x18,
    V = 0x19,
    W = 0x1a,
    X = 0x1b,
    Y = 0x1c,
    Z = 0x1d,
    _1 = 0x1e,
    _2 = 0x1f,
    _3 = 0x20,
    _4 = 0x21,
    _5 = 0x22,
    _6 = 0x23,
    _7 = 0x24,
    _8 = 0x25,
    _9 = 0x26,
    _0 = 0x27,
    ENTER = 0x28,
    ESC = 0x29,
    BACKSPACE = 0x2a,
    TAB = 0x2b,
    SPACE = 0x2c,
    MINUS = 0x2d,
    EQUAL = 0x2e,
    LEFTBRACE = 0x2f,
    RIGHTBRACE = 0x30,
    BACKSLASH = 0x31,
    HASHTILDE = 0x32,
    SEMICOLON = 0x33,
    APOSTROPHE = 0x34,
    GRAVE = 0x35,
    COMMA = 0x36,
    DOT = 0x37,
    SLASH = 0x38,
    F1 = 0x3a,
    F2 = 0x3b,
    F3 = 0x3c,
    F4 = 0x3d,
    F5 = 0x3e,
    F6 = 0x3f,
    F7 = 0x40,
    F8 = 0x41,
    F9 = 0x42,
    F10 = 0x43,
    F11 = 0x44,
    F12 = 0x45,
    SYSRQ = 0x46,
    SCROLLLOCK = 0x47,
    PAUSE = 0x48,
    INSERT = 0x49,
    HOME = 0x4a,
    PAGEUP = 0x4b,
    DELETE = 0x4c,
    END = 0x4d,
    PAGEDOWN = 0x4e,
    RIGHT = 0x4f,
    LEFT = 0x50,
    DOWN = 0x51,
    UP = 0x52,
    NUMLOCK = 0x53,
    KPSLASH = 0x54,
    KPASTERISK = 0x55,
    KPMINUS = 0x56,
    KPPLUS = 0x57,
    KPENTER = 0x58,
    KP1 = 0x59,
    KP2 = 0x5a,
    KP3 = 0x5b,
    KP4 = 0x5c,
    KP5 = 0x5d,
    KP6 = 0x5e,
    KP7 = 0x5f,
    KP8 = 0x60,
    KP9 = 0x61,
    KP0 = 0x62,
    KPDOT = 0x63,
    KPEQUAL = 0x67,
    F13 = 0x68,
    F14 = 0x69,
    F15 = 0x6a,
    F16 = 0x6b,
    F17 = 0x6c,
    F18 = 0x6d,
    F19 = 0x6e,
    F20 = 0x6f,
    F21 = 0x70,
    F22 = 0x71,
    F23 = 0x72,
    F24 = 0x73,
    OPEN = 0x74,
    HELP = 0x75,
    PROPS = 0x76,
    FRONT = 0x77,
    UNDO = 0x7a,
    CUT = 0x7b,
    COPY = 0x7c,
    PASTE = 0x7d,
    FIND = 0x7e,
    KPCOMMA = 0x85,
    RO = 0x87,
    KATAKANAHIRAGANA = 0x88,
    YEN = 0x89,
    HENKAN = 0x8a,
    MUHENKAN = 0x8b,
    KPJPCOMMA = 0x8c,
    HANGEUL = 0x90,
    HANJA = 0x91,
    KATAKANA = 0x92,
    HIRAGANA = 0x93,
    ZENKAKUHANKAKU = 0x94,
    AGAIN = 0xB4,
    NEXTSONG = 0xB5,
    PREVIOUSSONG = 0xB6,
    PLAYPAUSE = 0xCD,
    MUTE = 0xE2,
    VOLUMEUP = 0xE9,
    VOLUMEDOWN = 0xEA,
    FIRST_CONSUMER = AGAIN,
    LAST_CONSUMER = VOLUMEDOWN,
    LAST_HID_MAPPED = LAST_CONSUMER,

    MOD_LCTRL = 0x01 + LAST_HID_MAPPED,
    MOD_LSHIFT = 0x02 + LAST_HID_MAPPED,
    MOD_LALT = 0x04 + LAST_HID_MAPPED,
    MOD_LMETA = 0x08 + LAST_HID_MAPPED,
    MOD_RCTRL = 0x10 + LAST_HID_MAPPED,
    MOD_RSHIFT = 0x20 + LAST_HID_MAPPED,
    MOD_RALT = 0x40 + LAST_HID_MAPPED,
    EXCLAMATION_MARK,
    AT_SIGN,
    HASH,
    DOLLAR_SIGN,
    PERCENT_SIGN,
    CARET,
    AMPERSAND,
    ASTERISK,
    LEFT_PARENTHESIS,
    RIGHT_PARENTHESIS,
    UNDERSCORE,
    PLUS_SIGN,
    LEFT_CURLY_BRACE,
    RIGHT_CURLY_BRACE,
    VERTICAL_BAR,
    COLON,
    DOUBLE_QUOTE,
    LESS_THAN,
    GREATER_THAN,
    QUESTION_MARK,
    TILDE,
    FIRST_SHIFT_CHAR = EXCLAMATION_MARK,
    LAST_SHIFT_CHAR = TILDE,
    TURNOFF,
    MENU,
    LAYER_SPECIAL,
    LAYER_0,
    LAYER_1,
    LAYER_2,
    LAYER_3,
    MOUSE_LEFT,
    MOUSE_RIGHT,
    MOUSE_UP,
    MOUSE_DOWN,
    MOUSE_B1,
    MOUSE_B2,
    MOUSE_B3,
    SCROLL_DOWN,
    SCROLL_UP,
    FIRST_MOUSE = MOUSE_LEFT,
    LAST_MOUSE = SCROLL_UP,
    MOD_RMETA = 0x80 + LAST_HID_MAPPED,
};

inline bool IsShiftedCharacter(KeyFunction key) {
    return KeyFunction::FIRST_SHIFT_CHAR <= key && key <= KeyFunction::LAST_SHIFT_CHAR;
}
inline bool IsMouseKey(KeyFunction key) { return KeyFunction::FIRST_MOUSE <= key && key <= KeyFunction::LAST_MOUSE; }
inline bool IsConsumerKey(KeyFunction key) {
    return KeyFunction::FIRST_CONSUMER <= key && key <= KeyFunction::LAST_CONSUMER;
}
inline KeyFunction GetShiftCharacterKey(KeyFunction key) {
    switch (key) {
    case KeyFunction::EXCLAMATION_MARK: return KeyFunction::_1;
    case KeyFunction::AT_SIGN: return KeyFunction::_2;
    case KeyFunction::HASH: return KeyFunction::_3;
    case KeyFunction::DOLLAR_SIGN: return KeyFunction::_4;
    case KeyFunction::PERCENT_SIGN: return KeyFunction::_5;
    case KeyFunction::CARET: return KeyFunction::_6;
    case KeyFunction::AMPERSAND: return KeyFunction::_7;
    case KeyFunction::ASTERISK: return KeyFunction::_8;
    case KeyFunction::LEFT_PARENTHESIS: return KeyFunction::_9;
    case KeyFunction::RIGHT_PARENTHESIS: return KeyFunction::_0;
    case KeyFunction::UNDERSCORE: return KeyFunction::MINUS;
    case KeyFunction::PLUS_SIGN: return KeyFunction::EQUAL;
    case KeyFunction::LEFT_CURLY_BRACE: return KeyFunction::LEFTBRACE;
    case KeyFunction::RIGHT_CURLY_BRACE: return KeyFunction::RIGHTBRACE;
    case KeyFunction::VERTICAL_BAR: return KeyFunction::BACKSLASH;
    case KeyFunction::COLON: return KeyFunction::SEMICOLON;
    case KeyFunction::DOUBLE_QUOTE: return KeyFunction::APOSTROPHE;
    case KeyFunction::LESS_THAN: return KeyFunction::COMMA;
    case KeyFunction::GREATER_THAN: return KeyFunction::DOT;
    case KeyFunction::QUESTION_MARK: return KeyFunction::SLASH;
    case KeyFunction::TILDE: return KeyFunction::GRAVE;
    default: return KeyFunction::NONE;
    }
}

inline bool IsHIDModifier(KeyFunction key) {
    switch (key) {
    case KeyFunction::MOD_LCTRL: return true;
    case KeyFunction::MOD_LSHIFT: return true;
    case KeyFunction::MOD_LALT: return true;
    case KeyFunction::MOD_LMETA: return true;
    case KeyFunction::MOD_RCTRL: return true;
    case KeyFunction::MOD_RSHIFT: return true;
    case KeyFunction::MOD_RALT: return true;
    case KeyFunction::MOD_RMETA: return true;
    default: return false;
    }
};

inline bool IsAltSpecial(KeyFunction key) {
    switch (key) {
    case KeyFunction::A: return true;
    case KeyFunction::E: return true;
    case KeyFunction::Z: return true;
    case KeyFunction::X: return true;
    case KeyFunction::C: return true;
    case KeyFunction::O: return true;
    case KeyFunction::N: return true;
    case KeyFunction::L: return true;
    default: return false;
    }
}

inline bool IsHIDMapped(KeyFunction key) { return key <= KeyFunction::LAST_HID_MAPPED; };
