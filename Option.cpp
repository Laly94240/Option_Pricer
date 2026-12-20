#include "Option.h"

Option::Option(double expiry) : _expiry(expiry)
{
}

double Option::getExpiry() const
{
	return _expiry;
}
double Option::payoffPath(std::vector<double> path)
{
	return payoff(path.back());   // européenne : seulement le dernier prix
}

bool Option::isAsianOption()
{
	return false;
}

bool Option::isAmericanOption()
{
	return false;
}