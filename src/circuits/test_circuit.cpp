#include "statevector.hpp"
#include "gates.hpp"

#include <iostream>

using namespace qsim;

int main()
{
  StateVector sv(3);

  sv.apply_gate_1q(gates::hadamard, 0);
  sv.apply_gate_1q(gates::pauliX, 1);

  for (uint32_t i{}; i < sv.size(); i++)
  {
    std::cout << "|" << i << "> : " << sv.amplitude(i) << "\n";
  }

  std::cout << "norm^2 = " << sv.norm_squared() << "\n";
}
