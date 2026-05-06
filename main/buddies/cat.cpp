     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses (curled loaf, breathing, twitching tail)
    11|static void doSleep(uint32_t t) {
    12|  static const char* const LOAF[5]     = { "            ", "            ", "   .-..-.   ", "  ( -.- )   ", "  `------`~ " };
    13|  static const char* const BREATHE[5]  = { "            ", "            ", "   .-..-.   ", "  ( -.- )_  ", " `~------'~ " };
    14|  static const char* const CURL[5]     = { "            ", "            ", "   .-/\\.    ", "  (  ..  )) ", "  `~~~~~~`  " };
    15|  static const char* const CURL_TW[5]  = { "            ", "            ", "   .-/\\.    ", "  (  ..  )) ", "  `~~~~~~`~ " };
    16|  static const char* const PURR[5]     = { "            ", "            ", "   .-..-.   ", "  ( u.u )   ", " `~------'~ " };
    17|  static const char* const DREAM[5]    = { "            ", "            ", "   .-..-.   ", "  ( o.o )   ", "  `------`  " };
    18|
    19|  const char* const* P[6] = { LOAF, BREATHE, LOAF, PURR, CURL, CURL_TW };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,
    22|    3,3,0,1,
    23|    4,5,4,5,4,5,
    24|    2,2,
    25|    0,1,0,1,
    26|    5,5,4,4
    27|  };
    28|  uint8_t beat = (t / 5) % sizeof(SEQ);
    29|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC2A6);
    30|
    31|  // Z particles drift up-right (3 staggered streams)
    32|  int p1 = (t)     % 12;
    33|  int p2 = (t + 5) % 12;
    34|  int p3 = (t + 9) % 12;
    35|  buddySetColor(BUDDY_DIM);
    36|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 18 - p1 * 2);
    37|  buddyPrint("z");
    38|  buddySetColor(BUDDY_WHITE);
    39|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 14 - p2);
    40|  buddyPrint("Z");
    41|  buddySetColor(BUDDY_DIM);
    42|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 8 - p3 / 2);
    43|  buddyPrint("z");
    44|}
    45|
    46|// ─── IDLE ───  ~16s cycle, 10 poses (sassy micro-actions)
    47|static void doIdle(uint32_t t) {
    48|  static const char* const REST[5]    = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
    49|  static const char* const LOOK_L[5]  = { "            ", "   /\\_/\\    ", "  (o    o ) ", "  (  w   )  ", "  (\")_(\")   " };
    50|  static const char* const LOOK_R[5]  = { "            ", "   /\\_/\\    ", "  ( o    o) ", "  (  w   )  ", "  (\")_(\")   " };
    51|  static const char* const BLINK[5]   = { "            ", "   /\\_/\\    ", "  ( -   - ) ", "  (  w   )  ", "  (\")_(\")   " };
    52|  static const char* const SLOW_BL[5] = { "            ", "   /\\-/\\    ", "  ( _   _ ) ", "  (  w   )  ", "  (\")_(\")   " };
    53|  static const char* const EAR_L[5]   = { "            ", "   <\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
    54|  static const char* const EAR_R[5]   = { "            ", "   /\\_/>    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")   " };
    55|  static const char* const TAIL_L[5]  = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", "  (\")_(\")~  " };
    56|  static const char* const TAIL_R[5]  = { "            ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )  ", " ~(\")_(\")   " };
    57|  static const char* const GROOM[5]   = { "            ", "   /\\_/\\    ", "  ( ^   ^ ) ", "  (  P   )  ", "  (\")_(\")   " };
    58|
    59|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, BLINK, SLOW_BL, EAR_L, EAR_R, TAIL_L, TAIL_R, GROOM };
    60|  static const uint8_t SEQ[] = {
    61|    0,0,0,3,0,1,0,2,0,
    62|    7,8,7,8,7,
    63|    0,5,0,6,0,
    64|    4,4,0,
    65|    9,9,9,0,
    66|    0,3,0,
    67|    8,7,8,7,
    68|    0,0,4,0
    69|  };
    70|  uint8_t beat = (t / 5) % sizeof(SEQ);
    71|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC2A6);
    72|}
    73|
    74|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker (knocking-things-off-table energy)
    75|static void doBusy(uint32_t t) {
    76|  static const char* const PAW_UP[5]  = { "      .     ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )/ ", "  (\")_(\")   " };
    77|  static const char* const PAW_TAP[5] = { "    .       ", "   /\\_/\\    ", "  ( o   o ) ", "  (  w   )_ ", "  (\")_(\")   " };
    78|  static const char* const STARE[5]   = { "            ", "   /\\_/\\    ", "  ( O   O ) ", "  (  w   )  ", "  (\")_(\")   " };
    79|  static const char* const NUDGE[5]   = { "    o       ", "   /\\_/\\    ", "  ( o   o ) ", "  ( -w   )  ", "  (\")_(\")   " };
    80|  static const char* const SHOVE[5]   = { "  o         ", "   /\\_/\\    ", "  ( o   o ) ", "  (-w    )  ", "  (\")_(\")   " };
    81|  static const char* const SMUG[5]    = { "            ", "   /\\_/\\    ", "  ( -   - ) ", "  (  w   )  ", "  (\")_(\")   " };
    82|
    83|  const char* const* P[6] = { PAW_UP, PAW_TAP, STARE, NUDGE, SHOVE, SMUG };
    84|  static const uint8_t SEQ[] = {
    85|    2,2,2, 0,1,0,1, 3,4,3,4, 5,5, 2,2, 0,1,0,1, 5,2
    86|  };
    87|  uint8_t beat = (t / 5) % sizeof(SEQ);
    88|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC2A6);
    89|
    90|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    91|  buddySetColor(BUDDY_WHITE);
    92|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    93|  buddyPrint(DOTS[t % 6]);
    94|}
    95|
    96|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse (ears up, dilated pupils)
    97|static void doAttention(uint32_t t) {
    98|  static const char* const ALERT[5]   = { "            ", "   /^_^\\    ", "  ( O   O ) ", "  (  v   )  ", "  (\")_(\")   " };
    99|  static const char* const SCAN_L[5]  = { "            ", "   /^_^\\    ", "  (O    O ) ", "  (  v   )  ", "  (\")_(\")   " };
   100|  static const char* const SCAN_R[5]  = { "            ", "   /^_^\\    ", "  ( O    O) ", "  (  v   )  ", "  (\")_(\")   " };
   101|  static const char* const SCAN_U[5]  = { "            ", "   /^_^\\    ", "  ( ^   ^ ) ", "  (  v   )  ", "  (\")_(\")   " };
   102|  static const char* const CROUCH[5]  = { "            ", "   /^_^\\    ", " /( O   O )\\", " (   v    ) ", " /(\")_(\")\\  " };
   103|  static const char* const HISS[5]    = { "            ", "   /^_^\\    ", "  ( O   O ) ", "  (  >   )  ", "  (\")_(\")   " };
   104|
   105|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, CROUCH, HISS };
   106|  static const uint8_t SEQ[] = {
   107|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   108|  };
   109|  uint8_t beat = (t / 5) % sizeof(SEQ);
   110|  uint8_t pose = SEQ[beat];
   111|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   112|  buddyPrintSprite(P[pose], 5, 0, 0xC2A6, xOff);
   113|
   114|  if ((t / 2) & 1) {
   115|    buddySetColor(BUDDY_YEL);
   116|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   117|    buddyPrint("!");
   118|  }
   119|  if ((t / 3) & 1) {
   120|    buddySetColor(BUDDY_YEL);
   121|    buddySetCursor(BUDDY_X_CENTER + 4, BUDDY_Y_OVERLAY + 4);
   122|    buddyPrint("!");
   123|  }
   124|}
   125|
   126|// ─── CELEBRATE ───  ~5s cycle, 6 poses + confetti rain (zoomies)
   127|static void doCelebrate(uint32_t t) {
   128|  static const char* const CROUCH[5]  = { "            ", "   /\\_/\\    ", "  ( ^   ^ ) ", "  (  W   )  ", " /(\")_(\")\\  " };
   129|  static const char* const JUMP[5]    = { "  \\^   ^/   ", "    /\\_/\\   ", "  ( ^   ^ ) ", "  (  W   )  ", "  (\")_(\")   " };
   130|  static const char* const PEAK[5]    = { "  \\^   ^/   ", "    /\\_/\\   ", "  ( * * * ) ", "  (  W   )  ", "  (\")_(\")~  " };
   131|  static const char* const SPIN_L[5]  = { "            ", "   /\\_/\\    ", "  ( <   < ) ", "  (  W   ) /", " ~(\")_(\")   " };
   132|  static const char* const SPIN_R[5]  = { "            ", "   /\\_/\\    ", "  ( >   > ) ", " \\(  W   )  ", "  (\")_(\")~  " };
   133|  static const char* const POSE[5]    = { "    \\o/     ", "   /\\_/\\    ", "  ( ^   ^ ) ", " /(  W   )\\ ", "  (\")_(\")   " };
   134|
   135|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   136|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   137|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   138|  uint8_t beat = (t / 3) % sizeof(SEQ);
   139|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xC2A6);
   140|
   141|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   142|  for (int i = 0; i < 6; i++) {
   143|    int phase = (t * 2 + i * 11) % 22;
   144|    int x = BUDDY_X_CENTER - 36 + i * 14;
   145|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   146|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   147|    buddySetColor(cols[i % 5]);
   148|    buddySetCursor(x, y);
   149|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : ".");
   150|  }
   151|}
   152|
   153|// ─── DIZZY ───  ~6s cycle, 5 poses + orbiting stars (chasing own tail)
   154|static void doDizzy(uint32_t t) {
   155|  static const char* const TILT_L[5]  = { "            ", "  /\\_/\\     ", " ( @   @ )  ", " (   ~~  )  ", " (\")_(\")    " };
   156|  static const char* const TILT_R[5]  = { "            ", "    /\\_/\\   ", "  ( @   @ ) ", "  (  ~~  )  ", "    (\")_(\") " };
   157|  static const char* const WOOZY[5]   = { "            ", "   /\\_/\\    ", "  ( x   @ ) ", "  (  v   )  ", "  (\")_(\")~  " };
   158|  static const char* const WOOZY2[5]  = { "            ", "   /\\_/\\    ", "  ( @   x ) ", "  (  v   )  ", " ~(\")_(\")   " };
   159|  static const char* const SPLAT[5]   = { "            ", "   /\\_/\\    ", "  ( @   @ ) ", "  (  -   )  ", " /(\")_(\")\\~ " };
   160|
   161|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, SPLAT };
   162|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   163|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   164|  uint8_t beat = (t / 4) % sizeof(SEQ);
   165|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC2A6, X_SHIFT[beat]);
   166|
   167|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   168|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   169|  uint8_t p1 = t % 8;
   170|  uint8_t p2 = (t + 4) % 8;
   171|  buddySetColor(BUDDY_CYAN);
   172|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   173|  buddyPrint("*");
   174|  buddySetColor(BUDDY_YEL);
   175|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   176|  buddyPrint("*");
   177|}
   178|
   179|// ─── HEART ───  ~10s cycle, 5 poses + rising hearts (smitten purr-monster)
   180|static void doHeart(uint32_t t) {
   181|  static const char* const DREAMY[5]  = { "            ", "   /\\_/\\    ", "  ( ^   ^ ) ", "  (  u   )  ", "  (\")_(\")~  " };
   182|  static const char* const BLUSH[5]   = { "            ", "   /\\_/\\    ", "  (#^   ^#) ", "  (  u   )  ", "  (\")_(\")   " };
   183|  static const char* const HEART_E[5] = { "            ", "   /\\_/\\    ", "  ( <3 <3 ) ", "  (  u   )  ", "  (\")_(\")~  " };
   184|  static const char* const PURR[5]    = { "            ", "   /\\-/\\    ", "  ( ~   ~ ) ", "  (  u   )  ", " ~(\")_(\")~  " };
   185|  static const char* const HEAD_T[5]  = { "            ", "   /\\_/\\    ", "  ( ^   - ) ", "  (  u   )  ", "  (\")_(\")   " };
   186|
   187|  const char* const* P[5] = { DREAMY, BLUSH, HEART_E, PURR, HEAD_T };
   188|  static const uint8_t SEQ[] = {
   189|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   190|  };
   191|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   192|  uint8_t beat = (t / 5) % sizeof(SEQ);
   193|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xC2A6);
   194|
   195|  buddySetColor(BUDDY_HEART);
   196|  for (int i = 0; i < 5; i++) {
   197|    int phase = (t + i * 4) % 16;
   198|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   199|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   200|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   201|    buddySetCursor(x, y);
   202|    buddyPrint("v");
   203|  }
   204|}
   205|
   206|
   212|
   213|extern "C" void buddy_cat_render(int cx, int yb, PersonaState st, uint8_t frame) {
   214|    uint32_t t = frame;
   215|    switch(st) {
   216|        case P_SLEEP:      doSleep(t); break;
   217|        case P_IDLE:       doIdle(t); break;
   218|        case P_BUSY:       doBusy(t); break;
   219|        case P_ATTENTION:  doAttention(t); break;
   220|        case P_CELEBRATE:  doCelebrate(t); break;
   221|        case P_DIZZY:      doDizzy(t); break;
   222|        case P_HEART:      doHeart(t); break;
   223|        default: break;
   224|    }
   225|}
   226|
