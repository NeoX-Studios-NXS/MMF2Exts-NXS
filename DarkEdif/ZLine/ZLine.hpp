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
	CursorPosOutOfBounds,
	IndexOutOfBounds,
	NoFilters,
	EmptySearch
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

	ZError FirstLine();

	ZError LastLine();

	ZError GetLineText(int index, std::string& out);

	ZError GetWordCount(int index, int& out);

	ZError GetCharCount(int index, int& out);

	ZError SearchLines(int mode);

	ZError DoesLineContain(int index, const std::string& phrase, bool& out);

	ZError GoToLine(int index);

	ZError LastError()
	{
		return lastError;
	}

	ZEncoding Encoding()
	{
		return encoding;
	}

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

	size_t SearchResults()
	{
		return search.size();
	}

	size_t Filters()
	{
		return filters.size();
	}

private:
	ZError lastError = ZError::None;
	ZError Write(const std::string& target, int encodingId, int lineEndingId);
	ZEncoding encoding = ZEncoding::UTF8;

	std::vector<std::string> lines;
	std::vector<std::size_t> search;
	std::vector<std::string> filters;
	std::string filepath;

	bool open = false;
	bool endsWithNewLine = false;

	size_t defaultCursorPos = 0;
	size_t currentLine = defaultCursorPos;
};
