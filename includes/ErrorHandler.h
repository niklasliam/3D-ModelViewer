/*****************************************************************************
* Project: 3D-ModelViewer
* File   : ErrorHandler.h
* Date   : 6.11.2025
* Author : Niklas Mosbach
*
* Description:
* This header is responsible for the logic of a very small errorhandler logic,
* to have a specific number and message for every possibly occuring error.
* 
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 6.11.2025 NM Created
******************************************************************************/

#ifndef ERRORHANDLER_H
#define ERRORHANDLER_H

#include<iostream>
#include<string>
#include<cstdint>

#pragma once
class CErrorHandler
{
public: 

	/// <summary>
	/// A small error handler that gives each error it's own specific error number and message.
	/// </summary>
	/// <param name="a_number">The "code" for the error</param>
	/// <param name="a_message">The fitting error message</param>
	static void ErrorMessage(const int32_t& a_number,const std::string& a_message) 
	{
		std::cerr << "ERROR " << a_number << ". : " << a_message << std::endl;
	}
};


#endif // !ERRORHANDLER_H