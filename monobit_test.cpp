// Compilación en GCC / Clang (x86-64 con soporte AVX2 y POPCNT):
// g++ -std=c++23 -O3 -march=native -Wall -Wextra monobit_test.cpp -o monobit_test
// Compilación portable (ARM64 / x86 genérico):
// g++ -std=c++23 -O3 -Wall -Wextra monobit_test.cpp -o monobit_test

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <span>
#include <vector>

#if defined(__AVX2__)
#include <immintrin.h>
#endif

struct MonobitResult {
    std::size_t total_bits;
    std::uint64_t ones_count;
    std::uint64_t zeros_count;
    double s_obs;
    double p_value;
    bool passed;
};

// Implementación portable en C++23 usando std::popcount (mapea a instrucción POPCNT / CNT)
[[nodiscard]] std::uint64_t count_ones_portable(std::span<const std::uint8_t> data) noexcept {
    std::uint64_t ones = 0;
    const std::size_t n_words = data.size() / sizeof(std::uint64_t);
    const std::uint8_t* ptr = data.data();

    for (std::size_t i = 0; i < n_words; ++i) {
        std::uint64_t word;
        std::memcpy(&word, ptr + i * sizeof(std::uint64_t), sizeof(std::uint64_t));
        ones += static_cast<std::uint64_t>(std::popcount(word));
    }

    // Procesar bytes residuales
    for (std::size_t i = n_words * sizeof(std::uint64_t); i < data.size(); ++i) {
        ones += static_cast<std::uint64_t>(std::popcount(data[i]));
    }
    return ones;
}

#if defined(__AVX2__)
// Implementación SIMD AVX2 usando PSHUFB (Lookup table de 4 bits) + SAD
[[nodiscard]] std::uint64_t count_ones_avx2(std::span<const std::uint8_t> data) noexcept {
    const __m256i lookup = _mm256_setr_epi8(
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4
    );
    const __m256i low_mask = _mm256_set1_epi8(0x0F);
    __m256i total_acc = _mm256_setzero_si256();

    std::size_t i = 0;
    const std::size_t limit = data.size() & ~std::size_t{31};

    // Procesar en bloques para evitar desbordamiento de acumuladores de 8 bits (máx 31 * 8 = 248 < 255)
    while (i < limit) {
        __m256i local_acc = _mm256_setzero_si256();
        const std::size_t inner_limit = std::min(limit, i + 31 * 32);

        for (; i < inner_limit; i += 32) {
            const __m256i vec = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data.data() + i));
            const __m256i lo = _mm256_and_si256(vec, low_mask);
            const __m256i hi = _mm256_and_si256(_mm256_srli_epi16(vec, 4), low_mask);
            const __m256i popcnt1 = _mm256_shuffle_epi8(lookup, lo);
            const __m256i popcnt2 = _mm256_shuffle_epi8(lookup, hi);
            local_acc = _mm256_add_epi8(local_acc, popcnt1);
            local_acc = _mm256_add_epi8(local_acc, popcnt2);
        }
        // Suma horizontal de bytes a palabras de 64 bits mediante Sum of Absolute Differences contra 0
        total_acc = _mm256_add_epi64(total_acc, _mm256_sad_epu8(local_acc, _mm256_setzero_si256()));
    }

    alignas(32) std::uint64_t buffer[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(buffer), total_acc);
    std::uint64_t ones = buffer[0] + buffer[1] + buffer[2] + buffer[3];

    // Bytes residuales
    if (i < data.size()) {
        ones += count_ones_portable(data.subspan(i));
    }
    return ones;
}
#endif

