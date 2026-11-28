#include <iostream>
#include <cstdio>
#include <io.h>
#include <fcntl.h>


namespace {
    const int MIN_HOUR = 0;
    const int MAX_HOUR = 23;
    const int MIN_MINUTE = 0;
    const int MAX_MINUTE = 59;
    const int MIDNIGHT_HOUR = 0;

    const int NOON_HOUR = 12;
    const int EXACT_MINUTE = 0;
    const int MORNING_START = 5;
    const int DAY_START = 12;
    const int EVENING_START = 18;
    const int TWELVE_HOURS = 12;
    const int MOD_TEN = 10;
    const int MOD_HUNDRED = 100;
    const int TEEN_MIN = 11;
    const int TEEN_MAX = 14;
    const int DIGIT_ONE = 1;
    const int DIGIT_TWO = 2;
    const int DIGIT_FOUR = 4;
}


bool isValidTime(int hours, int minutes) {
    return (hours >= MIN_HOUR && hours <= MAX_HOUR &&
        minutes >= MIN_MINUTE && minutes <= MAX_MINUTE);
}


void printHoursNoun(int hours) {
    int rem100 = hours % MOD_HUNDRED;
    int rem10 = hours % MOD_TEN;


    if (rem100 >= TEEN_MIN && rem100 <= TEEN_MAX) {
        std::wcout << L"часов";
    }
    else if (rem10 == DIGIT_ONE) {
        std::wcout << L"час";
    }
    else if (rem10 >= DIGIT_TWO && rem10 <= DIGIT_FOUR) {
        std::wcout << L"часа";
    }
    else {
        std::wcout << L"часов";
    }
}

void printMinutesNoun(int minutes) {
    int rem100 = minutes % MOD_HUNDRED;
    int rem10 = minutes % MOD_TEN;


    if (rem100 >= TEEN_MIN && rem100 <= TEEN_MAX) {
        std::wcout << L"минут";
    }
    else if (rem10 == DIGIT_ONE) {
        std::wcout << L"минута";
    }
    else if (rem10 >= DIGIT_TWO && rem10 <= DIGIT_FOUR) {
        std::wcout << L"минуты";
    }
    else {
        std::wcout << L"минут";
    }
}


void printTimeOfDay(int originalHour) {
    if (originalHour >= MORNING_START && originalHour < DAY_START) {
        std::wcout << L"утра";
    }
    else if (originalHour >= DAY_START && originalHour < EVENING_START) {
        std::wcout << L"дня";
    }
    else if (originalHour >= EVENING_START && originalHour <= MAX_HOUR) {
        std::wcout << L"вечера";
    }
    else {
        std::wcout << L"ночи";
    }
}


int main() {
    _setmode(_fileno(stdout), _O_U16TEXT);

int rawHours = 0;
int rawMinutes = 0;


std::wcout << L"Введите часы и минуты через пробел (например, 14 30): "
    << std::flush;


if (!(std::cin >> rawHours >> rawMinutes)) {
    std::wcout << L"введены недопустимые данные" << std::endl;
    return 0;
}


if (!isValidTime(rawHours, rawMinutes)) {
    std::wcout << L"введены недопустимые данные" << std::endl;
    return 0;
}


if (rawHours == MIDNIGHT_HOUR && rawMinutes == EXACT_MINUTE) {
    std::wcout << L"полночь" << std::endl;
    return 0;
}


if (rawHours == NOON_HOUR && rawMinutes == EXACT_MINUTE) {
    std::wcout << L"полдень" << std::endl;
    return 0;
}


int displayHour = rawHours;


if (rawHours > NOON_HOUR) {
    displayHour = rawHours - TWELVE_HOURS;
}
else if (rawHours == MIDNIGHT_HOUR) {
    displayHour = TWELVE_HOURS;
}


std::wcout << displayHour << L" ";
printHoursNoun(displayHour);

    std::wcout << L" ";


    if (rawMinutes != EXACT_MINUTE) {
        std::wcout << rawMinutes << L" ";
        printMinutesNoun(rawMinutes);
        std::wcout << L" ";
    }


    printTimeOfDay(rawHours);


    if (rawMinutes == EXACT_MINUTE) {
        std::wcout << L" ровно";
    }


    std::wcout << std::endl;
    return 0;
}
