#pragma once

#include "OrderStatus.h"
#include "OrderLine.h"
#include <iostream>
#include <string>
#include <vector>

namespace cafe
{
	// Чтоб не морочить голову с public в классах - прописал структуру
	struct Receipt
	{
		int orderId;									// Id заказа
		int tableNumber;								// Номер столика
		OrderStatus status;								// Статус заказа
		std::vector<OrderLine> lines;					// Вектор всех позиций в заказе
		double subtotal;								// Сумма заказа до скидок
		std::string discountName;						// Наименование скидки
		double discountAmount;							// Размер скидки
		double total;									// Итоговая цена 
		int estimatedPrepMinutes;						// Ожидаемое время готовки

		std::string format() const;						// Печатает красивый чек
	};

	// Для печати чека
	std::ostream& operator<<(std::ostream& os, const Receipt& receipt); 
}