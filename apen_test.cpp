// Compilación en GCC / Clang:
// g++ -std=c++23 -O3 -march=native -Wall -Wextra apen_test.cpp -o apen_test

#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <limits>
#include <numbers>
#include <random>
#include <span>
#include <stdexcept>
#include <vector>

struct ApEnResult {
    std::size_t total_bits;
    int block_length_m;
    double phi_m;
    double phi_m_plus_1;
    double apen;
    double chi_squared;
    double p_value;
    bool passed;
};

// Implementación numérica autocontenida de la función Gamma Incompleta Regularizada Superior Q(a, x) = igamc(a, x)
// Basada en serie de potencias para x < a + 1 y fracción continua de Lentz para x >= a + 1
[[nodiscard]] double igamc(double a, double x) {
    if (x < 0.0 || a <= 0.0) return std::numeric_limits<double>::quiet_NaN();
    if (x == 0.0) return 1.0;

    constexpr double eps = 1e-14;
    constexpr double fpmin = 1e-300;
    const double gln = std::lgamma(a);

    if (x < a + 1.0) {
        // Serie para P(a, x), luego Q(a, x) = 1 - P(a, x)
        double ap = a;
        double sum = 1.0 / a;
        double del = sum;
        for (int n = 1; n <= 1000; ++n) {
            ap += 1.0;
            del *= x / ap;
            sum += del;
            if (std::abs(del) < std::abs(sum) * eps) {
                return 1.0 - sum * std::exp(-x + a * std::log(x) - gln);
            }
        }
        return 1.0 - sum * std::exp(-x + a * std::log(x) - gln);
    } else {
        // Fracción continua modificada de Lentz para Q(a, x)
        double b = x + 1.0 - a;
        double c = 1.0 / fpmin;
        double d = 1.0 / b;
        double h = d;
        for (int i = 1; i <= 1000; ++i) {
            const double an = -static_cast<double>(i) * (static_cast<double>(i) - a);
            b += 2.0;
            d = an * d + b;
            if (std::abs(d) < fpmin) d = fpmin;
            c = b + an / c;
            if (std::abs(c) < fpmin) c = fpmin;
            d = 1.0 / d;
            const double del = d * c;
            h *= del;
            if (std::abs(del - 1.0) < eps) break;
        }
        return std::exp(-x + a * std::log(x) - gln) * h;
    }
}

// Helper para extraer el bit k-ésimo (MSB-first) de un span de bytes
[[nodiscard]] inline std::uint32_t get_bit(std::span<const std::uint8_t> data, std::size_t bit_idx) noexcept {
    const std::size_t byte_idx = bit_idx >> 3;
    const std::uint32_t bit_offset = 7U - static_cast<std::uint32_t>(bit_idx & 7U);
    return (static_cast<std::uint32_t>(data[byte_idx]) >> bit_offset) & 1U;
}

