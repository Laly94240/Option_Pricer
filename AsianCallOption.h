#pragma once
#include "AsianOption.h"
#include <vector>

class AsianCallOption : public AsianOption {
public:
	AsianCallOption(std::vector<double> path, double strike);
	double payoff(double z) const override;
private:
	double strike;
};