     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses — tucked in shell, snoring slime bubbles
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCK[5]    = { "            ", "     .--.   ", "    ( zz )  ", "   `-____-` ", "  ~~~~~~~~  " };
    13|  static const char* const BREATHE[5] = { "            ", "     .--.   ", "    ( -- )  ", "   `-____-` ", "  ~~~~~~~~  " };
    14|  static const char* const SNORE[5]   = { "      o     ", "     .--.   ", "    ( __ )  ", "   `-____-` ", "  ~~~~~~~~  " };
    15|  static const char* const DEEP[5]    = { "      O     ", "     .--.   ", "    ( __ )  ", "   `-zzzz-` ", "  ~~~~~~~~  " };
    16|  static const char* const DREAM[5]   = { "    . o O   ", "     .--.   ", "    ( UU )  ", "   `-____-` ", "  ~~~~~~~~  " };
    17|  static const char* const TWITCH[5]  = { "            ", "     .--.   ", "    ( ^^ )  ", "   `-____-` ", " ~~~~~~~~~~ " };
    18|
    19|  const char* const* P[6] = { TUCK, BREATHE, SNORE, DEEP, DREAM, TWITCH };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,2,1,
    22|    0,1,0,1,
    23|    3,3,3,3,
    24|    4,4,4,4,
    25|    1,5,1,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xD8FE);
    29|
    30|  // Z particles drift up-left (snails are slow, gentle Z's)
    31|  int p1 = (t)     % 12;
    32|  int p2 = (t + 5) % 12;
    33|  int p3 = (t + 9) % 12;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 8 - p1, BUDDY_Y_OVERLAY + 14 - p1);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 14 - p2, BUDDY_Y_OVERLAY + 10 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 4 - p3 / 2, BUDDY_Y_OVERLAY + 6 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses — antennae wiggle, eye peeks, slime trail
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "  \\\\  /     ", "    .--.    ", "  _( oo )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    48|  static const char* const LOOK_L[5]  = { "  \\\\  /     ", "    .--.    ", "  _(<<  )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    49|  static const char* const LOOK_R[5]  = { "  \\\\  /     ", "    .--.    ", "  _(  >>)_  ", " (___@@___) ", "  ~~~~~~~~  " };
    50|  static const char* const LOOK_U[5]  = { "  \\\\  /     ", "    .--.    ", "  _( ^^ )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    51|  static const char* const BLINK[5]   = { "  \\\\  /     ", "    .--.    ", "  _( -- )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    52|  static const char* const WIGGLE_L[5]= { "  /  //     ", "    .--.    ", "  _( oo )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    53|  static const char* const WIGGLE_R[5]= { "  \\\\  \\\\    ", "    .--.    ", "  _( oo )_  ", " (___@@___) ", "  ~~~~~~~~  " };
    54|  static const char* const MUNCH_A[5] = { "  \\\\  /     ", "    .--.    ", "  _( oo )_  ", " (___ww___) ", "  ~~~~~~~~  " };
    55|  static const char* const MUNCH_B[5] = { "  \\\\  /     ", "    .--.    ", "  _( oo )_  ", " (___WW___) ", "  ~~~~~~~~  " };
    56|  static const char* const STRETCH[5] = { "   \\  /     ", "    .--.    ", "  _( oo )__ ", " (___@@____)", " ~~~~~~~~~~ " };
    57|
    58|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, LOOK_U, BLINK, WIGGLE_L, WIGGLE_R, MUNCH_A, MUNCH_B, STRETCH };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,0,1,0,2,0,4,
    61|    0,5,6,5,6,0,
    62|    0,0,3,3,0,4,
    63|    7,8,7,8,0,
    64|    9,9,9,0,0
    65|  };
    66|  uint8_t beat = (t / 5) % sizeof(SEQ);
    67|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xD8FE);
    68|
    69|  // Slow slime drip below trail
    70|  if ((t / 6) & 1) {
    71|    buddySetColor(BUDDY_CYAN);
    72|    buddySetCursor(BUDDY_X_CENTER - 10, BUDDY_Y_BASE + 32);
    73|    buddyPrint(".");
    74|  }
    75|}
    76|
    77|// ─── BUSY ───  ~10s cycle, 6 poses — shell spiral spinning, focused eyes, dot ticker
    78|static void doBusy(uint32_t t) {
    79|  static const char* const SPIRAL_A[5]= { "  \\\\  /     ", "    .o-.    ", "  _( vv )_  ", " (___--___) ", "  ~~~~~~~~  " };
    80|  static const char* const SPIRAL_B[5]= { "  \\\\  /     ", "    .-o.    ", "  _( vv )_  ", " (___--___) ", "  ~~~~~~~~  " };
    81|  static const char* const SPIRAL_C[5]= { "  \\\\  /     ", "    .--.    ", "  _( vv )o  ", " (___--___) ", "  ~~~~~~~~  " };
    82|  static const char* const SPIRAL_D[5]= { "  \\\\  /     ", "    .--.    ", "  o( vv )_  ", " (___--___) ", "  ~~~~~~~~  " };
    83|  static const char* const THINK[5]   = { " ? \\\\  /    ", "    .--.    ", "  _( ^^ )_  ", " (___..___) ", "  ~~~~~~~~  " };
    84|  static const char* const EUREKA[5]  = { " * \\\\  / *  ", "    .--.    ", "  _( OO )_  ", " (___^^___) ", "  ~~~~~~~~  " };
    85|
    86|  const char* const* P[6] = { SPIRAL_A, SPIRAL_B, SPIRAL_C, SPIRAL_D, THINK, EUREKA };
    87|  static const uint8_t SEQ[] = {
    88|    0,1,2,3, 0,1,2,3, 4,4, 0,1,2,3, 4,4, 5,0,1,2,3
    89|  };
    90|  uint8_t beat = (t / 5) % sizeof(SEQ);
    91|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xD8FE);
    92|
    93|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    94|  buddySetColor(BUDDY_CYAN);
    95|  buddySetCursor(BUDDY_X_CENTER + 24, BUDDY_Y_OVERLAY + 12);
    96|  buddyPrint(DOTS[t % 6]);
    97|}
    98|
    99|// ─── ATTENTION ───  ~8s cycle, 6 poses — antennae periscope up, scanning
   100|static void doAttention(uint32_t t) {
   101|  static const char* const ALERT[5]   = { "  ||  ||    ", "    .--.    ", "  _( OO )_  ", " (___OO___) ", "  ~~~~~~~~  " };
   102|  static const char* const SCAN_L[5]  = { "  \\\\  \\\\    ", "    .--.    ", "  _(OO  )_  ", " (___OO___) ", "  ~~~~~~~~  " };
   103|  static const char* const SCAN_R[5]  = { "  //  //    ", "    .--.    ", "  _(  OO)_  ", " (___OO___) ", "  ~~~~~~~~  " };
   104|  static const char* const SCAN_U[5]  = { "  ||  ||    ", "    .--.    ", "  _( ^^ )_  ", " (___OO___) ", "  ~~~~~~~~  " };
   105|  static const char* const TENSE[5]   = { "  ||  ||    ", "   /.--.\\   ", "  _( OO )_  ", "/(___OO___)\\", " /~~~~~~~~\\ " };
   106|  static const char* const HUSH[5]    = { "  \\|  |/    ", "    .--.    ", "  _( oo )_  ", " (___..___) ", "  ~~~~~~~~  " };
   107|
   108|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   109|  static const uint8_t SEQ[] = {
   110|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   111|  };
   112|  uint8_t beat = (t / 5) % sizeof(SEQ);
   113|  uint8_t pose = SEQ[beat];
   114|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   115|  buddyPrintSprite(P[pose], 5, 0, 0xD8FE, xOff);
   116|
   117|  if ((t / 2) & 1) {
   118|    buddySetColor(BUDDY_YEL);
   119|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   120|    buddyPrint("!");
   121|  }
   122|  if ((t / 3) & 1) {
   123|    buddySetColor(BUDDY_YEL);
   124|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   125|    buddyPrint("!");
   126|  }
   127|}
   128|
   129|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses — shell hops, antennae fling, confetti rain
   130|static void doCelebrate(uint32_t t) {
   131|  static const char* const CROUCH[5]  = { "  \\\\  /     ", "    .--.    ", "  _( ^^ )_  ", " (___ww___) ", " /~~~~~~~~\\ " };
   132|  static const char* const JUMP[5]    = { "  \\^  ^/    ", "   _.--._   ", "  ( ^  ^ )  ", " (___ww___) ", "  ~~~~~~~~  " };
   133|  static const char* const PEAK[5]    = { "  \\(  )/    ", "   _.--._   ", "  ( **  ) ) ", " (___WW___) ", "  ~~~~~~~~  " };
   134|  static const char* const SPIN_L[5]  = { "  /\\        ", "    .--.    ", "  _( <<)_   ", " (___ww___) ", "  ~~~~~~~~  " };
   135|  static const char* const SPIN_R[5]  = { "        /\\  ", "    .--.    ", "   _(>> )_  ", " (___ww___) ", "  ~~~~~~~~  " };
   136|  static const char* const POSE[5]    = { "  \\\\  // *  ", "  * .--.    ", "  _( ^^ )_  ", "/(___WW___)\\", "  ~~~~~~~~  " };
   137|
   138|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   139|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   140|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   141|  uint8_t beat = (t / 3) % sizeof(SEQ);
   142|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xD8FE);
   143|
   144|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   145|  for (int i = 0; i < 6; i++) {
   146|    int phase = (t * 2 + i * 11) % 22;
   147|    int x = BUDDY_X_CENTER - 36 + i * 14;
   148|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   149|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   150|    buddySetColor(cols[i % 5]);
   151|    buddySetCursor(x, y);
   152|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : ".");
   153|  }
   154|}
   155|
   156|// ─── DIZZY ───  ~5.6s cycle, 5 poses — shell wobble, antennae droop, orbiting stars
   157|static void doDizzy(uint32_t t) {
   158|  static const char* const TILT_L[5]  = { "  \\\\\\       ", "   .--.     ", "  ( @x )    ", " (___~v___) ", "  ~~~~~~~~  " };
   159|  static const char* const TILT_R[5]  = { "       ///  ", "     .--.   ", "    ( x@ )  ", " (___v~___) ", "  ~~~~~~~~  " };
   160|  static const char* const WOOZY[5]   = { "  \\~  ~/    ", "    .--.    ", "  _( @x )_  ", " (___~v___) ", "  ~~~~~~~~  " };
   161|  static const char* const WOOZY2[5]  = { "  ~\\  /~    ", "    .--.    ", "  _( x@ )_  ", " (___v~___) ", "  ~~~~~~~~  " };
   162|  static const char* const STUMBLE[5] = { "  \\v  v/    ", "    .--.    ", "  _( @@ )_  ", " (___--___) ", " /~_~~_~~\\  " };
   163|
   164|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   165|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   166|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   167|  uint8_t beat = (t / 4) % sizeof(SEQ);
   168|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xD8FE, X_SHIFT[beat]);
   169|
   170|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   171|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   172|  uint8_t p1 = t % 8;
   173|  uint8_t p2 = (t + 4) % 8;
   174|  buddySetColor(BUDDY_CYAN);
   175|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 4 + OY[p1]);
   176|  buddyPrint("*");
   177|  buddySetColor(BUDDY_YEL);
   178|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 4 + OY[p2]);
   179|  buddyPrint("*");
   180|}
   181|
   182|// ─── HEART ───  ~10s cycle, 5 poses — twined antennae, heart eyes, rising hearts
   183|static void doHeart(uint32_t t) {
   184|  static const char* const DREAMY[5]  = { "  \\\\  /     ", "    .--.    ", "  _( ^^ )_  ", " (___ww___) ", "  ~~~~~~~~  " };
   185|  static const char* const BLUSH[5]   = { "  \\\\  /     ", "    .--.    ", "  _(#^^#)_  ", " (___ww___) ", "  ~~~~~~~~  " };
   186|  static const char* const EYES_C[5]  = { "  \\\\  /     ", "    .--.    ", "  _(<3<3)_  ", " (___ww___) ", "  ~~~~~~~~  " };
   187|  static const char* const TWINE[5]   = { "  \\\\//      ", "    .--.    ", "  _( @@ )_  ", " (___ww___) ", " /~~~~~~~~\\ " };
   188|  static const char* const SIGH[5]    = { "  \\\\  /     ", "    .--.    ", "  _( -- )_  ", " (___^^___) ", "  ~~~~~~~~  " };
   189|
   190|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWINE, SIGH };
   191|  static const uint8_t SEQ[] = {
   192|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   193|  };
   194|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   195|  uint8_t beat = (t / 5) % sizeof(SEQ);
   196|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xD8FE);
   197|
   198|  buddySetColor(BUDDY_HEART);
   199|  for (int i = 0; i < 5; i++) {
   200|    int phase = (t + i * 4) % 16;
   201|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   202|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   203|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   204|    buddySetCursor(x, y);
   205|    buddyPrint("v");
   206|  }
   207|}
   208|
   209|
   210|
   211|extern "C" void buddy_snail_render(int cx, int yb, PersonaState st, uint8_t frame) {
   212|    uint32_t t = frame;
   213|    switch(st) {
   214|        case P_SLEEP:      doSleep(t); break;
   215|        case P_IDLE:       doIdle(t); break;
   216|        case P_BUSY:       doBusy(t); break;
   217|        case P_ATTENTION:  doAttention(t); break;
   218|        case P_CELEBRATE:  doCelebrate(t); break;
   219|        case P_DIZZY:      doDizzy(t); break;
   220|        case P_HEART:      doHeart(t); break;
   221|        default: break;
   222|    }
   223|}
   224|
