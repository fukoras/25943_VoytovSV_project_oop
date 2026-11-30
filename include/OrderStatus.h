#pragma once

#include <string>

namespace cafe
{
	
	// статус заказа
	enum class OrderStatus
	{
		Created,									// Создан
		Preparing,									// Готовится
		Ready,										// Готов
		Served,										// Отдан клиенту
		Paid,										// Оплачен
		Cancelled									// Отменён
	};

	std::string statusToString(OrderStatus status);	// Перечислимый тип в строку

}