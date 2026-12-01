#include "Dish.h"
#include "Exceptions.h"

#include <sstream>
#include <utility>

namespace cafe
{

	Dish::Dish(int id, std::string name, double basePrice, int prepTimeMinutes,
		int weightGrams, bool isVegetarian, bool hasExtraGarnish,
		double garnishPrice) :
		MenuItem(id, std::move(name), basePrice, prepTimeMinutes),
		weightGrams_(weightGrams), isVegetarian_(isVegetarian),
		hasExtraGarnish_(hasExtraGarnish), garnishPrice_(garnishPrice)
	{
		if (weightGrams_ <= 0)
		{
			throw InvalidArgumentError("Dish weight must be positive");
		}
		if (garnishPrice_ < 0.0)
		{
			throw InvalidArgumentError("Garnish price must be more than 0");
		}
	}

	int Dish::getWeightGrams() const
	{
		return weightGrams_;
	}

	bool Dish::isVegetarian() const
	{
		return isVegetarian_;
	}

	bool Dish::hasExtraGarnish() const
	{
		return hasExtraGarnish_;
	}

	double Dish::getGarnishPrice() const
	{
		return garnishPrice_;
	}

	void Dish::setExtraGarnish(bool enabled)
	{
		hasExtraGarnish_ = enabled;
	}

	double Dish::getPrice() const
	{
		return basePrice_ + (hasExtraGarnish_ ? garnishPrice_ : 0.0);
	}

	std::string Dish::getCategory() const {
		return "Dish";
	}

	std::string Dish::getDescription() const {
		std::ostringstream out;
		out << name_ << " (" << weightGrams_ << " g";
		if (isVegetarian_) {
			out << ", veg";
		}
		if (hasExtraGarnish_) {
			out << ", +garnish";
		}
		out << ")";
		return out.str();
	}


}