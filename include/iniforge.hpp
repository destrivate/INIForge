/**
 * @file iniforge.hpp
 * @brief A header-only C++ wrapper for reading, editing, and saving INI configuration files.
 *
 * @dependencies
 * - iniforge.h
 *
 * @author destrivate
 * @license MIT
 *
 * @copyright Copyright (c) 2026 destrivate
 */

#pragma once

#include "iniforge.h"
#include <string>
#include <stdexcept>

class CfgCPP {
private:
    Cfg* cfg = nullptr;

public:
    explicit CfgCPP(const std::string& path) : cfg(cfg_init(path.c_str())) {
        if (!cfg) {
            throw std::runtime_error("Failed to initialize config: " + path);
        }
    }

    ~CfgCPP() {
        if (cfg) {
            cfg_free(cfg);
        }
    }

    CfgCPP(const CfgCPP&) = delete;
    CfgCPP& operator=(const CfgCPP&) = delete;

    CfgCPP(CfgCPP&& other) noexcept : cfg(other.cfg) {
        other.cfg = nullptr;
    }

    CfgCPP& operator=(CfgCPP&& other) noexcept {
        if (this != &other) {
            if (cfg) cfg_free(cfg);
            cfg = other.cfg;
            other.cfg = nullptr;
        }
        return *this;
    }

    bool save() {
        return cfg_save(cfg) == 0;
    }

    void clear() {
        cfg_clear(cfg);
    }

    CfgSection* findSection(const std::string& name) const {
        return cfg_find_section(cfg, name.c_str());
    }

    CfgSection* createSection(const std::string& name) {
        return cfg_create_section(cfg, name.c_str());
    }

    void deleteSection(const std::string& name) {
        cfg_del_section(cfg, name.c_str());
    }

    void set(const std::string& section, const std::string& key, const std::string& value) {
        cfg_set(cfg, section.c_str(), key.c_str(), value.c_str());
    }

    void set(const std::string& section, const std::string& key, const char* value) {
        cfg_set(cfg, section.c_str(), key.c_str(), value);
    }

    void set(const std::string& section, const std::string& key, int value) {
        cfg_set(cfg, section.c_str(), key.c_str(), std::to_string(value).c_str());
    }

    void set(const std::string& section, const std::string& key, double value) {
        cfg_set(cfg, section.c_str(), key.c_str(), std::to_string(value).c_str());
    }

    void set(const std::string& section, const std::string& key, bool value) {
        cfg_set(cfg, section.c_str(), key.c_str(), value ? "true" : "false");
    }

    std::string getString(const std::string& section, const std::string& key, const std::string& defaultVal = "") const {
        char* val = cfg_get(cfg, section.c_str(), key.c_str());
        if (!val) return defaultVal;

        std::string result(val);
        return result;
    }

    bool getBool(const std::string& section, const std::string& key) const {
        return cfg_get_bool(cfg, section.c_str(), key.c_str());
    }

    int getInt(const std::string& section, const std::string& key) const {
        return cfg_get_int(cfg, section.c_str(), key.c_str());
    }

    float getFloat(const std::string& section, const std::string& key) const {
        return cfg_get_float(cfg, section.c_str(), key.c_str());
    }

    double getDouble(const std::string& section, const std::string& key) const {
        return cfg_get_double(cfg, section.c_str(), key.c_str());
    }

    bool has(const std::string& section, const std::string& key) const {
        return cfg_has(cfg, section.c_str(), key.c_str()) != 0;
    }

    void remove(const std::string& section, const std::string& key) {
        cfg_del(cfg, section.c_str(), key.c_str());
    }

    void rename(const std::string& section, const std::string& oldKey, const std::string& newKey) {
        cfg_rename(cfg, section.c_str(), oldKey.c_str(), newKey.c_str());
    }

    Cfg* raw() const { return cfg; }
};
