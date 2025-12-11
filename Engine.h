#ifndef ENGINE_H
#define ENGINE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include "Wrapper.h"

class Engine {
public:
    void register_command(Wrapper* wrapper, const std::string& name) {
        commands_[name] = wrapper;
    }
    
    int execute(const std::string& name, const std::vector<std::pair<std::string, int>>& args) {
        auto it = commands_.find(name);
        if (it != commands_.end()) {
            return it->second->execute(args);
        } else {
            std::cerr << "Command not found: " << name << std::endl;
            return -1;
        }
    }
    
private:
    std::unordered_map<std::string, Wrapper*> commands_;
};

#endif // ENGINE_H