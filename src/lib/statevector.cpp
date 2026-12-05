#include "statevector.hpp"

#include <cmath>
#include <cassert>
#include <stdexcept>
#include <charconv>

using namespace qsim;

static void validate_qubit_count(size_t num_qubits)
{
  if (0 == num_qubits || num_qubits > constants::max_qubits)
  {
    throw std::invalid_argument("qubit count out of bounds");
  }
}

void StateVector::_validate_qubit_index(size_t index)
{
  if (index >= _num_qubits)
  {
    std::string message = "qubit out of bounds";
    throw std::out_of_range(message);
  }
}

void StateVector::_validate_qubit_index(size_t control, size_t target)
{
  if (control >= _num_qubits)
  {
    std::string message = "Control qubit out of bounds";
    throw std::out_of_range(message);
  }

  if (target >= _num_qubits)
  {
    std::string message = "Target qubit out of bounds";
    throw std::out_of_range(message);
  }

  if (control == target)
  {
    std::string message = "2q gate cannot use control = target";
    throw std::invalid_argument(message);
  }

}


StateVector::StateVector(uint32_t n_qubits)
  : _num_qubits(n_qubits)
{
  validate_qubit_count(n_qubits);
  _amplitudes.assign(std::size_t{1} << n_qubits, Complex{0.0, 0.0});
  _amplitudes[0] = 1.0; // start in |0...0>
}

double StateVector::norm_squared()
{
  double sum{};

  for (auto& amplitude : _amplitudes)
  {
    sum += std::norm(amplitude);
  }

  return sum;
}


void StateVector::apply_gate_1q(const qgate_1q& gate, std::size_t qubit)
{
  _validate_qubit_index(qubit);

  uint64_t mask = std::size_t{1} << qubit;

  for (size_t i{}; i < _amplitudes.size(); i++)
  {
    if (i & mask)
    {
      continue;
    }

    Complex a0 = _amplitudes[i];
    Complex a1 = _amplitudes[i + mask];
    _amplitudes[i] = gate[0] * a0 + gate[1] * a1;
    _amplitudes[i + mask] = gate[2] * a0 + gate[3] * a1;
  }
}

void StateVector::apply_gate_controlled(const qgate_1q& gate, size_t control, size_t target)
{
  _validate_qubit_index(control, target);

  uint64_t control_mask = std::size_t{1} << control;
  uint64_t target_mask  = std::size_t{1} << target;

  for (size_t i{}; i < _amplitudes.size(); i++)
  {
    if (!(i & control_mask) || i & target_mask)
    {
      continue;
    }

  
    Complex a0 = _amplitudes[i];
    Complex a1 = _amplitudes[i + target_mask];
    _amplitudes[i] = gate[0] * a0 + gate[1] * a1;
    _amplitudes[i + target_mask] = gate[2] * a0 + gate[3] * a1;
  }
}
