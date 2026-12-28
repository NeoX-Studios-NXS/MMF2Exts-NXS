#include "Common.hpp"
#include "ZLine.hpp"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>

// Disclaimer: A lot of this code came from online sources. As I suck at C++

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

	lines = SplitLines(text);
	encoding = enc;
	open = true;
	return ZError::None;
}

// Loads an existing string (A string defined in editor) into the current text
ZError ZLine::LoadTextFromString(const std::string& text)
{
	lines = SplitLines(text);
	encoding = ZEncoding::UTF8;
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
	if (!open)
	{
		return fail(ZError::NoFileLoaded);
	}

	// Clear() keeps memory allocated. Swapping with am empty vector frees it (According to Google at least)
	std::vector<std::string>().swap(lines);
	encoding = ZEncoding::UTF8;
	open = false;
	return ZError::None;
}
