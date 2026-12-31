#include "Common.hpp"
#include "ZLine.hpp"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>

// Disclaimer: A lot of this code (Namely reading, saving & encoding) came from online sources. As I suck at C++

static constexpr uintmax_t maxFileBytes = 256u * 1024 * 1024;

// Checks if a string is valid UTF8. Returns false if not
static bool IsValidUTF8(const std::string& str)
{
	size_t i = 0;
	size_t num = str.size();
	while (i < num)
	{
		unsigned char c = str[i];
		size_t len;
		uint32_t cp;
		if (c < 0x80)
		{
			++i;
			continue;
		}
		else if (c >= 0xC2 && c <= 0xDF)
		{
			len = 2;
			cp = c & 0x1F;
		}
		else if (c >= 0xE0 && c <= 0xEF)
		{
			len = 3;
			cp = c & 0x0F;
		}
		else if (c >= 0xF0 && c <= 0xF4)
		{
			len = 4;
			cp = c & 0x07;
		}
		else
		{
			return false;
		}

		if (i + len > num)
		{
			return false;
		}

		for (size_t j = 1; j < len; ++j)
		{
			unsigned char cc = str[i + j];
			if ((cc & 0xC0) != 0x80)
			{
				return false;
			}

			cp = (cp << 6) | (cc & 0x3F);
		}

		if ((len == 3 && cp < 0x800) || (len == 4 && cp < 0x10000) || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF))
		{
			return false;
		}

		i += len;
	}

	return true;
}

// Converts a string to UTF8 for storing, and records their original encoding (If possible). False means truncated UTF16
static bool DecodeToUTF8(std::string bytes, ZEncoding& enc, std::string& out)
{
	if (bytes.compare(0, 3, "\xEF\xBB\xBF") == 0)
	{
		enc = ZEncoding::UTF8BOM;
		out = bytes.substr(3);
		return true;
	}

	if (bytes.compare(0, 2, "\xFF\xFE") == 0 || bytes.compare(0, 2, "\xFE\xFF") == 0)
	{
		bool le = (unsigned char)bytes[0] == 0xFF;
		enc = le ? ZEncoding::UTF16LE : ZEncoding::UTF16BE;
		if (bytes.size() % 2 != 0)
		{
			return false;
		}

		std::wstring wide;
		for (size_t i = 2; i < bytes.size(); i += 2)
		{
			unsigned char a = bytes[i];
			unsigned char b = bytes[i + 1];
			wide += (wchar_t)(le ? (b << 8 | a) : (a << 8 | b));
		}

		out = DarkEdif::WideToUTF8(wide);
		return true;
	}

	// No BOM is read as valid UTF8. Everything else is assumed to be ANSI
	if (IsValidUTF8(bytes))
	{
		enc = ZEncoding::UTF8;
		out = std::move(bytes);
	}
	else
	{
		enc = ZEncoding::ANSI;
		out = DarkEdif::ANSIToUTF8(bytes);
	}

	return true;
}

// Assembles the lines of a file/string, and stores them
static std::vector<std::string> SplitLines(const std::string& text)
{
	std::vector<std::string> newLines;
	std::istringstream stream(text);
	std::string line;
	while (std::getline(stream, line))
	{
		if (!line.empty() && line.back() == '\r') // Strips the Windows \r
		{
			line.pop_back();
		}

		newLines.push_back(line);
	}

	return newLines;
}

// Checks if the cursor is in bounds
static bool CursorInBounds(size_t pos, size_t lineCount)
{
	return pos < lineCount || (lineCount == 0 && pos == 0);
}

// Attemps to load the current text from a file. Throws an error if it cannot find the file, the file cannot be accessed, the file is too large or the file is invalid
ZError ZLine::LoadTextFromFile(const std::string& path)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// The filepath cannot be empty
	if (path.empty())
	{
		return fail(ZError::NoPath);
	}

	std::error_code ec;
	std::filesystem::path p = std::filesystem::u8path(path);

	// The file has to exist
	if (!std::filesystem::exists(p, ec))
	{
		return fail(ZError::FileNotFound);
	}

	std::ifstream file(p, std::ios::binary);

	// The file has to be accessible to the extension
	if (!file || std::filesystem::is_directory(p, ec))
	{
		return fail(ZError::CannotOpen);
	}

	uintmax_t size = std::filesystem::file_size(p, ec);

	// The file has to be small enough to load
	if (ec)
	{
		return fail(ZError::CannotOpen);
	}

	if (size > maxFileBytes)
	{
		return fail(ZError::OutOfMemory);
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	ZEncoding enc;
	std::string text;

	// The text's encoding has to be supported
	if (!DecodeToUTF8(buffer.str(), enc, text))
	{
		return fail(ZError::InvalidEncoding);
	}

	std::vector<std::string> newLines = SplitLines(text);

	// Default cursor position must be a real line
	if (!CursorInBounds(defaultCursorPos, newLines.size()))
	{
		return fail(ZError::CursorPosOutOfBounds);
	}

	lines = std::move(newLines);
	std::vector<std::string>().swap(search);
	filepath = path;
	endsWithNewLine = !text.empty() && text.back() == '\n';
	currentLine = defaultCursorPos;
	open = true;
	return ZError::None;
}

