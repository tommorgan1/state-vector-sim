#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "gates.hpp"

using namespace qsim;
using Catch::Approx;

namespace
{
// Returns U * U^dagger as a 2x2 row-major matrix.
qgate_1q times_adjoint(const qgate_1q& u)
{
	qgate_1q r{};
	for (int i = 0; i < 2; i++)
	{
		for (int j = 0; j < 2; j++)
		{
			for (int k = 0; k < 2; k++)
			{
				r[(i * 2) + j] += u[(i * 2) + k] * std::conj(u[(j * 2) + k]);
			}
		}
	}
	return r;
}
}  // namespace

TEST_CASE("Gates: single qubit gates are unitary", "[gates]")
{
	for (const auto& g : {gates::hadamard, gates::pauliX, gates::pauliY, gates::pauliZ})
	{
		auto r = times_adjoint(g);
		REQUIRE(std::abs(r[0] - Complex{1.0, 0.0}) == Approx(0.0).margin(constants::float_tolerance));
		REQUIRE(std::abs(r[1]) == Approx(0.0).margin(constants::float_tolerance));
		REQUIRE(std::abs(r[2]) == Approx(0.0).margin(constants::float_tolerance));
		REQUIRE(std::abs(r[3] - Complex{1.0, 0.0}) == Approx(0.0).margin(constants::float_tolerance));
	}
}

TEST_CASE("Gates: kron_d", "[types]")
{
	REQUIRE(kron_d(1, 1) == 1);
	REQUIRE(kron_d(1, 2) == 0);
}
