#include <iostream>
#include <random>
#include <string>
#include <chrono>

int get_days_of_week(int days, int month, int year) {
    static int t[] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    year -= month < 3;
    return (year + (year / 4) - (year / 100) + (year / 400) + t[month - 1] + days) % 7;
}

int get_days_in_moth(int month, int year) {
    if (month == 2) {
        bool is_leap_year = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); 
        return is_leap_year ? 29 : 28;
        //if (is_leap_year) {
        //    return 29; // It's a leap year
        //}
        //else {
        //    return 28; // It's a normal year
        //}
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
    std::random_device rd;
    std::mt19937 gen(rd());

    auto now = std::chrono::system_clock::now();
    auto gap = now.time_since_epoch();
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(gap).count();

    int current_year = 1970 + (seconds / (365.2425 * 24 * 60 * 60));
    std::string month[] = { "","January","February","March","April","May","June","July","August","September","October","November","December"};
    std::string days_of_week[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
    
    std::uniform_int_distribution<int> distribution_y(0, current_year);
    std::uniform_int_distribution<int> distribution_m(1, 12);

    int random_year = distribution_y(gen);
    int random_month = distribution_m(gen);
    int max_day = get_days_in_moth(random_month, random_year);

    std::uniform_int_distribution<int> distribution_d(1, max_day);
    int random_day = distribution_d(gen);
    int days_index = get_days_of_week(random_day, random_month, random_year);
    
    std::cout << random_day << ' ' << days_of_week[days_index] << ' ' << month[random_month] << ' ' << random_year << std::endl;
    return 0;
}