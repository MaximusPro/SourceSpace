#pragma once
#include "logger.h"
#include "debuger.h"

#include <exception>
using std::exception;

	class ExceptionLogger : public exception
	{
		virtual const char* what() const throw ()
		{
			return "Cannot open Log file!";
		}
	} bad_open_log;


std::string return_current_time_and_date() {
	auto now = std::chrono::system_clock::now();
	auto today = date::floor<date::days>(now);

	std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);
	std::tm now_tm = *std::gmtime(&now_time_t); // Convert to UTC time

	std::stringstream ss;
	ss << date::year_month_day{ today } << std::put_time(&now_tm, "%H%M%S") << "UTC";
	return ss.str();
}

Logger::Logger(void) { InitLogger(); }
Logger::Logger(string& String)
{
	_FileString = String;
	InitLogger();
}
bool Logger::InitLogger()
{
// Must be added date and time when first open file!!!
	if (_FileString.empty())
	{
		cout << "File name is empty. Will be use name default name for logs." << endl;
		_FileString = "logfile_";
		return false;
	}
	cout << "Current time and date: " << return_current_time_and_date() << endl;
	_FileString += return_current_time_and_date() + ".log";
	fstream Flogging(_FileString, fstream::out);
	if (!Flogging.is_open())
	{
		cout << "Failed to open log file: " << _FileString << endl;
		throw bad_open_log;
		return false;
	}
	else
	{
		cout << "Log file opened successfully: " << _FileString << endl;
		Flogging.close();
		return true;
	}
	
}
bool Logger::InitLogger(string& String)
{
	_FileString = String;
	return InitLogger();
}

void Logger::ShutdownLogger()
{
	// Implementation of shutdown logic goes here
}

Logger::~Logger()
{
	// Destructor logic if needed
}

void Logger::LogOut(LogLevel level, const char* message ...)
{
	try {
		fstream Flogging(_FileString, fstream::out | fstream::app);
		if (!Flogging.is_open())
		{
			cout << "Failed to open log file: " << _FileString << endl;
			throw bad_open_log;
			return;
		}
	
	else
	{
		switch (level)
		{
		case LEVEL_LOG_DEBUG:
			Flogging << "[DEBUG] ";
			break;
		case LEVEL_LOG_INFO:
			Flogging << "[INFO] ";
			break;
		case LEVEL_LOG_WARNIN:
			Flogging << "[WARNING] ";
			break;
		case LEVEL_LOG_ERROR:
			Flogging << "[ERROR] ";
			break;
		case LEVEL_LOG_FATAL:
			Flogging << "[FATAL] ";
			break;
		case LEVEL_LOG_TRACE:
			Flogging << "[TRACE] ";
			break;
		default:
			Flogging << "[UNKNOWN] ";
			break;
		}
		Flogging << message << endl;
		Flogging.close();
	}
	}
	catch (const std::exception& e)
	{
		cout << "Exception occurred while logging: " << e.what() << endl;
		return;
	}
}
void Logger::LOG_DEBUG(const char* message, ...)
{
	fstream Flogging(_FileString, fstream::out | fstream::app);
	if (!Flogging.is_open())
	{
		cout << "Failed to open log file: " << _FileString << endl;
		throw bad_open_log;
		return;
	}
	Flogging << "[DEBUG] ";
	Flogging << message << endl;
	Flogging.close();
}
/*bool InitLogger()
{
	return true;
}
void LogOut(LogLevel level, const char* message ...) { return; }
void ShutdownLogger()
{
	return;
}
*/
