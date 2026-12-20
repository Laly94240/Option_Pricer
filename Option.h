#pragma once
#include <vector>

class Option
{
public:
	Option(double expiry);
	virtual ~Option() = default;
	virtual double payoff(double) const = 0;
	virtual double payoffPath(std::vector<double> path);
	virtual bool isAsianOption();
	virtual bool isAmericanOption();
	double getExpiry() const;
private:
	double _expiry;
};