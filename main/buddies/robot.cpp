     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses, robot in low-power mode
    11|static void doSleep(uint32_t t) {
    12|  static const char* const PWR_DN[5]  = { "            ", "   .[__].   ", "  [ -    - ]", "  [ ____ ]  ", "  `------'  " };
    13|  static const char* const DIM_A[5]   = { "            ", "   .[..].   ", "  [ .    . ]", "  [ ____ ]  ", "  `------'  " };
    14|  static const char* const DIM_B[5]   = { "            ", "   .[  ].   ", "  [        ]", "  [ ____ ]  ", "  `------'  " };
    15|  static const char* const PING[5]    = { "            ", "   .[||].   ", "  [ -    - ]", "  [ z__z ]  ", "  `------'  " };
    16|  static const char* const DREAM[5]   = { "    .[*].   ", "   .[||].   ", "  [ -    - ]", "  [ zzzz ]  ", "  `------'  " };
    17|  static const char* const REBOOT[5]  = { "            ", "   .[..].   ", "  [ o    - ]", "  [ ____ ]  ", "  `------'  " };
    18|
    19|  const char* const* P[6] = { PWR_DN, DIM_A, DIM_B, PING, DREAM, REBOOT };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,2,1,0,1,2,1,
    22|    0,0,3,3,
    23|    4,4,4,3,
    24|    0,1,2,1,0,
    25|    5,0,1,0
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC618);
    29|
    30|  // Z particles drift up-right (low power beeps)
    31|  int p1 = (t)     % 10;
    32|  int p2 = (t + 4) % 10;
    33|  int p3 = (t + 7) % 10;
    34|  buddySetColor(BUDDY_DIM);
    35|  buddySetCursor(BUDDY_X_CENTER + 20 + p1, BUDDY_Y_OVERLAY + 18 - p1 * 2);
    36|  buddyPrint("z");
    37|  buddySetColor(BUDDY_CYAN);
    38|  buddySetCursor(BUDDY_X_CENTER + 26 + p2, BUDDY_Y_OVERLAY + 14 - p2);
    39|  buddyPrint("Z");
    40|  buddySetColor(BUDDY_DIM);
    41|  buddySetCursor(BUDDY_X_CENTER + 16 + p3 / 2, BUDDY_Y_OVERLAY + 10 - p3 / 2);
    42|  buddyPrint("z");
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses with stiff mechanical motion
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", "   .[||].   ", "  [ o    o ]", "  [ ==== ]  ", "  `------'  " };
    48|  static const char* const SCAN_L[5]  = { "            ", "   .[||].   ", "  [o     o ]", "  [ ==== ]  ", "  `------'  " };
    49|  static const char* const SCAN_R[5]  = { "            ", "   .[||].   ", "  [ o     o]", "  [ ==== ]  ", "  `------'  " };
    50|  static const char* const BLINK[5]   = { "            ", "   .[||].   ", "  [ -    - ]", "  [ ==== ]  ", "  `------'  " };
    51|  static const char* const ANT_L[5]   = { "            ", "   .[\\\\].   ", "  [ o    o ]", "  [ ==== ]  ", "  `------'  " };
    52|  static const char* const ANT_R[5]   = { "            ", "   .[//].   ", "  [ o    o ]", "  [ ==== ]  ", "  `------'  " };
    53|  static const char* const BEEP_A[5]  = { "            ", "   .[||].   ", "  [ o    o ]", "  [ -==- ]  ", "  `------'  " };
    54|  static const char* const BEEP_B[5]  = { "            ", "   .[||].   ", "  [ o    o ]", "  [ =--= ]  ", "  `------'  " };
    55|  static const char* const PING[5]    = { "    .[*].   ", "   .[||].   ", "  [ ^    ^ ]", "  [ ==== ]  ", "  `------'  " };
    56|  static const char* const CLICK[5]   = { "            ", "   .[||].   ", "  [ o    o ]", "  [ ==== ]  ", " /`------'\\ " };
    57|
    58|  const char* const* P[10] = { REST, SCAN_L, SCAN_R, BLINK, ANT_L, ANT_R, BEEP_A, BEEP_B, PING, CLICK };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,1,1,0,2,2,0,
    61|    3,0,0,
    62|    4,5,4,5,0,
    63|    6,7,6,7,0,
    64|    0,8,8,0,
    65|    9,9,0,3,0
    66|  };
    67|  uint8_t beat = (t / 5) % sizeof(SEQ);
    68|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC618);
    69|
    70|  // Antenna LED blink
    71|  if ((t / 4) & 1) {
    72|    buddySetColor(BUDDY_RED);
    73|    buddySetCursor(BUDDY_X_CENTER - 1, BUDDY_Y_BASE - 4);
    74|    buddyPrint(".");
    75|  }
    76|}
    77|
    78|// ─── BUSY ───  ~10s cycle, 6 poses + binary stream
    79|static void doBusy(uint32_t t) {
    80|  static const char* const CALC_A[5]  = { "    01010   ", "   .[||].   ", "  [ #    # ]", "  [ ==== ]  ", " /`------'\\ " };
    81|  static const char* const CALC_B[5]  = { "    10101   ", "   .[||].   ", "  [ #    # ]", "  [ -==- ]  ", " \\`------'/ " };
    82|  static const char* const PROC[5]    = { "     ?      ", "   .[||].   ", "  [ ^    ^ ]", "  [ .... ]  ", "  `------'  " };
    83|  static const char* const WHIRR[5]   = { "    [@@]    ", "   .[||].   ", "  [ o    o ]", "  [ ==== ]  ", "  `------'  " };
    84|  static const char* const DING[5]    = { "     !      ", "   .[||].   ", "  [ O    O ]", "  [ ^^^^ ]  ", " /`------'\\ " };
    85|  static const char* const COOL[5]    = { "    ~~~     ", "   .[||].   ", "  [ -    - ]", "  [ ____ ]  ", "  `------'  " };
    86|
    87|  const char* const* P[6] = { CALC_A, CALC_B, PROC, WHIRR, DING, COOL };
    88|  static const uint8_t SEQ[] = {
    89|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1, 5
    90|  };
    91|  uint8_t beat = (t / 5) % sizeof(SEQ);
    92|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC618);
    93|
    94|  // Binary stream cycling next to body
    95|  static const char* const BITS[] = { "1  ", "10 ", "101", "010", "10 ", "1  " };
    96|  buddySetColor(BUDDY_GREEN);
    97|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    98|  buddyPrint(BITS[t % 6]);
    99|}
   100|
   101|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
   102|static void doAttention(uint32_t t) {
   103|  static const char* const ALERT[5]   = { "    [!]     ", "   .[||].   ", "  [ O    O ]", "  [ #### ]  ", " /`------'\\ " };
   104|  static const char* const SCAN_L[5]  = { "    [!]     ", "   .[\\\\].   ", "  [O     O ]", "  [ #### ]  ", " /`------'\\ " };
   105|  static const char* const SCAN_R[5]  = { "    [!]     ", "   .[//].   ", "  [ O     O]", "  [ #### ]  ", " /`------'\\ " };
   106|  static const char* const SCAN_U[5]  = { "    [!]     ", "   .[||].   ", "  [ ^    ^ ]", "  [ #### ]  ", " /`------'\\ " };
   107|  static const char* const SIREN[5]   = { "    {!!}    ", "   .[||].   ", "  [ X    X ]", "  [ #### ]  ", "//`------'\\\\" };
   108|  static const char* const HUSH[5]    = { "    [.]     ", "   .[||].   ", "  [ o    o ]", "  [ .... ]  ", "  `------'  " };
   109|
   110|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, SIREN, HUSH };
   111|  static const uint8_t SEQ[] = {
   112|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   113|  };
   114|  uint8_t beat = (t / 5) % sizeof(SEQ);
   115|  uint8_t pose = SEQ[beat];
   116|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   117|  buddyPrintSprite(P[pose], 5, 0, 0xC618, xOff);
   118|
   119|  // Pulsing exclamations and warning lights
   120|  if ((t / 2) & 1) {
   121|    buddySetColor(BUDDY_YEL);
   122|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   123|    buddyPrint("!");
   124|  }
   125|  if ((t / 3) & 1) {
   126|    buddySetColor(BUDDY_RED);
   127|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   128|    buddyPrint("!");
   129|  }
   130|  if ((t / 2) & 1) {
   131|    buddySetColor(BUDDY_RED);
   132|    buddySetCursor(BUDDY_X_CENTER - 1, BUDDY_Y_BASE - 4);
   133|    buddyPrint("*");
   134|  }
   135|}
   136|
   137|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + sparks/confetti
   138|static void doCelebrate(uint32_t t) {
   139|  static const char* const CROUCH[5]  = { "            ", "   .[||].   ", "  [ ^    ^ ]", "  [ ==== ]  ", " /`------'\\ " };
   140|  static const char* const JUMP[5]    = { "  \\[||]/    ", "   .----.   ", "  [ ^    ^ ]", "  [ ==== ]  ", "  `------'  " };
   141|  static const char* const PEAK[5]    = { "  \\[**]/    ", "   .----.   ", "  [ O    O ]", "  [ ^^^^ ]  ", "  `------'  " };
   142|  static const char* const SPIN_L[5]  = { "            ", "   .[\\\\].   ", "  [ <    < ]", "  [ ==== ] /", "  `------'  " };
   143|  static const char* const SPIN_R[5]  = { "            ", "   .[//].   ", "  [ >    > ]", " \\[ ==== ]  ", "  `------'  " };
   144|  static const char* const POSE[5]    = { "    [**]    ", "   .[||].   ", "  [ ^    ^ ]", " /[ #### ]\\ ", "  `------'  " };
   145|
   146|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   147|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   148|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   149|  uint8_t beat = (t / 3) % sizeof(SEQ);
   150|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xC618);
   151|
   152|  // Sparks and bolts shooting out
   153|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_CYAN, BUDDY_GREEN, BUDDY_WHITE, BUDDY_PURPLE };
   154|  for (int i = 0; i < 6; i++) {
   155|    int phase = (t * 2 + i * 11) % 22;
   156|    int x = BUDDY_X_CENTER - 36 + i * 14;
   157|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   158|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   159|    buddySetColor(cols[i % 5]);
   160|    buddySetCursor(x, y);
   161|    buddyPrint((i + (int)(t/2)) & 1 ? "+" : "*");
   162|  }
   163|}
   164|
   165|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting bolts (system glitch)
   166|static void doDizzy(uint32_t t) {
   167|  static const char* const TILT_L[5]  = { "            ", "  .[||].    ", " [ x    x ] ", " [ ~~~~ ]   ", "  `------'  " };
   168|  static const char* const TILT_R[5]  = { "            ", "    .[||].  ", "  [ x    x ]", "   [ ~~~~ ] ", "  `------'  " };
   169|  static const char* const GLITCH[5]  = { "            ", "   .[/\\].   ", "  [ X    @ ]", "  [ #v#v ]  ", "  `--__--'  " };
   170|  static const char* const GLITCH2[5] = { "            ", "   .[\\/].   ", "  [ @    X ]", "  [ v#v# ]  ", "  `--__--'  " };
   171|  static const char* const CRASH[5]   = { "            ", "   .[??].   ", "  [ x    x ]", "  [ ____ ]  ", " /`-_--_-'\\ " };
   172|
   173|  const char* const* P[5] = { TILT_L, TILT_R, GLITCH, GLITCH2, CRASH };
   174|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   175|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   176|  uint8_t beat = (t / 4) % sizeof(SEQ);
   177|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xC618, X_SHIFT[beat]);
   178|
   179|  // Orbiting error symbols
   180|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   181|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   182|  uint8_t p1 = t % 8;
   183|  uint8_t p2 = (t + 4) % 8;
   184|  buddySetColor(BUDDY_YEL);
   185|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   186|  buddyPrint("?");
   187|  buddySetColor(BUDDY_RED);
   188|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   189|  buddyPrint("x");
   190|}
   191|
   192|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   193|static void doHeart(uint32_t t) {
   194|  static const char* const DREAMY[5]  = { "    [<3]    ", "   .[||].   ", "  [ ^    ^ ]", "  [ ==== ]  ", "  `------'  " };
   195|  static const char* const BLUSH[5]   = { "    [<3]    ", "   .[||].   ", "  [#^    ^#]", "  [ ==== ]  ", "  `------'  " };
   196|  static const char* const EYES_C[5]  = { "    [<3]    ", "   .[||].   ", "  [ <3  <3 ]", "  [ ==== ]  ", "  `------'  " };
   197|  static const char* const TWIRL[5]   = { "    [<3]    ", "   .[||].   ", "  [ @    @ ]", "  [ ==== ]  ", " /`------'\\ " };
   198|  static const char* const SIGH[5]    = { "    [<3]    ", "   .[||].   ", "  [ -    - ]", "  [ ^^^^ ]  ", "  `------'  " };
   199|
   200|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   201|  static const uint8_t SEQ[] = {
   202|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   203|  };
   204|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   205|  uint8_t beat = (t / 5) % sizeof(SEQ);
   206|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xC618);
   207|
   208|  buddySetColor(BUDDY_HEART);
   209|  for (int i = 0; i < 5; i++) {
   210|    int phase = (t + i * 4) % 16;
   211|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   212|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   213|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   214|    buddySetCursor(x, y);
   215|    buddyPrint("v");
   216|  }
   217|}
   218|
   219|
   225|
   226|extern "C" void buddy_robot_render(int cx, int yb, PersonaState st, uint8_t frame) {
   227|    uint32_t t = frame;
   228|    switch(st) {
   229|        case P_SLEEP:      doSleep(t); break;
   230|        case P_IDLE:       doIdle(t); break;
   231|        case P_BUSY:       doBusy(t); break;
   232|        case P_ATTENTION:  doAttention(t); break;
   233|        case P_CELEBRATE:  doCelebrate(t); break;
   234|        case P_DIZZY:      doDizzy(t); break;
   235|        case P_HEART:      doHeart(t); break;
   236|        default: break;
   237|    }
   238|}
   239|
