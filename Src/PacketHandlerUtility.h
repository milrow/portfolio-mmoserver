#pragma once

#include <WinSock2.h>
#include <Windows.h>

#include <string>
#include <memory>
#include <functional>


#include "Protocol.pb.h"

using namespace std;

wstring Utf8ToWstring(const string& str);

