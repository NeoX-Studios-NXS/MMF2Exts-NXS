#include "Common.hpp"

const TCHAR* Extension::ErrorMessage()
{
	switch (zline.lastError)
	{
		case ZError::NoPath:
			return Runtime.CopyString(_T("No filepath provided"));

		case ZError::FileNotFound:
			return Runtime.CopyString(_T("File was not found at provided location"));

		case ZError::CannotOpen:
			return Runtime.CopyString(_T("Could not open or access file"));

		case ZError::InvalidEncoding:
			return Runtime.CopyString(_T("Provided encoding is not supported"));

		case ZError::OutOfMemory:
			return Runtime.CopyString(_T("Out of memory. File is too large"));

		case ZError::NoFileLoaded:
			return Runtime.CopyString(_T("No file or string has been loaded"));

		case ZError::InvalidParameter:
			return Runtime.CopyString(_T("One or more parameters is out of bounds or invalid"));

		case ZError::CannotWrite:
			return Runtime.CopyString(_T("Could not write file to provided location"));

		case ZError::UnrepresentableChars:
			return Runtime.CopyString(_T("Current text contains characters unsupported by the chosen encoding"));

		case ZError::CursorPosOutOfBounds:
			return Runtime.CopyString(_T("Cursor position is out of bounds"));

		case ZError::IndexOutOfBounds:
			return Runtime.CopyString(_T("Provided index is out of bounds"));

		case ZError::NoFilters:
			return Runtime.CopyString(_T("No search filters have been set"));

		case ZError::EmptySearch:
			return Runtime.CopyString(_T("Search query cannot be empty"));

		case ZError::NoSearch:
			return Runtime.CopyString(_T("List 'search results' is empty"));

		case ZError::FilterNotFound:
			return Runtime.CopyString(_T("Provided filter was not detected"));

		case ZError::EmptyFilter:
			return Runtime.CopyString(_T("Filter cannot be empty"));

		case ZError::FilterExists:
			return Runtime.CopyString(_T("Filter already exists"));

		default:
			return Runtime.CopyString(_T(""));
	}
}

const TCHAR* Extension::LoadTextFromFileExp(const TCHAR* path)
{
	if (zline.LoadTextFromFile(DarkEdif::TStringToUTF8(path)) == ZError::None)
	{
		Runtime.GenerateEvent(2);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}

	return Runtime.CopyString(_T(""));
}

const TCHAR* Extension::LoadTextFromStringExp(const TCHAR* text)
{
	if (zline.LoadTextFromString(DarkEdif::TStringToUTF8(text)) == ZError::None)
	{
		Runtime.GenerateEvent(2);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}

	return Runtime.CopyString(_T(""));
}

const TCHAR* Extension::CloseExp()
{
	if (zline.Close() == ZError::None)
	{
		Runtime.GenerateEvent(3);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}

	return Runtime.CopyString(_T(""));
}

const TCHAR* Extension::SaveExp(int encodingId, int lineEndingId)
{
	if (zline.Save(encodingId, lineEndingId) == ZError::None)
	{
		Runtime.GenerateEvent(4);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}

	return Runtime.CopyString(_T(""));
}

const TCHAR* Extension::SaveAsExp(const TCHAR* path, int encodingId, int lineEndingId)
{
	if (zline.SaveAs(DarkEdif::TStringToUTF8(path), encodingId, lineEndingId) == ZError::None)
	{
		Runtime.GenerateEvent(4);
	}
	else
	{
		Runtime.GenerateEvent(0);
	}

	return Runtime.CopyString(_T(""));
}

const TCHAR* Extension::CurrentLine()
{
	std::string text;
	if (zline.GetLineText((int)zline.currentLine, text) == ZError::None)
	{
		return Runtime.CopyString(DarkEdif::UTF8ToTString(text).c_str());
	}
	else
	{
		Runtime.GenerateEvent(0);
		return Runtime.CopyString(_T(""));
	}

}

int Extension::CurrentLineNum()
{
	int num = 0;
	if (zline.GetLineNum(num) == ZError::None)
	{
		return num;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumWords()
{
	int count = 0;
	if (zline.GetWordCount((int)zline.currentLine, count) == ZError::None)
	{
		return count;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumWordsInLine(int index)
{
	int count = 0;
	if (zline.GetWordCount(index, count) == ZError::None)
	{
		return count;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumChars()
{
	int count = 0;
	if (zline.GetCharCount((int)zline.currentLine, count) == ZError::None)
	{
		return count;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumCharsInLine(int index)
{
	int count = 0;
	if (zline.GetCharCount(index, count) == ZError::None)
	{
		return count;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumLines()
{
	int num = 0;
	if (zline.GetNumLines(num) == ZError::None)
	{
		return num;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

const TCHAR* Extension::LineAtIndex(int index)
{
	std::string text;
	if (zline.GetLineText(index, text) == ZError::None)
	{
		return Runtime.CopyString(DarkEdif::UTF8ToTString(text).c_str());
	}
	else
	{
		Runtime.GenerateEvent(0);
		return Runtime.CopyString(_T(""));
	}
}

int Extension::NumFilters()
{
	int num = 0;
	if (zline.GetNumFilters(num) == ZError::None)
	{
		return num;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

int Extension::NumSearchResults()
{
	int num = 0;
	if (zline.GetNumSearchResults(num) == ZError::None)
	{
		return num;
	}
	else
	{
		Runtime.GenerateEvent(0);
		return 0;
	}
}

const TCHAR* Extension::SearchResultAtIndex(int index)
{
	std::string text;
	if (zline.GetSearchText(index, text) == ZError::None)
	{
		return Runtime.CopyString((DarkEdif::UTF8ToTString(text).c_str()));
	}
	else
	{
		Runtime.GenerateEvent(0);
		return Runtime.CopyString(_T(""));
	}
}
