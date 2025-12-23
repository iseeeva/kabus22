#pragma once
#include <string>
#include <array>
using namespace std;

class Number {
public:
	/**
	* Returns true if the input string consists only of digits.
	*/
	static bool IsNumber(const string& input) {
		if (input.empty()) return false;
		for (char ch : input) {
			if (!isdigit(static_cast<unsigned char>(ch))) {
				return false;
			}
		}
		return true;
	}
};