[[nodiscard]] ApEnResult evaluate_approximate_entropy(std::span<const std::uint8_t> data, int m = 10) {
    const std::size_t n = data.size() * 8;
    if (m < 2 || m > 20) {
        throw std::invalid_argument("Longitud de bloque m recomendada entre 2 y 20.");
    }
    // Recomendación NIST SP 800-22 Sección 2.12.7: m < floor(log2(n)) - 5
    if (n < (std::size_t{1} << (m + 5))) {
        throw std::invalid_argument("Secuencia demasiado corta para el parametro m seleccionado.");
    }

    const int m1 = m + 1;
    const std::size_t num_patterns_m1 = std::size_t{1} << m1;
    const std::uint32_t mask_m1 = static_cast<std::uint32_t>(num_patterns_m1 - 1);

    // Histograma plano para patrones de longitud m+1 (cabe en caché L1/L2 para m <= 14)
    std::vector<std::uint32_t> counts_m1(num_patterns_m1, 0);

    // Inicializar ventana deslizante con los primeros m+1 bits
    std::uint32_t window = 0;
    for (int i = 0; i < m1; ++i) {
        window = (window << 1) | get_bit(data, static_cast<std::size_t>(i));
    }
    counts_m1[window]++;

    // Barrido principal de bits [m+1 .. n-1]
    for (std::size_t i = static_cast<std::size_t>(m1); i < n; ++i) {
        window = ((window << 1) | get_bit(data, i)) & mask_m1;
        counts_m1[window]++;
    }

    // Extensión circular: agregar los primeros m bits al final de la secuencia (NIST Sec. 2.12.4)
    for (int i = 0; i < m; ++i) {
        window = ((window << 1) | get_bit(data, static_cast<std::size_t>(i))) & mask_m1;
        counts_m1[window]++;
    }

    // Marginalización O(2^m): la frecuencia de cada patrón de longitud m es la suma de sus
    // dos extensiones de longitud m+1 (terminadas en 0 y 1)
    const std::size_t num_patterns_m = std::size_t{1} << m;
    const double inv_n = 1.0 / static_cast<double>(n);

    double phi_m = 0.0;
    for (std::size_t i = 0; i < num_patterns_m; ++i) {
        const std::uint32_t c_m = counts_m1[2 * i] + counts_m1[2 * i + 1];
        if (c_m > 0) {
            const double p_i = static_cast<double>(c_m) * inv_n;
            phi_m += p_i * std::log(p_i);
        }
    }

    double phi_m1 = 0.0;
    for (std::size_t i = 0; i < num_patterns_m1; ++i) {
        const std::uint32_t c_m1 = counts_m1[i];
        if (c_m1 > 0) {
            const double p_i = static_cast<double>(c_m1) * inv_n;
            phi_m1 += p_i * std::log(p_i);
        }
    }

    const double apen = phi_m - phi_m1;
    const double chi_squared = 2.0 * static_cast<double>(n) * (std::numbers::ln2 - apen);
    const double dof = static_cast<double>(std::size_t{1} << (m - 1));
    const double p_value = igamc(dof, chi_squared / 2.0);

    return ApEnResult{
        .total_bits = n,
        .block_length_m = m,
        .phi_m = phi_m,
        .phi_m_plus_1 = phi_m1,
        .apen = apen,
        .chi_squared = chi_squared,
        .p_value = p_value,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    std::cout << "=== NIST SP 800-22: Approximate Entropy Test (C++23) ===\n\n";

    // Secuencia de 128 KiB (1,048,576 bits), m = 10 (cumple 10 < floor(log2(2^20)) - 5 = 15)
    constexpr std::size_t bytes = 128 * 1024;
    std::vector<std::uint8_t> stream(bytes);
    std::mt19937_64 rng(0xCAFEBABE2026ULL);

    for (std::size_t i = 0; i < bytes; i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&stream[i], &val, 8);
    }

    const auto res_ok = evaluate_approximate_entropy(stream, 10);
    std::cout << "[Flujo de alta entropia (m = 10, n = " << res_ok.total_bits << " bits)]\n";
    std::cout << "Phi(m)         : " << std::fixed << std::setprecision(6) << res_ok.phi_m << "\n";
    std::cout << "Phi(m+1)       : " << res_ok.phi_m_plus_1 << "\n";
    std::cout << "ApEn(m)        : " << res_ok.apen << " (ideal ln(2) = " << std::numbers::ln2 << ")\n";
    std::cout << "Chi-cuadrado   : " << res_ok.chi_squared << "\n";
    std::cout << "p-value        : " << res_ok.p_value << " -> "
              << (res_ok.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO") << "\n\n";

    // Simulación de fallo de memoria en hardware (LFSR corto de 8 bits repetitivo)
    std::uint8_t lfsr = 0xACE1U & 0xFFU;
    for (auto& b : stream) {
        std::uint8_t out_byte = 0;
        for (int bit = 0; bit < 8; ++bit) {
            std::uint8_t feedback = ((lfsr >> 7) ^ (lfsr >> 5) ^ (lfsr >> 4) ^ (lfsr >> 3)) & 1U;
            lfsr = static_cast<std::uint8_t>((lfsr << 1) | feedback);
            out_byte = static_cast<std::uint8_t>((out_byte << 1) | (lfsr & 1U));
        }
        b = out_byte;
    }

    const auto res_lfsr = evaluate_approximate_entropy(stream, 10);
    std::cout << "[Simulacion de fallo hardware: LFSR corto de 8 bits]\n";
    std::cout << "ApEn(m)        : " << res_lfsr.apen << "\n";
    std::cout << "p-value        : " << res_lfsr.p_value << " -> "
              << (res_lfsr.passed ? "APROBADO" : "RECHAZADO (Regularidad estructural detectada)") << "\n";

    return 0;
}