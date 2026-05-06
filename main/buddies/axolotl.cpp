     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// Base silhouette: }~ ... ~{ are the feathery gills, ( .--. ) is the smile,
    11|// (_/  \_) are the little feet. Always smiling, always bubbling.
    12|
    13|// ─── SLEEP ───  ~12s cycle, 6 poses + bubble stream
    14|static void doSleep(uint32_t t) {
    15|  static const char* const FLOAT[5]   = { "            ", "}~(______)~{", "}~( -  - )~{", "  ( .__. )  ", "  (_/  \\_)  " };
    16|  static const char* const BREATHE[5] = { "            ", "}~(______)~{", "}~( _  _ )~{", "  ( .__. )  ", "  (_/  \\_)  " };
    17|  static const char* const DEEP[5]    = { "            ", "~}(______){~", "~}( _  _ ){~", "  ( ____ )  ", "  ~_/  \\_~  " };
    18|  static const char* const CURL[5]    = { "            ", "            ", "}~(.____.)~{", " }~(- __ -)~{", "  (__//__)  " };
    19|  static const char* const SIDE[5]    = { "            ", "            ", "  }~~~~~_   ", " }~( -- -)= ", "  (__----)  " };
    20|  static const char* const SNORE[5]   = { "            ", "}~(______)~{", "}~( o  o )~{", "  ( oOOo )  ", "  (_/  \\_)  " };
    21|
    22|  const char* const* P[6] = { FLOAT, BREATHE, DEEP, CURL, SIDE, SNORE };
    23|  static const uint8_t SEQ[] = {
    24|    0,1,0,1,0,1,2,1,
    25|    0,1,0,1,
    26|    3,3,4,4,3,4,
    27|    3,3,
    28|    1,5,1,1
    29|  };
    30|  uint8_t beat = (t / 5) % sizeof(SEQ);
    31|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFB1E);
    32|
    33|  // Bubbles drift up
    34|  int p1 = (t)     % 12;
    35|  int p2 = (t + 5) % 12;
    36|  int p3 = (t + 9) % 12;
    37|  buddySetColor(BUDDY_CYAN);
    38|  buddySetCursor(BUDDY_X_CENTER + 18 + (p1 % 3), BUDDY_Y_OVERLAY + 20 - p1 * 2);
    39|  buddyPrint("o");
    40|  buddySetColor(BUDDY_WHITE);
    41|  buddySetCursor(BUDDY_X_CENTER + 26 - (p2 % 4), BUDDY_Y_OVERLAY + 18 - p2);
    42|  buddyPrint("O");
    43|  buddySetColor(BUDDY_DIM);
    44|  buddySetCursor(BUDDY_X_CENTER + 14 + (p3 % 5), BUDDY_Y_OVERLAY + 12 - p3 / 2);
    45|  buddyPrint("z");
    46|}
    47|
    48|// ─── IDLE ───  ~14s cycle, 10 poses + lazy bubbles
    49|static void doIdle(uint32_t t) {
    50|  static const char* const REST[5]    = { "            ", "}~(______)~{", "}~( o  o )~{", "  ( .--. )  ", "  (_/  \\_)  " };
    51|  static const char* const LOOK_L[5]  = { "            ", "}~(______)~{", "}~(o   o )~{", "  ( .--. )  ", "  (_/  \\_)  " };
    52|  static const char* const LOOK_R[5]  = { "            ", "}~(______)~{", "}~( o   o)~{", "  ( .--. )  ", "  (_/  \\_)  " };
    53|  static const char* const LOOK_U[5]  = { "            ", "}~(______)~{", "}~( ^  ^ )~{", "  ( .--. )  ", "  (_/  \\_)  " };
    54|  static const char* const BLINK[5]   = { "            ", "}~(______)~{", "}~( -  - )~{", "  ( .--. )  ", "  (_/  \\_)  " };
    55|  static const char* const GILL_L[5]  = { "            ", "}}~(_____)~{", "}}~(o  o )~{", "  ( .--. )  ", "  (_/  \\_)  " };
    56|  static const char* const GILL_R[5]  = { "            ", "}~(_____)~{{", "}~(o  o )~{{", "  ( .--. )  ", "  (_/  \\_)  " };
    57|  static const char* const CHEW_A[5]  = { "            ", "}~(______)~{", "}~( o  o )~{", "  ( wwww )  ", "  (_/  \\_)  " };
    58|  static const char* const CHEW_B[5]  = { "            ", "}~(______)~{", "}~( o  o )~{", "  ( WWWW )  ", "  (_/  \\_)  " };
    59|  static const char* const WIGGLE[5]  = { "            ", "~}(______){~", "~}( o  o ){~", "  ( .--. )  ", "  ~_/  \\_~  " };
    60|
    61|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, LOOK_U, BLINK, GILL_L, GILL_R, CHEW_A, CHEW_B, WIGGLE };
    62|  static const uint8_t SEQ[] = {
    63|    0,0,0,1,0,2,0,4,
    64|    0,5,0,6,0,
    65|    7,8,7,8,
    66|    0,0,3,3,0,4,
    67|    9,9,0,0,
    68|    1,2,1,2,0
    69|  };
    70|  uint8_t beat = (t / 5) % sizeof(SEQ);
    71|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFB1E);
    72|
    73|  // single lazy bubble
    74|  int p = (t / 2) % 14;
    75|  buddySetColor(BUDDY_CYAN);
    76|  buddySetCursor(BUDDY_X_CENTER + 24, BUDDY_Y_OVERLAY + 16 - p);
    77|  buddyPrint(p & 1 ? "o" : "O");
    78|}
    79|
    80|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker
    81|static void doBusy(uint32_t t) {
    82|  static const char* const TYPE_A[5]  = { "            ", "}~(______)~{", "}~( v  v )~{", "  (  --  )  ", " /(_/  \\_)\\ " };
    83|  static const char* const TYPE_B[5]  = { "            ", "}~(______)~{", "}~( v  v )~{", "  (  __  )  ", " \\(_/  \\_)/ " };
    84|  static const char* const THINK[5]   = { "      ?     ", "}~(______)~{", "}~( ^  ^ )~{", "  (  ..  )  ", "  (_/  \\_)  " };
    85|  static const char* const SCRIBBLE[5]= { "      /     ", "}~(_____)~{ ", "}~( o  o )~{", "  ( .--. ) /", "  (_/  \\_)  " };
    86|  static const char* const EUREKA[5]  = { "      *     ", "}~(______)~{", "}~( O  O )~{", "  (  ^^  )  ", " /(_/  \\_)\\ " };
    87|  static const char* const RELIEF[5]  = { "    ~~~     ", "}~(______)~{", "}~( -  - )~{", "  (  __  )  ", "  (_/  \\_)  " };
    88|
    89|  const char* const* P[6] = { TYPE_A, TYPE_B, THINK, SCRIBBLE, EUREKA, RELIEF };
    90|  static const uint8_t SEQ[] = {
    91|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    92|  };
    93|  uint8_t beat = (t / 5) % sizeof(SEQ);
    94|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFB1E);
    95|
    96|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    97|  buddySetColor(BUDDY_WHITE);
    98|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    99|  buddyPrint(DOTS[t % 6]);
   100|
   101|  // tiny bubbles
   102|  int b = (t * 2) % 10;
   103|  buddySetColor(BUDDY_CYAN);
   104|  buddySetCursor(BUDDY_X_CENTER - 28, BUDDY_Y_OVERLAY + 18 - b);
   105|  buddyPrint("o");
   106|}
   107|
   108|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
   109|static void doAttention(uint32_t t) {
   110|  static const char* const ALERT[5]   = { "    ^  ^    ", "}}~(______)~{{", "}}~( O  O )~{{", "  (  O   )  ", "  (_/  \\_)  " };
   111|  static const char* const SCAN_L[5]  = { "    ^  ^    ", "}}~(______)~{{", "}}~(O    O)~{{", "  (  O   )  ", "  (_/  \\_)  " };
   112|  static const char* const SCAN_R[5]  = { "    ^  ^    ", "}}~(______)~{{", "}}~(O    O)~{{", "  (   O  )  ", "  (_/  \\_)  " };
   113|  static const char* const SCAN_U[5]  = { "    ^  ^    ", "}}~(______)~{{", "}}~( ^  ^ )~{{", "  (  O   )  ", "  (_/  \\_)  " };
   114|  static const char* const TENSE[5]   = { "    ^  ^    ", "}}}~(____)~{{{", "}}}~( O  O)~{{{", "  (  O   )  ", " /(_/  \\_)\\ " };
   115|  static const char* const HUSH[5]    = { "    ^  ^    ", "}~(______)~{", "}~( o  o )~{", "  (  .   )  ", "  (_/  \\_)  " };
   116|
   117|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   118|  static const uint8_t SEQ[] = {
   119|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   120|  };
   121|  uint8_t beat = (t / 5) % sizeof(SEQ);
   122|  uint8_t pose = SEQ[beat];
   123|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   124|  buddyPrintSprite(P[pose], 5, 0, 0xFB1E, xOff);
   125|
   126|  if ((t / 2) & 1) {
   127|    buddySetColor(BUDDY_YEL);
   128|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   129|    buddyPrint("!");
   130|  }
   131|  if ((t / 3) & 1) {
   132|    buddySetColor(BUDDY_RED);
   133|    buddySetCursor(BUDDY_X_CENTER + 4, BUDDY_Y_OVERLAY + 4);
   134|    buddyPrint("!");
   135|  }
   136|}
   137|
   138|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain
   139|static void doCelebrate(uint32_t t) {
   140|  static const char* const CROUCH[5]  = { "            ", "}~(______)~{", "}~( ^  ^ )~{", "  (  ww  )  ", " /(_/  \\_)\\ " };
   141|  static const char* const JUMP[5]    = { "  \\(    )/  ", "}~(______)~{", "}~( ^  ^ )~{", "  (  ww  )  ", "  (_/  \\_)  " };
   142|  static const char* const PEAK[5]    = { "  \\^    ^/  ", "}~(______)~{", "}~( ^  ^ )~{", "  (  WW  )  ", "  (_/  \\_)  " };
   143|  static const char* const SPIN_L[5]  = { "            ", "}~(______)~{", "}~(<    <)~{", "  (  ww  ) /", "  (_/  \\_)  " };
   144|  static const char* const SPIN_R[5]  = { "            ", "}~(______)~{", "}~(>    >)~{", "\\ (  ww  )  ", "  (_/  \\_)  " };
   145|  static const char* const POSE[5]    = { "    \\__/    ", "}~(______)~{", "}~( ^  ^ )~{", "/ (  WW  ) \\", "  (_/  \\_)  " };
   146|
   147|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   148|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   149|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   150|  uint8_t beat = (t / 3) % sizeof(SEQ);
   151|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xFB1E);
   152|
   153|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN, BUDDY_PURPLE };
   154|  for (int i = 0; i < 7; i++) {
   155|    int phase = (t * 2 + i * 9) % 24;
   156|    int x = BUDDY_X_CENTER - 36 + i * 12;
   157|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   158|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   159|    buddySetColor(cols[i % 6]);
   160|    buddySetCursor(x, y);
   161|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   162|  }
   163|}
   164|
   165|// ─── DIZZY ───  ~6s cycle, 5 poses + orbiting stars
   166|static void doDizzy(uint32_t t) {
   167|  static const char* const TILT_L[5]  = { "            ", "}~(______)~{ ", "}~( @  @ )~{ ", "  ( ~~~~ )  ", "  (_/  \\_)  " };
   168|  static const char* const TILT_R[5]  = { "            ", " }~(______)~{", " }~( @  @ )~{", "  ( ~~~~ )  ", "  (_/  \\_)  " };
   169|  static const char* const WOOZY[5]   = { "            ", "}~(______)~{", "}~( x  @ )~{", "  ( ~vv~ )  ", "  (_/  \\_)  " };
   170|  static const char* const WOOZY2[5]  = { "            ", "}~(______)~{", "}~( @  x )~{", "  ( vv~~ )  ", "  (_/  \\_)  " };
   171|  static const char* const STUMBLE[5] = { "            ", "~}(______){~", "~}( @  @ ){~", "  (  --  )  ", " /~_/  \\_~\\ " };
   172|
   173|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   174|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   175|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   176|  uint8_t beat = (t / 4) % sizeof(SEQ);
   177|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFB1E, X_SHIFT[beat]);
   178|
   179|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   180|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   181|  uint8_t p1 = t % 8;
   182|  uint8_t p2 = (t + 4) % 8;
   183|  uint8_t p3 = (t + 2) % 8;
   184|  buddySetColor(BUDDY_CYAN);
   185|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   186|  buddyPrint("*");
   187|  buddySetColor(BUDDY_YEL);
   188|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   189|  buddyPrint("*");
   190|  buddySetColor(BUDDY_HEART);
   191|  buddySetCursor(BUDDY_X_CENTER + OX[p3] - 2, BUDDY_Y_OVERLAY + 6 + OY[p3]);
   192|  buddyPrint("o");
   193|}
   194|
   195|// ─── HEART ───  ~10s cycle, 6 poses + rising heart stream
   196|static void doHeart(uint32_t t) {
   197|  static const char* const DREAMY[5]  = { "            ", "}~(______)~{", "}~( ^  ^ )~{", "  ( .vv. )  ", "  (_/  \\_)  " };
   198|  static const char* const BLUSH[5]   = { "            ", "}~(______)~{", "}~(#^  ^#)~{", "  ( .vv. )  ", "  (_/  \\_)  " };
   199|  static const char* const EYES_C[5]  = { "            ", "}~(______)~{", "}~(<3  <3)~{", "  ( .vv. )  ", "  (_/  \\_)  " };
   200|  static const char* const TWIRL[5]   = { "            ", "~}(______){~", "~}( @  @ ){~", "  ( .vv. )  ", " /(_/  \\_)\\ " };
   201|  static const char* const SIGH[5]    = { "            ", "}~(______)~{", "}~( -  - )~{", "  ( ^^^^ )  ", "  (_/  \\_)  " };
   202|  static const char* const WINK[5]    = { "            ", "}~(______)~{", "}~( ^  - )~{", "  ( .vv. )  ", "  (_/  \\_)  " };
   203|
   204|  const char* const* P[6] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH, WINK };
   205|  static const uint8_t SEQ[] = {
   206|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 5,0
   207|  };
   208|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   209|  uint8_t beat = (t / 5) % sizeof(SEQ);
   210|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFB1E);
   211|
   212|  buddySetColor(BUDDY_HEART);
   213|  for (int i = 0; i < 5; i++) {
   214|    int phase = (t + i * 4) % 16;
   215|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   216|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   217|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   218|    buddySetCursor(x, y);
   219|    buddyPrint("v");
   220|  }
   221|
   222|  // a couple of pink bubbles too
   223|  int b = (t + 3) % 14;
   224|  buddySetColor(BUDDY_HEART);
   225|  buddySetCursor(BUDDY_X_CENTER + 26, BUDDY_Y_OVERLAY + 16 - b);
   226|  buddyPrint(b & 1 ? "o" : "O");
   227|}
   228|
   229|
   235|
   236|extern "C" void buddy_axolotl_render(int cx, int yb, PersonaState st, uint8_t frame) {
   237|    uint32_t t = frame;
   238|    switch(st) {
   239|        case P_SLEEP:      doSleep(t); break;
   240|        case P_IDLE:       doIdle(t); break;
   241|        case P_BUSY:       doBusy(t); break;
   242|        case P_ATTENTION:  doAttention(t); break;
   243|        case P_CELEBRATE:  doCelebrate(t); break;
   244|        case P_DIZZY:      doDizzy(t); break;
   245|        case P_HEART:      doHeart(t); break;
   246|        default: break;
   247|    }
   248|}
   249|
