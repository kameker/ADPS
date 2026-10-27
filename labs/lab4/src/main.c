#include <locale.h>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#else
#include <sys/stat.h>
#endif

#include "lab4.h"

int main(void)
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    _mkdir("res_lab4");
#else
    mkdir("res_lab4", 0755);
#endif
    setlocale(LC_CTYPE, "");

    lab4();
    return 0;
}
