enum
{
    NPC_CHESS_SQUARE_WHITE              = 17208,
    NPC_CHESS_SQUARE_BLACK              = 17305,

    NPC_FAKE_SQUARE_WHITE               = 17317,
    NPC_FAKE_SQUARE_BLACK               = 17316,

    NPC_WHITE_KING                      = 21684,
    NPC_WHITE_QUEEN                     = 21683,
    NPC_WHITE_BISHOP                    = 21682,
    NPC_WHITE_KNIGHT                    = 21664,
    NPC_WHITE_ROOK                      = 21160,
    NPC_WHITE_PAWN                      = 17211,

    NPC_BLACK_KING                      = 21752,
    NPC_BLACK_QUEEN                     = 21750,
    NPC_BLACK_BISHOP                    = 21747,
    NPC_BLACK_KNIGHT                    = 21748,
    NPC_BLACK_ROOK                      = 21726,
    NPC_BLACK_PAWN                      = 17469,

    NPC_STATUS_BAR_PIECE                = 22519,
    NPC_STATUS_BAR_CONTROLLER           = 22520,

    NPC_VICTORY_TOOL                    = 22523,
    NPC_VICTORY_CONTROLLER              = 22524,

    TYPE_BOARD_POSITION_HORIZONTAL      = 100,
    TYPE_BOARD_POSITION_VERTICAL        = 101,
    DATA_FAKE_SQUARE_OFFSET             = 100,

    TYPE_DIAGONAL_MAX_MOVE              = 102,
    TYPE_STRAIGHT_MAX_MOVE              = 103,

    TYPE_INITIAL_SQUARE_GUID            = 105,
    TYPE_SQUARE_GUID                    = 106,
    TYPE_PIECE_GUID                     = 107,

    TYPE_PIECE_FACING                   = 107,
    DATA_FACING_NONE                    = 99,
    DATA_HORIZONTAL_FACING_LEFT         = 100,
    DATA_HORIZONTAL_FACING_RIGHT        = 101,
    DATA_VERTICAL_FACING_LEFT           = 102,
    DATA_VERTICAL_FACING_RIGHT          = 103,

    TYPE_SQUARE_STATE                   = 104,
    DATA_SQUARE_OCCUPIED                = 100,
    DATA_SQUARE_FREE                    = 101,

    TYPE_VALID_ATTACK_TARGET            = 110,
    DATA_TARGET_VALID                   = 100,
    DATA_TARGET_INVALID                 = 101,

    TYPE_CHESS_GAME                     = 120,
    CHESS_GAME_STARTED                  = 100,
    CHESS_GAME_FINISHED                 = 101,

    ACTION_PREPARE_FOR_GAME             = -101,
    ACTION_AI_CONTROLL                  = -102,
    ACTION_TRIGGER_MELEE_ATTACK         = -103,
    ACTION_FINISH_GAME                  = -104,
    ACTION_AI_WIN                       = -105,
    ACTION_PLAYER_WIN                   = -106,
    ACTION_RELOAD_GAME                  = -107,

    TYPE_PIECE_COLOR                    = 111,
    DATA_COLOR_WHITE                    = 100,
    DATA_COLOR_BLACK                    = 200,

    TYPE_PIECE_IMPORTANCE               = 200,
    PIECE_TYPE_KING                     = 106,
    PIECE_TYPE_QUEEN                    = 105,
    PIECE_TYPE_BISHOP                   = 104,
    PIECE_TYPE_KNIGHT                   = 103,
    PIECE_TYPE_ROOK                     = 102,
    PIECE_TYPE_PAWN                     = 101,
    PIECE_TYPE_NONE                     = 100,

    RESULT_ENEMY_NOT_FOUND              = 1,
    RESULT_ENEMY_FOUND                  = 2,
    RESULT_UPDATE_FACING                = 3,

