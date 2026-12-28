#include "Common.hpp"

const TCHAR* Extension::ErrorMessage()
{
	switch (zline.LastError())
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

		default:
			return Runtime.CopyString(_T(""));
	}
}
