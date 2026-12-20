#pragma once
#include "AsianOption.h"
#include <vector>

class AsianPutOption : public AsianOption {
public:
	AsianPutOption(double strike, std::vector<double> path);
	double payoff(double z) const override;
private:
	double strike;
};