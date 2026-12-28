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

		default:
			return Runtime.CopyString(_T(""));
	}
}
