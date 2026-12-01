#include "MenuItem.h"
#include "Exceptions.h"

#include <utility>

namespace cafe
{
	// Сразу с валидацией
	MenuItem::MenuItem(int id, std::string name, double basePrice, int prepTimeMinutes) :
		id_(id), name_(name), basePrice_(basePrice), prepTimeMinutes_(prepTimeMinutes)
	{
		if (id_ <= 0)
			throw InvalidArgumentError("MenuItem id must be positive");

		if (name_.empty())
			throw InvalidArgumentError("MenuItem name must not be empty");

		if (basePrice_ < 0.0)
			throw InvalidArgumentError("MenuItem basePrice must be more than 0");

		if (prepTimeMinutes_ < 0)
			throw InvalidArgumentError("MenuItem prepTimeMinutes must be more than 0");
	}
	
	// Геттеры
	int MenuItem::getId() const 
	{
		return id_;
	}

	const std::string& MenuItem::getName() const 
	{
		return name_;
	}

	double MenuItem::getBasePrice() const
	{
		return basePrice_;
	}

	int MenuItem::getPrepTimeMinutes() const
	{
		return prepTimeMinutes_;
	}

	// Сеттер с валидацией
	void MenuItem::setBasePrice(double newPrice)
	{
		if (newPrice < 0.0)
			throw InvalidArgumentError("Price must be more than 0");
		basePrice_ = newPrice;
	}

}