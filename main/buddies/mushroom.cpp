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
    12|  static const char* const TUCK[5]    = { "            ", " .-o-OO-o-. ", "(__________)", "   |-  - |  ", "   |____|   " };
    13|  static const char* const BREATHE[5] = { "            ", " .-O-oo-O-. ", "(__________)", "   |-  - |  ", "   |____|   " };
    14|  static const char* const DEEP[5]    = { "            ", " .-o-oo-o-. ", "(__________)", "   |_  _ |  ", "   |____|   " };
    15|  static const char* const LEAN[5]    = { "            ", "  .-o-OO-o-.", "  (________)", "    |-  -| /", "    |____|  " };
    16|  static const char* const LEAN_Z[5]  = { "            ", "  .-o-OO-o-.", "  (________)", "    |z  z| /", "    |____|  " };
    17|  static const char* const MUMBLE[5]  = { "            ", " .-O-OO-O-. ", "(__________)", "   |o  o |  ", "   |____|   " };
    18|
    19|  const char* const* P[6] = { TUCK, BREATHE, DEEP, LEAN, LEAN_Z, MUMBLE };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,2,1,
    22|    0,1,0,1,
    23|    3,4,3,4,3,4,
    24|    3,3,
    25|    1,5,1,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF810);
    29|
    30|  // Z particles drift up-right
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
    43|}
    44|
    45|// ─── IDLE ───  ~14s cycle, 10 poses
    46|static void doIdle(uint32_t t) {
    47|  static const char* const REST[5]    = { "            ", " .-o-OO-o-. ", "(__________)", "   |o   o|  ", "   |____|   " };
    48|  static const char* const LOOK_L[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |o  o |  ", "   |____|   " };
    49|  static const char* const LOOK_R[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   | o  o|  ", "   |____|   " };
    50|  static const char* const LOOK_U[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |^   ^|  ", "   |____|   " };
    51|  static const char* const BLINK[5]   = { "            ", " .-o-OO-o-. ", "(__________)", "   |-   -|  ", "   |____|   " };
    52|  static const char* const CAP_BOB[5] = { "            ", " .-O-oo-O-. ", "(__________)", "   |o   o|  ", "   |____|   " };
    53|  static const char* const SPORE_A[5] = { "  . o .  .  ", " .-o-OO-o-. ", "(__________)", "   |o   o|  ", "   |____|   " };
    54|  static const char* const SPORE_B[5] = { " o  .  o .  ", " .-O-oo-O-. ", "(__________)", "   |o   o|  ", "   |____|   " };
    55|  static const char* const SHIVER[5]  = { "            ", " .~o-OO-o~. ", "(~~~~~~~~~~)", "   |o   o|  ", "   |____|   " };
    56|  static const char* const SWAY[5]    = { "            ", "  .-o-OO-o-.", "  (________)", "   |o   o|  ", "   |____|   " };
    57|
    58|  const char* const* P[10] = { REST, LOOK_L, LOOK_R, LOOK_U, BLINK, CAP_BOB, SPORE_A, SPORE_B, SHIVER, SWAY };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,0,1,0,2,0,4,
    61|    0,5,0,0,
    62|    6,7,6,7,
    63|    0,0,3,3,0,4,
    64|    8,8,0,0,
    65|    9,9,0,0
    66|  };
    67|  uint8_t beat = (t / 5) % sizeof(SEQ);
    68|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF810);
    69|}
    70|
    71|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker
    72|static void doBusy(uint32_t t) {
    73|  static const char* const SCAN_A[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |v   v|  ", "  /|____|\\  " };
    74|  static const char* const SCAN_B[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |v   v|  ", "  \\|____|/  " };
    75|  static const char* const THINK[5]   = { "      ?     ", " .-O-oo-O-. ", "(__________)", "   |^   ^|  ", "   |____|   " };
    76|  static const char* const READ[5]    = { "    [_]     ", " .-o-OO-o|. ", "(________|_)", "   |o   o|  ", "   |____|   " };
    77|  static const char* const AHA[5]     = { "      *     ", " .-O-OO-O-. ", "(__________)", "   |O   O|  ", "  /|____|\\  " };
    78|  static const char* const PHEW[5]    = { "    ~~~     ", " .-o-OO-o-. ", "(__________)", "   |-   -|  ", "   |____|   " };
    79|
    80|  const char* const* P[6] = { SCAN_A, SCAN_B, THINK, READ, AHA, PHEW };
    81|  static const uint8_t SEQ[] = {
    82|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    83|  };
    84|  uint8_t beat = (t / 5) % sizeof(SEQ);
    85|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF810);
    86|
    87|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    88|  buddySetColor(BUDDY_WHITE);
    89|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    90|  buddyPrint(DOTS[t % 6]);
    91|}
    92|
    93|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse
    94|static void doAttention(uint32_t t) {
    95|  static const char* const ALERT[5]   = { "            ", " /^o-OO-o^\\ ", "(__________)", "   |O   O|  ", "   |____|   " };
    96|  static const char* const SCAN_L[5]  = { "            ", " /^o-OO-o^\\ ", "(__________)", "   |O  O |  ", "   |____|   " };
    97|  static const char* const SCAN_R[5]  = { "            ", " /^o-OO-o^\\ ", "(__________)", "   | O  O|  ", "   |____|   " };
    98|  static const char* const SCAN_U[5]  = { "            ", " /^o-OO-o^\\ ", "(__________)", "   |^   ^|  ", "   |____|   " };
    99|  static const char* const TENSE[5]   = { "    ^  ^    ", "/^^o-OO-o^^\\", "(__________)", "   |O   O|  ", "  /|____|\\  " };
   100|  static const char* const HUSH[5]    = { "            ", " /^o-OO-o^\\ ", "(__________)", "   |o   o|  ", "   |____|   " };
   101|
   102|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   103|  static const uint8_t SEQ[] = {
   104|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   105|  };
   106|  uint8_t beat = (t / 5) % sizeof(SEQ);
   107|  uint8_t pose = SEQ[beat];
   108|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   109|  buddyPrintSprite(P[pose], 5, 0, 0xF810, xOff);
   110|
   111|  if ((t / 2) & 1) {
   112|    buddySetColor(BUDDY_YEL);
   113|    buddySetCursor(BUDDY_X_CENTER - 4, BUDDY_Y_OVERLAY);
   114|    buddyPrint("!");
   115|  }
   116|  if ((t / 3) & 1) {
   117|    buddySetColor(BUDDY_YEL);
   118|    buddySetCursor(BUDDY_X_CENTER + 4, BUDDY_Y_OVERLAY + 4);
   119|    buddyPrint("!");
   120|  }
   121|}
   122|
   123|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain
   124|static void doCelebrate(uint32_t t) {
   125|  static const char* const CROUCH[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |^   ^|  ", "  /|____|\\  " };
   126|  static const char* const JUMP[5]    = { "  \\(    )/  ", " .-o-OO-o-. ", "(__________)", "   |^   ^|  ", "   |____|   " };
   127|  static const char* const PEAK[5]    = { "  \\^    ^/  ", " .-O-OO-O-. ", "(__________)", "   |^   ^|  ", "   |____|   " };
   128|  static const char* const SPIN_L[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "  <|<   <|  ", "   |____|   " };
   129|  static const char* const SPIN_R[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |>   >|> ", "   |____|   " };
   130|  static const char* const POSE[5]    = { "    \\__/    ", " .-O-OO-O-. ", "(__________)", "   |^   ^|  ", " /|____|\\   " };
   131|
   132|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   133|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   134|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   135|  uint8_t beat = (t / 3) % sizeof(SEQ);
   136|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xF810);
   137|
   138|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   139|  for (int i = 0; i < 6; i++) {
   140|    int phase = (t * 2 + i * 11) % 22;
   141|    int x = BUDDY_X_CENTER - 36 + i * 14;
   142|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   143|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   144|    buddySetColor(cols[i % 5]);
   145|    buddySetCursor(x, y);
   146|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : ".");
   147|  }
   148|}
   149|
   150|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   151|static void doDizzy(uint32_t t) {
   152|  static const char* const TILT_L[5]  = { "            ", ".-o-OO-o-.  ", "(________)  ", "  |@   @|   ", "  |____|    " };
   153|  static const char* const TILT_R[5]  = { "            ", "  .-o-OO-o-.", "  (________)", "    |@   @| ", "    |____|  " };
   154|  static const char* const WOOZY[5]   = { "            ", " .~o-OO-o~. ", "(~~~~~~~~~~)", "   |x   @|  ", "   |~v~~|   " };
   155|  static const char* const WOOZY2[5]  = { "            ", " .~o-OO-o~. ", "(~~~~~~~~~~)", "   |@   x|  ", "   |~~v~|   " };
   156|  static const char* const STUMBLE[5] = { "            ", " .-o-OO-o-. ", "(__________)", "   |@   @|  ", " /-|_---_|\\ " };
   157|
   158|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   159|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   160|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   161|  uint8_t beat = (t / 4) % sizeof(SEQ);
   162|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xF810, X_SHIFT[beat]);
   163|
   164|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   165|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   166|  uint8_t p1 = t % 8;
   167|  uint8_t p2 = (t + 4) % 8;
   168|  buddySetColor(BUDDY_CYAN);
   169|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   170|  buddyPrint("*");
   171|  buddySetColor(BUDDY_YEL);
   172|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   173|  buddyPrint("*");
   174|}
   175|
   176|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   177|static void doHeart(uint32_t t) {
   178|  static const char* const DREAMY[5]  = { "            ", " .-o-OO-o-. ", "(__________)", "   |^   ^|  ", "   |____|   " };
   179|  static const char* const BLUSH[5]   = { "            ", " .-o-OO-o-. ", "(__________)", "  #|^   ^|# ", "   |____|   " };
   180|  static const char* const EYES_C[5]  = { "            ", " .-O-oo-O-. ", "(__________)", "   |<3 <3|  ", "   |____|   " };
   181|  static const char* const TWIRL[5]   = { "            ", " .-O-OO-O-. ", "(__________)", "   |@   @|  ", "  /|____|\\  " };
   182|  static const char* const SIGH[5]    = { "            ", " .-o-OO-o-. ", "(__________)", "   |-   -|  ", "   |^^^^|   " };
   183|
   184|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   185|  static const uint8_t SEQ[] = {
   186|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   187|  };
   188|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   189|  uint8_t beat = (t / 5) % sizeof(SEQ);
   190|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xF810);
   191|
   192|  buddySetColor(BUDDY_HEART);
   193|  for (int i = 0; i < 5; i++) {
   194|    int phase = (t + i * 4) % 16;
   195|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   196|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   197|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   198|    buddySetCursor(x, y);
   199|    buddyPrint("v");
   200|  }
   201|}
   202|
   203|
   204|
   205|extern "C" void buddy_mushroom_render(int cx, int yb, PersonaState st, uint8_t frame) {
   206|    uint32_t t = frame;
   207|    switch(st) {
   208|        case P_SLEEP:      doSleep(t); break;
   209|        case P_IDLE:       doIdle(t); break;
   210|        case P_BUSY:       doBusy(t); break;
   211|        case P_ATTENTION:  doAttention(t); break;
   212|        case P_CELEBRATE:  doCelebrate(t); break;
   213|        case P_DIZZY:      doDizzy(t); break;
   214|        case P_HEART:      doHeart(t); break;
   215|        default: break;
   216|    }
   217|}
   218|
