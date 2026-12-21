#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate)
	: _option(option), _depth(depth), _asset_price(asset_price), _up(up), _down(down), _interest_rate(interest_rate), _computed(false)
{
	init();
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
	: _option(option), _depth(depth), _asset_price(asset_price), _computed(false)
{
	if (_option == nullptr)
		throw std::invalid_argument("Option cannot be null");

	if (_depth <= 0)
		throw std::invalid_argument("Depth must be positive");

	double h = _option->getExpiry() / _depth;

	_up = std::exp((r + std::pow(volatility, 2) / 2) * h + volatility * std::sqrt(h)) - 1.0;
	_down = std::exp((r + std::pow(volatility, 2) / 2) * h - volatility * std::sqrt(h)) - 1.0;
	_interest_rate = std::exp(r * h) - 1.0;

	init();
}

void CRRPricer::init()
{
	// Here we check the basic conditions
	if (_option == nullptr)
		throw std::invalid_argument("Option cannot be null");

	if (_option->isAsianOption())
		throw std::invalid_argument("CRRPricer cannot price Asian options");

	if (_depth < 0)
		throw std::invalid_argument("Depth must be nonnegative");

	if (_asset_price <= 0)
		throw std::invalid_argument("Asset price must be positive");

	if (_down <= -1.0)
		throw std::invalid_argument("Down factor D must be greater than -1");

	// No-arbitrage condition: D < R < U
	// If R >= U, the risk-free return is always greater than or equal to the stock return
	// If R <= D, the stock return is always greater than or equal to the risk-free return
	if (!(_down < _interest_rate && _interest_rate < _up))
		throw std::invalid_argument("Arbitrage detected: the condition D < R < U is not satisfied");

	_q = (_interest_rate - _down) / (_up - _down);

	_tree.setDepth(_depth);
	_exercise.setDepth(_depth);
}

double CRRPricer::stockPrice(int n, int i) const
{
	return _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, n - i);
}

void CRRPricer::compute()
{
	// Payoffs at maturity: H(N, i) = h(S(N, i))
	for (int i = 0; i <= _depth; ++i)
	{
		_tree.setNode(_depth, i, _option->payoff(stockPrice(_depth, i)));
		_exercise.setNode(_depth, i, true);
	}

	// Backward induction: continuation value = (q H(n+1, i+1) + (1-q) H(n+1, i)) / (1+R)
	for (int n = _depth - 1; n >= 0; --n)
	{
		for (int i = 0; i <= n; ++i)
		{
			double value = (_q * _tree.getNode(n + 1, i + 1) + (1.0 - _q) * _tree.getNode(n + 1, i))
				/ (1.0 + _interest_rate);

			if (_option->isAmericanOption())
			{
				double intrinsic = _option->payoff(stockPrice(n, i));

				if (intrinsic >= value)
				{
					_exercise.setNode(n, i, true);
					value = intrinsic;
				}
				else
				{
					_exercise.setNode(n, i, false);
				}
			}
			else
			{
				_exercise.setNode(n, i, false);
			}

			_tree.setNode(n, i, value);
		}
	}
	_computed = true;
}

double CRRPricer::get(int n, int i)
{
	if (n < 0 || n > _depth || i < 0 || i > n)
		throw std::out_of_range("Invalid node (n, i): need 0 <= n <= N and 0 <= i <= n");

	if (!_computed)
		compute();

	return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i)
{
	if (n < 0 || n > _depth || i < 0 || i > n)
		throw std::out_of_range("Invalid node (n, i): need 0 <= n <= N and 0 <= i <= n");

	if (!_computed)
		compute();

	return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form)
{
	if (!closed_form || _option->isAmericanOption())
	{
		if (!_computed)
			compute();

		return _tree.getNode(0, 0);
	}

	// H(0,0) = 1/(1+R)^N * sum_i N!/(i!(N-i)!) q^i (1-q)^(N-i) h(S(N,i))
	// The binomial coefficient is computed using lgamma to avoid factorial overflow.
	double sum = 0.0;

	for (int i = 0; i <= _depth; ++i)
	{
		double logCoeff = std::lgamma(_depth + 1.0) - std::lgamma(i + 1.0) - std::lgamma(_depth - i + 1.0);
		double weight = std::exp(logCoeff + i * std::log(_q) + (_depth - i) * std::log(1.0 - _q));
		sum += weight * _option->payoff(stockPrice(_depth, i));
	}

	return sum / std::pow(1.0 + _interest_rate, _depth);
}