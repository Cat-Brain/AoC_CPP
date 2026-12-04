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
		x(x), y(y) { }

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


int main()
{
	std::ifstream file;
#pragma region 5_1
	{
		llint result = 0;
		file.open("26/Input5.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();



		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 4_2
	{
		llint result = 0;
		file.open("26/Input4.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		unordered_map<char, int> charToValueMap = {
			{ '?', -1 },
			{ 'r', 0 },
			{ 'o', 1 },
			{ 'y', 2 },
			{ 'g', 3 },
			{ 'b', 4 },
			{ 'v', 5 }
		};

		vector<vector<int>> codes;
		for (string line : data) {
			codes.push_back({});
			for (char c : line)
				codes.rbegin()->push_back(charToValueMap[c]);
		}

		//size_t maxSize = 0;
		//for (vector<int>& code : codes) {
		//	cout << code.size() << " - ";
		//	maxSize = max(maxSize, code.size());
		//	for (int v : code)
		//		cout << char(v == -1 ? '?' : '0' + v);
		//	cout << '\n';
		//}

		//cout << "Line Count: " << codes.size() << '\n';
		//cout << "Max Size: " << maxSize << '\n';

		vector<int> code;
		for (vector<int>& line : codes)
			code.insert(code.end(), line.begin(), line.end());

		for (int i = 1; i <= code.size(); i++) {
			bool validResult = true;
			vector<int> currentCode(i, -1);
			for (int j = 0; j < code.size(); j++)
				if (code[j] != -1) {
					if (currentCode[j % i] == code[j])
						continue;
					if (currentCode[j % i] == -1) {
						currentCode[j % i] = code[j];
						continue;
					}
					validResult = false;
					break;
				}
			if (validResult) {
				result += i;
				cout << i << " - ";
				for (int v : code)
					cout << char(v == -1 ? '?' : '0' + v);
				cout << " - ";
				for (int v : currentCode)
					cout << char(v == -1 ? '?' : '0' + v);
				cout << '\n';
				break;
			}
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 4_1
	{
		llint result = 0;
		file.open("26/Input4.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		unordered_map<char, int> charToValueMap = {
			{ '?', -1 },
			{ 'r', 0 },
			{ 'o', 1 },
			{ 'y', 2 },
			{ 'g', 3 },
			{ 'b', 4 },
			{ 'v', 5 }
		};

		vector<vector<int>> codes;
		for (string line : data) {
			codes.push_back({});
			for (char c : line)
				codes.rbegin()->push_back(charToValueMap[c]);
		}

		//size_t maxSize = 0;
		//for (vector<int>& code : codes) {
		//	cout << code.size() << " - ";
		//	maxSize = max(maxSize, code.size());
		//	for (int v : code)
		//		cout << char(v == -1 ? '?' : '0' + v);
		//	cout << '\n';
		//}

		//cout << "Line Count: " << codes.size() << '\n';
		//cout << "Max Size: " << maxSize << '\n';

		for (vector<int>& code : codes)
			for (int i = 1; i <= code.size(); i++) {
				bool validResult = true;
				vector<int> currentCode(i, -1);
				for (int j = 0; j < code.size(); j++)
					if (code[j] != -1) {
						if (currentCode[j % i] == code[j])
							continue;
						if (currentCode[j % i] == -1) {
							currentCode[j % i] = code[j];
							continue;
						}
						validResult = false;
						break;
					}
				if (validResult) {
					result += i;
					cout << i << " - ";
					for (int v : code)
						cout << char(v == -1 ? '?' : '0' + v);
					cout << " - ";
					for (int v : currentCode)
						cout << char(v == -1 ? '?' : '0' + v);
					cout << '\n';
					break;
				}
			}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 3_2
	{
		llint result = 0;
		file.open("26/Input3.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();


		vector<vector<bool>> grid;
		for (string line : data) {
			grid.push_back({});

			for (char c : line)
				grid.rbegin()->push_back(c == '#');
		}

		for (vector<bool> line : grid) {
			for (bool b : line)
				cout << (b ? 'T' : '.');
			cout << '\n';
		}

		int width = grid.size(),
			height = grid[0].size();

		vector<IVec2> trees;

		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
				if (grid[x][y])
					trees.push_back({ x, y });


		for (int i = 0; i < trees.size() - 1; i++)
			for (int j = i + 1; j < trees.size(); j++) {
				IVec2 pos1 = trees[i],
					pos2 = trees[j],
					offset = pos2 - pos1,
					rightOffset = { offset.y, -offset.x },
					pos3 = pos1 + rightOffset,
					pos4 = pos2 + rightOffset;

				if (pos3.x >= 0 && pos3.x < width && pos3.y >= 0 && pos3.y < height &&
					pos4.x >= 0 && pos4.x < width && pos4.y >= 0 && pos4.y < height &&
					grid[pos3.x][pos3.y] && grid[pos4.x][pos4.y])
					result++;
			}

		result /= 2;


		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 3_1
	{
		llint result = 0;
		file.open("26/Input3.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();


		vector<vector<bool>> grid;
		for (string line : data) {
			grid.push_back({});

			for (char c : line)
				grid.rbegin()->push_back(c == '#');
		}

		int width = grid.size(),
			height = grid[0].size();

		for (int x = 0; x < width - 1; x++)
			for (int y = 0; y < height - 1; y++)
				if (grid[x][y])
					for (int offset = 1; x + offset < width && y + offset < height; offset++)
						if (grid[x + offset][y] && grid[x][y + offset] && grid[x + offset][y + offset])
							result++;

		for (vector<bool> line : grid) {
			for (bool b : line)
				cout << (b ? 'T' : '.');
			cout << '\n';
		}


		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 2_2
	{
		llint result = 0;
		file.open("26/Input2.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> parsedData;
		for (string& line : data)
			for (char c : line)
				switch (c) {
				case 'r':
					parsedData.push_back(0);
					break;
				case 'o':
					parsedData.push_back(1);
					break;
				case 'y':
					parsedData.push_back(2);
					break;
				case 'g':
					parsedData.push_back(3);
					break;
				case 'b':
					parsedData.push_back(4);
					break;
				case 'v':
					parsedData.push_back(5);
					break;
				}

		vector<int> valueCounts(6, 0);

		for (int value : parsedData)
			valueCounts[value]++;

		for (int i = 0; i < valueCounts.size(); i++)
			cout << i << " * " << valueCounts[i] << '\n';

		int currentPos = 0;
		for (int i = 0; i < valueCounts.size(); i++) {
			int index = (6 - i) % 6;
			if (valueCounts[index] > 0) {
				cout << result << " -> ";
				result += Mod(index - currentPos - 1, 6) + 1;
				result += 6 * (valueCounts[index] - 1);
				cout << result << '\n';
				currentPos = index;
			}
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 2_1
	{
		llint result = 0;
		file.open("26/Input2.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> parsedData;
		for (string& line : data)
			for (char c : line)
				switch (c) {
				case 'r':
					parsedData.push_back(0);
					break;
				case 'o':
					parsedData.push_back(1);
					break;
				case 'y':
					parsedData.push_back(2);
					break;
				case 'g':
					parsedData.push_back(3);
					break;
				case 'b':
					parsedData.push_back(4);
					break;
				case 'v':
					parsedData.push_back(5);
					break;
				}

		int currentValue = 0;
		for (int v : parsedData) {
			int dist = Mod(v - currentValue - 1, 6) + 1;
			currentValue = v;
			result += dist;
			cout << currentValue << " -> " << v << " = " << dist << " | " << currentValue << ", " << result << '\n';
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 1_2
	{
		llint result = 0;
		file.open("26/Input1.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> numbers;
		for (string& str : data)
			numbers.push_back(stoi(str));

		unordered_map<int, int> numberCounts;
		for (int value : numbers)
		{
			numberCounts[value]++;
		}

		pair<int, int> minValues[3];
		for (pair<int, int>& value : minValues)
			value = { 9999, 9999 };

		for (pair<int, int> num : numberCounts)
		{
			if (num.second > 5)
				cout << "(" << num.first << ", " << num.second << ")\n";

			if (num.second >= minValues[3 - 1].second)
				continue;
			minValues[3 - 1] = num;
			for (int i = 3 - 1; i >= 1; i--)
				if (minValues[i - 1].second > minValues[i].second)
					swap(minValues[i - 1], minValues[i]);

			for (pair<int, int> value : minValues) {
				cout << "(" << value.first << ", " << value.second << ") ";
			}
			cout << '\n';
		}
		result = 1;
		for (pair<int, int> value : minValues) {
			result *= value.first;
			cout << "(" << value.first << ", " << value.second << ")\n";
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 1_1
	{
		llint result = 0;
		file.open("26/Input1.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> numbers;
		for (string& str : data)
			numbers.push_back(stoi(str));

		unordered_map<int, int> numberCounts;
		for (int value : numbers)
		{
			numberCounts[value]++;
		}

		pair<int, int> maxValues[3];
		for (pair<int, int>& value : maxValues)
			value = { 0, 0 };

		for (pair<int, int> num : numberCounts)
		{
			if (num.second > 5)
				cout << "(" << num.first << ", " << num.second << ")\n";

			if (num.second <= maxValues[3 - 1].second)
				continue;
			maxValues[3 - 1] = num;
			for (int i = 3 - 1; i >= 1; i--)
				if (maxValues[i - 1].second < maxValues[i].second)
					swap(maxValues[i - 1], maxValues[i]);

			for (pair<int, int> value : maxValues) {
				cout << "(" << value.first << ", " << value.second << ") ";
			}
			cout << '\n';
		}
		result = 1;
		for (pair<int, int> value : maxValues) {
			result *= value.first;
			cout << "(" << value.first << ", " << value.second << ")\n";
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region Base26
	{
		llint result = 0;
		file.open("26/Input.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();



		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 10_1
	{
		llint result = 0;
		file.open("Input10.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<IVec2> trailheads;
		vector<vector<int>> grid(data[0].size());
		for (int x = 0; x < data[0].size(); x++)
		{
			grid[x] = vector<int>(data.size());
			for (int y = 0; y < data.size(); y++)
			{
				grid[x][y] = data[y][x] - '0';
				if (grid[x][y] == 0)
					trailheads.push_back({ x, y });
			}
		}



		for (int y = 0; y < grid[0].size(); y++)
		{
			for (int x = 0; x < grid.size(); x++)
				cout << grid[x][y];
			cout << '\n';
		}

 		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 9_2
	{
		llint result = 0;
		file.open("Input9.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> values(data[0].size());
		for (int i = 0; i < values.size(); i++)
			values[i] = data[0][i] - '0';

		vector<tuple<int, int, int>> finalValues; // Pos, Length, Value
		vector<pair<int, int>> empties; // Pos, Length
		for (int i = 0, sum = 0; i < values.size(); i++)
		{
			if (i % 2 == 0)
				finalValues.push_back({ sum, values[i], i >> 1 });
			else
				empties.push_back({ sum, values[i] });
			sum += values[i];
		}

		for (int i = finalValues.size() - 1; i >= 0; i--)
			for (auto& [pos, length] : empties)
			{
				if (pos > get<0>(finalValues[i]))
					break;
				if (length < get<1>(finalValues[i]))
					continue;
				get<0>(finalValues[i]) = pos;
				pos += get<1>(finalValues[i]);
				length -= get<1>(finalValues[i]);
			}

		for (auto& [pos, length, value] : finalValues)
			for (int i = 0; i < length; i++)
				result += (pos + i) * value;

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 9_1
	{
		llint result = 0;
		file.open("Input9.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<int> values(data[0].size());
		for (int i = 0; i < values.size(); i++)
			values[i] = data[0][i] - '0';

		vector<int> finalValues;
		for (int i = 0; i < values.size(); i++)
		{
			finalValues.insert(finalValues.end(), values[i], (i % 2) == 0 ? i >> 1 : -1);
		}

		for (int i = finalValues.size() - 1; i >= 0; i--)
			if (finalValues[i] != -1)
			{
				bool failed = true;
				for (int j = 0; j < i; j++)
					if (finalValues[j] == -1)
					{
						swap(finalValues[i], finalValues[j]);
						failed = false;
						break;
					}
				if (failed)
					break;
			}

		for (int i = 0; i < finalValues.size(); i++)
		{
			if (finalValues[i] == -1)
				continue;
			cout << finalValues[i];
			result += finalValues[i] * i;
		}
		cout << '\n';

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 8_2
	{
		llint result = 0;
		file.open("Input8.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<bool>> antiNodeMap(data[0].size());
		vector<pair<char, vector<IVec2>>> nodes;

		for (int x = 0; x < data[0].size(); x++)
		{
			antiNodeMap[x] = vector<bool>(data.size(), false);
			for (int y = 0; y < data.size(); y++)
			{
				char c = data[y][x];
				if (c != '.')
				{
					bool isNew = true;
					for (auto& [frequency, vec] : nodes)
						if (c == frequency)
						{
							vec.push_back({ x, y });
							isNew = false;
							break;
						}
					if (isNew)
						nodes.push_back({ c, { IVec2(x, y) } });
				}
			}
		}

		for (auto& [freqeuncy, vec] : nodes)
			for (int i = 0; i < vec.size() - 1; i++)
				for (int j = i + 1; j < vec.size(); j++)
				{
					IVec2 a = vec[i], b = vec[j];
					for (auto& [pos, dir] : { pair{a, a - b}, pair{b, b - a} })
					{
						IVec2 tempPos = pos;
						for (;;)
						{
							if (tempPos.x < 0 || tempPos.y < 0 || tempPos.x >= antiNodeMap.size() || tempPos.y >= antiNodeMap[0].size())
								break;
							antiNodeMap[tempPos.x][tempPos.y] = true;
							tempPos += dir;
						}
					}
				}

		for (int y = 0; y < antiNodeMap[0].size(); y++)
		{
			for (int x = 0; x < antiNodeMap.size(); x++)
			{
				cout << (antiNodeMap[x][y] ? '#' : '.');
				if (antiNodeMap[x][y])
					result++;
			}
			cout << '\n';
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 8_1
	{
		llint result = 0;
		file.open("Input8.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<bool>> antiNodeMap(data[0].size());
		vector<pair<char, vector<IVec2>>> nodes;

		for (int x = 0; x < data[0].size(); x++)
		{
			antiNodeMap[x] = vector<bool>(data.size(), false);
			for (int y = 0; y < data.size(); y++)
			{
				char c = data[y][x];
				if (c != '.')
				{
					bool isNew = true;
					for (auto& [frequency, vec] : nodes)
						if (c == frequency)
						{
							vec.push_back({ x, y });
							isNew = false;
							break;
						}
					if (isNew)
						nodes.push_back({ c, { IVec2(x, y) } });
				}
			}
		}

		for (auto& [freqeuncy, vec] : nodes)
			for (int i = 0; i < vec.size() - 1; i++)
				for (int j = i + 1; j < vec.size(); j++)
				{
					IVec2 a = vec[i], b = vec[j];
					IVec2 posA = a * 2 - b, posB = b * 2 - a;
					for (IVec2 pos : {posA, posB})
						if (pos.x >= 0 && pos.y >= 0 && pos.x < antiNodeMap.size() && pos.y < antiNodeMap[0].size())
							antiNodeMap[pos.x][pos.y] = true;
				}

		for (int x = 0; x < antiNodeMap.size(); x++)
			for (int y = 0; y < antiNodeMap[0].size(); y++)
				if (antiNodeMap[x][y])
					result++;

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 7_2
	{
		llint result = 0;
		file.open("Input7.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<pair<llint, vector<int>>> lines;
		for (string& line : data)
		{
			pair<string, string> halvedLine = SplitOnce(line, ": ");

			lines.push_back({ stoll(halvedLine.first), {} });
			for (string& num : SplitStr(halvedLine.second, " "))
				(*lines.rbegin()).second.push_back(stoi(num));
		}

		for (auto& [desiredResult, operands] : lines)
		{
			llint totalTests = 1;
			for (llint i = 1; i < operands.size(); i++)
				totalTests *= 3;

			for (llint i = 0; i < totalTests; i++)
			{
				llint testResult = operands[0];
				for (llint j = 1, multiple = 1; j < operands.size(); j++, multiple *= 3)
				{
					llint option = (i / multiple) % 3;
					if (option == 0)
						testResult += operands[j];
					else if (option == 1)
						testResult *= operands[j];
					else
					{
						for (llint digitCountResult = ceil(log10f(operands[j])); digitCountResult > 0; digitCountResult--)
							testResult *= 10;
						testResult += operands[j];
					}
					if (testResult > desiredResult)
						break;
				}

				if (testResult == desiredResult)
				{
					result += desiredResult;
					break;
				}
			}
		}

		//81902718314755 is too low
		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 7_1
	{
		llint result = 0;
		file.open("Input7.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<pair<llint, vector<int>>> lines;
		for (string& line : data)
		{
			pair<string, string> halvedLine = SplitOnce(line, ": ");

			lines.push_back({ stoll(halvedLine.first), {} });
			for (string& num : SplitStr(halvedLine.second, " "))
				(*lines.rbegin()).second.push_back(stoi(num));
		}

		for (auto& [desiredResult, operands] : lines)
		{
			for (int i = 0; i < 1 << (operands.size() - 1); i++)
			{
				llint testResult = operands[0];
				for (int j = 1; j < operands.size(); j++)
				{
					if ((i & (1 << (j - 1))) == 0)
						testResult += operands[j];
					else
						testResult *= operands[j];
					if (testResult > desiredResult)
						break;
				}

				if (testResult == desiredResult)
				{
					result += desiredResult;
					break;
				}
			}
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 6_2
	{
		llint result = 0;
		file.open("Input6.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		IVec2 startPlayerPos;
		vector<vector<int>> map(data[0].size());

		for (int x = 0; x < map.size(); x++)
		{
			map[x] = vector<int>(data.size());
			for (int y = 0; y < data.size(); y++)
			{
				char value = data[y][x];
				int tY = data.size() - 1 - y;
				map[x][tY] = value == '#' ? 1 : 0;
				if (value == '^')
				{
					startPlayerPos = { x, tY };
					map[x][tY] = 2;
				}
			}
		}

		IVec2 playerPos = startPlayerPos, playerDir = { 0, 1 };
		vector<IVec2> boxPositions;

		while (true)
		{
			if (map[playerPos.x + playerDir.x][playerPos.y + playerDir.y] == 1)
				playerDir.Rot90Clock();
			else
			{
				playerPos += playerDir;
				map[playerPos.x][playerPos.y] = 2;
				if (playerPos.x + playerDir.x < 0 || playerPos.y + playerDir.y < 0 ||
					playerPos.x + playerDir.x >= map.size() || playerPos.y + playerDir.y >= map[0].size())
					break;
			}
		}

		vector<IVec2> walkedPositions;
		for (int x = 0; x < map.size(); x++)
			for (int y = 0; y < map[0].size(); y++)
				if (map[x][y] == 2 && IVec2(x, y) != startPlayerPos)
					walkedPositions.push_back({ x, y });


		for (IVec2& position : walkedPositions)
		{
			playerPos = startPlayerPos, playerDir = { 0, 1 };
			vector<tuple<int, int, int, int>> turns;

			while (true)
			{
				if (map[playerPos.x + playerDir.x][playerPos.y + playerDir.y] == 1 ||
					IVec2(playerPos.x + playerDir.x, playerPos.y + playerDir.y) == position)
				{
					tuple<int, int, int, int> turn = { playerPos.x, playerPos.y, playerDir.x, playerDir.y };
					if (find(turns.begin(), turns.end(), turn) != turns.end())
					{
						result++;
						break;
					}

					turns.push_back(turn);
					playerDir.Rot90Clock();
				}
				else
				{
					playerPos += playerDir;
					map[playerPos.x][playerPos.y] = 2;
					if (playerPos.x + playerDir.x < 0 || playerPos.y + playerDir.y < 0 ||
						playerPos.x + playerDir.x >= map.size() || playerPos.y + playerDir.y >= map[0].size())
						break;
				}
			}
		}

		for (int y = map[0].size() - 1; y >= 0; y--)
		{
			for (int x = 0; x < map.size(); x++)
			{
				int value = map[x][y];
				cout << (value == 0 ? '.' : value == 1 ? '#' : 'X');
			}
			cout << '\n';
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 6_1
	{
		llint result = 0;
		file.open("Input6.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		IVec2 playerPos;
		vector<vector<int>> map(data[0].size());

		for (int x = 0; x < map.size(); x++)
		{
			map[x] = vector<int>(data.size());
			for (int y = 0; y < data.size(); y++)
			{
				char value = data[y][x];
				int tY = data.size() - 1 - y;
				map[x][tY] = value == '#' ? 1 : 0;
				if (value == '^')
				{
					playerPos = { x, tY };
					map[x][tY] = 2;
				}
			}
		}

		IVec2 playerDir = { 0, 1 };

		while (true)
		{
			if (map[playerPos.x + playerDir.x][playerPos.y + playerDir.y] == 1)
				playerDir.Rot90Clock();
			else
			{
				playerPos += playerDir;
				map[playerPos.x][playerPos.y] = 2;
				if (playerPos.x + playerDir.x < 0 || playerPos.y + playerDir.y < 0 ||
					playerPos.x + playerDir.x >= map.size() || playerPos.y + playerDir.y >= map[0].size())
					break;
			}
		}

		for (int x = 0; x < map.size(); x++)
			for (int y = 0; y < map[0].size(); y++)
				if (map[x][y] == 2)
					result++;

		for (int y = map[0].size() - 1; y >= 0; y--)
		{
			for (int x = 0; x < map.size(); x++)
			{
				int value = map[x][y];
				cout << (value == 0 ? '.' : value == 1 ? '#' : 'X');
			}
			cout << '\n';
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 5_2
	{
		llint result = 0;
		file.open("Input5.txt");

		bool locatingRules = true;
		vector<string> dataRules, dataPages;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "")
			{
				locatingRules = false;
				continue;
			}
			if (locatingRules)
				dataRules.push_back(line);
			else
				dataPages.push_back(line);
		}

		file.close();

		vector<pair<int, int>> rules;
		for (string rule : dataRules)
		{
			pair<string, string> splitRule = SplitOnce(rule, "|");
			rules.push_back({ stoi(splitRule.first), stoi(splitRule.second) });
		}

		vector<vector<int>> pages;
		for (string page : dataPages)
		{
			vector<string> splitPage = SplitStr(page, ",");
			pages.push_back(vector<int>(splitPage.size()));
			for (int i = 0; i < splitPage.size(); i++)
				(*pages.rbegin())[i] = stoi(splitPage[i]);
		}

		for (vector<int>& page : pages)
		{
			bool validLine = true;
			for (pair<int, int> rule : rules)
				for (int i = 0; validLine && i < page.size() - 1; i++)
				{
					if (page[i] != rule.second)
						continue;
					for (int j = i + 1; j < page.size(); j++)
						if (page[j] == rule.first)
							validLine = false;
				}
			if (!validLine)
			{
				for (int i = 0; i < page.size() - 1; i++)
					for (int j = i + 1; j < page.size(); j++)
						for (pair<int, int> rule : rules)
							if (page[i] == rule.second && page[j] == rule.first)
								swap(page[i], page[j]);

				result += page[(page.size() - 1) / 2];
				for (int value : page)
					cout << value << ' ';
				cout << '\n';
			}
		}

		cout << result << '\n';
		return 0;
	}
#pragma endregion
#pragma region 5_1
	{
		llint result = 0;
		file.open("Input5.txt");

		bool locatingRules = true;
		vector<string> dataRules, dataPages;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "")
			{
				locatingRules = false;
				continue;
			}
			if (locatingRules)
				dataRules.push_back(line);
			else
				dataPages.push_back(line);
		}

		file.close();

		vector<pair<int, int>> rules;
		for (string rule : dataRules)
		{
			pair<string, string> splitRule = SplitOnce(rule, "|");
			rules.push_back({ stoi(splitRule.first), stoi(splitRule.second) });
		}

		vector<vector<int>> pages;
		for (string page : dataPages)
		{
			vector<string> splitPage = SplitStr(page, ",");
			pages.push_back(vector<int>(splitPage.size()));
			for (int i = 0; i < splitPage.size(); i++)
				(*pages.rbegin())[i] = stoi(splitPage[i]);
		}

		for (vector<int>& page : pages)
		{
			bool validLine = true;
			for (pair<int, int> rule : rules)
				for (int i = 0; validLine && i < page.size() - 1; i++)
				{
					if (page[i] != rule.second)
						continue;
					for (int j = i + 1; j < page.size(); j++)
						if (page[j] == rule.first)
						{
							validLine = false;
						}
				}
			if (validLine)
				result += page[(page.size() - 1) / 2];
		}

		cout << result;
		return 0;
	}
#pragma endregion
#pragma region 4_2
	{
		llint result = 0;
		file.open("Input4.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<byte>> grid(data[0].size());
		for (int x = 0; x < data[0].size(); x++)
		{
			grid[x] = vector<byte>(data.size());
			for (int y = 0; y < data.size(); y++)
			{
				char value = data[y][x];
				switch (value)
				{
				case 'M':
					grid[x][y] = 0;
					break;
				case 'A':
					grid[x][y] = 1;
					break;
				case 'S':
					grid[x][y] = 2;
					break;
				default:
					grid[x][y] = 999;
				}
			}
		}

		Vec2<int> offsets[] = { {0, 0}, {2, 0}, {2, 2}, {0, 2} };
		for (int x = 0; x < grid.size() - 2; x++)
			for (int y = 0; y < grid[0].size() - 2; y++)
			{
				if (grid[x + 1][y + 1] != 1)
					continue;

				if (((grid[x][y] == 0 && grid[x + 2][y + 2] == 2) || (grid[x][y] == 2 && grid[x + 2][y + 2] == 0)) &&
					((grid[x + 2][y] == 0 && grid[x][y + 2] == 2) || (grid[x + 2][y] == 2 && grid[x][y + 2] == 0)))
				{
					cout << data[y][x] << ' ' << data[y][x + 2] << '\n';
					cout << ' ' << data[y + 1][x + 1] << '\n';
					cout << data[y + 2][x] << ' ' << data[y + 2][x + 2] << '\n';
					result++;
				}
			}
		cout << result;

		return 0;
	}
#pragma endregion
#pragma region 4_1
	{
		llint result = 0;
		file.open("Input4.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<byte>> grid(data[0].size());
		for (int x = 0; x < data[0].size(); x++)
		{
			grid[x] = vector<byte>(data.size());
			for (int y = 0; y < data.size(); y++)
			{
				char value = data[y][x];
				switch (value)
				{
				case 'X':
					grid[x][y] = 0;
					break;
				case 'M':
					grid[x][y] = 1;
					break;
				case 'A':
					grid[x][y] = 2;
					break;
				case 'S':
					grid[x][y] = 3;
					break;
				default:
					cout << x << ", " << y << " = " << value << " Uh oh!\n";
					grid[x][y] = 999;
				}
			}
		}

		int wordLength = 4;
		Vec2<int> directions[] = { {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1} };
		for (Vec2<int>& dir : directions)
			for (int x = (1 - wordLength) * min(dir.x, 0); x < grid.size() + (1 - wordLength) * max(dir.x, 0); x++)
				for (int y = (1 - wordLength) * min(dir.y, 0); y < grid[0].size() + (1 - wordLength) * max(dir.y, 0); y++)
				{
					int i;
					for (i = 0; i < wordLength; i++)
						if (grid[x + dir.x * i][y + dir.y * i] != i)
							break;
					if (i == wordLength)
					{
						cout << x << ", " << y << " - " << dir.x << ", " << dir.y << '\n';
						result++;
					}
				}

		cout << result;

		return 0;
	}
#pragma endregion
#pragma region 3_2
	{
		llint result = 0;
		file.open("Input3.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		result = 0;

		bool doing = true;
		for (string line : data)
		{
			int index = 0;
			while (index != string::npos && index < line.size())
			{
				int nextMul = line.find("mul(", index);
				int nextDo = doing ? line.find("don't()", index) : line.find("do()", index);
				if ((nextMul < nextDo && nextMul != string::npos) || nextDo == string::npos)
				{
					if (nextMul == string::npos)
						break;
					index = nextMul + 1;
					if (!doing)
						continue;
					int num1Index = nextMul + 4;
					if (num1Index == string::npos)
						break;
					int commaIndex = line.find(',', num1Index);
					if (commaIndex == string::npos)
						break;
					string num1Str = line.substr(num1Index, commaIndex - num1Index);
					if (!IsNum(num1Str))
						continue;
					int endParIndex = line.find(')', commaIndex);
					if (endParIndex == string::npos)
						break;
					string num2Str = line.substr(commaIndex + 1, endParIndex - commaIndex - 1);
					if (!IsNum(num2Str))
						continue;

					result += stoi(num1Str) * stoi(num2Str);
					cout << num1Str << " * " << num2Str << " = " << stoi(num1Str) * stoi(num2Str) << '\n';
				}
				else
				{
					cout << line.substr(nextDo, 4) << '\n';
					index = nextDo + 1;
					doing = !doing;
				}
			}
		}

		cout << result;

		return 0;
	}
#pragma endregion
#pragma region 3_1
	{
		llint result = 0;
		file.open("Input3.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		result = 0;
		
		for (string line : data)
			for (int index = line.find("mul("); index < line.size(); index = line.find("mul(", index + 1))
			{
				int num1Index = index + 4;
				if (num1Index >= line.size())
					break;
				int commaIndex = line.find(',', num1Index);
				if (commaIndex >= line.size())
					break;
				string num1Str = line.substr(num1Index, commaIndex - num1Index);
				if (!IsNum(num1Str))
					continue;
				int endParIndex = line.find(')', commaIndex);
				if (endParIndex >= line.size())
					break;
				string num2Str = line.substr(commaIndex + 1, endParIndex - commaIndex - 1);
				if (!IsNum(num2Str))
					continue;

				result += stoi(num1Str) * stoi(num2Str);
				cout << num1Str << " * " << num2Str << " = " << stoi(num1Str) * stoi(num2Str) << '\n';
			}

		cout << result;

		return 0;
	}
#pragma endregion
#pragma region 2_2
	{
		llint result = 0;
		file.open("Input2.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<int>> reports(data.size());

		for (int i = 0; i < data.size(); i++)
			reports[i] = SplitToInt(data[i], " ");

		int printCounter = -1;
		for (vector<int>& report : reports)
		{
			printCounter++;
			int dir = Sign(report[1] - report[0]);
			if (dir == 0)
				continue;
			int i;
			for (i = 1; i < report.size(); i++)
			{
				int offset = report[i] - report[i - 1];
				if (Sign(offset) != dir || abs(offset) < 1 || abs(offset) > 3)
					break;
			}
			if (i == report.size())
				result++;
			else
			{
				for (int i = 0; i < report.size(); i++)
				{
					int dir2 = i >= 2 ? dir : Sign(report[2] - report[i == 0 ? 1 : 0]);
					if (dir2 == 0)
						continue;
					
					int j;
					for (j = 1; j < report.size() - 1; j++)
					{
						int offset = report[j >= i ? j + 1 : j] - report[j > i ? j : j - 1];
						if (Sign(offset) != dir2 || abs(offset) < 1 || abs(offset) > 3)
							break;
					}
					if (j == report.size() - 1)
					{
						cout << printCounter << ", " << i << '\n';
						result++;
						break;
					}
				}
			}
			/*int dir = Sign(report[1] - report[0]);
			if (dir == 0)
				continue;
			int failed = 0, i = 1;
			if (Sign(report[2] - report[1]) != dir && Sign(report[3] - report[2]) != dir)
			{
				dir *= -1;
				failed++;
				i++;
			}
			for (; i < report.size(); i++)
			{
				int offset = report[i] - report[i - 1];
				if (Sign(offset) != dir || abs(offset) < 1 || abs(offset) > 3)
				{
					failed++;
					if (failed >= 2)
						break;
					if (i == report.size() - 1)
						continue;
					int offset2 = report[i + 1] - report[i - 1];
					if (Sign(offset2) != dir || abs(offset2) < 1 || abs(offset2) > 3)
					{
						failed++;
						break;
					}
					i += 2;
				}
			}
			if (failed <= 1)
				result++;*/
		}

		cout << result;
		return 0;
	}
#pragma endregion
#pragma region 2_1
	{
		llint result = 0;
		file.open("Input2.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<vector<int>> reports(data.size());

		for (int i = 0; i < data.size(); i++)
			reports[i] = SplitToInt(data[i], " ");

		for (vector<int>& report : reports)
		{
			int dir = Sign(report[1] - report[0]);
			if (dir == 0)
				continue;
			int i;
			for (i = 1; i < report.size(); i++)
			{
				int offset = report[i] - report[i - 1];
				if (Sign(offset) != dir || abs(offset) < 1 || abs(offset) > 3)
					break;
			}
			if (i == report.size())
				result++;
		}

		cout << result;
		return 0;
	}
#pragma endregion
#pragma region 1_2
	{
		llint result = 0;
		file.open("Input1.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<pair<string, string>> unpackedStrData(data.size());

		for (int i = 0; i < data.size(); i++)
			unpackedStrData[i] = SplitOnce(data[i], "   ");

		vector<int> firsts(data.size());
		vector<int> seconds(data.size());

		for (int i = 0; i < data.size(); i++)
		{
			firsts[i] = stoi(unpackedStrData[i].first);
			seconds[i] = stoi(unpackedStrData[i].second);
		}

		for (int i = 0; i < data.size(); i++)
			for (int j = 0; j < data.size(); j++)
				if (firsts[i] == seconds[j])
					result += firsts[i];

		cout << result;
		return 0;
	}
#pragma endregion
#pragma region 1_1
	{
		llint result = 0;
		file.open("Input1.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		vector<pair<string, string>> unpackedStrData(data.size());

		for (int i = 0; i < data.size(); i++)
			unpackedStrData[i] = SplitOnce(data[i], "   ");

		vector<int> firsts(data.size());
		vector<int> seconds(data.size());

		for (int i = 0; i < data.size(); i++)
		{
			firsts[i] = stoi(unpackedStrData[i].first);
			seconds[i] = stoi(unpackedStrData[i].second);
		}
		
		sort(firsts.begin(), firsts.end());
		sort(seconds.begin(), seconds.end());

		for (int i = 0; i < data.size(); i++)
			result += abs(firsts[i] - seconds[i]);

		cout << result;
		return 0;
	}
#pragma endregion
#pragma region Base
	{
		llint result = 0;
		file.open("Input.txt");

		vector<string> data;
		while (file)
		{
			string line;
			std::getline(file, line);
			if (line == "") continue;
			data.push_back(line);
		}

		file.close();

		

		cout << result << '\n';
		return 0;
	}
#pragma endregion
}