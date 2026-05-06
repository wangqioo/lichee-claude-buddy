     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses, curled on ice
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCK[5]    = { "            ", "   .---.    ", "  ( -- )    ", "  (_____)   ", "   ~~~~~    " };
    13|  static const char* const BREATHE[5] = { "            ", "   .---.    ", "  ( -- )    ", "  (_____)   ", "   =====    " };
    14|  static const char* const SNORE[5]   = { "    o O .   ", "   .---.    ", "  ( __ )    ", "  (_____)   ", "   =====    " };
    15|  static const char* const TIPPED[5]  = { "            ", "            ", "  .-----.   ", " ( --   )=> ", "  `~~~~~`   " };
    16|  static const char* const TIPPED2[5] = { "            ", "            ", "  .-----.   ", " ( zz   )=> ", "  `~~~~~`   " };
    17|  static const char* const TWITCH[5]  = { "            ", "   .---.    ", "  ( ^^ )    ", " /(_____)   ", "   ~~~~~    " };
    18|
    19|  const char* const* P[6] = { TUCK, BREATHE, SNORE, TIPPED, TIPPED2, TWITCH };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,2,1,
    22|    0,1,0,1,
    23|    3,4,3,4,3,4,
    24|    3,3,
    25|    1,5,1,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x041F);
    29|
    30|  // Z particles drift up-right with cold-blue tint
    31|  int p1 = (t)     % 10;
    32|  int p2 = (t + 4) % 10;
    33|  int p3 = (t + 7) % 10;
    34|  buddySetColor(BUDDY_CYAN);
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
    45|// ─── IDLE ───  ~14s cycle, 10 poses of waddling, formal posture
    46|static void doIdle(uint32_t t) {
    47|  static const char* const STAND[5]   = { "   .---.    ", "  ( o>o )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    48|  static const char* const WAD_L[5]   = { "   .---.    ", "  ( o>o )   ", "/(     )    ", "  `-----`   ", "  J    L    " };
    49|  static const char* const WAD_R[5]   = { "   .---.    ", "  ( o>o )   ", " (     )\\   ", "  `-----`   ", "   J    L   " };
    50|  static const char* const BLINK[5]   = { "   .---.    ", "  ( ->- )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    51|  static const char* const LOOK_L[5]  = { "   .---.    ", "  (o> o )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    52|  static const char* const LOOK_R[5]  = { "   .---.    ", "  ( o >o)   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    53|  static const char* const PREEN[5]   = { "   .---.    ", "  ( o>o )   ", " /(  v  )\\  ", "  `-----`   ", "   J   L    " };
    54|  static const char* const FLAP[5]    = { "  \\.---./   ", "  ( o>o )   ", "/(     )\\   ", "  `-----`   ", "   J   L    " };
    55|  static const char* const BOW[5]     = { "            ", "   .---.    ", "  ( v>v )   ", " /(_____)\\  ", "   J   L    " };
    56|  static const char* const STRETCH[5] = { "  /.---.\\   ", " ( ^>^ )    ", "//(     )\\\\ ", "  `-----`   ", "   J   L    " };
    57|
    58|  const char* const* P[10] = { STAND, WAD_L, WAD_R, BLINK, LOOK_L, LOOK_R, PREEN, FLAP, BOW, STRETCH };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,1,2,1,2,0,3,
    61|    0,4,0,5,0,
    62|    6,6,0,3,
    63|    0,1,2,1,2,0,
    64|    7,7,0,0,
    65|    8,8,0,
    66|    9,9,0,0
    67|  };
    68|  uint8_t beat = (t / 5) % sizeof(SEQ);
    69|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x041F);
    70|}
    71|
    72|// ─── BUSY ───  ~10s cycle, 6 poses + dot ticker, formal flipper-typing
    73|static void doBusy(uint32_t t) {
    74|  static const char* const TYPE_A[5]  = { "   .---.    ", "  ( v>v )   ", " /(     )\\  ", " /`-----`\\  ", "   J   L    " };
    75|  static const char* const TYPE_B[5]  = { "   .---.    ", "  ( v>v )   ", " \\(     )/  ", " \\`-----`/  ", "   J   L    " };
    76|  static const char* const THINK[5]   = { "      ?     ", "   .---.    ", "  ( ^>^ )   ", " /(  .  )\\  ", "   J   L    " };
    77|  static const char* const SIP[5]     = { "    [_]     ", "   .---.|   ", "  ( o>o |   ", " /(     )\\  ", "   J   L    " };
    78|  static const char* const EUREKA[5]  = { "      *     ", "   .---.    ", "  ( O>O )   ", " /(  ^  )\\  ", "   J   L    " };
    79|  static const char* const RELIEF[5]  = { "    ~~~     ", "   .---.    ", "  ( ->- )   ", " /(  _  )\\  ", "   J   L    " };
    80|
    81|  const char* const* P[6] = { TYPE_A, TYPE_B, THINK, SIP, EUREKA, RELIEF };
    82|  static const uint8_t SEQ[] = {
    83|    0,1,0,1,0,1, 2,2, 0,1,0,1, 3,3, 2,4, 0,1,0,1,5
    84|  };
    85|  uint8_t beat = (t / 5) % sizeof(SEQ);
    86|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x041F);
    87|
    88|  static const char* const DOTS[] = { ".  ", ".. ", "...", " ..", "  .", "   " };
    89|  buddySetColor(BUDDY_WHITE);
    90|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    91|  buddyPrint(DOTS[t % 6]);
    92|}
    93|
    94|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse, alert flippers up
    95|static void doAttention(uint32_t t) {
    96|  static const char* const ALERT[5]   = { "   .---.    ", "  ( O>O )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    97|  static const char* const SCAN_L[5]  = { "   .---.    ", "  (O> O )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    98|  static const char* const SCAN_R[5]  = { "   .---.    ", "  ( O >O)   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
    99|  static const char* const SCAN_U[5]  = { "   .---.    ", "  ( ^>^ )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
   100|  static const char* const TENSE[5]   = { "  /.---.\\   ", " /( O>O )\\  ", "//(     )\\\\ ", "  `-----`   ", "  J     L   " };
   101|  static const char* const HUSH[5]    = { "   .---.    ", "  ( o>o )   ", " /(  .  )\\  ", "  `-----`   ", "   J   L    " };
   102|
   103|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, SCAN_U, TENSE, HUSH };
   104|  static const uint8_t SEQ[] = {
   105|    0,4,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   106|  };
   107|  uint8_t beat = (t / 5) % sizeof(SEQ);
   108|  uint8_t pose = SEQ[beat];
   109|  int xOff = (pose == 4) ? ((t & 1) ? 1 : -1) : 0;
   110|  buddyPrintSprite(P[pose], 5, 0, 0x041F, xOff);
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
   124|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain, jumping penguin
   125|static void doCelebrate(uint32_t t) {
   126|  static const char* const CROUCH[5]  = { "            ", "   .---.    ", "  ( ^>^ )   ", " /(_____)\\  ", "   J   L    " };
   127|  static const char* const JUMP[5]    = { "  \\.---./   ", "  ( ^>^ )   ", " /(     )\\  ", "  `-----`   ", "   ^   ^    " };
   128|  static const char* const PEAK[5]    = { "  \\^---^/   ", "  ( O>O )   ", " /(  W  )\\  ", "  `-----`   ", "   v   v    " };
   129|  static const char* const SPIN_L[5]  = { "   .---.    ", "  ( <>< )   ", "/(     )    ", "  `-----`   ", "   /   \\    " };
   130|  static const char* const SPIN_R[5]  = { "   .---.    ", "  (>< ><)   ", " (     )\\   ", "  `-----`   ", "   \\   /    " };
   131|  static const char* const POSE[5]    = { "    \\_/     ", "   .---.    ", "  ( ^>^ )   ", "/(  W  )\\   ", "   J   L    " };
   132|
   133|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   134|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   135|  static const int8_t Y_SHIFT[] = { 0,-3,-6,-3,0, 0,0,0,0, 0,-3,-6,-3,0, 0,0 };
   136|  uint8_t beat = (t / 3) % sizeof(SEQ);
   137|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0x041F);
   138|
   139|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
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
   151|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars, slipping on ice
   152|static void doDizzy(uint32_t t) {
   153|  static const char* const SLIP_L[5]  = { "  .---.     ", " ( @>@ )    ", "/(     )    ", " `-----`    ", "  J   L     " };
   154|  static const char* const SLIP_R[5]  = { "    .---.   ", "   ( @>@ )  ", "   (     )\\ ", "    `-----` ", "     J   L  " };
   155|  static const char* const WOOZY[5]   = { "   .---.    ", "  ( x>@ )   ", " /(  ~  )\\  ", "  `-----`   ", "   J   L    " };
   156|  static const char* const WOOZY2[5]  = { "   .---.    ", "  ( @>x )   ", " /(  ~  )\\  ", "  `-----`   ", "   J   L    " };
   157|  static const char* const SPLAT[5]   = { "            ", "   .---.    ", "  ( @>@ )   ", " (_______)= ", "   ~~~~~    " };
   158|
   159|  const char* const* P[5] = { SLIP_L, SLIP_R, WOOZY, WOOZY2, SPLAT };
   160|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   161|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   162|  uint8_t beat = (t / 4) % sizeof(SEQ);
   163|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0x041F, X_SHIFT[beat]);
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
   177|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream, dreamy penguin
   178|static void doHeart(uint32_t t) {
   179|  static const char* const DREAMY[5]  = { "   .---.    ", "  ( ^>^ )   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
   180|  static const char* const BLUSH[5]   = { "   .---.    ", "  (#^>^#)   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
   181|  static const char* const EYES_C[5]  = { "   .---.    ", "  (<3><3)   ", " /(     )\\  ", "  `-----`   ", "   J   L    " };
   182|  static const char* const TWIRL[5]   = { "   .---.    ", "  ( @>@ )   ", "/(     )\\   ", "  `-----`   ", "    \\ /     " };
   183|  static const char* const SIGH[5]    = { "   .---.    ", "  ( ->- )   ", " /(  ^  )\\  ", "  `-----`   ", "   J   L    " };
   184|
   185|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   186|  static const uint8_t SEQ[] = {
   187|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   188|  };
   189|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   190|  uint8_t beat = (t / 5) % sizeof(SEQ);
   191|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0x041F);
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
   211|extern "C" void buddy_penguin_render(int cx, int yb, PersonaState st, uint8_t frame) {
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
