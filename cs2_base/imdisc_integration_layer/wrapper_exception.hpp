#pragma once


#include <iostream>
#include <exception>

namespace imWrapper {
	class WrapperException : public std::exception
	{
	public:
		WrapperException():Error_("[WrapperException]: unexpecified error") {}
		WrapperException(std::string er):Error_("[WrapperException]: " + er) {}
		char const* what() const throw()
		{
			return Error_.c_str();
		}
	private:
		std::string Error_ = "";
	};
}