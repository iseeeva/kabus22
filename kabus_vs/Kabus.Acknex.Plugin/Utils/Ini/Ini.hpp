#pragma once
#include <string>
#include <tuple>
#include <array>
#include <utility>

#include "../common/number.hpp"
#include "./include/ini.hpp"

class Ini {
public:
	class Entry {
	public:
		enum RangeIndex { MIN, MAX };

		Entry(std::string name, std::tuple<int, int> range, std::string comment)
			: name_(std::move(name)), range_(std::move(range)), comment_(std::move(comment)) {
		}

		void Set(const std::string& value, INI::File& db, const std::string& filename) const {
			int input = ParseOrDefault(value);
			db.SetValue(name_, input, comment_);
			db.Save(filename);
		}

		int Get(INI::File& db, const std::string& filename) const {
			auto valStr = db.GetValue(name_, "undefined").AsString();
			int valInt = db.GetValue(name_, "undefined").AsInt();

			if (Number::IsNumber(valStr) && InRange(valInt)) {
				return valInt;
			}

			int defaultValue = std::get<MIN>(range_);
			db.SetValue(name_, defaultValue, comment_);
			db.Save(filename);
			return defaultValue;
		}

		const std::string& Name() const { return name_; }

	private:
		std::string name_;
		std::tuple<int, int> range_;
		std::string comment_;

		bool InRange(int value) const {
			return value >= std::get<MIN>(range_) && value <= std::get<MAX>(range_);
		}

		int ParseOrDefault(const std::string& value) const {
			if (Number::IsNumber(value)) {
				int input = std::stoi(value);
				if (InRange(input)) {
					return input;
				}
			}
			return std::get<MIN>(range_);
		}
	};

	Ini(std::string filename)
		: _filename(std::move(filename)), _database(_filename) {
		for (const auto& var : _defaultVariables) {
			var.Get(_database, _filename);
		}
	}

	std::string Get(const std::string& name) {
		for (const auto& var : _defaultVariables) {
			if (var.Name() == name) {
				return std::to_string(var.Get(_database, _filename));
			}
		}
		return _database.GetValue(name, "undefined").AsString();
	}

	void Set(const std::string& name, const std::string& value) {
		for (const auto& var : _defaultVariables) {
			if (var.Name() == name) {
				var.Set(value, _database, _filename);
				return;
			}
		}
		_database.SetValue(name, value);
		_database.Save(_filename);
	}

private:
	std::string _filename;
	INI::File _database;
	static inline std::array<Entry, 3> _defaultVariables = {
		Entry("Screen:Mode", {0, 2},     "Display Mode (0 = Windowed, 1 = Fullscreen, 2 = Borderless Fullscreen)"),
		Entry("Screen:X",    {0, 3840},  "Screen Width (0 = native resolution)"),
		Entry("Screen:Y",    {0, 2160},  "Screen Height (0 = native resolution)")
	};
};