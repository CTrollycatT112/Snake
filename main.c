// --------------------------------------------------------------------------
// RETRO SNAKE REMAKE
// FULLY COMPATIBLE WITH C, SO YOU CAN CHANGE THIS FILE TO '.c' IF YOU WANT
// NO C/C++ LIBRARIES, SELF CONTAINED BESIDES RAYLIB (AVAILABLE WITH C)
// --------------------------------------------------------------------------
#include <raylib.h>

// ----------------------------------------------------------------------------------------------------
// DISABLE TO RUN THE ORIGINAL NOKIA VERSION (SAME PROPERTIES AS THE NOKIA VERSION ATLEAST..)
#ifndef EXECUTABLE_COMPILED_FOR_DESKTOP_PC
#define EXECUTABLE_COMPILED_FOR_DESKTOP_PC
#endif
// ----------------------------------------------------------------------------------------------------

// --------------------------------------------------------------------
// C COMPATIBLE MACRO FOR SUCCESS (0 = SUCCESS IN INT RETURN)
#ifndef EXIT_SUCCESS
#define EXIT_SUCCESS 0
#endif

// C COMPATIBLE MACRO FOR FAILURE (1 = FAILURE IN INT RETURN)
#ifndef EXIT_FAILURE
#define EXIT_FAILURE 1
#endif

// C COMPATIBLE BOOL TYPE
#ifndef BOOL
#define BOOL  int
#endif

// C COMPATIBLE BOOL VALUE (FALSE)
#ifndef FALSE
#define FALSE 0
#endif

// C COMPATIBLE BOOL VALUE (TRUE)
#ifndef TRUE
#define TRUE  1
#endif
// --------------------------------------------------------------------

// --------------------------------------------------------------------
#define SCALE           10
#define VIRTUAL_WIDTH   84
#define VIRTUAL_HEIGHT  48

#define MOVETICK 0

#ifdef EXECUTABLE_COMPILED_FOR_DESKTOP_PC
#define WINDOW_WIDTH  (VIRTUAL_WIDTH * SCALE)
#define WINDOW_HEIGHT (VIRTUAL_HEIGHT * SCALE)
#define TARGET_FPS    60
#define MOVEDELAY     9
#define GRIDSIZE 30
#else
#define WINDOW_WIDTH  VIRTUAL_WIDTH
#define WINDOW_HEIGHT WINDOW_HEIGHT
#define TARGET_FPS 10
#define MOVEDELAY  1
#define GRIDSIZE   1
#endif

#define RECTX ((WINDOW_WIDTH / GRIDSIZE) / 2) * GRIDSIZE
#define RECTY ((WINDOW_HEIGHT / GRIDSIZE) / 2) * GRIDSIZE

#define DIRX -1
#define DIRY 0

#define SPEED 1

#define ARECTX (((WINDOW_WIDTH / GRIDSIZE) / 2) + 2) * GRIDSIZE
#define ARECTY (((WINDOW_HEIGHT / GRIDSIZE) / 2) + 2) * GRIDSIZE

#define BGCOLOR    CLITERAL(Color) { 15,  35,  15,  255 }
#define RECTCOLOR  CLITERAL(Color) { 50,  205, 50, 255  }
#define ARECTCOLOR CLITERAL(Color) { 255, 8, 0, 255 }
#define PAUSECOLOR CLITERAL(Color) { 20, 20, 35, 255 }

#define MAX_GRID_X (WINDOW_WIDTH  / grid_size) - 1
#define MAX_GRID_Y (WINDOW_HEIGHT / grid_size) - 1

#define MAX_SNAKE_LENGTH 50

#define PENDING_GROWTH 0

// --------------------------------------------------------------------

void draw_menu(const char* text, const char* second_text)
{
    ClearBackground(PAUSECOLOR);
    DrawText(text, (WINDOW_WIDTH / 2) - (MeasureText(text, 30) / 2), 30, 30, WHITE);
    DrawText(second_text, (WINDOW_WIDTH / 2) - (MeasureText(second_text, 20) / 2), 70, 20, RAYWHITE);
}

void end_game(Sound die_sfx, Music bg_music, BOOL *is_paused, int *dir_x, int *dir_y, int snake_x[], int snake_y[], int *snake_length, int *score, int *pend_growth, BOOL play_sound)
{
    if (play_sound)
    {
        PlaySound(die_sfx);
    }
    SeekMusicStream(bg_music, 0.0f);
    *is_paused = FALSE;
    *dir_x = DIRX;
    *dir_y = DIRY;
    snake_x[0] = RECTX;
    snake_y[0] = RECTY;
    *snake_length = 1;
    *score = 0;
    *pend_growth = 0;
}

