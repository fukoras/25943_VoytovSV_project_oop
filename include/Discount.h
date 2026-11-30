#pragma once

#include <string>

namespace cafe 
{

	class Order;

	// Абстрактный класс для любого вида скидок
	class Discount													
	{
	public:

		virtual ~Discount() = default;
		
		virtual double calculate(const Order& order) const = 0;
		virtual std::string getName() const = 0;
	};

	// Процентная скидка 
	class PercentageDiscount : public Discount
	{
	private:

		std::string name_;											// Наименовании акции
		double percent_;											// Процент скидки

	public:

		PercentageDiscount(std::string name, double percent);

		// Переопределение методов базового класса 
		double calculate(const Order& order) const override;
		std::string getName() const override;
	};

	// Фиксированная скидка с учётом минимальной суммы заказа
	class FixedDiscount : public Discount 
	{
	private:

		std::string name_;											// Наименование акции
		double amount_;												// Фиксированная сумма вычета из заказа
		double minOrderSum_;										// Минимальная сумма заказа для того, чтобы была скидка

	public:

		FixedDiscount(std::string name, double amount, 
			double minOrderSum = 0.0);								// Базовый порог скидки с которого начинается 

		// Переопределение методов базового класса Discount
		double calculate(const Order& order) const override;
		std::string getName() const override;
	};

	// Скидка на комбо в процентах
	class ComboDiscount : public Discount 
	{
	private:

		std::string name_;											// Наименование акции
		double percent_;											// Процент
		
	public:

		ComboDiscount(std::string name, double percent);

		// Переопределение методов базового класса Discount
		double calculate(const Order& order) const override;
		std::string getName() const override;
	};

}
