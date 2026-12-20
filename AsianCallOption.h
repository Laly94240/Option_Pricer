#pragma once
#include "AsianOption.h"
#include <vector>

class AsianCallOption : public AsianOption
{
public:
	AsianCallOption(std::vector<double> timeSteps, double strike);
	double payoff(double z) const override;
private:
	double _strike;
};