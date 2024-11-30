#include "utils.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <ncurses.h>
#endif

// STD
#include <stdio.h>
#include <string>
#include <chrono>
#include <thread>
#include <iostream>

// Definitions

namespace uts
{
	
std::tm localT;

void iniT(void)
{
	// Get current time in seconds since epoch (1970-01-01)
	std::time_t currentTime = std::time(nullptr);
	localT = *std::localtime(&currentTime);
}

void delay(double sec)
{
    if (sec < 0)
        return;
    std::this_thread::sleep_for(std::chrono::duration<double>(sec));
}

void clear(void)
{
    printf("\033[H\033[J");
    #ifdef _WIN32
       system("cls");
    #else
       system("clear");
    #endif
}

void space(void)
{
    printf("\nSpace to continue..\n");

    #ifdef _WIN32 // Windows
    while (!(GetAsyncKeyState(VK_SPACE) & 0x8000));
    #else // Unix
        initscr(), cbreak(), noecho();
        int ch;
        do
        {
            ch = getch();
        } while (ch != ' ');
        endwin();
    #endif
}

const char* col(const char* colour)
{
    return colour;
}

bool NY()
{
	std::string input = "";
	fflush(stdin);
	std::cin >> input;
	for(int i=0; i<(int)input.length(); ++i)
		input[i] = tolower(input[i]);
	while(input != "y" && input != "n" && input != "yes" && input != "no")
	{
		printf("%sInput a valid option%s\n", col(RED), col(RESET));
		 std::cin >> input;
		 for(int i=0; i<(int)input.length(); ++i)
			input[i] = tolower(input[i]);
	}
	if(input == "yes" || input == "y")
		return 0;
	else
		return 1;
}

bool tryStoi(const std::string& str, int& out, const std::string& errorMessage) {
    try {
        out = std::stoi(str);
        return true;
    }
    catch (...) {
        printf("%s%s%s\n", uts::col(RED), errorMessage.c_str(), uts::col(RESET));
        return false;
    }
}

void flush()
{
	std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

}