    MEIDVH_SAY_CHESS_BEGIN              = 1,
    MEIDVH_SAY_CHESS_MEDIVH_CHEATS      = 2,
    MEIDVH_SAY_CHESS_PAWN_TAKEN         = 3,
    MEIDVH_SAY_CHESS_ROOK_TAKEN         = 4,
    MEIDVH_SAY_CHESS_BISHOP_TAKEN       = 5,
    MEIDVH_SAY_CHESS_KNIGHT_TAKEN       = 6,
    MEIDVH_SAY_CHESS_QUEEN_TAKEN        = 7,
    MEIDVH_SAY_CHESS_PLAYER_CHECK       = 8,
    MEIDVH_SAY_CHESS_PLAYER_CHECKMATE   = 9,
    MEIDVH_SAY_CHESS_PAWN_LOST          = 10,
    MEIDVH_SAY_CHESS_ROOK_LOST          = 11,
    MEIDVH_SAY_CHESS_BISHOP_LOST        = 12,
    MEIDVH_SAY_CHESS_KNIGHT_LOST        = 13,
    MEIDVH_SAY_CHESS_QUEEN_LOST         = 14,
    MEIDVH_SAY_CHESS_MEDIVH_CHECK       = 15,
    MEIDVH_SAY_CHESS_MEDIVH_CHECKMATE   = 16,

    EMOTE_DOOR_OPEN                     = 1,
};

struct ChessSpawn
{
    uint32 entry;
    Position spawnPos;
};