// Loads an existing string (A string defined in editor) into the current text
ZError ZLine::LoadTextFromString(const std::string& text)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	std::vector<std::string> newLines = SplitLines(text);

	// Default cursor position must be a real line
	if (!CursorInBounds(defaultCursorPos, newLines.size()))
	{
		return fail(ZError::CursorPosOutOfBounds);
	}

	lines = std::move(newLines);
	std::vector<std::string>().swap(search);
	filepath.clear();
	endsWithNewLine = !text.empty() && text.back() == '\n';
	currentLine = defaultCursorPos;
	open = true;
	return ZError::None;
}

// Closes a file/clears current text
ZError ZLine::Close()
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Clear() keeps memory allocated. Swapping with am empty vector frees it (According to Google at least)
	std::vector<std::string>().swap(lines);
	std::vector<std::string>().swap(search);
	open = false;
	return ZError::None;
}

// Attempts to write the current text to a file
ZError ZLine::Write(const std::string& target, int encodingId, int lineEndingId)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// The filepath cannot be empty
	if (target.empty())
	{
		return fail(ZError::NoPath);
	}

	// Param IDs cannot be out of range
	if (encodingId < 0 || encodingId > 4 || lineEndingId < 0 || lineEndingId > 2)
	{
		return fail(ZError::InvalidParameter);
	}

	ZEncoding enc = static_cast<ZEncoding>(encodingId);
	const char* separator = (lineEndingId == 0) ? "\r\n" : (lineEndingId == 1) ? "\n" : "\r";

	// Assemble lines
	std::string text;
	for (size_t i = 0; i < lines.size(); ++i)
	{
		if (i > 0)
		{
			text += separator;
		}

		text += lines[i];
	}

	if (endsWithNewLine && !lines.empty()) // Adds blank line at the end of the file
	{
		text += separator;
	}

	// Convert to chosen encoding
	std::string bytes;
	switch (enc)
	{
		case ZEncoding::UTF8:
			bytes = text;
			break;

		case ZEncoding::UTF8BOM:
			bytes = "\xEF\xBB\xBF" + text;
			break;

		case ZEncoding::UTF16LE:
		case ZEncoding::UTF16BE:
		{
			bool le = (enc == ZEncoding::UTF16LE);
			bytes = le ? "\xFF\xFE" : "\xFE\xFF";
			for (wchar_t c : DarkEdif::UTF8ToWide(text))
			{
				char hi = (char)((c >> 8) & 0xFF);
				char lo = (char)(c & 0xFF);
				bytes += le ? lo : hi;
				bytes += le ? hi : lo;
			}

			break;
		}

		case ZEncoding::ANSI:
		{
			bool allValid = true;
			bytes = DarkEdif::UTF8ToANSI(text, &allValid);
			if (!allValid)
			{
				return fail(ZError::UnrepresentableChars);
			}

			break;
		}
	}

	// Write
	std::ofstream out(std::filesystem::u8path(target), std::ios::binary | std::ios::trunc);
	if (!out)
	{
		return fail(ZError::CannotWrite);
	}

	out.write(bytes.data(), (std::streamsize)bytes.size());
	out.close();
	if (!out)
	{
		return fail(ZError::CannotWrite);
	}

	filepath = target;
	return ZError::None;
}

// Saves the current text to its original filepath (If it has one)
ZError ZLine::Save(int encodingId, int lineEndingId)
{
	return Write(filepath, encodingId, lineEndingId);
}

// Saves the current text to a new filepath
ZError ZLine::SaveAs(const std::string& path, int encodingId, int lineEndingId)
{
	return Write(path, encodingId, lineEndingId);
}

// Moves the cursor to the next line
ZError ZLine::NextLine()
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Cursor's index must be in bounds
	if (currentLine + 1 >= lines.size())
	{
		return fail(ZError::CursorPosOutOfBounds);
	}

	currentLine++;
	return ZError::None;
}

// Moves the cursor to the previous line
ZError ZLine::PreviousLine()
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Cursor's index must be in bounds
	if (currentLine == 0)
	{
		return fail(ZError::CursorPosOutOfBounds);
	}

	currentLine--;
	return ZError::None;
}

// Moves the cursor to the first line
ZError ZLine::FirstLine()
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	currentLine = 0;
	return ZError::None;
}

// Moves the cursor to the last line
ZError ZLine::LastLine()
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	currentLine = lines.size() - 1;
	return ZError::None;
}

