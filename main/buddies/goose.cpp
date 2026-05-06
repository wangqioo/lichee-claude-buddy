     1|#include "../buddy_common.h"
     2|#include "../buddy.h"
     3|#include "../buddy_common.h"
     4|#include "../buddy.h"
     5|
     6|#include <string.h>
     7|
     8|// Namespace converted to dispatch function
     9|
    10|// ─── SLEEP ───  ~12s cycle, 6 poses, head tucked under wing
    11|static void doSleep(uint32_t t) {
    12|  static const char* const TUCK[5]    = { "            ", "    __      ", "   /  \\__   ", "  (  zz  )  ", "   `~~~~`   " };
    13|  static const char* const BREATHE[5] = { "            ", "    __      ", "   /  \\__   ", "  (  --  )  ", "   `~~~~`   " };
    14|  static const char* const SNORE[5]   = { "    o O .   ", "    __      ", "   /  \\__   ", "  (  --  )  ", "   `~~~~`   " };
    15|  static const char* const PEEK[5]    = { "            ", "    _o      ", "   /  \\__   ", "  (  --  )  ", "   `~~~~`   " };
    16|  static const char* const SHIFT[5]   = { "            ", "      __    ", "   __/  \\   ", "  (  zz  )  ", "   `~~~~`   " };
    17|  static const char* const HONK_DR[5] = { "    HnK..   ", "    __      ", "   /  \\__   ", "  (  zZ  )  ", "   `~~~~`   " };
    18|
    19|  const char* const* P[6] = { TUCK, BREATHE, SNORE, PEEK, SHIFT, HONK_DR };
    20|  static const uint8_t SEQ[] = {
    21|    0,1,0,1,0,1,2,1,
    22|    0,1,0,3,
    23|    4,4,4,1,
    24|    0,1,2,2,
    25|    0,1,5,1
    26|  };
    27|  uint8_t beat = (t / 5) % sizeof(SEQ);
    28|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF);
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
    45|// ─── IDLE ───  ~14s cycle, 10 poses, swaggering goose
    46|static void doIdle(uint32_t t) {
    47|  static const char* const STAND[5]   = { "            ", "    (>      ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
    48|  static const char* const LOOK_L[5]  = { "            ", "  <)        ", "   ||       ", "  _(__)_    ", "   ^^^^     " };
    49|  static const char* const LOOK_R[5]  = { "            ", "      (>    ", "      ||    ", "  _(__)_    ", "   ^^^^     " };
    50|  static const char* const LOOK_U[5]  = { "    /\\      ", "    (>      ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
    51|  static const char* const BLINK[5]   = { "            ", "    (->     ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
    52|  static const char* const PREEN[5]   = { "            ", "    (v      ", "    |\\__    ", "  _(__)_    ", "   ^^^^     " };
    53|  static const char* const PECK[5]    = { "            ", "            ", "    (>      ", "    || _    ", "  _(__)_    " };
    54|  static const char* const STEP_L[5]  = { "            ", "    (>      ", "    ||      ", "  _(__)_    ", "   ^/ ^     " };
    55|  static const char* const STEP_R[5]  = { "            ", "    (>      ", "    ||      ", "  _(__)_    ", "   ^ \\^     " };
    56|  static const char* const WING_FL[5] = { "            ", "    (>      ", " <==||==>   ", "  _(__)_    ", "   ^^^^     " };
    57|
    58|  const char* const* P[10] = { STAND, LOOK_L, LOOK_R, LOOK_U, BLINK, PREEN, PECK, STEP_L, STEP_R, WING_FL };
    59|  static const uint8_t SEQ[] = {
    60|    0,0,4,0,1,0,2,0,
    61|    7,8,7,8,
    62|    0,0,3,0,4,
    63|    5,5,0,
    64|    6,6,0,0,
    65|    9,9,0,4,0
    66|  };
    67|  uint8_t beat = (t / 5) % sizeof(SEQ);
    68|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF);
    69|}
    70|
    71|// ─── BUSY ───  ~10s cycle, 6 poses + honk ticker
    72|static void doBusy(uint32_t t) {
    73|  static const char* const PATROL_A[5]  = { "            ", "    (>      ", " <==||==>   ", "  _(__)_    ", "   /^ ^\\    " };
    74|  static const char* const PATROL_B[5]  = { "            ", "    (>      ", "  =-||-=    ", "  _(__)_    ", "   ^/ \\^    " };
    75|  static const char* const CHARGE[5]    = { "            ", "      (>>   ", "    _||_    ", "   (___)    ", "   //\\\\     " };
    76|  static const char* const PECK_DN[5]   = { "            ", "            ", "    \\v_     ", "  _(__)_    ", "   ^^^^     " };
    77|  static const char* const HISS[5]      = { "    sss     ", "    (>>>    ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
    78|  static const char* const STOMP[5]     = { "            ", "    (>      ", "  /=||=\\    ", "  _(__)_    ", "  >^^  ^^<  " };
    79|
    80|  const char* const* P[6] = { PATROL_A, PATROL_B, CHARGE, PECK_DN, HISS, STOMP };
    81|  static const uint8_t SEQ[] = {
    82|    0,1,0,1,0,1, 3,3, 0,1,0,1, 2,2, 4,4, 0,1, 5,5,0
    83|  };
    84|  uint8_t beat = (t / 5) % sizeof(SEQ);
    85|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF);
    86|
    87|  static const char* const HONKS[] = { "h  ", "ho ", "hon", "onk", "nk!", "k! ", "!  ", "   " };
    88|  buddySetColor(BUDDY_YEL);
    89|  buddySetCursor(BUDDY_X_CENTER + 22, BUDDY_Y_OVERLAY + 14);
    90|  buddyPrint(HONKS[t % 8]);
    91|}
    92|
    93|// ─── ATTENTION ───  ~8s cycle, 6 poses + ! pulse + HONK overlay
    94|static void doAttention(uint32_t t) {
    95|  static const char* const ALERT[5]   = { "    HONK!   ", "     (>>    ", "     ||     ", "   _(__)_   ", "    ^^^^    " };
    96|  static const char* const SCAN_L[5]  = { "    HONK!   ", "  <<)       ", "    ||      ", "   _(__)_   ", "    ^^^^    " };
    97|  static const char* const SCAN_R[5]  = { "    HONK!   ", "       (>>  ", "      ||    ", "   _(__)_   ", "    ^^^^    " };
    98|  static const char* const RAISE[5]   = { "   HONK!!   ", " <===(>>===>", "     ||     ", "   _(__)_   ", "    ^^^^    " };
    99|  static const char* const LUNGE[5]   = { "  HONK!!!   ", "       (>>> ", "      _||_  ", "    _(__)_  ", "    /^^^\\   " };
   100|  static const char* const GLARE[5]   = { "    HONK!   ", "    (-->    ", "    ||      ", "  _(__)_    ", "  /^ ^^ ^\\  " };
   101|
   102|  const char* const* P[6] = { ALERT, SCAN_L, SCAN_R, RAISE, LUNGE, GLARE };
   103|  static const uint8_t SEQ[] = {
   104|    0,3,0,1,0,2,0,3, 4,4,0,1,2,0, 5,0
   105|  };
   106|  uint8_t beat = (t / 5) % sizeof(SEQ);
   107|  uint8_t pose = SEQ[beat];
   108|  int xOff = (pose == 4) ? ((t & 1) ? 2 : -2) : ((pose == 3) ? ((t & 1) ? 1 : -1) : 0);
   109|  buddyPrintSprite(P[pose], 5, 0, 0xFFFF, xOff);
   110|
   111|  if ((t / 2) & 1) {
   112|    buddySetColor(BUDDY_RED);
   113|    buddySetCursor(BUDDY_X_CENTER - 6, BUDDY_Y_OVERLAY);
   114|    buddyPrint("!");
   115|  }
   116|  if ((t / 3) & 1) {
   117|    buddySetColor(BUDDY_YEL);
   118|    buddySetCursor(BUDDY_X_CENTER + 6, BUDDY_Y_OVERLAY + 4);
   119|    buddyPrint("!");
   120|  }
   121|  if ((t / 4) & 1) {
   122|    buddySetColor(BUDDY_RED);
   123|    buddySetCursor(BUDDY_X_CENTER + 14, BUDDY_Y_OVERLAY + 8);
   124|    buddyPrint("!");
   125|  }
   126|}
   127|
   128|// ─── CELEBRATE ───  ~5.6s cycle, 6 poses + confetti rain + HONK
   129|static void doCelebrate(uint32_t t) {
   130|  static const char* const CROUCH[5]  = { "            ", "    (>      ", "   _||_     ", "  (____)    ", "   ^^^^     " };
   131|  static const char* const JUMP[5]    = { "  HONK!     ", "    (>>     ", " <==||==>   ", "  _(__)_    ", "   /  \\     " };
   132|  static const char* const PEAK[5]    = { " *HONK!HONK*", "    (^^>    ", "<===||===>  ", "  _(__)_    ", "   /  \\     " };
   133|  static const char* const SPIN_L[5]  = { "            ", "  <)        ", "<==||        ", "  _(__)_    ", "   ^^^^     " };
   134|  static const char* const SPIN_R[5]  = { "            ", "       (>   ", "       ||==>", "  _(__)_    ", "   ^^^^     " };
   135|  static const char* const POSE[5]    = { "    \\o/     ", "    (>>     ", " <==||==>   ", " _(____)_   ", "   /^^\\     " };
   136|
   137|  const char* const* P[6] = { CROUCH, JUMP, PEAK, SPIN_L, SPIN_R, POSE };
   138|  static const uint8_t SEQ[] = { 0,1,2,1,0, 3,4,3,4, 0,1,2,1,0, 5,5 };
   139|  static const int8_t Y_SHIFT[] = { 0,-3,-7,-3,0, 0,0,0,0, 0,-3,-7,-3,0, 0,0 };
   140|  uint8_t beat = (t / 3) % sizeof(SEQ);
   141|  buddyPrintSprite(P[SEQ[beat]], 5, Y_SHIFT[beat], 0xFFFF);
   142|
   143|  static const uint16_t cols[] = { BUDDY_YEL, BUDDY_HEART, BUDDY_CYAN, BUDDY_WHITE, BUDDY_GREEN };
   144|  for (int i = 0; i < 7; i++) {
   145|    int phase = (t * 2 + i * 9) % 22;
   146|    int x = BUDDY_X_CENTER - 40 + i * 12;
   147|    int y = BUDDY_Y_OVERLAY - 6 + phase;
   148|    if (y > BUDDY_Y_BASE + 20 || y < 0) continue;
   149|    buddySetColor(cols[i % 5]);
   150|    buddySetCursor(x, y);
   151|    buddyPrint((i + (int)(t/2)) & 1 ? "*" : "o");
   152|  }
   153|}
   154|
   155|// ─── DIZZY ───  ~5.6s cycle, 5 poses + orbiting stars
   156|static void doDizzy(uint32_t t) {
   157|  static const char* const TILT_L[5]  = { "            ", "   (x       ", "   ||\\      ", "  _(__)_    ", "   v^^v     " };
   158|  static const char* const TILT_R[5]  = { "            ", "       x)   ", "      /||   ", "    _(__)_  ", "     v^^v   " };
   159|  static const char* const WOOZY[5]   = { "            ", "    (@      ", "    ||~     ", "  _(__)_    ", "    ~vv~    " };
   160|  static const char* const WOOZY2[5]  = { "            ", "    @)      ", "   ~||      ", "  _(__)_    ", "    ~vv~    " };
   161|  static const char* const STUMBLE[5] = { "            ", "    (X      ", "    /\\      ", " _(____)_   ", "  v^v  v^v  " };
   162|
   163|  const char* const* P[5] = { TILT_L, TILT_R, WOOZY, WOOZY2, STUMBLE };
   164|  static const uint8_t SEQ[] = { 0,1,0,1, 2,3, 0,1,0,1, 4,4, 2,3 };
   165|  static const int8_t X_SHIFT[] = { -3,3,-3,3, 0,0, -3,3,-3,3, 0,0, 0,0 };
   166|  uint8_t beat = (t / 4) % sizeof(SEQ);
   167|  buddyPrintSprite(P[SEQ[beat]], 5, 0, 0xFFFF, X_SHIFT[beat]);
   168|
   169|  static const int8_t OX[] = { 0, 5, 7, 5, 0, -5, -7, -5 };
   170|  static const int8_t OY[] = { -5, -3, 0, 3, 5, 3, 0, -3 };
   171|  uint8_t p1 = t % 8;
   172|  uint8_t p2 = (t + 4) % 8;
   173|  uint8_t p3 = (t + 2) % 8;
   174|  buddySetColor(BUDDY_CYAN);
   175|  buddySetCursor(BUDDY_X_CENTER + OX[p1] - 2, BUDDY_Y_OVERLAY + 6 + OY[p1]);
   176|  buddyPrint("*");
   177|  buddySetColor(BUDDY_YEL);
   178|  buddySetCursor(BUDDY_X_CENTER + OX[p2] - 2, BUDDY_Y_OVERLAY + 6 + OY[p2]);
   179|  buddyPrint("*");
   180|  buddySetColor(BUDDY_PURPLE);
   181|  buddySetCursor(BUDDY_X_CENTER + OX[p3] - 2, BUDDY_Y_OVERLAY + 6 + OY[p3]);
   182|  buddyPrint("+");
   183|}
   184|
   185|// ─── HEART ───  ~10s cycle, 5 poses + rising heart stream
   186|static void doHeart(uint32_t t) {
   187|  static const char* const DREAMY[5]  = { "            ", "    (^>     ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
   188|  static const char* const BLUSH[5]   = { "            ", "   #(^>#    ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
   189|  static const char* const EYES_C[5]  = { "            ", "    (<3>    ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
   190|  static const char* const TWIRL[5]   = { "            ", "    (@>     ", " <==||==>   ", "  _(__)_    ", "   ^^^^     " };
   191|  static const char* const SIGH[5]    = { "    ~~~     ", "    (->     ", "    ||      ", "  _(__)_    ", "   ^^^^     " };
   192|
   193|  const char* const* P[5] = { DREAMY, BLUSH, EYES_C, TWIRL, SIGH };
   194|  static const uint8_t SEQ[] = {
   195|    0,0,1,0, 2,2,0, 1,0,4, 0,0,3,3, 0,1,0,2, 1,0
   196|  };
   197|  static const int8_t Y_BOB[] = { 0,-1,0,-1, 0,-1,0, -1,0,0, -1,0,0,0, -1,0,-1,0, -1,0 };
   198|  uint8_t beat = (t / 5) % sizeof(SEQ);
   199|  buddyPrintSprite(P[SEQ[beat]], 5, Y_BOB[beat], 0xFFFF);
   200|
   201|  buddySetColor(BUDDY_HEART);
   202|  for (int i = 0; i < 5; i++) {
   203|    int phase = (t + i * 4) % 16;
   204|    int y = BUDDY_Y_OVERLAY + 16 - phase;
   205|    if (y < -2 || y > BUDDY_Y_BASE) continue;
   206|    int x = BUDDY_X_CENTER - 20 + i * 8 + ((phase / 3) & 1) * 2 - 1;
   207|    buddySetCursor(x, y);
   208|    buddyPrint("v");
   209|  }
   210|}
   211|
   212|
   213|
   214|extern "C" void buddy_goose_render(int cx, int yb, PersonaState st, uint8_t frame) {
   215|    uint32_t t = frame;
   216|    switch(st) {
   217|        case P_SLEEP:      doSleep(t); break;
   218|        case P_IDLE:       doIdle(t); break;
   219|        case P_BUSY:       doBusy(t); break;
   220|        case P_ATTENTION:  doAttention(t); break;
   221|        case P_CELEBRATE:  doCelebrate(t); break;
   222|        case P_DIZZY:      doDizzy(t); break;
   223|        case P_HEART:      doHeart(t); break;
   224|        default: break;
   225|    }
   226|}
   227|