static const ChessSpawn ChessBoard[8][8] =
{
    {
        { NPC_CHESS_SQUARE_BLACK, { -11108.099609f, -1873.000000f, 220.750000f, 0.785398f } },
        { NPC_CHESS_SQUARE_WHITE, { -11103.900391f, -1869.609985f, 220.750000f, 2.286380f } },
        { NPC_CHESS_SQUARE_BLACK, { -11099.400391f, -1866.130005f, 220.750000f, 3.368480f } },
        { NPC_CHESS_SQUARE_WHITE, { -11095.099609f, -1862.719971f, 220.750000f, 6.003930f } },
        { NPC_CHESS_SQUARE_BLACK, { -11090.700195f, -1859.150024f, 220.750000f, 2.007130f } },
        { NPC_CHESS_SQUARE_WHITE, { -11086.599609f, -1855.979980f, 220.750000f, 1.972220f } },
        { NPC_CHESS_SQUARE_BLACK, { -11082.099609f, -1852.359985f, 220.750000f, 4.049160f } },
        { NPC_CHESS_SQUARE_WHITE, { -11077.700195f, -1848.770020f, 220.750000f, 3.298670f } },
    },
    {
        { NPC_CHESS_SQUARE_WHITE, { -11104.500000f, -1877.589966f, 220.750000f, 5.846850f } },
        { NPC_CHESS_SQUARE_BLACK, { -11100.200195f, -1874.089966f, 220.750000f, 2.792530f } },
        { NPC_CHESS_SQUARE_WHITE, { -11095.799805f, -1870.510010f, 220.750000f, 4.520400f } },
        { NPC_CHESS_SQUARE_BLACK, { -11091.500000f, -1867.239990f, 220.750000f, 4.188790f } },
        { NPC_CHESS_SQUARE_WHITE, { -11087.299805f, -1863.819946f, 220.750000f, 3.316130f } },
        { NPC_CHESS_SQUARE_BLACK, { -11082.900391f, -1860.250000f, 220.750000f, 6.213370f } },
        { NPC_CHESS_SQUARE_WHITE, { -11078.500000f, -1856.739990f, 220.750000f, 2.548180f } },
        { NPC_CHESS_SQUARE_BLACK, { -11074.200195f, -1853.420044f, 220.750000f, 1.117010f } },
    },
    {
        { NPC_CHESS_SQUARE_BLACK, { -11101.099609f, -1881.790039f, 220.750000f, 1.727880f } },
        { NPC_CHESS_SQUARE_WHITE, { -11096.900391f, -1878.589966f, 220.750000f, 4.520400f } },
        { NPC_CHESS_SQUARE_BLACK, { -11092.400391f, -1874.939941f, 220.750000f, 3.473210f } },
        { NPC_CHESS_SQUARE_WHITE, { -11088.099609f, -1871.640015f, 220.750000f, 1.343900f } },
        { NPC_CHESS_SQUARE_BLACK, { -11083.799805f, -1868.079956f, 220.750000f, 1.343900f } },
        { NPC_CHESS_SQUARE_WHITE, { -11079.500000f, -1864.819946f, 220.750000f, 0.261799f } },
        { NPC_CHESS_SQUARE_BLACK, { -11075.099609f, -1861.150024f, 220.750000f, 3.822270f } },
        { NPC_CHESS_SQUARE_WHITE, { -11070.700195f, -1857.739990f, 220.750000f, 4.118980f } },
    },
    {
        { NPC_CHESS_SQUARE_WHITE, { -11097.700195f, -1886.260010f, 220.750000f, 4.537860f } },
        { NPC_CHESS_SQUARE_BLACK, { -11093.200195f, -1882.829956f, 220.750000f, 0.209440f } },
        { NPC_CHESS_SQUARE_WHITE, { -11088.900391f, -1879.380005f, 220.750000f, 4.607670f } },
        { NPC_CHESS_SQUARE_BLACK, { -11084.599609f, -1875.890015f, 220.750000f, 1.239180f } },
        { NPC_CHESS_SQUARE_WHITE, { -11080.400391f, -1872.599976f, 220.750000f, 0.698132f } },
        { NPC_CHESS_SQUARE_BLACK, { -11076.000000f, -1869.010010f, 220.750000f, 5.201080f } },
        { NPC_CHESS_SQUARE_WHITE, { -11071.599609f, -1865.489990f, 220.750000f, 0.174533f } },
        { NPC_CHESS_SQUARE_BLACK, { -11067.299805f, -1862.069946f, 220.750000f, 1.431170f } },
    },
    {
        { NPC_CHESS_SQUARE_BLACK, { -11094.000000f, -1890.540039f, 220.750000f, 3.298670f } },
        { NPC_CHESS_SQUARE_WHITE, { -11089.700195f, -1887.130005f, 220.750000f, 1.151920f } },
        { NPC_CHESS_SQUARE_BLACK, { -11085.400391f, -1883.670044f, 220.750000f, 4.136430f } },
        { NPC_CHESS_SQUARE_WHITE, { -11081.099609f, -1880.390015f, 220.750000f, 5.794490f } },
        { NPC_CHESS_SQUARE_BLACK, { -11076.900391f, -1876.869995f, 220.750000f, 4.834560f } },
        { NPC_CHESS_SQUARE_WHITE, { -11072.599609f, -1873.530029f, 220.750000f, 5.480330f } },
        { NPC_CHESS_SQUARE_BLACK, { -11068.299805f, -1869.969971f, 220.750000f, 0.558505f } },
        { NPC_CHESS_SQUARE_WHITE, { -11063.700195f, -1866.280029f, 220.750000f, 2.844890f } },
    },
    {
        { NPC_CHESS_SQUARE_WHITE, { -11090.599609f, -1895.089966f, 220.750000f, 0.959931f } },
        { NPC_CHESS_SQUARE_BLACK, { -11086.299805f, -1891.520020f, 220.750000f, 1.378810f } },
        { NPC_CHESS_SQUARE_WHITE, { -11081.900391f, -1888.130005f, 220.750000f, 4.241150f } },
        { NPC_CHESS_SQUARE_BLACK, { -11077.700195f, -1884.589966f, 220.750000f, 2.076940f } },
        { NPC_CHESS_SQUARE_WHITE, { -11073.599609f, -1881.380005f, 220.750000f, 4.084070f } },
        { NPC_CHESS_SQUARE_BLACK, { -11069.000000f, -1877.699951f, 220.750000f, 4.677480f } },
        { NPC_CHESS_SQUARE_WHITE, { -11064.799805f, -1874.160034f, 220.750000f, 3.385940f } },
        { NPC_CHESS_SQUARE_BLACK, { -11060.400391f, -1870.949951f, 220.750000f, 0.715585f } },
    },
    {
        { NPC_CHESS_SQUARE_BLACK, { -11087.200195f, -1899.449951f, 220.750000f, 0.837758f } },
        { NPC_CHESS_SQUARE_WHITE, { -11082.900391f, -1895.979980f, 220.750000f, 3.001970f } },
        { NPC_CHESS_SQUARE_BLACK, { -11078.400391f, -1892.410034f, 220.750000f, 4.084070f } },
        { NPC_CHESS_SQUARE_WHITE, { -11074.200195f, -1889.079956f, 220.750000f, 2.548180f } },
        { NPC_CHESS_SQUARE_BLACK, { -11069.799805f, -1885.699951f, 220.750000f, 5.148720f } },
        { NPC_CHESS_SQUARE_WHITE, { -11065.500000f, -1882.130005f, 220.750000f, 5.585050f } },
        { NPC_CHESS_SQUARE_BLACK, { -11061.099609f, -1878.729980f, 220.750000f, 2.879790f } },
        { NPC_CHESS_SQUARE_WHITE, { -11056.799805f, -1875.300049f, 220.750000f, 5.323250f } },
    },
    {
        { NPC_CHESS_SQUARE_WHITE, { -11083.700195f, -1903.790039f, 220.750000f, 5.550150f } },
        { NPC_CHESS_SQUARE_BLACK, { -11079.000000f, -1900.400024f, 220.750000f, 3.368480f } },
        { NPC_CHESS_SQUARE_WHITE, { -11075.000000f, -1896.920044f, 220.750000f, 1.797690f } },
        { NPC_CHESS_SQUARE_BLACK, { -11070.599609f, -1893.530029f, 220.750000f, 0.890118f } },
        { NPC_CHESS_SQUARE_WHITE, { -11066.500000f, -1890.109985f, 220.750000f, 6.195920f } },
        { NPC_CHESS_SQUARE_BLACK, { -11062.099609f, -1886.589966f, 220.750000f, 6.056290f } },
        { NPC_CHESS_SQUARE_WHITE, { -11057.700195f, -1883.020020f, 220.750000f, 3.281220f } },
        { NPC_CHESS_SQUARE_BLACK, { -11053.400391f, -1879.780029f, 220.750000f, 0.959931f } },
    },
};

