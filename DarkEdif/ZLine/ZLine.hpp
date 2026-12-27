#pragma once
#include <string>
#include <vector>

class ZLine
{
public:
	bool LoadTextFromFile(const std::string& pathUtf8);

	bool IsOpen()
	{
		return open;
	}

	size_t LineCount()
	{
		return lines.size();
	}

	const std::string& LineAt(size_t i)
	{
		return lines[i];
	}

private:
	std::vector<std::string> lines;
	bool open = false;
};
