#pragma once

#include "MenuItem.h"
#include "Order.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace cafe
{
	// Управляет на самом высоком уровне заказами
	class CafeManager
	{
	private:

		std::unordered_map<int, std::shared_ptr<MenuItem>> menu_;											// Словарь блюд меню id:позиция в меню
		std::unordered_map<int, Order> orders_;																// Словарь вспех заказов id:Order
		int nextOrderId_ = 1;																				// Счётчик для автовыдачи уникальных id
	public:
		
		// Управление меню
		void addMenuItem(std::shared_ptr<MenuItem> item);													// Добавить новое блюдо в меню 
																											/* (id занят || item == nullptr) ?
																											исключение : добавляет блюдо */
		void removeMenuItem(int itemId);																	/* Удаляет блюдо из меню,
																											   При этом не выкидывает
																											   из уже созданных заказов
																											   конкретное блюдо*/
		// Геттеры
		std::shared_ptr<const MenuItem> getMenuItem(int itemId) const;										// Блюдо по id
		std::vector<std::shared_ptr<const MenuItem>> getMenuByCategory(const std::string& category) const;	// Все блюда по категории
		std::vector<std::shared_ptr<const MenuItem>> getAllMenuItems() const;								// Всё меню

		// Управление заказами
		int createOrder(int tableNumber);																	// Создаёт заказ
		Order& getOrder(int orderId);																		// Получить заказ по id и изменить его
		const Order& getOrder(int orderId) const;															// Получить заказ в RO

		
		void addItemToOrder(int orderId, int menuItemId, int quantity = 1);									// Добавляет блюдо в заказ по id				
		void updateOrderStatus(int orderId, OrderStatus status);											// Изменяет статус заказа
		void applyDiscountToOrder(int orderId, std::shared_ptr<const Discount> discount);					// Выбор скидки к заказу
		Receipt closeAndGetReceipt(int orderId);															// Закрыть заказ, и начать его оплату

		// Остаточная категория(хз как их объеденить)
		std::vector<int> getOrderIdsByStatus(OrderStatus status) const;										// Все заказы в определённом статусе
		double getTotalRevenue() const;																		// Общая выручка по заказам
		std::vector<const Order*> getActiveOrdersSortedByPrepTime() const;									// Список указателей на активные заказы,
																											// отсортированных по времени приготовления

	};
}