static const ChessSpawn FakeSquare[4][8] =
{
    // Additional vertical row, before vertical row 0
    {
        { NPC_FAKE_SQUARE_WHITE, { -11111.400391f, -1868.640015f, 221.153000f, 0.837758f } },
        { NPC_FAKE_SQUARE_BLACK, { -11107.200195f, -1865.380005f, 221.153000f, 4.136430f } },
        { NPC_FAKE_SQUARE_WHITE, { -11102.799805f, -1861.800049f, 221.153000f, 1.378810f } },
        { NPC_FAKE_SQUARE_BLACK, { -11098.599609f, -1858.260010f, 221.153000f, 4.834560f } },
        { NPC_FAKE_SQUARE_WHITE, { -11094.299805f, -1854.829956f, 221.153000f, 2.076940f } },
        { NPC_FAKE_SQUARE_BLACK, { -11089.900391f, -1851.280029f, 221.153000f, 0.558505f } },
        { NPC_FAKE_SQUARE_WHITE, { -11085.400391f, -1847.839966f, 221.153000f, 4.677480f } },
        { NPC_FAKE_SQUARE_BLACK, { -11081.299805f, -1844.119995f, 221.153000f, 0.715585f } },
    },
    // Additional vertical row, after vertical row 7
    {
        { NPC_FAKE_SQUARE_BLACK, { -11079.900391f, -1909.060059f, 221.153000f, 6.056290f } },
        { NPC_FAKE_SQUARE_WHITE, { -11075.299805f, -1905.589966f, 221.153000f, 6.056290f } },
        { NPC_FAKE_SQUARE_BLACK, { -11070.799805f, -1901.930054f, 221.153000f, 0.959931f } },
        { NPC_FAKE_SQUARE_WHITE, { -11066.200195f, -1898.500000f, 221.153000f, 3.368480f } },
        { NPC_FAKE_SQUARE_BLACK, { -11062.000000f, -1895.160034f, 221.153000f, 2.879790f } },
        { NPC_FAKE_SQUARE_WHITE, { -11057.900391f, -1891.619995f, 221.153000f, 0.209440f } },
        { NPC_FAKE_SQUARE_BLACK, { -11053.500000f, -1888.030029f, 221.153000f, 5.148720f } },
        { NPC_FAKE_SQUARE_WHITE, { -11049.299805f, -1884.640015f, 221.153000f, 3.298670f } },
    },
    // Additional horizontal row, before vertical row 0
    {
        { NPC_FAKE_SQUARE_WHITE, { -11112.200195f, -1876.189941f, 221.153000f, 4.084070f } },
        { NPC_FAKE_SQUARE_BLACK, { -11109.200195f, -1880.689941f, 221.153000f, 0.209440f } },
        { NPC_FAKE_SQUARE_WHITE, { -11105.200195f, -1884.930054f, 221.153000f, 5.148720f } },
        { NPC_FAKE_SQUARE_BLACK, { -11101.900391f, -1889.219971f, 221.153000f, 1.239180f } },
        { NPC_FAKE_SQUARE_WHITE, { -11098.200195f, -1893.939941f, 221.153000f, 2.879790f } },
        { NPC_FAKE_SQUARE_BLACK, { -11094.799805f, -1898.189941f, 221.153000f, 5.201080f } },
        { NPC_FAKE_SQUARE_WHITE, { -11091.200195f, -1902.609985f, 221.153000f, 0.959931f } },
        { NPC_FAKE_SQUARE_BLACK, { -11088.000000f, -1907.130005f, 221.153000f, 1.431170f } },
    },
    // Additional horizontal row, after vertical row 7
    {
        { NPC_FAKE_SQUARE_BLACK, { -11072.900391f, -1845.180054f, 221.153000f, 4.677480f } },
        { NPC_FAKE_SQUARE_WHITE, { -11069.400391f, -1849.630005f, 221.153000f, 0.715585f } },
        { NPC_FAKE_SQUARE_BLACK, { -11065.900391f, -1853.800049f, 221.153000f, 2.076940f } },
        { NPC_FAKE_SQUARE_WHITE, { -11062.200195f, -1857.969971f, 221.153000f, 0.558505f } },
        { NPC_FAKE_SQUARE_BLACK, { -11058.500000f, -1862.780029f, 221.153000f, 1.378810f } },
        { NPC_FAKE_SQUARE_WHITE, { -11055.099609f, -1866.750000f, 221.153000f, 4.834560f } },
        { NPC_FAKE_SQUARE_BLACK, { -11051.400391f, -1871.589966f, 221.153000f, 0.837758f } },
        { NPC_FAKE_SQUARE_WHITE, { -11048.099609f, -1875.609985f, 221.153000f, 4.136430f } },
    },
};

