#pragma once

#include <stdexcept>
#include <string>
namespace cafe 
{

	class CafeException : public std::runtime_error										// Базовое исключение → наследник от runtime_error
	{				
	public:
		explicit CafeException(const std::string& message) :
			std::runtime_error(message) {}
	};

	class InvalidArgumentError : public CafeException									// Ошибка при передаче некорректных параметров
	{				
	public:
		explicit InvalidArgumentError(const std::string& message) :
			CafeException(message) {}
	};

	class InvalidStatusTransitionError : public CafeException							// Ошибка при неккоректной попытке смены статуса заказа
	{				
	public:
		explicit InvalidStatusTransitionError(const std::string& message) :
			CafeException(message) {}
	};

	class NotFoundError : public CafeException											// Ошибка, когда  объект не находится
	{				
	public:
		explicit NotFoundError(const std::string& message) :
			CafeException(message) {}
	};

}