#pragma once

// Shared platform, standard library, and engine headers for the DUELPIT game.
#include <windows.h>
#include <objbase.h>

#include <algorithm>
#include <cassert>
#include <chrono>
#include <clocale>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <list>
#include <queue>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <variant>
#include <vector>

// Reuse the engine-wide platform and engine type declarations.
#include <RedstarEngine.h>
#pragma comment(lib, "RedstarEngine.lib")
