#include "Drink.h"
#include "Exceptions.h"

#include <sstream>
#include <utility>

namespace cafe
{

	Drink::Drink(int id, std::string name, double basePrice, int prepTimeMinutes,
		int capacityMl, DrinkSize size, bool isHot) :
		MenuItem(id, std::move(name), basePrice, prepTimeMinutes), capacityMl_(capacityMl),
		size_(size), isHot_(isHot)
	{
		if (capacityMl_ <= 0) {
			throw InvalidArgumentError("Drink capacity must be positive");
		}
	}

	int Drink::getCapacityMl() const
	{
		return capacityMl_;
	}

	DrinkSize Drink::getSize() const
	{
		return size_;
	}

	bool Drink::isHot() const
	{
		return isHot_;
	}

	double Drink::getPrice() const
	{
		switch (size_)
		{
		case DrinkSize::Small:
			return basePrice_;
		case DrinkSize::Medium:
			return basePrice_ * 1.1;
		case DrinkSize::Large:
			return basePrice_ * 1.25;
		}
		return basePrice_;
	}

	std::string Drink::getCategory() const
	{
		return "Drink";
	}

	std::string Drink::getDescription() const
	{
		std::ostringstream os;
		os << name_ << " (" << sizeToString(size_) << ", " << capacityMl_ << " ml, ",
			<< (isHot_ ? "hot" : "frost") << ")";
		return os.str();
	}

	std::string Drink::sizeToString(DrinkSize size)
	{
		switch (size)
		{
		case DrinkSize::Small:
			return "S";
		case DrinkSize::Medium:
			return "M";
		case DrinkSize::Large:
			return "L";
		}
		return "Unknown";
	}

}