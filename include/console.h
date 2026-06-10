#ifndef DEBUG_H_     // equivalently #if !defined HEADER_H_
#define DEBUG_H_

//#include <cstddef>
#include <stdio.h>
#include <stdarg.h>

#define LOG_LEVEL_DEBUG "DEBUG"
#define LOG_LEVEL_INFO "INFO"
#define LOG_LEVEL_WARN "WARN"
#define LOG_LEVEL_ERROR "ERROR"

/*class DebugConsole {
public:
    //
};*/

// Add src C-style string to dest by offset
size_t stradd(char *dest, size_t dest_size, const char *src, size_t offset = 0);

//#define STDOUT (*console)
//      Colors are:
#define COLOR_RED     "\x1b[31m"         // Red
#define COLOR_GREEN   "\x1b[32m"         // Green
#define COLOR_YELLOW  "\x1b[33m"         // Yellow
#define COLOR_BLUE    "\x1b[94m"         // Blue
#define COLOR_MAGENTA "\x1b[35m"         // Magenta, purple
#define COLOR_ORANGE  "\x1b[33m"         // Orange
#define COLOR_CYAN    "\x1b[36m"         // Cyan
#define COLOR_LIGHT_GRAY "\x1b[37m"      // Light Gray
//#define COLOR_RESET  "\x1b[0m"          // No color (moved into class TerminalConsole)
#define COLOR_RESET_NULLPTR nullptr      // Reset setOtherColor (use basic colors)
//      Used colors for default are: red for error, yellow for warning, green for info, blue for debug.

//      Background colors are:
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
// #define BACK_COLOR_
#define BACK_COLOR_BLACK "\033[40m"     // Black

struct LogStyle {
    bool slowPrint = false;         // Slow printing
    double slowLogSpeed = 1.0;        // Speed level of slow printing
    bool isColored = true;          // Enable colors in console
    bool isBold = false;            // Enable bold Attribute in console
    bool isUnderline = false;       // Enable underline Attribute in console
    const char *customColor = nullptr;  // Set other custom color for logs (not used if isColored is disabled)
};

class TerminalConsole {
public:
    LogStyle style;                 // Text style settings
    //bool isClear = false;         // Forgot
    bool lineBreak = true;          // Automatically add \n to the end
//    bool
    bool noLog = false;             // Disable all logs
    bool noLoglevel = false;        // Don't print loglevel
//    bool debug = false;             // Add debug info in all loglevels
//    bool debugInErrDeb = true;      // Add debug info only in ERROR and DEBUG loglevels

    //char fileToPrint[255] = "stdout";     // File to log (default stdout)
    int log(const char *loglevel, const char *format, ...);            // Main log function
//    void logDebug(const char *loglevel, const char *file, int line, const char *buff);
    size_t setLoglevel(const char *loglevel, char *buff);   // Set loglevel (for ex. [INFO] in log buffer)
    const char *getColor(const char* loglevel);             // Get color in loglevel
    //    size_t setDebugInfo(char *buff, size_t offset);

private:
    size_t BUFF_SIZE = 1024 * 64;              // Log buffer size (64KB)
    const char *COLOR_RESET = "\x1b[0m";       // No color (DON'T REMOVE THIS VARIABLE it will breaks getColor())
    const char *color = COLOR_RESET;           // color = no color (color reset)
    void slowLog(const char* buff, int buff_size);
};

extern TerminalConsole *console;

#define LOG_DEBUG(...) console->log(LOG_LEVEL_DEBUG, __VA_ARGS__)
#define LOG_INFO(...) console->log(LOG_LEVEL_INFO, __VA_ARGS__)
#define LOG_WARN(...) console->log(LOG_LEVEL_WARN, __VA_ARGS__)
#define LOG_ERROR(...) console->log(LOG_LEVEL_ERROR, __VA_ARGS__)

/*          // Old stupid macros
#define LOG_DEBUG(fmt, ...) \
fprintf(stdout, "[" COLOR_BLUE "DEBUG" COLOR_RESET "] %s:%d: " COLOR_BLUE \
fmt COLOR_RESET "\n", __FILE__, __LINE__, ##__VA_ARGS__)

#define LOG_WARN(fmt, ...) \
fprintf(stderr, "[" COLOR_YELLOW "WARN" COLOR_RESET "]: " fmt "\n", \
##__VA_ARGS__)

#define LOG_ERROR(fmt, ...) \
fprintf(stderr, "[" COLOR_RED "ERROR" COLOR_RESET "] %s:%d: " fmt "\n", \
__FILE__, __LINE__, ##__VA_ARGS__)

#define LOG_INFO(fmt, ...) \
fprintf(stdout, "[" COLOR_GREEN "INFO" COLOR_RESET "]: " COLOR_GREEN \
fmt COLOR_RESET "\n", ##__VA_ARGS__)
*/

#endif
