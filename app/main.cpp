#include <iostream>
#include <string>
#include <string_view>

#include "MisiuneSera.h"

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Utilizare: ghid-electrician [directorul cu date | --demo]\n";
        return 1;
    }
    const auto local = gasesteDirectorDate(argv[0]);
    if (argc == 2 && std::string_view(argv[1]) == "--demo") {
        return ruleazaDemoArhitectura(local, std::cout, std::cerr);
    }
    const auto date = argc == 2 ? std::filesystem::path(argv[1]) : local;
    std::string alegere;
    for (;;) {
        std::cout << "1) Joaca misiunea\n2) Demonstratie Tema 2\n0) Iesire\n> " << std::flush;
        if (!std::getline(std::cin, alegere) || alegere == "0") {
            return 0;
        }
        if (alegere == "1") {
            return ruleazaMisiuneSera(date, std::cin, std::cout, std::cerr);
        }
        if (alegere == "2") {
            return ruleazaDemoArhitectura(date, std::cout, std::cerr);
        }
        std::cout << "Alege 0, 1 sau 2.\n";
    }
}
