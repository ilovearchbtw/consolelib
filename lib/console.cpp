//#include <cstdio>
#include "../include/console.h"
#include "../include/platform.h"
#include <unistd.h>

TerminalConsole globalConsole;
TerminalConsole *console = &globalConsole;

/* return 1 - log() sucessfully printed a log
 * return 0 - log() was not printed a log
 * return -1 - log() was returned the format error
 *
 * Note: if log() returns 1 and text doesn't shows in terminal - BUFF_SIZE is too low.

 */

#ifdef TARGET_LINUX

int TerminalConsole::log(const char *loglevel, const char *format, ...)
{
    if (noLog) return 0;

    if (style.isColored) color = getColor(loglevel);
    else color = COLOR_RESET;

    char buff[BUFF_SIZE];
    size_t offset = noLoglevel ? 0: setLoglevel(loglevel, buff);

    if (loglevel[0] == 'D' || loglevel[0] == 'W' || loglevel[0] == 'E')
    {
        //offset = setDebugInfo(buff, offset);
    }

    va_list args;
    va_start(args, format);

    offset = stradd(buff, BUFF_SIZE, color, offset);
    int len = vsnprintf(buff + offset, BUFF_SIZE - offset, format, args);

    va_end(args);

    if (len < 0) return -1;

    if ((size_t)len >= BUFF_SIZE - offset) offset = BUFF_SIZE - 1;
    else offset += (size_t)len;

    offset = stradd(buff, BUFF_SIZE, COLOR_RESET, offset);

    if (lineBreak) offset = stradd(buff, BUFF_SIZE, "\n", offset);

    if (style.slowPrint) slowLog(buff, BUFF_SIZE);            // Slow print
    else fprintf(stdout, "%s", buff);                   // Print

    //vfprintf(stdout, buff, args);
    return 1;
}

/*void TerminalConsole::logDebug(const char *loglevel, const char *file, int line, const char *format)
{
    return;
}*/

size_t TerminalConsole::setLoglevel(const char *loglevel, char *buff)
{
    size_t offset = 0;
    offset = stradd(buff, BUFF_SIZE, "[", offset);

    offset = stradd(buff, BUFF_SIZE, color, offset);
    offset = stradd(buff, BUFF_SIZE, loglevel, offset);
    offset = stradd(buff, BUFF_SIZE, COLOR_RESET, offset);
    offset = stradd(buff, BUFF_SIZE, "] ", offset);

    return offset;          // Offset of buff
}

size_t stradd(char *dest, size_t dest_size, const char *src, size_t offset)
{
    if (offset >= dest_size) return dest_size - 1;          // Cut the line when it overflow

    size_t i;

    for (i = 0; src[i] && offset + i < dest_size - 1; i++)
         {
             dest[offset + i] = src[i];
         }

         dest[offset + i] = '\0';

    return offset + i;
}

const char *TerminalConsole::getColor(const char *loglevel)
{
    if (style.customColor != nullptr) return style.customColor;

    const char* color = COLOR_RESET;

    switch (loglevel[0]) {
        case 'D':       // Debug
            color = COLOR_BLUE;
            break;
        case 'I':       // Info
            color = COLOR_GREEN;
            break;
        case 'W':       // Warning
            color = COLOR_YELLOW;
            break;
        case 'E':       // Error
            color = COLOR_RED;
            break;
        default:        // No color
            color = COLOR_RESET;
    }
    return color;
}

/*size_t TerminalConsole::setDebugInfo(char *buff, size_t offset)
{
    offset = stradd(buff, BUFF_SIZE, __FILE__, offset);
    offset = stradd(buff, BUFF_SIZE, ":__LINE__ ", offset);
    //offset = stradd(buff, BUFF_SIZE, __LINE__, offset);

    return offset;
}*/

void TerminalConsole::slowLog(const char *buff, int buff_size)
{
    double delay = 1.0 / style.slowLogSpeed * 65000;

    for (int i = 0; i < buff_size; i += 1)
    {
        fputc(buff[i], stdout);
        fflush(stdout);
        if (buff[i] == '\0') return;
        usleep(delay);
    }
}

#else
#error "Sorry, it seems like you are trying to build on an unsupported platform. It's supported only for Linux now."
#endif