static const ChessSpawn Pieces[4][8] =
{
    // Alliance (White)
    {
        { NPC_WHITE_ROOK,   { -11107.900391f, -1873.030029f, 220.751007f, 0.715585f } },
        { NPC_WHITE_KNIGHT, { -11104.599609f, -1877.510010f, 220.751007f, 0.680678f } },
        { NPC_WHITE_BISHOP, { -11101.000000f, -1881.930054f, 220.751007f, 0.663225f } },
        { NPC_WHITE_QUEEN,  { -11097.500000f, -1886.199951f, 220.751007f, 0.785398f } },
        { NPC_WHITE_KING,   { -11093.799805f, -1890.469971f, 220.751007f, 0.698132f } },
        { NPC_WHITE_BISHOP, { -11090.599609f, -1894.989990f, 220.751007f, 0.628318f } },
        { NPC_WHITE_KNIGHT, { -11086.900391f, -1899.180054f, 220.751007f, 0.733038f } },
        { NPC_WHITE_ROOK,   { -11083.200195f, -1903.349976f, 220.750000f, 0.663225f } },
    },
    {
        { NPC_WHITE_PAWN,   { -11103.700195f, -1869.469971f, 220.751007f, 0.698132f } },
        { NPC_WHITE_PAWN,   { -11100.200195f, -1873.869995f, 220.751007f, 0.645772f } },
        { NPC_WHITE_PAWN,   { -11096.700195f, -1878.410034f, 220.751007f, 0.663225f } },
        { NPC_WHITE_PAWN,   { -11093.299805f, -1882.729980f, 220.751007f, 0.663225f } },
        { NPC_WHITE_PAWN,   { -11089.700195f, -1887.109985f, 220.751007f, 0.715585f } },
        { NPC_WHITE_PAWN,   { -11086.299805f, -1891.319946f, 220.751007f, 0.645772f } },
        { NPC_WHITE_PAWN,   { -11082.700195f, -1895.739990f, 220.751007f, 0.663225f } },
        { NPC_WHITE_PAWN,   { -11079.299805f, -1900.229980f, 220.750000f, 0.663225f } },
    },
    // Horde (Black)
    {
        { NPC_BLACK_PAWN,   { -11082.000000f, -1852.189941f, 220.751007f, 3.804820f } },
        { NPC_BLACK_PAWN,   { -11078.500000f, -1856.989990f, 220.751007f, 3.892080f } },
        { NPC_BLACK_PAWN,   { -11075.000000f, -1861.290039f, 220.751007f, 3.735000f } },
        { NPC_BLACK_PAWN,   { -11071.700195f, -1865.530029f, 220.751007f, 3.822270f } },
        { NPC_BLACK_PAWN,   { -11068.099609f, -1869.959961f, 220.751007f, 3.892080f } },
        { NPC_BLACK_PAWN,   { -11064.700195f, -1874.339966f, 220.751007f, 3.839720f } },
        { NPC_BLACK_PAWN,   { -11061.299805f, -1878.630005f, 220.751007f, 3.909540f } },
        { NPC_BLACK_PAWN,   { -11057.599609f, -1883.089966f, 220.751007f, 3.804820f } },
    },
    {
        { NPC_BLACK_ROOK,   { -11077.700195f, -1848.790039f, 220.751007f, 3.909540f } },
        { NPC_BLACK_KNIGHT, { -11074.299805f, -1853.260010f, 220.751007f, 3.735000f } },
        { NPC_BLACK_BISHOP, { -11070.900391f, -1857.750000f, 220.751007f, 3.839720f } },
        { NPC_BLACK_QUEEN,  { -11067.599609f, -1861.939941f, 220.751007f, 3.839720f } },
        { NPC_BLACK_KING,   { -11063.599609f, -1866.359985f, 220.751007f, 3.822270f } },
        { NPC_BLACK_BISHOP, { -11060.299805f, -1870.900024f, 220.751007f, 3.804820f } },
        { NPC_BLACK_KNIGHT, { -11056.900391f, -1875.290039f, 220.751007f, 3.665190f } },
        { NPC_BLACK_ROOK,   { -11053.500000f, -1879.719971f, 220.751007f, 4.014260f } },
    },
};

