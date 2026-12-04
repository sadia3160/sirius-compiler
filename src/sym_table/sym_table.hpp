cpp
#ifndef SYMBOL_TABLE_HPP
#define SYMBOL_TABLE_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <iomanip>

struct SymbolInfo {
    std::string name;
    std::string type;   // "int", "float", "bool"
    int scope_level;    // 0 = global/main, 1+ = nested blocks
    int line_declared;
};

class SymbolTable {
private:
    // Stack of active scopes: scopes.back() is the innermost current block
    std::vector<std::unordered_map<std::string, SymbolInfo>> scopes;
    // Keeps a record of all symbols declared during compilation for display
    std::vector<SymbolInfo> all_symbols_log;

public:
    SymbolTable() {
        // Start with global/root scope (level 0)
        enter_scope();
    }

    int current_scope_level() const {
        return static_cast<int>(scopes.size()) - 1;
    }

    void enter_scope() {
        scopes.push_back({});
    }

    void exit_scope() {
        if (scopes.size() > 1) {
            scopes.pop_back();
        }
    }

    // Insert into current (innermost) scope. Returns false if already declared in THIS scope.
    bool declare(const std::string& name, const std::string& type, int line) {
        auto& current = scopes.back();
        if (current.find(name) != current.end()) {
            return false; // Redeclaration in same scope!
        }
        SymbolInfo info{name, type, current_scope_level(), line};
        current[name] = info;
        all_symbols_log.push_back(info);
        return true;
    }

    // Search from innermost scope outward to global scope
    SymbolInfo* lookup(const std::string& name) {
        for (int i = static_cast<int>(scopes.size()) - 1; i >= 0; --i) {
            auto it = scopes[i].find(name);
            if (it != scopes[i].end()) {
                return &it->second;
            }
        }
        return nullptr; // Not found in any active scope
    }

    void print_table(std::ostream& out) const {
        out << std::left
            << std::setw(15) << "Name"
            << std::setw(10) << "Type"
            << std::setw(14) << "Scope Level"
            << std::setw(15) << "Line Declared" << "\n";
        out << std::string(54, '-') << "\n";
        for (const auto& sym : all_symbols_log) {
            out << std::left
                << std::setw(15) << sym.name
                << std::setw(10) << sym.type
                << std::setw(14) << sym.scope_level
                << std::setw(15) << sym.line_declared << "\n";
        }
    }
};

#endif
Use code with caution.
