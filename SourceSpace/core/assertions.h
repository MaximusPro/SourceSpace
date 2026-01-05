#pragma once
#include <sstream>
#define ASSERT(condition, Message) {if(!(condition)){ Message << "ASSERT FAILED: " << #condition << " @ " << __FILE__ << " (" << __LINE__ << ")" << std::endl;  } }
#define CoutASSERT(condition, Message) {if(!(condition)){ cout << Message << "ASSERT FAILED: " << #condition << " @ " << __FILE__ << " (" << __LINE__ << ")" << std::endl;  } }
std::stringstream StreamASSERT(bool condition, const char* ErrorMessage)
{
	if (condition) {
		return std::stringstream(); // Return an empty stream if the condition is true
	}
	std::stringstream StreamMessage;
	StreamMessage << ErrorMessage;
	ASSERT(condition, StreamMessage);
	return StreamMessage;
}
