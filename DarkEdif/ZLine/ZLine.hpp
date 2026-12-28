#pragma once
#include <string>
#include <vector>

enum class ZError
{
	None,
	NoPath,
	FileNotFound,
	CannotOpen,
	InvalidEncoding,
	OutOfMemory,
	NoFileLoaded
};

enum class ZEncoding
{
	UTF8,
	UTF8BOM,
	UTF16LE,
	UTF16BE,
	ANSI
};

class ZLine
{
public:
	ZError LoadTextFromFile(const std::string& path);

	ZError LoadTextFromString(const std::string& text);

	ZError Close();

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

	ZError LastError()
	{
		return lastError;
	}

	ZEncoding Encoding()
	{
		return encoding;
	}

private:
	std::vector<std::string> lines;
	ZEncoding encoding = ZEncoding::UTF8;
	ZError lastError = ZError::None;
	bool open = false;
};
