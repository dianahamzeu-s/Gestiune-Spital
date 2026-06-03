#pragma once
#include <string>
#include <iostream>
#include <iomanip>

class Pacient {
private:
    int         id;
    std::string nume;
    std::string prenume;
    std::string cnp;
    int         varsta;
    bool        internat;

public:
    Pacient(int id, const std::string& nume, const std::string& prenume,
            const std::string& cnp, int varsta)
        : id(id), nume(nume), prenume(prenume), cnp(cnp),
          varsta(varsta), internat(false) {}

    void afiseaza() const {
        std::cout << "  ID       : " << id << "\n"
                  << "  Pacient  : " << getNume() << "\n"
                  << "  CNP      : " << cnp << "\n"
                  << "  Varsta   : " << varsta << " ani\n"
                  << "  Internat : " << (internat ? "DA" : "NU") << "\n";
    }

    int         getId()          const { return id; }
    std::string getNume()        const { return nume + " " + prenume; }
    std::string getCsvNume()     const { return nume; }
    std::string getCsvPrenume()  const { return prenume; }
    std::string getCNP()         const { return cnp; }
    int         getVarsta()      const { return varsta; }
    bool        esteInternat()   const { return internat; }

    void seteazaInternat(bool val) { internat = val; }
};
