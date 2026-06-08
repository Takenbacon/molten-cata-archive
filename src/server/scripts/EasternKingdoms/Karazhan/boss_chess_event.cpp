#include "ScriptMgr.h"
#include "CreatureTextMgr.h"
#include "boss_chess_event.h"
#include "karazhan.h"

void ChessGame::FillChessBoard()
{
    for (uint8 i = 0; i < 8; ++i)
    {
        for (uint8 j = 0; j < 8; ++j)
        {
            if (Creature* square = m_instance->instance->SummonCreature(ChessBoard[i][j].entry, ChessBoard[i][j].spawnPos))
            {
                m_chessBoardGUID[i][j] = square->GetGUID();

                if (square->IsAIEnabled())
                {
                    square->AI()->SetData(TYPE_BOARD_POSITION_VERTICAL, i);
                    square->AI()->SetData(TYPE_BOARD_POSITION_HORIZONTAL, j);
                }
            }
        }
    }

    for (uint8 i = 0; i < 2; ++i)
    {
        for (uint8 j = 0; j < 8; ++j)
        {
            if (Creature* piece = m_instance->instance->SummonCreature(Pieces[i][j].entry, Pieces[i][j].spawnPos))
            {
                m_pieceGUID[i][j] = piece->GetGUID();

                if (piece->IsAIEnabled())
                {
                    piece->AI()->SetGUID(m_chessBoardGUID[j][i], TYPE_INITIAL_SQUARE_GUID);
                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_RIGHT);
                }

                if (Unit* square = m_instance->instance->GetCreature(m_chessBoardGUID[j][i]))
                {
                    if (square->IsAIEnabled())
                    {
                        square->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_OCCUPIED);
                        square->GetAI()->SetGUID(m_pieceGUID[i][j], TYPE_PIECE_GUID);
                    }
                }
            }
        }
    }

    for (uint8 i = 2; i < 4; ++i)
    {
        for (uint8 j = 0; j < 8; ++j)
        {
            if (Creature* piece = m_instance->instance->SummonCreature(Pieces[i][j].entry, Pieces[i][j].spawnPos))
            {
                m_pieceGUID[i][j] = piece->GetGUID();

                if (piece->IsAIEnabled())
                {
                    piece->AI()->SetGUID(m_chessBoardGUID[j][i + 4], TYPE_INITIAL_SQUARE_GUID);
                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_LEFT);
                }

                if (Unit* square = m_instance->instance->GetCreature(m_chessBoardGUID[j][i + 4]))
                {
                    if (square->IsAIEnabled())
                    {
                        square->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_OCCUPIED);
                        square->GetAI()->SetGUID(m_pieceGUID[i][j], TYPE_PIECE_GUID);
                    }
                }
            }
        }
    }

    for (uint8 i = 0; i < 4; ++i)
    {
        for (uint8 j = 0; j < 8; ++j)
        {
            if (Creature* fakeSquare = m_instance->instance->SummonCreature(FakeSquare[i][j].entry, FakeSquare[i][j].spawnPos))
            {
                m_fakeSquareGUID[i][j] = fakeSquare->GetGUID();

                if (fakeSquare->IsAIEnabled())
                {
                    // Used only to ajust facing
                    fakeSquare->AI()->SetData(TYPE_BOARD_POSITION_VERTICAL, DATA_FAKE_SQUARE_OFFSET + i);
                    fakeSquare->AI()->SetData(TYPE_BOARD_POSITION_HORIZONTAL, j);
                }
            }
        }
    }

    for (uint8 i = 0; i < 2; ++i)
    {
        m_statusBarCounter[i] = 0;

        if (Creature* controller = m_instance->instance->SummonCreature(NPC_STATUS_BAR_CONTROLLER, StatusBarController[i]))
            m_statusBarControllerGUID[i] = controller->GetGUID();

        for (uint8 j = 0; j < 16; ++j)
            if (Creature* piece = m_instance->instance->SummonCreature(NPC_STATUS_BAR_PIECE, StatusBarPieceWhite[i][j]))
                m_statusBarPieceGUID[i][j] = piece->GetGUID();
    }
}

void ChessGame::ClearBoard()
{
    for (uint8 i = 0; i < 8; ++i)
        for (uint8 j = 0; j < 8; ++j)
            m_instance->DespawnCreature(m_chessBoardGUID[i][j]);

    for (uint8 i = 0; i < 4; ++i)
        for (uint8 j = 0; j < 8; ++j)
            m_instance->DespawnCreature(m_fakeSquareGUID[i][j]);

    for (uint8 i = 0; i < 4; ++i)
        for (uint8 j = 0; j < 8; ++j)
            m_instance->DespawnCreature(m_pieceGUID[i][j]);

    for (uint8 i = 0; i < 2; ++i)
    {
        m_instance->DespawnCreature(m_statusBarControllerGUID[i]);

        for (uint8 j = 0; j < 16; ++j)
            m_instance->DespawnCreature(m_statusBarPieceGUID[i][j]);
    }
}

void ChessGame::ReloadChessGame()
{
    ClearBoard();
    FillChessBoard();
    chessPlayers.clear();
    gameInProgress = false;
}

bool ChessGame::IsSquareOccupied(ObjectGuid squareGUID)
{
    if (Unit* square = m_instance->instance->GetCreature(squareGUID))
        if (square->IsAIEnabled())
            return (square->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_OCCUPIED);

    return true;
}

bool ChessGame::IsMoveAllowed(Unit* piece, Unit* nextSquare)
{
    if (piece->IsAIEnabled() && nextSquare->IsAIEnabled())
    {
        if (nextSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_OCCUPIED)
            return false;

        if (Unit* currSquare = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID)))
        {
            if (currSquare->IsAIEnabled())
            {
                uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                uint8 nextVerticalIndex = nextSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 nextHorizontalIndex = nextSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                // Straight movement
                if (currVerticalIndex == nextVerticalIndex || currHorizontalIndex == nextHorizontalIndex)
                {
                    // Vertical movement
                    if (currVerticalIndex == nextVerticalIndex)
                    {
                        if (currHorizontalIndex > nextHorizontalIndex)
                        {
                            uint8 diffIndex = currHorizontalIndex - nextHorizontalIndex;

                            // Next square is neighbor of current square, movement would be direct, availability of movement already checked
                            if (diffIndex == 1)
                                return true;

                            // Next square isn't neighbor of current square, check if piece able to move of such distance
                            if (piece->GetAI()->GetData(TYPE_STRAIGHT_MAX_MOVE) < diffIndex)
                                return false;

                            // Knights can walk through another pieces 
                            if (piece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) == PIECE_TYPE_KNIGHT)
                                return true;

                            // Need  to walk through another squares, check if that squares are free
                            for (uint8 index = 1; index < diffIndex; ++index)
                                if (IsSquareOccupied(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - index]))
                                    return false;
                        }
                        else
                        {
                            uint8 diffIndex = nextHorizontalIndex - currHorizontalIndex;

                            // Next square is neighbor of current square, movement would be direct, availability of movement already checked
                            if (diffIndex == 1)
                                return true;

                            // Next square isn't neighbor of current square, check if piece able to move of such distance
                            if (piece->GetAI()->GetData(TYPE_STRAIGHT_MAX_MOVE) < diffIndex)
                                return false;

                            // Knights can walk through another pieces 
                            if (piece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) == PIECE_TYPE_KNIGHT)
                                return true;

                            for (uint8 index = 1; index < diffIndex; ++index)
                                if (IsSquareOccupied(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + index]))
                                    return false;
                        }
                    }
                    else // Horizontal movement
                    {
                        if (currVerticalIndex > nextVerticalIndex)
                        {
                            uint8 diffIndex = currVerticalIndex - nextVerticalIndex;

                            // Next square is neighbor of current square, movement would be direct, availability of movement already checked
                            if (diffIndex == 1)
                                return true;

                            // Next square isn't neighbor of current square, check if piece able to move of such distance
                            if (piece->GetAI()->GetData(TYPE_STRAIGHT_MAX_MOVE) < diffIndex)
                                return false;

                            // Knights can walk through another pieces 
                            if (piece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) == PIECE_TYPE_KNIGHT)
                                return true;

                            for (uint8 index = 1; index < diffIndex; ++index)
                                if (IsSquareOccupied(m_chessBoardGUID[currVerticalIndex - index][currHorizontalIndex]))
                                    return false;
                        }
                        else
                        {
                            uint8 diffIndex = nextVerticalIndex - currVerticalIndex;

                            if (diffIndex == 1)
                                return true;

                            // Next square isn't neighbor of current square, check if piece able to move of such distance
                            if (piece->GetAI()->GetData(TYPE_STRAIGHT_MAX_MOVE) < diffIndex)
                                return false;

                            // Knights can walk through another pieces 
                            if (piece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) == PIECE_TYPE_KNIGHT)
                                return true;

                            for (uint8 index = 1; index < diffIndex; ++index)
                                if (IsSquareOccupied(m_chessBoardGUID[currVerticalIndex + index][currHorizontalIndex]))
                                    return false;
                        }
                    }
                }
                else // Diagonal movement
                {
                    // First we are going to check if it's correct diagonal movement
                    uint8 diffIndexVertical = currVerticalIndex > nextVerticalIndex ? currVerticalIndex - nextVerticalIndex : nextVerticalIndex - currVerticalIndex;
                    uint8 diffIndexHorizontal = currHorizontalIndex > nextHorizontalIndex ? currHorizontalIndex - nextHorizontalIndex : nextHorizontalIndex - currHorizontalIndex;

                    if (diffIndexVertical != diffIndexHorizontal)
                        return false;

                    if (diffIndexVertical == 1)
                        return true;

                    // Next square isn't neighbor of current square, check if piece able to move of such distance
                    if (piece->GetAI()->GetData(TYPE_DIAGONAL_MAX_MOVE) < diffIndexVertical)
                        return false;

                    for (uint8 index = 1; index < diffIndexVertical; ++index)
                    {
                        uint8 verticalIndex = currVerticalIndex > nextVerticalIndex ? nextVerticalIndex + index : currVerticalIndex + index;
                        uint8 horizontalIndex = currHorizontalIndex > nextHorizontalIndex ? nextHorizontalIndex + index : currHorizontalIndex + index;

                        if (IsSquareOccupied(m_chessBoardGUID[verticalIndex][horizontalIndex]))
                            return false;
                    }
                }
            }
        }

        return true;
    }

    return false;
}

void ChessGame::AdjustPieceFacing(Unit* piece, Unit* currSquare, Unit* prevSquare)
{
    if (piece->IsAIEnabled() && currSquare->IsAIEnabled() && prevSquare->IsAIEnabled())
    {
        uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
        uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

        uint8 prevVerticalIndex = prevSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
        uint8 prevHorizontalIndex = prevSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

        // Straight vertical movment, don't need to change facing
        if (currVerticalIndex == prevVerticalIndex)
        {
            // Change facing type
            piece->GetAI()->SetData(TYPE_PIECE_FACING, currHorizontalIndex > prevHorizontalIndex ? DATA_VERTICAL_FACING_RIGHT : DATA_VERTICAL_FACING_LEFT);
            return;
        }

        // Straight horizontal movment, don't need to change facing
        if (currHorizontalIndex == prevHorizontalIndex)
        {
            // Change facing type
            piece->GetAI()->SetData(TYPE_PIECE_FACING, currVerticalIndex > prevVerticalIndex ? DATA_HORIZONTAL_FACING_RIGHT : DATA_HORIZONTAL_FACING_LEFT);
            return;
        }

        // Digonal movement, depends on previous piece facing
        ObjectGuid faceSquareGUID;

        // if it was vertical direction new facing should be vertical too
        if (piece->GetAI()->GetData(TYPE_PIECE_FACING) == DATA_VERTICAL_FACING_RIGHT ||
            piece->GetAI()->GetData(TYPE_PIECE_FACING) == DATA_VERTICAL_FACING_LEFT)
        {
            if (currHorizontalIndex > prevHorizontalIndex)
            {
                if (currHorizontalIndex < 7)
                    faceSquareGUID = m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 1];
                else
                    faceSquareGUID = m_fakeSquareGUID[3][currVerticalIndex];

                piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_RIGHT);
            }
            else
            {
                if (currHorizontalIndex > 0)
                    faceSquareGUID = m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 1];
                else
                    faceSquareGUID = m_fakeSquareGUID[2][currVerticalIndex];

                piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_LEFT);
            }
        }
        else // if it was horizontal direction new facing should be horizontal too
        {
            if (currVerticalIndex > prevVerticalIndex)
            {
                if (currVerticalIndex < 7)
                    faceSquareGUID = m_chessBoardGUID[currVerticalIndex + 1][currHorizontalIndex];
                else
                    faceSquareGUID = m_fakeSquareGUID[1][currHorizontalIndex];

                piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_HORIZONTAL_FACING_RIGHT);
            }
            else
            {
                if (currVerticalIndex > 0)
                    faceSquareGUID = m_chessBoardGUID[currVerticalIndex - 1][currHorizontalIndex];
                else
                    faceSquareGUID = m_fakeSquareGUID[0][currHorizontalIndex];

                piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_HORIZONTAL_FACING_LEFT);
            }
        }

        if (Creature* faceSquare = m_instance->instance->GetCreature(faceSquareGUID))
            faceSquare->CastSpell(piece, 30270, false);
    }
}