const Position StatusBarPieceWhite[2][16] =
{
    // Black
    {
        { -11083.000000f, -1842.020020f, 221.153000f, 5.183630f },
        { -11081.200195f, -1843.939941f, 221.153000f, 5.183630f },
        { -11083.500000f, -1845.859985f, 221.153000f, 5.218530f },
        { -11085.200195f, -1843.790039f, 221.153000f, 5.218530f },
        { -11085.700195f, -1847.599976f, 221.153000f, 5.235990f },
        { -11087.200195f, -1845.479980f, 221.153000f, 5.235990f },
        { -11088.000000f, -1849.349976f, 221.153000f, 5.270900f },
        { -11089.500000f, -1847.219971f, 221.153000f, 5.270900f },
        { -11090.200195f, -1851.050049f, 221.153000f, 5.305800f },
        { -11091.700195f, -1848.989990f, 221.153000f, 5.305800f },
        { -11092.299805f, -1852.770020f, 221.153000f, 5.323250f },
        { -11093.799805f, -1850.650024f, 221.153000f, 5.323250f },
        { -11094.500000f, -1854.520020f, 221.153000f, 5.358160f },
        { -11096.099609f, -1852.390015f, 221.153000f, 5.358160f },
        { -11096.599609f, -1856.270020f, 221.153000f, 5.393070f },
        { -11098.299805f, -1854.160034f, 221.153000f, 5.393070f },
    },
    // White
    {
        { -11080.099609f, -1908.290039f, 221.153000f, 2.024580f },
        { -11078.500000f, -1910.449951f, 221.153000f, 2.024580f },
        { -11077.900391f, -1906.579956f, 221.153000f, 2.059490f },
        { -11076.299805f, -1908.719971f, 221.153000f, 2.059490f },
        { -11075.799805f, -1904.800049f, 221.153000f, 2.076940f },
        { -11074.099609f, -1906.989990f, 221.153000f, 2.094390f },
        { -11073.599609f, -1903.199951f, 221.153000f, 2.111850f },
        { -11071.900391f, -1905.199951f, 221.153000f, 2.111850f },
        { -11071.400391f, -1901.439941f, 221.153000f, 2.146750f },
        { -11069.700195f, -1903.489990f, 221.153000f, 2.146750f },
        { -11069.200195f, -1899.680054f, 221.153000f, 2.181660f },
        { -11067.599609f, -1901.780029f, 221.153000f, 2.181660f },
        { -11067.000000f, -1897.890015f, 221.153000f, 2.216570f },
        { -11065.299805f, -1900.089966f, 221.153000f, 2.216570f },
        { -11064.700195f, -1896.189941f, 221.153000f, 2.251480f },
        { -11063.200195f, -1898.310059f, 221.153000f, 2.251480f },
    }
};

