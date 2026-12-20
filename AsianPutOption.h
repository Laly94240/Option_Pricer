#pragma once
#include "AsianOption.h"
#include <vector>

class AsianPutOption : public AsianOption
{
public:
	AsianPutOption(std::vector<double> timeSteps, double strike);
	double payoff(double z) const override;
private:
	double _strike;
};