// Compilación en GCC / Clang:
// g++ -std=c++23 -O3 -march=native -Wall -Wextra runs_test.cpp -o runs_test

#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

struct RunsResult {
    std::size_t total_bits;
    double pi_proportion;
    std::uint64_t total_runs;
    double p_value;
    bool prerequisite_passed;
    bool passed;
};

// Convierte un bloque de 8 bytes a uint64_t preservando el orden MSB-first de flujo de bits
[[nodiscard]] inline std::uint64_t load_be64(const std::uint8_t* ptr) noexcept {
    std::uint64_t val;
    std::memcpy(&val, ptr, sizeof(std::uint64_t));
    if constexpr (std::endian::native == std::endian::little) {
        return std::byteswap(val); // C++23 std::byteswap
    }
    return val;
}

[[nodiscard]] RunsResult evaluate_runs(std::span<const std::uint8_t> data) {
    const std::size_t n = data.size() * 8;
    if (n < 100) {
        throw std::invalid_argument("NIST SP 800-22 requiere al menos n >= 100 bits.");
    }

    std::uint64_t total_ones = 0;
    std::uint64_t transitions = 0;

    const std::size_t n_words = data.size() / sizeof(std::uint64_t);
    std::uint8_t prev_lsb = 0;
    bool has_prev = false;

    for (std::size_t i = 0; i < n_words; ++i) {
        const std::uint64_t w = load_be64(data.data() + i * 8);
        total_ones += static_cast<std::uint64_t>(std::popcount(w));

        // 1. Transiciones internas dentro de los 64 bits (63 pares adyacentes)
        const std::uint64_t internal_xor = (w ^ (w >> 1)) & 0x7FFFFFFFFFFFFFFFULL;
        transitions += static_cast<std::uint64_t>(std::popcount(internal_xor));

        // 2. Transición en la frontera entre la palabra anterior y la actual (MSB de w)
        const std::uint8_t curr_msb = static_cast<std::uint8_t>(w >> 63);
        if (has_prev) {
            transitions += (prev_lsb ^ curr_msb);
        }
        prev_lsb = static_cast<std::uint8_t>(w & 1ULL);
        has_prev = true;
    }

    // Procesar bytes residuales (< 8 bytes)
    for (std::size_t i = n_words * 8; i < data.size(); ++i) {
        const std::uint8_t b = data[i];
        total_ones += static_cast<std::uint64_t>(std::popcount(b));

        const std::uint8_t internal_xor = static_cast<std::uint8_t>((b ^ (b >> 1)) & 0x7FU);
        transitions += static_cast<std::uint64_t>(std::popcount(internal_xor));

        const std::uint8_t curr_msb = static_cast<std::uint8_t>(b >> 7);
        if (has_prev) {
            transitions += (prev_lsb ^ curr_msb);
        }
        prev_lsb = static_cast<std::uint8_t>(b & 1U);
        has_prev = true;
    }

    // El número total de rachas V_n(obs) es el número de transiciones + 1
    const std::uint64_t v_obs = transitions + 1;
    const double pi = static_cast<double>(total_ones) / static_cast<double>(n);
    const double tau = 2.0 / std::sqrt(static_cast<double>(n));

    // Prerrequisito obligatorio de NIST SP 800-22 Sección 2.3.4: |pi - 0.5| < tau
    if (std::abs(pi - 0.5) >= tau) {
        return RunsResult{
            .total_bits = n,
            .pi_proportion = pi,
            .total_runs = v_obs,
            .p_value = 0.0,
            .prerequisite_passed = false,
            .passed = false
        };
    }

    const double expected_runs = 2.0 * static_cast<double>(n) * pi * (1.0 - pi);
    const double denominator = 2.0 * std::sqrt(2.0 * static_cast<double>(n)) * pi * (1.0 - pi);
    const double numerator = std::abs(static_cast<double>(v_obs) - expected_runs);
    const double p_value = std::erfc(numerator / denominator);

    return RunsResult{
        .total_bits = n,
        .pi_proportion = pi,
        .total_runs = v_obs,
        .p_value = p_value,
        .prerequisite_passed = true,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    std::cout << "=== NIST SP 800-22: Runs Test (C++23) ===\n\n";

    // Caso 1: Secuencia alternante determinista (0xAA = 10101010)
    // Pasa Monobit (50% unos), pero falla Runs Test por exceso de oscilaciones
    std::vector<std::uint8_t> alternating_data(1024, 0xAA);
    const auto res_alt = evaluate_runs(alternating_data);
    std::cout << "[Caso 1: Patron alternante 0xAA]\n";
    std::cout << "Proporcion pi : " << res_alt.pi_proportion << "\n";
    std::cout << "Rachas V_obs  : " << res_alt.total_runs << " (esperadas ~" << (res_alt.total_bits / 2) << ")\n";
    std::cout << "p-value       : " << res_alt.p_value << " -> "
              << (res_alt.passed ? "APROBADO" : "RECHAZADO (Oscilacion artificial detectada)") << "\n\n";

    // Caso 2: Flujo aleatorio balanceado de 1 MiB
    std::vector<std::uint8_t> random_data(1024 * 1024);
    std::mt19937_64 rng(0x987654321ULL);
    for (std::size_t i = 0; i < random_data.size(); i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&random_data[i], &val, 8);
    }

    const auto res_rnd = evaluate_runs(random_data);
    std::cout << "[Caso 2: Flujo de 1 MiB sin correlacion]\n";
    std::cout << "Proporcion pi : " << std::fixed << std::setprecision(6) << res_rnd.pi_proportion << "\n";
    std::cout << "Rachas V_obs  : " << res_rnd.total_runs << "\n";
    std::cout << "p-value       : " << res_rnd.p_value << " -> "
              << (res_rnd.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO") << "\n";

    return 0;
}