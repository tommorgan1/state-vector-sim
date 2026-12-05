#pragma once

#include "types.hpp"

namespace qsim
{
  namespace gates
  {
    inline constexpr double inv_sqrt2 = 1.0 / std::numbers::sqrt2;

    inline constexpr qgate_1q hadamard = {inv_sqrt2, inv_sqrt2, inv_sqrt2 ,-inv_sqrt2};

    inline constexpr qgate_1q pauliX = {0, 1, 1, 0};

    inline constexpr qgate_1q pauliY = {0, -constants::imag_unit, constants::imag_unit, 0};

    inline constexpr qgate_1q pauliZ = {1, 0, 0, -1};
  }

  namespace gates_2q
  {
    // TODO: define 2-qubit gates (qgate_2q)
  }
}

