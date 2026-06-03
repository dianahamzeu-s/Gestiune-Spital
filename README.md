# Sistem Gestiune Spital – C++17

## Structura proiect

```
spital/
├── include/
│   ├── Angajat.h        # Clasa baza + Medic + Asistent (mostenire)
│   ├── Pacient.h        # Clasa Pacient
│   ├── Programare.h     # Clasa Programare + validari
│   ├── Factura.h        # Clasa Factura + servicii medicale
│   ├── SpitalManager.h  # Orchestrare (CRUD + logica)
│   ├── Logger.h         # Logging operatiuni critice
│   └── Exceptii.h       # Exceptii personalizate
├── src/
│   ├── main.cpp         # Meniu interactiv 1-2-3-4
│   └── Angajat.cpp      # Implementare metode
├── tests/
│   └── test_spital.cpp  # Teste unitare (fara framework extern)
├── logs/                # Fisiere de log generate la runtime
├── build/               # Executabile (generat la compilare)
└── .vscode/
    ├── tasks.json       # Build & Run tasks
    ├── launch.json      # Debug configurations
    └── c_cpp_properties.json
```

## Compilare si rulare

### In VS Code
- **Ctrl+Shift+B** → Build aplicatia principala
- **Ctrl+F5**      → Run fara debug
- **F5**           → Run cu debug

### Manual (Linux/macOS)
```bash
mkdir -p build logs
g++ -std=c++17 -Wall -g src/main.cpp src/Angajat.cpp -Iinclude -o build/spital
./build/spital
```

### Manual (Windows – MinGW)
```bat
mkdir build logs
g++ -std=c++17 -Wall -g src\main.cpp src\Angajat.cpp -Iinclude -o build\spital.exe
build\spital.exe
```

### Rulare teste
```bash
g++ -std=c++17 -Wall -g tests/test_spital.cpp src/Angajat.cpp -Iinclude -o build/teste
./build/teste
```

## Cerinte acoperite

| Cerinta                      | Implementare                                      |
|------------------------------|---------------------------------------------------|
| Clase                        | Pacient, Medic, Programare, Factura               |
| Mostenire                    | Angajat → Medic, Asistent                         |
| Polimorfism                  | `calculeazaCostServicii()` virtual pur            |
| Exceptii personalizate       | 5 clase in `Exceptii.h`                           |
| Logging operatiuni critice   | `Logger::critic()` la internare & emitere factura |
| Teste unitare                | `tests/test_spital.cpp` – 12 teste                |
| Meniu interactiv             | `src/main.cpp` – meniu 1-2-3-4 pe niveluri        |
| Format VS Code               | `.vscode/` complet configurat                     |

## Git – pasi initiali
```bash
git init
git add .
git commit -m "feat: implementare initiala sistem gestiune spital"
```
