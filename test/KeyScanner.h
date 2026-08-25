
#include "Defines.h"

class KeyScanner {
    static const int stateMemoryCount = 1;
    static uint32_t lastPhysicalKeyState[stateMemoryCount];
    static uint32_t physicalKeyState;

  public:
    static void Init();
    static int Scan();
    static bool GetPhysicalKeyState(int id);
    static uint32_t GetPhysicalKeyState();

  private:
#ifdef RIGHT_SIDE
    static constexpr int columnPin[COLUMN_COUNT] = {6 + 32, 4 + 32, 11, 32, 24};
    static constexpr int rowPin[ROW_COUNT] = {22, 9, 10, 11 + 32, 13 + 32};
#else
    static constexpr int columnPin[COLUMN_COUNT] = {22, 20, 17, 8, 6};
    static constexpr int rowPin[ROW_COUNT] = {9, 4 + 32, 6 + 32, 11, 32};
#endif
};
