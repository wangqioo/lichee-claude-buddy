     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, drifting + fading
    11|static void doSleep(uint32_t t) {
    12|  static const char* const DRIFT_A[5] = { "            ", "   .----.   ", "  ( -    - )", "  |        |", "  ~`~``~`~  " };
    13|  static const char* const DRIFT_B[5] = { "            ", "   .----.   ", "  ( -    - )", "  |        |", "  `~`~~`~`  " };
    14|  static const char* const FADE[5]    = { "            ", "   . -- .   ", "  ( -    - )", "  .        .", "  . . . . . " };
    15|  static const char* const GONE[5]    = { "            ", "            ", "   .    .   ", "            ", "  . .  . .  " };
    16|  static const char* const RETURN[5]  = { "            ", "   .    .   ", "  ( -    - )", "  .        .", "  . `~`  .  " };
    17|  static const char* const SNORE[5]   = { "            ", "   .----.   ", "  ( z    z )", "  |   o    |", "  ~~`~~`~~  " };
    18|
    19|  const char* const* P[6] = { DRIFT_A, DRIFT_B, FADE, GONE, RETURN, SNORE };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1, 5,5, 0,1,0,1,
    22|    2,2, 3,3, 4,4, 0,1,
    23|    0,1,5,5, 2,3,4,0,1
    24|  };
    25|  static const int8_t Y_BOB[] = {
    26|    0,-1,0,-1,0,-1, 0,-1, -1,-2,-1,-2,
    27|    -2,-3, -3,-3, -2,-1, -1,0,
    28|    0,-1,0,-1, -1,-2,-1,0,-1
    29|  };
    30|  uint8_t beat = (t / 5) % sizeof(SEQ);
    31|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFFFF);
    32|
    33|  // Z particles drift up-right
    34|  int p1 = (t)     % 12;
    35|  int p2 = (t + 4) % 12;
    36|  int p3 = (t + 8) % 12;
    37|  buddySetColor(BUDDY_DIM);
    38|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 16 - p1 * 2);
    39|  buddyPrint("z");
    40|  buddySetColor(BUDDY_WHITE);
    41|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 12 - p2);
    42|  buddyPrint("Z");
    43|  buddySetColor(BUDDY_DIM);
    44|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 8 - p3 / 2);
    45|  buddyPrint("z");
    46|}
    47|
    48|// ─── IDLE ───  ~14s cycle, 10 micro-poses
    49|static void doIdle(uint32_t t) {
    50|  static const char* const HOVER[5]   = { "            ", "   .----.   ", "  ( o    o )", "  |   __   |", "  ~`~``~`~  " };
    51|  static const char* const LOOK_L[5]  = { "            ", "   .----.   ", "  (o    o  )", "  |   __   |", "  ~`~``~`~  " };
    52|  static const char* const LOOK_R[5]  = { "            ", "   .----.   ", "  (  o    o)", "  |   __   |", "  ~`~``~`~  " };
    53|  static const char* const LOOK_U[5]  = { "            ", "   .----.   ", "  ( ^    ^ )", "  |   __   |", "  ~`~``~`~  " };
    54|  static const char* const BLINK[5]   = { "            ", "   .----.   ", "  ( -    - )", "  |   __   |", "  ~`~``~`~  " };
    55|  static const char* const SMILE[5]   = { "            ", "   .----.   ", "  ( o    o )", "  |   uu   |", "  ~`~``~`~  " };
    56|  static const char* const WIGGLE[5]  = { "            ", "   .----.   ", "  ( o    o )", "  |   __   |", "  `~`~~`~`  " };
    57|  static const char* const WIGGLE2[5] = { "            ", "   .----.   ", "  ( o    o )", "  |   __   |", "  ~~`~~`~~  " };
    58|  static const char* const TRANS[5]   = { "            ", "   . -- .   ", "  . o    o .", "  .   __   .", "  . `~``~ . " };
    59|  static const char* const PHASE[5]   = { "            ", "   .----.   ", "  ( O    O )", "  |   oo   |", "  ~`~``~`~  " };
    60|
    61|  const char* const* P[10] = { HOVER, LOOK_L, LOOK_R, LOOK_U, BLINK, SMILE, WIGGLE, WIGGLE2, TRANS, PHASE };
    62|  static const uint8_t SEQ[] = {
    63|    0,0,6,7,0,1,0,2,
    64|    0,4,0,6,
    65|    5,5,0,0,
    66|    7,6,0,3,0,4,
    67|    8,8,0,0,
    68|    9,9,0,6,7,0
    69|  };
    70|  static const int8_t Y_BOB[] = {
    71|    0,-1,-1,0,-1,0,-1,0,
    72|    -1,0,-1,-1,
    73|    -1,0,-1,0,
    74|    0,-1,0,-1,0,-1,
    75|    -2,-1,-1,0,
    76|    -1,0,-1,0,-1,0
    77|  };
    78|  uint8_t beat = (t / 5) % sizeof(SEQ);
    79|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFFFF);
    80|}
    81|
    82|// ─── BUSY ───  ~10s cycle, 6 poses + boo ticker
    83|static void doBusy(uint32_t t) {
    84|  static const char* const WORK_A[5]  = { "            ", "   .----.   ", "  ( v    v )", "  |   --   |", " /~`~``~`~\\ " };
    85|  static const char* const WORK_B[5]  = { "            ", "   .----.   ", "  ( v    v )", "  |   __   |", " \\~`~``~`~/ " };
    86|  static const char* const THINK[5]   = { "      ?     ", "   .----.   ", "  ( ^    ^ )", "  |   ..   |", "  ~`~``~`~  " };
    87|  static const char* const CONJURE[5] = { "    * . *   ", "   .----.   ", "  ( O    O )", "  |   oo   |", "  ~`~``~`~  " };
    88|  static const char* const EUREKA[5]  = { "      !     ", "   .----.   ", "  ( O    O )", "  |   ^^   |", " /~`~``~`~\\ " };
    89|  static const char* const RELIEF[5]  = { "    ~ ~ ~   ", "   .----.   ", "  ( -    - )", "  |   __   |", "  `~`~~`~`  " };
    90|
    91|  const char* const* P[6] = { WORK_A, WORK_B, THINK, CONJURE, EUREKA, RELIEF };
    92|  static const uint8_t SEQ[] = {
    93|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    94|  };
    95|  uint8_t beat = (t / 5) % sizeof(SEQ);
    96|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF);
    97|
    98|  static const char* const DOTS[] = { "o  ", "oO ", "oOo", " Oo", "  o", "   " };
    99|  buddySetColor(BUDDY_CYAN);
   100|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
   101|  buddyPrint(DOTS[t % 6]);
   102|}
   103|
   104|// ─── ATTENTION ───  ~8s cycle, 6 poses + BOO! pulse
   105|static void doAttention(uint32_t t) {
   106|  static const char* const SPOOK[5]   = { "    ! !!    ", "   .----.   ", "  ( O    O )", "  |   OO   |", " /~`~``~`~\\ " };
   107|  static const char* const SCAN_L[5]  = { "    ! !!    ", "   .----.   ", "  (O      O)", "  |   O    |", "  ~`~``~`~  " };
   108|  static const char* const SCAN_R[5]  = { "    ! !!    ", "   .----.   ", "  ( O    O )", "  |    O   |", "  ~`~``~`~  " };
   109|  static const char* const SCAN_U[5]  = { "    ! !!    ", "   .----.   ", "  ( ^    ^ )", "  |   O    |", "  ~`~``~`~  " };
   110|  static const char* const TENSE[5]   = { "    ! !!    ", "  /.----.\\  ", "  ( O    O )", "  |   O    |", " /~`~``~`~\\ " };
   111|  static const char* const HUSH[5]    = { "    .  .    ", "   .----.   ", "  ( o    o )", "  |   .    |", "  ~`~``~`~  " };
   112|
   113|  const char* const* P[6] = { SPOOK, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   114|  static const uint8_t SEQ[] = {
   115|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   116|  };
   117|  uint8_t beat = (t / 5) % sizeof(SEQ);
   118|  uint8_t pose = SEQ[beat];
   119|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   120|  buddyPrintSprite(P[pose], 5, 0, 0xFFFF, xOff);
   121|
   122|  if ((t / 2) & 1) {
   123|    buddySetColor(BUDDY_YEL);
   124|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   125|    buddyPrint("!");
   126|  }
   127|  if ((t / 3) & 1) {
   128|    buddySetColor(BUDDY_YEL);
   129|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   130|    buddyPrint("!");
   131|  }
   132|}
   133|
   134|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain
   135|static void doCelebrate(uint32_t t) {
   136|  static const char* const CROUCH[5]  = { "            ", "   .----.   ", "  ( ^    ^ )", "  |   ww   |", " /~`~``~`~\\ " };
   137|  static const char* const JUMP[5]    = { "  \\(    )/  ", "   .----.   ", "  ( ^    ^ )", "  |   ww   |", "  ~`~``~`~  " };
   138|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "   .----.   ", "  ( ^    ^ )", "  |   WW   |", "  ~`~``~`~  " };
   139|  static const char* const SPIN_L[5]  = { "            ", "   .----.   ", "  ( <    < )", "  |   ww   |", "  ~`~``~`~/ " };
   140|  static const char* const SPIN_R[5]  = { "            ", "   .----.   ", "  ( >    > )", "  |   ww   |", " \\~`~``~`~  " };
   141|  static const char* const POSE[5]    = { "    \\__/    ", "   .----.   ", "  ( ^    ^ )", "  |   WW   |", "/~`~``~`~\\ " };
   142|
   143|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   144|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   145|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   146|  uint8_t beat = (t / 3) % sizeof(SEQ);
   147|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xFFFF);
   148|
   149|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   150|  for (int i = 0; i < 6; i++) {
   151|    int phase = (t * 2 + i * 11) % 22;
   152|    int x = BUDDY_X_CENTER - 36 + i * 14;
   153|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   154|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   155|    buddySetColor(cols[i % 5]);
   156|    buddySetCursor(x, y);
   157|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   158|  }
   159|}
   160|
   161|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   162|static void doDizzy(uint32_t t) {
   163|  static const char* const TILT_L[5]  = { "            ", "  .----.    ", " ( @    @ ) ", " |   ~~   | ", "  ~`~``~`~  " };
   164|  static const char* const TILT_R[5]  = { "            ", "    .----.  ", "  ( @    @ )", "   |   ~~   |", "  ~`~``~`~  " };
   165|  static const char* const WOOZY[5]   = { "            ", "   .----.   ", "  ( x    @ )", "  |   ~v   |", "  ~`~``~`~  " };
   166|  static const char* const WOOZY2[5]  = { "            ", "   .----.   ", "  ( @    x )", "  |   v~   |", "  ~`~``~`~  " };
   167|  static const char* const WOBBLE[5]  = { "            ", "   .----.   ", "  ( @    @ )", "  |   --   |", " /~_~``_~\\  " };
   168|
   169|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, WOBBLE };
   170|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   171|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   172|  uint8_t beat = (t / 4) % sizeof(SEQ);
   173|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF, X_SHIFT[beat]);
   174|
   175|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   176|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   177|  uint8_t p1 = t % 8;
   178|  uint8_t p2 = (t + 4) % 8;
   179|  buddySetColor(BUDDY_CYAN);
   180|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   181|  buddyPrint("*");
   182|  buddySetColor(BUDDY_YEL);
   183|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   184|  buddyPrint("*");
   185|}
   186|
   187|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   188|static void doHeart(uint32_t t) {
   189|  static const char* const DREAMY[5]  = { "            ", "   .----.   ", "  ( ^    ^ )", "  |   ww   |", "  ~`~``~`~  " };
   190|  static const char* const BLUSH[5]   = { "            ", "   .----.   ", "  (#^    ^#)", "  |   ww   |", "  ~`~``~`~  " };
   191|  static const char* const EYES_C[5]  = { "            ", "   .----.   ", "  ( <3  <3 )", "  |   ww   |", "  ~`~``~`~  " };
   192|  static const char* const TWIRL[5]   = { "            ", "   .----.   ", "  ( @    @ )", "  |   ww   |", " /~`~``~`~\\ " };
   193|  static const char* const SIGH[5]    = { "            ", "   .----.   ", "  ( -    - )", "  |   ^^   |", "  `~`~~`~`  " };
   194|
   195|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   196|  static const uint8_t SEQ[] = {
   197|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   198|  };
   199|  static const int8_t Y_BOB[] = { -1,-2,-1,-2, -1,-2,-1, -2,-1,-1, -2,-1,-1,-1, -2,-1,-2,-1, -2,-1 };
   200|  uint8_t beat = (t / 5) % sizeof(SEQ);
   201|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFFFF);
   202|
   203|  buddySetColor(BUDDY_HEART);
   204|  for (int i = 0; i < 5; i++) {
   205|    int phase = (t + i * 4) % 16;
   206|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   207|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   208|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   209|    buddySetCursor(x, y);
   210|    buddyPrint("v");
   211|  }
   212|}
   213|
   214|
   215|
   216|extern "C" void buddy_ghost_render(int cx, int yb, PersonaState st, uint8_t frame) {
   217|    uint32_t t = frame;
   218|    switch(st) {
   219|        case P_SLEEP:      doSleep(t); break;
   220|        case P_IDLE:       doIdle(t); break;
   221|        case P_BUSY:       doBusy(t); break;
   222|        case P_ATTENTION:  doAttention(t); break;
   223|        case P_CELEBRATE:  doCelebrate(t); break;
   224|        case P_DIZZY:      doDizzy(t); break;
   225|        case P_HEART:      doHeart(t); break;
   226|        default: break;
   227|    }
   228|}
   229|
