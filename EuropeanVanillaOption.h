#pragma once
#include "Option.h"

enum class optionType { call, put };

class EuropeanVanillaOption : public Option
{
	friend class BlackScholesPricer;

public:
	EuropeanVanillaOption(double expiry, double strike);
	virtual optionType GetOptionType() const = 0;

protected:
	double getStrike() const;

private:
	double _strike;
};