bool ChessGame::UpdatePieceFacing(Unit* piece, Unit* faceSquare)
{
    if (piece->IsAIEnabled() && faceSquare->IsAIEnabled())
    {
        if (Unit* currSquare = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID)))
        {
            if (currSquare->IsAIEnabled())
            {
                uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                uint8 faceVerticalIndex = faceSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 faceHorizontalIndex = faceSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                if (faceHorizontalIndex >= DATA_FAKE_SQUARE_OFFSET)
                {
                    // In fake squares vertical index used for determine type of row and horizontal index to deremine position in row
                    switch (faceVerticalIndex)
                    {
                        case DATA_FAKE_SQUARE_OFFSET + 0: // Additional fake vertical row, before real vertical row 0
                            {
                                // Fake square is in vertical row, so it's horizontal index used as real horizontal index
                                if (currHorizontalIndex == faceHorizontalIndex)
                                {
                                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_HORIZONTAL_FACING_LEFT);
                                    return true;
                                }
                            }
                            return false;
                        case DATA_FAKE_SQUARE_OFFSET + 1: // Additional fake vertical row, after real vertical row 7
                            {
                                // Fake square is in vertical row, so it's horizontal index used as real horizontal index
                                if (currHorizontalIndex == faceHorizontalIndex)
                                {
                                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_HORIZONTAL_FACING_RIGHT);
                                    return true;
                                }
                            }
                            return false;
                        case DATA_FAKE_SQUARE_OFFSET + 2: // Additional fake horizontal row, before real vertical row 0
                            {
                                // Fake square is in horizontal row, so it's horizontal index used as real vertical index
                                if (currVerticalIndex == faceHorizontalIndex)
                                {
                                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_LEFT);
                                    return true;
                                }
                            }
                            return false;
                        case DATA_FAKE_SQUARE_OFFSET + 3: // Additional fake horizontal row, after real vertical row 7
                            {
                                // Fake square is in horizontal row, so it's horizontal index used as real vertical index
                                if (currVerticalIndex == faceHorizontalIndex)
                                {
                                    piece->GetAI()->SetData(TYPE_PIECE_FACING, DATA_VERTICAL_FACING_RIGHT);
                                    return true;
                                }
                            }
                            return false;
                    }
                }
                else if (faceVerticalIndex == currVerticalIndex || faceHorizontalIndex == currHorizontalIndex)
                {
                    if (faceVerticalIndex == currVerticalIndex)
                        piece->GetAI()->SetData(TYPE_PIECE_FACING, faceHorizontalIndex > currHorizontalIndex ? DATA_VERTICAL_FACING_RIGHT : DATA_VERTICAL_FACING_LEFT);
                    else
                        piece->GetAI()->SetData(TYPE_PIECE_FACING, faceVerticalIndex > currVerticalIndex ? DATA_HORIZONTAL_FACING_RIGHT : DATA_HORIZONTAL_FACING_LEFT);

                    return true;
                }
            }
        }
    }

    return false;
}

bool ChessGame::PieceCanAttackMelee(Unit* attackerPiece, Unit* targetPiece)
{
    if (attackerPiece->IsAIEnabled() && targetPiece->IsAIEnabled())
    {
        if (targetPiece->GetAI()->GetData(TYPE_VALID_ATTACK_TARGET) == DATA_TARGET_INVALID)
            return false;

        Unit* attackerSquare = m_instance->instance->GetCreature(attackerPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));
        Unit* targetSquare = m_instance->instance->GetCreature(targetPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

        if (attackerSquare && targetSquare && attackerSquare->IsAIEnabled() && targetSquare->IsAIEnabled())
        {
            uint8 attackerVerticalIndex = attackerSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
            uint8 attackerHorizontalIndex = attackerSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

            uint8 targetVerticalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
            uint8 targetHorizontalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

            if (attackerVerticalIndex == targetVerticalIndex)
            {
                if (attackerHorizontalIndex > targetHorizontalIndex && attackerHorizontalIndex - targetHorizontalIndex == 1)
                    return true;
                else if (attackerHorizontalIndex < targetHorizontalIndex && targetHorizontalIndex - attackerHorizontalIndex == 1)
                    return true;
            }
            else if (attackerHorizontalIndex == targetHorizontalIndex)
            {
                if (attackerVerticalIndex > targetVerticalIndex && attackerVerticalIndex - targetVerticalIndex == 1)
                    return true;
                else if (attackerVerticalIndex < targetVerticalIndex && targetVerticalIndex - attackerVerticalIndex == 1)
                    return true;
            }
        }
    }

    return false;
}

bool ChessGame::PlayerCanControllPiece(Player* player, Creature* piece, bool king)
{
    bool playerCanControll = !player->HasAura(30529) && !piece->HasAura(30019);

    if (playerCanControll)
    {
        if (!IsGameInProgress())
            playerCanControll = king;
        else
        {
            ObjectGuid playerGUID = player->GetGUID();

            auto pair = chessPlayers.find(playerGUID);

            if (pair != chessPlayers.end())
                playerCanControll = (piece->GetAI()->GetData(TYPE_PIECE_COLOR) == pair->second);
        }
    }

    if (!playerCanControll)
    {
        player->SEND_GOSSIP_MENU(player->GetGossipTextId(piece), piece->GetGUID());
        return false;
    }

    return true;
}

void ChessGame::RegisterPlayerForGame(Unit* starter, Unit* piece)
{
    if (piece->IsAIEnabled())
    {
        ObjectGuid playerGUID = starter->GetGUID();

        // Player already registered
        if (chessPlayers.find(playerGUID) != chessPlayers.end())
            return;

        uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

        chessPlayers.insert(std::make_pair(playerGUID, pieceColor));

        if (!gameInProgress)
        {
            if (aiAsPlayer)
            {
                auto const& players = piece->GetMap()->GetPlayers();

                // Register all players on map as players of selected side
                for (auto itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        if (player->GetGUID() == playerGUID)
                            continue;

                        chessPlayers.insert(std::make_pair(player->GetGUID(), pieceColor));
                    }
                }

                m_aiColor = pieceColor == DATA_COLOR_WHITE ? DATA_COLOR_BLACK : DATA_COLOR_WHITE;
                int32 actionForWhite = pieceColor == DATA_COLOR_WHITE ? ACTION_PREPARE_FOR_GAME : ACTION_AI_CONTROLL;

                for (uint8 i = 0; i < 2; ++i)
                    for (uint8 j = 0; j < 8; ++j)
                        if (Unit* piece = m_instance->instance->GetCreature(m_pieceGUID[i][j]))
                            if (piece->IsAIEnabled())
                                piece->GetAI()->DoAction(actionForWhite);

                int32 actionForBlack = pieceColor == DATA_COLOR_BLACK ? ACTION_PREPARE_FOR_GAME : ACTION_AI_CONTROLL;

                for (uint8 i = 2; i < 4; ++i)
                    for (uint8 j = 0; j < 8; ++j)
                        if (Unit* piece = m_instance->instance->GetCreature(m_pieceGUID[i][j]))
                            if (piece->IsAIEnabled())
                                piece->GetAI()->DoAction(actionForBlack);

                if (Creature* medivh = m_instance->instance->GetCreature(m_instance->GetGuidData(BOSS_MEDIVH)))
                    if (medivh->IsAIEnabled())
                        medivh->GetAI()->DoAction(ACTION_PREPARE_FOR_GAME);
            }
            else
            {
                // Prepare all pieces for game
                for (uint8 i = 0; i < 4; ++i)
                    for (uint8 j = 0; j < 8; ++j)
                        if (Unit* piece = m_instance->instance->GetCreature(m_pieceGUID[i][j]))
                            if (piece->IsAIEnabled())
                                piece->GetAI()->DoAction(ACTION_PREPARE_FOR_GAME);
            }

            gameInProgress = true;
            m_instance->SetData(TYPE_CHESS_GAME, CHESS_GAME_STARTED);
        }
    }
}

bool ChessGame::IsPiecesHostile(Unit* pieceA, Unit* pieceB)
{
    if (pieceA->IsAIEnabled() && pieceB->IsAIEnabled())
        return (pieceA->GetAI()->GetData(TYPE_PIECE_COLOR)) != (pieceB->GetAI()->GetData(TYPE_PIECE_COLOR));

    return false;
}

