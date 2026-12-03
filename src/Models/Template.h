#pragma once
#include "../Common/Includes.h"

// Class Template-------------------------------------------------------------------------------------------------------
class clsTemplate {
private:
    string Name_;
    string Extension_;

public:
    clsTemplate(string name, string extension) {
        Name_ = name;
        Extension_ = extension;
    }

    string getName() { return Name_; }
    string getExtension() { return Extension_; }
    string getFullName() { return Name_ + Extension_; }

    void setName(string name) { Name_ = name; }
    void setExtension(string extension) { Extension_ = extension; }
};
