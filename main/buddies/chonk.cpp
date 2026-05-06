     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses (heavy belly breathing)
    11|static void doSleep(uint32_t t) {
    12|  static const char* const CURL[5]    = { "            ", "            ", "  /\\____/\\  ", " ( -    - ) ", " (___zz___) " };
    13|  static const char* const INHALE[5]  = { "            ", "  /\\____/\\  ", " ( -    - ) ", " (   --   ) ", " (________) " };
    14|  static const char* const EXHALE[5]  = { "            ", "  /\\____/\\  ", " ( -    - ) ", "(    --    )", "(__________)" };
    15|  static const char* const SNORE[5]   = { "            ", "  /\\____/\\  ", " ( -    - ) ", "(    OO    )", "(__________)" };
    16|  static const char* const JIGGLE[5]  = { "            ", "  /\\____/\\  ", " ( -    - ) ", "(   ~~~~   )", " ~~~~~~~~~~ " };
    17|  static const char* const DROOL[5]   = { "            ", "  /\\____/\\  ", " ( -    u ) ", " (   __   ) ", " (___..___) " };
    18|
    19|  const char* const* P[6] = { CURL, INHALE, EXHALE, SNORE, INHALE, JIGGLE };
    20|  static const uint8_t SEQ[] = {
    21|    0,0,0,1,2,1,2,
    22|    1,2,1,2,
    23|    3,3,1,2,
    24|    1,2,1,2,
    25|    5,4,5,4,
    26|    0,0,
    27|    1,2,3,2
    28|  };
    29|  uint8_t beat = (t / 5) % sizeof(SEQ);
    30|  uint8_t pose = SEQ[beat];
    31|  // Belly jiggle on EXHALE/JIGGLE poses
    32|  int yOff = (pose == 5) ? ((t & 1) ? 1 : 0) : 0;
    33|  buddyPrintSprite(P[pose], 5, yOff, 0xFD20);
    34|
    35|  // Z particles drift up-right, lazy and heavy
    36|  int p1 = (t)     % 12;
    37|  int p2 = (t + 5) % 12;
    38|  int p3 = (t + 9) % 12;
    39|  buddySetColor(BUDDY_DIM);
    40|  buddySetCursor(BUDDY_X_CENTER + 18 + p1, BUDDY_Y_OVERLAY + 20 - p1 * 2);
    41|  buddyPrint("z");
    42|  buddySetColor(BUDDY_WHITE);
    43|  buddySetCursor(BUDDY_X_CENTER + 24 + p2, BUDDY_Y_OVERLAY + 16 - p2);
    44|  buddyPrint("Z");
    45|  buddySetColor(BUDDY_DIM);
    46|  buddySetCursor(BUDDY_X_CENTER + 30 + p3 / 2, BUDDY_Y_OVERLAY + 12 - p3 / 2);
    47|  buddyPrint("z");
    48|}
    49|
    50|// ─── IDLE ───  ~16s cycle, 10 poses (round mystery, ears swivel)
    51|static void doIdle(uint32_t t) {
    52|  static const char* const REST[5]    = { "            ", "  /\\____/\\  ", " ( o    o ) ", " (   ..   ) ", "  `------'  " };
    53|  static const char* const LOOK_L[5]  = { "            ", "  /\\____/\\  ", " (o     o ) ", " (   ..   ) ", "  `------'  " };
    54|  static const char* const LOOK_R[5]  = { "            ", "  /\\____/\\  ", " ( o     o) ", " (   ..   ) ", "  `------'  " };
    55|  static const char* const LOOK_U[5]  = { "            ", "  /\\____/\\  ", " ( '    ' ) ", " (   ..   ) ", "  `------'  " };
    56|  static const char* const BLINK[5]   = { "            ", "  /\\____/\\  ", " ( -    - ) ", " (   ..   ) ", "  `------'  " };
    57|  static const char* const EAR_L[5]   = { "            ", "  /|____/\\  ", " ( o    o ) ", " (   ..   ) ", "  `------'  " };
    58|  static const char* const EAR_R[5]   = { "            ", "  /\\____|\\  ", " ( o    o ) ", " (   ..   ) ", "  `------'  " };
    59|  static const char* const JIG_A[5]   = { "            ", "  /\\____/\\  ", " ( o    o ) ", "(    ..    )", " (________) " };
    60|  static const char* const JIG_B[5]   = { "            ", "  /\\____/\\  ", " ( o    o ) ", " (   ..   ) ", "(__________)" };
    61|  static const char* const SNIFF[5]   = { "            ", "  /\\____/\\  ", " ( o    o ) ", " (   oo   ) ", "  `------'  " };
    62|
    63|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, LOOK_U, BLINK, EAR_L, EAR_R, JIG_A, JIG_B, SNIFF };
    64|  static const uint8_t SEQ[] = {
    65|    0,0,0,4,0,1,1,0,
    66|    2,2,0,4,
    67|    5,0,6,0,
    68|    0,3,3,0,
    69|    7,8,7,8,
    70|    0,0,4,0,
    71|    9,9,0,0,
    72|    0,5,6,0
    73|  };
    74|  uint8_t beat = (t / 5) % sizeof(SEQ);
    75|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFD20);
    76|}
    77|
    78|// ─── BUSY ───  ~10s cycle, 6 poses + cog ticker
    79|static void doBusy(uint32_t t) {
    80|  static const char* const PONDER[5]  = { "      ?     ", "  /\\____/\\  ", " ( o    o ) ", " (   --   ) ", "  `------'  " };
    81|  static const char* const CALC_A[5]  = { "            ", "  /\\____/\\  ", " ( v    v ) ", " (   ::   ) ", " /`------'\\ " };
    82|  static const char* const CALC_B[5]  = { "            ", "  /\\____/\\  ", " ( v    v ) ", " (   ;;   ) ", " \\`------'/ " };
    83|  static const char* const SCRIBE[5]  = { "    ___     ", "  /\\___/\\/  ", " ( o    o-- ", " (   --   ) ", "  `------'  " };
    84|  static const char* const AHA[5]     = { "      *     ", "  /\\____/\\  ", " ( O    O ) ", " (   ^^   ) ", " /`------'\\ " };
    85|  static const char* const SIGH[5]    = { "    ~~~     ", "  /\\____/\\  ", " ( -    - ) ", " (   __   ) ", "  `------'  " };
    86|
    87|  const char* const* P[6] = { PONDER, CALC_A, CALC_B, SCRIBE, AHA, SIGH };
    88|  static const uint8_t SEQ[] = {
    89|    1,2,1,2,1,2, 0,0, 1,2,1,2, 3,3,3, 4,4, 1,2,1,2, 5,5
    90|  };
    91|  uint8_t beat = (t / 5) % sizeof(SEQ);
    92|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFD20);
    93|
    94|  // Cog/dot ticker spinning beside head
    95|  static const char* const COGS[] = { "+  ", "x  ", "*  ", "x  " };
    96|  buddySetColor(BUDDY_CYAN);
    97|  buddySetCursor(BUDDY_X_CENTER + 24, BUDDY_Y_OVERLAY + 12);
    98|  buddyPrint(COGS[t % 4]);
    99|  buddySetColor(BUDDY_WHITE);
   100|  buddySetCursor(BUDDY_X_CENTER + 30, BUDDY_Y_OVERLAY + 18);
   101|  buddyPrint(COGS[(t + 2) % 4]);
   102|}
   103|
   104|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse (heavy alert wobble)
   105|static void doAttention(uint32_t t) {
   106|  static const char* const ALERT[5]   = { "    ^  ^    ", "  /^____^\\  ", " ( O    O ) ", " (   o    ) ", "  `------'  " };
   107|  static const char* const SCAN_L[5]  = { "    ^  ^    ", "  /^____^\\  ", " (O     O ) ", " (   o    ) ", "  `------'  " };
   108|  static const char* const SCAN_R[5]  = { "    ^  ^    ", "  /^____^\\  ", " ( O     O) ", " (   o    ) ", "  `------'  " };
   109|  static const char* const PERK[5]    = { "    /\\/\\    ", "  /^____^\\  ", " ( ^    ^ ) ", " (   o    ) ", "  `------'  " };
   110|  static const char* const TENSE[5]   = { "    ^  ^    ", " /^^____^^\\ ", " ( O    O ) ", " (   o    ) ", " /`------'\\ " };
   111|  static const char* const GULP[5]    = { "    ^  ^    ", "  /^____^\\  ", " ( o    o ) ", " (   O    ) ", "  `------'  " };
   112|
   113|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, PERK, TENSE, GULP };
   114|  static const uint8_t SEQ[] = {
   115|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   116|  };
   117|  uint8_t beat = (t / 5) % sizeof(SEQ);
   118|  uint8_t pose = SEQ[beat];
   119|  int xOff = (pose == 4) ? ((t & 1) ? 2 : -2) : 0;
   120|  buddyPrintSprite(P[pose], 5, 0, 0xFD20, xOff);
   121|
   122|  if ((t / 2) & 1) {
   123|    buddySetColor(BUDDY_YEL);
   124|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   125|    buddyPrint("!");
   126|  }
   127|  if ((t / 3) & 1) {
   128|    buddySetColor(BUDDY_RED);
   129|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   130|    buddyPrint("!");
   131|  }
   132|  if ((t / 4) & 1) {
   133|    buddySetColor(BUDDY_YEL);
   134|    buddySetCursor(BUDDY_X_CENTER - 14, BUDDY_Y_OVERLAY + 6);
   135|    buddyPrint("!");
   136|  }
   137|}
   138|
   139|// ─── CELEBRATE ───  ~6s cycle, 6 poses + confetti rain (heavy belly bounce)
   140|static void doCelebrate(uint32_t t) {
   141|  static const char* const CROUCH[5]  = { "            ", "  /\\____/\\  ", " ( ^    ^ ) ", "(    WW    )", "(__________)" };
   142|  static const char* const JUMP[5]    = { "  \\(    )/  ", "   /____\\   ", " ( ^    ^ ) ", " (   WW   ) ", "  `------'  " };
   143|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "   /____\\   ", " ( ^    ^ ) ", " (   OO   ) ", "  `------'  " };
   144|  static const char* const SPIN_L[5]  = { "            ", "  /\\____/\\  ", "( <    < ) /", " (   ww   ) ", "  `------'  " };
   145|  static const char* const SPIN_R[5]  = { "            ", "  /\\____/\\  ", "\\( >    > )", " (   ww   ) ", "  `------'  " };
   146|  static const char* const POSE[5]    = { "    \\__/    ", "  /\\____/\\  ", " ( ^    ^ ) ", "/(   WW   )\\", "  `------'  " };
   147|
   148|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   149|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   150|  static const int8_t Y_SHIFT[] = { 0,-3,-7,-3,0, 0,0,0,0, 0,-3,-7,-3,0, 0,0 };
   151|  uint8_t beat = (t / 3) % sizeof(SEQ);
   152|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xFD20);
   153|
   154|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN, BUDDY_PURPLE };
   155|  for (int i = 0; i < 7; i++) {
   156|    int phase = (t * 2 + i * 9) % 24;
   157|    int x = BUDDY_X_CENTER - 42 + i * 14;
   158|    int y = BUDDY_Y_OVERLAY - 8 + phase;
   159|    if (y > BUDDY_Y_BASE + 22 || y < 0) continue;
   160|    buddySetColor(cols[i % 6]);
   161|    buddySetCursor(x, y);
   162|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   163|  }
   164|}
   165|
   166|// ─── DIZZY ───  ~6s cycle, 5 poses + orbiting stars (big body lurches)
   167|static void doDizzy(uint32_t t) {
   168|  static const char* const TILT_L[5]  = { "            ", " /\\____/\\   ", "( @    @ )  ", " (   ~~   ) ", "  `------'  " };
   169|  static const char* const TILT_R[5]  = { "            ", "   /\\____/\\ ", "  ( @    @ )", " (   ~~   ) ", "  `------'  " };
   170|  static const char* const WOOZY[5]   = { "            ", "  /\\____/\\  ", " ( x    @ ) ", " (   ~v   ) ", "  `------'  " };
   171|  static const char* const WOOZY2[5]  = { "            ", "  /\\____/\\  ", " ( @    x ) ", " (   v~   ) ", "  `------'  " };
   172|  static const char* const TUMBLE[5]  = { "            ", "  /\\____/\\  ", " ( @    @ ) ", "(    --    )", " /`-_---_'\\ " };
   173|
   174|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, TUMBLE };
   175|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   176|  static const int8_t X_SHIFT[] = { -4,4,-4,4, 0,0, -4,4,-4,4, 0,0, 0,0 };
   177|  uint8_t beat = (t / 4) % sizeof(SEQ);
   178|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFD20, X_SHIFT[beat]);
   179|
   180|  // Stars orbiting in a wider ellipse around the chonk's head
   181|  static const int8_t OX[] = { 0, 6, 9, 6, 0, -6, -9, -6 };
   182|  static const int8_t OY[] = { -6, -4, 0, 4, 6, 4, 0, -4 };
   183|  uint8_t p1 = t % 8;
   184|  uint8_t p2 = (t + 3) % 8;
   185|  uint8_t p3 = (t + 5) % 8;
   186|  buddySetColor(BUDDY_CYAN);
   187|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   188|  buddyPrint("*");
   189|  buddySetColor(BUDDY_YEL);
   190|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   191|  buddyPrint("*");
   192|  buddySetColor(BUDDY_WHITE);
   193|  buddySetCursor(BUDDY_X_CENTER + OX[p3] - 2, BUDDY_Y_OVERLAY + 6 + OY[p3]);
   194|  buddyPrint("+");
   195|}
   196|
   197|// ─── HEART ───  ~10s cycle, 6 poses + rising heart stream (blushy chonk)
   198|static void doHeart(uint32_t t) {
   199|  static const char* const DREAMY[5]  = { "            ", "  /\\____/\\  ", " ( ^    ^ ) ", " (   ww   ) ", "  `------'  " };
   200|  static const char* const BLUSH[5]   = { "            ", "  /\\____/\\  ", " (#^    ^#) ", " (   ww   ) ", "  `------'  " };
   201|  static const char* const EYES_C[5]  = { "            ", "  /\\____/\\  ", " ( <3  <3 ) ", " (   ww   ) ", "  `------'  " };
   202|  static const char* const TWIRL[5]   = { "            ", "  /\\____/\\  ", " ( @    @ ) ", "(    ww    )", " /`------'\\ " };
   203|  static const char* const SIGH[5]    = { "            ", "  /\\____/\\  ", " ( -    - ) ", " (   ^^   ) ", "  `------'  " };
   204|  static const char* const HUG[5]     = { "  v      v  ", "  /\\____/\\  ", " ( ^    ^ ) ", "/(   ww   )\\", "  `------'  " };
   205|
   206|  const char* const* P[6] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH, HUG };
   207|  static const uint8_t SEQ[] = {
   208|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 5,5,0, 1,0
   209|  };
   210|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, 0,-1,0, -1,0 };
   211|  uint8_t beat = (t / 5) % sizeof(SEQ);
   212|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFD20);
   213|
   214|  buddySetColor(BUDDY_HEART);
   215|  for (int i = 0; i < 6; i++) {
   216|    int phase = (t + i * 3) % 18;
   217|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   218|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   219|    int x = BUDDY_X_CENTER - 22 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   220|    buddySetCursor(x, y);
   221|    buddyPrint("v");
   222|  }
   223|}
   224|
   225|
   226|
   227|extern "C" void buddy_chonk_render(int cx, int yb, PersonaState st, uint8_t frame) {
   228|    uint32_t t = frame;
   229|    switch(st) {
   230|        case P_SLEEP:      doSleep(t); break;
   231|        case P_IDLE:       doIdle(t); break;
   232|        case P_BUSY:       doBusy(t); break;
   233|        case P_ATTENTION:  doAttention(t); break;
   234|        case P_CELEBRATE:  doCelebrate(t); break;
   235|        case P_DIZZY:      doDizzy(t); break;
   236|        case P_HEART:      doHeart(t); break;
   237|        default: break;
   238|    }
   239|}
   240|
