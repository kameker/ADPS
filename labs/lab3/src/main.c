#include <stdarg.h>
#include <stdio.h>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#else
#include <sys/stat.h>
#endif

#include "lab3.h"

void console_printf(const char *format, ...)
{
    va_list args;
    va_start(args, format);
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(output, &mode)) {
        char utf8[1024];
        wchar_t wide[1024];
        va_list copy;
        va_copy(copy, args);
        int size = vsnprintf(utf8, sizeof utf8, format, copy);
        va_end(copy);
        if (size > 0 && (size_t)size + 1 < sizeof utf8) {
            if (utf8[size - 1] == '\n') {
                utf8[size - 1] = '\r';
                utf8[size++] = '\n';
            }
            int length = MultiByteToWideChar(CP_UTF8, 0, utf8, size, wide, 1024);
            DWORD written;
            if (length && WriteConsoleW(output, wide, length, &written, NULL)) {
                va_end(args);
                return;
            }
        }
    }
#endif
    vprintf(format, args);
    va_end(args);
}

int main(void)
{
#ifdef _WIN32
    _mkdir("res_lab3");
#else
    mkdir("res_lab3", 0755);
#endif
    lab3();
    return 0;
}
