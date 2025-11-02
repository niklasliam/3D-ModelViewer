#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include<iostream>
#include<string>
#include<cstdint>

#pragma once
class CErrorHandler
{
public: 
	static void ErrorMessage(const int32_t& a_number,const std::string& a_message) 
	{
		std::cerr << "ERROR " << a_number << ". : " << a_message << std::endl;
	}
};


#endif // !ERRORHANDLER_H