const Position StatusBarController[2] =
{
    // Controller Black
    { -11076.700195f, -1842.369995f, 221.153f, 0.62832f },
    // Controller White
    { -11084.900391f, -1911.709961f, 221.153f, 0.10472f },
};

const Position VictoryToolSP[10] =
{
    { -11106.001011f, -1897.849976f, 221.153f, 0.9250f },
    { -11107.599609f, -1895.819946f, 221.153f, 4.2062f },
    { -11102.700195f, -1902.150024f, 221.153f, 2.7576f },
    { -11099.400391f, -1905.849976f, 221.153f, 2.9147f },
    { -11095.700195f, -1910.800049f, 221.153f, 0.1047f },
    { -11094.001011f, -1913.310059f, 221.153f, 4.5204f },
    { -11109.400391f, -1893.699951f, 221.153f, 3.8048f },
    { -11104.400391f, -1900.050049f, 221.153f, 5.5676f },
};

const Position VictoryControllerSP = { -11114.299805f, -1885.199951f, 221.153f, 1.3090f };

class ChessGame
{
    public:
        ChessGame(InstanceScript* instance)
            : m_instance(instance)
            , m_aiColor(0)
            , gameInProgress(false)
            , aiAsPlayer(false)
        {
            FillChessBoard();
        }

        ~ChessGame() { }

        void FillChessBoard();

        void ClearBoard();

        void ReloadChessGame();

        bool IsMoveAllowed(Unit* piece, Unit* square);

        bool IsSquareOccupied(ObjectGuid squareGUID);

        void AdjustPieceFacing(Unit* piece, Unit* currSquare, Unit* prevSquare);

        bool UpdatePieceFacing(Unit* piece, Unit* faceSquare);

        bool PieceCanAttackMelee(Unit* attackerPiece, Unit* targetPiece);

        bool IsGameInProgress() const { return gameInProgress; }

        void RegisterPlayerForGame(Unit* player, Unit* piece);

        void SetAIAsPlayer(bool aiPlayer) { aiAsPlayer = aiPlayer; }

        bool PlayerCanControllPiece(Player* player, Creature* piece, bool king);

        bool MovePieceToBetterPosition(Unit* piece, uint8 pieceType);

        uint8 CheckNearbyEnemyAndUpdateFacing(Unit* piece);

        bool IsPiecesHostile(Unit* pieceA, Unit* pieceB);

        Unit* GetBestHealTargetForBishop(Unit* bishop) const;

        Unit* GetBestDamageTargetForQueen(Unit* queen, float dist) const;

        void EventPieceDied(Unit* piece);

        void FinishGame(uint8 color);

        uint8 const GetAICollor() const { return m_aiColor; }

    private:
        typedef std::map<ObjectGuid, uint8> ChessPlayerMap;

        ChessPlayerMap chessPlayers;

        InstanceScript* m_instance;
        ObjectGuid m_chessBoardGUID[8][8];
        ObjectGuid m_pieceGUID[4][8];
        ObjectGuid m_fakeSquareGUID[4][8];

        ObjectGuid m_statusBarPieceGUID[2][16];
        ObjectGuid m_statusBarControllerGUID[2];
        uint8 m_statusBarCounter[2];

        uint8 m_aiColor;

        bool gameInProgress;
        bool aiAsPlayer;
};

class ChessEventMgr
{
    public:
        ChessEventMgr() { }

        ~ChessEventMgr()
        {
            for (auto itr : games)
                delete itr.second;
        }

        void RegisterGame(InstanceScript* instance)
        {
            if (games.find(instance) == games.end())
            {
                ChessGame* game = new ChessGame(instance);
                games.insert(std::make_pair(instance, game));
            }
        }

        void CloseGame(InstanceScript* instance)
        {
            auto itr = games.find(instance);

            if (itr != games.end())
            {
                delete itr->second;
                games.erase(itr);
            }
        }

        ChessGame* GetGame(InstanceScript* instance)
        {
            auto itr = games.find(instance);

            if (itr == games.end())
                return NULL;

            return itr->second;
        }

        static ChessEventMgr* instance()
        {
            static ChessEventMgr mgr;
            return &mgr;
        }

    private:
        typedef std::map<InstanceScript*, ChessGame*> GamesMap;

        GamesMap games;
};

#define sChessEventMgr ChessEventMgr::instance()
