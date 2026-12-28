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
	NoFileLoaded,
	InvalidParameter,
	CannotWrite,
	UnrepresentableChars,
	CursorPosOutOfBounds
};

enum class ZEncoding
{
	UTF8,
	UTF8BOM,
	UTF16LE,
	UTF16BE,
	ANSI
};

enum class ZEnding
{
	CRLF,
	LF,
	CR
};

class ZLine
{
public:
	ZError LoadTextFromFile(const std::string& path);

	ZError LoadTextFromString(const std::string& text);

	ZError Close();

	ZError Save(int encodingID, int endingID);

	ZError SaveAs(const std::string& target, int encodingID, int endingID);

	ZError NextLine();

	ZError PreviousLine();

	bool IsOpen()
	{
		return open;
	}

	size_t LineCount()
	{
		return lines.size();
	}

	size_t CurrentLine()
	{
		return currentLine;
	}

	const std::string& CurrentLineText();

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
	ZError Write(const std::string& target, int encodingId, int lineEndingId);

	std::vector<std::string> lines;
	ZEncoding encoding = ZEncoding::UTF8;
	ZError lastError = ZError::None;
	bool open = false;
	std::string filepath;
	bool endsWithNewLine = false;
	size_t defaultCursorPos = 0;
	size_t currentLine = defaultCursorPos;
};
