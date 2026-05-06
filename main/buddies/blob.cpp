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
    12|  static const char* const PUDDLE[5]  = { "            ", "            ", "   .----.   ", "  ( -- -- ) ", "  `~------~`" };
    13|  static const char* const BREATH[5]  = { "            ", "   .----.   ", "  ( -- -- ) ", "  (        )", "   `------` " };
    14|  static const char* const DEEP[5]    = { "            ", "  .------.  ", " ( -- -- ) ", " (         )", "  `~------~`" };
    15|  static const char* const DRIP[5]    = { "            ", "            ", "   .----.   ", "  ( -- -- ) ", "  `--.----` " };
    16|  static const char* const MELT[5]    = { "            ", "            ", "   .----.   ", "  ( __ __ ) ", " `~~~~~~~~~`" };
    17|  static const char* const SNORE[5]   = { "            ", "  .------.  ", " ( __ __ )  ", " (    o    )", "  `~------~`" };
    18|
    19|  const char* const* P[6] = { PUDDLE, BREATH, DEEP, DRIP, MELT, SNORE };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,2,1,0,1,2,1,
    22|    0,4,4,0,
    23|    1,2,5,2,1,
    24|    3,3,0,0,
    25|    1,2,1,0
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07F0);
    29|
    30|  // Z particles drift up-right + a slow drip falling
    31|  int p1 = (t)     % 10;
    32|  int p2 = (t + 4) % 10;
    33|  int p3 = (t + 7) % 10;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 20 + p1, BUDDY_Y_OVERLAY + 18 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_WHITE);
    38|  buddySetCursor(BUDDY_X_CENTER + 26 + p2, BUDDY_Y_OVERLAY + 14 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 16 + p3 / 2, BUDDY_Y_OVERLAY + 10 - p3 / 2);
    42|  buddyPrint("z");
    43|
    44|  // slow droplet falling under the puddle
    45|  int dphase = (t / 2) % 12;
    46|  buddySetColor(0x07F0);
    47|  buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_BASE + 26 + dphase);
    48|  buddyPrint(dphase < 8 ? "." : " ");
    49|}
    50|
    51|// ─── IDLE ───  ~14s cycle, 10 poses
    52|static void doIdle(uint32_t t) {
    53|  static const char* const SMALL[5]   = { "            ", "    .--.    ", "   (o  o)   ", "   (    )   ", "    `--`    " };
    54|  static const char* const MED[5]     = { "            ", "   .----.   ", "  ( o  o )  ", "  (      )  ", "   `----`   " };
    55|  static const char* const BIG[5]     = { "            ", "  .------.  ", " ( o    o ) ", " (        ) ", "  `------`  " };
    56|  static const char* const LOOK_L[5]  = { "            ", "   .----.   ", "  (o   o )  ", "  (      )  ", "   `----`   " };
    57|  static const char* const LOOK_R[5]  = { "            ", "   .----.   ", "  ( o   o)  ", "  (      )  ", "   `----`   " };
    58|  static const char* const BLINK[5]   = { "            ", "   .----.   ", "  ( -  - )  ", "  (      )  ", "   `----`   " };
    59|  static const char* const WIGGLE_L[5]= { "            ", "  .----.    ", " ( o  o )   ", " (      )   ", "  `----`    " };
    60|  static const char* const WIGGLE_R[5]= { "            ", "    .----.  ", "   ( o  o ) ", "   (      ) ", "    `----`  " };
    61|  static const char* const JIGGLE[5]  = { "            ", "  .~~~~~~.  ", " ( o    o ) ", " (        ) ", "  `~~~~~~`  " };
    62|  static const char* const DRIP_S[5]  = { "            ", "   .----.   ", "  ( o  o )  ", "  (      )  ", "  `--.--.`  " };
    63|
    64|  const char* const* P[10] = { SMALL, MED, BIG, LOOK_L, LOOK_R, BLINK, WIGGLE_L, WIGGLE_R, JIGGLE, DRIP_S };
    65|  static const uint8_t SEQ[] = {
    66|    1,2,1,0,1,2, 1,3,1,4,1,5,
    67|    2,2,8,8,2,
    68|    6,7,6,7, 1,1,
    69|    2,9,9,1,
    70|    1,3,4,3,4,1,5,1,
    71|    0,0,2,2
    72|  };
    73|  uint8_t beat = (t / 5) % sizeof(SEQ);
    74|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07F0);
    75|}
    76|
    77|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker
    78|static void doBusy(uint32_t t) {
    79|  static const char* const FOCUS_A[5] = { "            ", "   .----.   ", "  ( v  v )  ", "  (   --  ) ", "   `----`   " };
    80|  static const char* const FOCUS_B[5] = { "            ", "   .----.   ", "  ( v  v )  ", "  (   __  ) ", "   `----`   " };
    81|  static const char* const CHURN[5]   = { "            ", "  .~----~.  ", " ( v    v ) ", " (   oo   )", "  `~----~`  " };
    82|  static const char* const THINK[5]   = { "      ?     ", "   .----.   ", "  ( ^  ^ )  ", "  (   ..  ) ", "   `----`   " };
    83|  static const char* const PROCESS[5] = { "      *     ", "  .------.  ", " ( O    O ) ", " (   ==   )", "  `------`  " };
    84|  static const char* const DRIP_W[5]  = { "            ", "   .----.   ", "  ( v  v )  ", "  (   --  ) ", "  `--.----` " };
    85|
    86|  const char* const* P[6] = { FOCUS_A, FOCUS_B, CHURN, THINK, PROCESS, DRIP_W };
    87|  static const uint8_t SEQ[] = {
    88|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 4,4, 0,1,5,5,2
    89|  };
    90|  uint8_t beat = (t / 5) % sizeof(SEQ);
    91|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07F0);
    92|
    93|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    94|  buddySetColor(BUDDY_WHITE);
    95|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    96|  buddyPrint(DOTS[t % 6]);
    97|
    98|  // tiny bubble rising inside the slime
    99|  int b = (t / 2) % 8;
   100|  buddySetColor(BUDDY_CYAN);
   101|  buddySetCursor(BUDDY_X_CENTER - 2, BUDDY_Y_OVERLAY + 18 - b);
   102|  buddyPrint(b < 6 ? "o" : " ");
   103|}
   104|
   105|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
   106|static void doAttention(uint32_t t) {
   107|  static const char* const TALL[5]    = { "    .--.    ", "   (    )   ", "  ( O  O )  ", "  (   !   ) ", "  `------`  " };
   108|  static const char* const PEEK_L[5]  = { "    .--.    ", "   (    )   ", " ( O  O  )  ", " (   !    ) ", " `------`   " };
   109|  static const char* const PEEK_R[5]  = { "    .--.    ", "   (    )   ", "  ( O  O )  ", "   (   !  ) ", "   `------` " };
   110|  static const char* const STRETCH[5] = { "     ||     ", "    /  \\    ", "  ( O  O )  ", "  (   !   ) ", "  `------`  " };
   111|  static const char* const TENSE[5]   = { "    .--.    ", "  /(    )\\  ", " /( O  O )\\ ", " (   !!   ) ", " /`------`\\ " };
   112|  static const char* const SHRINK[5]  = { "            ", "    .--.    ", "   (O  O)   ", "   (  !  )  ", "    `--`    " };
   113|
   114|  const char* const* P[7] = { TALL, PEEK_L, TALL, PEEK_R, STRETCH, TENSE, SHRINK };
   115|  static const uint8_t SEQ[] = {
   116|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,3, 0,0,6,0
   117|  };
   118|  uint8_t beat = (t / 5) % sizeof(SEQ);
   119|  uint8_t pose = SEQ[beat];
   120|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   121|  buddyPrintSprite(P[pose], 5, 0, 0x07F0, xOff);
   122|
   123|  if ((t / 2) & 1) {
   124|    buddySetColor(BUDDY_YEL);
   125|    buddySetCursor(BUDDY_X_CENTER - 8, BUDDY_Y_OVERLAY - 4);
   126|    buddyPrint("!");
   127|  }
   128|  if ((t / 3) & 1) {
   129|    buddySetColor(BUDDY_RED);
   130|    buddySetCursor(BUDDY_X_CENTER + 8, BUDDY_Y_OVERLAY);
   131|    buddyPrint("!");
   132|  }
   133|  if ((t / 4) & 1) {
   134|    buddySetColor(BUDDY_YEL);
   135|    buddySetCursor(BUDDY_X_CENTER, BUDDY_Y_OVERLAY - 8);
   136|    buddyPrint("!");
   137|  }
   138|}
   139|
   140|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + droplet/confetti rain
   141|static void doCelebrate(uint32_t t) {
   142|  static const char* const SQUASH[5]  = { "            ", "            ", "  .--------.", " ( ^      ^)", " `~~------~`" };
   143|  static const char* const LAUNCH[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", " /(  ww  )\\ ", "  `------`  " };
   144|  static const char* const AIRBORNE[5]= { "    .--.    ", "   ( ^^ )   ", "   (  WW)   ", "    `--`    ", "    : :     " };
   145|  static const char* const SPLAT_L[5] = { "            ", "            ", " .---------.", "( ^      ^ )", " `~~~------`" };
   146|  static const char* const SPLAT_R[5] = { "            ", "            ", ".---------. ", "( ^      ^ )", "`------~~~` " };
   147|  static const char* const POSE[5]    = { "    \\__/    ", "   .----.   ", "  ( *  * )  ", " /(  WW  )\\ ", "  `------`  " };
   148|
   149|  const char* const* P[6] = { SQUASH, LAUNCH, AIRBORNE, SPLAT_L, SPLAT_R, POSE };
   150|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   151|  static const int8_t Y_SHIFT[] = { 0,-2,-7,-2,0, 0,0,0,0, 0,-2,-7,-2,0, 0,0 };
   152|  uint8_t beat = (t / 3) % sizeof(SEQ);
   153|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0x07F0);
   154|
   155|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, 0x07F0, BUDDY_GREEN };
   156|  for (int i = 0; i < 6; i++) {
   157|    int phase = (t * 2 + i * 11) % 22;
   158|    int x = BUDDY_X_CENTER - 36 + i * 14;
   159|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   160|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   161|    buddySetColor(cols[i % 5]);
   162|    buddySetCursor(x, y);
   163|    // alternating splat-droplets and stars
   164|    const char* glyph = (i + (int)(t/2)) & 1 ? "*" : "o";
   165|    buddyPrint(glyph);
   166|  }
   167|}
   168|
   169|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   170|static void doDizzy(uint32_t t) {
   171|  static const char* const LEAN_L[5]  = { "            ", "  .----.    ", " ( @  @ )   ", " (  ~~  )   ", "  `----`    " };
   172|  static const char* const LEAN_R[5]  = { "            ", "    .----.  ", "   ( @  @ ) ", "   (  ~~  ) ", "    `----`  " };
   173|  static const char* const WOBBLE[5]  = { "            ", "  .~----~.  ", " ( x    @ ) ", " (   vv   )", "  `~----~`  " };
   174|  static const char* const WOBBLE2[5] = { "            ", "  .~----~.  ", " ( @    x ) ", " (   vv   )", "  `~----~`  " };
   175|  static const char* const SPLAT[5]   = { "            ", "            ", " .---------.", "( @      @ )", " `--._.--._`" };
   176|
   177|  const char* const* P[5] = { LEAN_L, LEAN_R, WOBBLE, WOBBLE2, SPLAT };
   178|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   179|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   180|  uint8_t beat = (t / 4) % sizeof(SEQ);
   181|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x07F0, X_SHIFT[beat]);
   182|
   183|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   184|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   185|  uint8_t p1 = t % 8;
   186|  uint8_t p2 = (t + 4) % 8;
   187|  uint8_t p3 = (t + 2) % 8;
   188|  buddySetColor(BUDDY_CYAN);
   189|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   190|  buddyPrint("*");
   191|  buddySetColor(BUDDY_YEL);
   192|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   193|  buddyPrint("*");
   194|  buddySetColor(BUDDY_WHITE);
   195|  buddySetCursor(BUDDY_X_CENTER + OX[p3] - 2, BUDDY_Y_OVERLAY + 6 + OY[p3]);
   196|  buddyPrint("o");
   197|}
   198|
   199|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   200|static void doHeart(uint32_t t) {
   201|  static const char* const DREAMY[5]  = { "            ", "   .----.   ", "  ( ^  ^ )  ", "  (   ww  ) ", "   `----`   " };
   202|  static const char* const BLUSH[5]   = { "            ", "   .----.   ", "  (#^  ^#)  ", "  (   ww  ) ", "   `----`   " };
   203|  static const char* const HEART_E[5] = { "            ", "  .------.  ", " ( <3  <3 ) ", " (    v   ) ", "  `------`  " };
   204|  static const char* const MELT_H[5]  = { "            ", "  .~~~~~~.  ", " ( @    @ ) ", " (   ww   )", "  `~------`" };
   205|  static const char* const SIGH[5]    = { "            ", "   .----.   ", "  ( -  - )  ", "  (   ^^  ) ", "   `----`   " };
   206|
   207|  const char* const* P[5] = { DREAMY, BLUSH, HEART_E, MELT_H, SIGH };
   208|  static const uint8_t SEQ[] = {
   209|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   210|  };
   211|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   212|  uint8_t beat = (t / 5) % sizeof(SEQ);
   213|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0x07F0);
   214|
   215|  buddySetColor(BUDDY_HEART);
   216|  for (int i = 0; i < 5; i++) {
   217|    int phase = (t + i * 4) % 16;
   218|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   219|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   220|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   221|    buddySetCursor(x, y);
   222|    buddyPrint("v");
   223|  }
   224|}
   225|
   226|
   232|
   233|extern "C" void buddy_blob_render(int cx, int yb, PersonaState st, uint8_t frame) {
   234|    uint32_t t = frame;
   235|    switch(st) {
   236|        case P_SLEEP:      doSleep(t); break;
   237|        case P_IDLE:       doIdle(t); break;
   238|        case P_BUSY:       doBusy(t); break;
   239|        case P_ATTENTION:  doAttention(t); break;
   240|        case P_CELEBRATE:  doCelebrate(t); break;
   241|        case P_DIZZY:      doDizzy(t); break;
   242|        case P_HEART:      doHeart(t); break;
   243|        default: break;
   244|    }
   245|}
   246|
