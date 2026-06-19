#include "VirtualFolderManager.hpp"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    VirtualFolderManager vfmgr;

    if (argc < 2) {
        vfmgr.showHelp();
        return 1;
    }

    std::string command = argv[1];

    if (command == "-h" || command == "--help") {
        vfmgr.showHelp();
    } else if (command == "init") {
        vfmgr.init();
    } else if (command == "add") {
        if (argc >= 3) {
            vfmgr.add(argv[2]);
        } else {
            std::cerr << "Error: Please specify the path of the folder to add.\n";
            return 1;
        }
    } else if (command == "remove") {
        if (argc >= 3) {
            vfmgr.remove(argv[2]);
        } else {
            std::cerr << "Error: Please specify the folder name to remove.\n";
            return 1;
        }
    } else if (command == "update") {
        vfmgr.update();
    } else if (command == "list") {
        vfmgr.list();
    } else {
        std::cerr << "Unknown command: " << command << "\n\n";
        vfmgr.showHelp();
        return 1;
    }

    return 0;
}
