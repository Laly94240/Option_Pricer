#pragma once
#include "Option.h"

class AmericanOption : public Option
{
public:
	AmericanOption(double expiry, double strike);
	bool isAmericanOption() override;

protected:
	double getStrike() const;

private:
	double _strike;
};