uint8 ChessGame::CheckNearbyEnemyAndUpdateFacing(Unit* piece)
{
    Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

    if (!square || !square->IsAIEnabled())
        return RESULT_ENEMY_NOT_FOUND;

    uint8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
    uint8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

    uint8 facingType = piece->GetAI()->GetData(TYPE_PIECE_FACING);

    int8 verticalDiffMin = verticalIndex > 0 ? -1 : 0;
    int8 verticalDiffMax = verticalIndex < 7 ? 1 : 0;

    int8 horizontalDiffMin = horizontalIndex > 0 ? -1 : 0;
    int8 horizontalDiffMax = horizontalIndex < 7 ? 1 : 0;

    // First we visit all neighbors square to check if there some valid targets for attack
    // Possible that we already have target in front or need to change only facing
    // Prefer unit with highest importance level. If there are few such units in adjacent squares select unit which not require to change facing
    // or in all require change facing select with lowest health
    Unit* selectedSquare = NULL;
    Unit* selectedPiece = NULL;
    uint8 selectedPieceImportance = PIECE_TYPE_NONE;
    bool needChangeFacing = true;

    for (int8 i = verticalIndex + verticalDiffMin; i <= verticalIndex + verticalDiffMax; ++i)
    {
        if (Unit* targetSquare = m_instance->instance->GetCreature(m_chessBoardGUID[i][horizontalIndex]))
        {
            if (targetSquare->IsAIEnabled())
            {
                if (Unit* targetPiece = m_instance->instance->GetCreature(targetSquare->GetAI()->GetGUID(TYPE_PIECE_GUID)))
                {
                    if (IsPiecesHostile(piece, targetPiece))
                    {
                        uint8 importanceLevel = targetPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                        // We found more important piece, concentrate attack on it
                        if (importanceLevel > selectedPieceImportance)
                        {
                            selectedPiece = targetPiece;
                            selectedSquare = targetSquare;
                            selectedPieceImportance = importanceLevel;

                            // Now check do we need change facing or not
                            switch (facingType)
                            {
                                case DATA_HORIZONTAL_FACING_LEFT:
                                    needChangeFacing = verticalIndex < i;
                                    break;
                                case DATA_HORIZONTAL_FACING_RIGHT:
                                    needChangeFacing = verticalIndex > i;
                                    break;
                            }
                        }
                        // We found piece with same importance
                        else if (importanceLevel == selectedPieceImportance)
                        {
                            if (needChangeFacing)
                            {
                                switch (facingType)
                                {
                                    case DATA_HORIZONTAL_FACING_LEFT:
                                        needChangeFacing = verticalIndex < i;
                                        break;
                                    case DATA_HORIZONTAL_FACING_RIGHT:
                                        needChangeFacing = verticalIndex > i;
                                        break;
                                }

                                if (!needChangeFacing)
                                {
                                    selectedPiece = targetPiece;
                                    selectedSquare = targetSquare;
                                }
                                else
                                {
                                    if (!selectedPiece || selectedPiece->GetHealth() < targetPiece->GetHealth())
                                    {
                                        selectedPiece = targetPiece;
                                        selectedSquare = targetSquare;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (int8 j = horizontalIndex + horizontalDiffMin; j <= horizontalIndex + horizontalDiffMax; ++j)
    {
        if (Unit* targetSquare = m_instance->instance->GetCreature(m_chessBoardGUID[verticalIndex][j]))
        {
            if (targetSquare->IsAIEnabled())
            {
                if (Unit* targetPiece = m_instance->instance->GetCreature(targetSquare->GetAI()->GetGUID(TYPE_PIECE_GUID)))
                {
                    if (IsPiecesHostile(piece, targetPiece))
                    {
                        uint8 importanceLevel = targetPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                        // We found more important piece, concentrate attack on it
                        if (importanceLevel > selectedPieceImportance)
                        {
                            selectedPiece = targetPiece;
                            selectedSquare = targetSquare;
                            selectedPieceImportance = importanceLevel;

                            // Now check do we need change facing or not
                            switch (facingType)
                            {
                                case DATA_VERTICAL_FACING_LEFT:
                                    needChangeFacing = horizontalIndex < j;
                                    break;
                                case DATA_VERTICAL_FACING_RIGHT:
                                    needChangeFacing = horizontalIndex > j;
                                    break;
                            }
                        }
                        // We found piece with same importance
                        else if (importanceLevel == selectedPieceImportance)
                        {
                            if (needChangeFacing)
                            {
                                switch (facingType)
                                {
                                    case DATA_VERTICAL_FACING_LEFT:
                                        needChangeFacing = horizontalIndex < j;
                                        break;
                                    case DATA_VERTICAL_FACING_RIGHT:
                                        needChangeFacing = horizontalIndex > j;
                                        break;
                                }

                                if (!needChangeFacing)
                                {
                                    selectedPiece = targetPiece;
                                    selectedSquare = targetSquare;
                                }
                                else
                                {
                                    if (!selectedPiece || selectedPiece->GetHealth() < targetPiece->GetHealth())
                                    {
                                        selectedPiece = targetPiece;
                                        selectedSquare = targetSquare;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // We found opponents piece in adjacent square
    if (selectedSquare)
    {
        if (needChangeFacing)
        {
            UpdatePieceFacing(piece, selectedSquare);
            selectedSquare->CastSpell(piece, 30270, false);
            return RESULT_UPDATE_FACING;
        }

        return RESULT_ENEMY_FOUND;
    }

    return RESULT_ENEMY_NOT_FOUND;
}

bool ChessGame::MovePieceToBetterPosition(Unit* piece, uint8 pieceType)
{
    // No need to check if piece AI enabled, because this called by piece's AI
    // General game strategy is "arrow" rush. Concentrate attack on the center of the board and on important unit of opponent
    switch (pieceType)
    {
        case PIECE_TYPE_QUEEN:
            {
                // Queen is the next most important piece on the board after king
                // Medium health and big damage, long distance of cast, queen should always deal damage to opponent units
                // Strategy is similar to king's one. On the begin queen doing damage to nearby opponent piece, prefer more important.
                // Queen move of first stage of the game only if there are no opponent units on cast radius or important oppenent piece close to cast radius

                Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!square || !square->IsAIEnabled())
                    return false;

                uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

                // Used to search opponent's side pieces
                uint8 sideStartIndex = 0;
                uint8 sideFinishIndex = 0;

                // Used to work with ally king
                Unit* king = NULL;
                bool kingInRange = false;

                // Need to be always in radius of 2 squares from our king to get damage buff
                if (pieceColor == DATA_COLOR_BLACK)
                {
                    king = m_instance->instance->GetCreature(m_pieceGUID[3][4]);
                    sideStartIndex = 0;
                    sideFinishIndex = 2;
                }
                else
                {
                    king = m_instance->instance->GetCreature(m_pieceGUID[0][4]);
                    sideStartIndex = 2;
                    sideFinishIndex = 4;
                }

                if (!(king && king->IsAIEnabled() && king->IsAlive()))
                    return false;

                // First we check if king is close. King always must be close, so queen would have buff from him
                if (piece->GetDistance(king) <= 8.f)
                {
                    // Now we are going to check are some opponent's pieces in our cast raduis.
                    // Queen should always try to find a position in 8 yards from king to get buff from him and in cast radius from opponent pieces so queen would deal max damage
                    for (uint8 i = sideStartIndex; i < sideFinishIndex; ++i)
                        for (uint8 j = 0; j < 8; ++j)
                            if (Unit* targetedPiece = m_instance->instance->GetCreature(m_pieceGUID[i][j]))
                                if (piece->GetDistance(targetedPiece) <= 20.f)
                                    return false;

                    // Opponent's pieces not found. Try to find position near our king and with enemy pieces in cast radius
                    kingInRange = true;
                }

                Unit* kingSquare = m_instance->instance->GetCreature(king->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!kingSquare || !kingSquare->IsAIEnabled())
                    return false;

                uint8 kingVerticalIndex = kingSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 kingHorizontalIndex = kingSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                int8 minDiffVertical = kingVerticalIndex > 1 ? -2 : 0;
                int8 maxDiffVertical = kingHorizontalIndex < 6 ? 2 : 0;

                int8 minDiffHorizontal = kingVerticalIndex > 1 ? -2 : 0;
                int8 maxDiffHorizontal = kingHorizontalIndex < 76 ? 2 : 0;

                Unit* selectedSquare = NULL;
                uint32 totalImportance = 0;

                for (int8 i = kingVerticalIndex + minDiffVertical; i <= kingVerticalIndex + maxDiffVertical; ++i)
                {
                    for (int8 j = kingHorizontalIndex + minDiffHorizontal; j <= kingHorizontalIndex + maxDiffHorizontal; ++j)
                    {
                        if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[i][j]))
                        {
                            if (IsMoveAllowed(piece, targetedSquare))
                            {
                                uint8 targetedTotalImportance = 0;

                                for (uint8 k = sideStartIndex; k < sideFinishIndex; ++k)
                                    for (uint8 l = 0; l < 8; ++l)
                                        if (Unit* targetedPiece = m_instance->instance->GetCreature(m_pieceGUID[k][l]))
                                            if (targetedPiece->IsAIEnabled() && targetedSquare->GetDistance(targetedPiece) <= 20.f)
                                                targetedTotalImportance += targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                                if (!kingInRange || targetedTotalImportance > totalImportance)
                                {
                                    kingInRange = true;
                                    selectedSquare = targetedSquare;
                                    totalImportance = targetedTotalImportance;
                                }
                            }
                        }
                    }
                }

                // We found good position, king and enemy pieces are in required radius. Make a move.
                if (selectedSquare && totalImportance > 0)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }

                // We didn't find a good square to go, try to search with wave algorithm
                std::unordered_map<Unit*, Unit*> visitedSquares;

                std::list<Unit*> currWave;

                totalImportance = 0;
                selectedSquare = NULL;

                Unit* enemySquare = NULL;

                currWave.push_back(square);

                uint8 currStep = 1;

                while (!currWave.empty())
                {
                    std::list<Unit*> nextWave;

                    for (auto currSquare : currWave)
                    {
                        uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        int8 minDiffVertical = currVerticalIndex > 0 ? -1 : 0;
                        int8 maxDiffVertical = currVerticalIndex < 7 ? 1 : 0;

                        int8 minDiffHorizontal = currHorizontalIndex > 0 ? -1 : 0;
                        int8 maxDiffHorizontal = currHorizontalIndex < 7 ? 1 : 0;

                        // First use default wave search
                        for (int8 i = minDiffVertical; i <= maxDiffVertical; ++i)
                        {
                            for (int8 j = minDiffHorizontal; j <= maxDiffHorizontal; ++j)
                            {
                                if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + i][currHorizontalIndex + j]))
                                {
                                    // We already visited this square, continue to next one
                                    if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                        continue;

                                    visitedSquares.insert(std::make_pair(targetedSquare, currSquare));

                                    if (targetedSquare && targetedSquare->IsAIEnabled())
                                    {
                                        // We found another free square
                                        if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                            nextWave.push_back(targetedSquare);
                                        // Add this piece as target only if it's on straight direction from prev square
                                        else if (currStep > 1 && (i == 0 || j == 0))
                                        {
                                            // First we check if king is close. King always must be close, so queen would have buff from him
                                            if (currSquare->GetDistance(king) > 8.f)
                                                continue;

                                            uint8 targetedTotalImportance = 0;

                                            for (uint8 k = sideStartIndex; k < sideFinishIndex; ++k)
                                                for (uint8 l = 0; l < 8; ++l)
                                                    if (Unit* targetedPiece = m_instance->instance->GetCreature(m_pieceGUID[k][l]))
                                                        if (targetedPiece->IsAIEnabled() && currSquare->GetDistance(targetedPiece) <= 20.f)
                                                            targetedTotalImportance += targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                                            if (!kingInRange || targetedTotalImportance > totalImportance)
                                            {
                                                kingInRange = true;
                                                enemySquare = targetedSquare;
                                                totalImportance = targetedTotalImportance;
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Now we should visit squares in two step's if any straight direction
                        GuidList squares;

                        currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        // Queen could go in 3 squares stright, need to handle this in wave search.
                        // That means from [x][x] queen could go to [x + 1][x], [x + 2][x] and [x + 3][x]. Same for other straight directions
                        if (currVerticalIndex < 6)
                        {
                            // This square already handled by default wave search, we just need to check if we can move through it
                            if (Unit* targetedSquareA = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + 1][currHorizontalIndex]))
                            {
                                if (targetedSquareA->IsAIEnabled() && targetedSquareA->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                {
                                    if (Unit* targetedSquareB = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + 2][currHorizontalIndex]))
                                    {
                                        if (targetedSquareB->IsAIEnabled() && targetedSquareB->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                        {
                                            if (visitedSquares.find(targetedSquareB) == visitedSquares.end())
                                            {
                                                nextWave.push_front(targetedSquareB);
                                                visitedSquares.insert(std::make_pair(targetedSquareB, currSquare));
                                            }

                                            if (currVerticalIndex < 5)
                                                squares.push_back(m_chessBoardGUID[currVerticalIndex + 3][currHorizontalIndex]);
                                        }
                                    }
                                }
                            }
                        }

                        // Queen could go in 3 squares stright, need to handle this in wave search.
                        // That means from [x][x] queen could go to [x - 1][x], [x - 2][x] and [x - 3][x]. Same for other straight directions
                        if (currVerticalIndex > 2)
                        {
                            if (Unit* targetedSquareA = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex - 1][currHorizontalIndex]))
                            {
                                if (targetedSquareA->IsAIEnabled() && targetedSquareA->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                {
                                    if (Unit* targetedSquareB = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex - 2][currHorizontalIndex]))
                                    {
                                        if (targetedSquareB->IsAIEnabled() && targetedSquareB->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                        {
                                            if (visitedSquares.find(targetedSquareB) == visitedSquares.end())
                                            {
                                                nextWave.push_front(targetedSquareB);
                                                visitedSquares.insert(std::make_pair(targetedSquareB, currSquare));
                                            }

                                            if (currVerticalIndex > 3)
                                                squares.push_back(m_chessBoardGUID[currVerticalIndex - 3][currHorizontalIndex]);
                                        }
                                    }
                                }
                            }
                        }

                        // Queen could go in 3 squares stright, need to handle this in wave search.
                        // That means from [x][x] queen could go to [x][x + 1], [x][x + 2] and [x][x + 3]. Same for other straight directions
                        if (currHorizontalIndex < 6)
                        {
                            if (Unit* targetedSquareA = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 1]))
                            {
                                if (targetedSquareA->IsAIEnabled() && targetedSquareA->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                {
                                    if (Unit* targetedSquareB = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 2]))
                                    {
                                        if (targetedSquareB->IsAIEnabled() && targetedSquareB->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                        {
                                            if (visitedSquares.find(targetedSquareB) == visitedSquares.end())
                                            {
                                                nextWave.push_front(targetedSquareB);
                                                visitedSquares.insert(std::make_pair(targetedSquareB, currSquare));
                                            }

                                            if (currHorizontalIndex < 5)
                                                squares.push_back(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 3]);
                                        }
                                    }
                                }
                            }
                        }

                        // Queen could go in 3 squares stright, need to handle this in wave search.
                        // That means from [x][x] queen could go to [x][x - 1], [x][x - 2] and [x][x - 3]. Same for other straight directions
                        if (currHorizontalIndex > 2)
                        {
                            if (Unit* targetedSquareA = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 1]))
                            {
                                if (targetedSquareA->IsAIEnabled() && targetedSquareA->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                {
                                    if (Unit* targetedSquareB = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 2]))
                                    {
                                        if (targetedSquareB->IsAIEnabled() && targetedSquareB->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                        {
                                            if (visitedSquares.find(targetedSquareB) == visitedSquares.end())
                                            {
                                                nextWave.push_front(targetedSquareB);
                                                visitedSquares.insert(std::make_pair(targetedSquareB, currSquare));
                                            }

                                            if (currHorizontalIndex > 3)
                                                squares.push_back(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 3]);
                                        }
                                    }
                                }
                            }
                        }

                        if (currVerticalIndex < 6 && currHorizontalIndex < 6)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + 1][currHorizontalIndex + 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex + 2][currHorizontalIndex + 2]);

                        if (currVerticalIndex > 2 && currHorizontalIndex > 2)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex - 1][currHorizontalIndex - 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex - 2][currHorizontalIndex - 2]);

                        if (currVerticalIndex > 2 && currHorizontalIndex < 6)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex - 1][currHorizontalIndex + 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex - 2][currHorizontalIndex + 2]);

                        if (currVerticalIndex < 6 && currHorizontalIndex > 2)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + 1][currHorizontalIndex - 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex + 2][currHorizontalIndex - 2]);

                        for (auto squareGUID : squares)
                        {
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(squareGUID))
                            {
                                if (targetedSquare && targetedSquare->IsAIEnabled())
                                {
                                    // We already visited this square, continue to next one
                                    if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                        continue;

                                    // Targeted square is free, add it to next wave and visited squares.
                                    // If square isn't free, handle it with default wave search on next step
                                    if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    {
                                        nextWave.push_front(targetedSquare);
                                        visitedSquares.insert(std::make_pair(targetedSquare, currSquare));
                                    }
                                }
                            }
                        }
                    }

                    ++currStep;
                    currWave.swap(nextWave);
                }

                if (enemySquare)
                {
                    Unit* linkSquare = enemySquare;

                    while (linkSquare != square)
                    {
                        auto pair = visitedSquares.find(linkSquare);

                        if (pair != visitedSquares.end())
                        {
                            selectedSquare = linkSquare;
                            linkSquare = pair->second;
                        }
                        else
                            return false;
                    }
                }

                if (selectedSquare)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }
            }
            break;
        case PIECE_TYPE_BISHOP:
            {
                // Bishop is another very important piece on the board. With king and queen it's a star trio. All that pieces should work in group.
                // Bishop has low health and low damage. The main and the most important role is to heal  pieces
                // Bishop sorted pieces for heal by importance: king->queen->bishops->rooks->knight->pawns
                // Bishop can cast of very large distance and should move only if need to hide from enemy or king&queen not in heal radius
                // Bishop should be always in heal radius from king

                Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!square || !square->IsAIEnabled())
                    return false;

                uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

                // Used to search amoung ally pieces
                uint8 sideStartIndex = 0;
                uint8 sideFinishIndex = 0;

                // Most important pieces. We always should be in heal radius
                Unit* king = NULL;
                Unit* queen = NULL;

                if (pieceColor == DATA_COLOR_BLACK)
                {
                    king = m_instance->instance->GetCreature(m_pieceGUID[3][4]);
                    queen = m_instance->instance->GetCreature(m_pieceGUID[3][3]);
                    sideStartIndex = 2;
                    sideFinishIndex = 4;
                }
                else
                {
                    king = m_instance->instance->GetCreature(m_pieceGUID[0][4]);
                    queen = m_instance->instance->GetCreature(m_pieceGUID[0][3]);
                    sideStartIndex = 0;
                    sideFinishIndex = 2;
                }

                if (!queen || !queen->IsAIEnabled() || !queen->IsAlive())
                    queen = NULL;


                if (king && king->IsAIEnabled())
                {
                    // King in heal radius
                    if (piece->GetDistance(king) > 25.f || (queen && piece->GetDistance(king) > 25.f))
                    {
                        Unit* selectedSquare = NULL;

                        uint32 totalImportance = 0;

                        std::unordered_map<Unit*, Unit*> visitedSquares;

                        std::list<Unit*> currWave;

                        currWave.push_back(square);

                        while (!currWave.empty())
                        {
                            std::list<Unit*> nextWave;

                            for (auto currSquare : currWave)
                            {
                                uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                                uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                                int8 minDiffVertical = currVerticalIndex > 0 ? -1 : 0;
                                int8 maxDiffVertical = currVerticalIndex < 7 ? 1 : 0;

                                int8 minDiffHorizontal = currHorizontalIndex > 0 ? -1 : 0;
                                int8 maxDiffHorizontal = currHorizontalIndex < 7 ? 1 : 0;

                                for (int8 i = minDiffVertical; i <= maxDiffVertical; ++i)
                                {
                                    for (int8 j = minDiffHorizontal; j <= maxDiffHorizontal; ++j)
                                    {
                                        if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + i][currHorizontalIndex + j]))
                                        {
                                            // We already visited this square, continue to next one
                                            if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                                continue;

                                            visitedSquares.insert(std::make_pair(targetedSquare, currSquare));

                                            if (targetedSquare && targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                            {
                                                nextWave.push_back(targetedSquare);

                                                if (targetedSquare->GetDistance(king) <= 25.f || (queen && targetedSquare->GetDistance(king) <= 25.f))
                                                {
                                                    uint8 targetedTotalImportance = 0;

                                                    for (uint8 k = sideStartIndex; k < sideFinishIndex; ++k)
                                                        for (uint8 l = 0; l < 8; ++l)
                                                            if (Unit* targetedPiece = m_instance->instance->GetCreature(m_pieceGUID[k][l]))
                                                                if (targetedPiece->IsAIEnabled() && targetedPiece->GetHealth() < targetedPiece->GetMaxHealth() && currSquare->GetDistance(targetedPiece) <= 25.f)
                                                                    targetedTotalImportance += targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                                                    if (targetedTotalImportance > totalImportance || !selectedSquare)
                                                    {
                                                        selectedSquare = targetedSquare;
                                                        totalImportance = targetedTotalImportance;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            currWave.swap(nextWave);
                        }

                        if (selectedSquare)
                        {
                            Unit* linkSquare = selectedSquare;

                            while (linkSquare != square)
                            {
                                auto pair = visitedSquares.find(linkSquare);

                                if (pair != visitedSquares.end())
                                {
                                    selectedSquare = linkSquare;
                                    linkSquare = pair->second;
                                }
                                else
                                    return false;
                            }
                        }

                        if (selectedSquare)
                        {
                            piece->CastSpell(selectedSquare, 30012, false);
                            return true;
                        }
                    }
                }
            }
            break;
        case PIECE_TYPE_KNIGHT:
            {
                // Medium health and medium-low damage. Reduce enemy pieces damage debuff. Should clear the board. Start to work right after pawns.
                // Should finish damaged by pawns opponent units.
                Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!square || !square->IsAIEnabled())
                    return false;

                uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

                std::unordered_map<Unit*, Unit*> visitedSquares;

                std::list<Unit*> currWave;

                uint8 totalImportance = 0;

                Unit* enemyPiece = NULL;
                Unit* enemySquare = NULL;
                Unit* selectedSquare = NULL;
                bool straightTarget = false;

                currWave.push_back(square);

                uint8 currStep = 1;

                while (!currWave.empty())
                {
                    std::list<Unit*> nextWave;

                    for (auto currSquare : currWave)
                    {
                        uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        int8 minDiffVertical = currVerticalIndex > 0 ? -1 : 0;
                        int8 maxDiffVertical = currVerticalIndex < 7 ? 1 : 0;

                        int8 minDiffHorizontal = currHorizontalIndex > 0 ? -1 : 0;
                        int8 maxDiffHorizontal = currHorizontalIndex < 7 ? 1 : 0;

                        // First use default wave search
                        for (int8 i = minDiffVertical; i <= maxDiffVertical; ++i)
                        {
                            for (int8 j = minDiffHorizontal; j <= maxDiffHorizontal; ++j)
                            {
                                if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + i][currHorizontalIndex + j]))
                                {
                                    // We already visited this square, continue to next one
                                    if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                        continue;

                                    visitedSquares.insert(std::make_pair(targetedSquare, currSquare));

                                    if (targetedSquare && targetedSquare->IsAIEnabled())
                                    {
                                        // We found another free square
                                        if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                            nextWave.push_back(targetedSquare);
                                        // Add this piece as target only if it's on straight direction from prev square
                                        else if (currStep > 1)
                                        {
                                            Unit* targetedPiece = m_instance->instance->GetCreature(targetedSquare->GetAI()->GetGUID(TYPE_PIECE_GUID));

                                            // We found opponent's piece
                                            if (targetedPiece && targetedPiece->IsAIEnabled() && targetedPiece->GetAI()->GetData(TYPE_PIECE_COLOR) != pieceColor)
                                            {
                                                if (straightTarget && !(i == 0 || j == 0))
                                                    continue;

                                                uint8 targetedTotalImportance = targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) - (currStep * 2);

                                                if ((!straightTarget && (i == 0 || j == 0)) ||
                                                    (targetedTotalImportance > totalImportance ||
                                                    (targetedTotalImportance == totalImportance &&
                                                    (enemyPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) > targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE)))))
                                                {
                                                    totalImportance = targetedTotalImportance;
                                                    enemySquare = targetedSquare;
                                                    enemyPiece = targetedPiece;
                                                    straightTarget = (i == 0 || j == 0);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Now we should visit squares in two step's if any straight direction
                        GuidList squares;

                        currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        if (currVerticalIndex < 6)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + 1][currHorizontalIndex]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex + 2][currHorizontalIndex]);

                        if (currVerticalIndex > 2)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex - 1][currHorizontalIndex]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex - 2][currHorizontalIndex]);

                        if (currHorizontalIndex < 6)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex + 2]);

                        if (currHorizontalIndex > 2)
                            // First check if square between is not occupied
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 1]))
                                if (targetedSquare->IsAIEnabled() && targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    squares.push_back(m_chessBoardGUID[currVerticalIndex][currHorizontalIndex - 2]);

                        for (auto squareGUID : squares)
                        {
                            if (Unit* targetedSquare = m_instance->instance->GetCreature(squareGUID))
                            {
                                if (targetedSquare && targetedSquare->IsAIEnabled())
                                {
                                    // We already visited this square, continue to next one
                                    if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                        continue;

                                    // Targeted square is free, add it to next wave and visited squares.
                                    // If square isn't free, handle it with default wave search on next step
                                    if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                    {
                                        nextWave.push_front(targetedSquare);
                                        visitedSquares.insert(std::make_pair(targetedSquare, currSquare));
                                    }
                                }
                            }
                        }
                    }

                    ++currStep;

                    // Impossible to find unit with higher importance
                    if (totalImportance > (PIECE_TYPE_KING - (currStep * 2)))
                        break;

                    currWave.swap(nextWave);
                }

                if (enemySquare)
                {
                    Unit* linkSquare = enemySquare;

                    while (linkSquare != square)
                    {
                        auto pair = visitedSquares.find(linkSquare);

                        if (pair != visitedSquares.end())
                        {
                            selectedSquare = linkSquare;
                            linkSquare = pair->second;
                        }
                        else
                            return false;
                    }
                }

                if (selectedSquare)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }
            }
            break;
        case PIECE_TYPE_ROOK:
            {
                // Medium health and medium damage. Should clear the board. Start to work right after pawns.
                // Should finish damaged by pawns opponent units.
                // Rook has same movement algorithm as pawn. The only difference is that rooks start to move later
                Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!square || !square->IsAIEnabled())
                    return false;

                uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

                std::unordered_map<Unit*, Unit*> visitedSquares;

                std::list<Unit*> currWave;

                uint32 totalImportance = 0;

                Unit* selectedSquare = NULL;

                currWave.push_back(square);

                uint8 currStep = 1;

                while (!currWave.empty())
                {
                    std::list<Unit*> nextWave;

                    for (auto currSquare : currWave)
                    {
                        uint8 currVerticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        uint8 currHorizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        int8 minDiffVertical = currVerticalIndex > 0 ? -1 : 0;
                        int8 maxDiffVertical = currVerticalIndex < 7 ? 1 : 0;

                        int8 minDiffHorizontal = currHorizontalIndex > 0 ? -1 : 0;
                        int8 maxDiffHorizontal = currHorizontalIndex < 7 ? 1 : 0;

                        uint32 targetedTotalImportance = 0;

                        // Most of damage from rook is coming from AOE attacks, we should select nearest square with maximum count of enemies around
                        for (int8 i = currVerticalIndex + minDiffVertical; i <= currVerticalIndex + maxDiffVertical; ++i)
                        {
                            for (int8 j = currHorizontalIndex + minDiffHorizontal; j <= currHorizontalIndex + maxDiffHorizontal; ++j)
                            {
                                if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[i][j]))
                                {
                                    if (targetedSquare && targetedSquare->IsAIEnabled())
                                    {
                                        if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                        {
                                            // Now check if we need to add this square to next wave
                                            // We already visited this square, continue to next one
                                            if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                                continue;

                                            // We didn't visit this square before and this square is free, add it to the next wave
                                            nextWave.push_back(targetedSquare);
                                            visitedSquares.insert(std::make_pair(targetedSquare, currSquare));
                                        }
                                        // Add this piece as target only if it's on straight direction from prev square
                                        else
                                        {
                                            Unit* targetedPiece = m_instance->instance->GetCreature(targetedSquare->GetAI()->GetGUID(TYPE_PIECE_GUID));

                                            // We found opponent's piece
                                            if (targetedPiece && targetedPiece->IsAIEnabled() && targetedPiece->GetAI()->GetData(TYPE_PIECE_COLOR) != pieceColor)
                                            {
                                                // Add very big penalty for each step
                                                targetedTotalImportance += targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) - (currStep * 10);

                                                // Add bonus for straight tartet. This bonus should compensate 1 move.
                                                // For example on current square we can target only one diagonal piece, so only with aoe spell
                                                // one square in 1 move we can target straight square, so to aoe spell default attack is added
                                                // move only if straight square has +2 importance levels
                                                if ((i == 0 || j == 0))
                                                    targetedTotalImportance += 12;
                                            }
                                        }
                                    }
                                }
                            }
                        }

                        // Add this sqaure as movement target only if it's not our current square
                        if (currStep > 1 && targetedTotalImportance > totalImportance)
                        {
                            totalImportance = targetedTotalImportance;
                            selectedSquare = currSquare;
                        }
                    }

                    ++currStep;

                    // As less moves done as better for rook
                    if (totalImportance && currStep > 2)
                        break;

                    currWave.swap(nextWave);
                }

                if (selectedSquare)
                {
                    Unit* linkSquare = selectedSquare;

                    while (linkSquare != square)
                    {
                        auto pair = visitedSquares.find(linkSquare);

                        if (pair != visitedSquares.end())
                        {
                            selectedSquare = linkSquare;
                            linkSquare = pair->second;
                        }
                        else
                            return false;
                    }
                }

                if (selectedSquare)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }
            }
            break;
        case PIECE_TYPE_KING:
            {
                // King is the most important piece on the board, king's death ends a game.
                // King have a lot of health and huge damage and plays role of tank and dps, also king buffs nearby allies.
                // Strategy depends on game stage. First king doesn't move and only cast buff to increase allies damage.
                // When board is clear from pieces, king going to rush on important pieces of opponent: king, queen or bishop.
                // Select the most close and vulnareble of them. Should work in party with queen.
            }
        case PIECE_TYPE_PAWN:
            {
                // Pawn is the most week and unimportant piece on the board. They start to move from begin on the game.
                // Movement depends on position of the board, pawn which state in front of rooks and knights move first.
                // Pawn in front of king or queen is next. Pawn in front of bishop move last. 
                // Strategy for pawn is melee attack to take damage on self and protect more important pieces

                Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!square || !square->IsAIEnabled())
                    return false;

                uint8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                uint8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                int8 verticalDiffMin = verticalIndex > 0 ? -1 : 0;
                int8 verticalDiffMax = verticalIndex < 7 ? 1 : 0;

                int8 horizontalDiffMin = horizontalIndex > 0 ? -1 : 0;
                int8 horizontalDiffMax = horizontalIndex < 7 ? 1 : 0;

                // First we are checking if in move radius stands some opponent's pieces
                // If there are two opponent's pieces with same importantce, prefer one with straight movement
                bool diagonalMovement = true;
                Unit* selectedSquare = NULL;
                Unit* selectedPiece = NULL;
                uint8 selectedPieceImportance = PIECE_TYPE_NONE;

                for (int8 i = verticalIndex + verticalDiffMin; i <= verticalIndex + verticalDiffMax; ++i)
                {
                    for (int8 j = horizontalIndex + horizontalDiffMin; j < horizontalIndex + horizontalDiffMax; ++j)
                    {
                        if (Unit* targetSquare = m_instance->instance->GetCreature(m_chessBoardGUID[i][j]))
                        {
                            if (targetSquare->IsAIEnabled() && targetSquare->GetAI()->GetData(TYPE_SQUARE_STATE) != DATA_SQUARE_OCCUPIED)
                            {
                                ObjectGuid adjacentSquareGUID1;
                                ObjectGuid adjacentSquareGUID2;

                                // Adjacent square in verical
                                if (verticalIndex == i)
                                {
                                    if (horizontalIndex < j && j > 0)
                                        adjacentSquareGUID1 = m_chessBoardGUID[i][j - 1];
                                    else if (horizontalIndex > j && j < 7)
                                        adjacentSquareGUID1 = m_chessBoardGUID[i][j + 1];
                                }
                                // Adjacent square in horizontal
                                else if (horizontalIndex == j)
                                {
                                    if (verticalIndex < i && i > 0)
                                        adjacentSquareGUID1 = m_chessBoardGUID[i - 1][j];
                                    else if (verticalIndex > i && i < 7)
                                        adjacentSquareGUID1 = m_chessBoardGUID[i + 1][j];
                                }
                                // Adjacent square in diagonal
                                else
                                {
                                    if (verticalIndex < i && horizontalIndex < j)
                                    {
                                        if (j < 7)
                                            adjacentSquareGUID1 = m_chessBoardGUID[i][j + 1];

                                        if (i < 7)
                                            adjacentSquareGUID2 = m_chessBoardGUID[i + 1][j];
                                    }
                                    else if (verticalIndex > i && horizontalIndex < j)
                                    {
                                        if (j < 7)
                                            adjacentSquareGUID1 = m_chessBoardGUID[i][j + 1];

                                        if (i > 0)
                                            adjacentSquareGUID2 = m_chessBoardGUID[i - 1][j];
                                    }
                                    else if (verticalIndex < i && horizontalIndex > j)
                                    {
                                        if (j > 0)
                                            adjacentSquareGUID1 = m_chessBoardGUID[i][j - 1];

                                        if (i < 7)
                                            adjacentSquareGUID2 = m_chessBoardGUID[i + 1][j];
                                    }
                                    else if (verticalIndex > i && horizontalIndex > j)
                                    {
                                        if (j > 0)
                                            adjacentSquareGUID1 = m_chessBoardGUID[i][j - 1];

                                        if (i > 0)
                                            adjacentSquareGUID2 = m_chessBoardGUID[i - 1][j];
                                    }
                                }

                                if (!adjacentSquareGUID1.IsEmpty() || !adjacentSquareGUID2.IsEmpty())
                                {
                                    if (Unit* adjacentSquare = m_instance->instance->GetCreature(adjacentSquareGUID1))
                                    {
                                        if (adjacentSquare->IsAIEnabled())
                                        {
                                            if (Unit* adjacentPiece = m_instance->instance->GetCreature(adjacentSquare->GetAI()->GetGUID(TYPE_PIECE_GUID)))
                                            {
                                                if (adjacentPiece->IsAIEnabled() && IsPiecesHostile(piece, adjacentPiece))
                                                {
                                                    uint8 importanceLevel = adjacentPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                                                    // We found more important piece, concentrate attack on it
                                                    if (importanceLevel > selectedPieceImportance)
                                                    {
                                                        diagonalMovement = adjacentSquareGUID2.IsEmpty();
                                                        selectedPiece = adjacentPiece;
                                                        selectedSquare = targetSquare;
                                                        selectedPieceImportance = importanceLevel;
                                                    }
                                                    // adjacentSquareGUID2.IsEmpty, straight movement
                                                    else if (importanceLevel == selectedPieceImportance && diagonalMovement && adjacentSquareGUID2.IsEmpty())
                                                    {
                                                        diagonalMovement = false;
                                                        selectedPiece = adjacentPiece;
                                                        selectedSquare = targetSquare;
                                                    }
                                                }
                                            }
                                        }
                                    }

                                    if (Unit* adjacentSquare = m_instance->instance->GetCreature(adjacentSquareGUID2))
                                    {
                                        if (adjacentSquare->IsAIEnabled())
                                        {
                                            if (Unit* adjacentPiece = m_instance->instance->GetCreature(adjacentSquare->GetAI()->GetGUID(TYPE_PIECE_GUID)))
                                            {
                                                if (adjacentPiece->IsAIEnabled() && IsPiecesHostile(piece, adjacentPiece))
                                                {
                                                    uint8 importanceLevel = adjacentPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                                                    // We found more important piece, concentrate attack on it
                                                    if (importanceLevel > selectedPieceImportance)
                                                    {
                                                        selectedPiece = adjacentPiece;
                                                        selectedSquare = targetSquare;
                                                        selectedPieceImportance = importanceLevel;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                // We found opponents piece in adjacent square
                if (selectedSquare)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }

                // Still no opponent's pieces found. Just stright movement then, but first need to be sure if there any opponent's pieces in front
                // White: horizontal line 0 = king and cavalry, line 1 - pawns
                // Black: horizontal line 7 = king and cavalry, line 6 - pawns
                uint8 pieceColor = piece->GetAI()->GetData(TYPE_PIECE_COLOR);

                int8 step = pieceColor == DATA_COLOR_BLACK ? -1 : 1;
                uint8 limit = pieceColor == DATA_COLOR_BLACK ? 0 : 7;
                uint8 currHorizontalIndex = horizontalIndex;
                bool enemyInFront = true;

                while (currHorizontalIndex != limit)
                {
                    currHorizontalIndex += step;

                    if (Unit* adjacentSquare = m_instance->instance->GetCreature(m_chessBoardGUID[verticalIndex][currHorizontalIndex]))
                    {
                        if (adjacentSquare->IsAIEnabled())
                        {
                            if (adjacentSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_OCCUPIED)
                            {
                                if (Unit* adjacentPiece = m_instance->instance->GetCreature(adjacentSquare->GetAI()->GetGUID(TYPE_PIECE_GUID)))
                                    if (IsPiecesHostile(piece, adjacentPiece))
                                        break;

                                enemyInFront = false;
                                break;
                            }
                        }
                    }
                }

                if (enemyInFront)
                {
                    selectedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[verticalIndex][horizontalIndex + step]);

                    if (selectedSquare && selectedSquare->IsAIEnabled() && selectedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) != DATA_SQUARE_OCCUPIED)
                    {
                        piece->CastSpell(selectedSquare, 30012, false);
                        return true;
                    }
                }

                // Square in front i occupied or there is no opponent's units in front line. Need to find alternate step. Use wave algorithm
                selectedSquare = NULL;

                std::unordered_map<Unit*, Unit*> visitedSquares;

                std::list<Unit*> currWave;

                uint8 totalImportance = 0;
                Unit* enemyPiece = NULL;
                Unit* enemySquare = NULL;

                currWave.push_back(square);

                uint8 currStep = 1;

                while (!currWave.empty())
                {
                    std::list<Unit*> nextWave;

                    for (auto currSquare : currWave)
                    {
                        uint8 currVerticalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        uint8 currHorizontalIndex = currSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                        int8 minDiffVertical = currVerticalIndex > 0 ? -1 : 0;
                        int8 maxDiffVertical = currVerticalIndex < 7 ? 1 : 0;

                        int8 minDiffHorizontal = currHorizontalIndex > 0 ? -1 : 0;
                        int8 maxDiffHorizontal = currHorizontalIndex < 7 ? 1 : 0;

                        for (int8 i = minDiffVertical; i <= maxDiffVertical; ++i)
                        {
                            for (int8 j = minDiffHorizontal; j <= maxDiffHorizontal; ++j)
                            {
                                if (Unit* targetedSquare = m_instance->instance->GetCreature(m_chessBoardGUID[currVerticalIndex + i][currHorizontalIndex + j]))
                                {
                                    // We already visited this square, continue to next one
                                    if (visitedSquares.find(targetedSquare) != visitedSquares.end())
                                        continue;

                                    visitedSquares.insert(std::make_pair(targetedSquare, currSquare));

                                    if (targetedSquare && targetedSquare->IsAIEnabled())
                                    {
                                        // We found another free square
                                        if (targetedSquare->GetAI()->GetData(TYPE_SQUARE_STATE) == DATA_SQUARE_FREE)
                                            nextWave.push_back(targetedSquare);
                                        // Add this piece as target only if it's on straight direction from prev square
                                        else if (currStep > 1 && (i == 0 || j == 0))
                                        {
                                            Unit* targetedPiece = m_instance->instance->GetCreature(targetedSquare->GetAI()->GetGUID(TYPE_PIECE_GUID));

                                            // We found opponent's piece
                                            if (targetedPiece && targetedPiece->IsAIEnabled() && targetedPiece->GetAI()->GetData(TYPE_PIECE_COLOR) != pieceColor)
                                            {
                                                uint8 targetedTotalImportance = targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) - (currStep * 2);

                                                if (targetedTotalImportance > totalImportance ||
                                                    (targetedTotalImportance == totalImportance &&
                                                    (enemyPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE) > targetedPiece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE))))
                                                {
                                                    totalImportance = targetedTotalImportance;
                                                    enemySquare = targetedSquare;
                                                    enemyPiece = targetedPiece;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }

                    ++currStep;

                    // Impossible to find unit with higher importance
                    if (totalImportance > (PIECE_TYPE_KING - (currStep * 2)))
                        break;

                    currWave.swap(nextWave);
                }

                if (enemySquare)
                {
                    Unit* linkSquare = enemySquare;

                    while (linkSquare != square)
                    {
                        auto pair = visitedSquares.find(linkSquare);

                        if (pair != visitedSquares.end())
                        {
                            selectedSquare = linkSquare;
                            linkSquare = pair->second;
                        }
                        else
                            return false;
                    }
                }

                if (selectedSquare)
                {
                    piece->CastSpell(selectedSquare, 30012, false);
                    return true;
                }
            }
            break;
    }

    return false;
}

Unit* ChessGame::GetBestHealTargetForBishop(Unit* bishop) const
{
    uint8 bishopColor = bishop->GetAI()->GetData(TYPE_PIECE_COLOR);

    uint8 officerRow = bishopColor == DATA_COLOR_BLACK ? 3 : 0;
    uint8 pawnRow = bishopColor == DATA_COLOR_BLACK ? 2 : 1;

    Unit* healTarget = NULL;
    uint8 targetImportance = 0;
    uint32 targetHealth = std::numeric_limits<uint32>::max();

    for (uint8 j = 0; j < 8; ++j)
    {
        if (Unit* pieceTarget = m_instance->instance->GetCreature(m_pieceGUID[officerRow][j]))
        {
            if (pieceTarget->IsAIEnabled() && pieceTarget->GetHealth() < pieceTarget->GetMaxHealth() && bishop->GetDistance(pieceTarget) <= 25.f)
            {
                uint8 importance = pieceTarget->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                if (importance > targetImportance || (importance == targetImportance && targetHealth < pieceTarget->GetHealth()))
                {
                    healTarget = pieceTarget;
                    targetImportance = importance;
                    targetHealth = pieceTarget->GetHealth();
                }
            }
        }
    }

    // We didn't find target for heal among officers. Try to find pawn target
    if (!healTarget)
    {
        for (uint8 j = 0; j < 8; ++j)
        {
            if (Unit* pieceTarget = m_instance->instance->GetCreature(m_pieceGUID[pawnRow][j]))
            {
                if (pieceTarget->IsAIEnabled() && pieceTarget->GetHealth() < pieceTarget->GetMaxHealth() && bishop->GetDistance(pieceTarget) <= 25.f)
                {
                    if (targetHealth < pieceTarget->GetHealth())
                    {
                        healTarget = pieceTarget;
                        targetHealth = pieceTarget->GetHealth();
                    }
                }
            }
        }
    }

    return healTarget;
}

Unit* ChessGame::GetBestDamageTargetForQueen(Unit* queen, float dist) const
{
    uint8 queenColor = queen->GetAI()->GetData(TYPE_PIECE_COLOR);

    uint8 officerRow = queenColor == DATA_COLOR_BLACK ? 0 : 3;
    uint8 pawnRow = queenColor == DATA_COLOR_BLACK ? 1 : 2;

    Unit* damageTargetPrio = NULL;
    Unit* damageTarget = NULL;
    uint8 targetImportance = 0;
    uint32 targetHealth = std::numeric_limits<uint32>::max();

    // Try to find target among officers. Prefer already damaged target, if all officers with full health prefer with higher rank
    for (uint8 j = 0; j < 8; ++j)
    {
        if (Unit* pieceTarget = m_instance->instance->GetCreature(m_pieceGUID[officerRow][j]))
        {
            if (pieceTarget->IsAIEnabled() && queen->GetDistance(pieceTarget) <= dist)
            {
                uint8 importance = pieceTarget->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

                if (!damageTargetPrio && pieceTarget->GetHealth() == pieceTarget->GetMaxHealth() && importance > targetImportance)
                {
                    damageTarget = pieceTarget;
                    targetImportance = importance;
                    targetHealth = pieceTarget->GetHealth();
                }
                else if (importance > targetImportance || (importance == targetImportance && targetHealth > pieceTarget->GetHealth()))
                {
                    damageTarget = pieceTarget;
                    damageTargetPrio = pieceTarget;
                    targetImportance = importance;
                    targetHealth = pieceTarget->GetHealth();
                }
            }
        }
    }

    // We didn't find any damaged officers. Try to find damaged pawn or non-damaged pawn if not officers found
    if (!damageTargetPrio)
    {
        targetHealth = std::numeric_limits<uint32>::max();

        for (uint8 j = 0; j < 8; ++j)
        {
            if (Unit* pieceTarget = m_instance->instance->GetCreature(m_pieceGUID[pawnRow][j]))
            {
                if (pieceTarget->IsAIEnabled() && pieceTarget->GetHealth() < pieceTarget->GetMaxHealth() && queen->GetDistance(pieceTarget) <= dist)
                {
                    if (targetHealth > pieceTarget->GetHealth())
                    {
                        damageTargetPrio = pieceTarget;
                        targetHealth = pieceTarget->GetHealth();
                    }
                    else if (!damageTarget)
                    {
                        damageTarget = pieceTarget;
                        targetHealth = pieceTarget->GetHealth();
                    }
                }
            }
        }
    }

    if (damageTargetPrio)
        return damageTargetPrio;

    return damageTarget;
}

void ChessGame::EventPieceDied(Unit* piece)
{
    Unit* square = m_instance->instance->GetCreature(piece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

    if (square && square->IsAIEnabled())
    {
        square->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_FREE);
        square->GetAI()->SetGUID(ObjectGuid::Empty, TYPE_PIECE_GUID);
    }

    ObjectGuid pieceGUID = piece->GetGUID();
    uint8 color = piece->GetAI()->GetData(TYPE_PIECE_COLOR);
    uint8 importance = piece->GetAI()->GetData(TYPE_PIECE_IMPORTANCE);

    uint8 rowId = 0;

    if (importance == PIECE_TYPE_PAWN)
        rowId = color == DATA_COLOR_BLACK ? 2 : 1;
    else
        rowId = color == DATA_COLOR_BLACK ? 3 : 0;

    for (uint8 j = 0; j < 8; ++j)
        if (m_pieceGUID[rowId][j] == pieceGUID)
            m_pieceGUID[rowId][j] = ObjectGuid::Empty;

    uint32 BarSpellId = 0;
    uint8 barId = color == DATA_COLOR_BLACK ? 1 : 0;
    uint32 lostPieceText;
    uint32 killPieceText;

    switch (importance)
    {
        case PIECE_TYPE_KING:
            lostPieceText = MEIDVH_SAY_CHESS_MEDIVH_CHECK;
            killPieceText = MEIDVH_SAY_CHESS_PLAYER_CHECK;
            BarSpellId = color == DATA_COLOR_BLACK ? 39362 : 39356;
            break;
        case PIECE_TYPE_QUEEN:
            lostPieceText = MEIDVH_SAY_CHESS_QUEEN_LOST;
            killPieceText = MEIDVH_SAY_CHESS_QUEEN_TAKEN;
            BarSpellId = color == DATA_COLOR_BLACK ? 39361 : 39355;
            break;
        case PIECE_TYPE_BISHOP:
            lostPieceText = MEIDVH_SAY_CHESS_BISHOP_LOST;
            killPieceText = MEIDVH_SAY_CHESS_BISHOP_TAKEN;
            BarSpellId = color == DATA_COLOR_BLACK ? 39359 : 39353;
            break;
        case PIECE_TYPE_KNIGHT:
            lostPieceText = MEIDVH_SAY_CHESS_KNIGHT_LOST;
            killPieceText = MEIDVH_SAY_CHESS_KNIGHT_TAKEN;
            BarSpellId = color == DATA_COLOR_BLACK ? 39358 : 39352;
            break;
        case PIECE_TYPE_ROOK:
            lostPieceText = MEIDVH_SAY_CHESS_ROOK_LOST;
            killPieceText = MEIDVH_SAY_CHESS_ROOK_TAKEN;
            BarSpellId = color == DATA_COLOR_BLACK ? 39360 : 39354;
            break;
        case PIECE_TYPE_PAWN:
            lostPieceText = MEIDVH_SAY_CHESS_PAWN_LOST;
            killPieceText = MEIDVH_SAY_CHESS_PAWN_TAKEN;
            BarSpellId = color == DATA_COLOR_BLACK ? 39357 : 39350;
            break;
        default:
            return;
    }

    if (m_statusBarCounter[barId] < 16)
    {
        Unit* barController = m_instance->instance->GetCreature(m_statusBarControllerGUID[barId]);
        Unit* barPiece = m_instance->instance->GetCreature(m_statusBarPieceGUID[barId][m_statusBarCounter[barId]]);

        if (barController && barPiece)
            barController->CastSpell(barPiece, BarSpellId, false);

        ++m_statusBarCounter[barId];
    }

    if (aiAsPlayer && m_aiColor)
    {
        uint32 textToSay = m_aiColor == color ? lostPieceText : killPieceText;

        if (Creature* medivh = m_instance->instance->GetCreature(m_instance->GetGuidData(BOSS_MEDIVH)))
            sCreatureTextMgr->SendChat(medivh, textToSay);
    }

    if (importance == PIECE_TYPE_KING)
        FinishGame(color);
}

const float RoomCenter[3] = { -11080.9f, -1876.32f, 220.668f };

class ShakeBoardEvent : public BasicEvent
{
    public:
        ShakeBoardEvent(Unit* me)
            : m_me(me)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            m_me->CastSpell((Unit*)NULL, 39395, false);
            m_me->m_Events.AddEvent(new ShakeBoardEvent(m_me), m_me->m_Events.CalculateTime(urand(300, 600)));
            return true;
        }

    private:
        Unit* m_me;
};

class VisualBoardEvent : public BasicEvent
{
    public:
        VisualBoardEvent(Unit* me)
            : m_me(me)
        { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            float dist = frand(0, 35.f);
            float angle = frand(0, float(2 * M_PI));
            float x, y;
            x = RoomCenter[0] + dist * std::cos(angle);
            y = RoomCenter[1] + dist * std::sin(angle);
            m_me->NearTeleportTo(x, y, RoomCenter[2], 0.f);
            m_me->CastSpell((Unit*)NULL, 39390, false);
            m_me->m_Events.AddEvent(new VisualBoardEvent(m_me), m_me->m_Events.CalculateTime(urand(500, 1500)));
            return true;
        }

    private:
        Unit* m_me;
};

void ChessGame::FinishGame(uint8 color)
{
    for (uint8 i = 0; i < 4; ++i)
        for (uint8 j = 0; j < 8; ++j)
            if (Unit* piece = m_instance->instance->GetCreature(m_pieceGUID[i][j]))
                if (piece->IsAIEnabled())
                    piece->GetAI()->DoAction(ACTION_FINISH_GAME);

    if (Unit* medivh = m_instance->instance->GetCreature(m_instance->GetGuidData(BOSS_MEDIVH)))
    {
        if (medivh->IsAIEnabled())
            medivh->GetAI()->DoAction(ACTION_FINISH_GAME);

        if (aiAsPlayer && m_aiColor)
        {
            int32 action = m_aiColor == color ? ACTION_PLAYER_WIN : ACTION_AI_WIN;
            medivh->m_Events.AddEvent(new DelayEventDoAction(medivh, action), medivh->m_Events.CalculateTime(3000));

            if (action == ACTION_PLAYER_WIN)
            {
                m_aiColor = 0;
                SetAIAsPlayer(false);
                m_instance->SetBossState(BOSS_CHESS, DONE);

                if (Creature* controller = m_instance->instance->SummonCreature(NPC_VICTORY_CONTROLLER, VictoryControllerSP))
                {
                    controller->DespawnOrUnsummon(25000);
                    sCreatureTextMgr->SendChat(controller, EMOTE_DOOR_OPEN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                    controller->m_Events.AddEvent(new ShakeBoardEvent(controller), controller->m_Events.CalculateTime(urand(0, 250)));
                }

                for (uint8 i = 0; i < 10; ++i)
                {
                    if (Creature* tool = m_instance->instance->SummonCreature(NPC_VICTORY_TOOL, VictoryToolSP[i]))
                    {
                        tool->DespawnOrUnsummon(25000);
                        tool->m_Events.AddEvent(new VisualBoardEvent(tool), tool->m_Events.CalculateTime(urand(0, 2000)));
                    }
                }
            }
        }
    }

    m_instance->SetData(TYPE_CHESS_GAME, CHESS_GAME_FINISHED);
}

class boss_chess_echo_of_medivh : public CreatureScript
{
    public:
        boss_chess_echo_of_medivh() : CreatureScript("boss_chess_echo_of_medivh") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_MEDIVH_CHEATS_HEALING     = 1,
                EVENT_MEDIVH_CHEATS_DAMAGE      = 2,
                EVENT_MEDIVH_CHEATS_BERSERKING  = 3,

                ACTION_MEDIVH_CHEATS            = 1,
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PREPARE_FOR_GAME:
                        Talk(MEIDVH_SAY_CHESS_BEGIN);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MEDIVH_CHEATS), me->m_Events.CalculateTime(urand(30000, 40000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_MEDIVH_CHEATS:
                        {
                            Talk(MEIDVH_SAY_CHESS_MEDIVH_CHEATS);

                            switch (RAND(EVENT_MEDIVH_CHEATS_HEALING, EVENT_MEDIVH_CHEATS_DAMAGE, EVENT_MEDIVH_CHEATS_BERSERKING))
                            {
                                case EVENT_MEDIVH_CHEATS_HEALING:
                                    {
                                        if (InstanceScript* instance = me->GetInstanceScript())
                                            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                                DoCastAOE(game->GetAICollor() == DATA_COLOR_WHITE ? 39334 : 39335);
                                    }
                                    break;
                                case EVENT_MEDIVH_CHEATS_DAMAGE:
                                    {
                                        if (InstanceScript* instance = me->GetInstanceScript())
                                            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                                DoCastAOE(game->GetAICollor() == DATA_COLOR_WHITE ? 39341 : 39344);
                                    }
                                    break;
                                case EVENT_MEDIVH_CHEATS_BERSERKING:
                                    {
                                        if (InstanceScript* instance = me->GetInstanceScript())
                                            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                                DoCastAOE(game->GetAICollor() == DATA_COLOR_WHITE ? 39342 : 39338);
                                    }
                                    break;
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MEDIVH_CHEATS), me->m_Events.CalculateTime(urand(30000, 60000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_AI_WIN:
                        Talk(MEIDVH_SAY_CHESS_PLAYER_CHECKMATE);
                        break;
                    case ACTION_PLAYER_WIN:
                        Talk(MEIDVH_SAY_CHESS_MEDIVH_CHECKMATE);
                        break;
                    case ACTION_FINISH_GAME:
                        DoCast(39401);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RELOAD_GAME), me->m_Events.CalculateTime(30000));
                        break;
                    case ACTION_RELOAD_GAME:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                    game->ReloadChessGame();
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_chess_square : public CreatureScript
{
    public:
        npc_chess_square() : CreatureScript("npc_chess_square") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , horizontalIndex(0)
                , verticalIndex(0)
                , lockStatus(DATA_SQUARE_FREE)
            { }

            ObjectGuid pieceGUID;
            uint8 horizontalIndex;
            uint8 verticalIndex;
            uint8 lockStatus;

            void Reset() override
            {
                me->CastSpell(me, 39400, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_BOARD_POSITION_HORIZONTAL:
                        horizontalIndex = data;
                        break;
                    case TYPE_BOARD_POSITION_VERTICAL:
                        verticalIndex = data;
                        break;
                    case TYPE_SQUARE_STATE:
                        lockStatus = data;
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_BOARD_POSITION_HORIZONTAL:
                        return horizontalIndex;
                    case TYPE_BOARD_POSITION_VERTICAL:
                        return verticalIndex;
                    case TYPE_SQUARE_STATE:
                        return lockStatus;
                }

                return 0;
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_PIECE_GUID)
                    pieceGUID = guid;
            }

            ObjectGuid GetGUID(int32 type) const override
            {
                if (type == TYPE_PIECE_GUID)
                    return pieceGUID;

                return ObjectGuid::Empty;
            }
        };
};

class npc_chess_fake_square : public CreatureScript
{
    public:
        npc_chess_fake_square() : CreatureScript("npc_chess_fake_square") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , horizontalIndex(0)
                , verticalIndex(0)
            { }

            uint8 horizontalIndex;
            uint8 verticalIndex;

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_BOARD_POSITION_HORIZONTAL:
                        horizontalIndex = data;
                        break;
                    case TYPE_BOARD_POSITION_VERTICAL:
                        verticalIndex = data;
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_BOARD_POSITION_HORIZONTAL:
                        return horizontalIndex;
                    case TYPE_BOARD_POSITION_VERTICAL:
                        return verticalIndex;
                }

                return 0;
            }
        };
};

struct ChessPieceAI : public ScriptedAI
{
    ChessPieceAI(Creature* creature, uint8 straightMaxMove, uint8 diagonalMaxMove, uint8 sideColor, uint8 importance, uint32 meleeAttackSpell, uint32 movementSound)
        : ScriptedAI(creature)
        , m_meleeAttackSpell(meleeAttackSpell)
        , m_movementSound(movementSound)
        , m_straightMaxMove(straightMaxMove)
        , m_diagonalMaxMove(diagonalMaxMove)
        , m_importance(importance)
        , m_sideColor(sideColor)
        , facingType(DATA_FACING_NONE)
        , isMoving(false)
    { }

    enum
    {
        ACTION_MOVE_TO_SQUARE       = 1,
        ACTION_PLAY_PRE_MOVE_ANIM   = 3,
        ACTION_ADJUST_FACING        = 2,
        ACTION_ALLOW_ATTACK         = 4,

        EVENT_MOVEMENT              = 1,
        EVENT_CAST_SPELL_ONE        = 2,
        EVENT_CAST_SPELL_TWO        = 3,
    };

    EventMap events;
    ObjectGuid currSquareGUID;
    ObjectGuid prevSquareGUID;
    uint32 m_meleeAttackSpell;
    uint32 m_movementSound;
    uint8 m_straightMaxMove;
    uint8 m_diagonalMaxMove;
    uint8 m_importance;
    uint8 m_sideColor;
    uint8 facingType;
    bool isMoving;

    void InitializeAI() override
    {
        SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
    }

    void sGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
    {
        me->CastSpell(player, 30520, false);

        if (InstanceScript* instance = me->GetInstanceScript())
            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                game->RegisterPlayerForGame(player, me);
    }

    virtual void SetAIControll() { }

    void DoAction(int32 action)
    {
        switch (action)
        {
            case ACTION_PLAY_PRE_MOVE_ANIM:
                {
                    WorldPacket data(SMSG_PLAY_SOUND, 4);
                    data << uint32(m_movementSound);

                    me->SendMessageToSetInRange(&data, 10.f, false);
                    me->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                }
                break;
            case ACTION_MOVE_TO_SQUARE:
                {
                    if (Unit* square = ObjectAccessor::GetUnit(*me, currSquareGUID))
                    {
                        me->CastSpell(me, 30543, false);
                        me->CastSpell(square, 32261, false);
                        me->GetMotionMaster()->MoveSplinePoint(*square, 5.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ADJUST_FACING), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                    }

                    // We started to move to new square, mark old square as free
                    if (Unit* square = ObjectAccessor::GetCreature(*me, prevSquareGUID))
                        if (square->IsAIEnabled())
                            square->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_FREE);
                }
                break;
            case ACTION_ADJUST_FACING:
                {
                    Unit* currSquare = ObjectAccessor::GetUnit(*me, currSquareGUID);
                    Unit* prevSquare = ObjectAccessor::GetUnit(*me, prevSquareGUID);

                    if (currSquare && prevSquare)
                        if (InstanceScript* instance = me->GetInstanceScript())
                            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                game->AdjustPieceFacing(me, currSquare, prevSquare);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ALLOW_ATTACK), me->m_Events.CalculateTime(500));
                }
                break;
            case ACTION_ALLOW_ATTACK:
                isMoving = false;
                break;
            case ACTION_TRIGGER_MELEE_ATTACK:
                {
                    if (!isMoving)
                        me->CastSpell((Unit*)NULL, m_meleeAttackSpell, true);
                }
                break;
            case ACTION_PREPARE_FOR_GAME:
                {
                    if (Unit* square = ObjectAccessor::GetUnit(*me, currSquareGUID))
                        me->CastSpell(square, 32261, false);

                    me->CastSpell(me, 32226, false);
                }
                break;
            case ACTION_AI_CONTROLL:
                {
                    if (Unit* square = ObjectAccessor::GetUnit(*me, currSquareGUID))
                        me->CastSpell(square, 32261, false);

                    me->CastSpell(me, 32226, false);
                    SetAIControll();
                }
                break;
            case ACTION_FINISH_GAME:
                events.Reset();
                me->RemoveAllAurasOnEvade();
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                break;
        }
    }

    void SetGUID(ObjectGuid guid, int32 type) override
    {
        switch (type)
        {
            case TYPE_INITIAL_SQUARE_GUID:
                currSquareGUID = guid;
                break;
            case TYPE_SQUARE_GUID:
                {
                    // Lock this square to prevent other pieces move on it
                    if (Unit* square = ObjectAccessor::GetCreature(*me, guid))
                    {
                        if (square->IsAIEnabled())
                        {
                            square->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_OCCUPIED);
                            square->GetAI()->SetGUID(me->GetGUID(), TYPE_PIECE_GUID);
                        }
                    }

                    if (Unit* square = ObjectAccessor::GetCreature(*me, currSquareGUID))
                        if (square->IsAIEnabled())
                            square->GetAI()->SetGUID(ObjectGuid::Empty, TYPE_PIECE_GUID);

                    prevSquareGUID = currSquareGUID;
                    currSquareGUID = guid;
                    isMoving = true;
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLAY_PRE_MOVE_ANIM), me->m_Events.CalculateTime(500));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_SQUARE), me->m_Events.CalculateTime(2000));
                }
                break;
        }
    }

    uint32 UpdateMovementAndGetTimeForNextUpdate(uint8 pieceType)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
        {
            if (ChessGame* game = sChessEventMgr->GetGame(instance))
            {
                switch (game->CheckNearbyEnemyAndUpdateFacing(me))
                {
                    case RESULT_ENEMY_NOT_FOUND:
                        {
                            if (game->MovePieceToBetterPosition(me, pieceType))
                                return 15000;
                        }
                        break;
                    case RESULT_ENEMY_FOUND:
                        return 1000;
                    case RESULT_UPDATE_FACING:
                        return 5000;
                }
            }
        }

        return 1000;
    }

    ObjectGuid GetGUID(int32 type) const override
    {
        if (type == TYPE_SQUARE_GUID)
            return currSquareGUID;

        return ObjectGuid::Empty;
    }

    void SetData(uint32 type, uint32 data) override
    {
        switch (type)
        {
            case TYPE_PIECE_FACING:
                facingType = data;
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        switch (type)
        {
            case TYPE_DIAGONAL_MAX_MOVE:
                return m_diagonalMaxMove;
            case TYPE_STRAIGHT_MAX_MOVE:
                return m_straightMaxMove;
            case TYPE_PIECE_FACING:
                return facingType;
            case TYPE_VALID_ATTACK_TARGET:
                return isMoving ? DATA_TARGET_INVALID : DATA_TARGET_VALID;
            case TYPE_PIECE_COLOR:
                return m_sideColor;
            case TYPE_PIECE_IMPORTANCE:
                return m_importance;
        }

        return 0;
    }

    void JustDied(Unit* /*killer*/)
    {
        if (InstanceScript* instance = me->GetInstanceScript())
            if (ChessGame* game = sChessEventMgr->GetGame(instance))
                game->EventPieceDied(me);

        me->DespawnOrUnsummon(2000);
    }
};

