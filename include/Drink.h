#pragma once

#include "MenuItem.h"

namespace cafe 
{

	enum class DrinkSize 
	{
		Small,
		Medium,
		Large
	};

	class Drink : public MenuItem 
	{

	private:

		int capacityMl_;						// Объём напитка в мл
		DrinkSize size_;						// Размер ёмкости
		bool isHot_;							// Горячий или нет

	public:

		Drink(int id, std::string name, double basePrice, int prepTimeMinutes,
			int capacityMl, DrinkSize size, bool isHot);

		// Геттеры
		int getCapacityMl() const;				// Объём напитка в мл
		DrinkSize getSize() const;				// Размер ёмкости
		bool isHot() const;						// Температура напитка

		// Те же методы из базового класса MenuItem.h бля класса наследника с гарантией отсутствия переопределения
		double getPrice() const override;
		std::string getCategory() const override;
		std::string getDescription() const override;

		// Перевод на этапе компиляции размера ёмкости из enum в string
		static std::string sizeToString(DrinkSize size);
	};

}