// Compilación en Linux/macOS:
// g++ -std=c++23 -O2 qrng_receiver_posix.cpp -o qrng_receiver

#include <cstdint>
#include <fcntl.h>
#include <iostream>
#include <span>
#include <stdexcept>
#include <string_view>
#include <termios.h>
#include <unistd.h>
#include <vector>

class QrngSerialPort {
public:
    explicit QrngSerialPort(std::string_view device_path, speed_t baud_rate = B921600) {
        fd_ = ::open(device_path.data(), O_RDONLY | O_NOCTTY);
        if (fd_ < 0) {
            throw std::runtime_error("No se pudo abrir el dispositivo QRNG USB/UART.");
        }

        termios tty{};
        if (::tcgetattr(fd_, &tty) != 0) {
            ::close(fd_);
            throw std::runtime_error("Error leyendo atributos termios.");
        }

        ::cfsetispeed(&tty, baud_rate);
        ::cfsetospeed(&tty, baud_rate);

        // Configuración RAW binaria (sin traducción de caracteres ni eco)
        ::cfmakeraw(&tty);
        tty.c_cflag |= (CLOCAL | CREAD);
        tty.c_cc[VMIN] = 1;
        tty.c_cc[VTIME] = 10; // Timeout de 1 segundo

        if (::tcsetattr(fd_, TCSANOW, &tty) != 0) {
            ::close(fd_);
            throw std::runtime_error("Error configurando modo RAW en puerto serie.");
        }
    }

    ~QrngSerialPort() {
        if (fd_ >= 0) ::close(fd_);
    }

    std::size_t read_exact(std::span<std::uint8_t> buffer) {
        std::size_t total_read = 0;
        while (total_read < buffer.size()) {
            const ssize_t n = ::read(fd_, buffer.data() + total_read, buffer.size() - total_read);
            if (n <= 0) break;
            total_read += static_cast<std::size_t>(n);
        }
        return total_read;
    }

private:
    int fd_{-1};
};