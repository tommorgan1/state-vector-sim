#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

#include "gates.hpp"
#include "statevector.hpp"

using namespace qsim;
using Catch::Approx;

TEST_CASE("StateVector: initial state is |0...0>", "[statevector]")
{
	StateVector sv(3);

	REQUIRE(sv.size() == 8);
	REQUIRE(sv.amplitude(0) == Complex{1.0, 0.0});
	for (uint32_t i = 1; i < sv.size(); i++)
	{
		REQUIRE(sv.amplitude(i) == Complex{0.0, 0.0});
	}
	REQUIRE(sv.norm_squared() == Approx(1.0));
}

TEST_CASE("StateVector: invalid qubit counts throw", "[statevector]")
{
	REQUIRE_THROWS_AS(StateVector(0), std::invalid_argument);
	REQUIRE_THROWS_AS(StateVector(constants::max_qubits + 1), std::invalid_argument);
}

TEST_CASE("StateVector: 1q gate validation", "[statevector]")
{
	StateVector sv(2);
	REQUIRE_THROWS_AS(sv.apply_gate_1q(gates::pauliX, 2), std::out_of_range);
}

TEST_CASE("StateVector: controlled gate validation", "[statevector]")
{
	StateVector sv(2);
	REQUIRE_THROWS_AS(sv.apply_gate_controlled(gates::pauliX, 2, 0), std::out_of_range);
	REQUIRE_THROWS_AS(sv.apply_gate_controlled(gates::pauliX, 0, 2), std::out_of_range);
	REQUIRE_THROWS_AS(sv.apply_gate_controlled(gates::pauliX, 1, 1), std::invalid_argument);
}

TEST_CASE("StateVector: Pauli X flips the target qubit", "[statevector]")
{
	StateVector sv(2);
	sv.apply_gate_1q(gates::pauliX, 1);

	REQUIRE(sv.amplitude(0b10) == Complex{1.0, 0.0});
	REQUIRE(sv.amplitude(0b00) == Complex{0.0, 0.0});
}

TEST_CASE("StateVector: Hadamard creates equal superposition", "[statevector]")
{
	StateVector sv(1);
	sv.apply_gate_1q(gates::hadamard, 0);

	REQUIRE(sv.amplitude(0).real() == Approx(gates::inv_sqrt2));
	REQUIRE(sv.amplitude(1).real() == Approx(gates::inv_sqrt2));
	REQUIRE(sv.norm_squared() == Approx(1.0));
}

TEST_CASE("StateVector: Hadamard is self-inverse", "[statevector]")
{
	StateVector sv(2);
	sv.apply_gate_1q(gates::hadamard, 0);
	sv.apply_gate_1q(gates::hadamard, 0);

	REQUIRE(sv.amplitude(0).real() == Approx(1.0));
	REQUIRE(std::abs(sv.amplitude(1)) == Approx(0.0).margin(constants::float_tolerance));
}

TEST_CASE("StateVector: CNOT builds a Bell state", "[statevector]")
{
	StateVector sv(2);
	sv.apply_gate_1q(gates::hadamard, 0);
	sv.apply_gate_controlled(gates::pauliX, 0, 1);

	REQUIRE(sv.amplitude(0b00).real() == Approx(gates::inv_sqrt2));
	REQUIRE(sv.amplitude(0b11).real() == Approx(gates::inv_sqrt2));
	REQUIRE(std::abs(sv.amplitude(0b01)) == Approx(0.0).margin(constants::float_tolerance));
	REQUIRE(std::abs(sv.amplitude(0b10)) == Approx(0.0).margin(constants::float_tolerance));
	REQUIRE(sv.norm_squared() == Approx(1.0));
}

TEST_CASE("StateVector: controlled gate does nothing when control is |0>", "[statevector]")
{
	StateVector sv(2);
	sv.apply_gate_controlled(gates::pauliX, 0, 1);

	REQUIRE(sv.amplitude(0) == Complex{1.0, 0.0});
}