// Attempts to retrieve the text of a specified line
ZError ZLine::GetLineText(int index, std::string& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out.clear();

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= lines.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	out = lines[index];
	return ZError::None;
}

// Attempts to count the words in a specified line. A word is anything separated by a space
ZError ZLine::GetWordCount(int index, int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= lines.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	bool inWord = false;
	for (char c : lines[index])
	{
		// Both spaces & tabs separate words
		if (c == ' ' || c == '\t')
		{
			inWord = false;
		}
		else if (!inWord)
		{
			inWord = true;
			++out;
		}
	}

	return ZError::None;
}

// Attempts to count the characters in a specific line
ZError ZLine::GetCharCount(int index, int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= lines.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	for (unsigned char c : lines[index])
	{
		if ((c & 0xC0) != 0x80)
		{
			++out;
		}
	}

	return ZError::None;
}

// Attempts to search the current text for a specific phrase. Mode 0 is all filters apply. Mode 1 is any one apply
ZError ZLine::SearchLines(int mode)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	search.clear();

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Mode cannot be out of bounds
	if (mode < 0 || mode > 1)
	{
		return fail(ZError::InvalidParameter);
	}

	// There has to be something to search for
	if (filters.empty())
	{
		return fail(ZError::NoFilters);
	}

	// Stops at the first filter that decides the line
	auto lineMatches = [&](const std::string& line)
	{
		for (const std::string& filter : filters)
		{
			bool found = line.find(filter) != std::string::npos;
			if (mode == 1 && found)
			{
				return true;
			}

			if (mode == 0 && !found)
			{
				return false;
			}
		}

		return mode == 0;
	};

	for (size_t i = 0; i < lines.size(); ++i)
	{
		if (lineMatches(lines[i]))
		{
			search.push_back(lines[i]);
		}
	}

	return ZError::None;
}

// Checks a specific line for a phrase
ZError ZLine::DoesLineContain(int index, const std::string& phrase, bool& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = false;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= lines.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	// There has to be something to search for
	if (phrase.empty())
	{
		return fail(ZError::EmptySearch);
	}

	out = lines[index].find(phrase) != std::string::npos;
	return ZError::None;
}

// Moves the cursor to a specific line
ZError ZLine::GoToLine(int index)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= lines.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	currentLine = index;
	return ZError::None;
}

// Attempts to retrieve the text of a specified search result
ZError ZLine::GetSearchText(int index, std::string& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out.clear();

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Searches have to exist
	if (search.size() == 0)
	{
		return fail(ZError::NoSearch);
	}

	// Index cannot be out of bounds
	if (index < 0 || static_cast<size_t>(index) >= search.size())
	{
		return fail(ZError::IndexOutOfBounds);
	}

	out = search[index];
	return ZError::None;
}

// Attempts to retrieve the current line number (Only need this and the next few because I forgot error handling is a real thing)
ZError ZLine::GetLineNum(int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	out = (int)currentLine;
	return ZError::None;
}

// Attempts to retrieve the number of lines
ZError ZLine::GetNumLines(int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	out = lines.size();
	return ZError::None;
}

// Attempts to retrieve the number of search filters
ZError ZLine::GetNumFilters(int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Filters have to exist
	if (filters.size() == 0)
	{
		return fail(ZError::NoFilters);
	}

	out = filters.size();
	return ZError::None;
}

// Attempts to retrieve the number of search results
ZError ZLine::GetNumSearchResults(int& out)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	out = 0;

	// Something has to be loaded
	if (open == false)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Searches have to exist
	if (search.size() == 0)
	{
		return fail(ZError::NoSearch);
	}

	out = search.size();
	return ZError::None;
}

// Attempts to add a filter
ZError ZLine::AddFilter(const std::string& filter)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	lastError = ZError::None;

	// Filter cannot be empty
	if (filter.empty())
	{
		return fail(ZError::EmptyFilter);
	}

	// Filter can only exist once
	if (std::find(filters.begin(), filters.end(), filter) != filters.end())
	{
		return fail(ZError::FilterExists);
	}

	filters.push_back(filter);
	return ZError::None;
}

// Attempts to remove a filter
ZError ZLine::RemoveFilter(const std::string& filter)
{
	// Fallback in case of an error
	auto fail = [&](ZError err)
	{
		lastError = err;
		return err;
	};

	// Filter cannot be empty
	if (filter.empty())
	{
		return fail(ZError::EmptyFilter);
	}

	// Moves the matches to the end, then erases them, keeping the order of the rest
	auto newEnd = std::remove_if(filters.begin(), filters.end(), [&](const std::string& existing) { return existing == filter;});

	if (newEnd == filters.end())
	{
		return fail(ZError::FilterNotFound);
	}

	filters.erase(newEnd, filters.end());
	return ZError::None;
}
