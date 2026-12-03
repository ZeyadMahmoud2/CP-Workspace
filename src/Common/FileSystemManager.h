#pragma once
#include "Includes.h"

// class FileSM to organize Files operations---------------------------------------------------
class clsFileSystemManager {
public:
    static void createD(const fs::path& path) { fs::create_directories(path); }
    static void creatF(const fs::path& path) { ofstream file(path, ios::binary | ios::app); }
    static string readF(const fs::path& path) {
        ifstream file(path, ios::binary);
        stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
    static void writeF(const fs::path& path, const string& content) {
        ofstream file(path, ios::binary | ios::trunc);
        file.write(content.data(), static_cast<streamsize>(content.size()));
        file.flush();
    }
    static bool copyF(const fs::path& source, const fs::path& destination) {
        error_code error;
        bool copied = fs::copy_file(source, destination, fs::copy_options::none, error);
        return copied && !error;
    }
    static void renameP(const fs::path& source, const fs::path& destination) { fs::rename(source, destination); }
    static void deleteF(const fs::path& path) { fs::remove(path); }
    static void deleteD(const fs::path& path) { fs::remove_all(path); }
};

//--------------------------------------------------------------------------------------------------
