#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <array>
#include <unordered_map>
#include <format>

using std::cout;
using std::string;
using std::vector;
using std::unordered_map;
using std::pair;
using std::tuple;
using std::ostream;
using std::min;
using std::max;
using std::stoi;
using std::stol;
using std::stoll;
using std::sort;
using std::swap;
using std::to_string;
using std::format;
using std::find;
using std::get;

typedef unsigned int uint;
typedef long int lint;
typedef long long int llint;
typedef unsigned char byte;

#pragma region Vec Stuff

template <typename T>
class Vec2
{
public:
	T x, y;

	Vec2(T x = 0, T y = 0) :
		x(x), y(y) {
	}

	Vec2<T> operator +(const Vec2<T>& other)
	{
		return Vec2<T>(x + other.x, y + other.y);
	}

	Vec2<T>& operator +=(const Vec2<T>& other)
	{
		*this = *this + other;
		return *this;
	}

	Vec2<T> operator -(const Vec2<T>& other)
	{
		return Vec2<T>(x - other.x, y - other.y);
	}

	Vec2<T>& operator -=(const Vec2<T>& other)
	{
		*this = *this - other;
		return *this;
	}

	Vec2<T> operator *(const Vec2<T>& other)
	{
		return Vec2<T>(x * other.x, y * other.y);
	}

	Vec2<T>& operator *=(const Vec2<T>& other)
	{
		*this = *this * other;
		return *this;
	}

	Vec2<T> operator *(const int scaler)
	{
		return Vec2<T>(x * scaler, y * scaler);
	}

	Vec2<T>& operator *=(const int scaler)
	{
		*this = *this * scaler;
		return *this;
	}

	bool operator == (const Vec2<T>& other)
	{
		return x == other.x && y == other.y;
	}

	bool operator != (const Vec2<T>& other)
	{
		return !(*this == other);
	}

	Vec2<T> Rot90Clock()
	{
		return *this = { y, -x };
	}

	Vec2<T> Rot90Counter()
	{
		return *this = { -y, x };
	}

	Vec2<T> Rot180()
	{
		return *this = { -x, -y };
	}
};

typedef Vec2<int> IVec2;
typedef Vec2<float> FVec2;

namespace std
{
	inline string to_string(const IVec2& a)
	{
		return format("({}, {})", a.x, a.y);
	}

	inline string to_string(const FVec2& a)
	{
		return format("({}, {})", a.x, a.y);
	}
}

inline ostream& operator<<(ostream& os, const IVec2& a)
{
	os << std::to_string(a);
	return os;
}

inline ostream& operator<<(std::ostream& os, const FVec2& a)
{
	os << std::to_string(a);
	return os;
}

#pragma endregion

vector<string> numbers =
{
	"zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine"
};

#pragma region Helper Functions

int Sign(int value)
{
	return value < 0 ? -1 : value > 0 ? 1 : 0;
}

template <typename T>
T Mod(T a, T b) {
	return (a % b + b) % b;
}

bool IsNum(string value)
{
	for (char c : value)
		if (!std::isdigit(c))
			return false;
	return value.size() != 0;
}

vector<int> SplitPos(string original, string delimiter)
{
	vector<int> positions;
	size_t pos = original.find(delimiter, 0);
	while (pos != string::npos)
	{
		positions.push_back(pos);
		pos = original.find(delimiter, pos + delimiter.size());
	}
	return positions;
}

vector<int> SplitPosVec(string original, vector<string> delimiters)
{
	vector<int> positions;
	size_t lastPos = 0, pos = string::npos, selectedDelimiter = 0;
	for (int i = 0; i < delimiters.size(); i++)
	{
		size_t potentialPos = original.find(delimiters[i], lastPos);
		if (potentialPos != string::npos && (pos == string::npos || potentialPos < pos))
		{
			pos = potentialPos;
			selectedDelimiter = i;
		}
	}
	while (pos != string::npos)
	{
		positions.push_back(pos);
		lastPos = pos + delimiters[selectedDelimiter].size();
		pos = string::npos;
		for (int i = 0; i < delimiters.size(); i++)
		{
			size_t potentialPos = original.find(delimiters[i], lastPos);
			if (potentialPos != string::npos && (pos == string::npos || potentialPos < pos))
			{
				pos = potentialPos;
				selectedDelimiter = i;
			}
		}
	}
	return positions;
}

vector<string> SplitStr(string original, string delimiter)
{
	vector<string> results;
	size_t pos = original.find(delimiter, 0), lastPos = 0;
	while (pos != string::npos)
	{
		results.push_back(original.substr(lastPos, pos - lastPos));
		lastPos = pos + delimiter.size();
		pos = original.find(delimiter, pos + delimiter.size());
	}
	results.push_back(original.substr(lastPos, original.size() - lastPos));
	return results;
}

vector<string> SplitStrVec(string original, vector<string> delimiters)
{
	vector<string> results;
	size_t lastPos = 0, pos = string::npos, selectedDelimiter = 9999;
	for (int i = 0; i < delimiters.size(); i++)
	{
		size_t potentialPos = original.find(delimiters[i], lastPos);
		if (potentialPos != string::npos && (pos == string::npos || potentialPos < pos))
		{
			pos = potentialPos;
			selectedDelimiter = i;
		}
	}
	while (pos != string::npos)
	{
		results.push_back(original.substr(lastPos, pos - lastPos));
		lastPos = pos + delimiters[selectedDelimiter].size();

		pos = string::npos;
		for (int i = 0; i < delimiters.size(); i++)
		{
			size_t potentialPos = original.find(delimiters[i], lastPos);
			if (potentialPos != string::npos && (pos == string::npos || potentialPos < pos))
			{
				pos = potentialPos;
				selectedDelimiter = i;
			}
		}
	}
	results.push_back(original.substr(lastPos, original.size() - lastPos));
	return results;
}

vector<int> SplitToInt(string original, string delimiter)
{
	vector<int> results;
	size_t pos = original.find(delimiter, 0), lastPos = 0;
	while (pos != string::npos)
	{
		results.push_back(stoi(original.substr(lastPos, pos - lastPos)));
		lastPos = pos + delimiter.size();
		pos = original.find(delimiter, pos + delimiter.size());
	}
	results.push_back(stoi(original.substr(lastPos, original.size() - lastPos)));
	return results;
}

pair<string, string> SplitOnce(string original, string delimiter)
{
	int location = original.find(delimiter);
	return { original.substr(0, location), original.substr(location + delimiter.size(), original.size()) };
}

pair<string, string> SplitOnceVec(string original, vector<string> delimiters)
{
	size_t pos = string::npos, selectedDelimiter = 9999;
	for (int i = 0; i < delimiters.size(); i++)
	{
		size_t potentialPos = original.find(delimiters[i]);
		if (potentialPos != string::npos && (pos == string::npos || potentialPos < pos))
		{
			pos = potentialPos;
			selectedDelimiter = i;
		}
	}
	return { original.substr(0, pos), original.substr(pos + delimiters[selectedDelimiter].size(), original.size()) };
}

bool Contains(string main, string subStr)
{
	return main.find(subStr) != string::npos;
}

#pragma endregion