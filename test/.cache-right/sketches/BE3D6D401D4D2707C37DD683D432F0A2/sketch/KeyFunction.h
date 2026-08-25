#line 1 "/home/slawek/dev/Klawiatura/test/KeyFunction.h"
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
    // __CONFIG__ REPLACE ExtraFunctions
LAYER_SPECIAL, LAYER_0, LAYER_1, LAYER_2, ALT, TURNOFF, START_PAIRING, TOGGLE_CONNECTION_ACTIVE_1, TOGGLE_CONNECTION_ACTIVE_2
    // __CONFIG__ REPLACE_END
};

inline const char *KeyFunctionName(KeyFunction f) {
    switch (f) {
    case KeyFunction::NONE: return "NONE";
    case KeyFunction::ERR_OVF: return "ERR_OVF";
    case KeyFunction::A: return "A";
    case KeyFunction::B: return "B";
    case KeyFunction::C: return "C";
    case KeyFunction::D: return "D";
    case KeyFunction::E: return "E";
    case KeyFunction::F: return "F";
    case KeyFunction::G: return "G";
    case KeyFunction::H: return "H";
    case KeyFunction::I: return "I";
    case KeyFunction::J: return "J";
    case KeyFunction::K: return "K";
    case KeyFunction::L: return "L";
    case KeyFunction::M: return "M";
    case KeyFunction::N: return "N";
    case KeyFunction::O: return "O";
    case KeyFunction::P: return "P";
    case KeyFunction::Q: return "Q";
    case KeyFunction::R: return "R";
    case KeyFunction::S: return "S";
    case KeyFunction::T: return "T";
    case KeyFunction::U: return "U";
    case KeyFunction::V: return "V";
    case KeyFunction::W: return "W";
    case KeyFunction::X: return "X";
    case KeyFunction::Y: return "Y";
    case KeyFunction::Z: return "Z";
    case KeyFunction::_1: return "_1";
    case KeyFunction::_2: return "_2";
    case KeyFunction::_3: return "_3";
    case KeyFunction::_4: return "_4";
    case KeyFunction::_5: return "_5";
    case KeyFunction::_6: return "_6";
    case KeyFunction::_7: return "_7";
    case KeyFunction::_8: return "_8";
    case KeyFunction::_9: return "_9";
    case KeyFunction::_0: return "_0";
    case KeyFunction::ENTER: return "ENTER";
    case KeyFunction::ESC: return "ESC";
    case KeyFunction::BACKSPACE: return "BACKSPACE";
    case KeyFunction::TAB: return "TAB";
    case KeyFunction::SPACE: return "SPACE";
    case KeyFunction::MINUS: return "MINUS";
    case KeyFunction::EQUAL: return "EQUAL";
    case KeyFunction::LEFTBRACE: return "LEFTBRACE";
    case KeyFunction::RIGHTBRACE: return "RIGHTBRACE";
    case KeyFunction::BACKSLASH: return "BACKSLASH";
    case KeyFunction::HASHTILDE: return "HASHTILDE";
    case KeyFunction::SEMICOLON: return "SEMICOLON";
    case KeyFunction::APOSTROPHE: return "APOSTROPHE";
    case KeyFunction::GRAVE: return "GRAVE";
    case KeyFunction::COMMA: return "COMMA";
    case KeyFunction::DOT: return "DOT";
    case KeyFunction::SLASH: return "SLASH";
    case KeyFunction::F1: return "F1";
    case KeyFunction::F2: return "F2";
    case KeyFunction::F3: return "F3";
    case KeyFunction::F4: return "F4";
    case KeyFunction::F5: return "F5";
    case KeyFunction::F6: return "F6";
    case KeyFunction::F7: return "F7";
    case KeyFunction::F8: return "F8";
    case KeyFunction::F9: return "F9";
    case KeyFunction::F10: return "F10";
    case KeyFunction::F11: return "F11";
    case KeyFunction::F12: return "F12";
    case KeyFunction::SYSRQ: return "SYSRQ";
    case KeyFunction::SCROLLLOCK: return "SCROLLLOCK";
    case KeyFunction::PAUSE: return "PAUSE";
    case KeyFunction::INSERT: return "INSERT";
    case KeyFunction::HOME: return "HOME";
    case KeyFunction::PAGEUP: return "PAGEUP";
    case KeyFunction::DELETE: return "DELETE";
    case KeyFunction::END: return "END";
    case KeyFunction::PAGEDOWN: return "PAGEDOWN";
    case KeyFunction::RIGHT: return "RIGHT";
    case KeyFunction::LEFT: return "LEFT";
    case KeyFunction::DOWN: return "DOWN";
    case KeyFunction::UP: return "UP";
    case KeyFunction::NUMLOCK: return "NUMLOCK";
    case KeyFunction::KPSLASH: return "KPSLASH";
    case KeyFunction::KPASTERISK: return "KPASTERISK";
    case KeyFunction::KPMINUS: return "KPMINUS";
    case KeyFunction::KPPLUS: return "KPPLUS";
    case KeyFunction::KPENTER: return "KPENTER";
    case KeyFunction::KP1: return "KP1";
    case KeyFunction::KP2: return "KP2";
    case KeyFunction::KP3: return "KP3";
    case KeyFunction::KP4: return "KP4";
    case KeyFunction::KP5: return "KP5";
    case KeyFunction::KP6: return "KP6";
    case KeyFunction::KP7: return "KP7";
    case KeyFunction::KP8: return "KP8";
    case KeyFunction::KP9: return "KP9";
    case KeyFunction::KP0: return "KP0";
    case KeyFunction::KPDOT: return "KPDOT";
    case KeyFunction::KPEQUAL: return "KPEQUAL";
    case KeyFunction::F13: return "F13";
    case KeyFunction::F14: return "F14";
    case KeyFunction::F15: return "F15";
    case KeyFunction::F16: return "F16";
    case KeyFunction::F17: return "F17";
    case KeyFunction::F18: return "F18";
    case KeyFunction::F19: return "F19";
    case KeyFunction::F20: return "F20";
    case KeyFunction::F21: return "F21";
    case KeyFunction::F22: return "F22";
    case KeyFunction::F23: return "F23";
    case KeyFunction::F24: return "F24";
    case KeyFunction::OPEN: return "OPEN";
    case KeyFunction::HELP: return "HELP";
    case KeyFunction::PROPS: return "PROPS";
    case KeyFunction::FRONT: return "FRONT";
    case KeyFunction::UNDO: return "UNDO";
    case KeyFunction::CUT: return "CUT";
    case KeyFunction::COPY: return "COPY";
    case KeyFunction::PASTE: return "PASTE";
    case KeyFunction::FIND: return "FIND";
    case KeyFunction::KPCOMMA: return "KPCOMMA";
    case KeyFunction::RO: return "RO";
    case KeyFunction::KATAKANAHIRAGANA: return "KATAKANAHIRAGANA";
    case KeyFunction::YEN: return "YEN";
    case KeyFunction::HENKAN: return "HENKAN";
    case KeyFunction::MUHENKAN: return "MUHENKAN";
    case KeyFunction::KPJPCOMMA: return "KPJPCOMMA";
    case KeyFunction::HANGEUL: return "HANGEUL";
    case KeyFunction::HANJA: return "HANJA";
    case KeyFunction::KATAKANA: return "KATAKANA";
    case KeyFunction::HIRAGANA: return "HIRAGANA";
    case KeyFunction::ZENKAKUHANKAKU: return "ZENKAKUHANKAKU";
    case KeyFunction::AGAIN: return "AGAIN";
    case KeyFunction::NEXTSONG: return "NEXTSONG";
    case KeyFunction::PREVIOUSSONG: return "PREVIOUSSONG";
    case KeyFunction::PLAYPAUSE: return "PLAYPAUSE";
    case KeyFunction::MUTE: return "MUTE";
    case KeyFunction::VOLUMEUP: return "VOLUMEUP";
    case KeyFunction::VOLUMEDOWN: return "VOLUMEDOWN";
    case KeyFunction::MOD_LCTRL: return "MOD_LCTRL";
    case KeyFunction::MOD_LSHIFT: return "MOD_LSHIFT";
    case KeyFunction::MOD_LALT: return "MOD_LALT";
    case KeyFunction::MOD_LMETA: return "MOD_LMETA";
    case KeyFunction::MOD_RCTRL: return "MOD_RCTRL";
    case KeyFunction::MOD_RSHIFT: return "MOD_RSHIFT";
    case KeyFunction::MOD_RALT: return "MOD_RALT";
    case KeyFunction::EXCLAMATION_MARK: return "EXCLAMATION_MARK";
    case KeyFunction::AT_SIGN: return "AT_SIGN";
    case KeyFunction::HASH: return "HASH";
    case KeyFunction::DOLLAR_SIGN: return "DOLLAR_SIGN";
    case KeyFunction::PERCENT_SIGN: return "PERCENT_SIGN";
    case KeyFunction::CARET: return "CARET";
    case KeyFunction::AMPERSAND: return "AMPERSAND";
    case KeyFunction::ASTERISK: return "ASTERISK";
    case KeyFunction::LEFT_PARENTHESIS: return "LEFT_PARENTHESIS";
    case KeyFunction::RIGHT_PARENTHESIS: return "RIGHT_PARENTHESIS";
    case KeyFunction::UNDERSCORE: return "UNDERSCORE";
    case KeyFunction::PLUS_SIGN: return "PLUS_SIGN";
    case KeyFunction::LEFT_CURLY_BRACE: return "LEFT_CURLY_BRACE";
    case KeyFunction::RIGHT_CURLY_BRACE: return "RIGHT_CURLY_BRACE";
    case KeyFunction::VERTICAL_BAR: return "VERTICAL_BAR";
    case KeyFunction::COLON: return "COLON";
    case KeyFunction::DOUBLE_QUOTE: return "DOUBLE_QUOTE";
    case KeyFunction::LESS_THAN: return "LESS_THAN";
    case KeyFunction::GREATER_THAN: return "GREATER_THAN";
    case KeyFunction::QUESTION_MARK: return "QUESTION_MARK";
    case KeyFunction::TILDE: return "TILDE";
    case KeyFunction::MOUSE_LEFT: return "MOUSE_LEFT";
    case KeyFunction::MOUSE_RIGHT: return "MOUSE_RIGHT";
    case KeyFunction::MOUSE_UP: return "MOUSE_UP";
    case KeyFunction::MOUSE_DOWN: return "MOUSE_DOWN";
    case KeyFunction::MOUSE_B1: return "MOUSE_B1";
    case KeyFunction::MOUSE_B2: return "MOUSE_B2";
    case KeyFunction::MOUSE_B3: return "MOUSE_B3";
    case KeyFunction::SCROLL_DOWN: return "SCROLL_DOWN";
    case KeyFunction::SCROLL_UP: return "SCROLL_UP";
    case KeyFunction::MOD_RMETA: return "MOD_RMETA";
    case KeyFunction::LAYER_SPECIAL: return "LAYER_SPECIAL";
    case KeyFunction::LAYER_0: return "LAYER_0";
    case KeyFunction::LAYER_1: return "LAYER_1";
    case KeyFunction::LAYER_2: return "LAYER_2";
    case KeyFunction::ALT: return "ALT";
    case KeyFunction::TURNOFF: return "TURNOFF";
    };
    return "";
}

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

inline bool IsHIDMapped(KeyFunction key) { return key <= KeyFunction::LAST_HID_MAPPED; };
