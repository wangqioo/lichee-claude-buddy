     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, head tucked, gentle bobs on water
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCK[5]    = { "            ", "            ", "    __      ", "  <(-_)_)   ", " ~~~~~~~~~~ " };
    13|  static const char* const BREATHE[5] = { "            ", "    __      ", "  <(-_)_)   ", "  ~~~~~~~~  ", "   ~~~~~~   " };
    14|  static const char* const SNORE[5]   = { "            ", "    __      ", "  <(o.)_)   ", "  ~~~~~~~~  ", "   ~~~~~~   " };
    15|  static const char* const DRIFT_L[5] = { "            ", "   __       ", " <(-_)_)    ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };
    16|  static const char* const DRIFT_R[5] = { "            ", "     __     ", "   <(-_)_)  ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };
    17|  static const char* const DREAM[5]   = { "            ", "    __      ", "  <(uu)_)   ", " ~~~~~~~~~~ ", "  ~~~~~~~~  " };
    18|
    19|  const char* const* P[6] = { TUCK, BREATHE, SNORE, DRIFT_L, DRIFT_R, DREAM };
    20|  static const uint8_t SEQ[] = {
    21|    0,0,1,0,1,2,1,
    22|    0,1,0,1,
    23|    3,3,4,4,3,4,
    24|    0,0,
    25|    1,5,1,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFE0);
    29|
    30|  // Z particles drift up-right
    31|  int p1 = (t)     % 10;
    32|  int p2 = (t + 4) % 10;
    33|  int p3 = (t + 7) % 10;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 18 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 14 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 10 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 micro-actions
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", "    __      ", "  <(o )___  ", "   (  ._>   ", "    `--´    " };
    48|  static const char* const LOOK_L[5]  = { "            ", "    __      ", " <<(o )___  ", "   (  ._>   ", "    `--´    " };
    49|  static const char* const LOOK_R[5]  = { "            ", "    __      ", "  <( o)___  ", "   (  ._>   ", "    `--´    " };
    50|  static const char* const LOOK_U[5]  = { "    __      ", "  <(^ )     ", "  (    )___ ", "   (  ._>   ", "    `--´    " };
    51|  static const char* const BLINK[5]   = { "            ", "    __      ", "  <(- )___  ", "   (  ._>   ", "    `--´    " };
    52|  static const char* const QUACK[5]   = { "            ", "    __      ", "  <O(o)___  ", "   (  ._>   ", "    `--´    " };
    53|  static const char* const PREEN_A[5] = { "            ", "    __      ", "  <(o )___  ", "   ( v.->   ", "    `--´    " };
    54|  static const char* const PREEN_B[5] = { "            ", "    __      ", "  <(o )___  ", "   ( ^.->   ", "    `--´    " };
    55|  static const char* const WAG_L[5]   = { "            ", "    __      ", "  <(o )___  ", "   (  ._<   ", "    `--´    " };
    56|  static const char* const SHAKE[5]   = { "            ", "    __      ", "  <(o )___  ", "  ~(  ._>~  ", "   ~`--´~   " };
    57|
    58|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, LOOK_U, BLINK, QUACK, PREEN_A, PREEN_B, WAG_L, SHAKE };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,0,1,0,2,0,4,
    61|    0,5,0,0,
    62|    6,7,6,7,
    63|    0,0,3,3,0,4,
    64|    8,0,8,0,
    65|    9,9,0,0
    66|  };
    67|  uint8_t beat = (t / 5) % sizeof(SEQ);
    68|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFE0);
    69|}
    70|
    71|// ─── BUSY ───  ~10s cycle, focused waddle/work + bubble ticker
    72|static void doBusy(uint32_t t) {
    73|  static const char* const PADDLE_A[5]= { "            ", "    __      ", "  <(o )___  ", "   (  ._>   ", "  ~ `--´    " };
    74|  static const char* const PADDLE_B[5]= { "            ", "    __      ", "  <(o )___  ", "   (  ._>   ", "    `--´ ~  " };
    75|  static const char* const DIVE_A[5]  = { "            ", "            ", "    __      ", "  <(v )_O_  ", "   ( ._>~~~ " };
    76|  static const char* const DIVE_B[5]  = { "            ", "            ", "      _o_   ", "    ^>>     ", "  ~~~~~~~~  " };
    77|  static const char* const SURFACE[5] = { "            ", "    __      ", "  <(O )___  ", "  *(  ._>*  ", "  ~~~~~~~~  " };
    78|  static const char* const THINK[5]   = { "      ?     ", "    __      ", "  <(o )___  ", "   (  ._>   ", "    `--´    " };
    79|
    80|  const char* const* P[6] = { PADDLE_A, PADDLE_B, DIVE_A, DIVE_B, SURFACE, THINK };
    81|  static const uint8_t SEQ[] = {
    82|    0,1,0,1,0,1, 5,5, 0,1,0,1, 2,3,3,2, 4,4, 0,1,0,1,5
    83|  };
    84|  uint8_t beat = (t / 5) % sizeof(SEQ);
    85|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFE0);
    86|
    87|  // Bubble stream rising
    88|  static const char* const BUBBLES[] = { "o  ", "oO ", "oOo", " Oo", "  o", "   " };
    89|  buddySetColor(BUDDY_CYAN);
    90|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    91|  buddyPrint(BUBBLES[t % 6]);
    92|}
    93|
    94|// ─── ATTENTION ───  ~8s cycle, head up alert + ! pulse
    95|static void doAttention(uint32_t t) {
    96|  static const char* const ALERT[5]   = { "    __      ", "  <(O )     ", "  (    )___ ", "   (  ._>   ", "    `--´    " };
    97|  static const char* const SCAN_L[5]  = { "    __      ", " <<(O )     ", "  (    )___ ", "   (  ._>   ", "    `--´    " };
    98|  static const char* const SCAN_R[5]  = { "    __      ", "  <( O)     ", "  (    )___ ", "   (  ._>   ", "    `--´    " };
    99|  static const char* const CRANE[5]   = { "  <(O )     ", "    ||      ", "    ||      ", "   (  ._>   ", "    `--´    " };
   100|  static const char* const TENSE[5]   = { "    __      ", " /<(O )\\    ", " /(    )___ ", "  /(  ._>\\  ", "   /`--´\\   " };
   101|  static const char* const HONK[5]    = { "    __      ", "  <O(O )    ", "  (    )___ ", "   (  ._>   ", "    `--´    " };
   102|
   103|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, CRANE, TENSE, HONK };
   104|  static const uint8_t SEQ[] = {
   105|    0,5,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   106|  };
   107|  uint8_t beat = (t / 5) % sizeof(SEQ);
   108|  uint8_t pose = SEQ[beat];
   109|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   110|  buddyPrintSprite(P[pose], 5, 0, 0xFFE0, xOff);
   111|
   112|  if ((t / 2) & 1) {
   113|    buddySetColor(BUDDY_YEL);
   114|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   115|    buddyPrint("!");
   116|  }
   117|  if ((t / 3) & 1) {
   118|    buddySetColor(BUDDY_YEL);
   119|    buddySetCursor(BUDDY_X_CENTER + 4, BUDDY_Y_OVERLAY + 4);
   120|    buddyPrint("!");
   121|  }
   122|}
   123|
   124|// ─── CELEBRATE ───  ~5.6s cycle, splash jump + confetti
   125|static void doCelebrate(uint32_t t) {
   126|  static const char* const CROUCH[5]  = { "            ", "    __      ", "  <(^ )___  ", "   (  ._>   ", " /`--´\\     " };
   127|  static const char* const JUMP[5]    = { "  \\(    )/  ", "    __      ", "  <(^ )___  ", "   (  ._>   ", "    `--´    " };
   128|  static const char* const PEAK[5]    = { "  \\^ __ ^/  ", "   <(^ )___ ", "   (  ._>   ", "    `--´    ", "  ~~~~~~~~  " };
   129|  static const char* const SPLASH_L[5]= { "            ", "    __      ", "  <(^ )___  ", " ~~( ._> )~ ", "  ~~`--´~~  " };
   130|  static const char* const SPLASH_R[5]= { "            ", "    __      ", "  <(^ )___  ", "  ~~( ._>~~ ", "   ~`--´~   " };
   131|  static const char* const POSE[5]    = { "    \\__/    ", "    __      ", "  <(^ )___  ", " /(  ._>\\   ", "    `--´    " };
   132|
   133|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPLASH_L, SPLASH_R, POSE };
   134|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   135|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   136|  uint8_t beat = (t / 3) % sizeof(SEQ);
   137|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xFFE0);
   138|
   139|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_BLUE };
   140|  for (int i = 0; i < 6; i++) {
   141|    int phase = (t * 2 + i * 11) % 22;
   142|    int x = BUDDY_X_CENTER - 36 + i * 14;
   143|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   144|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   145|    buddySetColor(cols[i % 5]);
   146|    buddySetCursor(x, y);
   147|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "~");
   148|  }
   149|}
   150|
   151|// ─── DIZZY ───  ~5.6s cycle, woozy waddle + orbiting stars
   152|static void doDizzy(uint32_t t) {
   153|  static const char* const TILT_L[5]  = { "            ", "   __       ", " <(@ )___   ", "  (  .~>    ", "   `--´     " };
   154|  static const char* const TILT_R[5]  = { "            ", "     __     ", "   <(@ )___ ", "    (  .~>  ", "     `--´   " };
   155|  static const char* const WOOZY[5]   = { "            ", "    __      ", "  <(x@)___  ", "   ( ~~>    ", "    `--´    " };
   156|  static const char* const WOOZY2[5]  = { "            ", "    __      ", "  <(@x)___  ", "   ( ~~>    ", "    `--´    " };
   157|  static const char* const STUMBLE[5] = { "            ", "    __      ", "  <(@ )___  ", "   (  ~~>   ", " /`-_---_'\\ " };
   158|
   159|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   160|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   161|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   162|  uint8_t beat = (t / 4) % sizeof(SEQ);
   163|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFE0, X_SHIFT[beat]);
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
   177|// ─── HEART ───  ~10s cycle, dreamy float + heart stream
   178|static void doHeart(uint32_t t) {
   179|  static const char* const DREAMY[5]  = { "            ", "    __      ", "  <(^ )___  ", "   (  ._>   ", "    `--´    " };
   180|  static const char* const BLUSH[5]   = { "            ", "    __      ", "  <(^#)___  ", "   (  ._>   ", "    `--´    " };
   181|  static const char* const EYES_C[5]  = { "            ", "    __      ", "  <(<3)___  ", "   (  ._>   ", "    `--´    " };
   182|  static const char* const TWIRL[5]   = { "            ", "    __      ", "  <(@ )___  ", "   (  ._>   ", " /`--´\\     " };
   183|  static const char* const SIGH[5]    = { "            ", "    __      ", "  <(- )___  ", "   (  ^_>   ", "    `--´    " };
   184|
   185|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   186|  static const uint8_t SEQ[] = {
   187|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   188|  };
   189|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   190|  uint8_t beat = (t / 5) % sizeof(SEQ);
   191|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFFE0);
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
   210|
   211|extern "C" void buddy_duck_render(int cx, int yb, PersonaState st, uint8_t frame) {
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
