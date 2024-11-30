#ifndef UTILS_H
#define UTILS_H

// STD
#include <ctime>
#include <string>

//---COLOURS---
// Reset
#define RESET   "\033[0m"

// Basic Colours
#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Bold Colours
#define BOLD_BLACK   "\033[1;30m"
#define BOLD_RED     "\033[1;31m"
#define BOLD_GREEN   "\033[1;32m"
#define BOLD_YELLOW  "\033[1;33m"
#define BOLD_BLUE    "\033[1;34m"
#define BOLD_MAGENTA "\033[1;35m"
#define BOLD_CYAN    "\033[1;36m"
#define BOLD_WHITE   "\033[1;37m"

// High-Intensity Colours (Bright Colours)
#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE    "\033[94m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"

// Background Colours
#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

// Bold Background Colours
#define BG_BOLD_BLACK   "\033[1;40m"
#define BG_BOLD_RED     "\033[1;41m"
#define BG_BOLD_GREEN   "\033[1;42m"
#define BG_BOLD_YELLOW  "\033[1;43m"
#define BG_BOLD_BLUE    "\033[1;44m"
#define BG_BOLD_MAGENTA "\033[1;45m"
#define BG_BOLD_CYAN    "\033[1;46m"
#define BG_BOLD_WHITE   "\033[1;47m"

namespace uts
{
//---Functions Declarations---
extern std::tm localT;

void iniT(void);

void delay(double sec);

void space(void);

void clear(void);

const char* col(const char* colour);

bool NY();

bool tryStoi(const std::string& str, int& out, const std::string& errorMessage);

void flush();

}

#endif

