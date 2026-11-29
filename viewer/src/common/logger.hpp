#pragma once

#define NR_CLOG(...) consoleLog(__VA_ARGS__)
#define NR_DCLOG(...) debugConsoleLog(__VA_ARGS__)


template <typename... Args>
inline void consoleLog(Args&&... args)
{
	std::cout << "[LOG]:";
	((std::cout << std::forward<Args>(args)), ...);
	std::cout << "\n";
}

template <typename... Args>
inline void debugConsoleLog(Args&&... args)
{
#if _DEBUG == 1
	std::cout << "[LOG]:";
	((std::cout << std::forward<Args>(args)), ...);
	std::cout << "\n";
#endif
}