class npc_chess_piece_king : public CreatureScript
{
    public:
        npc_chess_piece_king(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, true);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 1, 1, sideColor, PIECE_TYPE_KING, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 5000);
                events.ScheduleEvent(EVENT_MOVEMENT, urand(30000, 35000));
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_KING));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellOne, false);

                                if (me->HasSpellCooldown(m_spellOne))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            {
                                me->CastSpell((Unit*)NULL, m_spellTwo, false);

                                if (me->HasSpellCooldown(m_spellTwo))
                                {
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 15000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 1000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_chess_piece_queen : public CreatureScript
{
    public:
        npc_chess_piece_queen(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, false);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 3, 2, sideColor, PIECE_TYPE_QUEEN, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_MOVEMENT, 1000);
                events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 1000);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MOVEMENT, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_QUEEN));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                Unit* target = NULL;

                                if (InstanceScript* instance = me->GetInstanceScript())
                                    if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                        target = game->GetBestDamageTargetForQueen(me, 20.f);

                                // We always prefer heal to damage
                                if (target)
                                {
                                    me->CastSpell(target, m_spellOne, false);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                }
                                // No heal target, try to make some damage
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            {
                                Unit* target = NULL;

                                if (InstanceScript* instance = me->GetInstanceScript())
                                    if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                        target = game->GetBestDamageTargetForQueen(me, 25.f);

                                // We always prefer heal to damage
                                if (target)
                                {
                                    me->CastSpell(target, m_spellTwo, false);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 15000);
                                }
                                // No heal target, try to make some damage
                                else
                                {
                                    events.CancelEvent(EVENT_CAST_SPELL_ONE);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 1000);
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_chess_piece_bishop : public CreatureScript
{
    public:
        npc_chess_piece_bishop(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, false);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 1, 1, sideColor, PIECE_TYPE_BISHOP, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_MOVEMENT, 10000);
                events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_BISHOP));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                Unit* target = NULL;

                                if (InstanceScript* instance = me->GetInstanceScript())
                                    if (ChessGame* game = sChessEventMgr->GetGame(instance))
                                        target = game->GetBestHealTargetForBishop(me);

                                // We always prefer heal to damage
                                if (target)
                                {
                                    me->CastSpell(target, m_spellOne, false);
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                }
                                // No heal target, try to make some damage
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellTwo, false);

                                if (me->HasSpellCooldown(m_spellTwo))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_chess_piece_knight : public CreatureScript
{
    public:
        npc_chess_piece_knight(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, false);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 2, 1, sideColor, PIECE_TYPE_KNIGHT, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_MOVEMENT, urand(20000, 25000));
                events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_KNIGHT));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellOne, false);

                                if (me->HasSpellCooldown(m_spellOne))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellTwo, false);

                                if (me->HasSpellCooldown(m_spellTwo))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_chess_piece_rook : public CreatureScript
{
    public:
        npc_chess_piece_rook(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, false);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 1, 1, sideColor, PIECE_TYPE_ROOK, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_MOVEMENT, urand(15000, 20000));
                events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_ROOK));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellOne, false);

                                if (me->HasSpellCooldown(m_spellOne))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else if (me->GetHealth() < me->GetMaxHealth())
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 0);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            me->CastSpell(me, m_spellTwo, false);
                            events.RescheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                            break;
                    }
                }
            }
        };
};

