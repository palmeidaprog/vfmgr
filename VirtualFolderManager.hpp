#ifndef VIRTUAL_FOLDER_MANAGER_HPP
#define VIRTUAL_FOLDER_MANAGER_HPP

#include <string>
#include <filesystem>

class VirtualFolderManager {
public:
    VirtualFolderManager();
    
    void init();
    void add(const std::string& path);
    void remove(const std::string& name);
    void update();
    void list() const;
    void showHelp() const;

private:
    std::filesystem::path targetDir;
    std::filesystem::path sourcesDir;
    
    void executeStow(const std::string& action, const std::string& package) const;
    bool isInitialized() const;
};

#endif // VIRTUAL_FOLDER_MANAGER_HPP
