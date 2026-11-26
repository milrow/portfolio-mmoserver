#include "PacketHandlerUtility.h"

wstring Utf8ToWstring(const string& str)
{
	if (str.empty()) return wstring();

	int len = ::MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, NULL, 0);
	wstring res(len, 0);

	::MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &res[0], len);
	return res;
}
