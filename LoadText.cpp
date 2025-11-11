#pragma warning( disable : 4996 )
#include "LoadText.h"

std::string LoadText::Load(std::string file_name) {
    FILE* file = fopen(file_name.c_str(), "rt+, ccs=UTF-8");
    if (file == NULL) return "";

    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);
    wchar_t* buffer = new wchar_t[fileSize + 1];
    fileSize = fread(buffer, 2, fileSize, file);
    buffer[fileSize] = '\0';

    std::string str = "";
    {
        std::string s;
        s.resize(fileSize);
        for (int i = 0; i < fileSize; i++) {
            s[i] = buffer[i];
        }
        str = s;
    }

    fclose(file);
    delete[] buffer;

    return str;
}