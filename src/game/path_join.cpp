#include <string.h>

extern "C" void __fastcall Path_JoinParts(char *destination, const char *root, const char *first, const char *second, const char *name, const char *extension) {
    destination[0] = 0;
    if (root && root[0])
        strcpy(destination, root);
    if (first && first[0]) {
        if (destination[0] && destination[strlen(destination) - 1] != '\\' && destination[strlen(destination) - 1] != ':')
            strcat(destination, "\\");
        strcat(destination, first);
    }
    if (second && second[0]) {
        if (destination[0] && destination[strlen(destination) - 1] != '\\' && destination[strlen(destination) - 1] != ':')
            strcat(destination, "\\");
        strcat(destination, second);
    }
    if (name && name[0]) {
        if (destination[0] && destination[strlen(destination) - 1] != '\\' && destination[strlen(destination) - 1] != ':')
            strcat(destination, "\\");
        strcat(destination, name);
    }
    if (extension)
        strcat(destination, extension);
}
