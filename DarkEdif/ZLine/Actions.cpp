#include "Common.hpp"
#include <fstream>

void Extension::OpenFile(const TCHAR* path)
{
	lines.clear();
	fileOpen = false;

	std::ifstream file(path, std::ios::binary);
	if (!file)
	{
		LOGE(_T("Couldn't open file \"%s\".\n"), path);
		return;
	}

	std::string raw((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

	if (raw.size() >= 3 && raw.compare(0, 3, "\xEF\xBB\xBF") == 0)
		raw.erase(0, 3);

	std::size_t start = 0;
	while (start < raw.size())
	{
		std::size_t end = raw.find('\n', start);
		if (end == std::string::npos)
			end = raw.size();

		std::size_t len = end - start;
		if (len > 0 && raw[start + len - 1] == '\r')
			--len;

		lines.push_back(DarkEdif::UTF8ToTString(raw.substr(start, len)));
		start = end + 1;
	}

	fileOpen = true;
	LOGI(_T("Opened file with %i lines.\n"), (int)lines.size());
}
