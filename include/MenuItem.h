#pragma once
#include <string>

namespace cafe 
{

	class MenuItem 
	{
	protected:

		int id_;								// Id
		std::string name_;						// Наименование блюда
		double basePrice_;						// Базовая цена
		int prepTimeMinutes_;					// Время готовки блюда в минутах

	public:

		MenuItem(int id, std::string name, double basePrice, int prepTimeMinutes);

		// Геттеры 
		int getId() const;						// Id
		const std::string& getName() const;		// Наименование блюда
		double getBasePrice() const;			// Базовая цена 
		int getPrepTimeMinutes() const;			// Время готовки блюда в минутах

		// Сеттер
		void setBasePrice(double newPrice);		// Сеттер для установки новой цены на блюдо

		// Для наследников виртуальные поля
		virtual double getPrice() const = 0;
		virtual std::string getCategory() const = 0;
		virtual std::string getDescription() const = 0;
	};

}