class npc_chess_piece_pawn : public CreatureScript
{
    public:
        npc_chess_piece_pawn(const char* scriptName, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
            : CreatureScript(scriptName)
            , m_damageSpell(damageSpell)
            , m_spellOne(spellOne)
            , m_spellTwo(spellTwo)
            , m_sideColor(sideColor)
            , m_movementSound(movementSound)
        { }

    private:
        uint32 m_damageSpell;
        uint32 m_spellOne;
        uint32 m_spellTwo;
        uint8 m_sideColor;
        uint32 m_movementSound;

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (ChessGame* game = sChessEventMgr->GetGame(instance))
                    return !game->PlayerCanControllPiece(player, creature, false);

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetKarazhanAI<creature_script_impl>(creature, m_damageSpell, m_spellOne, m_spellTwo, m_sideColor, m_movementSound);
        }

        struct creature_script_impl : public ChessPieceAI
        {
            creature_script_impl(Creature* creature, uint32 damageSpell, uint32 spellOne, uint32 spellTwo, uint8 sideColor, uint32 movementSound)
                : ChessPieceAI(creature, 1, 1, sideColor, PIECE_TYPE_PAWN, damageSpell, movementSound)
                , m_spellOne(spellOne)
                , m_spellTwo(spellTwo)
            { }

