#include <cstdlib>
#include <iostream>
#include <string>
#include <unistd.h>

int main(int argc, char *argv[]) {
    uid_t euid = geteuid();
    if (euid != 0) {
        std::cerr << "Must be run with root privileges\n";
        return 1;
    }

    std::string query;

    if (argc == 2) {
        std::string arg1 = argv[1];

        if (arg1 == "-i") {
            query = "apt-cache search . | awk '{print $1}' | "
                    "fzf --prompt=\"Select package(s) to install: \" --multi "
                    "--border | "
                    "xargs -ro apt install -y";
        } else if (arg1 == "-r") {
            query = "apt list --installed 2>/dev/null | cut -d/ -f1 | "
                    "fzf --prompt=\"Select package(s) to remove: \" --multi "
                    "--border | "
                    "xargs -ro apt remove -y";
        } else {
            std::cerr << "Usage: sudo fzapt -i (install) or -r (remove)\n";
            return 1;
        }
    } else {
        std::cerr << "Usage: sudo fzapt -i (install) or -r (remove)\n";
        return 1;
    }

    std::system(query.c_str());
    return 0;
}
