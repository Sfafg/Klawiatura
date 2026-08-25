// __CONFIG__ _BEGIN_ ../KeyFunction.h ExtraFunctions 
LAYER_SPECIAL, LAYER_0, LAYER_1, LAYER_2, ALT, TURNOFF, START_PAIRING, BEHAVIOUR_CYCLE
// __CONFIG__ _END_ 

// __CONFIG__ _BEGIN_ ../Keyboard.cpp Layout
// clang-format off
    // LEFT Keyboard
    {
        // L0
        {_5, _4, _3, _2, _1, T, R, E, W, Q, G, F, D, S, A, TAB, V, C, X, Z, LAYER_SPECIAL, ESC, SPACE, MOD_LSHIFT, MOD_LCTRL},
        // L0_
        {F5, F4, F3, F2, F1, AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN, ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS, TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL, LAYER_SPECIAL, LAYER_1, LAYER_2, ALT, MOD_RMETA},
        // L1
        {_5, _4, _3, _2, _1, R, E, W, Q, TAB, F, D, S, A, MOD_LSHIFT, V, C, X, Z, MOD_LCTRL, LAYER_SPECIAL, ESC, SPACE, G, T},
        // L1_
        {F5, F4, F3, F2, F1, AMPERSAND, RIGHT_CURLY_BRACE, LEFT_CURLY_BRACE, DOUBLE_QUOTE, PLUS_SIGN, ASTERISK, RIGHT_PARENTHESIS, LEFT_PARENTHESIS, APOSTROPHE, MINUS, TILDE, RIGHTBRACE, LEFTBRACE, UNDERSCORE, EQUAL, LAYER_SPECIAL, LAYER_0, LAYER_2, ALT, MOD_RMETA},
        // L2
        {TURNOFF, START_PAIRING, NONE, NONE, AGAIN, VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE, VOLUMEDOWN, MOUSE_RIGHT, MOUSE_B3, MOUSE_LEFT, NEXTSONG, MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG, LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL},
        // L2_
        {BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, LAYER_SPECIAL, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE},
    },
    // RIGHT Keyboard
    {
        // L0
        {_6, _7, _8, _9, _0, Y, U, I, O, P, H, J, K, L, SEMICOLON, B, N, M, COMMA, DOT, LAYER_SPECIAL, ENTER, BACKSPACE, ALT, MOD_RMETA},
        // L0_
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_1, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L1
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L1_
        {F6, F7, F8, F9, F10, VERTICAL_BAR, QUESTION_MARK, UP, F11, F12, SLASH, LEFT, DOWN, RIGHT, SEMICOLON, BACKSLASH, HOME, END, DELETE, DOT, LAYER_SPECIAL, LAYER_0, LAYER_2, MOD_LSHIFT, MOD_LCTRL},
        // L2
        {TURNOFF, START_PAIRING, NONE, NONE, AGAIN, VOLUMEUP, MOUSE_B1, MOUSE_UP, MOUSE_B2, PLAYPAUSE, VOLUMEDOWN, MOUSE_LEFT, MOUSE_B3, MOUSE_RIGHT, NEXTSONG, MUTE, SCROLL_DOWN, MOUSE_DOWN, SCROLL_UP, PREVIOUSSONG, LAYER_SPECIAL, LAYER_0, LAYER_1, MOD_LSHIFT, MOD_LCTRL},
        // L2_
        {BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, LAYER_SPECIAL, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE, BEHAVIOUR_CYCLE},
    },
// clang-format on
// __CONFIG__ _END_

// __CONFIG__ _BEGIN_ ../Keyboard.cpp Handling
      case KeyFunction::LAYER_SPECIAL:{
          if(false){}      else if(sticky){
        currentLayer = currentLayer / 2 * 2 + 1;
    }
       else if(clickHold){
        currentLayer = 0; isRightSide = IS_RIGHT_SIDE; 
    }
       else if(clicked){
        if (clickCounter == 2)Bluetooth::SetActiveDevice((Bluetooth::GetActiveDevice()+1) % Bluetooth::GetConnectedDeviceCount()); else if(clickCounter==3) isRightSide = !isRightSide; 
    }
       else if(pressed){
        currentLayer = currentLayer / 2 * 2 + 1;
    }
       else if(true){
        currentLayer = currentLayer / 2 * 2;
    }
        break;
    }      case KeyFunction::LAYER_0:{
          if(false){}      else if(pressed){
        currentLayer = 0;
    }
        break;
    }      case KeyFunction::LAYER_1:{
          if(false){}      else if(pressed){
        currentLayer = 2;
    }
        break;
    }      case KeyFunction::LAYER_2:{
          if(false){}      else if(pressed){
        currentLayer = 4;
    }
        break;
    }      case KeyFunction::ALT:{
          if(false){}      else if(clickHold){
        activeKeyFunctions[activeKeyFunctionCount++] = MOD_LALT;
    }
       else if(pressed){
        activeKeyFunctions[activeKeyFunctionCount++] = MOD_RALT;
    }
        break;
    }      case KeyFunction::TURNOFF:{
          if(false){}      else if(clicked){
        if(Bluetooth::IsOn()) Bluetooth::TurnOff(); else Bluetooth::TurnOn();
    }
        break;
    }      case KeyFunction::START_PAIRING:{
          if(false){}      else if(pressed){
        Bluetooth::Advertise();
    }
        break;
    }      case KeyFunction::BEHAVIOUR_CYCLE:{
          if(false){}      else if(clicked){
        keyBehaviourState.NextKeyBehaviour(i);
    }
        break;
    }
// __CONFIG__ _END_