            uint32 m_spellOne;
            uint32 m_spellTwo;

            void SetAIControll()
            {
                events.ScheduleEvent(EVENT_MOVEMENT, urand(0, 5000));
                events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVEMENT:
                            events.ScheduleEvent(EVENT_MOVEMENT, UpdateMovementAndGetTimeForNextUpdate(PIECE_TYPE_PAWN));
                            break;
                        case EVENT_CAST_SPELL_ONE:
                            {
                                // Try to cast, if no targets found cast would be failed, so cooldown wouldn't apply of spell
                                me->CastSpell((Unit*)NULL, m_spellOne, false);

                                if (me->HasSpellCooldown(m_spellOne))
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                                else if (me->GetHealth() < me->GetMaxHealth())
                                    events.ScheduleEvent(EVENT_CAST_SPELL_TWO, 0);
                                else
                                    events.ScheduleEvent(EVENT_CAST_SPELL_ONE, 1000);
                            }
                            break;
                        case EVENT_CAST_SPELL_TWO:
                            me->CastSpell(me, m_spellTwo, false);
                            events.RescheduleEvent(EVENT_CAST_SPELL_ONE, 5000);
                            break;
                    }
                }
            }
        };
};

class spell_chess_click_on_piece : public SpellScriptLoader
{
    public:
        spell_chess_click_on_piece() : SpellScriptLoader("spell_chess_click_on_piece") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->CastSpell(target, 30532, false);
                    target->CastSpell(caster, 30019, false);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_control_piece : public SpellScriptLoader
{
    public:
        spell_chess_control_piece() : SpellScriptLoader("spell_chess_control_piece") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Player* player = GetTarget() ? GetTarget()->ToPlayer() : NULL;

                if (player)
                {
                    player->StopCastingCharm();
                    player->StopCastingBindSight();
                    player->RemoveAura(30532);
                    player->CastSpell(player, 30529, true);
                }
            }

