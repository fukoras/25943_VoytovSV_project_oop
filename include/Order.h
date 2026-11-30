#pragma once

#include "Discount.h"
#include "MenuItem.h"
#include "OrderLine.h"
#include "OrderStatus.h"
#include "Receipt.h"

#include <memory>
#include <vector>

namespace cafe
{
	
	// Вся логика конкретно одного заказа
	class Order
	{
	private:

		int id_;																// Id
		int tableNumber_;														// Номер столика
		OrderStatus status_;													// Статус заказа
		std::vector<OrderLine> items_;											// Список позиций в заказе
		std::shared_ptr<const Discount> discount_;								// Указатель на определённую применённую скидку

	public:

		Order(int id, int tableNumber);											// Конструктор: id заказа, Номер столика

		// Геттеры
		int getId() const;														// Id заказа
		int getTableNumber() const;												// Номер столика
		OrderStatus getStatus() const;											// Статус заказа
		const std::vector<OrderLine>& getItems() const;							// Вектор позиций 
		std::shared_ptr<const Discount> getDiscount() const;					// (Тело функции) ? текущая скидка : nullptr
		bool isEmpty() const;													// Заказ пуст или нет

		// Состав заказа
		void addItem(std::shared_ptr<const MenuItem> item, int quantity = 1);	// Добавить блюдо в заказ
																				/* (Есть ли уже блюдо) ? quantity++ :
																				Добавить новое блюдо в заказ*/

		void removeItem(int menuItemId, int quantity = 1);						// Удалить блюдо из заказа
																				/* (> 1 количество блюда в заказе) ? quantity-- : 
																				Удалить блюдо из заказа */

		// Скидки
		void setDiscount(std::shared_ptr<const Discount> discount);				// Применить к заказу скидку
		void clearDiscount();													// Удалить скидку

		// Статусы
		bool canTransitionTo(OrderStatus next) const;							// Проверка перехода текущего статуса в следующий
		void setStatus(OrderStatus newStatus);									// Изменить статус на следующий

		// Подсчёт цен
		double getSubtotal() const;												// Сумма всех позиций без скидки
		double getDiscountAmount() const;										// Размер скидки
		double getTotal() const;												// Итоговая сумма к оплате


		int getEstimatedPrepTime() const;										// Время ожидания заказа в минутах

		Receipt generateReceipt() const;										// Вывести чек текущего заказа
	};

}