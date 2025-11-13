#pragma warning( disable : 4996 )
#include "LoadText.h"

#include <fstream>
#include <string>
#include <locale>
#include <codecvt>

std::string LoadText::Load(std::string file_name)
{
    // ファイル全体をバイナリで読み込む
    std::ifstream ifs(file_name, std::ios::binary);
    if (!ifs) return "";

    std::string utf8((std::istreambuf_iterator<char>(ifs)),
        std::istreambuf_iterator<char>());

    // UTF-8 -> UTF-16
    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> utf8_to_utf16;
    std::wstring wide = utf8_to_utf16.from_bytes(utf8);

    // UTF-16 -> Shift-JIS (std::string)
    std::wstring_convert<
        std::codecvt_byname<wchar_t, char, std::mbstate_t>
    > wide_to_sjis(new std::codecvt_byname<wchar_t, char, std::mbstate_t>("Japanese_Japan.932"));

    std::string sjis = wide_to_sjis.to_bytes(wide);

    return sjis;
}
