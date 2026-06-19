#include "VirtualFolderManager.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <system_error>

namespace fs = std::filesystem;

VirtualFolderManager::VirtualFolderManager() {
    targetDir = fs::current_path();
    sourcesDir = targetDir / ".vfmgr_sources";
}

void VirtualFolderManager::showHelp() const {
    std::cout << "vfmgr v0.1.0 - Virtual Folder Manager\n"
              << "Author: Paulo Roberto Almeida Filho <pauloalmeidaf@gmail.com>\n"
              << "Repository: https://github.com/palmeidaprog/vfmgr\n\n"
              << "Usage: vfmgr [command] [args]\n\n"
              << "Commands:\n"
              << "  init              Initialize the current directory as a virtual combined folder\n"
              << "  add [path]        Add a source directory to the virtual folder\n"
              << "  remove [name]     Remove a source directory by name\n"
              << "  update            Refresh all links (detect new, deleted, or updated files)\n"
              << "  list              List all source directories currently being combined\n"
              << "  -h, --help        Show this help message\n";
}

bool VirtualFolderManager::isInitialized() const {
    return fs::exists(sourcesDir) && fs::is_directory(sourcesDir);
}

void VirtualFolderManager::executeStow(const std::string& action, const std::string& package) const {
    // We execute stow with the hidden directory as its source directory, targeting the current path
    std::string command = "cd \"" + sourcesDir.string() + "\" && stow -d \"" + sourcesDir.string() + "\" -t \"" + targetDir.string() + "\" " + action + " \"" + package + "\"";
    int result = std::system(command.c_str());
    if (result != 0) {
        std::cerr << "Warning: Stow command returned non-zero exit status.\n";
    }
}

void VirtualFolderManager::init() {
    std::error_code ec;
    if (!fs::exists(sourcesDir)) {
        if (fs::create_directories(sourcesDir, ec)) {
            // Add to .gitignore
            std::ofstream gitignore(targetDir / ".gitignore", std::ios_base::app);
            if (gitignore.is_open()) {
                gitignore << ".vfmgr_sources/\n";
            }
            std::cout << "Initialized virtual folder at: " << targetDir.string() << "\n";
        } else {
            std::cerr << "Error: Could not create directory " << sourcesDir.string() << "\n";
        }
    } else {
        std::cout << "Virtual folder is already initialized at: " << targetDir.string() << "\n";
    }
}

void VirtualFolderManager::add(const std::string& path) {
    if (!isInitialized()) {
        std::cerr << "Error: This directory is not initialized. Run 'vfmgr init' first.\n";
        return;
    }

    fs::path srcPath = fs::absolute(path).lexically_normal();
    
    // Normalize path to avoid trailing slashes causing empty filenames
    if (srcPath.filename().empty() && srcPath.has_parent_path()) {
        srcPath = srcPath.parent_path();
    }

    if (!fs::exists(srcPath) || !fs::is_directory(srcPath)) {
        std::cerr << "Error: Source path does not exist or is not a directory: " << srcPath.string() << "\n";
        return;
    }

    std::string folderName = srcPath.filename().string();
    fs::path symlinkPath = sourcesDir / folderName;

    if (fs::exists(symlinkPath) || fs::is_symlink(symlinkPath)) {
        std::cerr << "Error: Folder '" << folderName << "' is already added.\n";
        return;
    }

    std::error_code ec;
    fs::create_directory_symlink(srcPath, symlinkPath, ec);
    if (ec) {
        std::cerr << "Error creating shortcut: " << ec.message() << "\n";
        return;
    }

    std::cout << "Added: " << srcPath.string() << "\n";
    
    executeStow("-R", folderName);
    std::cout << "Virtual folder updated.\n";
}

void VirtualFolderManager::remove(const std::string& name) {
    if (!isInitialized()) {
        std::cerr << "Error: This directory is not initialized. Run 'vfmgr init' first.\n";
        return;
    }

    fs::path symlinkPath = sourcesDir / name;
    if (!fs::exists(symlinkPath) && !fs::is_symlink(symlinkPath)) {
        std::cerr << "Error: Folder '" << name << "' is not registered in this virtual folder.\n";
        return;
    }

    // Unstow the directory
    executeStow("-D", name);
    
    std::error_code ec;
    fs::remove(symlinkPath, ec);
    if (ec) {
        std::cerr << "Error removing shortcut: " << ec.message() << "\n";
    } else {
        std::cout << "Removed: " << name << "\n";
    }
}

void VirtualFolderManager::update() {
    if (!isInitialized()) {
        std::cerr << "Error: This directory is not initialized. Run 'vfmgr init' first.\n";
        return;
    }

    executeStow("-R", "*");
    std::cout << "All virtual links updated.\n";
}

void VirtualFolderManager::list() const {
    if (!isInitialized()) {
        std::cerr << "Error: Not initialized.\n";
        return;
    }

    std::cout << "Active sources in this virtual folder:\n";
    std::error_code ec;
    for (const auto& entry : fs::directory_iterator(sourcesDir, ec)) {
        if (entry.is_symlink()) {
            fs::path target = fs::read_symlink(entry.path(), ec);
            if (!ec) {
                std::cout << "  " << entry.path().filename().string() << " -> " << target.string() << "\n";
            }
        }
    }
}
