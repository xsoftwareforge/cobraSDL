//-----------------------------------------------------------------------------
// Simple TicTacToe demo built on cobraSDL
//-----------------------------------------------------------------------------
#include "cobraSDL/cobraMain.h"
#include "cobraSDL/cobraBitmapFont.h"
#include "cobraSDL/misc.h"

#include <array>
#include <cobraRender2D.h>

class TicTacToeGame : public CobraMain
{
    typedef CobraMain Parent;
private:
    enum Player : int { None = 0, PlayerX = 1, PlayerO = 2 };

    CobraTexture* mFontTex = nullptr;
    CobraTexture* mBackgroundTex = nullptr;
    cobraBitmapFont* mCellLabels[9] = {0};
    cobraBitmapFont* mStatusLabel = nullptr;
    cobraBitmapFont* mHintLabel = nullptr;
    // cobraBitmapFont* mGridLabels[4] = {0}; // simple text-based grid lines

    std::array<Player, 9> mBoard;
    Player mCurrentPlayer = PlayerX;
    bool mGameOver = false;
    int mMoveCount = 0;

    // Board layout
    int mCellSize = 150;
    int mBoardSize = 450;
    int mBoardLeft = 0;
    int mBoardTop = 0;

public:
    bool Initialize() override
    {
        if (!Parent::Initialize()) return false;

        // Use a monospace font from local art.
        mFontTex = loadTexture("art/fonts/monoSpace_13x28.bmp", 10, 10, false);
        if (!mFontTex)
            return false;

        mBackgroundTex = loadTexture("art/background.bmp", 1, 1, false);

        mBoardSize = mCellSize * 3;
        mBoardLeft = (int)(getScreen()->getCenterX() - (mBoardSize / 2));
        mBoardTop  = (int)(getScreen()->getCenterY() - (mBoardSize / 2));

        // Create cell labels
        int idx = 0;
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                cobraBitmapFont* lbl = new cobraBitmapFont(mFontTex, getScreen());
                lbl->setCharSize(64, 64);
                int x = mBoardLeft + col * mCellSize + (mCellSize / 2) - 20;
                int y = mBoardTop + row * mCellSize + (mCellSize / 2) - 32;
                lbl->set(" ", x, y, 64, 64);
                lbl->setLayer(0.1f);
                queueObject(lbl);
                mCellLabels[idx++] = lbl;
            }
        }

        // Grid lines (text-based)
        buildGridLabels();

        mStatusLabel = new cobraBitmapFont(mFontTex, getScreen());
        //mStatusLabel->set("Player X turn", 10, 10, 26, 32, 0.9f, 0.9f, 1.f, 1.f);
        mStatusLabel->set("Player X turn", getScreen()->getCenterX(), mBoardTop - 50, 26, 32, { 0.9f, 0.9f, 1.f, 1.f} );
        mStatusLabel->setAlign(FontAlign_Center);
        mStatusLabel->setLayer(0.05f);
        queueObject(mStatusLabel);

        mHintLabel = new cobraBitmapFont(mFontTex, getScreen());
        mHintLabel->set("Click cells to play. Press R to reset.", getScreen()->getCenterX() , mBoardTop + mBoardSize + 30,
                        18, 24, { 0.8f, 0.8f, 0.8f, 1.f } );
        mHintLabel->setAlign(FontAlign_Center);
        mHintLabel->setLayer(0.05f);
        queueObject(mHintLabel);

        resetBoard();
        return true;
    }

    void Deinitialize() override
    {
        Parent::Deinitialize();
    }

    void resetBoard()
    {
        mBoard.fill(Player::None);
        mCurrentPlayer = PlayerX;
        mGameOver = false;
        mMoveCount = 0;
        updateCellLabels();
        mStatusLabel->setCaption("Player X turn");
    }

    void buildGridLabels()
    {
        // Two vertical and two horizontal lines made of characters.
        // Vertical lines
        // const char* vLine = "||||||||||||||||||||||||||||||||||||";
        // int vCharW = 8;
        // int vCharH = 12;
        // int xOffsets[2] = { mBoardLeft + mCellSize, mBoardLeft + 2 * mCellSize };
        // for (int i = 0; i < 2; i++) {
        //     cobraBitmapFont* line = new cobraBitmapFont(mFontTex, getScreen());
        //     line->set(vLine, xOffsets[i], mBoardTop + 10, vCharW, vCharH, 0.5f, 0.5f, 0.5f, 1.f);
        //     line->setLayer(0.2f);
        //     queueObject(line);
        //     mGridLabels[i] = line;
        // }
        // // Horizontal lines
        // const char* hLine = "----------------------------------------";
        // int hCharW = 10;
        // int hCharH = 8;
        // int yOffsets[2] = { mBoardTop + mCellSize, mBoardTop + 2 * mCellSize };
        // for (int i = 0; i < 2; i++) {
        //     cobraBitmapFont* line = new cobraBitmapFont(mFontTex, getScreen());
        //     line->set(hLine, mBoardLeft, yOffsets[i], hCharW, hCharH, 0.5f, 0.5f, 0.5f, 1.f);
        //     line->setLayer(0.2f);
        //     queueObject(line);
        //     mGridLabels[2 + i] = line;
        // }
    }

    void updateCellLabels()
    {
        for (int i = 0; i < 9; i++) {
            const char* text = " ";
            float r = 0.8f, g = 0.8f, b = 0.8f;
            Color4F lColor = { 0.8f, 0.8f, 0.8f, 1.f};
            if (mBoard[i] == PlayerX) {
                text = "X";
                lColor.r = 0.1f; lColor.g = 0.7f; lColor.b = 1.f;
            } else if (mBoard[i] == PlayerO) {
                text = "O";
                lColor.r = 1.f; lColor.g = 0.4f; lColor.b = 0.2f;
            }
            mCellLabels[i]->set(text, mCellLabels[i]->getX(), mCellLabels[i]->getY(),
                                 64, 64, lColor);
        }
    }

    Player checkWinner() const
    {
        const int wins[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8}, // rows
            {0,3,6}, {1,4,7}, {2,5,8}, // cols
            {0,4,8}, {2,4,6}           // diags
        };
        for (auto& w : wins) {
            Player a = mBoard[w[0]];
            if (a != None && a == mBoard[w[1]] && a == mBoard[w[2]])
                return a;
        }
        return None;
    }

    int findLineMove(Player target) const
    {
        const int wins[8][3] = {
            {0,1,2}, {3,4,5}, {6,7,8},
            {0,3,6}, {1,4,7}, {2,5,8},
            {0,4,8}, {2,4,6}
        };
        for (auto& w : wins) {
            int a = w[0], b = w[1], c = w[2];
            Player pa = mBoard[a], pb = mBoard[b], pc = mBoard[c];
            int emptyIdx = -1;
            int countTarget = 0;
            if (pa == None) emptyIdx = a; else if (pa == target) countTarget++;
            if (pb == None) emptyIdx = b; else if (pb == target) countTarget++;
            if (pc == None) emptyIdx = c; else if (pc == target) countTarget++;
            if (countTarget == 2 && emptyIdx != -1)
                return emptyIdx;
        }
        return -1;
    }

    void performAIMove()
    {
        if (mGameOver || mCurrentPlayer != PlayerO)
            return;

        // 1) Win if possible
        int move = findLineMove(PlayerO);
        // 2) Block opponent
        if (move == -1)
            move = findLineMove(PlayerX);
        // 3) Take center
        if (move == -1 && mBoard[4] == None)
            move = 4;
        // 4) Take a corner
        if (move == -1) {
            const int corners[4] = {0,2,6,8};
            for (int c : corners) {
                if (mBoard[c] == None) { move = c; break; }
            }
        }
        // 5) Take a side
        if (move == -1) {
            const int sides[4] = {1,3,5,7};
            for (int s : sides) {
                if (mBoard[s] == None) { move = s; break; }
            }
        }
        // 6) Fallback
        if (move == -1) {
            for (int i = 0; i < 9; i++) {
                if (mBoard[i] == None) { move = i; break; }
            }
        }

        if (move != -1)
            placeMove(move);
    }

    void placeMove(int cell)
    {
        if (mGameOver || cell < 0 || cell >= 9)
            return;
        if (mBoard[cell] != None)
            return;

        mBoard[cell] = mCurrentPlayer;
        mMoveCount++;
        updateCellLabels();

        Player winner = checkWinner();
        if (winner != None) {
            mStatusLabel->setCaption(winner == PlayerX ? "Player X wins!" : "Player O wins!");
            mGameOver = true;
            return;
        }
        if (mMoveCount >= 9) {
            mStatusLabel->setCaption("Draw! Press R to reset.");
            mGameOver = true;
            return;
        }

        mCurrentPlayer = (mCurrentPlayer == PlayerX) ? PlayerO : PlayerX;
        mStatusLabel->setCaption(mCurrentPlayer == PlayerX ? "Player X turn" : "Player O turn");


        // AI plays as Player O.
        if (!mGameOver && mCurrentPlayer == PlayerO)
            performAIMove();
    }

    void handleClick(int mouseX, int mouseY)
    {
        if (mGameOver || mCurrentPlayer != PlayerX)
            return;
        if (mouseX < mBoardLeft || mouseX >= mBoardLeft + mBoardSize
            || mouseY < mBoardTop || mouseY >= mBoardTop + mBoardSize)
            return;

        int col = (mouseX - mBoardLeft) / mCellSize;
        int row = (mouseY - mBoardTop) / mCellSize;
        int cell = row * 3 + col;
        placeMove(cell);
    }

    void onKeyEvent(SDL_KeyboardEvent event) override
    {
#ifdef COBRA_SDL3
        bool isKeyUp = (event.type == SDL_EVENT_KEY_UP);
        SDL_Keymod mods = event.mod;
        SDL_Keycode key = event.key;
        const SDL_Keycode KEY_R = SDLK_R;
#else
        bool isKeyUp = (event.type == SDL_KEYUP);
        SDL_Keymod mods = (SDL_Keymod)event.keysym.mod;
        SDL_Keycode key = event.keysym.sym;
        const SDL_Keycode KEY_R = SDLK_r;
#endif
        (void)mods;

        if (!isKeyUp)
            return;

        switch (key) {
            case SDLK_ESCAPE:
                TerminateApplication();
                break;
            case KEY_R:
                resetBoard();
                break;
            default:
                break;
        }
    }

    void onMouseButtonEvent(SDL_MouseButtonEvent event) override
    {
#ifdef COBRA_SDL3
        bool isDown = event.down;
        Uint8 button = event.button;
        int mx = (int)event.x;
        int my = (int)event.y;
#else
        bool isDown = (event.type == SDL_MOUSEBUTTONDOWN);
        Uint8 button = event.button;
        int mx = event.x;
        int my = event.y;
#endif
        if (!isDown)
            return;
        if (button != SDL_BUTTON_LEFT)
            return;

        // Convert to logical coords using screen scale
        float lX = (float)mx / getScreen()->getScaleX();
        float lY = (float)my / getScreen()->getScaleY();

        handleClick((int)lX, (int)lY);
    }

    void onDraw() override
    {
        // Log("DEBUG screen: center: %d,%d size: %dx%d", getScreen()->getCenterX(),
        //     getScreen()->getCenterY(), getScreen()->getWidth(), getScreen()->getHeight());

        if (mBackgroundTex && getScreen()) {
            //FIXME uglyDraw2DStretch
            Render2D.uglyDraw2DStretch(
                mBackgroundTex, 0,
                getScreen()->getCenterX(),
                getScreen()->getCenterY(),
                0.95f,
                getScreen()->getWidth(),
                getScreen()->getHeight(),
                0.f, false, false, 0.0f, false);
        }
        // Render2D.drawLine(0,0,100,100);
        // Render2D.drawRect(100,100,200,200);
        // Render2D.drawCircle(getScreen()->getCenterX(),getScreen()->getCenterY(),100);
    }

};

int main(int argc, char** argv)
{
    (void)argc; (void)argv;
    TicTacToeGame* game = new TicTacToeGame();
    game->mSettings.Caption = "TicTacToe";
    game->mSettings.Version = "0.2";
    game->mSettings.ScreenWidth = 900;
    game->mSettings.ScreenHeight = 600;
    game->mSettings.ScaleScreen = true;
    game->mSettings.Vsync = true;
    game->mSettings.minDt = 16;
    game->mSettings.Fsaa = 0;
    game->mSettings.minWindowSize = { 300, 200 };
    game->Execute();
    SAFE_DELETE(game);
    return 0;
}