            void OnApplyCharm(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();
                Player* player = GetCaster() ? GetCaster()->ToPlayer() : NULL;

                if (target && player)
                {
                    if (CharmInfo* charm = target->InitCharmInfo())
                    {
                        player->SetCharm(target, true);
                        charm->InitPossessCreateSpells();
                        player->CharmSpellInitialize();
                    }
                }
            }

            void OnRemoveCharm(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();
                Player* player = GetCaster() ? GetCaster()->ToPlayer() : NULL;

                if (target && player)
                {
                    player->SetCharm(target, false);
                    target->DeleteCharmInfo();
                    // For cases when aura removed on target death
                    player->RemoveAura(GetSpellInfo()->Id);
                }
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApplyCharm, EFFECT_2, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemoveCharm, EFFECT_2, SPELL_AURA_MOD_CHARM, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_chess_piece_move_selector : public SpellScriptLoader
{
    public:
        spell_chess_piece_move_selector() : SpellScriptLoader("spell_chess_piece_move_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (ChessGame* game = sChessEventMgr->GetGame(instance))
                            if (game->IsMoveAllowed(caster, target))
                                caster->CastSpell(target, 30012, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_piece_move_trigger : public SpellScriptLoader
{
    public:
        spell_chess_piece_move_trigger() : SpellScriptLoader("spell_chess_piece_move_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->CastSpell(target, 32745, false);
                    target->CastSpell(caster, 30253, false);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_move_to_square : public SpellScriptLoader
{
    public:
        spell_chess_move_to_square() : SpellScriptLoader("spell_chess_move_to_square") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    if (caster->IsAIEnabled())
                        caster->GetAI()->SetData(TYPE_SQUARE_STATE, DATA_SQUARE_OCCUPIED);

                    if (target->IsAIEnabled())
                        target->GetAI()->SetGUID(caster->GetGUID(), TYPE_SQUARE_GUID);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_face_square_selector : public SpellScriptLoader
{
    public:
        spell_chess_face_square_selector() : SpellScriptLoader("spell_chess_face_square_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (ChessGame* game = sChessEventMgr->GetGame(instance))
                            if (game->UpdatePieceFacing(caster, target))
                                target->CastSpell(caster, 30270, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_face_square : public SpellScriptLoader
{
    public:
        spell_chess_face_square() : SpellScriptLoader("spell_chess_face_square") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->SetFacingTo(target->GetAngle(caster));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_is_square_occupied_periodic : public SpellScriptLoader
{
    public:
        spell_chess_is_square_occupied_periodic() : SpellScriptLoader("spell_chess_is_square_occupied_periodic") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, 32260, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_npc_ai_take_action_melee : public SpellScriptLoader
{
    public:
        spell_chess_npc_ai_take_action_melee() : SpellScriptLoader("spell_chess_npc_ai_take_action_melee") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_TRIGGER_MELEE_ATTACK);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_npc_action_melee_attack : public SpellScriptLoader
{
    public:
        spell_chess_npc_action_melee_attack() : SpellScriptLoader("spell_chess_npc_action_melee_attack") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class ChessTargetCheck
            {
                public:
                    ChessTargetCheck(ChessGame* game, Unit* attackerPiece)
                        : m_game(game)
                        , m_attackerPiece(attackerPiece)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* targetPiece = object->ToUnit())
                            return !(m_game->PieceCanAttackMelee(m_attackerPiece, targetPiece));

                        return true;
                    }

                private:
                    ChessGame* m_game;
                    Unit* m_attackerPiece;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (ChessGame* game = sChessEventMgr->GetGame(instance))
                            targets.remove_if(ChessTargetCheck(game, caster));
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, 32247, false);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

namespace ChessSelector
{
    class FrontConeTargetCheck
    {
        public:
            FrontConeTargetCheck(uint8 facingType, int8 verticalIndex, int8 horizontalIndex)
                : m_facingType(facingType)
                , m_verticalIndex(verticalIndex)
                , m_horizontalIndex(horizontalIndex)
            { }

            bool operator()(WorldObject* object) const
            {
                Unit* targetPiece = object->ToUnit();

                if (!targetPiece || !targetPiece->IsAIEnabled())
                    return true;

                Unit* targetSquare = ObjectAccessor::GetUnit(*targetPiece, targetPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!targetSquare || !targetSquare->IsAIEnabled())
                    return true;

                // We can use int8 here because we need just compare indexes
                int8 targetVerticalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                int8 targetHorizontalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                if (m_facingType == DATA_VERTICAL_FACING_RIGHT && (m_horizontalIndex + 1) == targetHorizontalIndex ||
                    m_facingType == DATA_VERTICAL_FACING_LEFT && (m_horizontalIndex - 1) == targetHorizontalIndex)
                {
                    for (int8 i = m_verticalIndex - 1; i <= m_verticalIndex + 1; ++i)
                        if (i == targetVerticalIndex)
                            return false;
                }
                else if (m_facingType == DATA_HORIZONTAL_FACING_RIGHT && (m_verticalIndex + 1) == targetVerticalIndex ||
                    m_facingType == DATA_HORIZONTAL_FACING_LEFT && (m_verticalIndex - 1) == targetVerticalIndex)
                {
                    for (int8 i = m_horizontalIndex - 1; i <= m_horizontalIndex + 1; ++i)
                        if (i == targetHorizontalIndex)
                            return false;
                }

                return true;
            }

        private:
            uint8 m_facingType;
            int8 m_verticalIndex;
            int8 m_horizontalIndex;
    };

    class FrontLineTargetCheck
    {
        public:
            FrontLineTargetCheck(uint8 facingType, int8 verticalIndex, int8 horizontalIndex)
                : m_facingType(facingType)
                , m_verticalIndex(verticalIndex)
                , m_horizontalIndex(horizontalIndex)
            { }

            bool operator()(WorldObject* object) const
            {
                Unit* targetPiece = object->ToUnit();

                if (!targetPiece || !targetPiece->IsAIEnabled())
                    return true;

                Unit* targetSquare = ObjectAccessor::GetUnit(*targetPiece, targetPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!targetSquare || !targetSquare->IsAIEnabled())
                    return true;

                // We can use int8 here because we need just compare indexes
                int8 targetVerticalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                int8 targetHorizontalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                if ((m_facingType == DATA_VERTICAL_FACING_RIGHT || m_facingType == DATA_VERTICAL_FACING_LEFT) && m_verticalIndex == targetVerticalIndex)
                {
                    int8 diff = m_facingType == DATA_VERTICAL_FACING_RIGHT ? 1 : -1;

                    for (int8 i = 1; i <= 3 + 1; ++i)
                        if (m_horizontalIndex + (diff * i) == targetHorizontalIndex)
                            return false;
                }
                else if ((m_facingType == DATA_HORIZONTAL_FACING_RIGHT || m_facingType == DATA_HORIZONTAL_FACING_LEFT) && m_horizontalIndex == targetHorizontalIndex)
                {
                    int8 diff = m_facingType == DATA_HORIZONTAL_FACING_RIGHT ? 1 : -1;

                    for (int8 i = 1; i <= 3 + 1; ++i)
                        if (m_verticalIndex + (diff * i) == targetVerticalIndex)
                            return false;
                }

                return true;
            }

        private:
            uint8 m_facingType;
            int8 m_verticalIndex;
            int8 m_horizontalIndex;
    };

    class FrontPieceTargetCheck
    {
        public:
            FrontPieceTargetCheck(uint8 facingType, int8 verticalIndex, int8 horizontalIndex)
                : m_facingType(facingType)
                , m_verticalIndex(verticalIndex)
                , m_horizontalIndex(horizontalIndex)
            { }

            bool operator()(WorldObject* object) const
            {
                Unit* targetPiece = object->ToUnit();

                if (!targetPiece || !targetPiece->IsAIEnabled())
                    return true;

                Unit* targetSquare = ObjectAccessor::GetUnit(*targetPiece, targetPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!targetSquare || !targetSquare->IsAIEnabled())
                    return true;

                // We can use int8 here because we need just compare indexes
                int8 targetVerticalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                int8 targetHorizontalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                if (m_verticalIndex == targetVerticalIndex &&
                    ((m_facingType == DATA_VERTICAL_FACING_RIGHT && (m_horizontalIndex + 1) == targetHorizontalIndex) ||
                    (m_facingType == DATA_VERTICAL_FACING_LEFT && (m_horizontalIndex - 1) == targetHorizontalIndex)))
                    return false;

                if (m_horizontalIndex == targetHorizontalIndex &&
                    ((m_facingType == DATA_HORIZONTAL_FACING_RIGHT && (m_verticalIndex + 1) == targetVerticalIndex) ||
                    (m_facingType == DATA_HORIZONTAL_FACING_LEFT) && (m_verticalIndex - 1) == targetVerticalIndex))
                    return false;

                return true;
            }

        private:
            uint8 m_facingType;
            int8 m_verticalIndex;
            int8 m_horizontalIndex;
    };

    class CircleTargetCheck
    {
        public:
            CircleTargetCheck(uint8 facingType, int8 verticalIndex, int8 horizontalIndex)
                : m_facingType(facingType)
                , m_verticalIndex(verticalIndex)
                , m_horizontalIndex(horizontalIndex)
            { }

            bool operator()(WorldObject* object) const
            {
                Unit* targetPiece = object->ToUnit();

                if (!targetPiece || !targetPiece->IsAIEnabled())
                    return true;

                Unit* targetSquare = ObjectAccessor::GetUnit(*targetPiece, targetPiece->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                if (!targetSquare || !targetSquare->IsAIEnabled())
                    return true;

                // We can use int8 here because we need just compare indexes
                int8 targetVerticalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                int8 targetHorizontalIndex = targetSquare->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);

                for (int8 i = m_verticalIndex - 1; i <= m_verticalIndex + 1; ++i)
                    for (int8 j = m_horizontalIndex - 1; j <= m_horizontalIndex + 1; ++j)
                        if (i == targetVerticalIndex && j == targetHorizontalIndex)
                            return false;

                return true;
            }

        private:
            uint8 m_facingType;
            int8 m_verticalIndex;
            int8 m_horizontalIndex;
    };
};

class spell_chess_piece_front_aoe_enemy_attack_spell : public SpellScriptLoader
{
    public:
        spell_chess_piece_front_aoe_enemy_attack_spell() : SpellScriptLoader("spell_chess_piece_front_aoe_enemy_attack_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!(caster && caster->IsAIEnabled()))
                    targets.clear();
                else if (!targets.empty())
                {
                    Unit* square = ObjectAccessor::GetUnit(*caster, caster->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                    if (!square || !square->IsAIEnabled())
                        targets.clear();
                    else
                    {
                        // We can use int8 here because we need just compare indexes
                        int8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        int8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);
                        uint8 facingType = caster->GetAI()->GetData(TYPE_PIECE_FACING);

                        targets.remove_if(ChessSelector::FrontConeTargetCheck(facingType, verticalIndex, horizontalIndex));
                    }
                }

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_bishop_damage_spell : public SpellScriptLoader
{
    public:
        spell_chess_bishop_damage_spell() : SpellScriptLoader("spell_chess_bishop_damage_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!(caster && caster->IsAIEnabled()))
                    targets.clear();
                else if (!targets.empty())
                {
                    Unit* square = ObjectAccessor::GetUnit(*caster, caster->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                    if (!square || !square->IsAIEnabled())
                        targets.clear();
                    else
                    {
                        // We can use int8 here because we need just compare indexes
                        int8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        int8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);
                        uint8 facingType = caster->GetAI()->GetData(TYPE_PIECE_FACING);

                        targets.remove_if(ChessSelector::FrontLineTargetCheck(facingType, verticalIndex, horizontalIndex));
                    }
                }

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_piece_front_enemy_attack_spell : public SpellScriptLoader
{
    public:
        spell_chess_piece_front_enemy_attack_spell() : SpellScriptLoader("spell_chess_piece_front_enemy_attack_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!(caster && caster->IsAIEnabled()))
                    targets.clear();
                else if (!targets.empty())
                {
                    Unit* square = ObjectAccessor::GetUnit(*caster, caster->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                    if (!square || !square->IsAIEnabled())
                        targets.clear();
                    else
                    {
                        // We can use int8 here because we need just compare indexes
                        int8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        int8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);
                        uint8 facingType = caster->GetAI()->GetData(TYPE_PIECE_FACING);

                        targets.remove_if(ChessSelector::FrontPieceTargetCheck(facingType, verticalIndex, horizontalIndex));
                    }
                }

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_rook_aoe_damage_spell : public SpellScriptLoader
{
    public:
        spell_chess_rook_aoe_damage_spell() : SpellScriptLoader("spell_chess_rook_aoe_damage_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!(caster && caster->IsAIEnabled()))
                    targets.clear();
                else if (!targets.empty())
                {
                    Unit* square = ObjectAccessor::GetUnit(*caster, caster->GetAI()->GetGUID(TYPE_SQUARE_GUID));

                    if (!square || !square->IsAIEnabled())
                        targets.clear();
                    else
                    {
                        // We can use int8 here because we need just compare indexes
                        int8 verticalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_VERTICAL);
                        int8 horizontalIndex = square->GetAI()->GetData(TYPE_BOARD_POSITION_HORIZONTAL);
                        uint8 facingType = caster->GetAI()->GetData(TYPE_PIECE_FACING);

                        targets.remove_if(ChessSelector::CircleTargetCheck(facingType, verticalIndex, horizontalIndex));
                    }
                }

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_king_buff_spell : public SpellScriptLoader
{
    public:
        spell_chess_king_buff_spell() : SpellScriptLoader("spell_chess_king_buff_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_fury_of_medivh : public SpellScriptLoader
{
    public:
        spell_chess_fury_of_medivh() : SpellScriptLoader("spell_chess_fury_of_medivh") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].CalcValue(), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_hand_of_medivh : public SpellScriptLoader
{
    public:
        spell_chess_hand_of_medivh() : SpellScriptLoader("spell_chess_hand_of_medivh") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, 39339, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_chess_fury_of_medivh_damage : public SpellScriptLoader
{
    public:
        spell_chess_fury_of_medivh_damage() : SpellScriptLoader("spell_chess_fury_of_medivh_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargetsAlliance(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (ChessGame* game = sChessEventMgr->GetGame(instance))
                            if (game->GetAICollor() == DATA_COLOR_WHITE)
                                targets.clear();
            }

            void FilterTargetsHorde(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (ChessGame* game = sChessEventMgr->GetGame(instance))
                            if (game->GetAICollor() == DATA_COLOR_BLACK)
                                targets.clear();
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsAlliance, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsHorde, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_chess_event()
{
    new boss_chess_echo_of_medivh();
    new npc_chess_square();
    new npc_chess_fake_square();
    new npc_chess_piece_king("npc_chess_piece_white_king", 37150, 37474, 37471, DATA_COLOR_WHITE, 6164);
    new npc_chess_piece_queen("npc_chess_piece_white_queen", 37149, 37462, 37465, DATA_COLOR_WHITE, 6164);
    new npc_chess_piece_bishop("npc_chess_piece_white_bishop", 37147, 37455, 37459, DATA_COLOR_WHITE, 1262);
    new npc_chess_piece_knight("npc_chess_piece_white_knight", 37143, 37453, 37498, DATA_COLOR_WHITE, 729);
    new npc_chess_piece_rook("npc_chess_piece_white_rook", 37142, 37427, 37432, DATA_COLOR_WHITE, 1408);
    new npc_chess_piece_pawn("npc_chess_piece_white_pawn", 32227, 37406, 37414, DATA_COLOR_WHITE, 6164);
    new npc_chess_piece_king("npc_chess_piece_black_king", 37348, 37476, 37472, DATA_COLOR_BLACK, 2694);
    new npc_chess_piece_queen("npc_chess_piece_black_queen", 37345, 37463, 37469, DATA_COLOR_BLACK, 6649);
    new npc_chess_piece_bishop("npc_chess_piece_black_bishop", 37337, 37456, 37461, DATA_COLOR_BLACK, 6026);
    new npc_chess_piece_knight("npc_chess_piece_black_knight", 37339, 37454, 37502, DATA_COLOR_BLACK, 437);
    new npc_chess_piece_rook("npc_chess_piece_black_rook", 37220, 37428, 37434, DATA_COLOR_BLACK, 6267);
    new npc_chess_piece_pawn("npc_chess_piece_black_pawn", 32228, 37413, 37416, DATA_COLOR_BLACK, 6362);

    new spell_chess_click_on_piece();
    new spell_chess_control_piece();
    new spell_chess_piece_move_selector();
    new spell_chess_piece_move_trigger();
    new spell_chess_move_to_square();
    new spell_chess_face_square_selector();
    new spell_chess_face_square();
    new spell_chess_is_square_occupied_periodic();
    new spell_chess_npc_ai_take_action_melee();
    new spell_chess_npc_action_melee_attack();
    new spell_chess_piece_front_aoe_enemy_attack_spell();
    new spell_chess_bishop_damage_spell();
    new spell_chess_piece_front_enemy_attack_spell();
    new spell_chess_rook_aoe_damage_spell();
    new spell_chess_king_buff_spell();
    new spell_chess_fury_of_medivh();
    new spell_chess_hand_of_medivh();
    new spell_chess_fury_of_medivh_damage();
}
