#pragma once
#include "date.h"
#include <chrono>
#include <sstream>
#include <iomanip>
#include <string>
#include <fstream>
#include <iostream>
#include "debuger.h"
using std::string;
using std::fstream;
using std::cout;
using std::endl;




std::string return_current_time_and_date();
typedef enum LogLevel {
	LEVEL_LOG_DEBUG = 0,
	LEVEL_LOG_INFO = 1,
	LEVEL_LOG_WARNIN = 2,
	LEVEL_LOG_ERROR = 3,
	LEVEL_LOG_FATAL = 4,
	LEVEL_LOG_TRACE = 5
} LogLevel;




class Logger {
private:
	string _FileString;
public:
	Logger(void);
	Logger(string& String);
	bool InitLogger();
	bool InitLogger(string& String);
	void LogOut(LogLevel level, const char* message ...);
	void LOG_DEBUG(const char* message, ...);
	void ShutdownLogger();
	~Logger();
};
//bool InitLogger();
//void LogOut(LogLevel level, const char* message ...);
//void ShutdownLogger();


/*#define LOG_INFO(message, ...) LogOut(LOG_INFO, message, ##__VA_ARGS__)
#define LOG_WARNING(message, ...) LogOut(LOG_WARNIN, message, ##__VA_ARGS__)
#define LOG_ERROR(message, ...) LogOut(LOG_ERROR, message, ##__VA_ARGS__)
#define LOG_FATAL(message, ...) LogOut(LOG_FATAL, message, ##__VA_ARGS__)
#define LOG_TRACE(message, ...) LogOut(LOG_TRACE, message, ##__VA_ARGS__)
*/