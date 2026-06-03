#pragma once
#include <fstream>
#include <string>
#include <ctime>
#include <iostream>

class Logger {
private:
    static std::ofstream logFile;
    static bool initialized;

    static std::string timestamp() {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        return std::string(buf);
    }

public:
    static void init(const std::string& filename = "logs/spital.log") {
        logFile.open(filename, std::ios::app);
        initialized = true;
        log("INFO", "=== Sistem spital pornit ===");
    }

    static void log(const std::string& nivel, const std::string& mesaj) {
        std::string linie = "[" + timestamp() + "] [" + nivel + "] " + mesaj;
        std::cout << linie << "\n";
        if (initialized && logFile.is_open()) {
            logFile << linie << "\n";
            logFile.flush();
        }
    }

    static void info(const std::string& msg)    { log("INFO ",  msg); }
    static void warn(const std::string& msg)    { log("WARN ",  msg); }
    static void eroare(const std::string& msg)  { log("ERROR", msg); }
    static void critic(const std::string& msg)  { log("CRIT ", msg); }

    ~Logger() { if (logFile.is_open()) logFile.close(); }
};

inline std::ofstream Logger::logFile;
inline bool Logger::initialized = false;
