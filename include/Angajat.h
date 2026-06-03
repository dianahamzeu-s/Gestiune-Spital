#pragma once
#include <string>
#include <iostream>

// ============================================================
//  Clasa de baza: Angajat
// ============================================================
class Angajat {
protected:
    int    id;
    std::string nume;
    std::string prenume;
    double salariu;

public:
    Angajat(int id, const std::string& nume, const std::string& prenume, double salariu)
        : id(id), nume(nume), prenume(prenume), salariu(salariu) {}

    virtual ~Angajat() = default;

    // Polimorfism: fiecare angajat calculeaza costul serviciului sau
    virtual double calculeazaCostServicii() const = 0;
    virtual std::string getRol() const = 0;
    virtual void afiseaza() const;

    int         getId()          const { return id; }
    std::string getNume()        const { return nume + " " + prenume; }
    std::string getCsvNume()     const { return nume; }
    std::string getCsvPrenume()  const { return prenume; }
    double      getSalariu()     const { return salariu; }
};

// ============================================================
//  Medic  (Angajat -> Medic)
// ============================================================
class Medic : public Angajat {
private:
    std::string specialitate;
    int         aniExperienta;

public:
    Medic(int id, const std::string& nume, const std::string& prenume,
          double salariu, const std::string& specialitate, int aniExp)
        : Angajat(id, nume, prenume, salariu),
          specialitate(specialitate), aniExperienta(aniExp) {}

    double      calculeazaCostServicii() const override;
    std::string getRol()                 const override { return "Medic"; }
    void        afiseaza()               const override;

    std::string getSpecialitate()  const { return specialitate; }
    int         getAniExperienta() const { return aniExperienta; }
};

// ============================================================
//  Asistent  (Angajat -> Asistent)
// ============================================================
class Asistent : public Angajat {
private:
    std::string sectie;

public:
    Asistent(int id, const std::string& nume, const std::string& prenume,
             double salariu, const std::string& sectie)
        : Angajat(id, nume, prenume, salariu), sectie(sectie) {}

    double      calculeazaCostServicii() const override;
    std::string getRol()                 const override { return "Asistent"; }
    void        afiseaza()               const override;

    std::string getSectie() const { return sectie; }
};
