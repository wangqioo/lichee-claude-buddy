     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCK[5]    = { "            ", "   .-..-.   ", "  ( -  - )  ", "  (  __  )  ", "   `----'   " };
    13|  static const char* const PUFF[5]    = { "    .--.    ", "   /-..-\\   ", "  ( -  - )  ", "  (  __  )  ", "   `----'   " };
    14|  static const char* const DEEP[5]    = { "    .--.    ", "   /-..-\\   ", "  ( _  _ )  ", "  (  ZZ  )  ", "   `----'   " };
    15|  static const char* const HEAD_L[5]  = { "            ", "   .-..-.   ", " ( -  -  )  ", "  (  __  )  ", "   `----'   " };
    16|  static const char* const HEAD_R[5]  = { "            ", "   .-..-.   ", "  (  - - -) ", "  (  __  )  ", "   `----'   " };
    17|  static const char* const HOOT[5]    = { "      hoo   ", "   .-..-.   ", "  ( -  - )  ", "  (  oo  )  ", "   `----'   " };
    18|
    19|  const char* const* P[6] = { TUCK, PUFF, DEEP, HEAD_L, HEAD_R, HOOT };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,2,2,
    22|    1,0,1,0,
    23|    3,3,0,4,4,0,
    24|    1,2,2,1,
    25|    0,5,0,0
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x8430);
    29|
    30|  // Z particles drift up-right (slow, sleepy)
    31|  int p1 = (t)     % 12;
    32|  int p2 = (t + 5) % 12;
    33|  int p3 = (t + 9) % 12;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 20 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 16 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 12 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", "   /\\  /\\   ", "  ((O)(O))  ", "  (  ><  )  ", "   `----'   " };
    48|  static const char* const BLINK[5]   = { "            ", "   /\\  /\\   ", "  ((-)(-))  ", "  (  ><  )  ", "   `----'   " };
    49|  static const char* const LOOK_L[5]  = { "            ", "   /\\  /\\   ", "  ((O)(O))  ", " (  ><   )  ", "   `----'   " };
    50|  static const char* const LOOK_R[5]  = { "            ", "   /\\  /\\   ", "  ((O)(O))  ", "  (   >< ) ", "   `----'   " };
    51|  static const char* const HEAD_L[5]  = { "            ", "  /\\  /\\    ", " ((O)(O))   ", "  (  ><  )  ", "   `----'   " };
    52|  static const char* const HEAD_R[5]  = { "            ", "    /\\  /\\  ", "   ((O)(O)) ", "  (  ><  )  ", "   `----'   " };
    53|  static const char* const WINK[5]    = { "            ", "   /\\  /\\   ", "  ((O)(-))  ", "  (  ><  )  ", "   `----'   " };
    54|  static const char* const PREEN[5]   = { "            ", "   /\\  /\\   ", "  ((o)(o))  ", "  (  v<  )  ", "   `----'   " };
    55|  static const char* const PUFF[5]    = { "            ", "  /^\\  /^\\  ", " (((O)(O))) ", " (  ><  )   ", "  `------'  " };
    56|  static const char* const HOOT[5]    = { "      hoo   ", "   /\\  /\\   ", "  ((O)(O))  ", "  (  oo  )  ", "   `----'   " };
    57|
    58|  const char* const* P[10] = { REST, BLINK, LOOK_L, LOOK_R, HEAD_L, HEAD_R, WINK, PREEN, PUFF, HOOT };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,0,1,0,0,
    61|    2,2,0,3,3,0,
    62|    1,0,
    63|    4,4,0,5,5,0,
    64|    6,0,
    65|    7,7,0,
    66|    8,8,0,
    67|    9,9,0,0
    68|  };
    69|  uint8_t beat = (t / 5) % sizeof(SEQ);
    70|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x8430);
    71|}
    72|
    73|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker
    74|static void doBusy(uint32_t t) {
    75|  static const char* const SCROLL[5]  = { "    [___]   ", "   /\\  /\\   ", "  ((v)(v))  ", "  (  --  )  ", "   `----'   " };
    76|  static const char* const PECK_A[5]  = { "    [___]   ", "   /\\  /\\   ", "  ((v)(v))  ", "  (  >>  )  ", "   `----'   " };
    77|  static const char* const PECK_B[5]  = { "    [___]   ", "   /\\  /\\   ", "  ((v)(v))  ", "  (  <<  )  ", "   `----'   " };
    78|  static const char* const PONDER[5]  = { "      ?     ", "   /\\  /\\   ", "  ((^)(^))  ", "  (  ..  )  ", "   `----'   " };
    79|  static const char* const EUREKA[5]  = { "      *     ", "   /\\  /\\   ", "  ((O)(O))  ", "  (  ^^  )  ", "  /`----'\\  " };
    80|  static const char* const SCROLL2[5] = { "   [____]   ", "  /\\   /\\   ", " ((v) (v))  ", "  (  --  )  ", "   `----'   " };
    81|
    82|  const char* const* P[6] = { SCROLL, PECK_A, PECK_B, PONDER, EUREKA, SCROLL2 };
    83|  static const uint8_t SEQ[] = {
    84|    0,1,0,2,0,1,0,2, 3,3, 0,1,0,2, 5,5,0,1, 4,4, 0,2,0,1,3
    85|  };
    86|  uint8_t beat = (t / 5) % sizeof(SEQ);
    87|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x8430);
    88|
    89|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    90|  buddySetColor(BUDDY_CYAN);
    91|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    92|  buddyPrint(DOTS[t % 6]);
    93|}
    94|
    95|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
    96|static void doAttention(uint32_t t) {
    97|  static const char* const ALERT[5]   = { "            ", "  /^\\  /^\\  ", " ((O))((O)) ", " (   ><   ) ", "  `------'  " };
    98|  static const char* const SCAN_L[5]  = { "            ", "  /^\\  /^\\  ", "((O))((O))  ", " (   ><   ) ", "  `------'  " };
    99|  static const char* const SCAN_R[5]  = { "            ", "  /^\\  /^\\  ", "  ((O))((O))", " (   ><   ) ", "  `------'  " };
   100|  static const char* const HEAD_T[5]  = { "            ", " //^\\\\//^\\\\ ", " ((O))((O)) ", " (   ><   ) ", "  `------'  " };
   101|  static const char* const TENSE[5]   = { "            ", " /^^\\/^^\\   ", "((O))((O))  ", "((   ><   ))", " /`------'\\ " };
   102|  static const char* const GLARE[5]   = { "            ", "  /^\\  /^\\  ", " ((-))((-)) ", " (   ><   ) ", "  `------'  " };
   103|
   104|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, HEAD_T, TENSE, GLARE };
   105|  static const uint8_t SEQ[] = {
   106|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   107|  };
   108|  uint8_t beat = (t / 5) % sizeof(SEQ);
   109|  uint8_t pose = SEQ[beat];
   110|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   111|  buddyPrintSprite(P[pose], 5, 0, 0x8430, xOff);
   112|
   113|  if ((t / 2) & 1) {
   114|    buddySetColor(BUDDY_YEL);
   115|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   116|    buddyPrint("!");
   117|  }
   118|  if ((t / 3) & 1) {
   119|    buddySetColor(BUDDY_YEL);
   120|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   121|    buddyPrint("!");
   122|  }
   123|}
   124|
   125|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain
   126|static void doCelebrate(uint32_t t) {
   127|  static const char* const CROUCH[5]  = { "            ", "   /\\  /\\   ", "  ((^)(^))  ", "  (  ww  )  ", "  /`----'\\  " };
   128|  static const char* const FLAP_U[5]  = { "  </    \\>  ", "   /\\  /\\   ", "  ((^)(^))  ", "  (  ww  )  ", "   `----'   " };
   129|  static const char* const FLAP_D[5]  = { "            ", " \\_/\\  /\\_/ ", "  ((^)(^))  ", "  (  WW  )  ", "   `----'   " };
   130|  static const char* const SPIN_L[5]  = { "            ", " </\\  /\\    ", "((<)(<))    ", "  (  ww  )  ", "   `----'   " };
   131|  static const char* const SPIN_R[5]  = { "            ", "    /\\  /\\> ", "    ((>)(>))", "  (  ww  )  ", "   `----'   " };
   132|  static const char* const POSE[5]    = { "    \\__/    ", "  </\\  /\\>  ", " ((^)(^))   ", " /(  WW  )\\ ", "   `----'   " };
   133|
   134|  const char* const* P[6] = { CROUCH, FLAP_U, FLAP_D, SPIN_L, SPIN_R, POSE };
   135|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   136|  static const int8_t Y_SHIFT[] = { 0,-4,-7,-4,0, 0,0,0,0, 0,-4,-7,-4,0, 0,0 };
   137|  uint8_t beat = (t / 3) % sizeof(SEQ);
   138|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0x8430);
   139|
   140|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   141|  for (int i = 0; i < 6; i++) {
   142|    int phase = (t * 2 + i * 11) % 22;
   143|    int x = BUDDY_X_CENTER - 36 + i * 14;
   144|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   145|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   146|    buddySetColor(cols[i % 5]);
   147|    buddySetCursor(x, y);
   148|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   149|  }
   150|}
   151|
   152|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   153|static void doDizzy(uint32_t t) {
   154|  static const char* const TILT_L[5]  = { "            ", "  /\\  /\\    ", " ((@)(@))   ", "  (  ~~  )  ", "   `----'   " };
   155|  static const char* const TILT_R[5]  = { "            ", "    /\\  /\\  ", "   ((@)(@)) ", "  (  ~~  )  ", "   `----'   " };
   156|  static const char* const WOOZY[5]   = { "            ", "   /\\  /\\   ", "  ((x)(@))  ", "  (  ~v  )  ", "   `----'   " };
   157|  static const char* const WOOZY2[5]  = { "            ", "   /\\  /\\   ", "  ((@)(x))  ", "  (  v~  )  ", "   `----'   " };
   158|  static const char* const SPIN360[5] = { "            ", "   \\/  \\/   ", "  ((@)(@))  ", "  (  --  )  ", "  /`-_--'\\  " };
   159|
   160|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, SPIN360 };
   161|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   162|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   163|  uint8_t beat = (t / 4) % sizeof(SEQ);
   164|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x8430, X_SHIFT[beat]);
   165|
   166|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   167|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   168|  uint8_t p1 = t % 8;
   169|  uint8_t p2 = (t + 4) % 8;
   170|  buddySetColor(BUDDY_CYAN);
   171|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   172|  buddyPrint("*");
   173|  buddySetColor(BUDDY_YEL);
   174|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   175|  buddyPrint("*");
   176|}
   177|
   178|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   179|static void doHeart(uint32_t t) {
   180|  static const char* const DREAMY[5]  = { "            ", "   /\\  /\\   ", "  ((^)(^))  ", "  (  ww  )  ", "   `----'   " };
   181|  static const char* const BLUSH[5]   = { "            ", "   /\\  /\\   ", " #((^)(^))# ", "  (  ww  )  ", "   `----'   " };
   182|  static const char* const HEART_E[5] = { "            ", "   /\\  /\\   ", "  ((<3)(<3))", "  (  ww  )  ", "   `----'   " };
   183|  static const char* const TWIRL[5]   = { "            ", "   /\\  /\\   ", "  ((@)(@))  ", "  (  ww  )  ", "  /`----'\\  " };
   184|  static const char* const SIGH[5]    = { "      hoo   ", "   /\\  /\\   ", "  ((-)(-))  ", "  (  vv  )  ", "   `----'   " };
   185|
   186|  const char* const* P[5] = { DREAMY, BLUSH, HEART_E, TWIRL, SIGH };
   187|  static const uint8_t SEQ[] = {
   188|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   189|  };
   190|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   191|  uint8_t beat = (t / 5) % sizeof(SEQ);
   192|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0x8430);
   193|
   194|  buddySetColor(BUDDY_HEART);
   195|  for (int i = 0; i < 5; i++) {
   196|    int phase = (t + i * 4) % 16;
   197|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   198|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   199|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   200|    buddySetCursor(x, y);
   201|    buddyPrint("v");
   202|  }
   203|}
   204|
   205|
   211|
   212|extern "C" void buddy_owl_render(int cx, int yb, PersonaState st, uint8_t frame) {
   213|    uint32_t t = frame;
   214|    switch(st) {
   215|        case P_SLEEP:      doSleep(t); break;
   216|        case P_IDLE:       doIdle(t); break;
   217|        case P_BUSY:       doBusy(t); break;
   218|        case P_ATTENTION:  doAttention(t); break;
   219|        case P_CELEBRATE:  doCelebrate(t); break;
   220|        case P_DIZZY:      doDizzy(t); break;
   221|        case P_HEART:      doHeart(t); break;
   222|        default: break;
   223|    }
   224|}
   225|
