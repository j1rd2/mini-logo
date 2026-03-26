#include "App.h"
#include "raylib.h"
#include <string>
#include <vector>

static std::string WrapTextBox(const std::string& text, int maxWidth, int fontSize)
{
    std::string wrapped;
    std::string currentLine;
    std::string currentWord;

    for (char c : text)
    {
        if (c == '\n')
        {
            if (!currentWord.empty())
            {
                std::string testLine = currentLine + currentWord;
                if (MeasureText(testLine.c_str(), fontSize) <= maxWidth)
                {
                    currentLine += currentWord;
                }
                else
                {
                    if (!currentLine.empty()) wrapped += currentLine + '\n';
                    else wrapped += currentWord + '\n';
                    currentLine.clear();
                }
                currentWord.clear();
            }

            wrapped += currentLine + '\n';
            currentLine.clear();
            continue;
        }

        currentWord += c;

        // if space, try to commit the word
        if (c == ' ')
        {
            std::string testLine = currentLine + currentWord;
            if (MeasureText(testLine.c_str(), fontSize) <= maxWidth)
            {
                currentLine += currentWord;
            }
            else
            {
                wrapped += currentLine + '\n';
                currentLine = currentWord;
            }
            currentWord.clear();
        }

        // if a single long word exceeds width, split by characters
        if (!currentWord.empty() && MeasureText(currentWord.c_str(), fontSize) > maxWidth)
        {
            for (char wc : currentWord)
            {
                std::string testLine = currentLine + wc;
                if (MeasureText(testLine.c_str(), fontSize) <= maxWidth)
                {
                    currentLine += wc;
                }
                else
                {
                    wrapped += currentLine + '\n';
                    currentLine = std::string(1, wc);
                }
            }
            currentWord.clear();
        }
    }

    if (!currentWord.empty())
    {
        std::string testLine = currentLine + currentWord;
        if (MeasureText(testLine.c_str(), fontSize) <= maxWidth)
        {
            currentLine += currentWord;
        }
        else
        {
            if (!currentLine.empty()) wrapped += currentLine + '\n';
            currentLine = currentWord;
        }
    }

    wrapped += currentLine;
    return wrapped;
}

static int CountLines(const std::string& text)
{
    if (text.empty()) return 1;

    int lines = 1;
    for (char c : text)
    {
        if (c == '\n') lines++;
    }
    return lines;
}

static bool FitsInTextBox(const std::string& text, int maxWidth, int maxLines, int fontSize)
{
    std::string wrapped = WrapTextBox(text, maxWidth, fontSize);
    return CountLines(wrapped) <= maxLines;
}

void App::run() {
    const int screenWidth = 1000;
    const int screenHeight = 700;

    const int fontSize = 24;
    const int lineHeight = fontSize + 6;

    std::string rawText;
    std::string wrappedText;

    Rectangle sceneBox = { 20, 60, 960, 400 };
    Rectangle commandBox = { 20, 480, 960, 200 };
    Rectangle textBox = {
        commandBox.x + 15,
        commandBox.y + 15,
        commandBox.width - 30,
        commandBox.height - 30
    };

    bool mouseOnText = false;
    bool textBoxActive = false;
    int framesCounter = 0;

    const int promptWidth = 25;     // width reserved for "> "
    const int leftPadding = 10;
    const int topPadding = 10;
    const int usableWidth = (int)textBox.width - leftPadding - promptWidth - 10;
    const int usableHeight = (int)textBox.height - 20;
    const int maxLines = usableHeight / lineHeight;

    InitWindow(screenWidth, screenHeight, "Turtle Interpreter");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        mouseOnText = CheckCollisionPointRec(GetMousePosition(), textBox);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            textBoxActive = mouseOnText;
        }

        if (textBoxActive) {
            int key = GetCharPressed();

            while (key > 0) {
                if (key >= 32 && key <= 125) {
                    std::string candidate = rawText + (char)key;

                    if (FitsInTextBox(candidate, usableWidth, maxLines, fontSize)) {
                        rawText = candidate;
                    }
                }

                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_ENTER)) {
                std::string candidate = rawText + '\n';

                if (FitsInTextBox(candidate, usableWidth, maxLines, fontSize)) {
                    rawText = candidate;
                }
            }

            if (IsKeyPressed(KEY_BACKSPACE) && !rawText.empty()) {
                rawText.pop_back();
            }

            wrappedText = WrapTextBox(rawText, usableWidth, fontSize);
            framesCounter++;
        } else {
            wrappedText = WrapTextBox(rawText, usableWidth, fontSize);
            framesCounter = 0;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Mini LOGO - setup OK", 20, 20, 24, DARKGRAY);

        DrawRectangleLinesEx(sceneBox, 1, LIGHTGRAY);
        DrawRectangleLinesEx(commandBox, 1, GRAY);

        DrawRectangleRec(textBox, WHITE);
        DrawRectangleLinesEx(
            textBox,
            2,
            textBoxActive ? BLUE : (mouseOnText ? DARKGRAY : GRAY)
        );

        DrawText("> ", (int)textBox.x + leftPadding, (int)textBox.y + topPadding, fontSize, RED);

        DrawText(
            wrappedText.c_str(),
            (int)textBox.x + leftPadding + promptWidth,
            (int)textBox.y + topPadding,
            fontSize,
            BLACK
        );

        // blinking cursor
        if (textBoxActive && ((framesCounter / 20) % 2 == 0)) {
            std::string displayForCursor = wrappedText;
            int lastBreak = (int)displayForCursor.find_last_of('\n');

            std::string lastLine;
            int lineIndex = 0;

            if (lastBreak == std::string::npos) {
                lastLine = displayForCursor;
                lineIndex = 0;
            } else {
                lastLine = displayForCursor.substr(lastBreak + 1);
                lineIndex = CountLines(displayForCursor) - 1;
            }

            int cursorX = (int)textBox.x + leftPadding + promptWidth + MeasureText(lastLine.c_str(), fontSize);
            int cursorY = (int)textBox.y + topPadding + (lineIndex * lineHeight);

            DrawText("_", cursorX, cursorY, fontSize, BLACK);
        }

        DrawCircle(500, 280, 8, GREEN);

        EndDrawing();
    }

    CloseWindow();
}