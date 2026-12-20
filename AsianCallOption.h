#pragma once
#include "AsianOption.h"
#include <vector>

class AsianCallOption : public AsianOption {
public:
	AsianCallOption(double strike, std::vector<double> path);
	double payoff(double z) const override;
private:
	double strike;
};