int main(int argc, char** argv)
{
    BOOL  exit_code;
    BOOL  is_paused = FALSE;
    BOOL  has_won   = FALSE;
    BOOL  has_lost  = FALSE;

    int   snake_x[MAX_SNAKE_LENGTH] = { RECTX };
    int   snake_y[MAX_SNAKE_LENGTH] = { RECTY };

    int   snake_length = 1;
    int   arect_x      = ARECTX;
    int   arect_y      = ARECTY;
    int   dir_x        = DIRX;
    int   dir_y        = DIRY;
    int   grid_size    = GRIDSIZE;
    int   move_timer   = MOVETICK;
    int   move_delay   = MOVEDELAY;
    int   pend_growth  = PENDING_GROWTH;
    Color rect_color   = RECTCOLOR;
    Color arect_color  = ARECTCOLOR;
    Color bg_color     = BGCOLOR;

    int   score        = 0;
    int   high_score   = 0;

    InitWindow(WINDOW_WIDTH,
              WINDOW_HEIGHT, 
               "Retro Snake");

    SetTargetFPS(TARGET_FPS);

    ChangeDirectory(GetApplicationDirectory());
    InitAudioDevice();

    Music bg_music   = LoadMusicStream("resources/bg_music.mp3");
    bg_music.looping = true;
    Sound eat_sfx    = LoadSound("resources/eat.wav");
    Sound die_sfx    = LoadSound("resources/die.wav");

    PlayMusicStream(bg_music);

    Image icon = GenImageColor(grid_size, grid_size, arect_color);
    SetWindowIcon(icon);
    UnloadImage(icon);

    while(WindowShouldClose() == FALSE)
    {
        if (IsKeyPressed(KEY_SPACE) && !has_won && !has_lost)
        {
            is_paused = !is_paused;
        }

        if (!is_paused)
        {
            UpdateMusicStream(bg_music);
            ResumeMusicStream(bg_music);

            if (IsKeyPressed(KEY_LEFT) && dir_x == 0)
            {
                dir_x = -SPEED;
                dir_y = 0;
            }
            else if (IsKeyPressed(KEY_RIGHT) && dir_x == 0)
            {
                dir_x = SPEED;
                dir_y = 0;
            }
            else if (IsKeyPressed(KEY_UP) && dir_y == 0)
            {
                dir_y = -SPEED;
                dir_x = 0;
            }
            else if (IsKeyPressed(KEY_DOWN) && dir_y == 0)
            {
                dir_y = SPEED;
                dir_x = 0;
            }

            move_timer++;

            if (move_timer >= move_delay)
            {
                if (pend_growth > 0) 
                {
                    snake_length++;
                    pend_growth--;
                }

                for (int i = snake_length - 1; i > 0; i--)
                {
                    snake_x[i] = snake_x[i - 1];
                    snake_y[i] = snake_y[i - 1];
                }

                snake_x[0] += dir_x * grid_size;
                snake_y[0] += dir_y * grid_size;
                move_timer = MOVETICK;
            }

            if (snake_x[0] + grid_size > WINDOW_WIDTH || snake_x[0] < 0 || snake_y[0] + grid_size > WINDOW_HEIGHT || snake_y[0] < 0) {
                is_paused = TRUE;
                has_lost = TRUE;
                PlaySound(die_sfx);
            }

            for (int i = 1; i < snake_length; i++)
            {
                if (snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i])
                {
                    is_paused = TRUE;
                    has_lost  = TRUE;
                    PlaySound(die_sfx);
                    break;
                }
            }

            if (snake_x[0] == arect_x && snake_y[0] == arect_y)
            {
                PlaySound(eat_sfx);
                score++;
                if (score > high_score)
                {
                    high_score = score;
                }
                
                if (score >= MAX_SNAKE_LENGTH)
                {
                    is_paused = TRUE;
                    has_won = TRUE;
                }
                else
                {
                    pend_growth++;
                }
                
                BOOL on_snake = TRUE;
                while (on_snake)
                {
                    arect_x = GetRandomValue(0, (WINDOW_WIDTH / grid_size) - 1) * grid_size;
                    arect_y = GetRandomValue(2, (WINDOW_HEIGHT / grid_size) - 1) * grid_size;
                    
                    on_snake = FALSE;
                    for (int i = 0; i < snake_length; i++)
                    {
                        if (arect_x == snake_x[i] && arect_y == snake_y[i])
                        {
                            on_snake = TRUE;
                            break;
                        }
                    }
                }
            }
        }
        else
        {
            PauseMusicStream(bg_music);
        }
                
        BeginDrawing();
        ClearBackground(bg_color);

        if (!is_paused)
        {
            for (int i = 0; i < snake_length; i++)
            {
                DrawRectangle(snake_x[i], snake_y[i], grid_size, grid_size, rect_color);
            }

            DrawRectangle(arect_x, arect_y, grid_size, grid_size, arect_color);

            const char* score_text = TextFormat("Score: %d", score);
            const char* high_score_text = TextFormat("High Score: %d", high_score);
            const char* pause_hint_text = "Press SPACE to pause";
            
            DrawText(high_score_text, 10, 10, 20, WHITE);
            DrawText(score_text, (WINDOW_WIDTH / 2) - (MeasureText(score_text, 20) / 2), 10, 20, WHITE);
            DrawText(pause_hint_text, WINDOW_WIDTH - MeasureText(pause_hint_text, 20) - 10, 10, 20, WHITE);
        }
        else
        {
            if (has_won)
            {
                draw_menu("YOU WIN", "PRESS SPACE TO RESET");
                if (IsKeyPressed(KEY_SPACE))
                {
                    end_game(die_sfx, bg_music, &is_paused, &dir_x, &dir_y, snake_x, snake_y, &snake_length, &score, &pend_growth, FALSE);
                    has_won = FALSE;
                }
            }
            else if (has_lost)
            {
                draw_menu("GAME OVER", "PRESS SPACE TO RESTART");
                if (IsKeyPressed(KEY_SPACE))
                {
                    end_game(die_sfx, bg_music, &is_paused, &dir_x, &dir_y, snake_x, snake_y, &snake_length, &score, &pend_growth, FALSE);
                    has_lost = FALSE;
                }
            }
            else
            {
                draw_menu("PAUSED", "PRESS SPACE TO RESUME");
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return EXIT_SUCCESS;
}
