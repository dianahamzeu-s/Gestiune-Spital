#include "../include/Angajat.h"
#include <iomanip>
#include <iostream>

// ---- Angajat ----
void Angajat::afiseaza() const {
    std::cout << "  ID      : " << id << "\n"
              << "  Nume    : " << getNume() << "\n"
              << "  Salariu : " << std::fixed << std::setprecision(2) << salariu << " RON\n";
}

// ---- Medic ----
double Medic::calculeazaCostServicii() const {
    // Tarif baza 200 RON + 50 RON per an experienta + bonus specialitate
    double cost = 200.0 + aniExperienta * 50.0;
    if (specialitate == "Chirurgie")    cost += 500.0;
    else if (specialitate == "Cardiologie") cost += 400.0;
    else if (specialitate == "Neurologie") cost += 350.0;
    return cost;
}

void Medic::afiseaza() const {
    std::cout << "  [MEDIC]\n";
    Angajat::afiseaza();
    std::cout << "  Specialitate : " << specialitate << "\n"
              << "  Experienta   : " << aniExperienta << " ani\n"
              << "  Cost consult : " << std::fixed << std::setprecision(2)
              << calculeazaCostServicii() << " RON\n";
}

// ---- Asistent ----
double Asistent::calculeazaCostServicii() const {
    // Tarif fix pe sectie
    if (sectie == "ATI")      return 150.0;
    if (sectie == "Urgente")  return 120.0;
    return 80.0;
}

void Asistent::afiseaza() const {
    std::cout << "  [ASISTENT]\n";
    Angajat::afiseaza();
    std::cout << "  Sectie       : " << sectie << "\n"
              << "  Cost serviciu: " << std::fixed << std::setprecision(2)
              << calculeazaCostServicii() << " RON\n";
}
