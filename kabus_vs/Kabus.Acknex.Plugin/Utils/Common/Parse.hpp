#pragma once
#include <string>
#include <array>
using namespace std;

class Parse {
public:
	/**
	* Replaces escape sequences like "\\n" or "\\t" with actual characters.
	* Acknex 6 apparently fails to parse these in txt_load.
	*/
	static string Escape(const string& input) {
		string result = input;

		const std::array<std::pair<std::string, std::string>, 9> escapeMap = { {
			{"\\'", "'"},
			{"\\\"", "\""},
			{"\\\\", "\\"},
			{"\\n", "\n"},
			{"\\r", "\r"},
			{"\\t", "\t"},
			{"\\b", "\b"},
			{"\\f", "\f"},
			{"\\v", "\v"}
		} };

		for (const auto& [escaped, literal] : escapeMap) {
			string::size_type pos = 0;
			while ((pos = result.find(escaped, pos)) != string::npos) {
				result.replace(pos, escaped.length(), literal);
				pos += literal.length();
			}
		}
		return result;
	}
};
