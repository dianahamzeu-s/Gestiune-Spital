#pragma once
#include <stdexcept>
#include <string>

class ProgramareInvalidaException : public std::runtime_error {
public:
    explicit ProgramareInvalidaException(const std::string& msg)
        : std::runtime_error("[EROARE PROGRAMARE] " + msg) {}
};

class PacientNegasitException : public std::runtime_error {
public:
    explicit PacientNegasitException(const std::string& msg)
        : std::runtime_error("[EROARE PACIENT] " + msg) {}
};

class MedicNegasitException : public std::runtime_error {
public:
    explicit MedicNegasitException(const std::string& msg)
        : std::runtime_error("[EROARE MEDIC] " + msg) {}
};

class FacturaInvalidaException : public std::runtime_error {
public:
    explicit FacturaInvalidaException(const std::string& msg)
        : std::runtime_error("[EROARE FACTURA] " + msg) {}
};

class InternareInvalidaException : public std::runtime_error {
public:
    explicit InternareInvalidaException(const std::string& msg)
        : std::runtime_error("[EROARE INTERNARE] " + msg) {}
};
