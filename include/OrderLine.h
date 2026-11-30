#pragma once

#include "MenuItem.h"

#include <memory>

namespace cafe
{

	// Чтоб не морочить голову с public в классах - прописал структуру
	struct OrderLine
	{
		std::shared_ptr<const MenuItem> item;			// Несколько заказов могут ссылаться на 1 одно и то же блюдо
		int quantity;									// Количество определённых блюд в одном заказе
		double unitPrice;								// Цена за один товар в момент оформления заказа

		double lineTotal() const						// Подсчёт итоговой стоимости одного блюда с учётом частоты его выбора
		{
			return unitPrice * quantity;
		}
	};

}