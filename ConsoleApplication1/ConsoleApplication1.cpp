#include <iostream>
#include<vector>
#include <random>
#include <string>
#include <chrono>

bool is_leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int get_days_of_week(int days, int month, int year) {

    int no_of_days[12];

    for (int i = 0; i < 5; i += 2) {
        no_of_days[i] = 31;
    }
    for (int i = 1; i < 4; i += 2) {
        no_of_days[i] = 30;
    }
    for (int i = 5; i < 11; i += 2) {
        no_of_days[i] = 31;
    }
    for (int i = 6; i < 10; i += 2) {
        no_of_days[i] = 30;
    }
    no_of_days[10] = 31;
    no_of_days[11] = is_leap_year(year) ? 29 : 28;

    int sakamoto[12];
    sakamoto[0] = 0;
    for (int i = 1; i < 12; i++) {
        sakamoto[i] = (sakamoto[i - 1] + no_of_days[i - 1]) % 7;
    }
    if (month < 3) {
        year -= 1;
    } // what is purpose of this part of syntax
    int sakamoto_index = (month + 9) % 12;
    return (year + (year / 4) - (year / 100) + (year / 400)+ sakamoto[sakamoto_index] + days + 2) % 7;
}

int get_days_in_moth(int month, int year) {
    switch (month) {
    case 2: 
        return is_leap_year(year) ? 29 : 30;
    case 4: case 6: case 9: case 11:
        return 30;
    case 1: case 3: case 5: case 7: case 8: case 10:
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

    int current_year = 1970 + ( seconds / (365.2425 * 24 * 60 * 60));
    std::string month[] = { "","January","February","March","April","May","June","July","August","September","October","November","December"};
    std::string days_of_week[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
    
    std::uniform_int_distribution<int> distribution_y(2020, current_year);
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