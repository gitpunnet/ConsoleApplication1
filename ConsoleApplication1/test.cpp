#include "raylib.h"
#include <random>
#include <string>
#include <chrono>

int get_days_of_week(int year, int month, int day) {
    static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    year -= month < 3;
    return (year + (year / 4) - (year / 100) + (year / 400) + t[month - 1] + day) % 7;
}

int get_days_in_moth(int month, int year) {
    if (month == 2) {
        bool is_leap_year = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        return is_leap_year ? 29 : 28;
    }
    if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    else {
        return 31;
    }
}

int main()
{
    // 1. Initialize the Raylib window
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Random Date Generator - Raylib Edition");

    std::random_device rd;
    std::mt19937 gen(rd());

    auto now = std::chrono::system_clock::now();
    auto gap = now.time_since_epoch();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(gap).count();
    int current_year = 1970 + (seconds / (365.2425 * 24 * 60 * 60));

    std::string months[] = { "", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" };
    std::string days_of_week[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };

    std::uniform_int_distribution<int> distribution_y(2020, current_year);
    std::uniform_int_distribution<int> distribution_m(1, 12);

    // Initial random date generation
    int random_year = distribution_y(gen);
    int random_month = distribution_m(gen);
    int max_day = get_days_in_moth(random_month, random_year);

    std::uniform_int_distribution<int> distribution_d(1, max_day);
    int random_day = distribution_d(gen);
    int days_index = get_days_of_week(random_year, random_month, random_day);

    // Set frame rate to 60 frames per second
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // 2. Update logic: Generate a new date if SPACE is pressed or mouse is clicked
        if (IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            random_year = distribution_y(gen);
            random_month = distribution_m(gen);
            max_day = get_days_in_moth(random_month, random_year);

            std::uniform_int_distribution<int> new_distribution_d(1, max_day);
            random_day = new_distribution_d(gen);
            days_index = get_days_of_week(random_year, random_month, random_day);
        }

        // 3. Draw everything on the screen
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Title text
        DrawText("RANDOM DATE GENERATOR", 190, 60, 30, DARKGRAY);

        // Format the date into a single string for Raylib's text renderer
        std::string date_str = days_of_week[days_index] + ", " + months[random_month] + " " + std::to_string(random_day) + ", " + std::to_string(random_year);

        // Display the generated date in the center of the window
        // (Using .c_str() because Raylib expects a standard C-style string)
        DrawText(date_str.c_str(), 140, 190, 32, MAROON);

        // Instructions
        DrawText("Press [SPACEBAR] or Click to generate a new date", 195, 320, 18, GRAY);

        EndDrawing();
    }

    // 4. Close the window and cleanup memory
    CloseWindow();

    return 0;
}