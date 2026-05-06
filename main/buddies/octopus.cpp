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
    12|  static const char* const CURL[5]    = { "            ", "            ", "   .----.   ", "  ( -- -- ) ", "  (~~zz~~)  " };
    13|  static const char* const BREATHE[5] = { "            ", "   .----.   ", "  ( -- -- ) ", "  (______)  ", "  ~~~~~~~~  " };
    14|  static const char* const DEEP[5]    = { "            ", "   .----.   ", "  ( __ __ ) ", "  (______)  ", "  ~~~~~~~~  " };
    15|  static const char* const DRIFT_L[5] = { "            ", "  .----.    ", " ( -- -- )  ", " (______)   ", " ~/~/~/~/   " };
    16|  static const char* const DRIFT_R[5] = { "            ", "    .----.  ", "   ( -- -- )", "   (______) ", "   /~/~/~/~ " };
    17|  static const char* const SNORE[5]   = { "            ", "   .----.   ", "  ( oO oO ) ", "  (__o___)  ", "  ~~~~~~~~  " };
    18|
    19|  const char* const* P[6] = { CURL, BREATHE, DEEP, DRIFT_L, DRIFT_R, SNORE };
    20|  static const uint8_t SEQ[] = {
    21|    0,0,1,1,0,0,2,2,
    22|    1,1,0,0,
    23|    3,3,4,4,3,4,
    24|    1,1,2,2,
    25|    0,5,1,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xA01F);
    29|
    30|  // Z particles drift up
    31|  int p1 = (t)     % 10;
    32|  int p2 = (t + 4) % 10;
    33|  int p3 = (t + 7) % 10;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 16 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 12 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 14 + p3 / 2, BUDDY_Y_OVERLAY + 8 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
    48|  static const char* const WAVE_A[5]  = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  \\/\\/\\/\\/  " };
    49|  static const char* const LOOK_L[5]  = { "            ", "   .----.   ", "  (o   o )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
    50|  static const char* const LOOK_R[5]  = { "            ", "   .----.   ", "  ( o   o)  ", "  (______)  ", "  \\/\\/\\/\\/  " };
    51|  static const char* const BLINK[5]   = { "            ", "   .----.   ", "  ( -  - )  ", "  (______)  ", "  /\\/\\/\\/\\  " };
    52|  static const char* const CURL_T[5]  = { "            ", "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /)/\\/\\(\\  " };
    53|  static const char* const WIGGLE[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (______)  ", "  )(/\\/\\)(  " };
    54|  static const char* const FLOAT_U[5] = { "   .----.   ", "  ( o  o )  ", "  (______)  ", "  /\\/\\/\\/\\  ", "            " };
    55|  static const char* const GRIN[5]    = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (\\__/\\)  ", "  /\\/\\/\\/\\  " };
    56|  static const char* const STRETCH[5] = { "            ", "  /.----.\\  ", " /( o  o )\\ ", " \\(______)/ ", " //\\/\\/\\/\\\\" };
    57|
    58|  const char* const* P[10] = { REST, WAVE_A, LOOK_L, LOOK_R, BLINK, CURL_T, WIGGLE, FLOAT_U, GRIN, STRETCH };
    59|  static const uint8_t SEQ[] = {
    60|    0,1,0,1,0,2,1,3,
    61|    0,1,4,0,
    62|    5,6,5,6,
    63|    0,1,0,4,1,0,
    64|    7,7,0,1,
    65|    8,8,0,1,
    66|    9,9,0,1
    67|  };
    68|  uint8_t beat = (t / 5) % sizeof(SEQ);
    69|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xA01F);
    70|}
    71|
    72|// ─── BUSY ───  ~10s cycle, 6 poses + bubble ticker
    73|static void doBusy(uint32_t t) {
    74|  static const char* const TYPE_A[5]  = { "            ", "   .----.   ", "  ( v  v )  ", "  (__--__)  ", "  /)\\/\\/(\\  " };
    75|  static const char* const TYPE_B[5]  = { "            ", "   .----.   ", "  ( v  v )  ", "  (__==__)  ", "  (\\/\\/\\/)  " };
    76|  static const char* const THINK[5]   = { "      ?     ", "   .----.   ", "  ( ^  ^ )  ", "  (__..__)  ", "  /\\/\\/\\/\\  " };
    77|  static const char* const SCRIBE[5]  = { "    [_]     ", "   .---|.   ", "  ( o  o|)  ", "  (__--__)  ", "  /\\(\\/\\/\\  " };
    78|  static const char* const EUREKA[5]  = { "      *     ", "   .----.   ", "  ( O  O )  ", "  (__^^__)  ", " //\\/\\/\\\\\\ " };
    79|  static const char* const RELIEF[5]  = { "    ~~~     ", "   .----.   ", "  ( -  - )  ", "  (__--__)  ", "  /\\/\\/\\/\\  " };
    80|
    81|  const char* const* P[6] = { TYPE_A, TYPE_B, THINK, SCRIBE, EUREKA, RELIEF };
    82|  static const uint8_t SEQ[] = {
    83|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    84|  };
    85|  uint8_t beat = (t / 5) % sizeof(SEQ);
    86|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xA01F);
    87|
    88|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    89|  buddySetColor(BUDDY_CYAN);
    90|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    91|  buddyPrint(DOTS[t % 6]);
    92|
    93|  // Tiny bubbles drift up
    94|  int b = (t * 2) % 18;
    95|  buddySetColor(BUDDY_WHITE);
    96|  buddySetCursor(BUDDY_X_CENTER - 30, BUDDY_Y_OVERLAY + 18 - b);
    97|  buddyPrint("o");
    98|}
    99|
   100|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
   101|static void doAttention(uint32_t t) {
   102|  static const char* const ALERT[5]   = { "    ^  ^    ", "   .----.   ", "  ( O  O )  ", "  (__O___)  ", "  /\\/\\/\\/\\  " };
   103|  static const char* const SCAN_L[5]  = { "    ^  ^    ", "   .----.   ", "  (O   O )  ", "  (__O___)  ", "  /\\/\\/\\/\\  " };
   104|  static const char* const SCAN_R[5]  = { "    ^  ^    ", "   .----.   ", "  ( O   O)  ", "  (__O___)  ", "  \\/\\/\\/\\/  " };
   105|  static const char* const SCAN_U[5]  = { "    ^  ^    ", "   .----.   ", "  ( ^  ^ )  ", "  (__O___)  ", "  /\\/\\/\\/\\  " };
   106|  static const char* const TENSE[5]   = { "    ^  ^    ", "  /.----.\\  ", " ( O    O ) ", "  (__O___)  ", " //\\/\\/\\\\\\ " };
   107|  static const char* const HUSH[5]    = { "    ^  ^    ", "   .----.   ", "  ( o  o )  ", "  (__.___)  ", "  /\\/\\/\\/\\  " };
   108|
   109|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   110|  static const uint8_t SEQ[] = {
   111|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   112|  };
   113|  uint8_t beat = (t / 5) % sizeof(SEQ);
   114|  uint8_t pose = SEQ[beat];
   115|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   116|  buddyPrintSprite(P[pose], 5, 0, 0xA01F, xOff);
   117|
   118|  if ((t / 2) & 1) {
   119|    buddySetColor(BUDDY_YEL);
   120|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   121|    buddyPrint("!");
   122|  }
   123|  if ((t / 3) & 1) {
   124|    buddySetColor(BUDDY_YEL);
   125|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   126|    buddyPrint("!");
   127|  }
   128|}
   129|
   130|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain
   131|static void doCelebrate(uint32_t t) {
   132|  static const char* const CROUCH[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (__ww__)  ", " //\\/\\/\\\\\\ " };
   133|  static const char* const JUMP[5]    = { "  \\/    \\/  ", "   .----.   ", "  ( ^  ^ )  ", "  (__ww__)  ", "  )(\\/\\/)( " };
   134|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "   .----.   ", "  ( ^  ^ )  ", "  (__WW__)  ", "  ((    ))  " };
   135|  static const char* const SPIN_L[5]  = { "            ", "   .----.   ", " (( <  < )) ", "  (__ww__)  ", " /)/\\/\\(\\  " };
   136|  static const char* const SPIN_R[5]  = { "            ", "   .----.   ", " (( >  > )) ", "  (__ww__)  ", " (\\/\\/\\/)/ " };
   137|  static const char* const POSE[5]    = { "    \\__/    ", "   .----.   ", " /( ^  ^ )\\ ", " \\(__WW__)/ ", " //\\/\\/\\\\\\ " };
   138|
   139|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   140|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   141|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   142|  uint8_t beat = (t / 3) % sizeof(SEQ);
   143|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xA01F);
   144|
   145|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   146|  for (int i = 0; i < 6; i++) {
   147|    int phase = (t * 2 + i * 11) % 22;
   148|    int x = BUDDY_X_CENTER - 36 + i * 14;
   149|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   150|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   151|    buddySetColor(cols[i % 5]);
   152|    buddySetCursor(x, y);
   153|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   154|  }
   155|}
   156|
   157|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars + ink cloud
   158|static void doDizzy(uint32_t t) {
   159|  static const char* const TILT_L[5]  = { "            ", "  .----.    ", " ( @  @ )   ", " (__~~__)   ", " /\\/\\/\\/\\   " };
   160|  static const char* const TILT_R[5]  = { "            ", "    .----.  ", "   ( @  @ ) ", "   (__~~__) ", "   \\/\\/\\/\\/ " };
   161|  static const char* const WOOZY[5]   = { "            ", "   .----.   ", "  ( x  @ )  ", "  (__~v__)  ", "  /\\)/\\(\\  " };
   162|  static const char* const WOOZY2[5]  = { "            ", "   .----.   ", "  ( @  x )  ", "  (__v~__)  ", "  (\\/\\(/\\/  " };
   163|  static const char* const STUMBLE[5] = { "            ", "   .----.   ", "  ( @  @ )  ", "  (__--__)  ", " /)\\_/\\_(\\ " };
   164|
   165|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   166|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   167|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   168|  uint8_t beat = (t / 4) % sizeof(SEQ);
   169|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xA01F, X_SHIFT[beat]);
   170|
   171|  // Orbiting stars
   172|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   173|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   174|  uint8_t p1 = t % 8;
   175|  uint8_t p2 = (t + 4) % 8;
   176|  buddySetColor(BUDDY_CYAN);
   177|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 4 + OY[p1]);
   178|  buddyPrint("*");
   179|  buddySetColor(BUDDY_PURPLE);
   180|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 4 + OY[p2]);
   181|  buddyPrint("*");
   182|
   183|  // Ink cloud puff drifts down occasionally
   184|  if ((t / 8) & 1) {
   185|    int puff = (t % 8);
   186|    buddySetColor(BUDDY_DIM);
   187|    buddySetCursor(BUDDY_X_CENTER - 24 - puff, BUDDY_Y_OVERLAY + 10 + puff);
   188|    buddyPrint("o");
   189|    buddySetCursor(BUDDY_X_CENTER + 24 + puff, BUDDY_Y_OVERLAY + 10 + puff);
   190|    buddyPrint("o");
   191|  }
   192|}
   193|
   194|// ─── HEART ───  ~10s cycle, 6 poses + rising heart stream
   195|static void doHeart(uint32_t t) {
   196|  static const char* const DREAMY[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (__ww__)  ", "  /\\/\\/\\/\\  " };
   197|  static const char* const BLUSH[5]   = { "            ", "   .----.   ", "  (#^  ^#)  ", "  (__ww__)  ", "  /\\/\\/\\/\\  " };
   198|  static const char* const EYES_C[5]  = { "            ", "   .----.   ", "  (<3  <3)  ", "  (__ww__)  ", "  \\/\\/\\/\\/  " };
   199|  static const char* const TWIRL[5]   = { "            ", "   .----.   ", "  ( @  @ )  ", "  (__ww__)  ", " //\\/\\/\\\\\\ " };
   200|  static const char* const SIGH[5]    = { "    ~~~     ", "   .----.   ", "  ( -  - )  ", "  (__^^__)  ", "  /\\/\\/\\/\\  " };
   201|  static const char* const HUG[5]     = { "            ", "  /.----.\\  ", " /(#^  ^#)\\ ", " \\(__ww__)/ ", "  )(\\/\\/)(  " };
   202|
   203|  const char* const* P[6] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH, HUG };
   204|  static const uint8_t SEQ[] = {
   205|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 5,5,1,0
   206|  };
   207|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, 0,-1,0,-1 };
   208|  uint8_t beat = (t / 5) % sizeof(SEQ);
   209|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xA01F);
   210|
   211|  buddySetColor(BUDDY_HEART);
   212|  for (int i = 0; i < 5; i++) {
   213|    int phase = (t + i * 4) % 16;
   214|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   215|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   216|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   217|    buddySetCursor(x, y);
   218|    buddyPrint("v");
   219|  }
   220|}
   221|
   222|
   228|
   229|extern "C" void buddy_octopus_render(int cx, int yb, PersonaState st, uint8_t frame) {
   230|    uint32_t t = frame;
   231|    switch(st) {
   232|        case P_SLEEP:      doSleep(t); break;
   233|        case P_IDLE:       doIdle(t); break;
   234|        case P_BUSY:       doBusy(t); break;
   235|        case P_ATTENTION:  doAttention(t); break;
   236|        case P_CELEBRATE:  doCelebrate(t); break;
   237|        case P_DIZZY:      doDizzy(t); break;
   238|        case P_HEART:      doHeart(t); break;
   239|        default: break;
   240|    }
   241|}
   242|
