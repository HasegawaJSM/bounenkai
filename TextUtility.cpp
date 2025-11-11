#include "TextUtility.h"

// 文字を切り取る
std::string TextUtility::Strtok(std::string& s, char t) {
	for (int i = 0; i < s.size() - 1; i++) {
		if (s[i] != t) continue;

		std::string ret_str = s.substr(0, i);
		s = s.substr(i + 1);
		return ret_str;
	}

	if (s.back() != t) return s;

	//最後の1文字が同じだった場合
	const std::string ret_str = s.substr(0, s.size() - 1);
	s.clear();
	return ret_str;
}

//文字列から \n,\r を消す
std::string TextUtility::DeleteNewLine(const std::string& str) {
	std::string dest_str;
	for (auto it = str.begin(); it != str.end(); ++it) {
		if (const auto s = *it; s != '\n' && s != '\r') {
			dest_str += s;
		}
	}
	return dest_str;
}

//フォルダ名を削除して、ファイル名のみにする
std::string TextUtility::FileNameExtraction(const std::string& str) {
	const std::string name = str.substr(str.find_last_of('/') + 1);
	return  name.substr(0, name.find_last_of('.'));
}
