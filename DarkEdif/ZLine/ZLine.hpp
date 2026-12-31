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
	EmptySearch,
	NoSearch,
	FilterNotFound,
	FilterExists,
	EmptyFilter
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
	ZError GetSearchText(int index, std::string& out);
	ZError GetLineNum(int& out);
	ZError GetNumLines(int& out);
	ZError GetNumFilters(int& out);
	ZError GetNumSearchResults(int& out);
	ZError AddFilter(const std::string& filterToAdd);
	ZError RemoveFilter(const std::string& filterToRemove);
	ZError ClearFilters();

	ZError lastError = ZError::None;
	ZError Write(const std::string& target, int encodingId, int lineEndingId);

	std::vector<std::string> lines;
	std::vector<std::string> search;
	std::vector<std::string> filters;
	std::string filepath;

	bool open = false;
	bool endsWithNewLine = false;

	size_t defaultCursorPos = 0;
	size_t currentLine = defaultCursorPos;
};
