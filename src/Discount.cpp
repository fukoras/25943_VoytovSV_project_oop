#include "Discount.h"
#include "Exceptions.h"
#include "Order.h"

#include <algorithm>
#include <utility>


namespace cafe
{
	PercentageDiscount::PercentageDiscount(std::string name, double percent) :
		name_(std::move(name)), percent_(percent)
	{
		if (name_.empty())
			throw InvalidArgumentError("Discount name must not be empty");
		if (percent_ < 0.0 || percent > 100.0)
			throw InvalidArgumentError("Discount percent must be in interval from 0.0 to 100.0");
	}

	double PercentageDiscount::calculate(const Order& order) const
	{
		return order.getSubtotal() * (percent_ / 100.0);
	}

	std::string PercentageDiscount::getName() const
	{
		return name_;
	}

	FixedDiscount::FixedDiscount(std::string name, double amount, double minOrderSum) :
		name_(std::move(name)), amount_(amount), minOrderSum_(minOrderSum)
	{
		if (name_.empty())
			throw InvalidArgumentError("Discount name must not be empty");
		if (amount_ < 0.0)
			throw InvalidArgumentError("Fixed discount amount must be positive");
		if (minOrderSum_ < 0.0)
			throw InvalidArgumentError("Minimum order sum can not be less than zero");
	}

	double FixedDiscount::calculate(const Order& order) const
	{
		double subtotal = order.getSubtotal();
		if (subtotal < minOrderSum_)
			return 0.0;
		return std::min(amount_, subtotal);
	}

	std::string FixedDiscount::getName() const 
	{
		return name_;
	}

	ComboDiscount::ComboDiscount(std::string name, double percent) :
		name_(std::move(name)), percent_(percent)
	{
		if (name_.empty())
			throw InvalidArgumentError("Discount name must not be empty");
		if (percent < 0.0 || percent > 100.0)
			throw InvalidArgumentError("Combo discount percent must be in interval from 0.0 to 100.0");
	}

	double ComboDiscount::calculate(const Order& order) const
	{
		bool hasDish = false;
		bool hasDrink = false;

		for (const OrderLine& line : order.getItems())
		{
			std::string category = line.item->getCategory();
			if (category == "Dish")
				hasDish = true;
			else if (category == "Drink")
				hasDrink = true;
		}
		if (!hasDish || !hasDrink)
			return 0.0;
		return order.getSubtotal() * (percent_ / 100.0);
	}
	
	std::string ComboDiscount::getName() const
	{
		return name_;
	}
}