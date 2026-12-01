#pragma once
#include "MenuItem.h"

namespace cafe 
{

	class Dish : public MenuItem 
	{
	private:

		int weightGrams_;
		bool isVegetarian_;
		bool hasExtraGarnish_;
		double garnishPrice_;

	public:

		Dish(int id, std::string name, double basePrice, int prepTimeMinutes,
			int weightGrams, bool isVegetarian, bool hasExtraGarnish = false,
			double garnishPrice = 0.0);

		// Геттеры
		int getWeightGrams() const;					// Вес продукта
		bool isVegetarian() const;					// Вегетарианский или нет
		bool hasExtraGarnish() const;				// Есть ли дополнительная порция гарнира
		double getGarnishPrice() const;				// Цена дополнительной порции гарнира

		// Сеттеры
		void setExtraGarnish(bool enabled);			// Изменение статуса дополнительной порции гарнира

		// Те же методы из базового класса MenuItem.h бля класса наследника с гарантией отсутствия переопределения
		double getPrice() const override;
		std::string getCategory() const override;
		std::string getDescription() const override;
	};
	
}