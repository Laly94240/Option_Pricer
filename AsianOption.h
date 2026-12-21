#pragma once
#include "Option.h"
#include <vector>

class AsianOption : public Option {
public:
	AsianOption(std::vector<double> TimeSteps);
	std::vector<double> getTimeSteps() const;
	double payoffPath(std::vector<double> path) const override final;
	bool isAsianOption() const override;
private:
	std::vector<double> TimeSteps;
};