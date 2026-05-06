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
    12|  static const char* const CURL[5]    = { "            ", "            ", "   _____    ", "  (--   )~  ", "  `vvvvv'   " };
    13|  static const char* const BREATH[5]  = { "            ", "            ", "   _____    ", "  (--   )~~ ", "  `vvvvv'   " };
    14|  static const char* const PUFF[5]    = { "            ", "       o    ", "   _____    ", "  (--   )~~ ", "  `vvvvv'   " };
    15|  static const char* const TWITCH[5]  = { "            ", "  /v\\  /v\\  ", " <  --  -- >", " (        ) ", "  `-vvvv-'  " };
    16|  static const char* const SNORE[5]   = { "            ", "  /^\\  /^\\  ", " <  oo  oo >", " (   __   ) ", "  `-vvvv-'  " };
    17|  static const char* const HOARD[5]   = { "            ", "            ", "   _____    ", "  (--   )$  ", "  `vvvvv'$$ " };
    18|
    19|  const char* const* P[6] = { CURL, BREATH, PUFF, TWITCH, SNORE, HOARD };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,2,1,
    22|    0,1,0,1,
    23|    3,4,3,4,
    24|    1,2,1,
    25|    5,5,0,0,
    26|    1,2,1,2
    27|  };
    28|  uint8_t beat = (t / 5) % sizeof(SEQ);
    29|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF800);
    30|
    31|  // Z's drift up-right, smoke puff drifts up
    32|  int p1 = (t)     % 10;
    33|  int p2 = (t + 4) % 10;
    34|  int p3 = (t + 7) % 12;
    35|  buddySetColor(BUDDY_DIM);
    36|  buddySetCursor(BUDDY_X_CENTER + 22 + p1, BUDDY_Y_OVERLAY + 18 - p1 * 2);
    37|  buddyPrint("z");
    38|  buddySetColor(BUDDY_WHITE);
    39|  buddySetCursor(BUDDY_X_CENTER + 28 + p2, BUDDY_Y_OVERLAY + 12 - p2);
    40|  buddyPrint("Z");
    41|  // Smoke ring rising
    42|  buddySetColor(BUDDY_DIM);
    43|  buddySetCursor(BUDDY_X_CENTER + 18, BUDDY_Y_OVERLAY + 16 - p3);
    44|  buddyPrint("o");
    45|}
    46|
    47|// ─── IDLE ───  ~14s cycle, 10 poses
    48|static void doIdle(uint32_t t) {
    49|  static const char* const PROUD[5]   = { "            ", "  /^\\  /^\\  ", " <  o    o >", " (   ww   ) ", "  `-vvvv-'  " };
    50|  static const char* const LOOK_L[5]  = { "            ", "  /^\\  /^\\  ", " <o     o  >", " (   ww   ) ", "  `-vvvv-'  " };
    51|  static const char* const LOOK_R[5]  = { "            ", "  /^\\  /^\\  ", " <  o     o>", " (   ww   ) ", "  `-vvvv-'  " };
    52|  static const char* const BLINK[5]   = { "            ", "  /^\\  /^\\  ", " <  -    - >", " (   ww   ) ", "  `-vvvv-'  " };
    53|  static const char* const WING_UP[5] = { "  /^\\  /^\\  ", "  \\_/  \\_/  ", " <  o    o >", " (   ww   ) ", "  `-vvvv-'  " };
    54|  static const char* const WING_DN[5] = { "            ", "  \\v/  \\v/  ", " <  o    o >", " (   ww   ) ", "  `-vvvv-'  " };
    55|  static const char* const SNIFF[5]   = { "      ~     ", "  /^\\  /^\\  ", " <  o    o >", " (   nn   ) ", "  `-vvvv-'  " };
    56|  static const char* const PUFF_R[5]  = { "         ~  ", "  /^\\  /^\\  ", " <  o    o >", " (   ww   )~", "  `-vvvv-'  " };
    57|  static const char* const SMUG[5]    = { "            ", "  /^\\  /^\\  ", " <  ^    ^ >", " (   --   ) ", "  `-vvvv-'  " };
    58|  static const char* const STRETCH[5] = { "  /^\\  /^\\  ", " //^\\  /^\\\\ ", "< <  o   o> >", "  (   ww  )  ", "   `-vvvv-'  " };
    59|
    60|  const char* const* P[10] = { PROUD, LOOK_L, LOOK_R, BLINK, WING_UP, WING_DN, SNIFF, PUFF_R, SMUG, STRETCH };
    61|  static const uint8_t SEQ[] = {
    62|    0,0,1,0,2,0,3,
    63|    4,5,4,5,4,5,
    64|    0,0,6,7,
    65|    0,3,0,8,8,0,
    66|    1,2,0,
    67|    9,9,0,0,
    68|    7,0,8,0
    69|  };
    70|  uint8_t beat = (t / 5) % sizeof(SEQ);
    71|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF800);
    72|
    73|  // Tiny smoke trail from nostrils when sniffing/puffing
    74|  uint8_t pose = SEQ[beat];
    75|  if (pose == 6 || pose == 7) {
    76|    int s = (t & 7);
    77|    buddySetColor(BUDDY_DIM);
    78|    buddySetCursor(BUDDY_X_CENTER + (pose == 7 ? 14 : 0), BUDDY_Y_OVERLAY - 4 - s);
    79|    buddyPrint(s & 1 ? "o" : ".");
    80|  }
    81|}
    82|
    83|// ─── BUSY ───  ~10s cycle, 6 poses + gold-coin ticker
    84|static void doBusy(uint32_t t) {
    85|  static const char* const COUNT_A[5] = { "    $$$$    ", "  /^\\  /^\\  ", " <  v    v >", " (   --   ) ", " /`-vvvv-'\\ " };
    86|  static const char* const COUNT_B[5] = { "    $$$$    ", "  /^\\  /^\\  ", " <  v    v >", " (   __   ) ", " \\`-vvvv-'/ " };
    87|  static const char* const PONDER[5]  = { "      ?     ", "  /^\\  /^\\  ", " <  ^    ^ >", " (   ..   ) ", "  `-vvvv-'  " };
    88|  static const char* const STACK[5]   = { "    [$]     ", "  /^|  /^\\  ", " <  v|   v >", " (   --   ) ", "  `-vvvv-'  " };
    89|  static const char* const EUREKA[5]  = { "      *     ", "  /^\\  /^\\  ", " <  O    O >", " (   ^^   )~", "  `-vvvv-'  " };
    90|  static const char* const PUFF_OUT[5]= { "    ~~~~    ", "  /^\\  /^\\  ", " <  -    - >", " (   __   ) ", "  `-vvvv-'  " };
    91|
    92|  const char* const* P[6] = { COUNT_A, COUNT_B, PONDER, STACK, EUREKA, PUFF_OUT };
    93|  static const uint8_t SEQ[] = {
    94|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    95|  };
    96|  uint8_t beat = (t / 5) % sizeof(SEQ);
    97|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF800);
    98|
    99|  // Gold coins clinking — '$' and '.' alternate
   100|  static const char* const COINS[] = { "$  ", "$$ ", "$$$", " $$", "  $", "   " };
   101|  buddySetColor(BUDDY_YEL);
   102|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
   103|  buddyPrint(COINS[t % 6]);
   104|  // Sparkle on top of pile
   105|  if ((t / 2) & 1) {
   106|    buddySetColor(BUDDY_WHITE);
   107|    buddySetCursor(BUDDY_X_CENTER + 24, BUDDY_Y_OVERLAY + 10);
   108|    buddyPrint("*");
   109|  }
   110|}
   111|
   112|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
   113|static void doAttention(uint32_t t) {
   114|  static const char* const ROAR[5]    = { "    ^  ^    ", " /^^\\  /^^\\ ", "<  O    O  >", " (   <>   ) ", "  `-vvvv-'  " };
   115|  static const char* const SCAN_L[5]  = { "    ^  ^    ", " /^^\\  /^^\\ ", "< O      O >", " (   O    ) ", "  `-vvvv-'  " };
   116|  static const char* const SCAN_R[5]  = { "    ^  ^    ", " /^^\\  /^^\\ ", "<  O      O>", " (    O   ) ", "  `-vvvv-'  " };
   117|  static const char* const FLAME[5]   = { "  ~~~  ~~~  ", " /^^\\  /^^\\ ", "<  O    O  >", " (   <>   )~", "  `-vvvv-'  " };
   118|  static const char* const PUFF_UP[5] = { "    ^  ^    ", "/^^^\\  /^^^\\", "<  O    O  >", "((  <>   ))~", " /`-vvvv-'\\ " };
   119|  static const char* const HISS[5]    = { "    ^  ^    ", " /^^\\  /^^\\ ", "<  o    o  >", " (   ss   ) ", "  `-vvvv-'  " };
   120|
   121|  const char* const* P[6] = { ROAR, SCAN_L, SCAN_R, FLAME, PUFF_UP, HISS };
   122|  static const uint8_t SEQ[] = {
   123|    0,4,0,1,0,2,0,3, 4,4,0,1,2,3, 5,0
   124|  };
   125|  uint8_t beat = (t / 5) % sizeof(SEQ);
   126|  uint8_t pose = SEQ[beat];
   127|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   128|  buddyPrintSprite(P[pose], 5, 0, 0xF800, xOff);
   129|
   130|  // Pulsing exclamations
   131|  if ((t / 2) & 1) {
   132|    buddySetColor(BUDDY_YEL);
   133|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   134|    buddyPrint("!");
   135|  }
   136|  if ((t / 3) & 1) {
   137|    buddySetColor(BUDDY_RED);
   138|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   139|    buddyPrint("!");
   140|  }
   141|  // Flame puff after a flame frame
   142|  if (pose == 3 || pose == 4) {
   143|    buddySetColor(BUDDY_YEL);
   144|    buddySetCursor(BUDDY_X_CENTER + 18, BUDDY_Y_OVERLAY + 12 - ((t * 2) % 8));
   145|    buddyPrint("^");
   146|  }
   147|}
   148|
   149|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + multicolor confetti
   150|static void doCelebrate(uint32_t t) {
   151|  static const char* const CROUCH[5]  = { "            ", "  /^\\  /^\\  ", " <  ^    ^ >", " (   WW   ) ", " /`-vvvv-'\\ " };
   152|  static const char* const JUMP[5]    = { "  \\(    )/  ", "   /^\\/^\\   ", " <  ^    ^ >", " (   WW   ) ", "  `-vvvv-'  " };
   153|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "  //^\\/^\\\\  ", " <  *    * >", " (   OO   ) ", "  `-vvvv-'  " };
   154|  static const char* const SPIN_L[5]  = { "            ", "  /^\\  /^\\  ", "< <    <  > ", " (   ww   ) ", "  `-vvvv-'  " };
   155|  static const char* const SPIN_R[5]  = { "            ", "  /^\\  /^\\  ", " <  >    > >", " (   ww   ) ", "  `-vvvv-'  " };
   156|  static const char* const POSE[5]    = { "    \\$$/    ", "  /^\\  /^\\  ", " <  ^    ^ >", "/(   WW   )\\", "  `-vvvv-'  " };
   157|
   158|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   159|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   160|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   161|  uint8_t beat = (t / 3) % sizeof(SEQ);
   162|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xF800);
   163|
   164|  // Multicolor confetti raining
   165|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   166|  for (int i = 0; i < 6; i++) {
   167|    int phase = (t * 2 + i * 11) % 22;
   168|    int x = BUDDY_X_CENTER - 36 + i * 14;
   169|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   170|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   171|    buddySetColor(cols[i % 5]);
   172|    buddySetCursor(x, y);
   173|    buddyPrint((i + (int)(t / 2)) & 1 ? "$" : "*");
   174|  }
   175|}
   176|
   177|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   178|static void doDizzy(uint32_t t) {
   179|  static const char* const TILT_L[5]  = { "            ", " /^\\  /^\\   ", "< @    @ )  ", " (   ~~   ) ", "  `-vvvv-'  " };
   180|  static const char* const TILT_R[5]  = { "            ", "   /^\\  /^\\ ", "  ( @    @ >", " (   ~~   ) ", "  `-vvvv-'  " };
   181|  static const char* const WOOZY[5]   = { "            ", "  /v\\  /^\\  ", " <  x    @ >", " (   ~v   ) ", "  `-vvvv-'  " };
   182|  static const char* const WOOZY2[5]  = { "            ", "  /^\\  /v\\  ", " <  @    x >", " (   v~   ) ", "  `-vvvv-'  " };
   183|  static const char* const STUMBLE[5] = { "            ", "  /v\\  /v\\  ", " <  @    @ >", " (   --   ) ", " /`_-vv-_'\\ " };
   184|
   185|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   186|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   187|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   188|  uint8_t beat = (t / 4) % sizeof(SEQ);
   189|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF800, X_SHIFT[beat]);
   190|
   191|  // Orbiting stars
   192|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   193|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   194|  uint8_t p1 = t % 8;
   195|  uint8_t p2 = (t + 4) % 8;
   196|  buddySetColor(BUDDY_CYAN);
   197|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   198|  buddyPrint("*");
   199|  buddySetColor(BUDDY_YEL);
   200|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   201|  buddyPrint("*");
   202|  // Spinning '$' coin to remind us this is a dragon
   203|  uint8_t p3 = (t + 2) % 8;
   204|  buddySetColor(BUDDY_WHITE);
   205|  buddySetCursor(BUDDY_X_CENTER + OX[p3] - 2, BUDDY_Y_OVERLAY + 6 + OY[p3]);
   206|  buddyPrint("$");
   207|}
   208|
   209|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   210|static void doHeart(uint32_t t) {
   211|  static const char* const DREAMY[5]  = { "            ", "  /^\\  /^\\  ", " <  ^    ^ >", " (   ww   ) ", "  `-vvvv-'  " };
   212|  static const char* const BLUSH[5]   = { "            ", "  /^\\  /^\\  ", " <#^    ^# >", " (   ww   ) ", "  `-vvvv-'  " };
   213|  static const char* const EYES_C[5]  = { "            ", "  /^\\  /^\\  ", " < <3  <3  >", " (   ww   ) ", "  `-vvvv-'  " };
   214|  static const char* const TWIRL[5]   = { "            ", "  /^\\  /^\\  ", " <  @    @ >", " (   ww   ) ", " /`-vvvv-'\\ " };
   215|  static const char* const SIGH[5]    = { "      v     ", "  /^\\  /^\\  ", " <  -    - >", " (   ^^   )~", "  `-vvvv-'  " };
   216|
   217|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   218|  static const uint8_t SEQ[] = {
   219|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   220|  };
   221|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   222|  uint8_t beat = (t / 5) % sizeof(SEQ);
   223|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xF800);
   224|
   225|  // Rising heart stream
   226|  buddySetColor(BUDDY_HEART);
   227|  for (int i = 0; i < 5; i++) {
   228|    int phase = (t + i * 4) % 16;
   229|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   230|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   231|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   232|    buddySetCursor(x, y);
   233|    buddyPrint("v");
   234|  }
   235|  // Lovesick smoke ring drifts up
   236|  int sp = (t * 2) % 18;
   237|  buddySetColor(BUDDY_DIM);
   238|  buddySetCursor(BUDDY_X_CENTER + 14, BUDDY_Y_OVERLAY + 14 - sp);
   239|  buddyPrint("o");
   240|}
   241|
   242|
   248|
   249|extern "C" void buddy_dragon_render(int cx, int yb, PersonaState st, uint8_t frame) {
   250|    uint32_t t = frame;
   251|    switch(st) {
   252|        case P_SLEEP:      doSleep(t); break;
   253|        case P_IDLE:       doIdle(t); break;
   254|        case P_BUSY:       doBusy(t); break;
   255|        case P_ATTENTION:  doAttention(t); break;
   256|        case P_CELEBRATE:  doCelebrate(t); break;
   257|        case P_DIZZY:      doDizzy(t); break;
   258|        case P_HEART:      doHeart(t); break;
   259|        default: break;
   260|    }
   261|}
   262|