[[nodiscard]] MonobitResult evaluate_monobit(std::span<const std::uint8_t> data, bool use_avx2 = true) {
    const std::size_t n = data.size() * 8;
    if (n < 100) {
        throw std::invalid_argument("NIST SP 800-22 requiere al menos n >= 100 bits.");
    }

    std::uint64_t ones = 0;
#if defined(__AVX2__)
    if (use_avx2) {
        ones = count_ones_avx2(data);
    } else {
        ones = count_ones_portable(data);
    }
#else
    (void)use_avx2;
    ones = count_ones_portable(data);
#endif

    const std::uint64_t zeros = n - ones;
    // S_n = (+1)*ones + (-1)*zeros = 2*ones - n
    const double s_n = static_cast<double>(2.0 * static_cast<double>(ones) - static_cast<double>(n));
    const double s_obs = std::abs(s_n) / std::sqrt(static_cast<double>(n));
    const double p_value = std::erfc(s_obs / std::numbers::sqrt2);

    return MonobitResult{
        .total_bits = n,
        .ones_count = ones,
        .zeros_count = zeros,
        .s_obs = s_obs,
        .p_value = p_value,
        .passed = (p_value >= 0.01)
    };
}

int main() {
    // 1. Verificación con vector de prueba oficial NIST SP 800-22 (Sección 2.1.8)
    // Secuencia: "1100100100001111110110101010001000100001011010001100001000110100110001001100011001100010100010111000" (100 bits)
    // Nota: Para demostrar buffer de bytes completo, usamos un flujo reproducible de 1 MiB (8,388,608 bits)
    constexpr std::size_t buffer_bytes = 1024 * 1024; // 1 MiB
    std::vector<std::uint8_t> qrng_simulated_stream(buffer_bytes);

    // Generador determinista Mersenne Twister con semilla fija solo para reproducibilidad del test
    std::mt19937_64 rng(0x20261201ULL);
    for (std::size_t i = 0; i < buffer_bytes; i += 8) {
        std::uint64_t val = rng();
        std::memcpy(&qrng_simulated_stream[i], &val, 8);
    }

    auto t0 = std::chrono::high_resolution_clock::now();
    const auto res_portable = evaluate_monobit(qrng_simulated_stream, false);
    auto t1 = std::chrono::high_resolution_clock::now();
    const auto res_simd = evaluate_monobit(qrng_simulated_stream, true);
    auto t2 = std::chrono::high_resolution_clock::now();

    const double us_portable = std::chrono::duration<double, std::micro>(t1 - t0).count();
    const double us_simd = std::chrono::duration<double, std::micro>(t2 - t1).count();

    std::cout << "=== NIST SP 800-22: Frequency (Monobit) Test (C++23) ===\n";
    std::cout << "Bits evaluados : " << res_simd.total_bits << "\n";
    std::cout << "Conteo de 1s   : " << res_simd.ones_count << " ("
              << std::fixed << std::setprecision(4)
              << (100.0 * res_simd.ones_count / res_simd.total_bits) << "%)\n";
    std::cout << "Estadistico S_obs: " << res_simd.s_obs << "\n";
    std::cout << "p-value        : " << std::setprecision(6) << res_simd.p_value << "\n";
    std::cout << "Resultado      : " << (res_simd.passed ? "APROBADO (p >= 0.01)" : "RECHAZADO (p < 0.01)") << "\n";
    std::cout << "Tiempo Portable (POPCNT): " << std::setprecision(2) << us_portable << " us\n";
    std::cout << "Tiempo SIMD (AVX2)      : " << us_simd << " us\n\n";

    // 2. Prueba con flujo sesgado (simulando un ADC con offset DC sin calibrar: ~55% de unos)
    std::vector<std::uint8_t> biased_stream(buffer_bytes);
    std::bernoulli_distribution biased_dist(0.55);
    for (auto& byte : biased_stream) {
        std::uint8_t b = 0;
        for (int bit = 0; bit < 8; ++bit) {
            if (biased_dist(rng)) b |= (1U << bit);
        }
        byte = b;
    }

    const auto res_biased = evaluate_monobit(biased_stream, true);
    std::cout << "=== Prueba sobre QRNG sin calibracion DC (Sesgo 55%) ===\n";
    std::cout << "p-value        : " << std::scientific << res_biased.p_value << "\n";
    std::cout << "Resultado      : " << (res_biased.passed ? "APROBADO" : "RECHAZADO (Fallo detectado correctamente)") << "\n";

    return 0;
}