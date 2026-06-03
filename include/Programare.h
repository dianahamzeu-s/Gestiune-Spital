#pragma once
#include <string>
#include <iostream>
#include "Exceptii.h"

class Programare {
public:
    enum class Status { PLANIFICATA, CONFIRMATA, ANULATA, FINALIZATA };

private:
    int         id;
    int         idPacient;
    int         idMedic;
    std::string data;   // format: "YYYY-MM-DD"
    std::string ora;    // format: "HH:MM"
    std::string motiv;
    Status      status;

    static bool dataValida(const std::string& d) {
        if (d.size() != 10) return false;
        if (d[4] != '-' || d[7] != '-') return false;
        for (int i : {0,1,2,3,5,6,8,9})
            if (!isdigit(d[i])) return false;
        int luna = std::stoi(d.substr(5,2));
        int zi   = std::stoi(d.substr(8,2));
        return luna >= 1 && luna <= 12 && zi >= 1 && zi <= 31;
    }

    static bool oraValida(const std::string& o) {
        if (o.size() != 5) return false;
        if (o[2] != ':') return false;
        int h = std::stoi(o.substr(0,2));
        int m = std::stoi(o.substr(3,2));
        return h >= 0 && h <= 23 && m >= 0 && m <= 59;
    }

public:
    Programare(int id, int idPacient, int idMedic,
               const std::string& data, const std::string& ora,
               const std::string& motiv)
        : id(id), idPacient(idPacient), idMedic(idMedic),
          data(data), ora(ora), motiv(motiv), status(Status::PLANIFICATA)
    {
        if (!dataValida(data))
            throw ProgramareInvalidaException("Data invalida: " + data + " (format asteptat: YYYY-MM-DD)");
        if (!oraValida(ora))
            throw ProgramareInvalidaException("Ora invalida: " + ora + " (format asteptat: HH:MM)");
        if (idPacient <= 0)
            throw ProgramareInvalidaException("ID pacient invalid");
        if (idMedic <= 0)
            throw ProgramareInvalidaException("ID medic invalid");
    }

    static std::string statusToString(Status s) {
        switch (s) {
            case Status::PLANIFICATA:  return "PLANIFICATA";
            case Status::CONFIRMATA:   return "CONFIRMATA";
            case Status::ANULATA:      return "ANULATA";
            case Status::FINALIZATA:   return "FINALIZATA";
        }
        return "NECUNOSCUT";
    }

    void afiseaza() const {
        std::cout << "  ID Programare : " << id << "\n"
                  << "  Pacient ID    : " << idPacient << "\n"
                  << "  Medic ID      : " << idMedic << "\n"
                  << "  Data / Ora    : " << data << " " << ora << "\n"
                  << "  Motiv         : " << motiv << "\n"
                  << "  Status        : " << statusToString(status) << "\n";
    }

    void confirm()   { status = Status::CONFIRMATA; }
    void anuleaza()  { status = Status::ANULATA; }
    void finalizeaza(){ status = Status::FINALIZATA; }

    int         getId()        const { return id; }
    int         getIdPacient() const { return idPacient; }
    int         getIdMedic()   const { return idMedic; }
    std::string getData()      const { return data; }
    std::string getOra()       const { return ora; }
    std::string getMotiv()     const { return motiv; }
    Status      getStatus()    const { return status; }
};
