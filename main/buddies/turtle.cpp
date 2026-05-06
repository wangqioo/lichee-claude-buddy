     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses (turtle retracts into shell)
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCKED[5]   = { "            ", "   _,--._   ", "  /      \\  ", " /[______]\\ ", "  ``    ``  " };
    13|  static const char* const PEEK[5]     = { "            ", "   _,--._   ", "  (-_    -) ", " /[______]\\ ", "  ``    ``  " };
    14|  static const char* const SNORE_A[5]  = { "            ", "   _,--._   ", "  ( -    -) ", " /[__zz__]\\ ", "  ``    ``  " };
    15|  static const char* const SNORE_B[5]  = { "            ", "   _,--._   ", "  ( -    -) ", " /[__ZZ__]\\ ", "  ``    ``  " };
    16|  static const char* const CURL[5]     = { "            ", "            ", "   _,--._   ", "  ( ____  ) ", " /[______]\\ " };
    17|  static const char* const DREAM[5]    = { "            ", "   _,--._   ", "  ( o    o) ", " /[__~~__]\\ ", "  ``    ``  " };
    18|
    19|  const char* const* P[6] = { TUCKED, PEEK, SNORE_A, SNORE_B, CURL, DREAM };
    20|  static const uint8_t SEQ[] = {
    21|    0,0,0,0, 1,0,
    22|    2,3,2,3, 2,3,2,3,
    23|    0,0, 4,4,4,
    24|    2,3,2,3,
    25|    1,5,1,0
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07E0);
    29|
    30|  // Z particles drift up-right from shell
    31|  int p1 = (t)     % 12;
    32|  int p2 = (t + 5) % 12;
    33|  int p3 = (t + 9) % 12;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 16 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 24 + p2 / 2, BUDDY_Y_OVERLAY + 12 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 8 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses (slow & steady micro-actions)
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", "   _,--._   ", "  ( o    o) ", " /[______]\\ ", "  ``    ``  " };
    48|  static const char* const LOOK_L[5]  = { "            ", "   _,--._   ", "  (o     o) ", " /[______]\\ ", "  ``    ``  " };
    49|  static const char* const LOOK_R[5]  = { "            ", "   _,--._   ", "  ( o     o)", " /[______]\\ ", "  ``    ``  " };
    50|  static const char* const BLINK[5]   = { "            ", "   _,--._   ", "  ( -    -) ", " /[______]\\ ", "  ``    ``  " };
    51|  static const char* const PEEK_L[5]  = { "            ", "   _,--._   ", " <( o    o) ", " /[______]\\ ", "  ``    ``  " };
    52|  static const char* const PEEK_R[5]  = { "            ", "   _,--._   ", "  ( o    o)>", " /[______]\\ ", "  ``    ``  " };
    53|  static const char* const CHEW[5]    = { "            ", "   _,--._   ", "  ( o    o) ", " /[______]\\ ", "  `'    `'  " };
    54|  static const char* const STEP_A[5]  = { "            ", "   _,--._   ", "  ( o    o) ", " /[______]\\ ", "  ,'    ``  " };
    55|  static const char* const STEP_B[5]  = { "            ", "   _,--._   ", "  ( o    o) ", " /[______]\\ ", "  ``    ',  " };
    56|  static const char* const STRETCH[5] = { "            ", "   _,--._   ", " _( o    o)_", "/-[______]-\\", "  ``    ``  " };
    57|
    58|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, BLINK, PEEK_L, PEEK_R, CHEW, STEP_A, STEP_B, STRETCH };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,0,1,0,2,0,3,
    61|    0,0,4,4,0,5,5,0,
    62|    0,3,0,0,
    63|    7,8,7,8,7,8,
    64|    0,0,6,6,0,
    65|    0,3,0,0,
    66|    9,9,9,0,0
    67|  };
    68|  uint8_t beat = (t / 5) % sizeof(SEQ);
    69|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07E0);
    70|}
    71|
    72|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker (deliberate plodding)
    73|static void doBusy(uint32_t t) {
    74|  static const char* const PUSH_A[5]  = { "            ", "   _,--._   ", "  ( v    v) ", " /[______]\\ ", "  >`    >`  " };
    75|  static const char* const PUSH_B[5]  = { "            ", "   _,--._   ", "  ( v    v) ", " /[______]\\ ", "  `>    `>  " };
    76|  static const char* const THINK[5]   = { "      ?     ", "   _,--._   ", "  ( ^    ^) ", " /[__..__]\\ ", "  ``    ``  " };
    77|  static const char* const CARRY[5]   = { "    [#]     ", "   _,-#-._  ", "  ( o    o) ", " /[______]\\ ", "  ``    ``  " };
    78|  static const char* const EUREKA[5]  = { "      *     ", "   _,--._   ", "  ( O    O) ", " /[__^^__]\\ ", "  >`    >`  " };
    79|  static const char* const PUFF[5]    = { "    ~~~     ", "   _,--._   ", "  ( -    -) ", " /[______]\\ ", "  ``    ``  " };
    80|
    81|  const char* const* P[6] = { PUSH_A, PUSH_B, THINK, CARRY, EUREKA, PUFF };
    82|  static const uint8_t SEQ[] = {
    83|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3,3, 2,4, 0,1,0,1, 5
    84|  };
    85|  uint8_t beat = (t / 5) % sizeof(SEQ);
    86|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07E0);
    87|
    88|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    89|  buddySetColor(BUDDY_WHITE);
    90|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    91|  buddyPrint(DOTS[t % 6]);
    92|}
    93|
    94|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse (head fully extended, scanning)
    95|static void doAttention(uint32_t t) {
    96|  static const char* const ALERT[5]   = { "            ", "   _,--._   ", "  ( O    O) ", " /[__||__]\\ ", "  ``    ``  " };
    97|  static const char* const SCAN_L[5]  = { "            ", "   _,--._   ", " <(O     O) ", " /[__||__]\\ ", "  ``    ``  " };
    98|  static const char* const SCAN_R[5]  = { "            ", "   _,--._   ", "  ( O     O)>", " /[__||__]\\ ", "  ``    ``  " };
    99|  static const char* const SCAN_U[5]  = { "    ^  ^    ", "   _,--._   ", "  ( ^    ^) ", " /[__||__]\\ ", "  ``    ``  " };
   100|  static const char* const TENSE[5]   = { "            ", "  /^_,--._^\\", "  ( O    O) ", " /[__||__]\\ ", " /``    ``\\ " };
   101|  static const char* const HISS[5]    = { "            ", "   _,--._   ", "  ( o    o) ", " /[__><__]\\ ", "  ``    ``  " };
   102|
   103|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HISS };
   104|  static const uint8_t SEQ[] = {
   105|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   106|  };
   107|  uint8_t beat = (t / 5) % sizeof(SEQ);
   108|  uint8_t pose = SEQ[beat];
   109|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   110|  buddyPrintSprite(P[pose], 5, 0, 0x07E0, xOff);
   111|
   112|  if ((t / 2) & 1) {
   113|    buddySetColor(BUDDY_YEL);
   114|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   115|    buddyPrint("!");
   116|  }
   117|  if ((t / 3) & 1) {
   118|    buddySetColor(BUDDY_YEL);
   119|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   120|    buddyPrint("!");
   121|  }
   122|}
   123|
   124|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain (tiny but determined hops)
   125|static void doCelebrate(uint32_t t) {
   126|  static const char* const CROUCH[5]  = { "            ", "   _,--._   ", "  ( ^    ^) ", " /[__ww__]\\ ", " /``    ``\\ " };
   127|  static const char* const HOP[5]     = { "  \\(    )/  ", "   _,--._   ", "  ( ^    ^) ", " /[__ww__]\\ ", "  ``    ``  " };
   128|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "   _,--._   ", "  ( ^    ^) ", " /[__WW__]\\ ", "  ``    ``  " };
   129|  static const char* const FLIP_L[5]  = { "            ", "   .--._    ", "  ( ^    ^) ", "/[==_v_==]\\ ", "  ``    ``  " };
   130|  static const char* const FLIP_R[5]  = { "            ", "    _,--.   ", "  ( ^    ^) ", " /[==_v_==]\\", "  ``    ``  " };
   131|  static const char* const POSE[5]    = { "    \\__/    ", "   _,--._   ", "  ( ^    ^) ", "/[__WW__]\\  ", " /``    ``\\ " };
   132|
   133|  const char* const* P[6] = { CROUCH, HOP, PEAK, FLIP_L, FLIP_R, POSE };
   134|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   135|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   136|  uint8_t beat = (t / 3) % sizeof(SEQ);
   137|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0x07E0);
   138|
   139|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_PURPLE };
   140|  for (int i = 0; i < 6; i++) {
   141|    int phase = (t * 2 + i * 11) % 22;
   142|    int x = BUDDY_X_CENTER - 36 + i * 14;
   143|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   144|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   145|    buddySetColor(cols[i % 5]);
   146|    buddySetCursor(x, y);
   147|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : ".");
   148|  }
   149|}
   150|
   151|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars (shell wobble)
   152|static void doDizzy(uint32_t t) {
   153|  static const char* const TILT_L[5]  = { "            ", "  _,--._    ", " ( @    @)  ", "/[__~~__]\\  ", " ``    ``   " };
   154|  static const char* const TILT_R[5]  = { "            ", "    _,--._  ", "  ( @    @) ", "  /[__~~__]\\", "   ``    `` " };
   155|  static const char* const WOOZY[5]   = { "            ", "   _,--._   ", "  ( x    @) ", " /[__~v__]\\ ", "  ``    ``  " };
   156|  static const char* const WOOZY2[5]  = { "            ", "   _,--._   ", "  ( @    x) ", " /[__v~__]\\ ", "  ``    ``  " };
   157|  static const char* const FLIP[5]    = { "            ", "  ``    ``  ", " \\[__~~__]/ ", "  ( @    @) ", "   `--''   " };
   158|
   159|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, FLIP };
   160|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   161|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   162|  uint8_t beat = (t / 4) % sizeof(SEQ);
   163|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07E0, X_SHIFT[beat]);
   164|
   165|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   166|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   167|  uint8_t p1 = t % 8;
   168|  uint8_t p2 = (t + 4) % 8;
   169|  buddySetColor(BUDDY_CYAN);
   170|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   171|  buddyPrint("*");
   172|  buddySetColor(BUDDY_YEL);
   173|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   174|  buddyPrint("*");
   175|}
   176|
   177|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream (dreamy turtle blush)
   178|static void doHeart(uint32_t t) {
   179|  static const char* const DREAMY[5]  = { "            ", "   _,--._   ", "  ( ^    ^) ", " /[__ww__]\\ ", "  ``    ``  " };
   180|  static const char* const BLUSH[5]   = { "            ", "   _,--._   ", "  (#^    ^#)", " /[__ww__]\\ ", "  ``    ``  " };
   181|  static const char* const EYES_C[5]  = { "            ", "   _,--._   ", "  (<3    <3)", " /[__ww__]\\ ", "  ``    ``  " };
   182|  static const char* const SWAY[5]    = { "            ", "   _,--._   ", "  ( @    @) ", " /[__ww__]\\ ", " /``    ``\\ " };
   183|  static const char* const SIGH[5]    = { "            ", "   _,--._   ", "  ( -    -) ", " /[__^^__]\\ ", "  ``    ``  " };
   184|
   185|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, SWAY, SIGH };
   186|  static const uint8_t SEQ[] = {
   187|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   188|  };
   189|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   190|  uint8_t beat = (t / 5) % sizeof(SEQ);
   191|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0x07E0);
   192|
   193|  buddySetColor(BUDDY_HEART);
   194|  for (int i = 0; i < 5; i++) {
   195|    int phase = (t + i * 4) % 16;
   196|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   197|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   198|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   199|    buddySetCursor(x, y);
   200|    buddyPrint("v");
   201|  }
   202|}
   203|
   204|
   205|
   206|extern "C" void buddy_turtle_render(int cx, int yb, PersonaState st, uint8_t frame) {
   207|    uint32_t t = frame;
   208|    switch(st) {
   209|        case P_SLEEP:      doSleep(t); break;
   210|        case P_IDLE:       doIdle(t); break;
   211|        case P_BUSY:       doBusy(t); break;
   212|        case P_ATTENTION:  doAttention(t); break;
   213|        case P_CELEBRATE:  doCelebrate(t); break;
   214|        case P_DIZZY:      doDizzy(t); break;
   215|        case P_HEART:      doHeart(t); break;
   216|        default: break;
   217|    }
   218|}
   219|
